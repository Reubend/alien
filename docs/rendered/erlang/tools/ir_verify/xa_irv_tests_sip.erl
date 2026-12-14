% [Alien pure view (erlang) | 50 fns, 0 structs | 4 effectful]
% effects: sys-exec=3
-module(alien_mod).
-export([xav_sip_selftest/2, xav_pol_pos_vscr_ext_cases/0, xav_pol_neg_vscr_ext_cases/0, xav_run_vscr_unit_tests/0, xav_pol_neg_r191_low4_cases/0, xav_a64_neg_r191d_cases_a/0, xav_a64_neg_r191d_cases_b/0, xav_a64_r191d_pos_cases/0, xav_a64_neg_r191e_cases_a/0, xav_a64_neg_r191e_cases_b/0, xav_a64_r191e_pos_cases/0, xav_a64_neg_r191f_cases_a/0, xav_a64_neg_r191f_cases_b/0, xav_a64_r191f_pos_cases/0, xav_a64_neg_r191g_cases_a/0, xav_a64_neg_r191g_cases_b/0, xav_a64_r191g_pos_cases/0, xav_a64_neg_r191h_cases_a/0, xav_a64_neg_r191h_cases_b/0, xav_a64_neg_r191h_cases_c/0, xav_a64_neg_r191i_cases/0, xav_a64_neg_r536_cases/1, xav_a64_r191h_pos_cases/0]).

%% Two verified user functions with distinct tables, including a two-slot table with distinct local targets.
% local
% -spec xav_sip_test_dump() -> list().
xav_sip_test_dump() ->
    [
        'xa-air-mir-dump',
        "binding-test",
        nil,
        nil,
        [
            [
                "xfn_sip_entry",
                0,
                0,
                true,
                [
                    [0, "xfn_sip_entry"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [9, "xfn_sip_leaf"],
                    [4, 1, 0],
                    [15, 10, "xjtbl_sip"],
                    [44, 11, 10, 1],
                    [60, 11],
                    [0, "xjta_sip"],
                    [4, 0, 7],
                    [7, 50],
                    [0, "xjtd_sip"],
                    [4, 0, 15],
                    [0, 50],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ],
                [["xjtbl_sip", "xjta_sip", "xjtd_sip"]]
            ],
            [
                "xfn_sip_leaf",
                0,
                0,
                true,
                [
                    [0, "xfn_sip_leaf"],
                    [4, 1, 0],
                    [15, 10, "xjtbl_sip_leaf"],
                    [44, 11, 10, 1],
                    [60, 11],
                    [0, "xjta_sip_leaf"],
                    [4, 0, 7],
                    [21]
                ],
                [["xjtbl_sip_leaf", "xjta_sip_leaf"]]
            ]
        ]
    ].

%% Change one byte without changing layout, to distinguish content failures from parse failures.
% local
% -spec xav_sip_test_flip(string(), integer()) -> string().
xav_sip_test_flip(S, I) ->
    (al_sub(S, 0, I) ++ bytes_byte((al_at(S, I) bxor 1)) ++ al_sub(S, al_wrap((I + 1)), al_len(S))).

%% Exercise exact binding even when all files still have valid PT_LOAD headers.
% local
% !caps: (!fs !exec)
% -spec xav_sip_test_binding(string(), any(), string(), string()) -> string().
xav_sip_test_binding(Elf, Dump, Comp, Td) ->
    Text = xav_elf_bind_form(xav_sip_test_flip(Elf, 192), Dump, Comp, Td),
    Data = xav_elf_bind_form(xav_sip_test_flip(Elf, al_wrap((al_len(Elf) - 8))), Dump, Comp, Td),
    Dead = xav_elf_bind_form(Elf, xav_sip_test_dead_dump(), Comp, Td),
    FirstTable = xav_elf_bind_form(xav_sip_test_flip(Elf, al_wrap((al_len(Elf) - 24))), Dump, Comp, Td),
    case (not (Text =:= "ELF text differs from re-encoded MIR")) of
        true -> ("text mutation: " ++ Text);
        false -> case (not (Data =:= "ELF jump-table data differs from the MIR manifest")) of
            true -> ("second table mutation: " ++ Data);
            false -> case (not (FirstTable =:= "ELF jump-table data differs from the MIR manifest")) of
                true -> ("first table mutation: " ++ FirstTable);
                false -> case (string_find(Dead, "unreachable instruction", 0) < 0) of
                    true -> ("unreachable gadget block: " ++ Dead);
                    false -> case (xav_elf_bind_bytes(xav_sip_test_flip(Elf, 128), Elf) =:= "") of
                        true -> "accepted a modified PT_LOAD offset";
                        false -> case (xav_elf_bind_bytes((Elf ++ "extra"), Elf) =:= "") of
                            true -> "accepted trailing file bytes";
                            false -> case (xav_elf_bind_bytes(xav_sip_test_flip(Elf, 176), Elf) =:= "") of
                                true -> "accepted modified padding";
                                false -> xav_elf_bind_form(Elf, Dump, Comp, Td)
                            end
                        end
                    end
                end
            end
        end
    end.

%% The caller relies on the callee's checked return ABI. A local frame address must not reach its rax.
% local
% -spec xav_sip_test_return_dump() -> list().
xav_sip_test_return_dump() ->
    [
        'xa-air-mir-dump',
        "return-test",
        nil,
        nil,
        [
            [
                "xfn_sip_caller",
                0,
                0,
                true,
                [
                    [0, "xfn_sip_caller"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [9, "xfn_sip_bad_result"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ],
                nil
            ],
            [
                "xfn_sip_bad_result",
                0,
                0,
                true,
                [[0, "xfn_sip_bad_result"], [18, 5], [1, 5, 4], [20, 0], [14, 0, 5, -8], [1, 4, 5], [19, 5], [21]],
                nil
            ]
        ]
    ].

%% An unrestricted user argument cannot serve as the count of a staged runtime frame window.
% local
% -spec xav_sip_test_count_dump(boolean()) -> list().
xav_sip_test_count_dump(Bounded) ->
    Body = append(
        [[0, "xfn_sip_count"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [142, 5, -16, 7]],
        case al_truthy(Bounded) of
            true -> [[31, 7, 1]];
            false -> nil
        end,
        [[14, 6, 5, -16], [9, "rt_b_vec"], [1, 4, 5], [19, 5], [21]]
    ),
    [
        'xa-air-mir-dump',
        "count-test",
        nil,
        nil,
        [
            [
                "xfn_sip_forward_count",
                0,
                0,
                true,
                [
                    [0, "xfn_sip_forward_count"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [9, "xfn_sip_count"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ],
                nil
            ],
            ["xfn_sip_count", 1, 0, true, Body, nil]
        ]
    ].

%% A block no control path reaches is checked for opcode and label bounds only, so its bytes must never be bound.
% local
% -spec xav_sip_test_dead_dump() -> list().
xav_sip_test_dead_dump() ->
    [
        'xa-air-mir-dump',
        "dead-test",
        nil,
        nil,
        [
            [
                "xfn_sip_dead",
                0,
                0,
                true,
                [
                    [0, "xfn_sip_dead"],
                    [4, 0, 7],
                    [21],
                    [0, ".Lsip_dead"],
                    [4, 0, 4198408],
                    [3, 0, 0, 1],
                    [4, 11, 4194496],
                    [60, 11],
                    [71, 208, 0],
                    [21]
                ],
                nil
            ]
        ]
    ].

%% Require a negative to fail at the intended verifier check, not an unrelated shape or encoder error.
% local
% -spec xav_sip_test_mir_err(any(), string()) -> string().
xav_sip_test_mir_err(Dump, Diagnostic) ->
    {values, Ok, Msg, _Af, _Mf, _Mi} = xav_verify_air_form_rt(Dump, xav_make_rt_tables_opts(true)),
    case ((not al_truthy(Ok)) andalso (string_find(Msg, Diagnostic, 0) >= 0)) of
        true -> "";
        false -> ("expected " ++ Diagnostic ++ ": " ++ Msg)
    end.

%% A checked build must compile the stock code: `-O2 --verify-ir` takes the stock `-O2` inline plan, so a module whose
%% private helpers that plan inlines yields the stock ELF byte for byte.
% local
% !caps: (!fs !exec)
% -spec xav_sip_verify_ir_parity(string(), string()) -> string().
xav_sip_verify_ir_parity(Comp, Td) ->
    Src = xav_path_join(Td, "vir-parity.aln"),
    Stock = xav_path_join(Td, "vir-parity-o2"),
    Checked = xav_path_join(Td, "vir-parity-checked"),
    _W = write_file(
        Src,
        ("(def- sq ((x i64)) -> i64 (* x x))\n" ++ "(def- add3 ((a i64) (b i64) (c i64)) -> i64 (+ a (+ b c)))\n" ++ "(def main () -> i64 (add3 (sq 3) (sq 4) 5))\n")
    ),
    R1 = sys_exec(
        [Comp, "--call", "xa-compile-air-m4b-elf-o2", "--aln-file-arg", Src, "--out-elf", Stock],
        ""
    ),
    R2 = sys_exec(
        [
            Comp,
            "--call",
            "xa-compile-air-elf-verified",
            "--aln-file-arg",
            Src,
            "--args",
            "(\"all\" t nil t t nil nil nil nil)",
            "--out-elf",
            Checked,
            "--",
            "--verify-ir"
        ],
        ""
    ),
    case (not (al_car(R1) =:= 0)) of
        true -> ("stock -O2 build: " ++ al_nth(2, R1));
        false -> case (not (al_car(R2) =:= 0)) of
            true -> ("--verify-ir -O2 build: " ++ al_nth(2, R2));
            false -> case (not (read_file(Stock) =:= read_file(Checked))) of
                true -> "the --verify-ir -O2 ELF differs from the stock -O2 ELF";
                false -> ""
            end
        end
    end.

%% Each final x86-64 IR case is `(args-tail expected-output-prefix)`: a guarded function passes, while a lost entry
%% stack guard, a dangling local label and a compile result without frame facts are rejected.
% local
% -spec xav_sip_final_ir_cases() -> list().
xav_sip_final_ir_cases() ->
    G = "(70 11 504) (22 4 11) (5 \"be\" \"rt_sb_stack_err\")",
    Facts = " (0 0 0 full (nil 0 nil 0))",
    Fail = "\"Post-peephole IR check failed in f: ",
    [
        [("((0 \"xfn_f\") " ++ G ++ " (4 0 7) (21))" ++ Facts), "nil"],
        [("((0 \"xfn_f\") (4 0 7) (21))" ++ Facts), (Fail ++ "missing entry stack guard")],
        [
            ("((0 \"xfn_f\") " ++ G ++ " (7 77) (21))" ++ Facts),
            (Fail ++ "undefined local numeric label: 77")
        ],
        [
            ("((0 \"xfn_f\") " ++ G ++ " (4 0 7) (21)) (0 0 0 full)"),
            (Fail ++ "no post-emission frame facts")
        ]
    ].

%% Run the final (post-peephole) x86-64 IR check that checked builds apply to every user function; "" when each case
%% prints its expected result.
% local
% !caps: !exec
% -spec xav_sip_final_ir_loop(string(), list()) -> string().
xav_sip_final_ir_loop(Comp, Cases) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> "";
        false ->
            C = al_car(Cases),
            R = sys_exec([Comp, "--call", "xa-be-x64-final-ir-err", "--args", ("(\"f\" " ++ al_car(C) ++ ")")], ""),
            Out = al_nth(1, R),
            case ((al_car(R) =:= 0) andalso al_truthy(string_eq_at(Out, 0, al_nth(1, C)))) of
                true -> xav_sip_final_ir_loop(Comp, al_cdr(Cases));
                false -> ("final x86-64 IR check, expected " ++ al_nth(1, C) ++ ": " ++ Out ++ al_nth(2, R))
            end
    end.

%% Generate the candidate with independent ordered relocations, then test strict MIR and full-image binding.
% !caps: (!fs !exec)
% -spec xav_sip_selftest(string(), string()) -> string().
xav_sip_selftest(Comp, Td) ->
    Dump = xav_sip_test_dump(),
    Fns = al_nth(4, Dump),
    Code = al_cons([0, "_start"], (al_nth(4, al_car(Fns)) ++ al_nth(4, al_car(al_cdr(Fns))))),
    Data = [[0, "xjtbl_sip"], [47, "xjta_sip"], [47, "xjtd_sip"], [0, "xjtbl_sip_leaf"], [47, "xjta_sip_leaf"]],
    Out = xav_path_join(Td, "elf-bind-fixture"),
    ErrRet = xav_sip_test_mir_err(xav_sip_test_return_dump(), "frame pointer passed in rax to <return>"),
    ErrCount = xav_sip_test_mir_err(xav_sip_test_count_dump(nil), "staged-array count in rdi"),
    ErrFinal = xav_sip_final_ir_loop(Comp, xav_sip_final_ir_cases()),
    ErrParity = xav_sip_verify_ir_parity(Comp, Td),
    case (not (ErrRet =:= "")) of
        true -> ErrRet;
        false -> case (not (ErrCount =:= "")) of
            true -> ErrCount;
            false -> case (not (ErrFinal =:= "")) of
                true -> ErrFinal;
                false -> case (not (ErrParity =:= "")) of
                    true -> ErrParity;
                    false -> {values, OkCount, MsgCount, _Af, _Mf, _Mi} = xav_verify_air_form_rt(xav_sip_test_count_dump(true), xav_make_rt_tables_opts(true)),
                    case (not al_truthy(OkCount)) of
                        true -> ("bounded dynamic staged count: " ++ MsgCount);
                        false ->
                            {values, Ok, Msg} = xav_elf_encode(Comp, Td, Code, Data, Out),
                            case al_truthy(Ok) of
                                true -> xav_sip_test_binding(read_file(Out), Dump, Comp, Td);
                                false -> Msg
                            end
                    end
                end
            end
        end
    end.

%% Additional positive vector-scratch cases: compiled Wave 311 `rax` buffer reload shape and `ubnd <= 2` half proof.
% -spec xav_pol_pos_vscr_ext_cases() -> list().
xav_pol_pos_vscr_ext_cases() ->
    [
        [
            "vscr-pos-fma-ret-reload",
            true,
            xav_pol_dump(
                "xfn_vscrep1",
                0,
                [
                    [0, "xfn_vscrep1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [1, 6, 0],
                    [97, 0, 6, 0],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "vscr-pos-f16w-ubnd2",
            true,
            xav_pol_dump(
                "xfn_vscrep2",
                0,
                [
                    [0, "xfn_vscrep2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 32],
                    [14, 7, 5, -32],
                    [98, 7, 0, 0],
                    [10, 6, 2],
                    [5, "ae", 1],
                    [9, "rt_f16_widen_v"],
                    [0, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "ext-bytes-pos-strict-unpriv-builtins",
            true,
            xav_pol_dump(
                "xfn_ebpos1",
                0,
                [
                    [0, "xfn_ebpos1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ext_bytes_len"],
                    [4, 7, 7],
                    [4, 6, 0],
                    [9, "rt_ext_bytes_u8_at"],
                    [4, 7, 7],
                    [9, "rt_mut_bytes_len"],
                    [4, 7, 7],
                    [4, 6, 0],
                    [4, 2, 0],
                    [9, "rt_mut_bytes_set_u8"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "ext-bytes-pos-ffi-wrap-and-handle-tier-a",
            nil,
            xav_pol_dump(
                "xfn_ebpos2",
                0,
                [
                    [0, "xfn_ebpos2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ffi_ext_bytes_wrap"],
                    [4, 7, 7],
                    [9, "rt_ffi_handle_new"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "ubnd-pos-cmp-jne-fallthrough-staged-err",
            true,
            xav_pol_dump(
                "xfn_jne_ub1",
                1,
                [
                    [0, "xfn_jne_ub1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 16],
                    [142, 5, -16, 7],
                    [10, 7, 1],
                    [5, "ne", 1],
                    [14, 6, 5, -16],
                    [9, "rt_b_error"],
                    [0, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ]
    ].

%% Additional negative vector-scratch cases: returned `rax` frame provenance (retaddr/saved-rbp/escape), full 48/32B
%% input-lane raw & R2-03 `'adr` checks, `'clob` spill overlap, `ubnd <= 3` half bound, and TC `rsi` under `ubnd <= 2`.
% -spec xav_pol_neg_vscr_ext_cases() -> list().
xav_pol_neg_vscr_ext_cases() ->
    [
        [
            "vscr-neg-fma-ret-rax-retaddr",
            true,
            xav_pol_dump(
                "xfn_vscren1",
                0,
                [
                    [0, "xfn_vscren1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 1, 4702111234474983745],
                    [3, 0, 72, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "overlaps protected frame header/retaddr"
        ],
        [
            "vscr-neg-fma-ret-rax-savedrbp",
            true,
            xav_pol_dump(
                "xfn_vscren2",
                0,
                [
                    [0, "xfn_vscren2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 1, 4702111234474983745],
                    [3, 0, 64, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "overlaps protected frame header/retaddr"
        ],
        [
            "vscr-neg-fma-ret-rax-escape",
            true,
            xav_pol_dump(
                "xfn_vscren3",
                0,
                [
                    [0, "xfn_vscren3"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [3, 5, -24, 0],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "frame-derived address"
        ],
        [
            "vscr-neg-f16w-ret-rax-retaddr",
            true,
            xav_pol_dump(
                "xfn_vscren4",
                0,
                [
                    [0, "xfn_vscren4"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -32],
                    [98, 7, 0, 0],
                    [163, 6, 6],
                    [9, "rt_f16_widen_v"],
                    [4, 1, 4702111234474983745],
                    [3, 0, 40, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "overlaps protected frame header/retaddr"
        ],
        [
            "vscr-neg-fma-uninit-input",
            true,
            xav_pol_dump(
                "xfn_vscren5",
                0,
                [
                    [0, "xfn_vscren5"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 64],
                    [14, 7, 5, -64],
                    [98, 7, 0, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "vector scratch footprint [rbp-64..-16) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-narrow-uninit-input",
            true,
            xav_pol_dump(
                "xfn_vscren6",
                0,
                [
                    [0, "xfn_vscren6"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 48],
                    [14, 7, 5, -48],
                    [98, 7, 0, 0],
                    [9, "rt_f16_narrow_v"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "vector scratch footprint [rbp-48..-16) is not pre-initialized raw scratch for rt_f16_narrow_v"
        ],
        [
            "vscr-neg-fma-heap-ptr-input",
            true,
            xav_pol_dump(
                "xfn_vscren7h",
                1,
                [
                    [0, "xfn_vscren7h"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [12, 4, 96],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [14, 7, 5, -80],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [3, 5, -48, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "vector scratch footprint [rbp-80..-32) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-fma-adr-input",
            true,
            xav_pol_dump(
                "xfn_vscren7",
                1,
                [
                    [0, "xfn_vscren7"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [12, 4, 96],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [31, 0, -8],
                    [14, 7, 5, -80],
                    [98, 7, 0, 0],
                    [98, 7, 16, 0],
                    [98, 7, 32, 0],
                    [3, 5, -48, 0],
                    [9, "rt_fma_soft_v2f64"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "reads an address spill into unmarked raw output for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-f16w-adr-input",
            true,
            xav_pol_dump(
                "xfn_vscren8",
                1,
                [
                    [0, "xfn_vscren8"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [12, 4, 64],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [31, 0, -8],
                    [14, 7, 5, -48],
                    [98, 7, 0, 0],
                    [3, 5, -40, 0],
                    [4, 6, 1],
                    [9, "rt_f16_widen_v"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "reads an address spill into unmarked raw output for rt_f16_widen_v"
        ],
        [
            "vscr-neg-fma-clob-overlap",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_vscren9a",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_vscren9a"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 64],
                            [9, "xfn_vscren9b"],
                            [14, 7, 5, -64],
                            [98, 7, 0, 0],
                            [98, 7, 16, 0],
                            [98, 7, 32, 0],
                            [3, 5, -24, 6],
                            [9, "rt_fma_soft_v2f64"],
                            [4, 0, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_vscren9b", 0, 80, true, [[0, "xfn_vscren9b"], [70, 6, 0], [4, 0, 7], [21]]]
                ]
            ),
            "overlaps call-clobbered spill slot for rt_fma_soft_v2f64"
        ],
        [
            "vscr-neg-f16w-half-ubnd3",
            true,
            xav_pol_dump(
                "xfn_vscren10",
                0,
                [
                    [0, "xfn_vscren10"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 32],
                    [14, 7, 5, -32],
                    [98, 7, 0, 0],
                    [10, 6, 3],
                    [5, "ae", 1],
                    [9, "rt_f16_widen_v"],
                    [0, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        ],
        [
            "vscr-neg-f16w-half-tc-ubnd2",
            true,
            xav_pol_dump(
                "xfn_vscren11",
                0,
                [
                    [0, "xfn_vscren11"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 32],
                    [14, 7, 5, -32],
                    [98, 7, 0, 0],
                    [70, 6, 0],
                    [10, 6, 2],
                    [5, "ae", 1],
                    [9, "rt_f16_widen_v"],
                    [0, 1],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "thread-context pointer passed in rsi to rt_f16_widen_v"
        ],
        [
            "ext-bytes-neg-internal-resolve-denied",
            nil,
            xav_pol_dump(
                "xfn_ebneg1",
                0,
                [
                    [0, "xfn_ebneg1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ext_bytes_resolve"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "non-user-callable runtime routine: rt_ext_bytes_resolve"
        ],
        [
            "mut-bytes-neg-internal-resolve-denied",
            nil,
            xav_pol_dump(
                "xfn_ebneg2",
                0,
                [
                    [0, "xfn_ebneg2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_mut_bytes_resolve"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "non-user-callable runtime routine: rt_mut_bytes_resolve"
        ],
        [
            "ext-bytes-neg-ffi-wrap-strict-unpriv",
            true,
            xav_pol_dump(
                "xfn_ebneg3",
                0,
                [
                    [0, "xfn_ebneg3"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ffi_ext_bytes_wrap"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_ext_bytes_wrap"
        ],
        [
            "ext-bytes-neg-ffi-handle-strict-unpriv",
            true,
            xav_pol_dump(
                "xfn_ebneg4",
                0,
                [
                    [0, "xfn_ebneg4"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 7],
                    [9, "rt_ffi_handle_new"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_handle_new"
        ],
        [
            "ext-bytes-neg-f32-dot-u-raw-rax-gc-slot",
            true,
            xav_pol_dump(
                "xfn_ebneg5",
                1,
                [
                    [0, "xfn_ebneg5"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 16],
                    [142, 5, -16, 7],
                    [4, 7, 7],
                    [4, 6, 0],
                    [4, 2, 7],
                    [4, 1, 0],
                    [9, "rt_ext_bytes_f32_dot_at_u"],
                    [3, 5, -16, 0],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "R1 violation: raw/uninit value live in GC-root slot"
        ]
    ].

%% Direct unit checks for vector-scratch CFI memory taint (`cfm`), helper arity/use-mask, and unframed end overlap.
xav_run_vscr_unit_tests() ->
    StCfi = xav_amir_st_cfi(
        xav_amir_mk_st(-72, 0, 3, 4096, 0, 1515543125, 0, nil, 0, 0, al_put(#{}, 7, -72), #{}, 0, 0),
        0,
        0,
        nil
    ),
    StUnf = xav_amir_mk_st(-64, 0, 0, 4096, 0, 1515543125, 0, nil, 0, 0, al_put(#{}, 7, -16), #{}, 0, 0),
    UnfErr = xav_amir_vec_scratch_err(StUnf, 48, "rt_fma_soft_v2f64", "u_vscr", 0),
    {values, _A, _B, M1, _E} = xav_amir_cfi_words([9, "rt_fma_soft_v2f64"], nil, StCfi, 0, 0, 1515543125, #{}, #{}),
    case (((xav_cfm_get(M1, -72) band 1) =:= 0) orelse ((xav_cfm_get(M1, -64) band 1) =:= 0)) of
        true -> {values, nil, "vscr unit failed: xav-amir-cfi-words did not taint [buf, buf+16) in cfm"};
        false -> case (not ((xav_amir_rt_arity("rt_fma_soft_v2f64") =:= 1) andalso
            (xav_amir_rt_arity("rt_fma_soft_v4f32") =:= 1) andalso
            (xav_amir_rt_arity("rt_f16_narrow_v") =:= 1) andalso
            (xav_amir_rt_arity("rt_f16_widen_v") =:= 2) andalso
            (xav_amir_rt_use_mask("rt_fma_soft_v2f64") =:= 128) andalso
            (xav_amir_rt_use_mask("rt_f16_widen_v") =:= 192))) of
            true -> {values, nil, "vscr unit failed: vector scratch helper arity/use-mask mismatch"};
            false -> case (not al_truthy(xav_str_contains_p(UnfErr, "unframed vector scratch buffer overlaps saved rbp/caller frame"))) of
                true -> {values, nil, ("vscr unit failed: unframed end overlap check missed: " ++ UnfErr)};
                false -> {values, true, nil}
            end
        end
    end.

%% Negatives (R159) on catch-handler lanes: x1..x7 are dead at a handler (whatever this function, the thrower or the
%% unwinder left there) and x10 holds the live outer record after rt_unwind_return; only the verified multi-value
%% receive (entry marker == x29 and entry count > lane, the marker and count unchanged since entry, the lane untouched
%% and the other csel source plain) revives a lane.
% local
% -spec xav_a64_neg_r159_cases() -> list().
xav_a64_neg_r159_cases() ->
    Un = "store through unknown-offset frame/TC pointer x",
    Es = "forbidden store escaping TC/frame/stack pointer to memory",
    [
        [
            "a64-neg-r159-lane-x1-link",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15901",
                [['ldr-x', 1, 29, 0], [bl, "rt_b_car"]],
                [[movz, 0, 4096, 0], ['str-x', 0, 1, 8]]
            ),
            ("xfn_r15901@38: " ++ Un ++ "1")
        ],
        [
            "a64-neg-r159-lane-x3-trap",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15902",
                [['ldr-x', 3, 29, 0], [cbz, 4, "rt_prim_oob"]],
                [[movz, 0, 4096, 0], ['str-x', 0, 3, 8]]
            ),
            ("xfn_r15902@38: " ++ Un ++ "3")
        ],
        [
            "a64-neg-r159-lane-x7-tc",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15903",
                [['mov-rr', 7, 28], [bl, "rt_b_car"]],
                [[movz, 0, 0, 0], ['str-x', 0, 7, 496]]
            ),
            ("xfn_r15903@38: " ++ Un ++ "7")
        ],
        [
            "a64-neg-r159-lane-x1-outer-record",
            true,
            xav_a64_w6_catch_fn("xfn_r15904", [[bl, "rt_b_car"]], [[movz, 0, 0, 0], ['str-x', 0, 1, 24]]),
            ("xfn_r15904@37: " ++ Un ++ "1")
        ],
        [
            "a64-neg-r159-lane-x2-popped-record",
            true,
            xav_a64_w6_catch_fn("xfn_r15905", [[bl, "rt_b_car"]], [[movz, 0, 0, 0], ['str-x', 0, 2, 24]]),
            ("xfn_r15905@37: " ++ Un ++ "2")
        ],
        [
            "a64-neg-r159-x10-prev-link",
            true,
            xav_a64_w6_catch_fn("xfn_r15906", [[bl, "rt_b_car"]], [[movz, 0, 0, 0], ['str-x', 0, 10, 24]]),
            ("xfn_r15906@37: " ++ Un ++ "10")
        ],
        [
            "a64-neg-r159-lane-clean-pre-throw",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15907",
                [[movz, 3, 5, 0], [bl, "rt_b_car"]],
                [[movz, 0, 0, 0], ['str-x', 0, 3, 0]]
            ),
            ("xfn_r15907@38: " ++ Un ++ "3")
        ],
        [
            "a64-neg-r159-lane-stored",
            true,
            xav_a64_w6_catch_fn("xfn_r15908", [[movz, 5, 7, 0], [bl, "rt_b_car"]], [['str-x', 5, 0, 0]]),
            ("xfn_r15908@37: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-marker-stored",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15909",
                [[bl, "rt_b_car"]],
                xav_a64_r159_recv(
                    [['str-x', 29, 28, 224], [movz, 17, 8, 0], ['str-x', 17, 28, 216]],
                    [['ccmp-i', 17, 1, 4, "eq"], [csel, 1, 1, 16, "gt"], ['str-x', 31, 28, 224], ['str-x', 1, 0, 0]]
                )
            ),
            ("xfn_r15909@45: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-nzcv0",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15910",
                [[bl, "rt_b_car"]],
                xav_a64_r159_recv(
                    nil,
                    [['ccmp-i', 17, 1, 0, "eq"], [csel, 1, 1, 16, "gt"], ['str-x', 31, 28, 224], ['str-x', 1, 0, 0]]
                )
            ),
            ("xfn_r15910@42: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-lane-above-count",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15911",
                [[bl, "rt_b_car"]],
                xav_a64_r159_recv(
                    nil,
                    [['ccmp-i', 17, 1, 4, "eq"], [csel, 2, 2, 16, "gt"], ['str-x', 31, 28, 224], ['str-x', 2, 0, 0]]
                )
            ),
            ("xfn_r15911@42: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-flags-clobbered",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15912",
                [[bl, "rt_b_car"]],
                xav_a64_r159_recv(
                    nil,
                    [
                        ['cmp-i', 0, 0],
                        ['ccmp-i', 17, 1, 4, "eq"],
                        [csel, 1, 1, 16, "gt"],
                        ['str-x', 31, 28, 224],
                        ['str-x', 1, 0, 0]
                    ]
                )
            ),
            ("xfn_r15912@43: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-flags-subs",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15932",
                [[bl, "rt_b_car"]],
                xav_a64_r159_recv(
                    nil,
                    [
                        ['ccmp-i', 17, 1, 4, "eq"],
                        ['subs-i', 12, 12, 0],
                        [csel, 1, 1, 16, "gt"],
                        ['str-x', 31, 28, 224],
                        ['str-x', 1, 0, 0]
                    ]
                )
            ),
            ("xfn_r15932@43: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-count-forged",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15913",
                [[bl, "rt_b_car"]],
                [
                    ['ldr-x', 16, 28, 224],
                    [movz, 17, 8, 0],
                    ['cmp-r', 16, 29],
                    [movz, 16, 7, 0],
                    ['ccmp-i', 17, 1, 4, "eq"],
                    [csel, 1, 1, 16, "gt"],
                    ['str-x', 31, 28, 224],
                    ['str-x', 1, 0, 0]
                ]
            ),
            ("xfn_r15913@43: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-marker-forged",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15914",
                [[bl, "rt_b_car"]],
                [
                    ['ldr-x', 16, 28, 216],
                    ['ldr-x', 17, 28, 216],
                    ['cmp-r', 16, 29],
                    [movz, 16, 7, 0],
                    ['ccmp-i', 17, 1, 4, "eq"],
                    [csel, 1, 1, 16, "gt"],
                    ['str-x', 31, 28, 224],
                    ['str-x', 1, 0, 0]
                ]
            ),
            ("xfn_r15914@43: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-count-unchecked-marker",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15915",
                [[bl, "rt_b_car"]],
                [
                    ['ldr-x', 17, 28, 216],
                    [movz, 16, 7, 0],
                    ['cmp-i', 17, 1],
                    [csel, 1, 1, 16, "gt"],
                    ['str-x', 31, 28, 224],
                    ['str-x', 1, 0, 0]
                ]
            ),
            ("xfn_r15915@41: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-marker-mismatch-edge",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15916",
                [[bl, "rt_b_car"]],
                [
                    ['ldr-x', 16, 28, 224],
                    ['cmp-r', 16, 29],
                    [bcond, "eq", ".Lk"],
                    ['ldr-x', 17, 28, 216],
                    [movz, 16, 7, 0],
                    ['cmp-i', 17, 1],
                    [csel, 1, 1, 16, "gt"],
                    ['str-x', 1, 0, 0],
                    [lbl, ".Lk"],
                    ['str-x', 31, 28, 224]
                ]
            ),
            ("xfn_r15916@43: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-mkok-other-flags",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15933",
                [[bl, "rt_b_car"]],
                [
                    ['cmp-i', 0, 0],
                    [bcond, "ne", ".Lk"],
                    ['ldr-x', 17, 28, 216],
                    [movz, 16, 7, 0],
                    ['cmp-i', 17, 1],
                    [csel, 1, 1, 16, "gt"],
                    ['str-x', 1, 0, 0],
                    [lbl, ".Lk"],
                    ['str-x', 31, 28, 224]
                ]
            ),
            ("xfn_r15933@42: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-lane-overwritten",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15917",
                [[bl, "rt_b_car"]],
                xav_a64_r159_recv(
                    [['add-i', 1, 29, 0]],
                    [['ccmp-i', 17, 1, 4, "eq"], [csel, 1, 1, 16, "gt"], ['str-x', 31, 28, 224], ['str-x', 1, 0, 0]]
                )
            ),
            ("xfn_r15917@43: " ++ Es)
        ],
        [
            "a64-neg-r159-recv-else-pointer",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15918",
                [[bl, "rt_b_car"]],
                xav_a64_r159_recv(
                    nil,
                    [['ccmp-i', 17, 1, 4, "eq"], [csel, 1, 1, 29, "gt"], ['str-x', 31, 28, 224], ['str-x', 1, 0, 0]]
                )
            ),
            ("xfn_r15918@42: " ++ Es)
        ]
    ].

%% Negatives (R159) on deliveries and trap edges: x0 handed to rt_unwind_return (branch, call or conditional branch) and
%% x0..x7 at an inline catch unwind tail may not be frame, stack, TC or catch pointers, a trap edge carries this
%% function's own x0 (an address, the handler label the catch-enter sequence leaves there, or a forged closure word),
%% static addresses in x8..x27 and the FP/SIMD registers stay tainted across the unwind, and a dead lane is no closure.
% local
% -spec xav_a64_neg_r159_cases_b() -> list().
xav_a64_neg_r159_cases_b() ->
    Un = "store through unknown-offset frame/TC pointer x",
    Sa = "forbidden store through static code/data label address x",
    Dv = "catch-return value x0 is a frame/stack/TC pointer",
    Cc = "closure dispatcher rt_call_clo called with an unverified closure value in x0",
    [
        [
            "a64-neg-r159-deliver-b",
            true,
            xav_a64_dump(
                "xfn_r15919",
                [
                    [lbl, "xfn_r15919"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['add-i', 0, 31, 0],
                    [b, "rt_unwind_return"]
                ]
            ),
            ("xfn_r15919@4: " ++ Dv)
        ],
        [
            "a64-neg-r159-deliver-bl",
            true,
            xav_a64_dump(
                "xfn_r15920",
                [
                    [lbl, "xfn_r15920"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['mov-rr', 0, 28],
                    [bl, "rt_unwind_return"],
                    [brk, 0]
                ]
            ),
            ("xfn_r15920@4: " ++ Dv)
        ],
        [
            "a64-neg-r159-deliver-cbz",
            true,
            xav_a64_dump(
                "xfn_r15921",
                [
                    [lbl, "xfn_r15921"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['add-i', 0, 29, 0],
                    [cbz, 4, "rt_unwind_return"],
                    [movz, 0, 0, 0],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            ("xfn_r15921@4: " ++ Dv)
        ],
        [
            "a64-neg-r159-deliver-tail-lane",
            true,
            xav_a64_dump(
                "xfn_r15922",
                [
                    [lbl, "xfn_r15922"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 1, 0],
                    ['add-i', 3, 29, 0],
                    ['ldr-x', 9, 28, 208],
                    [cbz, 9, "rt_unwind_return"],
                    [movz, 16, 2, 0],
                    ['str-x', 16, 28, 216],
                    ['ldr-x', 16, 9, 8],
                    ['str-x', 16, 28, 224],
                    ['ldr-x', 16, 9, 0],
                    ['str-x', 16, 28, 208],
                    ['ldp-off', 29, 16, 9, 1],
                    ['mov-rr', 31, 16],
                    ['ldr-x', 16, 9, 24],
                    [br, 16]
                ]
            ),
            "xfn_r15922@13: catch unwind tail delivers a frame/stack/TC pointer in x3"
        ],
        [
            "a64-neg-r159-trap-call-x0-label",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15934",
                [['adr-lbl', 0, ".Lj"], [bl, "rt_unwind_return"]],
                [[movz, 1, 0, 0], ['str-x', 1, 0, 0]]
            ),
            ("xfn_r15934@38: " ++ Sa ++ "0")
        ],
        [
            "a64-neg-r159-trap-x0-frame",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15923",
                [['add-i', 0, 29, 0], [cbz, 4, "rt_prim_oob"], [movz, 0, 0, 0]],
                [[movz, 1, 0, 0], ['str-x', 1, 0, 8]]
            ),
            ("xfn_r15923@39: " ++ Un ++ "0")
        ],
        [
            "a64-neg-r159-trap-x0-handler-label",
            true,
            xav_a64_w6_catch_fn("xfn_r15924", [[cbz, 4, "rt_prim_oob"]], [[movz, 1, 0, 0], ['str-x', 1, 0, 0]]),
            ("xfn_r15924@37: " ++ Sa ++ "0")
        ],
        [
            "a64-neg-r159-sa-x11-call",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15925",
                [['adr-lbl', 11, ".Lj"], [bl, "rt_b_car"]],
                [[movz, 0, 0, 0], ['str-x', 0, 11, 0]]
            ),
            ("xfn_r15925@38: " ++ Sa ++ "11")
        ],
        [
            "a64-neg-r159-sa-x17-trap",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15926",
                [['adr-lbl', 17, ".Lj"], [cbz, 4, "rt_prim_oob"]],
                [[movz, 0, 0, 0], ['str-x', 0, 17, 0]]
            ),
            ("xfn_r15926@38: " ++ Sa ++ "17")
        ],
        [
            "a64-neg-r159-sa-x10-trap",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15927",
                [['adr-lbl', 10, ".Lj"], [b, "rt_prim_oob"]],
                [[movz, 0, 0, 0], ['str-x', 0, 10, 0]]
            ),
            ("xfn_r15927@38: " ++ Sa ++ "10")
        ],
        [
            "a64-neg-r159-sa-x8-call",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15928",
                [['adr-lbl', 8, ".Lj"], [bl, "rt_b_car"]],
                [[movz, 0, 0, 0], ['str-x', 0, 8, 0]]
            ),
            ("xfn_r15928@38: " ++ Sa ++ "8")
        ],
        [
            "a64-neg-r159-sa-d0-call",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15929",
                [['adr-lbl', 11, ".Lj"], ['fmov-dx', 0, 11], [bl, "rt_b_car"]],
                [['fmov-xd', 12, 0], [movz, 0, 0, 0], ['str-x', 0, 12, 0]]
            ),
            ("xfn_r15929@40: " ++ Sa ++ "12")
        ],
        [
            "a64-neg-r159-lane-forged-closure",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15930",
                [[movz, 3, 4, 0], [movk, 3, 4096, 1], [bl, "rt_b_car"]],
                [['mov-rr', 0, 3], [movz, 1, 0, 0], [bl, "rt_call_clo"]]
            ),
            ("xfn_r15930@40: " ++ Cc)
        ],
        [
            "a64-neg-r159-trap-x0-forged-closure",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r15931",
                [[movz, 0, 4, 0], [movk, 0, 4096, 1], [cbz, 4, "rt_prim_oob"], [movz, 0, 0, 0]],
                [[movz, 1, 0, 0], [bl, "rt_call_clo"]]
            ),
            ("xfn_r15931@40: " ++ Cc)
        ]
    ].

%% The compiled multi-value receive head (load the count and the marker, compare the marker with x29, load the tagged nil)
%% after `pre`, followed by the lane selects `lanes`.
% local
% -spec xav_a64_r159_recv(list(), list()) -> list().
xav_a64_r159_recv(Pre, Lanes) ->
    (Pre ++ ([['ldp-off', 17, 16, 28, 27], ['cmp-r', 16, 29], [movz, 16, 7, 0]] ++ Lanes)).

%% Positives (R159): compiled multi-value receives revive the lanes they check (the cascade with skipped lanes and a
%% csel into another register, the branching form for nine or more values) as plain values a handler may also dispatch
%% as closures, pre-throw pointers in lanes and x10 stay harmless when the receive replaces them, and checked deliveries
%% (nil to rt_unwind_return, clean mv tail lanes) pass.
% local
% -spec xav_a64_r159_pos_cases() -> list().
xav_a64_r159_pos_cases() ->
    [
        [
            "a64-pos-r159-recv-skipped-lanes",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p1",
                [[bl, "rt_b_car"]],
                [
                    ['ldp-off', 17, 16, 28, 27],
                    ['cmp-r', 16, 29],
                    [movz, 16, 7, 0],
                    ['ccmp-i', 17, 1, 4, "eq"],
                    ['ccmp-i', 17, 2, 4, "gt"],
                    ['ccmp-i', 17, 3, 4, "gt"],
                    [csel, 3, 3, 16, "gt"],
                    ['ccmp-i', 17, 4, 4, "gt"],
                    ['ccmp-i', 17, 5, 4, "gt"],
                    ['ccmp-i', 17, 6, 4, "gt"],
                    ['ccmp-i', 17, 7, 4, "gt"],
                    [csel, 20, 7, 16, "gt"],
                    ['str-x', 31, 28, 224],
                    ['stp-off', 3, 20, 0, 0]
                ]
            )
        ],
        [
            "a64-pos-r159-recv-branching",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p2",
                [[bl, "rt_b_car"]],
                [
                    ['ldr-x', 16, 28, 224],
                    ['cmp-r', 16, 29],
                    [bcond, "ne", ".Lsng"],
                    ['ldr-x', 17, 28, 216],
                    ['stur-x', 17, 29, -64],
                    [movz, 16, 7, 0],
                    ['cmp-i', 17, 1],
                    [csel, 1, 1, 16, "gt"],
                    ['cmp-i', 17, 2],
                    [csel, 2, 2, 16, "gt"],
                    ['stp-off', 1, 2, 0, 0],
                    [b, ".Ldn"],
                    [lbl, ".Lsng"],
                    [movz, 3, 7, 0],
                    ['stp-off', 3, 3, 0, 0],
                    [lbl, ".Ldn"],
                    ['str-x', 31, 28, 224]
                ]
            )
        ],
        [
            "a64-pos-r159-recv-replaces-ptrs",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p3",
                [['ldr-x', 3, 29, 0], ['add-i', 10, 29, 0], [bl, "rt_b_car"]],
                [
                    ['ldp-off', 17, 16, 28, 27],
                    ['cmp-r', 16, 29],
                    [movz, 16, 7, 0],
                    ['ccmp-i', 17, 1, 4, "eq"],
                    [csel, 1, 1, 16, "gt"],
                    ['ccmp-i', 17, 2, 4, "gt"],
                    [csel, 2, 2, 16, "gt"],
                    ['str-x', 31, 28, 224],
                    ['mov-rr', 3, 0],
                    ['stp-off', 1, 2, 3, 0]
                ]
            )
        ],
        [
            "a64-pos-r159-deliver-nil",
            true,
            xav_a64_dump(
                "xfn_r159p4",
                [
                    [lbl, "xfn_r159p4"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 7, 0],
                    ['str-x', 31, 28, 224],
                    [b, "rt_unwind_return"]
                ]
            )
        ],
        [
            "a64-pos-r159-deliver-tail",
            true,
            xav_a64_dump(
                "xfn_r159p5",
                [
                    [lbl, "xfn_r159p5"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 1, 0],
                    [movz, 1, 2, 0],
                    ['ldr-x', 9, 28, 208],
                    [cbz, 9, "rt_unwind_return"],
                    [movz, 16, 2, 0],
                    ['str-x', 16, 28, 216],
                    ['ldr-x', 16, 9, 8],
                    ['str-x', 16, 28, 224],
                    ['ldr-x', 16, 9, 0],
                    ['str-x', 16, 28, 208],
                    ['ldp-off', 29, 16, 9, 1],
                    ['mov-rr', 31, 16],
                    ['ldr-x', 16, 9, 24],
                    [br, 16]
                ]
            )
        ],
        [
            "a64-pos-r159-recv-closure",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p7",
                [[bl, "rt_b_car"]],
                xav_a64_r159_recv(
                    nil,
                    [
                        ['ccmp-i', 17, 1, 4, "eq"],
                        [csel, 1, 1, 16, "gt"],
                        ['str-x', 31, 28, 224],
                        ['mov-rr', 0, 1],
                        [movz, 1, 0, 0],
                        [bl, "rt_call_clo"]
                    ]
                )
            )
        ],
        [
            "a64-pos-r159-sa-overwritten",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r159p6",
                [['adr-lbl', 11, ".Lj"], [bl, "rt_b_car"]],
                [[movz, 11, 0, 0], ['str-x', 0, 31, 0]]
            )
        ]
    ].

%% Negative AArch64 fixtures (R191): staged-array window bounds/provenance/unwritten/dead-spill checks for variadic
%% `rt_b_vec`/`rt_b_list`/`rt_b_funcall` and `rt_call_clo`, `rt_tail_guard` variadic rejection, and frame/stack/TC
%% pointer argument checks on `rt_*`, user calls and indirect closure calls (`blr`).
% local
% -spec xav_a64_neg_r191_staged_cases() -> list().
xav_a64_neg_r191_staged_cases() ->
    [
        [
            "a64-neg-r191-vec-saved-fp",
            true,
            xav_a64_dump(
                "xfn_r191_01",
                [
                    [lbl, "xfn_r191_01"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 2, 0],
                    ['mov-rr', 1, 29],
                    [bl, "rt_b_vec"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-tc-base",
            true,
            xav_a64_dump(
                "xfn_r191_02",
                [
                    [lbl, "xfn_r191_02"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 2, 0],
                    ['mov-rr', 1, 28],
                    [bl, "rt_b_vec"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
        ],
        [
            "a64-neg-r191-list-dead-spill",
            true,
            xav_a64_dump(
                "xfn_r191_03",
                [
                    [lbl, "xfn_r191_03"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [bl, "rt_b_null"],
                    ['str-x', 17, 31, 0],
                    [movz, 0, 1, 0],
                    ['mov-rr', 1, 31],
                    [bl, "rt_b_list"],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "staged-array footprint [-32..-24) contains dead scratch spill for rt_b_list"
        ],
        [
            "a64-neg-r191-vec-oob-cnt",
            true,
            xav_a64_dump(
                "xfn_r191_04",
                [
                    [lbl, "xfn_r191_04"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 10, 7, 0],
                    ['str-x', 10, 31, 0],
                    [movz, 0, 100, 0],
                    ['mov-rr', 1, 31],
                    [bl, "rt_b_vec"],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "staged-array footprint [-32..768) overlaps saved x29/x30 or caller frame for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-unbounded-cnt",
            true,
            xav_a64_dump(
                "xfn_r191_05",
                [
                    [lbl, "xfn_r191_05"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 10, 7, 0],
                    ['str-x', 10, 31, 0],
                    ['mov-rr', 1, 31],
                    [bl, "rt_b_vec"],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "staged-array count in x0 has no proven upper bound for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-unwritten-slot",
            true,
            xav_a64_dump(
                "xfn_r191_06",
                [
                    [lbl, "xfn_r191_06"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 10, 7, 0],
                    ['str-x', 10, 31, 0],
                    [movz, 0, 2, 0],
                    ['mov-rr', 1, 31],
                    [bl, "rt_b_vec"],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "staged-array footprint [-32..-16) contains unwritten stack bytes for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-forged-base",
            true,
            xav_a64_dump(
                "xfn_r191_07",
                [
                    [lbl, "xfn_r191_07"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 2, 0],
                    [movz, 1, 64, 1],
                    [bl, "rt_b_vec"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
        ],
        [
            "a64-neg-r191-vec-tail-guard",
            true,
            xav_a64_dump(
                "xfn_r191_08",
                [
                    [lbl, "xfn_r191_08"],
                    ['adr-lbl', 10, "rt_b_vec"],
                    [movz, 11, 1, 0],
                    [movz, 0, 2, 0],
                    ['mov-rr', 1, 31],
                    [b, "rt_tail_guard"]
                ]
            ),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-r191-call-clo-bad-argv",
            true,
            xav_a64_dump(
                "xfn_r191_09",
                [
                    [lbl, "xfn_r191_09"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 1, 2, 0],
                    ['mov-rr', 2, 29],
                    [bl, "rt_call_clo"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_call_clo"
        ],
        [
            "a64-neg-r191-funcall-oob-argc",
            true,
            xav_a64_dump(
                "xfn_r191_10",
                [
                    [lbl, "xfn_r191_10"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['str-x', 0, 31, 0],
                    [movz, 0, 10, 0],
                    ['mov-rr', 1, 31],
                    [bl, "rt_b_funcall"],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "staged-array footprint [-32..48) overlaps saved x29/x30 or caller frame for rt_b_funcall"
        ],
        [
            "a64-neg-r191-cons-x29-arg",
            true,
            xav_a64_dump(
                "xfn_r191_11",
                [
                    [lbl, "xfn_r191_11"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['mov-rr', 0, 29],
                    [movz, 1, 7, 0],
                    [bl, "rt_b_cons"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "frame/stack/TC pointer passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191-user-call-x29",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191_12a",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191_12a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 0, 29],
                            [bl, "xfn_r191_12b"],
                            ['str-x', 1, 0, 8],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_r191_12b", 0, 0, nil, [[lbl, "xfn_r191_12b"], [ret]]]
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191_12b"
        ],
        [
            "a64-neg-r191-blr-x29-arg",
            true,
            xav_a64_dump(
                "xfn_r191_13",
                [
                    [lbl, "xfn_r191_13"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 0, 4],
                    ['mov-rr', 0, 29],
                    [blr, 16],
                    [lbl, ".Lx"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "frame/stack/TC pointer passed in x0 to closure call blr"
        ]
    ].

%% Negative AArch64 fixtures (R191): unwritten stack byte reads (`sub-i`, stale re-lower, partial write over-read,
%% one-arm CFG join, FP/SIMD unwritten load, `tbz` oracle) and saved `x30` return-address leak.
% local
% -spec xav_a64_neg_r191_unwritten_cases() -> list().
xav_a64_neg_r191_unwritten_cases() ->
    [
        [
            "a64-neg-r191-unwritten-u01",
            true,
            xav_a64_dump(
                "xfn_r191_21",
                [
                    [lbl, "xfn_r191_21"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['ldr-x', 0, 31, 0],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-unwritten-tbz",
            true,
            xav_a64_dump(
                "xfn_r191_22",
                [
                    [lbl, "xfn_r191_22"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['ldr-x', 10, 31, 0],
                    [tbz, 10, 12, ".L0"],
                    [movz, 0, 8, 0],
                    [b, ".L1"],
                    [lbl, ".L0"],
                    [movz, 0, 0, 0],
                    [lbl, ".L1"],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-stale-relower",
            true,
            xav_a64_dump(
                "xfn_r191_23",
                [
                    [lbl, "xfn_r191_23"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 0, 7, 0],
                    ['str-x', 0, 31, 0],
                    ['add-i', 31, 31, 16],
                    [bl, "rt_b_null"],
                    ['sub-i', 31, 31, 16],
                    ['ldr-x', 0, 31, 0],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-partial-overread",
            true,
            xav_a64_dump(
                "xfn_r191_24",
                [
                    [lbl, "xfn_r191_24"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 0, 0, 0],
                    ['str-b', 0, 31, 0],
                    ['ldr-x', 0, 31, 0],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-join-unwritten",
            true,
            xav_a64_dump(
                "xfn_r191_25",
                [
                    [lbl, "xfn_r191_25"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [cbz, 0, ".Lm"],
                    [movz, 1, 8, 0],
                    ['str-x', 1, 31, 0],
                    [lbl, ".Lm"],
                    ['ldr-x', 0, 31, 0],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ],
        [
            "a64-neg-r191-saved-x30-return",
            true,
            xav_a64_dump(
                "xfn_r191_26",
                [
                    [lbl, "xfn_r191_26"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['ldr-x', 0, 29, 8],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "ret returns a frame/stack/TC pointer in x0"
        ],
        [
            "a64-neg-r191-fp-unwritten-load",
            true,
            xav_a64_dump(
                "xfn_r191_27",
                [
                    [lbl, "xfn_r191_27"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['ldr-d', 0, 31, 0],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "read of unwritten stack bytes [-32..-24)"
        ]
    ].

%% Positive AArch64 fixtures (R191 / R191b): valid staged `rt_b_vec`, zero-arg `rt_b_list`, exact partial write+read,
%% 1-arg user call with dead `x1`, `return-val` arena-unwind save/restore bracket with dead `x2`, inter-procedural
%% 1-arg callee chain, catch-handler self-call, verified MV receive after SV call, and arity-1 guarded closure `blr`.
% local
% -spec xav_a64_r191_pos_cases() -> list().
xav_a64_r191_pos_cases() ->
    Cbw = ["xfn_r191b_cb1", 0, 0, nil, [[lbl, "xfn_r191b_cb1"], ['add-i', 0, 0, 8], [ret]]],
    [
        [
            "a64-pos-r191-vec-staged-valid",
            true,
            xav_a64_dump(
                "xfn_r191p1",
                [
                    [lbl, "xfn_r191p1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 10, 7, 0],
                    ['stp-off', 10, 10, 31, 0],
                    [movz, 0, 2, 0],
                    ['mov-rr', 1, 31],
                    [bl, "rt_b_vec"],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191-list-zero-cnt",
            true,
            xav_a64_dump(
                "xfn_r191p2",
                [
                    [lbl, "xfn_r191p2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 0, 0],
                    [movz, 1, 0, 0],
                    [bl, "rt_b_list"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191-partial-write-read",
            true,
            xav_a64_dump(
                "xfn_r191p3",
                [
                    [lbl, "xfn_r191p3"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 10, 42, 0],
                    ['str-b', 10, 31, 0],
                    ['ldr-b', 0, 31, 0],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191-user-call-dead-x1",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191p4a",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191p4a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['mov-rr', 1, 29],
                            [bl, "xfn_r191p4b"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_r191p4b", 0, 0, nil, [[lbl, "xfn_r191p4b"], [ret]]]
                ]
            ]
        ],
        [
            "a64-pos-r191b-catch-ret-arena-unwind-x2",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191bp5a",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191bp5a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['mov-rr', 2, 29],
                            [bl, "xfn_r191bp5b"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r191bp5b",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191bp5b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [tbnz, 0, 63, ".Luw"],
                            ['add-i', 1, 0, 8],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Luw"],
                            [movz, 0, 8, 0],
                            [movz, 1, 16, 0],
                            ['ldr-x', 9, 28, 208],
                            [cbz, 9, "rt_unwind_return"],
                            ['add-i12', 16, 28, 15],
                            ['ldr-x', 16, 16, 4056],
                            [cbz, 16, ".Lgo"],
                            ['stp-pre', 0, 1, 31, -2],
                            ['stp-pre', 2, 3, 31, -2],
                            ['stp-pre', 4, 5, 31, -2],
                            ['stp-pre', 6, 7, 31, -2],
                            ['stp-pre', 9, 30, 31, -2],
                            ['ldr-x', 0, 9, 8],
                            ['mov-rr', 1, 9],
                            [bl, "rt_arena_unwind_to"],
                            ['ldp-post', 9, 30, 31, 2],
                            ['ldp-post', 6, 7, 31, 2],
                            ['ldp-post', 4, 5, 31, 2],
                            ['ldp-post', 2, 3, 31, 2],
                            ['ldp-post', 0, 1, 31, 2],
                            [lbl, ".Lgo"],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 9, 8],
                            ['str-x', 16, 28, 224],
                            ['ldr-x', 16, 9, 0],
                            ['str-x', 16, 28, 208],
                            ['ldp-off', 29, 16, 9, 1],
                            ['mov-rr', 31, 16],
                            ['ldr-x', 16, 9, 24],
                            [br, 16]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191b-interproc-callee-chain",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191bp6a",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191bp6a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 8, 0],
                            ['mov-rr', 1, 29],
                            [bl, "xfn_r191bp6b"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r191bp6b",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191bp6b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_r191b_cb1"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ]
        ],
        [
            "a64-pos-r191b-mv-revive-after-sv-call",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191bp7a",
                        0,
                        32,
                        nil,
                        [
                            [lbl, "xfn_r191bp7a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            [movz, 10, 7, 0],
                            ['str-x', 10, 31, 0],
                            [movz, 0, 1, 0],
                            ['mov-rr', 1, 31],
                            [bl, "rt_b_string_append"],
                            [bl, "xfn_r191bp7m"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            ['mov-rr', 0, 1],
                            [bl, "xfn_r191b_cb1"],
                            ['add-i', 31, 31, 16],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r191bp7m",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191bp7m"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 8, 0],
                            [movz, 1, 16, 0],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ]
        ],
        [
            "a64-pos-r191b-blr-guarded-arity1",
            true,
            xav_a64_dump(
                "xfn_r191bp8",
                [
                    [lbl, "xfn_r191bp8"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['ldur-x', 17, 0, 12],
                    ['cmp-i', 17, 1],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 9, 4],
                    ['mov-rr', 2, 29],
                    [movz, 0, 7, 0],
                    [blr, 16],
                    [lbl, ".Lx"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191c-cd-own-spill-reload",
            true,
            xav_a64_dump(
                "xfn_r191cp1",
                [
                    [lbl, "xfn_r191cp1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [bl, "rt_b_car"],
                    ['stur-x', 11, 29, -16],
                    [movz, 11, 7, 0],
                    ['ldur-x', 11, 29, -16],
                    [movz, 0, 7, 0],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191c-mv-fwd-tail-call",
            true,
            xav_a64_dump(
                "xfn_r191cp2",
                [
                    [lbl, "xfn_r191cp2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-x', 0, 29, -16],
                    [movz, 1, 0, 0],
                    ['str-x', 31, 28, 224],
                    [bl, "rt_call_clo"],
                    ['ldr-x', 16, 28, 224],
                    ['cmp-r', 16, 29],
                    [bcond, "ne", ".Ld"],
                    ['ldr-x', 16, 29, 0],
                    ['str-x', 16, 28, 224],
                    [lbl, ".Ld"],
                    ['add-i', 31, 31, 16],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191c-rmv-valid-pair",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-o2",
                nil,
                [
                    'air-module',
                    module,
                    [attrs, 'target-independent'],
                    [
                        func,
                        rmv_pair,
                        [[a, val, [fix]], [b, val, [fix]]],
                        '->',
                        [val, val],
                        [attrs, 'raw-mv', 'closed-world'],
                        [block, entry, [[a, val, [fix]], [b, val, [fix]]], [ret, a, b]]
                    ],
                    [
                        func,
                        main,
                        nil,
                        '->',
                        [val],
                        [attrs, 'loop-opt'],
                        [
                            block,
                            entry,
                            nil,
                            ['=', [v0, val], ['h.const', [i, 1]]],
                            ['=', [v1, val], ['h.const', [i, 2]]],
                            [
                                '=',
                                [[r0, val], [r1, val]],
                                [call, [sym, rmv_pair], v0, v1],
                                [attr, 'mv-exact', true],
                                [attr, abi, [['raw-mv'], [params, "val", "val"], [rets, "val", "val"]]]
                            ],
                            [ret, r1]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_r191cp3a",
                        0,
                        0,
                        nil,
                        [[lbl, "xfn_r191cp3a"], [ret]],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "rmv_pair"],
                            [
                                'tier2-v1',
                                [sig, [params, val, val], [rets, val, val], ['raw-mv']],
                                [layout, [0, val, gpr, 0], [1, val, gpr, 1]],
                                0,
                                0,
                                ['entry-copy', 0, 0],
                                [calls]
                            ]
                        ]
                    ],
                    [
                        "xfn_r191cp3b",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191cp3b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 8, 0],
                            [movz, 1, 16, 0],
                            [bl, "xfn_r191cp3a"],
                            ['mov-rr', 0, 1],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "main"],
                            ['tier2-v1', [sig, [params], [rets, val], legacy], [layout], 0, 0, ['entry-copy', 0, 0], [calls]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Negative AArch64 fixtures (R191b / R287-1): call-clobbered-dead (`cd-m`, slot 33) laundering across `bl`/`blr`
%% for `x0..x15` (`e-caller-saved-x3-cons`, `e-x30-ret`, `e-store-heap`, `e-rt-launder-cons`, `bound-x1`/`x15`,
%% TC/FP store-base, load-base, `blr` roundtrip, closure-tail `br` forwarding, and stale MV `csel` revival).
% local
% -spec xav_a64_neg_r191b_cd_cases() -> list().
xav_a64_neg_r191b_cd_cases() ->
    Cbw = [
        "xfn_r191b_w",
        0,
        0,
        nil,
        [[lbl, "xfn_r191b_w"], [movz, 0, 8, 0], [movz, 1, 16, 0], [movz, 2, 24, 0], [ret]]
    ],
    [
        [
            "a64-neg-r191b-cd-x3-cons",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_01",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_01"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 3, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191b_w"],
                            ['mov-rr', 0, 3],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-cd-x30-ret",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_02",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_02"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldr-x', 3, 29, 8],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191b_w"],
                            ['mov-rr', 0, 3],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ],
            "ret returns a call-clobbered dead register in x0"
        ],
        [
            "a64-neg-r191b-cd-store-heap",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_03",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_03"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 4, 0],
                            ['mov-rr', 3, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191b_w"],
                            ['str-x', 3, 4, 8],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ],
            "forbidden store of call-clobbered dead register to memory"
        ],
        [
            "a64-neg-r191b-cd-rt-launder",
            true,
            xav_a64_dump(
                "xfn_r191b_04",
                [
                    [lbl, "xfn_r191b_04"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['mov-rr', 3, 29],
                    [movz, 0, 7, 0],
                    [bl, "rt_b_car"],
                    ['mov-rr', 0, 3],
                    [movz, 1, 7, 0],
                    [bl, "rt_b_cons"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-cd-bound-x1",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_05",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_05"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 1, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191b_w"],
                            ['mov-rr', 0, 1],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-cd-bound-x15",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_06",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_06"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 15, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191b_w"],
                            ['mov-rr', 0, 15],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-cd-store-base-tc",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_07",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_07"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['mov-rr', 1, 28],
                            [bl, "xfn_r191b_w"],
                            [movz, 2, 0, 0],
                            ['str-x', 2, 1, 504],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ],
            "forbidden store through call-clobbered dead register x1"
        ],
        [
            "a64-neg-r191b-cd-store-base-fp",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_08",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_08"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['mov-rr', 1, 29],
                            [bl, "xfn_r191b_w"],
                            [movz, 2, 0, 0],
                            ['str-x', 2, 1, 8],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ],
            "forbidden store through call-clobbered dead register x1"
        ],
        [
            "a64-neg-r191b-cd-load-base",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_09",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_09"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['mov-rr', 1, 29],
                            [bl, "xfn_r191b_w"],
                            ['ldr-x', 0, 1, 8],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ],
            "memory load through call-clobbered dead register x1"
        ],
        [
            "a64-neg-r191b-cd-blr-x10",
            true,
            xav_a64_dump(
                "xfn_r191b_10",
                [
                    [lbl, "xfn_r191b_10"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 0, 4],
                    ['mov-rr', 10, 29],
                    [blr, 16],
                    ['mov-rr', 0, 10],
                    [movz, 1, 7, 0],
                    [bl, "rt_b_cons"],
                    [lbl, ".Lx"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191b-clo-tail-br-x1",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_11a",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_11a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 1, 29],
                            [bl, "xfn_r191b_11b"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r191b_11b",
                        0,
                        0,
                        nil,
                        [
                            [lbl, "xfn_r191b_11b"],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [br, 16],
                            [lbl, ".Lx"],
                            [ret]
                        ]
                    ]
                ]
            ],
            "frame/stack/TC pointer passed in x1 to xfn_r191b_11b"
        ],
        [
            "a64-neg-r191b-cd-stale-mv-revive",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r191b_12a",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_12a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_r191b_12m"],
                            ['mov-rr', 3, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191b_w"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 3, 4, "eq"],
                            [csel, 3, 3, 16, "gt"],
                            ['mov-rr', 0, 3],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r191b_12m",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_r191b_12m"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 8, 0],
                            [movz, 1, 16, 0],
                            [movz, 2, 24, 0],
                            [movz, 3, 32, 0],
                            [movz, 16, 4, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Cbw
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ]
    ].

%% Negative AArch64 fixtures (R191c part A): stale-marker MV revival, non-x28 TC-copy count publication, unverified MV
%% pub/dead-lane pub, `raw-mv` param/lane/tailcall bypasses, inline catch-unwind TC-copy count, `blr` DLV bypass, and
%% catch-handler sticky bit-31 reload leaks.
% local
% -spec xav_a64_neg_r191c_cases_a() -> list().
xav_a64_neg_r191c_cases_a() ->
    Nop = ["xfn_r191c_nop", 0, 0, nil, [[lbl, "xfn_r191c_nop"], [movz, 0, 7, 0], [ret]]],
    MkHdl = fun(Nm, Hbody) -> [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                [
                    Nm,
                    0,
                    32,
                    true,
                    ([
                        [lbl, "xfn_c"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['sub-i', 31, 31, 144],
                        ['stp-off', 20, 19, 29, -3],
                        ['stp-off', 22, 21, 29, -5],
                        ['stp-off', 24, 23, 29, -7],
                        ['stur-x', 25, 29, -72],
                        ['stp-d-off', 9, 8, 29, -11],
                        ['stp-d-off', 11, 10, 29, -13],
                        ['stp-d-off', 13, 12, 29, -15],
                        ['stp-d-off', 15, 14, 29, -17],
                        ['mov-rr', 3, 29],
                        [movz, 0, 7, 0],
                        [bl, "xfn_r191c_nop"],
                        [movz, 2, 0, 0],
                        ['stp-pre', 2, 3, 31, -2],
                        ['ldr-x', 1, 28, 208],
                        [cbz, 1, ".Li"],
                        ['add-i', 2, 1, 32],
                        ['add-i12', 0, 28, 15],
                        ['add-i', 0, 0, 1952],
                        ['cmp-r', 2, 0],
                        [bcond, "cs", ".Lf"],
                        [b, ".Lg"],
                        [lbl, ".Li"],
                        ['add-i12', 2, 28, 2],
                        ['add-i', 2, 2, 512],
                        [lbl, ".Lg"],
                        ['stp-off', 1, 29, 2, 0],
                        ['mov-rr', 0, 31],
                        ['str-x', 0, 2, 16],
                        ['adr-lbl', 0, ".Lh"],
                        ['str-x', 0, 2, 24],
                        ['str-x', 2, 28, 208],
                        [movz, 0, 7, 0],
                        [bl, "rt_b_car"],
                        ['ldr-x', 16, 28, 208],
                        ['ldr-x', 16, 16, 0],
                        ['str-x', 16, 28, 208],
                        [b, ".Lj"],
                        [lbl, ".Lh"]
                    ] ++ (Hbody ++ [
                        ['ldp-off', 20, 19, 29, -3],
                        ['ldp-off', 22, 21, 29, -5],
                        ['ldp-off', 24, 23, 29, -7],
                        ['ldur-x', 25, 29, -72],
                        ['ldp-d-off', 9, 8, 29, -11],
                        ['ldp-d-off', 11, 10, 29, -13],
                        ['ldp-d-off', 13, 12, 29, -15],
                        ['ldp-d-off', 15, 14, 29, -17],
                        [lbl, ".Lj"],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret],
                        [lbl, ".Lf"],
                        [bl, "rt_err_catch_depth"],
                        [brk, 0]
                    ]))
                ],
                Nop
            ]
        ] end,
    MkRmv = fun(PTys, CalleeIns, CallerIns) -> [
            'xa-air-a64-mir-dump',
            "a64-o2",
            nil,
            [
                'air-module',
                module,
                [attrs, 'target-independent'],
                [
                    func,
                    rmv_fn,
                    PTys,
                    '->',
                    [val, val],
                    [attrs, 'raw-mv', 'closed-world'],
                    [
                        block,
                        entry,
                        PTys,
                        ['=', [v0, val], ['h.const', [i, 1]]],
                        ['=', [v1, val], ['h.const', [i, 2]]],
                        [ret, v0, v1]
                    ]
                ],
                [
                    func,
                    main,
                    nil,
                    '->',
                    [val],
                    [attrs, 'loop-opt'],
                    [block, entry, nil, ['=', [v0, val], ['h.const', [i, 0]]], [ret, v0]]
                ]
            ],
            [
                [
                    "xfn_rmv_c",
                    0,
                    16,
                    nil,
                    al_cons([lbl, "xfn_rmv_c"], CalleeIns),
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "rmv_fn"],
                        [
                            'tier2-v1',
                            [
                                sig,
                                al_cons(params, case (xav_list_len(PTys) =:= 1) of
                                    true -> [val];
                                    false -> [val, val]
                                end),
                                [rets, val, val],
                                ['raw-mv']
                            ],
                            case (xav_list_len(PTys) =:= 1) of
                                true -> [layout, [0, val, gpr, 0]];
                                false -> [layout, [0, val, gpr, 0], [1, val, gpr, 1]]
                            end,
                            0,
                            0,
                            ['entry-copy', 0, 0],
                            [calls]
                        ]
                    ]
                ],
                [
                    "xfn_rmv_m",
                    0,
                    16,
                    nil,
                    al_cons([lbl, "xfn_rmv_m"], CallerIns),
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "main"],
                        ['tier2-v1', [sig, [params], [rets, val], legacy], [layout], 0, 0, ['entry-copy', 0, 0], [calls]]
                    ]
                ]
            ]
        ] end,
    [
        [
            "a64-neg-r191c-stale-marker-same-depth",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c01m",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c01m"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            [bl, "xfn_c01f1"],
                            [movz, 0, 7, 0],
                            [bl, "xfn_c01f2"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_c01f1",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c01f1"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            [bl, "xfn_c01g"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_c01g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c01g"],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 28, 216],
                            ['str-x', 29, 28, 224],
                            [movz, 0, 7, 0],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_c01f2",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c01f2"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 3, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191c_nop"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 3, 4, "eq"],
                            [csel, 3, 3, 16, "gt"],
                            ['mov-rr', 0, 3],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Nop
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-root-entry-mv-revive",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c02",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c02"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 3, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191c_nop"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 3, 4, "eq"],
                            [csel, 3, 3, 16, "gt"],
                            ['mov-rr', 0, 3],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Nop
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-count-tc-copy",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c03",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c03"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 3, 29],
                            [movz, 0, 7, 0],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_c03p"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 3, 4, "eq"],
                            [csel, 3, 3, 16, "gt"],
                            ['mov-rr', 0, 3],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_c03p",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c03p"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 8, 0],
                            ['mov-rr', 5, 28],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 5, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
        ],
        [
            "a64-neg-r191c-unverified-mv-pub-ret",
            true,
            xav_a64_dump(
                "xfn_c04",
                [
                    [lbl, "xfn_c04"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 7, 0],
                    ['ldr-x', 16, 29, 0],
                    ['str-x', 16, 28, 224],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "ret returns after unverified multi-value marker [x28 + 224] publication"
        ],
        [
            "a64-neg-r191c-mv-pub-dead-lane",
            true,
            xav_a64_dump(
                "xfn_c05",
                [
                    [lbl, "xfn_c05"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "rt_b_car"],
                    [movz, 16, 4, 0],
                    ['str-x', 16, 28, 216],
                    ['ldr-x', 16, 29, 0],
                    ['str-x', 16, 28, 224],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "ret returns a call-clobbered dead register in x1"
        ],
        [
            "a64-neg-r191c-rmv-x29-param-exploit",
            true,
            MkRmv([[a, val, [fix]], [b, val, [fix]]], [[movz, 0, 8, 0], [ret]], [
                ['stp-pre', 29, 30, 31, -2],
                ['mov-rr', 29, 31],
                [movz, 0, 8, 0],
                ['mov-rr', 1, 29],
                [bl, "xfn_rmv_c"],
                ['mov-rr', 0, 1],
                [movz, 1, 7, 0],
                [bl, "rt_b_cons"],
                ['ldp-post', 29, 30, 31, 2],
                [ret]
            ]),
            "frame/stack/TC pointer passed in x1 to xfn_rmv_c"
        ],
        [
            "a64-neg-r191c-rmv-cd-dead-param",
            true,
            MkRmv([[a, val, [fix]], [b, val, [fix]]], [[movz, 0, 8, 0], [ret]], [
                ['stp-pre', 29, 30, 31, -2],
                ['mov-rr', 29, 31],
                [movz, 0, 8, 0],
                [bl, "rt_b_car"],
                [bl, "xfn_rmv_c"],
                ['ldp-post', 29, 30, 31, 2],
                [ret]
            ]),
            "call-clobbered dead register passed in x1 to xfn_rmv_c"
        ],
        [
            "a64-neg-r191c-rmv-pointer-lane1",
            true,
            MkRmv([[a, val, [fix]]], [[movz, 0, 8, 0], ['mov-rr', 1, 29], [ret]], [
                ['stp-pre', 29, 30, 31, -2],
                ['mov-rr', 29, 31],
                [movz, 0, 8, 0],
                [bl, "xfn_rmv_c"],
                ['ldp-post', 29, 30, 31, 2],
                [ret]
            ]),
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191c-rmv-tailcall-legacy",
            true,
            MkRmv([[a, val, [fix]]], [[b, "xfn_rmv_m"]], [[movz, 0, 8, 0], [ret]]),
            "raw-mv function tail-transfers to target xfn_rmv_m that does not return all required GPR lanes"
        ],
        [
            "a64-neg-r191c-catch-tail-tc-copy-cnt8",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c06",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c06"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 3, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191c_nop"],
                            ['ldp-post', 29, 30, 31, 2],
                            [movz, 0, 8, 0],
                            ['ldr-x', 9, 28, 208],
                            [cbz, 9, "rt_unwind_return"],
                            [movz, 16, 1, 0],
                            ['str-x', 16, 28, 216],
                            ['mov-rr', 12, 28],
                            [movz, 13, 8, 0],
                            ['str-x', 13, 12, 216],
                            ['ldr-x', 16, 9, 8],
                            ['str-x', 16, 28, 224],
                            ['ldr-x', 16, 9, 0],
                            ['str-x', 16, 28, 208],
                            ['ldp-off', 29, 16, 9, 1],
                            ['mov-rr', 31, 16],
                            ['ldr-x', 16, 9, 24],
                            [br, 16]
                        ]
                    ],
                    Nop
                ]
            ],
            "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
        ],
        [
            "a64-neg-r191c-catch-tail-tcplus8-cnt8",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c07",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c07"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 3, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191c_nop"],
                            ['ldp-post', 29, 30, 31, 2],
                            [movz, 0, 8, 0],
                            ['ldr-x', 9, 28, 208],
                            [cbz, 9, "rt_unwind_return"],
                            [movz, 16, 1, 0],
                            ['str-x', 16, 28, 216],
                            ['add-i', 12, 28, 8],
                            [movz, 13, 8, 0],
                            ['str-x', 13, 12, 208],
                            ['ldr-x', 16, 9, 8],
                            ['str-x', 16, 28, 224],
                            ['ldr-x', 16, 9, 0],
                            ['str-x', 16, 28, 208],
                            ['ldp-off', 29, 16, 9, 1],
                            ['mov-rr', 31, 16],
                            ['ldr-x', 16, 9, 24],
                            [br, 16]
                        ]
                    ],
                    Nop
                ]
            ],
            "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
        ],
        [
            "a64-neg-r191c-blr-dlv-x1-arity2",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c08",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c08"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stp-off', 20, 19, 31, 0],
                            ['mov-rr', 19, 0],
                            ['mov-rr', 1, 29],
                            [movz, 0, 7, 0],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_r191c_nop"],
                            ['and-bm', 17, 19, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['ldur-x', 17, 19, 12],
                            ['cmp-i', 17, 2],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 19],
                            ['ldur-x', 16, 9, 4],
                            [movz, 0, 7, 0],
                            [blr, 16],
                            [lbl, ".Lx"],
                            ['ldr-x', 16, 28, 224],
                            ['ldp-off', 20, 19, 31, 0],
                            ['add-i', 31, 31, 16],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Nop
                ]
            ],
            "frame/stack/TC pointer passed in x1 to closure call blr"
        ],
        [
            "a64-neg-r191c-blr-dlv-dead-mv-load",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c09",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c09"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stp-off', 20, 19, 31, 0],
                            ['mov-rr', 19, 0],
                            ['mov-rr', 1, 29],
                            [movz, 0, 7, 0],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_r191c_nop"],
                            ['and-bm', 17, 19, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['ldur-x', 17, 19, 12],
                            ['cmp-i', 17, 2],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 19],
                            ['ldur-x', 16, 9, 4],
                            [movz, 0, 7, 0],
                            [blr, 16],
                            [lbl, ".Lx"],
                            ['ldp-off', 20, 19, 31, 0],
                            ['add-i', 31, 31, 16],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Ld"],
                            ['ldr-x', 16, 28, 224],
                            [ret]
                        ]
                    ],
                    Nop
                ]
            ],
            "frame/stack/TC pointer passed in x1 to closure call blr"
        ],
        [
            "a64-neg-r191c-handler-reload-bit8-ldr",
            true,
            MkHdl("xfn_c", [['ldr-x', 4, 31, 8], ['mov-rr', 0, 4], [movz, 1, 7, 0], [bl, "rt_b_cons"]]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-handler-reload-bit8-ldp",
            true,
            MkHdl("xfn_c", [['ldp-off', 5, 4, 31, 0], ['mov-rr', 0, 4], [movz, 1, 7, 0], [bl, "rt_b_cons"]]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-handler-reload-bit8-fp",
            true,
            MkHdl("xfn_c", [['ldr-d', 0, 31, 8], ['fmov-xd', 4, 0], ['mov-rr', 0, 4], [movz, 1, 7, 0], [bl, "rt_b_cons"]]),
            "call-clobbered dead register escapes into an FP/SIMD register"
        ]
    ].

%% Negative AArch64 fixtures (R191c part B): callee-planted pointers in x1..x15, non-argument entry registers x8..x18,
%% `rt_tail_guard` argument forwarding (`x0..x7`), and `x30` (LR) leaks.
% local
% -spec xav_a64_neg_r191c_cases_b() -> list().
xav_a64_neg_r191c_cases_b() ->
    Nop = ["xfn_r191c_n2", 0, 0, nil, [[lbl, "xfn_r191c_n2"], [movz, 0, 7, 0], [ret]]],
    Rd = [
        "xfn_r191c_rd",
        0,
        32,
        true,
        [
            [lbl, "xfn_r191c_rd"],
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            [movz, 1, 7, 0],
            [bl, "rt_b_cons"],
            ['ldp-post', 29, 30, 31, 2],
            [ret]
        ]
    ],
    MkF1 = fun(Nm, Reg, SrcIns) -> [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                [
                    Nm,
                    0,
                    32,
                    true,
                    [
                        [lbl, Nm],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        [movz, Reg, 0, 0],
                        [movz, 0, 7, 0],
                        [bl, "xfn_c_lk"],
                        ['mov-rr', 0, Reg],
                        [movz, 1, 7, 0],
                        [bl, "rt_b_cons"],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ],
                ["xfn_c_lk", 0, 32, true, [[lbl, "xfn_c_lk"], SrcIns, [movz, 0, 7, 0], [ret]]]
            ]
        ] end,
    MkF2 = fun(Nm_1, Reg_1) -> [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                [
                    Nm_1,
                    0,
                    32,
                    true,
                    [
                        [lbl, Nm_1],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['mov-rr', Reg_1, 29],
                        [movz, 0, 7, 0],
                        [bl, "xfn_c_r2"],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ],
                [
                    "xfn_c_r2",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_c_r2"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['mov-rr', 0, Reg_1],
                        [movz, 1, 7, 0],
                        [bl, "rt_b_cons"],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ]
            ]
        ] end,
    [
        [
            "a64-neg-r191c-callee-x29-in-x3",
            true,
            MkF1("xfn_c10", 3, ['mov-rr', 3, 29]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-sp-in-x3",
            true,
            MkF1("xfn_c11", 3, ['mov-rr', 3, 31]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-tc-in-x3",
            true,
            MkF1("xfn_c12", 3, ['add-i', 3, 28, 0]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-x29-in-x8",
            true,
            MkF1("xfn_c13", 8, ['mov-rr', 8, 29]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-x29-in-x15",
            true,
            MkF1("xfn_c14", 15, ['mov-rr', 15, 29]),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-callee-x29-in-x1-ret",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c15",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c15"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 1, 0, 0],
                            [movz, 0, 7, 0],
                            [bl, "xfn_c15l"],
                            ['mov-rr', 0, 1],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_c15l", 0, 32, true, [[lbl, "xfn_c15l"], ['mov-rr', 1, 29], [movz, 0, 7, 0], [ret]]]
                ]
            ],
            "ret returns a call-clobbered dead register in x0"
        ],
        [
            "a64-neg-r191c-callee-x29-in-x3-store",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c16",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c16"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stp-off', 20, 19, 31, 0],
                            ['mov-rr', 19, 0],
                            [movz, 3, 0, 0],
                            [movz, 0, 7, 0],
                            [bl, "xfn_c16l"],
                            ['str-x', 3, 19, 8],
                            ['ldp-off', 20, 19, 31, 0],
                            ['add-i', 31, 31, 16],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_c16l", 0, 32, true, [[lbl, "xfn_c16l"], ['mov-rr', 3, 29], [movz, 0, 7, 0], [ret]]]
                ]
            ],
            "forbidden store of call-clobbered dead register to memory"
        ],
        [
            "a64-neg-r191c-entry-x8-cons",
            true,
            MkF2("xfn_c17", 8),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-entry-x10-cons",
            true,
            MkF2("xfn_c18", 10),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-entry-x15-cons",
            true,
            MkF2("xfn_c19", 15),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-root-entry-x18-cons",
            true,
            xav_a64_dump(
                "xfn_c20",
                [
                    [lbl, "xfn_c20"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['mov-rr', 0, 18],
                    [movz, 1, 7, 0],
                    [bl, "rt_b_cons"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-tailguard-x29",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c21",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c21"],
                            ['adr-lbl', 10, "xfn_r191c_rd"],
                            [movz, 11, 1, 0],
                            ['mov-rr', 0, 29],
                            [b, "rt_tail_guard"]
                        ]
                    ],
                    Rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-sp",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c22",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c22"],
                            ['adr-lbl', 10, "xfn_r191c_rd"],
                            [movz, 11, 1, 0],
                            ['mov-rr', 0, 31],
                            [b, "rt_tail_guard"]
                        ]
                    ],
                    Rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-tc",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c23",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c23"],
                            ['adr-lbl', 10, "xfn_r191c_rd"],
                            [movz, 11, 1, 0],
                            ['mov-rr', 0, 28],
                            [b, "rt_tail_guard"]
                        ]
                    ],
                    Rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-bl-x29",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c24",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c24"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl', 10, "xfn_r191c_rd"],
                            [movz, 11, 1, 0],
                            ['mov-rr', 0, 29],
                            [bl, "rt_tail_guard"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Rd
                ]
            ],
            "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-cd-dead-x0",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c25",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c25"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 3, 29],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191c_n2"],
                            ['adr-lbl', 10, "xfn_r191c_rd"],
                            [movz, 11, 1, 0],
                            ['mov-rr', 0, 3],
                            [bl, "rt_tail_guard"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Rd,
                    Nop
                ]
            ],
            "call-clobbered dead register passed in x0 to xfn_r191c_rd"
        ],
        [
            "a64-neg-r191c-tailguard-clo-x1-x29",
            true,
            xav_a64_dump(
                "xfn_c26",
                [
                    [lbl, "xfn_c26"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['ldur-x', 17, 0, 12],
                    ['cmp-i', 17, 2],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 10, 9, 4],
                    [movz, 0, 7, 0],
                    ['mov-rr', 1, 29],
                    [movz, 11, 2, 0],
                    [b, "rt_tail_guard"],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "frame/stack/TC pointer passed in x1 to rt_tail_guard"
        ],
        [
            "a64-neg-r191c-tailguard-clo-x1-sp",
            true,
            xav_a64_dump(
                "xfn_c27",
                [
                    [lbl, "xfn_c27"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['ldur-x', 17, 0, 12],
                    ['cmp-i', 17, 2],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 10, 9, 4],
                    [movz, 0, 7, 0],
                    ['mov-rr', 1, 31],
                    [movz, 11, 2, 0],
                    [b, "rt_tail_guard"],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "frame/stack/TC pointer passed in x1 to rt_tail_guard"
        ],
        [
            "a64-neg-r191c-x30-leaf-ret",
            true,
            xav_a64_dump("xfn_c28", [[lbl, "xfn_c28"], ['mov-rr', 0, 30], [ret]]),
            "ret returns a frame/stack/TC pointer in x0"
        ],
        [
            "a64-neg-r191c-x30-direct-cons",
            true,
            xav_a64_dump(
                "xfn_c29",
                [
                    [lbl, "xfn_c29"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['mov-rr', 0, 30],
                    [movz, 1, 7, 0],
                    [bl, "rt_b_cons"],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "frame/stack/TC pointer passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-x30-across-call-cons",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c30",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c30"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 3, 30],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191c_n2"],
                            ['mov-rr', 0, 3],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Nop
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191c-x30-after-bl-ret",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_c31",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_c31"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            [bl, "xfn_r191c_n2"],
                            ['mov-rr', 0, 30],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Nop
                ]
            ],
            "ret returns a frame/stack/TC pointer in x0"
        ]
    ].

%% Negative x86-64 policy fixtures (R191 LOW-4): forged raw immediates to `rt_fatal_str`, `rt_b_format_sexp`, `rt_b_car`,
%% `rt_err_expects`, `rt_err_arity_clo` and `rt_err_i64_val` (both `call` and tail `jmp`).
% -spec xav_pol_neg_r191_low4_cases() -> list().
xav_pol_neg_r191_low4_cases() ->
    [
        [
            "v2-neg-r191-tail-fatal-str",
            true,
            xav_pol_dump(
                "xfn_r191_31",
                0,
                [
                    [0, "xfn_r191_31"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [1, 4, 5],
                    [19, 5],
                    [7, "rt_fatal_str"]
                ]
            ),
            "non-user-callable runtime routine: rt_fatal_str"
        ],
        [
            "v2-neg-r191-tail-format-sexp",
            true,
            xav_pol_dump(
                "xfn_r191_32",
                0,
                [
                    [0, "xfn_r191_32"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [1, 4, 5],
                    [19, 5],
                    [7, "rt_b_format_sexp"]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_b_format_sexp"
        ],
        [
            "v2-neg-r191-tail-car-raw",
            true,
            xav_pol_dump(
                "xfn_r191_33",
                0,
                [
                    [0, "xfn_r191_33"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [1, 4, 5],
                    [19, 5],
                    [7, "rt_b_car"]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_b_car"
        ],
        [
            "v2-neg-r191-call-car-raw",
            true,
            xav_pol_dump(
                "xfn_r191_34",
                0,
                [
                    [0, "xfn_r191_34"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [9, "rt_b_car"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "raw/unboxed value passed in rdi to rt_b_car"
        ],
        [
            "v2-neg-r191-err-expects-forged",
            true,
            xav_pol_dump(
                "xfn_r191_35",
                0,
                [
                    [0, "xfn_r191_35"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [4, 7, 4194306],
                    [4, 6, 4194306],
                    [9, "rt_err_expects"]
                ]
            ),
            "non-user-callable runtime routine: rt_err_expects"
        ],
        [
            "v2-neg-r191-err-arity-clo-rsp",
            true,
            xav_pol_dump(
                "xfn_r191_36",
                0,
                [[0, "xfn_r191_36"], [18, 5], [1, 5, 4], [20, 0], [1, 7, 4], [4, 6, 0], [9, "rt_err_arity_clo"]]
            ),
            "non-user-callable runtime routine: rt_err_arity_clo"
        ],
        [
            "v2-neg-r191-err-i64-val-raw",
            true,
            xav_pol_dump(
                "xfn_r191_37",
                0,
                [[0, "xfn_r191_37"], [18, 5], [1, 5, 4], [20, 0], [4, 7, 4194309], [9, "rt_err_i64_val"]]
            ),
            "raw/unboxed value passed in rdi to rt_err_i64_val"
        ]
    ].

%% Negative AArch64 fixtures (R191d HIGH-1 & HIGH-2 & LOW-2/3): MV publication obligation stickiness across calls,
%% count re-stores, tail transfers, fps-without-fr relay, post-forward lane overwrites, unaligned `ldp-off` reloads of
%% own-stack `cd`-dead spills, FP stores to `[x28 + 224]`, and Tier A cross-unit dead-lane calls.
% -spec xav_a64_neg_r191d_cases_a() -> list().
xav_a64_neg_r191d_cases_a() ->
    Pub = [
        "xfn_d_pub",
        0,
        32,
        true,
        [
            [lbl, "xfn_d_pub"],
            [movz, 0, 7, 0],
            [movz, 1, 7, 0],
            [movz, 2, 7, 0],
            [movz, 3, 7, 0],
            [movz, 4, 7, 0],
            [movz, 5, 7, 0],
            [movz, 6, 7, 0],
            [movz, 7, 7, 0],
            [movz, 16, 8, 0],
            ['str-x', 16, 28, 216],
            ['str-x', 29, 28, 224],
            [ret]
        ]
    ],
    Pl = [
        "xfn_d_pl",
        0,
        32,
        true,
        [[lbl, "xfn_d_pl"], ['mov-rr', 1, 29], ['mov-rr', 3, 29], [movz, 0, 7, 0], [ret]]
    ],
    [
        [
            "a64-neg-r191d-mv-fps-nofr-relay",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d01",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d01"],
                            ['stp-pre', 29, 30, 31, -2],
                            [bl, "xfn_d_pub"],
                            ['mov-rr', 1, 29],
                            [movz, 0, 7, 0],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pub
                ]
            ],
            "call before frame pointer x29 is set up"
        ],
        [
            "a64-neg-r191d-mv-count-restore",
            true,
            xav_a64_dump(
                "xfn_d02",
                [
                    [lbl, "xfn_d02"],
                    [movz, 16, 1, 0],
                    ['str-x', 16, 28, 216],
                    ['str-x', 29, 28, 224],
                    [movz, 16, 8, 0],
                    ['str-x', 16, 28, 216],
                    ['mov-rr', 1, 31],
                    [movz, 0, 7, 0],
                    [ret]
                ]
            ),
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191d-mv-pub-then-bl",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d03",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d03"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 9, 29, 0],
                            ['str-x', 9, 28, 224],
                            [movz, 0, 7, 0],
                            [bl, "xfn_d_pl"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pl
                ]
            ],
            "ret returns a call-clobbered dead register in x1"
        ],
        [
            "a64-neg-r191d-mv-badpub-then-bl",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d04",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d04"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 6, 29],
                            ['ldr-x', 5, 6, 0],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 28, 216],
                            ['str-x', 5, 28, 224],
                            [movz, 0, 7, 0],
                            [bl, "xfn_d_pl"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pl
                ]
            ],
            "ret returns after unverified multi-value marker [x28 + 224] publication"
        ],
        [
            "a64-neg-r191d-mv-pub-then-tail",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d05",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d05"],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 28, 216],
                            ['str-x', 29, 28, 224],
                            [b, "xfn_d_pl"]
                        ]
                    ],
                    Pl
                ]
            ],
            "tail branch to xfn_d_pl after unchecked multi-value marker [x28 + 224] publication"
        ],
        [
            "a64-neg-r191d-mv-fwd-then-overwrite",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d06",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d06"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_d_pub"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [bcond, "ne", ".Lnf"],
                            ['ldr-x', 9, 29, 0],
                            ['str-x', 9, 28, 224],
                            ['mov-rr', 1, 29],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lnf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pub
                ]
            ],
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191d-unaligned-ldp-cd",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d07",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d07"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            [movz, 7, 7, 0],
                            ['stur-x', 7, 29, -24],
                            ['stur-x', 7, 29, -8],
                            ['stur-x', 7, 29, -32],
                            [movz, 0, 7, 0],
                            [bl, "xfn_d_pl"],
                            ['stur-x', 3, 29, -16],
                            ['sub-i', 5, 29, 20],
                            ['ldp-off', 1, 2, 5, 0],
                            ['mov-rr', 0, 1],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pl
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191d-strd-mv-marker",
            true,
            xav_a64_dump(
                "xfn_d08",
                [
                    [lbl, "xfn_d08"],
                    [movz, 5, 7, 0],
                    ['fmov-dx', 0, 5],
                    ['str-d', 0, 28, 224],
                    [movz, 0, 7, 0],
                    [ret]
                ]
            ),
            "forbidden non-qword-GPR store to MV count/marker [x28 + 224]"
        ],
        [
            "a64-neg-r191d-tier-a-cross-unit-dlv",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d09",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d09"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_d_pub"],
                            ['ldp-off', 17, 16, 28, 27],
                            [movz, 0, 7, 0],
                            [bl, "xfn:ext_other"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pub
                ]
            ],
            "call-clobbered dead register passed in x1 to xfn:ext_other"
        ]
    ].

%% Negative AArch64 fixtures (R191d MED-2 & LOW-1 mutant killers): cross-call static-label taint (`xstr`, code label,
%% FP `d1` round trip, identity-function laundering) plus pins killing Mg (`x30` in `all-ptr-mask`), Ml (own-stack
%% `cd` spill marking), and Mq (publisher call clearing `mv-clean`).
% -spec xav_a64_neg_r191d_cases_b() -> list().
xav_a64_neg_r191d_cases_b() ->
    Pub = [
        "xfn_d_pub2",
        0,
        32,
        true,
        [
            [lbl, "xfn_d_pub2"],
            [movz, 0, 7, 0],
            [movz, 1, 7, 0],
            [movz, 2, 7, 0],
            [movz, 3, 7, 0],
            [movz, 4, 7, 0],
            [movz, 5, 7, 0],
            [movz, 6, 7, 0],
            [movz, 7, 7, 0],
            [movz, 16, 8, 0],
            ['str-x', 16, 28, 216],
            ['str-x', 29, 28, 224],
            [ret]
        ]
    ],
    Pl = ["xfn_d_pl2", 0, 32, true, [[lbl, "xfn_d_pl2"], ['mov-rr', 1, 29], [movz, 0, 7, 0], [ret]]],
    [
        [
            "a64-neg-r191d-sa-callee-literal-store",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d10",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d10"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_d10a"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_d10a", 0, 32, true, [[lbl, "xfn_d10a"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191d-sa-callee-code-store",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d11",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d11"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_d11a"],
                            [movz, 5, 7, 0],
                            ['str-x', 5, 0, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_d11a", 0, 32, true, [[lbl, "xfn_d11a"], ['adr-lbl', 0, "xfn_d11"], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191d-sa-callee-fp-d1-store",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d12",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d12"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_d12a"],
                            ['fmov-xd', 4, 1],
                            [movz, 5, 7, 0],
                            ['str-x', 5, 4, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_d12a",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_d12a"], ['adr-lbl', 2, "xfn_d12"], ['fmov-dx', 1, 2], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x4"
        ],
        [
            "a64-neg-r191d-sa-id-launder-store",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d13",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d13"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_d13_id"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_d13_id", 0, 32, true, [[lbl, "xfn_d13_id"], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191d-x30-fmov-mg",
            true,
            xav_a64_dump("xfn_d14", [[lbl, "xfn_d14"], ['fmov-dx', 0, 30], ['fmov-xd', 0, 0], [ret]]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        [
            "a64-neg-r191d-cd-own-spill-reload-ml",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d15",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d15"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            [movz, 0, 7, 0],
                            [bl, "xfn_d_pl2"],
                            ['stur-x', 3, 29, -16],
                            ['ldur-x', 0, 29, -16],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pl
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ],
        [
            "a64-neg-r191d-pub-clears-mvclean-mq",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_d16",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_d16"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [movz, 0, 7, 0],
                            [bl, "xfn_d_pub2"],
                            [movz, 0, 7, 0],
                            [bl, "xfn_d_pl2"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            ['mov-rr', 0, 1],
                            [movz, 1, 7, 0],
                            [bl, "rt_b_cons"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pub,
                    Pl
                ]
            ],
            "call-clobbered dead register passed in x0 to rt_b_cons"
        ]
    ].

%% Positive AArch64 fixtures (R191d): clean verified MV forward (writing clean x0 only) and clean static-literal read
%% across a call return.
% -spec xav_a64_r191d_pos_cases() -> list().
xav_a64_r191d_pos_cases() ->
    [
        [
            "a64-pos-r191d-mv-fwd-clean",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_dp01",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_dp01"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_dp01g"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [bcond, "ne", ".Lnf"],
                            ['ldr-x', 9, 29, 0],
                            ['str-x', 9, 28, 224],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lnf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_dp01g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_dp01g"],
                            [movz, 0, 7, 0],
                            [movz, 1, 7, 0],
                            [movz, 2, 7, 0],
                            [movz, 3, 7, 0],
                            [movz, 4, 7, 0],
                            [movz, 5, 7, 0],
                            [movz, 6, 7, 0],
                            [movz, 7, 7, 0],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 28, 216],
                            ['str-x', 29, 28, 224],
                            [ret]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191d-sa-callee-literal-read",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_dp02",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_dp02"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_dp02a"],
                            ['ldur-x', 0, 0, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_dp02a", 0, 32, true, [[lbl, "xfn_dp02a"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]]]
                ]
            ]
        ]
    ].

%% Negative AArch64 fixtures (R191e LOW-2 mutant killers & MED-1): MV forward tail/count/join/blr pins (killing N03,
%% N04, N06, N23), `ubnd` range-check split-rebuild pins (MED-1 / N18), `gp` deref (N20), and `csa` spill reload (N22).
% -spec xav_a64_neg_r191e_cases_a() -> list().
xav_a64_neg_r191e_cases_a() ->
    Pub = [
        "xfn_e_pub",
        0,
        32,
        true,
        [
            [lbl, "xfn_e_pub"],
            [movz, 0, 7, 0],
            [movz, 1, 7, 0],
            [movz, 2, 7, 0],
            [movz, 3, 7, 0],
            [movz, 4, 7, 0],
            [movz, 5, 7, 0],
            [movz, 6, 7, 0],
            [movz, 7, 7, 0],
            [movz, 16, 8, 0],
            ['str-x', 16, 28, 216],
            ['str-x', 29, 28, 224],
            [ret]
        ]
    ],
    [
        [
            "a64-neg-r191e-mv-fwd-tail-n03",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e01",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e01"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_e_pub"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [bcond, "ne", ".Lnf"],
                            ['ldr-x', 9, 29, 0],
                            ['str-x', 9, 28, 224],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [b, "xfn_e01t"],
                            [lbl, ".Lnf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pub,
                    ["xfn_e01t", 0, 32, true, [[lbl, "xfn_e01t"], ['mov-rr', 1, 29], [movz, 0, 7, 0], [ret]]]
                ]
            ],
            "tail branch to xfn_e01t after unchecked multi-value marker [x28 + 224] publication"
        ],
        [
            "a64-neg-r191e-mv-fwd-cnt-restore-n04",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e02",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e02"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_e_pub"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [bcond, "ne", ".Lnf"],
                            ['ldr-x', 9, 29, 0],
                            ['str-x', 9, 28, 224],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['add-i', 1, 31, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lnf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pub
                ]
            ],
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191e-mv-pub-then-blr-n06",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e03",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e03"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldr-x', 9, 29, 0],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 28, 216],
                            ['str-x', 9, 28, 224],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['ldur-x', 17, 0, 12],
                            ['cmp-i', 17, 1],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [blr, 16],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lx"],
                            [bl, "rt_err_not_num"],
                            [brk, 0]
                        ]
                    ]
                ]
            ],
            "ret returns a call-clobbered dead register in x1"
        ],
        [
            "a64-neg-r191e-mv-fwd-onearm-join-n23",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e04",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e04"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_e_pub"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [bcond, "ne", ".Lj"],
                            ['ldr-x', 9, 29, 0],
                            ['str-x', 9, 28, 224],
                            [lbl, ".Lj"],
                            ['mov-rr', 1, 29],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Pub
                ]
            ],
            "ret returns a frame/stack/TC pointer in x1"
        ],
        [
            "a64-neg-r191e-ubnd-split-rebuild-n18",
            true,
            xav_a64_dump(
                "xfn_e05",
                [
                    [lbl, "xfn_e05"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    [ubfm, 1, 0, 0, 11],
                    [ubfm, 2, 0, 12, 23],
                    [ubfm, 3, 0, 24, 35],
                    ['cmp-i', 1, 4095],
                    [bcond, "hi", ".Lo"],
                    ['cmp-i', 2, 4095],
                    [bcond, "hi", ".Lo"],
                    ['cmp-i', 3, 4095],
                    [bcond, "hi", ".Lo"],
                    ['orr-r-lsl', 4, 1, 2, 12],
                    ['orr-r-lsl', 4, 4, 3, 24],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 4, -2],
                    [lbl, ".Lo"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x4"
        ],
        [
            "a64-neg-r191e-ubnd-split-csa-n18b",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e06",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e06"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_e06a"],
                            [ubfm, 1, 0, 0, 11],
                            [ubfm, 2, 0, 12, 23],
                            [ubfm, 3, 0, 24, 35],
                            ['cmp-i', 1, 4095],
                            [bcond, "hi", ".Lo"],
                            ['cmp-i', 2, 4095],
                            [bcond, "hi", ".Lo"],
                            ['cmp-i', 3, 4095],
                            [bcond, "hi", ".Lo"],
                            ['orr-r-lsl', 4, 1, 2, 12],
                            ['orr-r-lsl', 4, 4, 3, 24],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 4, -2],
                            [lbl, ".Lo"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_e06a", 0, 32, true, [[lbl, "xfn_e06a"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x4"
        ],
        [
            "a64-neg-r191e-gp-code-deref-n20",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e07",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e07"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_e07a"],
                            ['ldr-x', 1, 0, 0],
                            [movz, 5, 7, 0],
                            ['str-x', 5, 1, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_e07a", 0, 32, true, [[lbl, "xfn_e07a"], ['adr-lbl', 0, "xfn_e07"], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191e-csa-spill-reload-n22",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e08",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e08"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_e08a"],
                            ['sub-i', 31, 31, 16],
                            ['stur-x', 0, 29, -16],
                            ['ldur-x', 1, 29, -16],
                            ['add-i', 31, 31, 16],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_e08a", 0, 32, true, [[lbl, "xfn_e08a"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ]
    ].

%% Negative AArch64 fixtures (R191e MED-2): multi-level and tail-branch identity chains, deref and `rt_call_clo`
%% eligibility of callee-returned static addresses, TC extra-arg identity and roundtrip, `rt_b_car`/`rt_b_cdr`, and
%% downward parameter store.
% -spec xav_a64_neg_r191e_cases_b() -> list().
xav_a64_neg_r191e_cases_b() ->
    SaA = ["xfn_e_sa", 0, 32, true, [[lbl, "xfn_e_sa"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]]],
    IdG = ["xfn_e_idg", 0, 32, true, [[lbl, "xfn_e_idg"], [ret]]],
    [
        [
            "a64-neg-r191e-sa-nested-id-2",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e09",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e09"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_e09f"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_e09f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e09f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_e_idg"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    IdG
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-nested-id-3",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e10",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e10"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_e10f"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_e10f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e10f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_e10f2"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_e10f2",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e10f2"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_e_idg"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    IdG
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-tail-id",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e11",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e11"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_e11f"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_e11f", 0, 32, true, [[lbl, "xfn_e11f"], [b, "xfn_e_idg"]]],
                    IdG
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-csa-deref-store",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e12",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e12"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_e_sa"],
                            ['ldur-x', 1, 0, 6],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    SaA
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191e-sa-csa-load-clo",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e13",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e13"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_e_sa"],
                            ['ldur-x', 0, 0, 6],
                            [movz, 1, 0, 0],
                            [movz, 2, 0, 0],
                            [bl, "rt_call_clo"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    SaA
                ]
            ],
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ],
        [
            "a64-neg-r191e-sa-tc-extra-id",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e14",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e14"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            ['str-x', 0, 28, 512],
                            [bl, "xfn_e14ld"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_e14ld", 0, 32, true, [[lbl, "xfn_e14ld"], ['ldr-x', 0, 28, 512], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-tc-roundtrip",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e15",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e15"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_e15w"],
                            ['ldr-x', 0, 28, 512],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_e15w",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_e15w"], ['adr-lbl-add', 5, "xstr_7", 2], ['str-x', 5, 28, 512], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-rt-car",
            true,
            xav_a64_dump(
                "xfn_e16",
                [
                    [lbl, "xfn_e16"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    [bl, "rt_b_car"],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 0, -2],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-rt-cdr",
            true,
            xav_a64_dump(
                "xfn_e17",
                [
                    [lbl, "xfn_e17"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    [bl, "rt_b_cdr"],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 0, -2],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191e-sa-downward-store",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e18",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e18"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_e18w"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_e18w",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_e18w"], [movz, 5, 7, 0], ['stur-x', 5, 0, -2], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_e18w (stores through parameter)"
        ],
        [
            "a64-neg-r191e-blr-clo-sa-spill-store",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_e19",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_e19"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['and-bm', 16, 0, 0, 2],
                            ['cmp-i', 16, 4],
                            [bcond, "ne", ".Lf"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            [blr, 16],
                            ['stur-x', 0, 29, -8],
                            [movz, 0, 7, 0],
                            ['ldur-x', 1, 29, -8],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, -2],
                            [lbl, ".Lf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    SaA
                ]
            ],
            "forbidden store through static code/data label address x1"
        ]
    ].

%% Positive AArch64 fixtures (R191e MED-1 N19 & LOW-3): exact-constant `ne`/`eq`/`cbz` clearing of `sa-m` and paired
%% spill taint isolation (`stp-off`/`ldp-off`) in call summaries.
% -spec xav_a64_r191e_pos_cases() -> list().
xav_a64_r191e_pos_cases() ->
    [
        [
            "a64-pos-r191e-sa-ne-const-clear-n19",
            true,
            xav_a64_dump(
                "xfn_ep01",
                [
                    [lbl, "xfn_ep01"],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    ['cmp-i', 0, 0],
                    [bcond, "ne", ".Lo"],
                    ['add-r', 4, 1, 0],
                    [movz, 5, 7, 0],
                    ['str-x', 5, 4, 0],
                    [lbl, ".Lo"],
                    [movz, 0, 7, 0],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191e-sa-eq-const-clear",
            true,
            xav_a64_dump(
                "xfn_ep02",
                [
                    [lbl, "xfn_ep02"],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    ['cmp-i', 0, 0],
                    [bcond, "eq", ".Leq"],
                    [b, ".Lo"],
                    [lbl, ".Leq"],
                    ['add-r', 4, 1, 0],
                    [movz, 5, 7, 0],
                    ['str-x', 5, 4, 0],
                    [lbl, ".Lo"],
                    [movz, 0, 7, 0],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191e-sa-cbz-const-clear",
            true,
            xav_a64_dump(
                "xfn_ep03",
                [
                    [lbl, "xfn_ep03"],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    [cbz, 0, ".Lz"],
                    [b, ".Lo"],
                    [lbl, ".Lz"],
                    ['add-r', 4, 1, 0],
                    [movz, 5, 7, 0],
                    ['str-x', 5, 4, 0],
                    [lbl, ".Lo"],
                    [movz, 0, 7, 0],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191e-sa-pair-spill-iso",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_ep04",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_ep04"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [bl, "xfn_ep04f"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, 8],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_ep04f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_ep04f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldur-x', 2, 0, 8],
                            ['sub-i', 31, 31, 16],
                            ['stp-off', 2, 1, 29, -2],
                            ['ldp-off', 2, 1, 29, -2],
                            ['add-i', 31, 31, 16],
                            ['mov-rr', 0, 2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Build a caller-first `n`-deep call chain whose leaf generates a static string address (`xstr_7`), pinning linear
%% worklist convergence and fail-closed deep-chain propagation (R191f MED-3 / LOW-2, kills M08).
% local
% -spec xav_a64_r191f_chain_fns(integer(), integer(), list()) -> list().
xav_a64_r191f_chain_fns(I, N, Acc) ->
    case (I > N) of
        true -> Acc;
        false ->
            Nm = ("xfn_fc_" ++ al_str(I)),
            Nxt = ("xfn_fc_" ++ al_str(al_wrap((I + 1)))),
            Body = case (I =:= N) of
                true -> [[lbl, Nm], ['adr-lbl-add', 0, "xstr_7", 2], [ret]];
                false ->
                    [
                        [lbl, Nm],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        [bl, Nxt],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
            end,
            xav_a64_r191f_chain_fns(al_wrap((I + 1)), N, (Acc ++ [[Nm, 0, 32, true, Body]]))
    end.

%% Negative AArch64 fixtures (R191f MED-1, MED-2, MED-3 part A): FP loads through static addresses, unproven fake
%% vector element store, callee self-param deref, transitive FP filter, TC extra args, and high-half sinks/deref.
% -spec xav_a64_neg_r191f_cases_a() -> list().
xav_a64_neg_r191f_cases_a() ->
    SaA = ["xfn_f_sa", 0, 32, true, [[lbl, "xfn_f_sa"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]]],
    StW = [
        "xfn_f_w",
        0,
        32,
        true,
        [[lbl, "xfn_f_w"], [movz, 5, 7, 0], ['stur-x', 5, 0, -2], [movz, 0, 7, 0], [ret]]
    ],
    [
        [
            "a64-neg-r191f-fp-load-static-base",
            true,
            xav_a64_dump(
                "xfn_f01",
                [
                    [lbl, "xfn_f01"],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    ['ldur-d', 0, 0, 6],
                    ['fmov-xd', 1, 0],
                    [movz, 5, 7, 0],
                    ['str-x', 5, 1, 0],
                    [movz, 0, 7, 0],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191f-fp-load-q-static",
            true,
            xav_a64_dump(
                "xfn_f02",
                [
                    [lbl, "xfn_f02"],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    ['ldr-q', 0, 0, 0],
                    ['fmov-xd', 1, 0],
                    [movz, 5, 7, 0],
                    ['str-x', 5, 1, 0],
                    [movz, 0, 7, 0],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191f-callee-fp-load-static",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f03",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f03"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_f03a"],
                            [movz, 5, 7, 0],
                            ['str-x', 5, 0, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f03a",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_f03a"], ['adr-lbl-add', 1, "xstr_7", 2], ['ldur-d', 0, 1, 6], ['fmov-xd', 0, 0], [ret]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-fake-vec-store-t32",
            true,
            xav_a64_dump(
                "xfn_f04",
                [
                    [lbl, "xfn_f04"],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    [movz, 2, 16, 0],
                    [movz, 1, 0, 0],
                    ['cmp-r-lsl', 1, 2, 3],
                    [bcond, "cs", ".Lo"],
                    ['add-i', 3, 0, 11],
                    [movz, 5, 7, 0],
                    ['str-rx', 5, 3, 1, 0],
                    [lbl, ".Lo"],
                    [movz, 0, 7, 0],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191f-callee-param-deref-t1",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f05",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f05"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_f05a"],
                            [movz, 5, 7, 0],
                            ['str-x', 5, 0, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_f05a", 0, 32, true, [[lbl, "xfn_f05a"], ['ldur-x', 0, 0, 6], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-callee-param-store-field-t1c",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f06",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f06"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_f06a"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f06a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f06a"],
                            ['ldur-x', 1, 0, 6],
                            [movz, 5, 7, 0],
                            ['str-x', 5, 1, 0],
                            [movz, 0, 7, 0],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_f06a (stores through parameter)"
        ],
        [
            "a64-neg-r191f-transitive-fp-t2",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f07",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f07"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            ['fmov-dx', 0, 0],
                            [movz, 0, 7, 0],
                            [bl, "xfn_f07m"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f07m",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f07m"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_f07f"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_f07f", 0, 32, true, [[lbl, "xfn_f07f"], ['fmov-xd', 0, 0], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-tc-exact-store-t3",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f08",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f08"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            ['str-x', 0, 28, 512],
                            [movz, 0, 7, 0],
                            [bl, "xfn_f08a"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f08a",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_f08a"], [movz, 1, 7, 0], ['str-x', 1, 28, 520], ['ldr-x', 0, 28, 512], [ret]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-tc-arg-storing-callee-t6",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f09",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f09"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            ['str-x', 0, 28, 512],
                            [movz, 0, 7, 0],
                            [bl, "xfn_f09w"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f09w",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f09w"],
                            ['ldr-x', 1, 28, 512],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, -2],
                            [movz, 0, 7, 0],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in tc to xfn_f09w (stores through parameter)"
        ],
        [
            "a64-neg-r191f-hi-half-storing-callee-t4",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f10",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f10"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['and-bm', 16, 0, 0, 2],
                            ['cmp-i', 16, 4],
                            [bcond, "ne", ".Lf"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            [blr, 16],
                            [bl, "xfn_f_w"],
                            [lbl, ".Lf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    SaA,
                    StW
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_f_w (stores through parameter)"
        ],
        [
            "a64-neg-r191f-hi-half-direct-store-m16",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f11",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f11"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['and-bm', 16, 0, 0, 2],
                            ['cmp-i', 16, 4],
                            [bcond, "ne", ".Lf"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            [blr, 16],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [lbl, ".Lf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    SaA
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-hi-half-deref-store-t5",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f12",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f12"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['and-bm', 16, 0, 0, 2],
                            ['cmp-i', 16, 4],
                            [bcond, "ne", ".Lf"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            [blr, 16],
                            ['ldur-x', 1, 0, 6],
                            [movz, 5, 7, 0],
                            ['str-x', 5, 1, 0],
                            [lbl, ".Lf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    SaA
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191f-hi-half-load-clo-t5b",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f13",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f13"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['and-bm', 16, 0, 0, 2],
                            ['cmp-i', 16, 4],
                            [bcond, "ne", ".Lf"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            [blr, 16],
                            ['ldur-x', 0, 0, 6],
                            [movz, 1, 0, 0],
                            [movz, 2, 0, 0],
                            [bl, "rt_call_clo"],
                            [lbl, ".Lf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    SaA
                ]
            ],
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ]
    ].

%% Negative AArch64 fixtures (R191f MED-3 part B & LOW-1 mutant killers): `cs` bound-check laundering, MV-root TC
%% roundtrip, 2-level downward sink (M06), indirect closure sink (t26), callee own-literal deref (M01/M01b), FP
%% preservation across non-FP call (M17), FP arg downward sink (M19), `ldp` high-half preservation (M22), and 20-deep
%% caller-first chain (t8 / M08).
% -spec xav_a64_neg_r191f_cases_b() -> list().
xav_a64_neg_r191f_cases_b() ->
    SaA = ["xfn_fb_sa", 0, 32, true, [[lbl, "xfn_fb_sa"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]]],
    [
        [
            "a64-neg-r191f-cs-index-launder-t9",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f14",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f14"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_f14a"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f14a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f14a"],
                            ['cmp-r-lsl', 0, 1, 3],
                            [bcond, "cs", ".Lo"],
                            [ret],
                            [lbl, ".Lo"],
                            [movz, 0, 7, 0],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-mv-root-tc-roundtrip-t12",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f15",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f15"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_f15w"],
                            ['ldr-x', 0, 28, 216],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f15w",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_f15w"], ['adr-lbl-add', 5, "xstr_7", 2], ['str-x', 5, 28, 216], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-two-level-sink-m06",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f16",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f16"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_f16m"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f16m",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f16m"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_f16w"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f16w",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_f16w"], [movz, 5, 7, 0], ['stur-x', 5, 0, -2], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_f16m (stores through parameter)"
        ],
        [
            "a64-neg-r191f-indirect-sink-t26",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f17",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f17"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl', 0, "xfn_f17w"],
                            [movz, 1, 1, 0],
                            [movz, 2, 0, 0],
                            [movz, 3, 7, 0],
                            [bl, "rt_alloc_clo"],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lf"],
                            ['ldur-x', 17, 0, 12],
                            ['cmp-i', 17, 1],
                            [bcond, "ne", ".Lf"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [blr, 16],
                            [lbl, ".Lf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f17w",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_f17w"], [movz, 5, 7, 0], ['stur-x', 5, 0, -2], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x0 to closure call blr (stores through parameter)"
        ],
        [
            "a64-neg-r191f-callee-deref-own-lit-m01",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f18",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f18"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_f18a"],
                            [movz, 5, 7, 0],
                            ['str-x', 5, 0, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f18a",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_f18a"], ['adr-lbl-add', 1, "xstr_7", 2], ['ldur-x', 0, 1, 6], [ret]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-callee-ldr-rx-lit-m01b",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f19",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f19"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_f19a"],
                            [movz, 5, 7, 0],
                            ['str-x', 5, 0, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f19a",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_f19a"], ['adr-lbl-add', 1, "xstr_7", 2], [movz, 2, 0, 0], ['ldr-rx', 0, 1, 2, 0], [ret]]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-fp-survives-nonfp-call-m17",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f20",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f20"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            ['fmov-dx', 1, 0],
                            [movz, 0, 7, 0],
                            [bl, "xfn_f20c"],
                            ['fmov-xd', 1, 1],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_f20c", 0, 32, true, [[lbl, "xfn_f20c"], [movz, 0, 7, 0], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191f-fp-arg-storing-callee-m19",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f21",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f21"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            ['fmov-dx', 0, 0],
                            [movz, 0, 7, 0],
                            [bl, "xfn_f21w"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f21w",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f21w"],
                            ['fmov-xd', 1, 0],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, -2],
                            [movz, 0, 7, 0],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in fp to xfn_f21w (stores through parameter)"
        ],
        [
            "a64-neg-r191f-ldp-keeps-hi-taint-m22",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f22",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f22"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            [movz, 2, 7, 0],
                            ['stp-off', 2, 2, 29, -2],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lf"],
                            ['ldur-x', 17, 0, 12],
                            ['cmp-i', 17, 0],
                            [bcond, "ne", ".Lf"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            [blr, 16],
                            ['ldp-off', 2, 3, 29, -2],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [lbl, ".Lf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    SaA
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-chain20-callerfirst-t8",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                al_cons([
                    "xfn_f23",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_f23"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        [bl, "xfn_fc_1"],
                        [movz, 5, 7, 0],
                        ['stur-x', 5, 0, -2],
                        [movz, 0, 7, 0],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ], xav_a64_r191f_chain_fns(1, 20, nil))
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-cycle-wl-m08",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f24a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f24a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".La"],
                            [bl, "xfn_f24b"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".La"],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f24b",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f24b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lb"],
                            [bl, "xfn_f24a"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lb"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_f24",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f24"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_f24b"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191f-hi-spill-reload-m16",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_f25",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_f25"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lf"],
                            ['ldur-x', 17, 0, 12],
                            ['cmp-i', 17, 0],
                            [bcond, "ne", ".Lf"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            [blr, 16],
                            [movz, 2, 7, 0],
                            ['stur-x', 2, 29, -8],
                            ['stur-w', 0, 29, -8],
                            [movz, 0, 7, 0],
                            ['ldur-x', 1, 29, -8],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, -2],
                            [lbl, ".Lf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    SaA
                ]
            ],
            "forbidden store through static code/data label address x1"
        ]
    ].

%% Positive AArch64 fixtures (R191f LOW-1 M12/M13 killers & MED-2 precision): `rt_w1d_vec_writable` `cbz` taint
%% clearing in both main and summary passes, and `:ok`/`:err` MV-discriminant clearing.
% -spec xav_a64_r191f_pos_cases() -> list().
xav_a64_r191f_pos_cases() ->
    [
        [
            "a64-pos-r191f-wr-drop-m12",
            true,
            xav_a64_dump(
                "xfn_fp01",
                [
                    [lbl, "xfn_fp01"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-x', 19, 29, -8],
                    ['adr-lbl-add', 19, "xstr_7", 2],
                    ['sub-i', 0, 19, 5],
                    [bl, "rt_w1d_vec_writable"],
                    [cbz, 0, ".Lo"],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 19, 8],
                    [lbl, ".Lo"],
                    [movz, 0, 7, 0],
                    ['ldur-x', 19, 29, -8],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191f-sum-wr-cbz-m13",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_fp02",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_fp02"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_fp02a"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, 8],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_fp02a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_fp02a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stur-x', 19, 29, -8],
                            ['adr-lbl-add', 19, "xstr_7", 2],
                            ['sub-i', 0, 19, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbnz, 0, ".Lok"],
                            [movz, 0, 7, 0],
                            ['ldur-x', 19, 29, -8],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lok"],
                            ['mov-rr', 0, 19],
                            ['ldur-x', 19, 29, -8],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191f-mv-ok-err-disc",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_fp03",
                        0,
                        32,
                        nil,
                        [
                            [lbl, "xfn_fp03"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_fp03a"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            [movz, 16, 101, 0],
                            ['cmp-r', 0, 16],
                            [bcond, "ne", ".Le"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, 8],
                            [lbl, ".Le"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_fp03a",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_fp03a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lerr"],
                            [movz, 0, 101, 0],
                            [movz, 1, 16, 0],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lerr"],
                            [movz, 0, 100, 0],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Build the 400-slot shift-loop body (descending `399->400 .. 0->1`) that exhausts per-function summary fuel (`x03`).
% local
% -spec xav_a64_r191g_shift_body(integer(), integer(), list()) -> list().
xav_a64_r191g_shift_body(K, Lim, Acc) ->
    case (K >= Lim) of
        true -> Acc;
        false ->
            xav_a64_r191g_shift_body(
                al_wrap((K + 1)),
                Lim,
                [['ldr-x', 3, 31, al_wrap((K * 8))] | al_cons(['str-x', 3, 31, al_wrap((al_wrap((K + 1)) * 8))], Acc)]
            )
    end.

%% Build the zero-init prefix of the 400-slot shift-loop function (`x03`).
% local
% -spec xav_a64_r191g_shift_init(integer(), list()) -> list().
xav_a64_r191g_shift_init(K, Acc) ->
    case (K < 0) of
        true -> Acc;
        false -> xav_a64_r191g_shift_init(al_wrap((K - 1)), al_cons(['str-x', 31, 31, al_wrap((K * 8))], Acc))
    end.

%% Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string "hello")` (5 B) and `(imap (fn fname) (0 0 main 0 N))`.
% local
% -spec xav_a64_r191g_v2_xstr_dump(string(), list(), integer()) -> list().
xav_a64_r191g_v2_xstr_dump(Fname, Insts, AdrIdx) ->
    N = xav_list_len(Insts),
    [
        'xa-air-a64-mir-dump-v2',
        "a64-test",
        nil,
        [
            'air-module',
            m,
            [data, str_0, string, "hello"],
            [
                func,
                al_sym(Fname),
                [[a, val], [b, val]],
                '->',
                [val],
                [attrs],
                [block, b0, [[a, val], [b, val]], ['=', [v0, val], ['h.const', [data, str_0]]], [ret, v0]]
            ]
        ],
        [
            [
                Fname,
                0,
                32,
                true,
                Insts,
                nil,
                [
                    ev,
                    1,
                    [
                        'csp-v1',
                        0,
                        -1,
                        [imap, [fn, al_sym(Fname)], [0, 0, main, 0, al_wrap((N - 1))], [0, 1, main, al_wrap((N - 1)), N]],
                        [def],
                        [use],
                        [calls]
                    ],
                    [
                        'tier2-v1',
                        [sig, [params, val, val], [rets, val], legacy],
                        [layout, [0, val, gpr, 0], [1, val, gpr, 1]],
                        0,
                        0,
                        ['entry-copy', 0, 0],
                        [calls]
                    ]
                ]
            ]
        ]
    ].

%% Negative AArch64 fixtures (R191g MED-1..MED-3): bounded RO literal OOB/v1/launder, stale marker clobbers, self-recursion.
% -spec xav_a64_neg_r191g_cases_a() -> list().
xav_a64_neg_r191g_cases_a() ->
    [
        [
            "a64-neg-r191g-med1-v2-oob-rb",
            true,
            xav_a64_r191g_v2_xstr_dump(
                "xfn_g1a",
                [
                    [lbl, "xfn_g1a"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    ['cmp-i', 1, 6],
                    [bcond, "cs", ".Le"],
                    ['ldr-rb', 2, 0, 1, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 2, 0],
                    [lbl, ".Le"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ],
                3
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191g-med1-v2-oob-ldrd",
            true,
            xav_a64_r191g_v2_xstr_dump(
                "xfn_g1b",
                [
                    [lbl, "xfn_g1b"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    ['ldr-d', 0, 0, 0],
                    ['fmov-xd', 2, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 2, 0],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ],
                3
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191g-med1-v2-oob-ldrrx",
            true,
            xav_a64_r191g_v2_xstr_dump(
                "xfn_g1c",
                [
                    [lbl, "xfn_g1c"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    [movz, 2, 4000, 0],
                    ['ldr-rx', 1, 0, 2, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 1, -2],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ],
                3
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-med1-v1-u1-ldrd",
            true,
            xav_a64_dump(
                "xfn_g1d",
                [
                    [lbl, "xfn_g1d"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    ['add-i', 0, 0, 14],
                    ['ldr-d', 0, 0, 4000],
                    ['fmov-xd', 1, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 1, -2],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-med1-v1-u2-ldrrx",
            true,
            xav_a64_dump(
                "xfn_g1e",
                [
                    [lbl, "xfn_g1e"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    ['add-i', 0, 0, 14],
                    [movz, 2, 4000, 0],
                    ['ldr-rx', 1, 0, 2, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 1, -2],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-med1-v1-u3-callee",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_g1f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_g1f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_g1fc"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_g1fc",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_g1fc"],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            ['add-i', 1, 1, 14],
                            [movz, 2, 4000, 0],
                            ['ldr-rx', 0, 1, 2, 0],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-med2-sp-clobber",
            true,
            xav_a64_dump(
                "xfn_g2a",
                [
                    [lbl, "xfn_g2a"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    ['adr-lbl', 1, "xba_dfk_3"],
                    ['stur-x', 1, 29, -16],
                    ['adr-lbl-add', 2, "xstr_9", 2],
                    ['stur-x', 2, 31, 16],
                    ['ldur-x', 1, 29, -16],
                    ['ldr-d', 0, 1, 0],
                    ['fmov-xd', 3, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 3, -2],
                    ['add-i', 31, 31, 32],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191g-med2-stp-sp-clobber",
            true,
            xav_a64_dump(
                "xfn_g2b",
                [
                    [lbl, "xfn_g2b"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    ['adr-lbl', 1, "xba_dfk_3"],
                    ['stur-x', 1, 29, -16],
                    ['adr-lbl-add', 2, "xstr_9", 2],
                    ['stp-off', 2, 2, 31, 2],
                    ['ldur-x', 1, 29, -16],
                    ['ldr-d', 0, 1, 0],
                    ['fmov-xd', 3, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 3, -2],
                    ['add-i', 31, 31, 32],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191g-med2-unaligned-clobber",
            true,
            xav_a64_dump(
                "xfn_g2c",
                [
                    [lbl, "xfn_g2c"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    ['adr-lbl', 1, "xba_dfk_3"],
                    ['stur-x', 1, 29, -16],
                    ['adr-lbl-add', 2, "xstr_9", 2],
                    ['stur-x', 2, 29, -20],
                    ['ldur-x', 1, 29, -16],
                    ['ldr-d', 0, 1, 0],
                    ['fmov-xd', 3, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 3, -2],
                    ['add-i', 31, 31, 32],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191g-med2-fp-store-clobber",
            true,
            xav_a64_dump(
                "xfn_g2d",
                [
                    [lbl, "xfn_g2d"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    ['adr-lbl', 1, "xba_dfk_3"],
                    ['stur-x', 1, 29, -16],
                    ['adr-lbl-add', 2, "xstr_9", 2],
                    ['fmov-dx', 1, 2],
                    ['stur-d', 1, 29, -16],
                    ['ldur-x', 1, 29, -16],
                    ['ldr-d', 0, 1, 0],
                    ['fmov-xd', 3, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 3, -2],
                    ['add-i', 31, 31, 32],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191g-med3-selfrec-ret-w2",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_g3a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_g3a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['adr-lbl-add', 2, "xstr_7", 2],
                            [movz, 1, 1, 0],
                            [bl, "xfn_g3af"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_g3af",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_g3af"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 1, ".Lb"],
                            ['mov-rr', 0, 2],
                            [movz, 1, 0, 0],
                            [bl, "xfn_g3af"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lb"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-med3-selfrec-sink-w4",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_g3b",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_g3b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['adr-lbl-add', 2, "xstr_7", 2],
                            [movz, 1, 1, 0],
                            [movz, 3, 1, 0],
                            [bl, "xfn_g3bf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_g3bf",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_g3bf"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 1, ".Lb"],
                            ['mov-rr', 0, 2],
                            [movz, 1, 0, 0],
                            [bl, "xfn_g3bf"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lb"],
                            [movz, 5, 7, 0],
                            [cbz, 3, ".Lc"],
                            ['stur-x', 5, 0, -2],
                            [lbl, ".Lc"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x2 to xfn_g3bf (stores through parameter)"
        ]
    ].

%% Negative AArch64 fixtures (R191g MED-4 + LOW-1): rt_b_funcall writing closure, X02/X03/X05/X06/X08/X09/X10/X11/X13 pins.
% -spec xav_a64_neg_r191g_cases_b() -> list().
xav_a64_neg_r191g_cases_b() ->
    X03Fn = ([[lbl, "xfn_gx03f"], ['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31], ['sub-i', 31, 31, 3216]] ++ (xav_a64_r191g_shift_init(400, [[movz, 2, 401, 0], [lbl, ".Lloop"]]) ++ xav_a64_r191g_shift_body(
    0,
    400,
    [
        ['str-x', 0, 31, 0],
        ['sub-i', 2, 2, 1],
        [cbnz, 2, ".Lloop"],
        ['ldr-x', 0, 31, 3200],
        ['add-i', 31, 31, 3216],
        ['ldp-post', 29, 30, 31, 2],
        [ret]
    ]
))),
    [
        [
            "a64-neg-r191g-med4-funcall-wr",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_g4w",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_g4w"], [movz, 5, 7, 0], ['stur-x', 5, 0, -2], [movz, 0, 7, 0], [ret]]
                    ],
                    [
                        "xfn_g4n",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_g4n"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['adr-lbl', 0, "xfn_g4w"],
                            [movz, 1, 1, 0],
                            [movz, 2, 0, 0],
                            [movz, 3, 0, 0],
                            [bl, "rt_alloc_clo"],
                            ['stur-x', 0, 29, -16],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            ['stur-x', 1, 29, -8],
                            [movz, 0, 2, 0],
                            ['sub-i', 1, 29, 16],
                            [bl, "rt_b_funcall"],
                            [movz, 0, 7, 0],
                            ['add-i', 31, 31, 32],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
        ],
        [
            "a64-neg-r191g-low1-x02b-icall",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_gx02h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_gx02h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl', 0, "xfn_gx02w"],
                            [movz, 1, 1, 0],
                            [movz, 2, 0, 0],
                            [movz, 3, 0, 0],
                            [bl, "rt_alloc_clo"],
                            [bl, "xfn_gx02k"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_gx02k",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_gx02k"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['ldur-x', 17, 0, 12],
                            ['cmp-i', 17, 1],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [movz, 0, 7, 0],
                            [blr, 16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lx"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_gx02w", 0, 32, true, [[lbl, "xfn_gx02w"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-low1-x03-fuel",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_gx03h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_gx03h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_gx03f"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_gx03f", 0, 32, true, X03Fn]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_gx03f (stores through parameter)"
        ],
        [
            "a64-neg-r191g-low1-x05-cmpr",
            true,
            xav_a64_dump(
                "xfn_gx05",
                [
                    [lbl, "xfn_gx05"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 1, 5, 0],
                    [movz, 2, 5, 0],
                    ['cmp-r', 1, 2],
                    [bcond, "eq", ".La"],
                    [b, ".Le"],
                    [lbl, ".La"],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 0, -2],
                    [lbl, ".Le"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-low1-x06-disc",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_gx06",
                        0,
                        32,
                        nil,
                        [
                            [lbl, "xfn_gx06"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_gx06a"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            ['adr-lbl-add', 1, "xstr_9", 2],
                            [movz, 16, 101, 0],
                            ['cmp-r', 0, 16],
                            [bcond, "ne", ".Le"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, 8],
                            [lbl, ".Le"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_gx06a",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_gx06a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lerr"],
                            [movz, 0, 101, 0],
                            [movz, 1, 16, 0],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lerr"],
                            [movz, 0, 100, 0],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-low1-x08b-andbm",
            true,
            xav_a64_dump(
                "xfn_gx08",
                [
                    [lbl, "xfn_gx08"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    ['and-bm', 1, 0, 48, 7],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 1, 0],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-low1-x09-sum-andbm",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_gx09",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_gx09"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_gx09c"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_gx09c", 0, 32, true, [[lbl, "xfn_gx09c"], ['and-bm', 0, 0, 48, 7], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191g-low1-x10-sclo-air",
            true,
            [
                'xa-air-a64-mir-dump-v2',
                "a64-test",
                nil,
                [
                    'air-module',
                    m,
                    [
                        func,
                        xfn_gx10w,
                        [[a, val]],
                        '->',
                        [val],
                        [attrs],
                        [block, b0, [[a, val]], ['=', [v0, val], ['h.const', 7]], [ret, v0]]
                    ],
                    [
                        func,
                        xfn_gx10,
                        [[a, val]],
                        '->',
                        [val],
                        [attrs],
                        [block, b0, [[a, val]], ['=', [v0, val], ['h.const', 7]], [ret, v0]]
                    ]
                ],
                [
                    [
                        "xfn_gx10w",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_gx10w"], [movz, 5, 7, 0], ['stur-x', 5, 0, -2], [movz, 0, 7, 0], [ret]],
                        nil,
                        [
                            ev,
                            1,
                            [
                                'csp-v1',
                                0,
                                -1,
                                [imap, [fn, xfn_gx10w], [0, 0, main, 0, 4], [0, 1, main, 4, 5]],
                                [def],
                                [use],
                                [calls]
                            ],
                            [
                                'tier2-v1',
                                [sig, [params, val], [rets, val], legacy],
                                [layout, [0, val, gpr, 0]],
                                0,
                                0,
                                ['entry-copy', 0, 0],
                                [calls]
                            ]
                        ]
                    ],
                    [
                        "xfn_gx10",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_gx10"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['adr-lbl-add', 0, "xclo_gx10w", 4],
                            ['stur-x', 0, 29, -16],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            ['stur-x', 1, 29, -8],
                            [movz, 0, 2, 0],
                            ['sub-i', 1, 29, 16],
                            [bl, "rt_b_funcall"],
                            [movz, 0, 7, 0],
                            ['add-i', 31, 31, 32],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            [
                                'csp-v1',
                                0,
                                4,
                                [imap, [fn, xfn_gx10], [0, 0, main, 0, 15], [0, 1, main, 15, 16]],
                                [def],
                                [use],
                                [calls, [10, [call, "rt_b_funcall"], 0]]
                            ],
                            [
                                'tier2-v1',
                                [sig, [params, val], [rets, val], legacy],
                                [layout, [0, val, gpr, 0]],
                                0,
                                0,
                                ['entry-copy', 0, 0],
                                [calls]
                            ]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
        ],
        [
            "a64-neg-r191g-low1-x11-xstr-idx",
            true,
            xav_a64_r191g_v2_xstr_dump(
                "xfn_gx11",
                [
                    [lbl, "xfn_gx11"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    ['adr-lbl-add', 3, "xstr_9", 2],
                    ['sub-r', 2, 3, 0],
                    ['cmp-i', 2, 5],
                    [bcond, "cs", ".Le"],
                    ['ldr-rb', 1, 0, 2, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 1, -2],
                    [lbl, ".Le"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ],
                3
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191g-low1-x13-non-t5trap",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_gx13",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_gx13"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lf"],
                            ['ldur-x', 17, 0, 12],
                            ['cmp-i', 17, 0],
                            [bcond, "ne", ".Lf"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            [blr, 16],
                            [bl, "xfn_gx13p"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, -2],
                            [lbl, ".Lf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_gx13p", 0, 32, true, [[lbl, "xfn_gx13p"], [ret]]],
                    ["xfn_gx13a", 0, 32, true, [[lbl, "xfn_gx13a"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]]]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ]
    ].

%% Positive AArch64 fixtures (R191g MED-1 + MED-4): bounded `-v2` `xstr_*` read-only load and clean `rt_b_funcall` closure.
% -spec xav_a64_r191g_pos_cases() -> list().
xav_a64_r191g_pos_cases() ->
    [
        [
            "a64-pos-r191g-med1-v2-inbounds",
            true,
            xav_a64_r191g_v2_xstr_dump(
                "xfn_gp1",
                [
                    [lbl, "xfn_gp1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    ['cmp-i', 1, 5],
                    [bcond, "cs", ".Le"],
                    ['ldr-rb', 2, 0, 1, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 2, 0],
                    [lbl, ".Le"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ],
                3
            )
        ],
        [
            "a64-pos-r191g-med4-funcall-clean",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_g4c", 0, 32, true, [[lbl, "xfn_g4c"], [movz, 0, 7, 0], [ret]]],
                    [
                        "xfn_g4p",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_g4p"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['adr-lbl', 0, "xfn_g4c"],
                            [movz, 1, 1, 0],
                            [movz, 2, 0, 0],
                            [movz, 3, 0, 0],
                            [bl, "rt_alloc_clo"],
                            ['stur-x', 0, 29, -16],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            ['stur-x', 1, 29, -8],
                            [movz, 0, 2, 0],
                            ['sub-i', 1, 29, 16],
                            [bl, "rt_b_funcall"],
                            [movz, 0, 7, 0],
                            ['add-i', 31, 31, 32],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Build one CRIT-1 atomic/exclusive store-through-static-label negative fixture for `st-ins`.
% local
% -spec xav_a64_r191h_atomic_neg(string(), string(), list()) -> list().
xav_a64_r191h_atomic_neg(Tag, Fname, StIns) ->
    [
        Tag,
        true,
        xav_a64_dump(
            Fname,
            [
                [lbl, Fname],
                ['stp-pre', 29, 30, 31, -2],
                ['mov-rr', 29, 31],
                ['adr-lbl-add', 3, "xstr_7", 2],
                [movz, 1, 0, 0],
                [movz, 2, 5, 0],
                StIns,
                [movz, 0, 7, 0],
                ['mov-rr', 31, 29],
                ['ldp-post', 29, 30, 31, 2],
                [ret]
            ]
        ),
        "forbidden store through static code/data label address x3"
    ].

%% Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string s)` for a single function.
% local
% -spec xav_a64_r191h_v2_str_dump(string(), string(), list()) -> list().
xav_a64_r191h_v2_str_dump(Fname, S, Insts) ->
    N = xav_list_len(Insts),
    [
        'xa-air-a64-mir-dump-v2',
        "a64-test",
        nil,
        [
            'air-module',
            m,
            [data, str_0, string, S],
            [
                func,
                al_sym(Fname),
                [[a, val], [b, val]],
                '->',
                [val],
                [attrs],
                [block, b0, [[a, val], [b, val]], ['=', [v0, val], ['h.const', [data, str_0]]], [ret, v0]]
            ]
        ],
        [
            [
                Fname,
                0,
                32,
                true,
                Insts,
                nil,
                [
                    ev,
                    1,
                    [
                        'csp-v1',
                        0,
                        -1,
                        [imap, [fn, al_sym(Fname)], [0, 0, main, 0, al_wrap((N - 1))], [0, 1, main, al_wrap((N - 1)), N]],
                        [def],
                        [use],
                        [calls]
                    ],
                    [
                        'tier2-v1',
                        [sig, [params, val, val], [rets, val], legacy],
                        [layout, [0, val, gpr, 0], [1, val, gpr, 1]],
                        0,
                        0,
                        ['entry-copy', 0, 0],
                        [calls]
                    ]
                ]
            ]
        ]
    ].

%% Negative AArch64 fixtures (R191h CRIT-1): all 12 atomic and exclusive store opcodes through a static data label.
% -spec xav_a64_neg_r191h_cases_a() -> list().
xav_a64_neg_r191h_cases_a() ->
    [
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-casal-h", "xfn_h1c1", ['casal-h', 1, 2, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-casal-b", "xfn_h1c2", ['casal-b', 1, 2, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldaddal-w", "xfn_h1c3", ['ldaddal-w', 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldaddal-h", "xfn_h1c4", ['ldaddal-h', 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldaddal-b", "xfn_h1c5", ['ldaddal-b', 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-swpal-w", "xfn_h1c6", ['swpal-w', 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-swpal-h", "xfn_h1c7", ['swpal-h', 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-swpal-b", "xfn_h1c8", ['swpal-b', 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldsetal-w", "xfn_h1c9", ['ldsetal-w', 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-ldclral-w", "xfn_h1c10", ['ldclral-w', 2, 1, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-stlxr-h", "xfn_h1c11", ['stlxr-h', 1, 2, 3]),
        xav_a64_r191h_atomic_neg("a64-neg-r191h-crit1-stlxr-b", "xfn_h1c12", ['stlxr-b', 1, 2, 3])
    ].

%% Negative AArch64 fixtures (R191h MED-1, MED-2, LOW-1, LOW-2, LOW-3): self-add bounds, x1 tag5/nt5, wr-vec, 6 unpinned guards.
% -spec xav_a64_neg_r191h_cases_b() -> list().
xav_a64_neg_r191h_cases_b() ->
    [
        [
            "a64-neg-r191h-med1-selfadd-e2",
            true,
            xav_a64_r191h_v2_str_dump(
                "xfn_he2",
                "hello world!",
                [
                    [lbl, "xfn_he2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    ['and-bm', 1, 1, 0, 7],
                    ['add-i', 1, 1, 4000],
                    ['cmp-i', 1, 4003],
                    [bcond, "cs", ".Le"],
                    ['ldr-rx', 2, 0, 1, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 2, 0],
                    [lbl, ".Le"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191h-med1-selfadd-sum-e3",
            true,
            [
                'xa-air-a64-mir-dump-v2',
                "a64-test",
                nil,
                [
                    'air-module',
                    m,
                    [data, str_0, string, "hello world!"],
                    [
                        func,
                        xfn_he3h,
                        [[a, val], [b, val]],
                        '->',
                        [val],
                        [attrs],
                        [
                            block,
                            b0,
                            [[a, val], [b, val]],
                            ['=', [v0, val], ['h.const', 9]],
                            ['=', [v1, val], [call, [sym, xfn_he3g], v0, v0]],
                            [ret, v1]
                        ]
                    ],
                    [
                        func,
                        xfn_he3g,
                        [[a, val], [b, val]],
                        '->',
                        [val],
                        [attrs],
                        [block, b0, [[a, val], [b, val]], ['=', [v0, val], ['h.const', [data, str_0]]], [ret, v0]]
                    ]
                ],
                [
                    [
                        "xfn_he3h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_he3h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 1, 9, 0],
                            [bl, "xfn_he3g"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, 0],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            [
                                'csp-v1',
                                0,
                                -1,
                                [imap, [fn, xfn_he3h], [0, 0, main, 0, 4], [0, 1, main, 4, 5], [0, 2, main, 5, 11]],
                                [def],
                                [use],
                                [calls, [4, [air, 0, 1, main], 0]]
                            ],
                            [
                                'tier2-v1',
                                [sig, [params, val, val], [rets, val], legacy],
                                [layout, [0, val, gpr, 0], [1, val, gpr, 1]],
                                0,
                                0,
                                ['entry-copy', 0, 0],
                                [calls]
                            ]
                        ]
                    ],
                    [
                        "xfn_he3g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_he3g"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_0", 2],
                            ['add-i', 0, 0, 14],
                            ['and-bm', 1, 1, 0, 7],
                            ['add-i', 1, 1, 4000],
                            ['cmp-i', 1, 4003],
                            [bcond, "cs", ".Lz"],
                            ['ldr-rx', 0, 0, 1, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lz"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            [
                                'csp-v1',
                                0,
                                -1,
                                [imap, [fn, xfn_he3g], [0, 0, main, 0, 17], [0, 1, main, 17, 18]],
                                [def],
                                [use],
                                [calls]
                            ],
                            [
                                'tier2-v1',
                                [sig, [params, val, val], [rets, val], legacy],
                                [layout, [0, val, gpr, 0], [1, val, gpr, 1]],
                                0,
                                0,
                                ['entry-copy', 0, 0],
                                [calls]
                            ]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-r191h-med2-x1-tag5-t3",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_ht3h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_ht3h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_ht3g"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            ['and-bm', 9, 1, 0, 2],
                            ['cmp-i', 9, 5],
                            [bcond, "ne", ".Lskip"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, 3],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_ht3g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_ht3g"],
                            [movz, 0, 7, 0],
                            ['adr-lbl-add', 1, "xstr_7", 5],
                            [movz, 2, 7, 0],
                            [movz, 3, 7, 0],
                            [movz, 4, 7, 0],
                            [movz, 5, 7, 0],
                            [movz, 6, 7, 0],
                            [movz, 7, 7, 0],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 28, 216],
                            ['str-x', 29, 28, 224],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191h-low1-x1-nt5-t1",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_ht1h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_ht1h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_ht1g"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            ['and-bm', 9, 1, 0, 2],
                            ['cmp-i', 9, 5],
                            [bcond, "ne", ".Lskip"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, 3],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_ht1g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_ht1g"],
                            [movz, 0, 7, 0],
                            ['adr-lbl', 1, "xfn_ht1g"],
                            ['add-i', 1, 1, 5],
                            [movz, 2, 7, 0],
                            [movz, 3, 7, 0],
                            [movz, 4, 7, 0],
                            [movz, 5, 7, 0],
                            [movz, 6, 7, 0],
                            [movz, 7, 7, 0],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 28, 216],
                            ['str-x', 29, 28, 224],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-r191h-low2-wr-lsl-scaled-d1",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_hd1h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hd1h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [bl, "xfn_hd1f"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_hd1f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hd1f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 31, 0],
                            ['mov-rr', 19, 0],
                            ['mov-rr', 20, 1],
                            ['sub-i', 0, 19, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbz, 0, ".Lno"],
                            ['ldur-x', 9, 19, 3],
                            ['cmp-r-lsl', 20, 9, 3],
                            [bcond, "cs", ".Lno"],
                            ['add-i', 10, 19, 11],
                            [movz, 11, 7, 0],
                            ['str-rx', 11, 10, 20, 1],
                            [lbl, ".Lno"],
                            ['ldp-off', 19, 20, 31, 0],
                            ['add-i', 31, 31, 32],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hd1f (stores through parameter)"
        ],
        [
            "a64-neg-r191h-low2-wr-ubfm-scaled-d1c",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_hd1ch",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hd1ch"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [bl, "xfn_hd1cf"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_hd1cf",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hd1cf"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 31, 0],
                            ['mov-rr', 19, 0],
                            ['mov-rr', 20, 1],
                            ['sub-i', 0, 19, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbz, 0, ".Lno"],
                            ['ldur-x', 9, 19, 3],
                            [ubfm, 12, 9, 61, 60],
                            ['cmp-r', 20, 12],
                            [bcond, "cs", ".Lno"],
                            ['add-i', 10, 19, 11],
                            [movz, 11, 7, 0],
                            ['str-rx', 11, 10, 20, 1],
                            [lbl, ".Lno"],
                            ['ldp-off', 19, 20, 31, 0],
                            ['add-i', 31, 31, 32],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hd1cf (stores through parameter)"
        ],
        [
            "a64-neg-r191h-low2-wr-stale-v-d2",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_hd2h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hd2h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            [movz, 1, 7, 0],
                            ['adr-lbl-add', 2, "xstr_7", 2],
                            [bl, "xfn_hd2f"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_hd2f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hd2f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 31, 0],
                            ['stp-off', 21, 22, 31, 2],
                            ['mov-rr', 19, 0],
                            ['mov-rr', 20, 1],
                            ['mov-rr', 21, 2],
                            ['sub-i', 0, 19, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbz, 0, ".Lno"],
                            ['add-i', 22, 19, 11],
                            ['sub-i', 0, 20, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbz, 0, ".Lno"],
                            ['mov-rr', 19, 20],
                            ['ldur-x', 9, 19, 3],
                            ['cmp-r', 21, 9],
                            [bcond, "cs", ".Lno"],
                            [movz, 11, 7, 0],
                            ['str-rx', 11, 22, 21, 1],
                            [lbl, ".Lno"],
                            ['ldp-off', 19, 20, 31, 0],
                            ['ldp-off', 21, 22, 31, 2],
                            ['add-i', 31, 31, 32],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x2 to xfn_hd2f (stores through parameter)"
        ],
        [
            "a64-neg-r509-wr-fakelen-elem",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_hp2h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hp2h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [bl, "xfn_hp2f"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_hp2f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hp2f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 31, 0],
                            ['mov-rr', 19, 0],
                            ['mov-rr', 20, 1],
                            ['sub-i', 0, 19, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbz, 0, ".Lno"],
                            ['ldur-x', 9, 19, 3],
                            ['cmp-r', 20, 9],
                            [bcond, "cs", ".Lno"],
                            ['add-i', 10, 19, 11],
                            [movz, 11, 7, 0],
                            ['str-rx', 11, 10, 20, 1],
                            [lbl, ".Lno"],
                            ['ldp-off', 19, 20, 31, 0],
                            ['add-i', 31, 31, 32],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hp2f (stores through parameter)"
        ],
        [
            "a64-neg-r509-wr-fakelen-byte",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_hp3h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hp3h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [bl, "xfn_hp3f"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_hp3f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hp3f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 31, 0],
                            ['mov-rr', 19, 0],
                            ['mov-rr', 20, 1],
                            ['sub-i', 0, 19, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbz, 0, ".Lno"],
                            ['ldur-x', 9, 19, 3],
                            ['cmp-r-lsl', 20, 9, 3],
                            [bcond, "cs", ".Lno"],
                            ['add-i', 10, 19, 11],
                            [movz, 11, 7, 0],
                            ['str-rx', 11, 10, 20, 0],
                            [lbl, ".Lno"],
                            ['ldp-off', 19, 20, 31, 0],
                            ['add-i', 31, 31, 32],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hp3f (stores through parameter)"
        ]
    ].

%% Negative AArch64 fixtures (R191h LOW-3): pin the 6 remaining guards (MED1a, MED1d, Y01, Y03, Y07, Y09).
% -spec xav_a64_neg_r191h_cases_c() -> list().
xav_a64_neg_r191h_cases_c() ->
    [
        [
            "a64-neg-r191h-low3-med1a-base-ldurd",
            true,
            xav_a64_r191h_v2_str_dump(
                "xfn_he4",
                "hello",
                [
                    [lbl, "xfn_he4"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['ldur-d', 0, 0, 200],
                    ['fmov-xd', 2, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 2, 0],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191h-low3-med1d-unbnd-ldrrb",
            true,
            xav_a64_r191h_v2_str_dump(
                "xfn_he5",
                "hello",
                [
                    [lbl, "xfn_he5"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    ['ldr-rb', 2, 0, 1, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 2, 0],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r191h-low3-y01-cset-stale",
            true,
            xav_a64_r191h_v2_str_dump(
                "xfn_hy01",
                "hello",
                [
                    [lbl, "xfn_hy01"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    ['cmp-i', 1, 5],
                    [cset, 2, "lo"],
                    ['add-i', 1, 1, 64],
                    [cbz, 2, ".Le"],
                    ['ldr-rb', 3, 0, 1, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 3, 0],
                    [lbl, ".Le"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ],
        [
            "a64-neg-r191h-low3-y03-wr-nobound",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_hy03h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hy03h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [bl, "xfn_hy03f"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_hy03f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hy03f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 31, 0],
                            ['mov-rr', 19, 0],
                            ['mov-rr', 20, 1],
                            ['sub-i', 0, 19, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbz, 0, ".Lno"],
                            ['ldur-x', 9, 19, 3],
                            ['add-i', 10, 19, 11],
                            [movz, 11, 7, 0],
                            ['str-rx', 11, 10, 20, 1],
                            [lbl, ".Lno"],
                            ['ldp-off', 19, 20, 31, 0],
                            ['add-i', 31, 31, 32],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x1 to xfn_hy03f (stores through parameter)"
        ],
        [
            "a64-neg-r191h-low3-y07-wr-othervec",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_hy07h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hy07h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 7, 0],
                            [movz, 1, 7, 0],
                            ['adr-lbl-add', 2, "xstr_7", 2],
                            [bl, "xfn_hy07f"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_hy07f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_hy07f"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 31, 0],
                            ['stp-off', 21, 22, 31, 2],
                            ['mov-rr', 19, 0],
                            ['mov-rr', 20, 1],
                            ['mov-rr', 21, 2],
                            ['sub-i', 0, 19, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbz, 0, ".Lno"],
                            ['add-i', 22, 19, 11],
                            ['sub-i', 0, 20, 5],
                            [bl, "rt_w1d_vec_writable"],
                            [cbz, 0, ".Lno"],
                            ['ldur-x', 9, 20, 3],
                            ['cmp-r', 21, 9],
                            [bcond, "cs", ".Lno"],
                            [movz, 11, 7, 0],
                            ['str-rx', 11, 22, 21, 1],
                            [lbl, ".Lno"],
                            ['ldp-off', 19, 20, 31, 0],
                            ['ldp-off', 21, 22, 31, 2],
                            ['add-i', 31, 31, 32],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "forbidden static code/data label address passed in x2 to xfn_hy07f (stores through parameter)"
        ],
        [
            "a64-neg-r191h-low3-y09-pay-step",
            true,
            xav_a64_r191h_v2_str_dump(
                "xfn_hy09",
                "hello",
                [
                    [lbl, "xfn_hy09"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    ['add-i', 0, 0, 100],
                    ['cmp-i', 1, 5],
                    [bcond, "cs", ".Le"],
                    ['ldr-rb', 3, 0, 1, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 3, 0],
                    [lbl, ".Le"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x3"
        ]
    ].

%% Negative AArch64 fixtures (R191i/R191j/R191k): pin R509 MED-2 (`movk` hw=0 clearing `nt5`), 3 LOW-1 meta-step guards
%% (alu2 `t6`, `ldur-x` reload, `ldp-off` reload), 4 MED-1 store-through-param regressions, 2 `.Ltm` soundness pins, and
%% the R536 `393`-join / `.Ltm` soundness pins (appended via `xav-a64-neg-r536-cases`).
% -spec xav_a64_neg_r191i_cases() -> list().
xav_a64_neg_r191i_cases() ->
    X1Caller = [
        [lbl, "xfn_ih"],
        ['stp-pre', 29, 30, 31, -2],
        ['mov-rr', 29, 31],
        ['str-x', 31, 28, 224],
        [bl, "xfn_ig"],
        ['ldp-off', 17, 16, 28, 27],
        ['cmp-r', 16, 29],
        [movz, 16, 7, 0],
        ['ccmp-i', 17, 1, 4, "eq"],
        [csel, 1, 1, 16, "gt"],
        ['and-bm', 9, 1, 0, 2],
        ['cmp-i', 9, 5],
        [bcond, "ne", ".Lskip"],
        [movz, 5, 7, 0],
        ['stur-x', 5, 1, 3],
        [lbl, ".Lskip"],
        [movz, 0, 7, 0],
        ['mov-rr', 31, 29],
        ['ldp-post', 29, 30, 31, 2],
        [ret]
    ],
    WrCaller = [
        [lbl, "xfn_iwh"],
        ['stp-pre', 29, 30, 31, -2],
        ['mov-rr', 29, 31],
        [movz, 0, 7, 0],
        ['adr-lbl-add', 1, "xstr_7", 2],
        [bl, "xfn_iwf"],
        [movz, 0, 7, 0],
        ['mov-rr', 31, 29],
        ['ldp-post', 29, 30, 31, 2],
        [ret]
    ],
    LtmSink = [[lbl, "xfn_jws"], [movz, 5, 7, 0], ['stur-x', 5, 0, 3], [movz, 0, 7, 0], [ret]],
    ([
    [
        "a64-neg-r191i-med2-x1-movk-tag5",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                ["xfn_ih", 0, 32, true, X1Caller],
                [
                    "xfn_ig",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_ig"],
                        ['adr-lbl-add', 1, "xstr_7", 2],
                        [movk, 1, 5, 0],
                        [movz, 0, 7, 0],
                        [movz, 2, 7, 0],
                        [movz, 3, 7, 0],
                        [movz, 4, 7, 0],
                        [movz, 5, 7, 0],
                        [movz, 6, 7, 0],
                        [movz, 7, 7, 0],
                        [movz, 16, 8, 0],
                        ['str-x', 16, 28, 216],
                        ['str-x', 29, 28, 224],
                        [ret]
                    ]
                ]
            ]
        ],
        "forbidden store through static code/data label address x1"
    ],
    [
        "a64-neg-r191i-med2-x0-movk-tag5",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                [
                    "xfn_ih0",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_ih0"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        [bl, "xfn_ig0"],
                        ['and-bm', 9, 0, 0, 2],
                        ['cmp-i', 9, 5],
                        [bcond, "ne", ".Lskip"],
                        [movz, 5, 7, 0],
                        ['stur-x', 5, 0, 3],
                        [lbl, ".Lskip"],
                        [movz, 0, 7, 0],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ],
                [
                    "xfn_ig0",
                    0,
                    32,
                    true,
                    [[lbl, "xfn_ig0"], ['adr-lbl-add', 0, "xstr_7", 2], [movk, 0, 5, 0], [ret]]
                ]
            ]
        ],
        "forbidden store through static code/data label address x0"
    ],
    [
        "a64-neg-r191i-low1-alu2-t6",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                ["xfn_ih", 0, 32, true, X1Caller],
                [
                    "xfn_ig",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_ig"],
                        [movz, 0, 7, 0],
                        ['adr-lbl', 1, "xfn_ig"],
                        ['adr-lbl-add', 9, "xstr_7", 5],
                        ['orr-r', 1, 9, 31],
                        [movz, 2, 7, 0],
                        [movz, 3, 7, 0],
                        [movz, 4, 7, 0],
                        [movz, 5, 7, 0],
                        [movz, 6, 7, 0],
                        [movz, 7, 7, 0],
                        [movz, 16, 8, 0],
                        ['str-x', 16, 28, 216],
                        ['str-x', 29, 28, 224],
                        [ret]
                    ]
                ]
            ]
        ],
        "forbidden store through static code/data label address x1"
    ],
    [
        "a64-neg-r191i-low1-ldx-reload",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                ["xfn_ih", 0, 32, true, X1Caller],
                [
                    "xfn_ig",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_ig"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['sub-i', 31, 31, 16],
                        ['adr-lbl-add', 9, "xstr_7", 5],
                        ['stur-x', 9, 31, 0],
                        ['adr-lbl', 1, "xfn_ig"],
                        ['ldur-x', 1, 31, 0],
                        ['add-i', 31, 31, 16],
                        ['ldp-post', 29, 30, 31, 2],
                        [movz, 0, 7, 0],
                        [movz, 2, 7, 0],
                        [movz, 3, 7, 0],
                        [movz, 4, 7, 0],
                        [movz, 5, 7, 0],
                        [movz, 6, 7, 0],
                        [movz, 7, 7, 0],
                        [movz, 16, 8, 0],
                        ['str-x', 16, 28, 216],
                        ['str-x', 29, 28, 224],
                        [ret]
                    ]
                ]
            ]
        ],
        "forbidden store through static code/data label address x1"
    ],
    [
        "a64-neg-r191i-low1-ldp-reload",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                ["xfn_ih", 0, 32, true, X1Caller],
                [
                    "xfn_ig",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_ig"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['sub-i', 31, 31, 16],
                        ['adr-lbl-add', 9, "xstr_7", 5],
                        ['stp-off', 9, 9, 31, 0],
                        ['adr-lbl', 1, "xfn_ig"],
                        ['ldp-off', 1, 2, 31, 0],
                        ['add-i', 31, 31, 16],
                        ['ldp-post', 29, 30, 31, 2],
                        [movz, 0, 7, 0],
                        [movz, 2, 7, 0],
                        [movz, 3, 7, 0],
                        [movz, 4, 7, 0],
                        [movz, 5, 7, 0],
                        [movz, 6, 7, 0],
                        [movz, 7, 7, 0],
                        [movz, 16, 8, 0],
                        ['str-x', 16, 28, 216],
                        ['str-x', 29, 28, 224],
                        [ret]
                    ]
                ]
            ]
        ],
        "forbidden store through static code/data label address x1"
    ],
    [
        "a64-neg-r191i-med1-wr-keyed-len",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                ["xfn_iwh", 0, 32, true, WrCaller],
                [
                    "xfn_iwf",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_iwf"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['sub-i', 31, 31, 32],
                        ['stp-off', 19, 20, 31, 0],
                        ['mov-rr', 19, 0],
                        ['mov-rr', 20, 1],
                        ['sub-i', 0, 19, 5],
                        [bl, "rt_w1d_vec_writable"],
                        [cbz, 0, ".Lno"],
                        ['ldur-x', 9, 19, 3],
                        ['add-i', 9, 9, 100],
                        ['cmp-r', 20, 9],
                        [bcond, "cs", ".Lno"],
                        ['add-i', 10, 19, 11],
                        [movz, 11, 7, 0],
                        ['str-rx', 11, 10, 20, 1],
                        [lbl, ".Lno"],
                        ['ldp-off', 19, 20, 31, 0],
                        ['add-i', 31, 31, 32],
                        [movz, 0, 7, 0],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ]
            ]
        ],
        "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
    ],
    [
        "a64-neg-r191i-med1-wr-lsl-bytelen",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                ["xfn_iwh", 0, 32, true, WrCaller],
                [
                    "xfn_iwf",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_iwf"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['sub-i', 31, 31, 32],
                        ['stp-off', 19, 20, 31, 0],
                        ['mov-rr', 19, 0],
                        ['mov-rr', 20, 1],
                        ['sub-i', 0, 19, 5],
                        [bl, "rt_w1d_vec_writable"],
                        [cbz, 0, ".Lno"],
                        ['ldur-x', 9, 19, 3],
                        [ubfm, 12, 9, 61, 60],
                        ['cmp-r-lsl', 20, 12, 3],
                        [bcond, "cs", ".Lno"],
                        ['add-i', 10, 19, 11],
                        [movz, 11, 7, 0],
                        ['str-rx', 11, 10, 20, 0],
                        [lbl, ".Lno"],
                        ['ldp-off', 19, 20, 31, 0],
                        ['add-i', 31, 31, 32],
                        [movz, 0, 7, 0],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ]
            ]
        ],
        "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
    ],
    [
        "a64-neg-r191i-med1-wr-ubfm-twice",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                ["xfn_iwh", 0, 32, true, WrCaller],
                [
                    "xfn_iwf",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_iwf"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['sub-i', 31, 31, 32],
                        ['stp-off', 19, 20, 31, 0],
                        ['mov-rr', 19, 0],
                        ['mov-rr', 20, 1],
                        ['sub-i', 0, 19, 5],
                        [bl, "rt_w1d_vec_writable"],
                        [cbz, 0, ".Lno"],
                        ['ldur-x', 9, 19, 3],
                        [ubfm, 12, 9, 61, 60],
                        [ubfm, 13, 12, 61, 60],
                        ['cmp-r', 20, 13],
                        [bcond, "cs", ".Lno"],
                        ['add-i', 10, 19, 11],
                        [movz, 11, 7, 0],
                        ['str-rx', 11, 10, 20, 0],
                        [lbl, ".Lno"],
                        ['ldp-off', 19, 20, 31, 0],
                        ['add-i', 31, 31, 32],
                        [movz, 0, 7, 0],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ]
            ]
        ],
        "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
    ],
    [
        "a64-neg-r191i-med1-wr-strq-elem",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                ["xfn_iwh", 0, 32, true, WrCaller],
                [
                    "xfn_iwf",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_iwf"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['sub-i', 31, 31, 32],
                        ['stp-off', 19, 20, 31, 0],
                        ['mov-rr', 19, 0],
                        ['mov-rr', 20, 1],
                        ['sub-i', 0, 19, 5],
                        [bl, "rt_w1d_vec_writable"],
                        [cbz, 0, ".Lno"],
                        ['ldur-x', 9, 19, 3],
                        ['cmp-r', 20, 9],
                        [bcond, "cs", ".Lno"],
                        ['add-i', 10, 19, 11],
                        ['ldur-q', 0, 31, 0],
                        ['str-rq', 0, 10, 20, 1],
                        [lbl, ".Lno"],
                        ['ldp-off', 19, 20, 31, 0],
                        ['add-i', 31, 31, 32],
                        [movz, 0, 7, 0],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ]
            ]
        ],
        "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
    ],
    [
        "a64-neg-r191j-o2-ltm-two-errk",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                [
                    "xfn_j1c",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_j1c"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['str-x', 31, 28, 224],
                        [bl, "xfn_j1g"],
                        ['ldp-off', 17, 16, 28, 27],
                        ['cmp-r', 16, 29],
                        [movz, 16, 7, 0],
                        ['ccmp-i', 17, 1, 4, "eq"],
                        [csel, 1, 1, 16, "gt"],
                        [movz, 16, 12112, 0],
                        [movk, 16, 341, 1],
                        ['cmp-r', 0, 16],
                        [bcond, "ne", ".Lskip"],
                        ['mov-rr', 0, 1],
                        [bl, "xfn_jws"],
                        [lbl, ".Lskip"],
                        [movz, 0, 7, 0],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ],
                [
                    "xfn_j1g",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_j1g"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        [cbz, 0, ".Le2"],
                        ['cmp-i', 0, 8],
                        [bcond, "eq", ".Lok"],
                        [movz, 0, 12104, 0],
                        [movk, 0, 341, 1],
                        ['adr-lbl-add', 1, "xstr_7", 2],
                        [b, ".Ltm"],
                        [lbl, ".Le2"],
                        [movz, 0, 12112, 0],
                        [movk, 0, 341, 1],
                        ['adr-lbl-add', 1, "xstr_7", 2],
                        [b, ".Ltm"],
                        [lbl, ".Lok"],
                        [movz, 0, 12096, 0],
                        [movk, 0, 341, 1],
                        [movz, 1, 7, 0],
                        [lbl, ".Ltm"],
                        [movz, 16, 2, 0],
                        ['str-x', 16, 28, 216],
                        ['ldr-x', 16, 29, 0],
                        ['str-x', 16, 28, 224],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ],
                ["xfn_jws", 0, 32, true, LtmSink]
            ]
        ],
        "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ],
    [
        "a64-neg-r191j-o2-ltm-x1-reclobber",
        true,
        [
            'xa-air-a64-mir-dump',
            "a64-test",
            nil,
            nil,
            [
                [
                    "xfn_j2c",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_j2c"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        ['str-x', 31, 28, 224],
                        [bl, "xfn_j2g"],
                        ['ldp-off', 17, 16, 28, 27],
                        ['cmp-r', 16, 29],
                        [movz, 16, 7, 0],
                        ['ccmp-i', 17, 1, 4, "eq"],
                        [csel, 1, 1, 16, "gt"],
                        [movz, 16, 12096, 0],
                        [movk, 16, 341, 1],
                        ['cmp-r', 0, 16],
                        [bcond, "ne", ".Lskip"],
                        ['mov-rr', 0, 1],
                        [bl, "xfn_jws"],
                        [lbl, ".Lskip"],
                        [movz, 0, 7, 0],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ],
                [
                    "xfn_j2g",
                    0,
                    32,
                    true,
                    [
                        [lbl, "xfn_j2g"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        [cbz, 0, ".Lok"],
                        [movz, 0, 12104, 0],
                        [movk, 0, 341, 1],
                        ['adr-lbl-add', 1, "xstr_7", 2],
                        [b, ".Ltm"],
                        [lbl, ".Lok"],
                        [movz, 0, 12096, 0],
                        [movk, 0, 341, 1],
                        [movz, 1, 7, 0],
                        [lbl, ".Ltm"],
                        ['adr-lbl-add', 1, "xstr_7", 2],
                        [movz, 16, 2, 0],
                        ['str-x', 16, 28, 216],
                        ['ldr-x', 16, 29, 0],
                        ['str-x', 16, 28, 224],
                        ['mov-rr', 31, 29],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ]
                ],
                ["xfn_jws", 0, 32, true, LtmSink]
            ]
        ],
        "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ]
] ++ (xav_a64_neg_r536_cases(LtmSink) ++ xav_a64_neg_r672_sip_cases())).

%% Negative AArch64 fixtures (R536): pin `393` join disagreement, `.Ltm` x0/x1 rewrites, Err1/Ok/Err2 order, and `390`.
% -spec xav_a64_neg_r536_cases(list()) -> list().
xav_a64_neg_r536_cases(LtmSink) ->
    [
        [
            "a64-neg-r536-dr-mismatch-join",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_k6c",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_k6c"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 1, 0],
                            [movz, 2, 1, 0],
                            [bl, "xfn_k6g"],
                            [bl, "xfn_jws"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_k6g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_k6g"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 2, ".Lq"],
                            [cbz, 0, ".Lpb"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 9, "xstr_7", 2],
                            [b, ".Lj0"],
                            [lbl, ".Lpb"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            [movz, 9, 7, 0],
                            [lbl, ".Lj0"],
                            [movz, 1, 12112, 0],
                            [movk, 1, 341, 1],
                            [b, ".Lj2"],
                            [lbl, ".Lq"],
                            [cbz, 0, ".Lqb"],
                            [movz, 1, 12104, 0],
                            [movk, 1, 341, 1],
                            ['adr-lbl-add', 9, "xstr_7", 2],
                            [b, ".Lj1"],
                            [lbl, ".Lqb"],
                            [movz, 9, 7, 0],
                            [lbl, ".Lj1"],
                            [b, ".Lj2"],
                            [lbl, ".Lj2"],
                            [movz, 16, 12112, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 1, 16],
                            [bcond, "ne", ".Lout"],
                            ['mov-rr', 0, 9],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lout"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_jws", 0, 32, true, LtmSink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r536-ltm-x0-rewrite",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_k7c",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_k7c"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_k7g"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            [movz, 16, 12112, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 0, 16],
                            [bcond, "ne", ".Lskip"],
                            ['mov-rr', 0, 1],
                            [bl, "xfn_jws"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_k7g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_k7g"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stur-x', 21, 29, -16],
                            [cbz, 0, ".Le2"],
                            ['cmp-i', 0, 8],
                            [bcond, "eq", ".Lok"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            ['mov-rr', 21, 1],
                            [b, ".Ltm"],
                            [lbl, ".Le2"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [b, ".Ltm"],
                            [lbl, ".Lok"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            [movz, 1, 7, 0],
                            [lbl, ".Ltm"],
                            ['add-i', 0, 0, 8],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldur-x', 21, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_jws", 0, 32, true, LtmSink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r536-ltm-x1-rewrite-x9-kept",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_k8c",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_k8c"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_k8g"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            [movz, 16, 12096, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 0, 16],
                            [bcond, "ne", ".Lskip"],
                            ['mov-rr', 0, 1],
                            [bl, "xfn_jws"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_k8g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_k8g"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stur-x', 21, 29, -16],
                            [cbz, 0, ".Le2"],
                            ['cmp-i', 0, 8],
                            [bcond, "eq", ".Lok"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            ['mov-rr', 9, 1],
                            [b, ".Ltm"],
                            [lbl, ".Le2"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [b, ".Ltm"],
                            [lbl, ".Lok"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            [movz, 1, 7, 0],
                            [lbl, ".Ltm"],
                            ['adr-lbl', 1, "xstr_7"],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldur-x', 21, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_jws", 0, 32, true, LtmSink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r536-ltm-order-e1-ok-e2",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_k9c",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_k9c"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_k9g"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            [movz, 16, 12112, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 0, 16],
                            [bcond, "ne", ".Lskip"],
                            ['mov-rr', 0, 1],
                            [bl, "xfn_jws"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_k9g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_k9g"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lok"],
                            ['cmp-i', 0, 8],
                            [bcond, "eq", ".Le2"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [b, ".Ltm"],
                            [lbl, ".Lok"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            [movz, 1, 7, 0],
                            [b, ".Ltm"],
                            [lbl, ".Le2"],
                            [movz, 0, 12112, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [b, ".Ltm"],
                            [lbl, ".Ltm"],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_jws", 0, 32, true, LtmSink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r536-movrr0-x9-with-390",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_kac",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_kac"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_kag"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            [movz, 16, 12112, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 0, 16],
                            [bcond, "ne", ".Lskip"],
                            ['mov-rr', 0, 1],
                            [bl, "xfn_jws"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_kag",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_kag"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lok"],
                            [movz, 1, 12104, 0],
                            [movk, 1, 341, 1],
                            [movz, 9, 12112, 0],
                            [movk, 9, 341, 1],
                            [cbz, 2, ".Lsw"],
                            [movz, 3, 7, 0],
                            [lbl, ".Lsw"],
                            ['mov-rr', 0, 9],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [b, ".Ltm"],
                            [lbl, ".Lok"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            [movz, 1, 7, 0],
                            [lbl, ".Ltm"],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_jws", 0, 32, true, LtmSink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r581-disc-clobber-no-copy",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r581nc",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r581nc"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_r581ng"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            ['mov-rr', 0, 1],
                            [movz, 16, 12096, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 2, 16],
                            [bcond, "ne", ".Lskip"],
                            [bl, "xfn_jws"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r581ng",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r581ng"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lok"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [b, ".Ltm"],
                            [lbl, ".Lok"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            [movz, 1, 7, 0],
                            [lbl, ".Ltm"],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_jws", 0, 32, true, LtmSink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r581-paired-csel-diff-cc",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r581dc",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r581dc"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stur-x', 21, 29, -16],
                            ['adr-lbl-add', 2, "xstr_7", 2],
                            ['cmp-i', 0, 8],
                            [movz, 3, 12096, 0],
                            [movk, 3, 341, 1],
                            [movz, 4, 12104, 0],
                            [movk, 4, 341, 1],
                            [csel, 3, 3, 4, "ne"],
                            [csel, 21, 0, 2, "eq"],
                            [movz, 16, 12096, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 3, 16],
                            [bcond, "ne", ".Lskip"],
                            ['mov-rr', 0, 21],
                            [bl, "xfn_jws"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['ldur-x', 21, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_jws", 0, 32, true, LtmSink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ],
        [
            "a64-neg-r581-paired-csel-same-k",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r581sk",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r581sk"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stur-x', 21, 29, -16],
                            ['adr-lbl-add', 2, "xstr_7", 2],
                            ['cmp-i', 0, 8],
                            [movz, 3, 12104, 0],
                            [movk, 3, 341, 1],
                            [movz, 4, 12104, 0],
                            [movk, 4, 341, 1],
                            [csel, 3, 3, 4, "ne"],
                            [csel, 21, 0, 2, "ne"],
                            [movz, 16, 12096, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 3, 16],
                            [bcond, "ne", ".Lskip"],
                            ['mov-rr', 0, 21],
                            [bl, "xfn_jws"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['ldur-x', 21, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_jws", 0, 32, true, LtmSink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
        ]
    ].

%% R672 negative SIP fixtures: high TC slot `TCB+768` (`k=32`) exact pass-through.
% local
% -spec xav_a64_neg_r672_sip_cases() -> list().
xav_a64_neg_r672_sip_cases() ->
    [
        [
            "a64-neg-r672-hi-tc-slot-exact",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r672tcnc",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r672tcnc"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            ['str-x', 1, 28, 768],
                            [bl, "xfn_r672tcng"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r672tcng",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r672tcng"],
                            ['ldr-x', 2, 28, 768],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 2, 3],
                            [movz, 0, 7, 0],
                            [ret]
                        ]
                    ]
                ]
            ],
            "xfn_r672tcnc@5: forbidden static code/data label address passed in tc to xfn_r672tcng"
        ],
        [
            "a64-neg-rt-err-i64-msg-returns",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_imsg",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_imsg"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 0, 0],
                            [bl, "rt_err_i64_msg"],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, 3],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "non-user-callable runtime routine: rt_err_i64_msg"
        ],
        [
            "a64-neg-slice-off3-keeps-taint",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_slc3c",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_slc3c"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_slc3g"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_slc3g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_slc3g"],
                            ['and-bm', 1, 0, 0, 2],
                            ['cmp-i', 1, 5],
                            [bcond, "ne", ".Le"],
                            ['ldur-x', 1, 0, -5],
                            ['and-bm', 1, 1, 61, 4],
                            ['cmp-i', 1, 200],
                            [bcond, "ne", ".Le"],
                            ['ldur-x', 2, 0, 3],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 2, 3],
                            [lbl, ".Le"],
                            [movz, 0, 7, 0],
                            [ret]
                        ]
                    ]
                ]
            ],
            "xfn_slc3c@4: forbidden static code/data label address passed in x0 to xfn_slc3g (stores through parameter)"
        ]
    ].

%% Positive AArch64 fixtures (R191h/R191i/R191j): add-i bound tightening, `movk hw=1` controls, and `-O2` `.Ltm` MV epilogue.
% -spec xav_a64_r191h_pos_cases() -> list().
xav_a64_r191h_pos_cases() ->
    [
        [
            "a64-pos-f64v-off3-len",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_fv3c",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_fv3c"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [bl, "xfn_fv3g"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_fv3g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_fv3g"],
                            ['and-bm', 1, 0, 0, 2],
                            ['cmp-i', 1, 5],
                            [bcond, "ne", ".Le"],
                            ['ldur-x', 1, 0, -5],
                            ['and-bm', 1, 1, 61, 4],
                            ['cmp-i', 1, 56],
                            [bcond, "ne", ".Le"],
                            ['ldur-x', 2, 0, 3],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 2, 3],
                            [lbl, ".Le"],
                            [movz, 0, 7, 0],
                            [ret]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191h-med1-distinct-src",
            true,
            xav_a64_r191h_v2_str_dump(
                "xfn_hp1",
                "hello",
                [
                    [lbl, "xfn_hp1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_0", 2],
                    ['add-i', 0, 0, 14],
                    ['and-bm', 1, 1, 0, 7],
                    ['add-i', 3, 1, 2],
                    ['cmp-i', 3, 5],
                    [bcond, "cs", ".Le"],
                    ['ldr-rb', 2, 0, 1, 0],
                    [movz, 5, 7, 0],
                    ['stur-x', 5, 2, 0],
                    [lbl, ".Le"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r191i-med2-x1-movk-hi16",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_ip1h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_ip1h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_ip1g"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            ['and-bm', 9, 1, 0, 2],
                            ['cmp-i', 9, 5],
                            [bcond, "ne", ".Lskip"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 1, 3],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_ip1g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_ip1g"],
                            ['adr-lbl', 1, "xfn_ip1g"],
                            [movk, 1, 5, 1],
                            [movz, 0, 7, 0],
                            [movz, 2, 7, 0],
                            [movz, 3, 7, 0],
                            [movz, 4, 7, 0],
                            [movz, 5, 7, 0],
                            [movz, 6, 7, 0],
                            [movz, 7, 7, 0],
                            [movz, 16, 8, 0],
                            ['str-x', 16, 28, 216],
                            ['str-x', 29, 28, 224],
                            [ret]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191i-med2-x0-movk-hi16",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_ip0h",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_ip0h"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_ip0g"],
                            ['and-bm', 9, 0, 0, 2],
                            ['cmp-i', 9, 5],
                            [bcond, "ne", ".Lskip"],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 0, 3],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_ip0g",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_ip0g"], ['adr-lbl-add', 0, "xstr_7", 2], [movk, 0, 5, 1], [ret]]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191j-o2-ltm-disc-clear",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_jp1c",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_jp1c"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_jp1g"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            [movz, 16, 12096, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 0, 16],
                            [bcond, "ne", ".Lskip"],
                            ['mov-rr', 0, 1],
                            [bl, "xfn_jp1s"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_jp1g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_jp1g"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stur-x', 21, 29, -16],
                            [cbz, 0, ".Le2"],
                            ['cmp-i', 0, 8],
                            [bcond, "eq", ".Lok"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            ['mov-rr', 21, 1],
                            [b, ".Ltm"],
                            [lbl, ".Le2"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [b, ".Ltm"],
                            [lbl, ".Lok"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            [movz, 1, 7, 0],
                            [lbl, ".Ltm"],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldur-x', 21, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_jp1s",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_jp1s"], [movz, 5, 7, 0], ['stur-x', 5, 0, 3], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r191j-o2-ltm-movrr01",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_jp2c",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_jp2c"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_jp2g"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            [movz, 16, 12096, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 0, 16],
                            [bcond, "ne", ".Lskip"],
                            ['mov-rr', 0, 1],
                            [bl, "xfn_jp2s"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_jp2g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_jp2g"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lok"],
                            [movz, 1, 12104, 0],
                            [movk, 1, 341, 1],
                            ['cmp-i', 0, 8],
                            [bcond, "ne", ".Le2"],
                            ['adr-lbl-add', 0, "xstr_7", 2],
                            [b, ".Lsw"],
                            [lbl, ".Le2"],
                            ['adr-lbl-add', 0, "xstr_8", 2],
                            [lbl, ".Lsw"],
                            ['mov-rr', 16, 0],
                            ['mov-rr', 0, 1],
                            ['mov-rr', 1, 16],
                            [b, ".Ltm"],
                            [lbl, ".Lok"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            [movz, 1, 7, 0],
                            [lbl, ".Ltm"],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_jp2s",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_jp2s"], [movz, 5, 7, 0], ['stur-x', 5, 0, 3], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r581-disc-movrr-dreg-diamond",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r581pc",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r581pc"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lalt"],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_r581pg"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            ['mov-rr', 2, 0],
                            ['mov-rr', 0, 1],
                            [b, ".Lj"],
                            [lbl, ".Lalt"],
                            [movz, 2, 12096, 0],
                            [movk, 2, 341, 1],
                            [movz, 0, 7, 0],
                            [lbl, ".Lj"],
                            [movz, 16, 12096, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 2, 16],
                            [bcond, "ne", ".Lskip"],
                            [bl, "xfn_r581ps"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r581pg",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r581pg"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lok"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            [b, ".Ltm"],
                            [lbl, ".Lok"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            [movz, 1, 7, 0],
                            [lbl, ".Ltm"],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r581ps",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_r581ps"], [movz, 5, 7, 0], ['stur-x', 5, 0, 3], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r581-paired-csel-disc",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r581qc",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r581qc"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_r581qg"],
                            ['ldp-off', 17, 16, 28, 27],
                            ['cmp-r', 16, 29],
                            [movz, 16, 7, 0],
                            ['ccmp-i', 17, 1, 4, "eq"],
                            [csel, 1, 1, 16, "gt"],
                            [movz, 16, 12096, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 0, 16],
                            [bcond, "ne", ".Lskip"],
                            ['mov-rr', 0, 1],
                            [bl, "xfn_r581qs"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r581qg",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r581qg"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stur-x', 19, 29, -16],
                            ['adr-lbl-add', 3, "xstr_7", 2],
                            [cbnz, 2, ".Lerr"],
                            [movz, 4, 12096, 0],
                            [movk, 4, 341, 1],
                            [movz, 5, 12104, 0],
                            [movk, 5, 341, 1],
                            ['cmp-i', 0, 8],
                            [csel, 4, 4, 5, "ls"],
                            [csel, 19, 1, 3, "ls"],
                            ['mov-rr', 1, 4],
                            [b, ".Lj"],
                            [lbl, ".Lerr"],
                            [movz, 1, 12104, 0],
                            [movk, 1, 341, 1],
                            ['mov-rr', 19, 3],
                            [lbl, ".Lj"],
                            [movz, 16, 12096, 0],
                            [movk, 16, 341, 1],
                            ['cmp-r', 1, 16],
                            [bcond, "eq", ".Lok"],
                            [movz, 0, 12104, 0],
                            [movk, 0, 341, 1],
                            ['mov-rr', 1, 19],
                            [b, ".Ltm"],
                            [lbl, ".Lok"],
                            [movz, 0, 12096, 0],
                            [movk, 0, 341, 1],
                            ['mov-rr', 1, 19],
                            [lbl, ".Ltm"],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['ldur-x', 19, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r581qs",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_r581qs"], [movz, 5, 7, 0], ['stur-x', 5, 0, 3], [movz, 0, 7, 0], [ret]]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-r672-hi-tc-slot-exact",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r672tcpc",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r672tcpc"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 1, "xstr_7", 2],
                            ['str-x', 1, 28, 512],
                            [movz, 2, 7, 0],
                            ['str-x', 2, 28, 768],
                            [bl, "xfn_r672tcpg"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r672tcpg",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r672tcpg"],
                            ['ldr-x', 2, 28, 768],
                            [movz, 5, 7, 0],
                            ['stur-x', 5, 2, 3],
                            [movz, 0, 7, 0],
                            [ret]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

