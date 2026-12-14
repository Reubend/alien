% [Alien pure view (erlang) | 30 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_a64_pos_r1074_cases/0, xav_a64_neg_r1074_cases/0]).

%% Build a 5-element AArch64 MIR dump fixture (no jump-table metadata).
% local
% -spec xav_a64_dump(string(), list()) -> list().
xav_a64_dump(Fname, Insts) ->
    ['xa-air-a64-mir-dump', "a64-test", nil, nil, [[Fname, 0, 32, true, Insts]]].

%% Build a two-function AArch64 MIR dump fixture (a verified sibling entry `xfn_w6sib` for tail-guard / closure targets).
% local
% -spec xav_a64_dump2(string(), list()) -> list().
xav_a64_dump2(Fname, Insts) ->
    [
        'xa-air-a64-mir-dump',
        "a64-test",
        nil,
        nil,
        [[Fname, 0, 32, true, Insts], ["xfn_w6sib", 0, 32, true, [[lbl, "xfn_w6sib"], [ret]]]]
    ].

%% Build a 6-element AArch64 MIR dump fixture with explicit ordered jump-table metadata.
% local
% -spec xav_a64_jtbl_dump(string(), list(), list()) -> list().
xav_a64_jtbl_dump(Fname, Insts, Jtbls) ->
    ['xa-air-a64-mir-dump', "a64-test", nil, nil, [[Fname, 0, 32, true, Insts, Jtbls]]].

%% Drive the shared ACR policy through the AArch64 verifier's direct call path.
% local
% -spec xav_a64_acr_call(string()) -> list().
xav_a64_acr_call(Tgt) ->
    xav_a64_dump(
        "xfn_a64_acr_policy",
        ([[lbl, "xfn_a64_acr_policy"], ['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31]] ++ al_cons([bl, Tgt], [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [ret]]))
    ).

%% Check AArch64 label admission only. The shared policy test asserts the arity table separately.
% local
% -spec xav_a64_acr_pos(list({string(), integer()}), list()) -> list().
xav_a64_acr_pos(Specs, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false ->
            Tgt = al_car(al_car(Specs)),
            xav_a64_acr_pos(
                al_cdr(Specs),
                al_cons([("a64-acr-public-" ++ Tgt), nil, xav_a64_acr_call(Tgt)], Acc)
            )
    end.

%% Check that AArch64 cannot call the same internal labels rejected on x86-64.
% local
% -spec xav_a64_acr_neg(list(string()), list()) -> list().
xav_a64_acr_neg(Targets, Acc) ->
    case (Targets =:= nil orelse Targets =:= []) of
        true -> Acc;
        false ->
            Tgt = al_car(Targets),
            xav_a64_acr_neg(
                al_cdr(Targets),
                al_cons([
                    ("a64-acr-internal-" ++ Tgt),
                    nil,
                    xav_a64_acr_call(Tgt),
                    ("non-user-callable runtime routine: " ++ Tgt)
                ], Acc)
            )
    end.

%% Positive AArch64 MIR fixtures `(name strict-also-p dump)`.
% local
% -spec xav_a64_pos_cases() -> list().
xav_a64_pos_cases() ->
    [
        [
            "a64-pos-frameless-leaf",
            true,
            xav_a64_dump("xfn_a64p1", [[lbl, "xfn_a64p1"], ['add-i', 0, 0, 8], ['dmb-ish'], [ret]])
        ],
        [
            "a64-pos-framed-cs-call",
            true,
            xav_a64_dump(
                "xfn_a64p2",
                [
                    [lbl, "xfn_a64p2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    [movz, 16, 2, 0],
                    ['stur-x', 16, 29, -8],
                    ['stp-off', 20, 19, 29, -3],
                    ['mov-rr', 19, 0],
                    ['mov-rr', 20, 1],
                    [bl, "rt_b_cons"],
                    ['ldp-off', 20, 19, 29, -3],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-jtbl-cmp-cs",
            true,
            xav_a64_jtbl_dump(
                "xfn_a64p3",
                [
                    [lbl, "xfn_a64p3"],
                    ['cmp-i', 0, 2],
                    [bcond, "cs", "xjtd_p3"],
                    ['adr-lbl', 16, "xjtbl_p3"],
                    ['ldr-rx', 16, 16, 0, 1],
                    [br, 16],
                    [lbl, "xjta_p3"],
                    [movz, 0, 7, 0],
                    [ret],
                    [lbl, "xjtd_p3"],
                    [movz, 0, 15, 0],
                    [ret]
                ],
                [["xjtbl_p3", "xjta_p3", "xjtd_p3"]]
            )
        ],
        [
            "a64-pos-jtbl-and-bm",
            true,
            xav_a64_jtbl_dump(
                "xfn_a64p4",
                [
                    [lbl, "xfn_a64p4"],
                    ['and-bm', 1, 0, 0, 1],
                    ['adr-lbl', 16, "xjtbl_p4"],
                    ['ldr-rx', 16, 16, 1, 1],
                    [br, 16],
                    [lbl, "xjta_p4"],
                    [movz, 0, 7, 0],
                    [ret],
                    [lbl, "xjtd_p4"],
                    [movz, 0, 15, 0],
                    [ret]
                ],
                [["xjtbl_p4", "xjta_p4", "xjtd_p4", "xjtd_p4", "xjtd_p4"]]
            )
        ],
        [
            "a64-pos-heap-bump-alloc",
            true,
            xav_a64_dump(
                "xfn_a64p5",
                [
                    [lbl, "xfn_a64p5"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['add-i', 16, 27, 24],
                    ['cmp-r', 16, 26],
                    [bcond, "hi", ".Lslow"],
                    ['mov-rr', 0, 27],
                    ['mov-rr', 27, 16],
                    [b, ".Ldone"],
                    [lbl, ".Lslow"],
                    [movz, 0, 24, 0],
                    [bl, "rt_alloc"],
                    [lbl, ".Ldone"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-verified-clo-blr",
            true,
            xav_a64_dump(
                "xfn_a64p6",
                [
                    [lbl, "xfn_a64p6"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lslow"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 9, 4],
                    [blr, 16],
                    [b, ".Ldone"],
                    [lbl, ".Lslow"],
                    [movz, 0, 7, 0],
                    [lbl, ".Ldone"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-strict-pure-clo",
            true,
            xav_a64_dump("xfn_a64p7", [[lbl, "xfn_a64p7"], ['adr-lbl-add', 0, "rt_clo_car", 4], [ret]])
        ],
        [
            "a64-pos-tierA-ffi",
            nil,
            xav_a64_dump(
                "xfn_a64p8",
                [
                    [lbl, "xfn_a64p8"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "rt_ffi_read_u8"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-strict-u64-helpers",
            true,
            xav_a64_dump(
                "xfn_a64p9",
                [
                    [lbl, "xfn_a64p9"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "rt_w1d_val_to_low_u64"],
                    [bl, "rt_w1d_u64_to_val"],
                    ['adr-lbl-add', 0, "rt_clo_u64_add", 4],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ]
    ].

%% Negative AArch64 MIR fixtures group 1: privileged/system ops, standalone brk, x18, and unvalidated br/blr.
% local
% -spec xav_a64_neg_priv_cases() -> list().
xav_a64_neg_priv_cases() ->
    [
        [
            "a64-neg-priv-svc",
            nil,
            xav_a64_dump("xfn_a64n1", [[lbl, "xfn_a64n1"], [movz, 8, 93, 0], [svc, 0], [ret]]),
            "forbidden privileged/system instruction: svc"
        ],
        [
            "a64-neg-priv-hvc",
            true,
            xav_a64_dump("xfn_a64n2", [[lbl, "xfn_a64n2"], [hvc, 0], [ret]]),
            "forbidden privileged/system instruction under --strict-unpriv: hvc"
        ],
        [
            "a64-neg-priv-smc",
            true,
            xav_a64_dump("xfn_a64n3", [[lbl, "xfn_a64n3"], [smc, 0], [ret]]),
            "forbidden privileged/system instruction under --strict-unpriv: smc"
        ],
        [
            "a64-neg-priv-msr-tpidr",
            nil,
            xav_a64_dump("xfn_a64n4", [[lbl, "xfn_a64n4"], ['msr-tpidr', 0], [ret]]),
            "forbidden privileged/system instruction: msr-tpidr"
        ],
        [
            "a64-neg-priv-mrs-tpidr",
            nil,
            xav_a64_dump("xfn_a64n5", [[lbl, "xfn_a64n5"], ['mrs-tpidr', 0], [ret]]),
            "forbidden privileged/system instruction: mrs-tpidr"
        ],
        [
            "a64-neg-priv-dc-cvau",
            nil,
            xav_a64_dump("xfn_a64n6", [[lbl, "xfn_a64n6"], ['dc-cvau', 0], [ret]]),
            "forbidden privileged/system instruction: dc-cvau"
        ],
        [
            "a64-neg-standalone-brk",
            nil,
            xav_a64_dump("xfn_a64n7", [[lbl, "xfn_a64n7"], [brk, 0], [ret]]),
            "forbidden standalone brk"
        ],
        [
            "a64-neg-write-x18",
            nil,
            xav_a64_dump("xfn_a64n8", [[lbl, "xfn_a64n8"], [movz, 18, 1, 0], [ret]]),
            "forbidden write to platform register x18"
        ],
        [
            "a64-neg-unvalidated-br",
            nil,
            xav_a64_dump("xfn_a64n9", [[lbl, "xfn_a64n9"], [br, 0]]),
            "unvalidated indirect branch br x0"
        ],
        [
            "a64-neg-unvalidated-blr",
            nil,
            xav_a64_dump(
                "xfn_a64n10",
                [
                    [lbl, "xfn_a64n10"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [blr, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unvalidated indirect call blr x0"
        ],
        [
            "a64-neg-d4a-mrs-disallowed-sysreg",
            nil,
            xav_a64_dump("xfn_a64n11", [[lbl, "xfn_a64n11"], ['mrs-sysreg', 0, 16512], [ret]]),
            "disallowed mrs-sysreg encoding: 16512"
        ],
        [
            "a64-neg-d4a-msr-readonly-sysreg",
            nil,
            xav_a64_dump("xfn_a64n12", [[lbl, "xfn_a64n12"], ['msr-sysreg', 0, 22816], [ret]]),
            "disallowed msr-sysreg encoding: 22816"
        ],
        [
            "a64-neg-d4a-msr-from-x28",
            nil,
            xav_a64_dump("xfn_a64n13", [[lbl, "xfn_a64n13"], ['msr-sysreg', 28, 24345], [ret]]),
            "forbidden msr-sysreg from x28"
        ]
    ].

%% Negative AArch64 MIR fixtures group 2: stack alignment, frame pairing, below-SP writes, x29/x30 & callee-saved.
% local
% -spec xav_a64_neg_frame_cases() -> list().
xav_a64_neg_frame_cases() ->
    [
        [
            "a64-neg-unaligned-sp",
            nil,
            xav_a64_dump(
                "xfn_a64n11",
                [
                    [lbl, "xfn_a64n11"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 8],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unaligned stack pointer sp"
        ],
        [
            "a64-neg-write-below-sp",
            nil,
            xav_a64_dump("xfn_a64n12", [[lbl, "xfn_a64n12"], ['stur-x', 0, 31, -8], [ret]]),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-x29-clobber-saved-lr",
            nil,
            xav_a64_dump(
                "xfn_a64n13",
                [
                    [lbl, "xfn_a64n13"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-x', 0, 29, 8],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "overwrites saved x29/x30"
        ],
        [
            "a64-neg-x29-below-sp",
            nil,
            xav_a64_dump(
                "xfn_a64n14",
                [
                    [lbl, "xfn_a64n14"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-x', 0, 29, -32],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-corrupt-x29",
            nil,
            xav_a64_dump("xfn_a64n15", [[lbl, "xfn_a64n15"], [movz, 29, 0, 0], [ret]]),
            "corrupted frame pointer x29"
        ],
        [
            "a64-neg-corrupt-x30",
            nil,
            xav_a64_dump("xfn_a64n16", [[lbl, "xfn_a64n16"], [movz, 30, 0, 0], [ret]]),
            "corrupted link register x30"
        ],
        [
            "a64-neg-unbalanced-ret",
            nil,
            xav_a64_dump(
                "xfn_a64n17",
                [[lbl, "xfn_a64n17"], ['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31], [ret]]
            ),
            "unbalanced x29/x30 frame"
        ],
        [
            "a64-neg-call-unsaved-x30",
            nil,
            xav_a64_dump("xfn_a64n18", [[lbl, "xfn_a64n18"], [bl, "rt_b_cons"], [ret]]),
            "clobbers unsaved link register x30"
        ],
        [
            "a64-neg-unrestored-x19",
            nil,
            xav_a64_dump(
                "xfn_a64n19",
                [
                    [lbl, "xfn_a64n19"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 19, 42, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register"
        ]
    ].

%% Negative AArch64 MIR fixtures group 3: heap/TC integrity (x26/x27/x28), Tier A/B call policy, and branches/jtbls.
% local
% -spec xav_a64_neg_policy_cases() -> list().
xav_a64_neg_policy_cases() ->
    [
        [
            "a64-neg-clobber-x28",
            nil,
            xav_a64_dump("xfn_a64n20", [[lbl, "xfn_a64n20"], [movz, 28, 0, 0], [ret]]),
            "forbidden modification of TC register x28"
        ],
        [
            "a64-neg-private-tc-store",
            nil,
            xav_a64_dump("xfn_a64n21", [[lbl, "xfn_a64n21"], ['str-x', 0, 28, 504], [ret]]),
            "forbidden write to private TC slot [x28 + 504]"
        ],
        [
            "a64-neg-clobber-x26",
            nil,
            xav_a64_dump("xfn_a64n22", [[lbl, "xfn_a64n22"], [movz, 26, 0, 0], [ret]]),
            "forbidden modification of heap-limit register x26"
        ],
        [
            "a64-neg-corrupt-x27",
            nil,
            xav_a64_dump("xfn_a64n23", [[lbl, "xfn_a64n23"], [movz, 27, 0, 0], [ret]]),
            "corrupted heap pointer x27"
        ],
        [
            "a64-neg-unaligned-x27",
            nil,
            xav_a64_dump("xfn_a64n24", [[lbl, "xfn_a64n24"], ['add-i', 27, 27, 3], [ret]]),
            "unaligned or non-positive heap pointer bump on x27"
        ],
        [
            "a64-neg-unguarded-x27-mov",
            nil,
            xav_a64_dump("xfn_a64n25", [[lbl, "xfn_a64n25"], ['add-i', 16, 27, 24], ['mov-rr', 27, 16], [ret]]),
            "corrupted heap pointer x27"
        ],
        [
            "a64-neg-call-rt-pal",
            nil,
            xav_a64_dump(
                "xfn_a64n26",
                [
                    [lbl, "xfn_a64n26"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "rt_pal_mprotect"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "non-user-callable runtime routine: rt_pal_mprotect"
        ],
        [
            "a64-neg-call-rt-gc-run",
            nil,
            xav_a64_dump(
                "xfn_a64n27",
                [
                    [lbl, "xfn_a64n27"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "rt_gc_run"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "non-user-callable runtime routine: rt_gc_run"
        ],
        [
            "a64-neg-strict-write-file",
            true,
            xav_a64_dump(
                "xfn_a64n28",
                [
                    [lbl, "xfn_a64n28"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "rt_b_write_file"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file"
        ],
        [
            "a64-neg-strict-ffi",
            true,
            xav_a64_dump(
                "xfn_a64n29",
                [
                    [lbl, "xfn_a64n29"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "rt_ffi_read_u8"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8"
        ],
        [
            "a64-neg-strict-clo-write",
            true,
            xav_a64_dump("xfn_a64n30", [[lbl, "xfn_a64n30"], ['adr-lbl-add', 0, "rt_clo_write_file", 4], [ret]]),
            "forbidden adr-lbl of effectful builtin closure under --strict-unpriv: rt_clo_write_file"
        ],
        [
            "a64-neg-strict-cross-unit",
            true,
            xav_a64_dump(
                "xfn_a64n31",
                [
                    [lbl, "xfn_a64n31"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "xfn_external_unverified"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden cross-unit call/jump under --strict-unpriv: xfn_external_unverified"
        ],
        [
            "a64-neg-undef-local-br",
            nil,
            xav_a64_dump("xfn_a64n32", [[lbl, "xfn_a64n32"], [b, ".Lmissing_target"]]),
            "branch to undefined local label: .Lmissing_target"
        ],
        [
            "a64-neg-jtbl-oob",
            nil,
            xav_a64_jtbl_dump(
                "xfn_a64n33",
                [
                    [lbl, "xfn_a64n33"],
                    ['cmp-i', 0, 3],
                    [bcond, "cs", "xjtd_n33"],
                    ['adr-lbl', 16, "xjtbl_n33"],
                    ['ldr-rx', 16, 16, 0, 1],
                    [br, 16],
                    [lbl, "xjta_n33"],
                    [movz, 0, 7, 0],
                    [ret],
                    [lbl, "xjtd_n33"],
                    [movz, 0, 15, 0],
                    [ret]
                ],
                [["xjtbl_n33", "xjta_n33", "xjtd_n33"]]
            ),
            "exceeds table span 2"
        ],
        [
            "a64-neg-jtbl-signed-ge",
            nil,
            xav_a64_jtbl_dump(
                "xfn_a64n34",
                [
                    [lbl, "xfn_a64n34"],
                    ['cmp-i', 0, 2],
                    [bcond, "ge", "xjtd_n34"],
                    ['adr-lbl', 16, "xjtbl_n34"],
                    ['ldr-rx', 16, 16, 0, 1],
                    [br, 16],
                    [lbl, "xjta_n34"],
                    [movz, 0, 7, 0],
                    [ret],
                    [lbl, "xjtd_n34"],
                    [movz, 0, 15, 0],
                    [ret]
                ],
                [["xjtbl_n34", "xjta_n34", "xjtd_n34"]]
            ),
            "not proven in [0, 2)"
        ],
        [
            "a64-neg-jtbl-nometa",
            nil,
            xav_a64_dump(
                "xfn_a64n35",
                [
                    [lbl, "xfn_a64n35"],
                    [movz, 0, 0, 0],
                    ['adr-lbl', 16, "xjtbl_n35"],
                    ['ldr-rx', 16, 16, 0, 1],
                    [br, 16],
                    [lbl, "xjta_n35"],
                    [ret]
                ]
            ),
            "missing jump-table metadata for xjtbl_n35"
        ],
        [
            "a64-neg-fp-copy-clobber-lr",
            nil,
            xav_a64_dump(
                "xfn_a64n36",
                [
                    [lbl, "xfn_a64n36"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['add-i', 17, 29, 8],
                    ['str-x', 0, 17, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "overwrites saved x29/x30"
        ],
        [
            "a64-neg-fp-copy-below-sp",
            nil,
            xav_a64_dump(
                "xfn_a64n37",
                [
                    [lbl, "xfn_a64n37"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['sub-i', 17, 29, 512],
                    ['str-x', 0, 17, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-tc-copy-private-store",
            nil,
            xav_a64_dump(
                "xfn_a64n38",
                [[lbl, "xfn_a64n38"], ['add-i', 17, 28, 504], ['str-x', 0, 17, 0], [ret]]
            ),
            "forbidden write to private TC slot [x28 + 504]"
        ],
        [
            "a64-neg-adr-str-rt-global",
            nil,
            xav_a64_dump("xfn_a64n39", [[lbl, "xfn_a64n39"], ['adr-str-x', 0, 17, "rt_sa_main_tc"], [ret]]),
            "forbidden adr-str-x to non-global/counter label: rt_sa_main_tc"
        ]
    ].

%% Negative AArch64 MIR fixtures group 4: adversarial red-team hardening (C1-C4, H1-H3, M1-M4).
% local
% -spec xav_a64_neg_hardening_cases() -> list().
xav_a64_neg_hardening_cases() ->
    [
        [
            "a64-neg-c1-stp-pre-x28",
            nil,
            xav_a64_dump("xfn_a64c1a", [[lbl, "xfn_a64c1a"], ['stp-pre', 0, 1, 28, 8], [ret]]),
            "forbidden stp-pre writeback on non-sp base x28"
        ],
        [
            "a64-neg-c1-ldp-post-x28",
            nil,
            xav_a64_dump("xfn_a64c1b", [[lbl, "xfn_a64c1b"], ['ldp-post', 0, 1, 28, 2], [ret]]),
            "forbidden ldp-post writeback on non-sp base x28"
        ],
        [
            "a64-neg-c2-launder-orr-x28",
            nil,
            xav_a64_dump("xfn_a64c2a", [[lbl, "xfn_a64c2a"], ['orr-r', 0, 31, 28], ['str-x', 1, 0, 504], [ret]]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-c2-launder-add-lsl-x28",
            nil,
            xav_a64_dump(
                "xfn_a64c2b",
                [[lbl, "xfn_a64c2b"], [movz, 1, 0, 0], ['add-r-lsl', 0, 28, 1, 0], ['str-x', 1, 0, 504], [ret]]
            ),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-c2-launder-csel-x29",
            nil,
            xav_a64_dump(
                "xfn_a64c2c",
                [
                    [lbl, "xfn_a64c2c"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [csel, 0, 29, 1, "eq"],
                    ['str-x', 2, 0, 8],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-c2-launder-fmov-x28",
            nil,
            xav_a64_dump(
                "xfn_a64c2d",
                [[lbl, "xfn_a64c2d"], ['fmov-dx', 0, 28], ['fmov-xd', 1, 0], ['str-x', 2, 1, 504], [ret]]
            ),
            "forbidden move of TC/frame/stack pointer into FP/SIMD"
        ],
        [
            "a64-neg-c2-escape-x28-mem",
            nil,
            xav_a64_dump("xfn_a64c2e", [[lbl, "xfn_a64c2e"], ['str-x', 28, 0, 0], [ret]]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-c2-tc-base-reload",
            nil,
            xav_a64_dump("xfn_a64c2f", [[lbl, "xfn_a64c2f"], ['ldr-x', 0, 28, 0], ['str-x', 1, 0, 504], [ret]]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-c3-unframed-sp-alias",
            nil,
            xav_a64_dump("xfn_a64c3", [[lbl, "xfn_a64c3"], ['mov-rr', 0, 31], ['stur-x', 1, 0, -16], [ret]]),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-c4-onesided-ptr-merge",
            nil,
            xav_a64_dump(
                "xfn_a64c4",
                [
                    [lbl, "xfn_a64c4"],
                    [cbz, 1, ".Lc4_b"],
                    [movz, 0, 0, 0],
                    [b, ".Lc4_m"],
                    [lbl, ".Lc4_b"],
                    ['mov-rr', 0, 28],
                    [lbl, ".Lc4_m"],
                    ['str-x', 2, 0, 504],
                    [ret]
                ]
            ),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-h1-sp-clobber-saved-fp",
            nil,
            xav_a64_dump(
                "xfn_a64h1a",
                [
                    [lbl, "xfn_a64h1a"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['str-x', 0, 31, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "overwrites saved x29/x30 or caller frame"
        ],
        [
            "a64-neg-h1-sp-clobber-cs-save",
            nil,
            xav_a64_dump(
                "xfn_a64h1b",
                [
                    [lbl, "xfn_a64h1b"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-x', 19, 29, -16],
                    [movz, 19, 99, 0],
                    ['str-x', 0, 31, 0],
                    ['ldur-x', 19, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register"
        ],
        [
            "a64-neg-h2-unk-x2-store",
            nil,
            xav_a64_dump("xfn_a64h2", [[lbl, "xfn_a64h2"], ['orr-r', 2, 31, 28], ['str-x', 0, 2, 0], [ret]]),
            "store through unknown-offset frame/TC pointer x2"
        ],
        [
            "a64-neg-h3-flag-sp-escape",
            nil,
            xav_a64_dump(
                "xfn_a64h3a",
                [
                    [lbl, "xfn_a64h3a"],
                    ['ldr-x', 9, 28, 208],
                    [cbz, 9, ".Lh3a"],
                    ['ldr-x', 29, 9, 8],
                    ['mov-rr', 31, 16],
                    [ret],
                    [lbl, ".Lh3a"],
                    [ret]
                ]
            ),
            "corrupted frame pointer x29"
        ],
        [
            "a64-neg-h3-fake-unwind-tail",
            nil,
            xav_a64_dump(
                "xfn_a64h3b",
                [
                    [lbl, "xfn_a64h3b"],
                    ['ldr-x', 29, 9, 8],
                    ['ldr-x', 16, 9, 16],
                    ['mov-rr', 31, 16],
                    ['ldr-x', 16, 9, 24],
                    [br, 16]
                ]
            ),
            "catch unwind tail without verified non-null catch-top in x9"
        ],
        [
            "a64-neg-m1-unchecked-x27-bump",
            nil,
            xav_a64_dump("xfn_a64m1", [[lbl, "xfn_a64m1"], ['add-i', 27, 27, 16], [ret]]),
            "unchecked heap pointer bump on x27 without x26 limit proof"
        ],
        [
            "a64-neg-m3-paciasp",
            nil,
            xav_a64_dump("xfn_a64m3a", [[lbl, "xfn_a64m3a"], [paciasp], [ret]]),
            "forbidden privileged/system instruction: paciasp"
        ],
        [
            "a64-neg-m3-autiasp",
            nil,
            xav_a64_dump("xfn_a64m3b", [[lbl, "xfn_a64m3b"], [autiasp], [ret]]),
            "forbidden privileged/system instruction: autiasp"
        ],
        [
            "a64-neg-m3-bti",
            nil,
            xav_a64_dump("xfn_a64m3c", [[lbl, "xfn_a64m3c"], [bti], [ret]]),
            "forbidden privileged/system instruction: bti"
        ],
        [
            "a64-neg-m3-retaa",
            nil,
            xav_a64_dump("xfn_a64m3d", [[lbl, "xfn_a64m3d"], [retaa]]),
            "forbidden privileged/system instruction: retaa"
        ],
        [
            "a64-neg-m3-braa",
            nil,
            xav_a64_dump("xfn_a64m3e", [[lbl, "xfn_a64m3e"], [braa, 0, 1]]),
            "forbidden privileged/system instruction: braa"
        ],
        [
            "a64-neg-m3-dc-zva",
            nil,
            xav_a64_dump("xfn_a64m3f", [[lbl, "xfn_a64m3f"], ['dc-zva', 0], [ret]]),
            "forbidden privileged/system instruction: dc-zva"
        ],
        [
            "a64-neg-m3-dc-civac",
            true,
            xav_a64_dump("xfn_a64m3g", [[lbl, "xfn_a64m3g"], ['dc-civac', 0], [ret]]),
            "forbidden privileged/system instruction under --strict-unpriv: dc-civac"
        ],
        [
            "a64-neg-m3-mrs-cntvct",
            nil,
            xav_a64_dump("xfn_a64m3h", [[lbl, "xfn_a64m3h"], ['mrs-cntvct', 0], [ret]]),
            "forbidden privileged/system instruction: mrs-cntvct"
        ],
        [
            "a64-neg-m3-sys",
            nil,
            xav_a64_dump("xfn_a64m3i", [[lbl, "xfn_a64m3i"], [sys, 0, 0, 0, 0], [ret]]),
            "forbidden privileged/system instruction: sys"
        ],
        [
            "a64-neg-m4-and-bm-sp",
            nil,
            xav_a64_dump("xfn_a64m4", [[lbl, "xfn_a64m4"], ['and-bm', 31, 0, 0, 3], [ret]]),
            "invalid logical bitmask operand (rd=31 writes sp)"
        ],
        [
            "a64-neg-tc-wide-stp-spill",
            nil,
            xav_a64_dump("xfn_a64tw", [[lbl, "xfn_a64tw"], ['stp-q-off', 0, 1, 28, 16], [ret]]),
            "forbidden write to private TC slot [x28 + 256]"
        ],
        [
            "a64-neg-clo-self-clobber-and",
            nil,
            xav_a64_dump(
                "xfn_a64csc",
                [
                    [lbl, "xfn_a64csc"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['and-bm', 0, 0, 0, 2],
                    ['cmp-i', 0, 4],
                    [bcond, "ne", ".Lbad"],
                    ['ldur-x', 16, 0, 4],
                    [blr, 16],
                    [lbl, ".Lbad"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unvalidated indirect call blr x16"
        ]
    ].

%% Negative AArch64 MIR fixtures group 5: Round-2 adversarial fixes (A-1..A-3, B-H1, B-H2).
% local
% -spec xav_a64_neg_round2_cases() -> list().
xav_a64_neg_round2_cases() ->
    [
        [
            "a64-neg-a1-crec-merge-launder",
            nil,
            xav_a64_dump(
                "xfn_a64a1",
                [
                    [lbl, "xfn_a64a1"],
                    [cbz, 1, ".La1_b"],
                    [movz, 17, 8704, 0],
                    ['add-r', 2, 28, 17],
                    [b, ".La1_m"],
                    [lbl, ".La1_b"],
                    [movz, 2, 0, 0],
                    [lbl, ".La1_m"],
                    ['str-x', 0, 2, 0],
                    [ret]
                ]
            ),
            "unverified catch record field store at [x28 + 8704]"
        ],
        [
            "a64-neg-a2-adr-str-escape-x28",
            nil,
            xav_a64_dump("xfn_a64a2", [[lbl, "xfn_a64a2"], ['adr-str-x', 28, 17, "xglb_leak"], [ret]]),
            "forbidden adr-str-x escaping TC/frame/stack pointer"
        ],
        [
            "a64-neg-a3-casal-clobber-x28",
            nil,
            xav_a64_dump("xfn_a64a3a", [[lbl, "xfn_a64a3a"], ['casal-x', 28, 0, 1], [ret]]),
            "forbidden modification of TC register x28"
        ],
        [
            "a64-neg-a3-casal-clobber-x19",
            nil,
            xav_a64_dump("xfn_a64a3c", [[lbl, "xfn_a64a3c"], ['casal-x', 19, 0, 1], [ret]]),
            "unrestored callee-saved register"
        ],
        [
            "a64-neg-a3-casal-escape-x28",
            nil,
            xav_a64_dump("xfn_a64a3b", [[lbl, "xfn_a64a3b"], ['casal-x', 0, 28, 1], [ret]]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-bh1-stale-hp-pre",
            nil,
            xav_a64_dump(
                "xfn_a64bh1",
                [
                    [lbl, "xfn_a64bh1"],
                    ['add-i', 16, 27, 2048],
                    ['cmp-r', 16, 26],
                    [bcond, "hi", ".Lbh1_s"],
                    ['add-i', 27, 27, 2048],
                    ['cmp-r', 16, 26],
                    [bcond, "hi", ".Lbh1_s"],
                    ['add-i', 27, 27, 2048],
                    [ret],
                    [lbl, ".Lbh1_s"],
                    [ret]
                ]
            ),
            "unchecked heap pointer bump on x27 without x26 limit proof"
        ],
        [
            "a64-neg-bh2-clobber-saved-x9",
            nil,
            xav_a64_dump(
                "xfn_a64bh2",
                [
                    [lbl, "xfn_a64bh2"],
                    ['ldr-x', 9, 28, 208],
                    [cbz, 9, ".Lbh2_z"],
                    ['stp-pre', 9, 30, 31, -2],
                    ['str-x', 0, 31, 0],
                    ['ldp-post', 9, 30, 31, 2],
                    ['ldr-x', 29, 9, 8],
                    ['ldr-x', 16, 9, 16],
                    ['mov-rr', 31, 16],
                    ['ldr-x', 16, 9, 24],
                    [br, 16],
                    [lbl, ".Lbh2_z"],
                    [ret]
                ]
            ),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ]
    ].

%% Negative AArch64 MIR fixtures group 6 (B4 red-team, part 1): the B4-1 ldp-post x29/x30 reload and B4-3 catch
%% record head fixes, then LSE/exclusive/indexed stores, TC span edges, sp arithmetic and frame pairing shapes.
% local
% -spec xav_a64_neg_b4_cases_a() -> list().
xav_a64_neg_b4_cases_a() ->
    [
        [
            "a64-neg-b4-ldp-post-x30",
            nil,
            xav_a64_dump(
                "xfn_b4n1",
                [[lbl, "xfn_b4n1"], ['stp-pre', 0, 1, 31, -2], ['ldp-post', 1, 30, 31, 2], [ret]]
            ),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ],
        [
            "a64-neg-b4-ldp-post-x29",
            nil,
            xav_a64_dump(
                "xfn_b4n2",
                [[lbl, "xfn_b4n2"], ['stp-pre', 0, 1, 31, -2], ['ldp-post', 29, 2, 31, 2], [ret]]
            ),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ],
        [
            "a64-neg-b4-ldp-post-9-30-unverified",
            nil,
            xav_a64_dump(
                "xfn_b4n3",
                [[lbl, "xfn_b4n3"], ['stp-pre', 9, 0, 31, -2], ['ldp-post', 9, 30, 31, 2], [ret]]
            ),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ],
        [
            "a64-neg-b4-fps-unframed-clobber-lr",
            true,
            xav_a64_dump(
                "xfn_b4r1",
                [
                    [lbl, "xfn_b4r1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['str-x', 0, 31, 8],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "store overwrites saved x29/x30 or caller frame"
        ],
        [
            "a64-neg-b4-forge-initial-frame-handler",
            true,
            xav_a64_dump(
                "xfn_b4r2",
                [
                    [lbl, "xfn_b4r2"],
                    ['add-i12', 1, 28, 2],
                    ['add-i', 1, 1, 512],
                    ['str-x', 0, 1, 24],
                    ['str-x', 1, 28, 208],
                    ['ldr-x', 9, 28, 208],
                    [cbz, 9, ".Lb4r2"],
                    ['ldr-x', 29, 9, 8],
                    ['ldr-x', 16, 9, 16],
                    ['mov-rr', 31, 16],
                    ['ldr-x', 16, 9, 24],
                    [br, 16],
                    [lbl, ".Lb4r2"],
                    [ret]
                ]
            ),
            "unverified catch record field store at [x28 + 8728]"
        ],
        [
            "a64-neg-b4-catch-top-integer",
            true,
            xav_a64_dump("xfn_b4r3", [[lbl, "xfn_b4r3"], [movz, 0, 4660, 0], ['str-x', 0, 28, 208], [ret]]),
            "catch top [x28 + 208] set to an unverified catch record"
        ],
        [
            "a64-neg-b4-catch-top-str-w-212",
            true,
            xav_a64_dump("xfn_b4r6", [[lbl, "xfn_b4r6"], [movz, 0, 4660, 0], ['str-w', 0, 28, 212], [ret]]),
            "forbidden write to private TC slot [x28 + 212]"
        ],
        [
            "a64-neg-b4-catch-top-str-b-209",
            true,
            xav_a64_dump("xfn_b4r7", [[lbl, "xfn_b4r7"], [movz, 0, 52, 0], ['str-b', 0, 28, 209], [ret]]),
            "forbidden write to private TC slot [x28 + 209]"
        ],
        [
            "a64-neg-b4-catch-top-stur-204",
            true,
            xav_a64_dump("xfn_b4r8", [[lbl, "xfn_b4r8"], [movz, 0, 52, 0], ['stur-x', 0, 28, 204], [ret]]),
            "forbidden write to private TC slot [x28 + 204]"
        ],
        [
            "a64-neg-b4-crec-handler-integer",
            true,
            xav_a64_dump(
                "xfn_b4r4",
                [
                    [lbl, "xfn_b4r4"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['ldr-x', 9, 28, 208],
                    ['add-i', 10, 9, 32],
                    [movz, 12, 63392, 0],
                    ['add-r', 11, 28, 12],
                    ['cmp-r', 10, 11],
                    [bcond, "cs", ".Lb4r4"],
                    [movz, 0, 4660, 0],
                    ['str-x', 9, 10, 0],
                    ['str-x', 29, 10, 8],
                    ['mov-rr', 12, 31],
                    ['str-x', 12, 10, 16],
                    ['str-x', 0, 10, 24],
                    ['str-x', 10, 28, 208],
                    [lbl, ".Lb4r4"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "catch record field store outside the verified catch-enter sequence"
        ],
        [
            "a64-neg-b4-stp-head-wrong-field",
            true,
            xav_a64_dump(
                "xfn_b4r5",
                [
                    [lbl, "xfn_b4r5"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['ldr-x', 1, 28, 208],
                    ['add-i12', 2, 28, 2],
                    ['add-i', 2, 2, 528],
                    ['stp-off', 1, 29, 2, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unverified catch record field store at [x28 + 8720]"
        ],
        [
            "a64-neg-b4-crec-stp-head-plain",
            true,
            xav_a64_dump(
                "xfn_b4n4",
                [
                    [lbl, "xfn_b4n4"],
                    ['ldr-x', 1, 28, 208],
                    ['add-i', 2, 1, 32],
                    [movz, 12, 63392, 0],
                    ['add-r', 11, 28, 12],
                    ['cmp-r', 2, 11],
                    [bcond, "cs", ".Lf"],
                    [movz, 0, 5, 0],
                    ['stp-off', 0, 29, 2, 0],
                    [lbl, ".Lf"],
                    [ret]
                ]
            ),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-b4-crec-stp-head-not-fp",
            true,
            xav_a64_dump(
                "xfn_b4n5",
                [
                    [lbl, "xfn_b4n5"],
                    ['ldr-x', 1, 28, 208],
                    ['add-i', 2, 1, 32],
                    [movz, 12, 63392, 0],
                    ['add-r', 11, 28, 12],
                    ['cmp-r', 2, 11],
                    [bcond, "cs", ".Lf"],
                    ['stp-off', 1, 29, 2, 1],
                    [lbl, ".Lf"],
                    [ret]
                ]
            ),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-b4-stlxr-x28",
            nil,
            xav_a64_dump("xfn_b4n6", [[lbl, "xfn_b4n6"], ['stlxr-x', 1, 0, 28], [ret]]),
            "forbidden indexed/atomic store through frame/stack/TC base x28"
        ],
        [
            "a64-neg-b4-ldaddal-sp",
            nil,
            xav_a64_dump("xfn_b4n7", [[lbl, "xfn_b4n7"], ['ldaddal-x', 0, 1, 31], [ret]]),
            "forbidden indexed/atomic store through frame/stack/TC base x31"
        ],
        [
            "a64-neg-b4-swpal-x29",
            nil,
            xav_a64_dump(
                "xfn_b4n8",
                [
                    [lbl, "xfn_b4n8"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['swpal-x', 0, 1, 29],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden indexed/atomic store through frame/stack/TC base x29"
        ],
        [
            "a64-neg-b4-str-rx-sp",
            nil,
            xav_a64_dump("xfn_b4n9", [[lbl, "xfn_b4n9"], ['str-rx', 0, 31, 1, 0], [ret]]),
            "forbidden indexed/atomic store through frame/stack/TC base x31"
        ],
        [
            "a64-neg-b4-stur-neg-tc",
            nil,
            xav_a64_dump("xfn_b4n10", [[lbl, "xfn_b4n10"], ['stur-x', 0, 28, -8], [ret]]),
            "forbidden write to private TC slot [x28 + -8]"
        ],
        [
            "a64-neg-b4-tc-pair-span",
            nil,
            xav_a64_dump("xfn_b4n11", [[lbl, "xfn_b4n11"], ['stp-off', 0, 1, 28, 32], [ret]]),
            "forbidden write to private TC slot [x28 + 256]"
        ],
        [
            "a64-neg-b4-sp-add-ext-dyn",
            nil,
            xav_a64_dump("xfn_b4n12", [[lbl, "xfn_b4n12"], ['add-ext', 31, 31, 0], [ret]]),
            "unknown dynamic sp adjustment"
        ],
        [
            "a64-neg-b4-sp-mov-rr",
            nil,
            xav_a64_dump("xfn_b4n13", [[lbl, "xfn_b4n13"], ['mov-rr', 31, 0], [ret]]),
            "untracked modification of sp"
        ],
        [
            "a64-neg-b4-sp-from-gpr",
            nil,
            xav_a64_dump("xfn_b4n14", [[lbl, "xfn_b4n14"], ['add-i', 31, 0, 16], [ret]]),
            "sp set from non-sp base register"
        ],
        [
            "a64-neg-b4-sp-unaligned-sub12",
            nil,
            xav_a64_dump("xfn_b4n15", [[lbl, "xfn_b4n15"], ['sub-i', 31, 31, 24], [ret]]),
            "unaligned stack pointer sp (-24)"
        ],
        [
            "a64-neg-b4-sp-raise-unframed",
            nil,
            xav_a64_dump("xfn_b4n16", [[lbl, "xfn_b4n16"], ['add-i', 31, 31, 16], [ret]]),
            "stack pointer sp raised above frame base"
        ],
        [
            "a64-neg-b4-stp-pre-positive",
            nil,
            xav_a64_dump("xfn_b4n17", [[lbl, "xfn_b4n17"], ['stp-pre', 0, 1, 31, 2], [ret]]),
            "unbalanced or out-of-frame stp-pre on sp"
        ],
        [
            "a64-neg-b4-ldp-post-above-entry",
            nil,
            xav_a64_dump("xfn_b4n18", [[lbl, "xfn_b4n18"], ['ldp-post', 0, 1, 31, 2], [ret]]),
            "unbalanced ldp-post on sp"
        ],
        [
            "a64-neg-b4-x30-adr",
            nil,
            xav_a64_dump("xfn_b4n19", [[lbl, "xfn_b4n19"], ['adr-lbl', 30, ".Lx"], [lbl, ".Lx"], [ret]]),
            "corrupted link register x30"
        ],
        [
            "a64-neg-b4-x29-ldp-off",
            nil,
            xav_a64_dump(
                "xfn_b4n20",
                [
                    [lbl, "xfn_b4n20"],
                    ['stp-pre', 0, 1, 31, -2],
                    ['ldp-off', 29, 0, 31, 0],
                    ['ldp-post', 2, 3, 31, 2],
                    [ret]
                ]
            ),
            "corrupted frame pointer x29"
        ],
        [
            "a64-neg-b4-x25-ldp-post",
            nil,
            xav_a64_dump(
                "xfn_b4n21",
                [[lbl, "xfn_b4n21"], ['stp-pre', 0, 1, 31, -2], ['ldp-post', 25, 0, 31, 2], [ret]]
            ),
            "unrestored callee-saved register"
        ],
        [
            "a64-neg-b4-cs-wrong-slot",
            nil,
            xav_a64_dump(
                "xfn_b4n22",
                [
                    [lbl, "xfn_b4n22"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-x', 19, 29, -16],
                    ['stur-x', 0, 29, -8],
                    [movz, 19, 1, 0],
                    ['ldur-x', 19, 29, -8],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register"
        ],
        [
            "a64-neg-b4-blr-frameless",
            nil,
            xav_a64_dump(
                "xfn_b4n23",
                [
                    [lbl, "xfn_b4n23"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 0, 4],
                    [blr, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "call clobbers unsaved link register x30"
        ],
        [
            "a64-neg-b4-x18-ldp-off",
            nil,
            xav_a64_dump(
                "xfn_b4n24",
                [
                    [lbl, "xfn_b4n24"],
                    ['stp-pre', 0, 1, 31, -2],
                    ['ldp-off', 18, 0, 31, 0],
                    ['ldp-post', 2, 3, 31, 2],
                    [ret]
                ]
            ),
            "forbidden write to platform register x18"
        ]
    ].

%% Negative AArch64 MIR fixtures group 7 (B4 red-team, part 2): reserved registers, provenance laundering into FP and
%% global stores, call/branch policy, operand shapes, and the B4-2 and-bm0 jump-table bound fix with table edges.
% local
% -spec xav_a64_neg_b4_cases_b() -> list().
xav_a64_neg_b4_cases_b() ->
    [
        [
            "a64-neg-b4-x28-ldaddal-rt",
            nil,
            xav_a64_dump("xfn_b4n25", [[lbl, "xfn_b4n25"], ['ldaddal-x', 0, 28, 1], [ret]]),
            "forbidden modification of TC register x28"
        ],
        [
            "a64-neg-b4-x26-csel",
            nil,
            xav_a64_dump("xfn_b4n26", [[lbl, "xfn_b4n26"], [csel, 26, 0, 1, "eq"], [ret]]),
            "forbidden modification of heap-limit register x26"
        ],
        [
            "a64-neg-b4-x27-bump-12",
            nil,
            xav_a64_dump("xfn_b4n27", [[lbl, "xfn_b4n27"], [movz, 1, 12, 0], ['add-r', 27, 27, 1], [ret]]),
            "unchecked heap pointer bump on x27 without x26 limit proof"
        ],
        [
            "a64-neg-b4-x27-ld-wrong-tc",
            nil,
            xav_a64_dump("xfn_b4n28", [[lbl, "xfn_b4n28"], ['ldr-x', 27, 28, 8], [ret]]),
            "corrupted heap pointer x27"
        ],
        [
            "a64-neg-b4-adr-str-code",
            nil,
            xav_a64_dump("xfn_b4n29", [[lbl, "xfn_b4n29"], ['adr-str-x', 0, 17, "xfn_b4n29"], [ret]]),
            "forbidden adr-str-x to non-global/counter label: xfn_b4n"
        ],
        [
            "a64-neg-b4-tc-add-r-unk",
            nil,
            xav_a64_dump("xfn_b4n30", [[lbl, "xfn_b4n30"], ['add-r', 0, 28, 1], ['str-x', 2, 0, 504], [ret]]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-b4-fmov-sx-x28",
            nil,
            xav_a64_dump("xfn_b4n31", [[lbl, "xfn_b4n31"], ['fmov-sx', 0, 28], [ret]]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        [
            "a64-neg-b4-scvtf-x29",
            nil,
            xav_a64_dump(
                "xfn_b4n32",
                [
                    [lbl, "xfn_b4n32"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['scvtf-dx', 0, 29],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        [
            "a64-neg-b4-vdup-x28",
            nil,
            xav_a64_dump("xfn_b4n33", [[lbl, "xfn_b4n33"], ['v-dup-gpr', d2, 0, 28], [ret]]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        [
            "a64-neg-b4-bl-data",
            nil,
            xav_a64_dump(
                "xfn_b4n34",
                [
                    [lbl, "xfn_b4n34"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [bl, "xstr_1"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden transfer to data/closure label: xstr_1"
        ],
        [
            "a64-neg-b4-b-rt-gc",
            nil,
            xav_a64_dump("xfn_b4n35", [[lbl, "xfn_b4n35"], [b, "rt_gc_run"]]),
            "non-user-callable runtime routine: rt_gc_run"
        ],
        [
            "a64-neg-b4-tail-framed",
            nil,
            xav_a64_dump(
                "xfn_b4n36",
                [[lbl, "xfn_b4n36"], ['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31], [b, "xfn:other"]]
            ),
            "tail branch to xfn:other with unbalanced x29/x30 frame still active"
        ],
        [
            "a64-neg-b4-nested-frame",
            nil,
            xav_a64_dump(
                "xfn_b4n37",
                [
                    [lbl, "xfn_b4n37"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['stp-pre', 29, 30, 31, -2],
                    [ret]
                ]
            ),
            "nested stp-pre x29/x30 while frame is active"
        ],
        [
            "a64-neg-b4-cond-fall-off",
            nil,
            xav_a64_dump("xfn_b4n38", [[lbl, "xfn_b4n38"], [cbz, 0, ".Lx"], [lbl, ".Lx"], [cbz, 1, ".Lx"]]),
            "conditional branch falls off end of function"
        ],
        [
            "a64-neg-b4-unknown-op",
            nil,
            xav_a64_dump("xfn_b4n39", [[lbl, "xfn_b4n39"], [frobnicate, 1, 2], [ret]]),
            "unknown or disallowed AArch64 opcode: frobnicate"
        ],
        [
            "a64-neg-b4-ldp-post-same-reg",
            nil,
            xav_a64_dump(
                "xfn_b4n40",
                [[lbl, "xfn_b4n40"], ['stp-pre', 0, 1, 31, -2], ['ldp-post', 0, 0, 31, 2], [ret]]
            ),
            "invalid ldp-post operand"
        ],
        [
            "a64-neg-b4-stlxr-status-alias",
            nil,
            xav_a64_dump("xfn_b4n41", [[lbl, "xfn_b4n41"], ['stlxr-x', 1, 1, 0], [ret]]),
            "invalid stlxr operand"
        ],
        [
            "a64-neg-b4-orr-bm0-sp",
            nil,
            xav_a64_dump("xfn_b4n42", [[lbl, "xfn_b4n42"], ['orr-bm0', 31, 0, 0, 3], [ret]]),
            "invalid logical bitmask operand (rd=31 writes sp)"
        ],
        [
            "a64-neg-b4-cbz-xzr",
            nil,
            xav_a64_dump("xfn_b4n43", [[lbl, "xfn_b4n43"], [cbz, 31, ".Lx"], [lbl, ".Lx"], [ret]]),
            "invalid cbz/cbnz operand"
        ],
        [
            "a64-neg-b4-no-entry-label",
            nil,
            xav_a64_dump("xfn_b4n44", [[lbl, "xfn_other"], [ret]]),
            "AArch64 function must start with (lbl"
        ],
        [
            "a64-neg-b4-add-ext-sp-unaligned",
            nil,
            xav_a64_dump("xfn_b4n45", [[lbl, "xfn_b4n45"], [movz, 1, 24, 0], ['sub-ext', 31, 31, 1], [ret]]),
            "unaligned or out-of-range sp ext adjustment"
        ],
        [
            "a64-neg-b4-stp-pre-out-of-frame",
            nil,
            xav_a64_dump(
                "xfn_b4n46",
                [
                    [lbl, "xfn_b4n46"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['stp-pre', 0, 1, 31, 0],
                    [ret]
                ]
            ),
            "unbalanced or out-of-frame stp-pre on sp"
        ],
        [
            "a64-neg-b4-tc-ffi-slot-strict",
            true,
            xav_a64_dump(
                "xfn_b4n47",
                [[lbl, "xfn_b4n47"], ['add-i12', 17, 28, 17], ['str-x', 0, 17, 384], [ret]]
            ),
            "forbidden write to private TC slot [x28 + 70016]"
        ],
        [
            "a64-neg-b4-x27-ld-ffi-strict",
            true,
            xav_a64_dump(
                "xfn_b4n48",
                [[lbl, "xfn_b4n48"], ['add-i12', 17, 28, 17], ['ldr-x', 27, 17, 384], [ret]]
            ),
            "corrupted heap pointer x27"
        ],
        [
            "a64-neg-b4-jtbl-and-bm0",
            nil,
            xav_a64_jtbl_dump(
                "xfn_b4j1",
                [
                    [lbl, "xfn_b4j1"],
                    ['and-bm0', 1, 0, 0, 1],
                    ['adr-lbl', 16, "xjtbl_b4j1"],
                    ['ldr-rx', 16, 16, 1, 1],
                    [br, 16],
                    [lbl, "xjta_b4j1"],
                    [movz, 0, 7, 0],
                    [ret],
                    [lbl, "xjtd_b4j1"],
                    [movz, 0, 15, 0],
                    [ret]
                ],
                [["xjtbl_b4j1", "xjta_b4j1", "xjtd_b4j1", "xjtd_b4j1", "xjtd_b4j1"]]
            ),
            "index x1 not proven in [0, 4)"
        ],
        [
            "a64-neg-b4-jtbl-hi-span",
            nil,
            xav_a64_jtbl_dump(
                "xfn_b4j2",
                [
                    [lbl, "xfn_b4j2"],
                    ['cmp-i', 0, 3],
                    [bcond, "hi", "xjtd_b4j2"],
                    ['adr-lbl', 16, "xjtbl_b4j2"],
                    ['ldr-rx', 16, 16, 0, 1],
                    [br, 16],
                    [lbl, "xjta_b4j2"],
                    [movz, 0, 7, 0],
                    [ret],
                    [lbl, "xjtd_b4j2"],
                    [movz, 0, 15, 0],
                    [ret]
                ],
                [["xjtbl_b4j2", "xjta_b4j2", "xjtd_b4j2", "xjtd_b4j2"]]
            ),
            "bound 4 exceeds table span 3"
        ],
        [
            "a64-neg-b4-jtbl-idx-is-base",
            nil,
            xav_a64_jtbl_dump(
                "xfn_b4j3",
                [
                    [lbl, "xfn_b4j3"],
                    ['and-bm', 16, 0, 0, 1],
                    ['adr-lbl', 16, "xjtbl_b4j3"],
                    ['ldr-rx', 16, 16, 16, 1],
                    [br, 16],
                    [lbl, "xjta_b4j3"],
                    [ret]
                ],
                [["xjtbl_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3"]]
            ),
            "unvalidated indirect branch br x16"
        ],
        [
            "a64-neg-b4-jtbl-unscaled",
            nil,
            xav_a64_jtbl_dump(
                "xfn_b4j4",
                [
                    [lbl, "xfn_b4j4"],
                    ['and-bm', 1, 0, 0, 1],
                    ['adr-lbl', 16, "xjtbl_b4j4"],
                    ['ldr-rx', 16, 16, 1, 0],
                    [br, 16],
                    [lbl, "xjta_b4j4"],
                    [ret]
                ],
                [["xjtbl_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4"]]
            ),
            "unvalidated indirect branch br x16"
        ],
        [
            "a64-neg-b4-jtbl-nonlocal-slot",
            nil,
            xav_a64_jtbl_dump(
                "xfn_b4j5",
                [
                    [lbl, "xfn_b4j5"],
                    ['and-bm', 1, 0, 0, 0],
                    ['adr-lbl', 16, "xjtbl_b4j5"],
                    ['ldr-rx', 16, 16, 1, 1],
                    [br, 16],
                    [lbl, "xjta_b4j5"],
                    [ret]
                ],
                [["xjtbl_b4j5", "xjta_b4j5", "xfn_other"]]
            ),
            "target xfn_other is not a local label"
        ],
        [
            "a64-neg-b4-jtbl-cbz-other-reg",
            nil,
            xav_a64_jtbl_dump(
                "xfn_b4j6",
                [
                    [lbl, "xfn_b4j6"],
                    [cbz, 1, ".Lb4j6"],
                    [ret],
                    [lbl, ".Lb4j6"],
                    ['adr-lbl', 16, "xjtbl_b4j6"],
                    ['ldr-rx', 16, 16, 0, 1],
                    [br, 16],
                    [lbl, "xjta_b4j6"],
                    [ret]
                ],
                [["xjtbl_b4j6", "xjta_b4j6"]]
            ),
            "index x0 not proven in [0, 1)"
        ]
    ].

%% B4 positive fixtures: the real h.catch.enter record head written as one {previous top, x29} pair (rejected as a
%% pointer escape before B4-3; it returns nil, as a TC address left in x0 is a refused result) and the verified
%% catch-top spill `stp-pre 9 30` / `ldp-post 9 30` around a call.
% local
% -spec xav_a64_b4_pos_cases() -> list().
xav_a64_b4_pos_cases() ->
    [
        [
            "a64-pos-b4-catch-enter-pair",
            true,
            xav_a64_dump(
                "xfn_b4p1",
                [
                    [lbl, "xfn_b4p1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['ldr-x', 1, 28, 208],
                    [cbz, 1, ".Lb4p1i"],
                    ['add-i', 2, 1, 32],
                    ['add-i12', 0, 28, 15],
                    ['add-i', 0, 0, 1952],
                    ['cmp-r', 2, 0],
                    [bcond, "cs", ".Lb4p1f"],
                    [b, ".Lb4p1g"],
                    [lbl, ".Lb4p1i"],
                    ['add-i12', 2, 28, 2],
                    ['add-i', 2, 2, 512],
                    [lbl, ".Lb4p1g"],
                    ['stp-off', 1, 29, 2, 0],
                    ['mov-rr', 0, 31],
                    ['str-x', 0, 2, 16],
                    ['adr-lbl', 0, ".Lb4p1h"],
                    ['str-x', 0, 2, 24],
                    ['str-x', 2, 28, 208],
                    ['ldr-x', 16, 28, 208],
                    ['ldr-x', 16, 16, 0],
                    ['str-x', 16, 28, 208],
                    [lbl, ".Lb4p1h"],
                    [lbl, ".Lb4p1f"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-b4-catch-top-spill",
            true,
            xav_a64_dump(
                "xfn_b4p2",
                [
                    [lbl, "xfn_b4p2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['ldr-x', 9, 28, 208],
                    [cbz, 9, "rt_unwind_return"],
                    ['stp-pre', 9, 30, 31, -2],
                    [bl, "rt_b_cons"],
                    ['ldp-post', 9, 30, 31, 2],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ]
    ].

%% Build a framed function that runs `pre`, tag-4 guards x0, copies it into x9 and calls its code word with `blr`
%% (the W6 closure-provenance fixtures vary only how x0 is produced).
% local
% -spec xav_a64_w6_clo_call(string(), list()) -> list().
xav_a64_w6_clo_call(Fname, Pre) ->
    xav_a64_dump(
        Fname,
        ([[lbl, Fname], ['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31], ['sub-i', 31, 31, 32]] ++ (Pre ++ [
            ['and-bm', 17, 0, 0, 2],
            ['cmp-i', 17, 4],
            [bcond, "ne", ".Lx"],
            ['ldur-x', 17, 0, 12],
            ['cmp-i', 17, 1],
            [bcond, "ne", ".Lx"],
            ['mov-rr', 9, 0],
            ['ldur-x', 16, 0, 4],
            [blr, 16],
            [lbl, ".Lx"],
            ['mov-rr', 31, 29],
            ['ldp-post', 29, 30, 31, 2],
            [ret]
        ]))
    ).

%% Build a frameless function that runs `pre`, then tail-calls rt_tail_guard (guard code 1 in x11).
% local
% -spec xav_a64_w6_tail_guard(string(), list()) -> list().
xav_a64_w6_tail_guard(Fname, Pre) ->
    xav_a64_dump2(Fname, ([[lbl, Fname]] ++ (Pre ++ [[movz, 11, 1, 0], [b, "rt_tail_guard"]]))).

%% Negative W6 fixtures (A7 closure provenance, part 1): forged values reaching the tag-4 guard through constants,
%% label addresses, ALU results, merges, FP moves, own stack slots, thread-context words and static data loads.
% local
% -spec xav_a64_neg_w6_a7_cases_a() -> list().
xav_a64_neg_w6_a7_cases_a() ->
    [
        [
            "a64-neg-w6-a7-data-label-blr",
            true,
            xav_a64_dump(
                "xfn_t",
                [
                    [lbl, "xfn_t"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_7", 4],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['ldur-x', 16, 0, 4],
                    [blr, 16],
                    [lbl, ".Lx"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-movz-movk-blr",
            true,
            xav_a64_w6_clo_call("xfn_w6a2", [[movz, 0, 4, 0], [movk, 0, 4096, 1]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-data-label-br",
            true,
            xav_a64_dump(
                "xfn_w6a3",
                [
                    [lbl, "xfn_w6a3"],
                    ['adr-lbl-add', 0, "xstr_7", 4],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 0, 4],
                    [br, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "unvalidated indirect branch br x16"
        ],
        [
            "a64-neg-w6-a7-movz-movk-br",
            true,
            xav_a64_dump(
                "xfn_w6a4",
                [
                    [lbl, "xfn_w6a4"],
                    [movz, 0, 4, 0],
                    [movk, 0, 4096, 1],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 0, 4],
                    [br, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "unvalidated indirect branch br x16"
        ],
        [
            "a64-neg-w6-a7-alu-param",
            true,
            xav_a64_w6_clo_call("xfn_w6a5", [['add-i', 0, 0, 4]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-local-label",
            nil,
            xav_a64_w6_clo_call("xfn_w6a6", [['adr-lbl-add', 0, ".Lx", 4]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-fn-entry",
            true,
            xav_a64_w6_clo_call("xfn_w6a7", [['adr-lbl-add', 0, "xfn_w6a7", 4]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-stack-launder",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6a8",
                [[movz, 0, 4, 0], [movk, 0, 4096, 1], ['stur-x', 0, 29, -16], ['ldur-x', 0, 29, -16]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-stack-uninit",
            true,
            xav_a64_w6_clo_call("xfn_w6a9", [['ldur-x', 0, 29, -16]]),
            "read of unwritten stack bytes"
        ],
        [
            "a64-neg-w6-a7-stack-partial",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6a10",
                [['stur-x', 0, 29, -16], ['stur-w', 1, 29, -12], ['ldur-x', 0, 29, -16]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-stack-released",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6a11",
                [['stp-pre', 0, 1, 31, -2], ['ldp-post', 2, 3, 31, 2], ['ldur-x', 0, 31, -16]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-tc-extra-arg",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6a12",
                [[movz, 1, 4, 0], [movk, 1, 4096, 1], ['str-x', 1, 28, 512], ['ldr-x', 0, 28, 512]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-tc-mv-root",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6a13",
                [[movz, 1, 4, 0], [movk, 1, 4096, 1], ['str-x', 1, 28, 240], ['ldr-x', 0, 28, 240]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-tc-partial",
            true,
            xav_a64_w6_clo_call("xfn_w6a14", [['str-w', 1, 28, 512], ['ldr-x', 0, 28, 512]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-merge",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6a15",
                [[cbz, 1, ".La"], [movz, 0, 4, 0], [movk, 0, 4096, 1], [lbl, ".La"]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-csel",
            true,
            xav_a64_w6_clo_call("xfn_w6a16", [[movz, 2, 4, 0], [movk, 2, 4096, 1], [csel, 0, 0, 2, "eq"]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-fmov-launder",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6a17",
                [[movz, 1, 4, 0], [movk, 1, 4096, 1], ['fmov-dx', 0, 1], ['fmov-xd', 0, 0]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-static-str-load",
            true,
            xav_a64_w6_clo_call("xfn_w6a18", [['adr-lbl-add', 1, "xstr_7", 2], ['ldur-x', 0, 1, 6]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-static-pool-load",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6a19",
                [['adr-lbl', 1, "xba_dfk_1"], ['add-i', 1, 1, 0], ['ldr-x', 0, 1, 0]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-partial-load",
            true,
            xav_a64_w6_clo_call("xfn_w6a20", [['ldr-w', 0, 1, 0]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-x27-launder",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6a21",
                [[movz, 1, 4, 0], [movk, 1, 4096, 1], ['str-x', 1, 27, 0], ['ldr-x', 0, 27, 0]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-unk-ptr-load",
            true,
            xav_a64_w6_clo_call("xfn_w6a22", [['orr-r', 2, 31, 28], ['ldr-x', 0, 2, 512]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-movz-tag4",
            true,
            xav_a64_w6_clo_call("xfn_w6a23", [[movz, 0, 4100, 0]]),
            "unvalidated indirect call blr x16"
        ]
    ].

%% Negative W6 fixtures (A7 closure provenance, part 2): the closure environment x9 and the runtime sinks that call a
%% register-supplied closure or code address (rt_call_clo*, rt_b_funcall / rt_b_apply argv[0], rt_tail_guard x10,
%% rt_alloc_clo code pointer).
% local
% -spec xav_a64_neg_w6_a7_cases_b() -> list().
xav_a64_neg_w6_a7_cases_b() ->
    [
        [
            "a64-neg-w6-a7-x9-env-blr",
            true,
            xav_a64_dump(
                "xfn_w6b1",
                [
                    [lbl, "xfn_w6b1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['adr-lbl-add', 9, "xstr_7", 4],
                    ['ldur-x', 16, 0, 4],
                    [blr, 16],
                    [lbl, ".Lx"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "closure call blr x16 without a guarded closure environment in x9"
        ],
        [
            "a64-neg-w6-a7-x9-env-br",
            true,
            xav_a64_dump(
                "xfn_w6b2",
                [
                    [lbl, "xfn_w6b2"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    [movz, 9, 4, 0],
                    ['ldur-x', 16, 0, 4],
                    [br, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "closure tail br x16 without a guarded closure environment in x9"
        ],
        [
            "a64-neg-w6-a7-x9-env-clobbered",
            true,
            xav_a64_dump(
                "xfn_w6b3",
                [
                    [lbl, "xfn_w6b3"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['add-i', 9, 9, 0],
                    ['ldur-x', 16, 0, 4],
                    [blr, 16],
                    [lbl, ".Lx"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "closure call blr x16 without a guarded closure environment in x9"
        ],
        [
            "a64-neg-w6-a7-call-clo-forged",
            true,
            xav_a64_dump(
                "xfn_w6b4",
                [
                    [lbl, "xfn_w6b4"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 4, 0],
                    [movk, 0, 4096, 1],
                    [movz, 1, 0, 0],
                    [bl, "rt_call_clo"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ],
        [
            "a64-neg-w6-a7-call-clo-data-label",
            nil,
            xav_a64_dump(
                "xfn_w6b5",
                [
                    [lbl, "xfn_w6b5"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "xstr_7", 4],
                    [bl, "rt_call_clo"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ],
        [
            "a64-neg-w6-a7-funcall-argv-forged",
            true,
            xav_a64_dump(
                "xfn_w6b6",
                [
                    [lbl, "xfn_w6b6"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 2, 4, 0],
                    [movk, 2, 4096, 1],
                    ['stur-x', 2, 29, -16],
                    [movz, 0, 1, 0],
                    ['sub-i', 1, 29, 16],
                    [bl, "rt_b_funcall"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "closure dispatcher rt_b_funcall called with an unverified closure value in argv[0]"
        ],
        [
            "a64-neg-w6-a7-apply-argv-unknown",
            true,
            xav_a64_dump(
                "xfn_w6b7",
                [
                    [lbl, "xfn_w6b7"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 2, 0],
                    [bl, "rt_b_apply"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "closure dispatcher rt_b_apply called with an unverified closure value in argv[0]"
        ],
        [
            "a64-neg-w6-a7-tail-guard-int",
            true,
            xav_a64_w6_tail_guard("xfn_w6b8", [[movz, 10, 4096, 0]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-cond",
            true,
            xav_a64_dump(
                "xfn_w6b9",
                [[lbl, "xfn_w6b9"], [movz, 10, 4096, 0], [movz, 11, 1, 0], [cbz, 0, "rt_tail_guard"], [ret]]
            ),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-disp",
            true,
            xav_a64_w6_tail_guard(
                "xfn_w6b10",
                [['adr-lbl', 10, "rt_call_clo"], [movz, 0, 4, 0], [movk, 0, 4096, 1]]
            ),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-trap",
            nil,
            xav_a64_w6_tail_guard("xfn_w6b11", [['adr-lbl', 10, "rt_unwind_return"]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-self",
            nil,
            xav_a64_w6_tail_guard("xfn_w6b12", [['adr-lbl', 10, "rt_tail_guard"]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-no-env",
            true,
            xav_a64_w6_tail_guard(
                "xfn_w6b13",
                [['and-bm', 17, 0, 0, 2], ['cmp-i', 17, 4], [bcond, "ne", "rt_err_notfn"], ['ldur-x', 10, 0, 4]]
            ),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-alloc-clo-int",
            true,
            xav_a64_dump(
                "xfn_w6b14",
                [
                    [lbl, "xfn_w6b14"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 0, 4096, 0],
                    [movz, 1, 1, 0],
                    [movz, 2, 1, 0],
                    [movz, 3, 7, 0],
                    [bl, "rt_alloc_clo"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ],
        [
            "a64-neg-w6-a7-alloc-clo-disp",
            true,
            xav_a64_dump(
                "xfn_w6b15",
                [
                    [lbl, "xfn_w6b15"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl', 0, "rt_b_funcall"],
                    [bl, "rt_alloc_clo"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ],
        [
            "a64-neg-w6-a7-alloc-clo-data",
            true,
            xav_a64_dump(
                "xfn_w6b16",
                [
                    [lbl, "xfn_w6b16"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl', 0, "xstr_7"],
                    [bl, "rt_alloc_clo"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ],
        [
            "a64-neg-w6-a7-alloc-clo-entry-plus",
            true,
            xav_a64_dump2(
                "xfn_w6b17",
                [
                    [lbl, "xfn_w6b17"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl', 0, "xfn_w6sib"],
                    ['add-i', 0, 0, 4],
                    [bl, "rt_alloc_clo"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ]
    ].

%% Negative W6 fixtures (A6): unsaved writes of the callee-saved FP/SIMD registers d8..d15 (scalar, load, NEON lane and
%% vector destinations), wrong-slot / partial / overwritten restores, and tail exits with a dirty register.
% local
% -spec xav_a64_neg_w6_a6_cases() -> list().
xav_a64_neg_w6_a6_cases() ->
    [
        [
            "a64-neg-w6-a6-fmov-dx-d8",
            true,
            xav_a64_dump("xfn_t", [[lbl, "xfn_t"], ['fmov-dx', 8, 0], [ret]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-fadd-d8",
            true,
            xav_a64_dump("xfn_t", [[lbl, "xfn_t"], ['fadd-d', 8, 0, 1], [ret]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-ldr-q8",
            true,
            xav_a64_dump("xfn_t", [[lbl, "xfn_t"], ['ldr-q', 8, 0, 0], [ret]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-movi0-d8",
            true,
            xav_a64_dump("xfn_t", [[lbl, "xfn_t"], ['v-movi0', 8], [ret]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-dup-elt-d15",
            true,
            xav_a64_dump("xfn_w6c5", [[lbl, "xfn_w6c5"], ['v-dup-elt', s4, 15, 0, 1], [ret]]),
            "unrestored callee-saved register(s) mask=16384"
        ],
        [
            "a64-neg-w6-a6-v-add-d9",
            true,
            xav_a64_dump("xfn_w6c6", [[lbl, "xfn_w6c6"], ['v-add', s4, 9, 0, 1], [ret]]),
            "unrestored callee-saved register(s) mask=256"
        ],
        [
            "a64-neg-w6-a6-scvtf-d12",
            true,
            xav_a64_dump("xfn_w6c7", [[lbl, "xfn_w6c7"], ['scvtf-dx', 12, 0], [ret]]),
            "unrestored callee-saved register(s) mask=2048"
        ],
        [
            "a64-neg-w6-a6-fmadd-d13",
            true,
            xav_a64_dump("xfn_w6c8", [[lbl, "xfn_w6c8"], ['fmadd-d', 13, 0, 1, 2], [ret]]),
            "unrestored callee-saved register(s) mask=4096"
        ],
        [
            "a64-neg-w6-a6-ldp-d-unsaved",
            true,
            xav_a64_dump(
                "xfn_w6c9",
                [
                    [lbl, "xfn_w6c9"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stp-off', 0, 1, 29, -2],
                    ['ldp-d-off', 10, 11, 29, -2],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register(s) mask=1536"
        ],
        [
            "a64-neg-w6-a6-wrong-slot",
            true,
            xav_a64_dump(
                "xfn_w6c10",
                [
                    [lbl, "xfn_w6c10"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-d', 8, 29, -16],
                    ['stur-x', 0, 29, -8],
                    ['fmov-dx', 8, 0],
                    ['ldur-d', 8, 29, -8],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-partial-restore",
            true,
            xav_a64_dump(
                "xfn_w6c11",
                [
                    [lbl, "xfn_w6c11"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-d', 8, 29, -16],
                    ['fmov-dx', 8, 0],
                    ['ldur-s', 8, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-save-overwritten",
            true,
            xav_a64_dump(
                "xfn_w6c12",
                [
                    [lbl, "xfn_w6c12"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-d', 8, 29, -16],
                    ['fmov-dx', 8, 0],
                    ['stur-x', 0, 29, -16],
                    ['ldur-d', 8, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-dirty-save",
            true,
            xav_a64_dump(
                "xfn_w6c13",
                [
                    [lbl, "xfn_w6c13"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['fmov-dx', 8, 0],
                    ['stur-d', 8, 29, -16],
                    ['ldur-d', 8, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-gpr-restore-keeps-fp",
            true,
            xav_a64_dump(
                "xfn_w6c14",
                [
                    [lbl, "xfn_w6c14"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-x', 19, 29, -16],
                    [movz, 19, 1, 0],
                    ['fmov-dx', 8, 0],
                    ['ldur-x', 19, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-q-save-clobbered",
            true,
            xav_a64_dump(
                "xfn_w6c15",
                [
                    [lbl, "xfn_w6c15"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    ['stur-q', 8, 29, -32],
                    ['v-add', s4, 8, 0, 1],
                    ['stur-x', 0, 29, -32],
                    ['ldur-q', 8, 29, -32],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-tail-dirty",
            nil,
            xav_a64_dump("xfn_w6c16", [[lbl, "xfn_w6c16"], ['fmov-dd', 8, 0], [b, "xfn:other"]]),
            "tail branch to xfn:other with unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-cond-tail-dirty",
            nil,
            xav_a64_dump(
                "xfn_w6c17",
                [[lbl, "xfn_w6c17"], ['fsqrt-d', 14, 0], [cbz, 0, "xfn:other"], ['fmov-dd', 14, 0], [ret]]
            ),
            "conditional tail branch to xfn:other with unrestored callee-saved register(s) mask=8192"
        ]
    ].

%% Negative W6 fixtures (A8 fused unwind tail, bonus red team): the fused `ldp-off 29 16 9 1` tail needs a verified
%% catch top, runtime cells and code labels are not loadable by `adr-ldr-x`, and nothing may be stored through a static
%% label address (jump tables, static closures, code and literals live in the writable image).
% local
% -spec xav_a64_neg_w6_b_cases() -> list().
xav_a64_neg_w6_b_cases() ->
    [
        [
            "a64-neg-w6-a8-fused-tail-unverified",
            true,
            xav_a64_dump(
                "xfn_w6d1",
                [[lbl, "xfn_w6d1"], ['ldp-off', 29, 16, 9, 1], ['mov-rr', 31, 16], ['ldr-x', 16, 9, 24], [br, 16]]
            ),
            "catch unwind tail without verified non-null catch-top in x9"
        ],
        [
            "a64-neg-w6-a8-fused-not-tail",
            true,
            xav_a64_dump(
                "xfn_w6d2",
                [
                    [lbl, "xfn_w6d2"],
                    ['ldr-x', 9, 28, 208],
                    [cbz, 9, "rt_unwind_return"],
                    ['ldp-off', 29, 16, 9, 1],
                    ['mov-rr', 31, 16],
                    [ret]
                ]
            ),
            "corrupted frame pointer x29"
        ],
        [
            "a64-neg-w6-adr-ldr-main-tc",
            true,
            xav_a64_dump(
                "xfn_w6d3",
                [[lbl, "xfn_w6d3"], ['adr-ldr-x', 0, "rt_sa_main_tc"], ['str-x', 1, 0, 504], [ret]]
            ),
            "forbidden adr-ldr-x of runtime cell: rt_sa_main_tc"
        ],
        [
            "a64-neg-w6-adr-lbl-main-tc",
            nil,
            xav_a64_dump(
                "xfn_w6d4",
                [
                    [lbl, "xfn_w6d4"],
                    ['adr-lbl', 0, "rt_sa_main_tc"],
                    ['ldr-x', 0, 0, 0],
                    ['str-x', 1, 0, 504],
                    [ret]
                ]
            ),
            "forbidden adr-lbl of runtime data or internal label: rt_sa_main_tc"
        ],
        [
            "a64-neg-w6-adr-lbl-rt-internal",
            nil,
            xav_a64_dump("xfn_w6d5", [[lbl, "xfn_w6d5"], ['adr-lbl', 0, "rt_gc_run"], [ret]]),
            "forbidden adr-lbl of runtime data or internal label: rt_gc_run"
        ],
        [
            "a64-neg-w6-adr-ldr-jtbl",
            nil,
            xav_a64_dump("xfn_w6d6", [[lbl, "xfn_w6d6"], ['adr-ldr-x', 0, "xjtbl_w6"], [ret]]),
            "forbidden adr-ldr-x of code or jump-table label: xjtbl_w6"
        ],
        [
            "a64-neg-w6-adr-ldr-fn-entry",
            nil,
            xav_a64_dump("xfn_w6d7", [[lbl, "xfn_w6d7"], ['adr-ldr-x', 0, "xfn_w6d7"], [ret]]),
            "forbidden adr-ldr-x of code or jump-table label: xfn_w6d7"
        ],
        [
            "a64-neg-w6-adr-ldr-local",
            nil,
            xav_a64_dump("xfn_w6d8", [[lbl, "xfn_w6d8"], ['adr-ldr-x', 0, ".Lx"], [lbl, ".Lx"], [ret]]),
            "forbidden adr-ldr-x of code or jump-table label: .Lx"
        ],
        [
            "a64-neg-w6-jtbl-overwrite",
            true,
            xav_a64_jtbl_dump(
                "xfn_w6d9",
                [
                    [lbl, "xfn_w6d9"],
                    ['adr-lbl', 1, "xjtbl_w6d9"],
                    [movz, 2, 4096, 0],
                    ['str-x', 2, 1, 0],
                    [movz, 0, 0, 0],
                    ['adr-lbl', 16, "xjtbl_w6d9"],
                    ['ldr-rx', 16, 16, 0, 1],
                    [br, 16],
                    [lbl, "xjta_w6d9"],
                    [ret]
                ],
                [["xjtbl_w6d9", "xjta_w6d9"]]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-w6-static-clo-overwrite",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6d10",
                [
                    ['adr-lbl', 1, "xclo_w6"],
                    [movz, 2, 4096, 0],
                    ['str-x', 2, 1, 8],
                    ['adr-lbl-add', 0, "xclo_w6", 4]
                ]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-w6-code-overwrite",
            true,
            xav_a64_dump(
                "xfn_w6d11",
                [[lbl, "xfn_w6d11"], ['adr-lbl', 0, "xfn_w6d11"], ['str-x', 1, 0, 0], [ret]]
            ),
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-w6-static-derived-store",
            true,
            xav_a64_dump(
                "xfn_w6d12",
                [
                    [lbl, "xfn_w6d12"],
                    ['adr-lbl-add', 1, "xclo_w6", 4],
                    ['add-i', 2, 1, 4],
                    ['stp-off', 3, 4, 2, 0],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-literal-store",
            true,
            xav_a64_dump(
                "xfn_w6d13",
                [[lbl, "xfn_w6d13"], ['adr-lbl-add', 1, "xstr_7", 2], ['str-b', 0, 1, 14], [ret]]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-w6-static-atomic",
            true,
            xav_a64_dump(
                "xfn_w6d14",
                [[lbl, "xfn_w6d14"], ['adr-lbl', 2, "xjtbl_w6"], ['ldaddal-x', 0, 1, 2], [ret]]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-static-loaded-base",
            true,
            xav_a64_dump(
                "xfn_w6d15",
                [[lbl, "xfn_w6d15"], ['adr-lbl', 1, "xjtbl_w6"], ['ldr-x', 2, 1, 0], ['str-x', 0, 2, 0], [ret]]
            ),
            "forbidden store through static code/data label address x2"
        ]
    ].

%% Build a real-shaped catch function: a 144-byte frame saving x19..x25 and d8..d15, the compiler catch-enter sequence
%% installing handler `.Lh`, the protected code `mid`, the record pop, and a handler running `hnd` before restoring every
%% callee-saved register and joining the epilogue.
% local
% -spec xav_a64_w6_catch_fn(string(), list(), list()) -> list().
xav_a64_w6_catch_fn(Fname, Mid, Hnd) ->
    xav_a64_dump(
        Fname,
        ([[lbl, Fname]] ++ ([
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
            ['str-x', 2, 28, 208]
        ] ++ (Mid ++ ([['ldr-x', 16, 28, 208], ['ldr-x', 16, 16, 0], ['str-x', 16, 28, 208], [b, ".Lj"], [lbl, ".Lh"]] ++ (Hnd ++ [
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
        ])))))
    ).

%% Build a small framed function that installs a catch record with handler `.Lh` and then runs `tail-insts`.
% local
% -spec xav_a64_w6_install_then(string(), list()) -> list().
xav_a64_w6_install_then(Fname, TailInsts) ->
    xav_a64_dump(
        Fname,
        ([[lbl, Fname]] ++ ([
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            ['sub-i', 31, 31, 16],
            ['ldr-x', 1, 28, 208],
            ['add-i', 2, 1, 32],
            ['add-i12', 0, 28, 15],
            ['add-i', 0, 0, 1952],
            ['cmp-r', 2, 0],
            [bcond, "cs", ".Lh"],
            ['stp-off', 1, 29, 2, 0],
            ['mov-rr', 0, 31],
            ['str-x', 0, 2, 16],
            ['adr-lbl', 0, ".Lh"],
            ['str-x', 0, 2, 24],
            ['str-x', 2, 28, 208]
        ] ++ (TailInsts ++ [[lbl, ".Lh"], ['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [ret]])))
    ).

%% Negative W6 fixtures (catch handlers, bonus red team): a handler block entered only by the unwinder is verified with
%% the unwind-entry state, record fields change only through the exact catch-enter sequence, an installed record pins
%% the frame (no ret, tail exit or inline unwind tail), and every potential throw needs a known handler stack.
% local
% -spec xav_a64_neg_w6_catch_cases() -> list().
xav_a64_neg_w6_catch_cases() ->
    [
        [
            "a64-neg-w6-handler-x18",
            true,
            xav_a64_w6_catch_fn("xfn_w6e1", [[bl, "rt_b_car"]], [[movz, 18, 0, 0]]),
            "forbidden write to platform register x18"
        ],
        [
            "a64-neg-w6-handler-private-tc",
            true,
            xav_a64_w6_catch_fn("xfn_w6e2", [[bl, "rt_b_car"]], [['str-x', 0, 28, 504]]),
            "forbidden write to private TC slot [x28 + 504]"
        ],
        [
            "a64-neg-w6-handler-below-sp",
            true,
            xav_a64_w6_catch_fn("xfn_w6e3", [[bl, "rt_b_car"]], [['stur-x', 0, 31, -16]]),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-w6-handler-save-overwritten",
            true,
            xav_a64_w6_catch_fn("xfn_w6e4", [['stur-x', 0, 29, -16], [bl, "rt_b_car"]], nil),
            "ret with unrestored callee-saved register(s) mask=1"
        ],
        [
            "a64-neg-w6-handler-rewritten",
            true,
            xav_a64_w6_catch_fn(
                "xfn_w6e5",
                [
                    ['add-i12', 3, 28, 2],
                    ['add-i', 3, 3, 512],
                    ['adr-lbl', 0, ".Lj"],
                    ['str-x', 0, 3, 24],
                    [bl, "rt_b_car"]
                ],
                nil
            ),
            "catch record field store outside the verified catch-enter sequence"
        ],
        [
            "a64-neg-w6-record-sp-rewritten",
            true,
            xav_a64_w6_catch_fn("xfn_w6e6", [['sub-i', 0, 31, 16], ['str-x', 0, 2, 16], [bl, "rt_b_car"]], nil),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-w6-throw-above-record-sp",
            true,
            xav_a64_w6_catch_fn(
                "xfn_w6e7",
                [['add-i', 31, 31, 16], [bl, "rt_b_car"], ['sub-i', 31, 31, 16]],
                nil
            ),
            "potential throw outside the frame of its installed catch record"
        ],
        [
            "a64-neg-w6-handler-stack-unknown",
            true,
            xav_a64_w6_catch_fn(
                "xfn_w6e8",
                [['ldr-x', 5, 28, 208], ['str-x', 5, 28, 208], [bl, "rt_b_car"]],
                nil
            ),
            "potential throw with an unknown catch handler stack"
        ],
        [
            "a64-neg-w6-ret-record-installed",
            true,
            xav_a64_w6_install_then("xfn_w6e9", [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [ret]]),
            "ret with own catch record still installed"
        ],
        [
            "a64-neg-w6-tail-record-installed",
            nil,
            xav_a64_w6_install_then(
                "xfn_w6e10",
                [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [b, "xfn:other"]]
            ),
            "tail branch to xfn:other with own catch record still installed"
        ],
        [
            "a64-neg-w6-unwind-tail-record-installed",
            true,
            xav_a64_w6_install_then(
                "xfn_w6e11",
                [
                    ['ldr-x', 9, 28, 208],
                    [cbz, 9, "rt_unwind_return"],
                    ['ldr-x', 29, 9, 8],
                    ['ldr-x', 16, 9, 16],
                    ['mov-rr', 31, 16],
                    ['ldr-x', 16, 9, 24],
                    [br, 16]
                ]
            ),
            "catch unwind tail with own catch record still installed"
        ],
        [
            "a64-neg-w6-handler-stack-merge",
            true,
            xav_a64_w6_install_then(
                "xfn_w6e12",
                [
                    [cbz, 3, ".Lm"],
                    ['ldr-x', 16, 28, 208],
                    ['ldr-x', 16, 16, 0],
                    ['str-x', 16, 28, 208],
                    [lbl, ".Lm"],
                    [nop]
                ]
            ),
            "catch handler stack mismatch at CFG merge"
        ],
        [
            "a64-neg-w6-catch-enter-reordered",
            true,
            xav_a64_dump(
                "xfn_w6e13",
                [
                    [lbl, "xfn_w6e13"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['ldr-x', 1, 28, 208],
                    ['add-i', 2, 1, 32],
                    ['add-i12', 0, 28, 15],
                    ['add-i', 0, 0, 1952],
                    ['cmp-r', 2, 0],
                    [bcond, "cs", ".Lh"],
                    ['stp-off', 1, 29, 2, 0],
                    ['mov-rr', 0, 31],
                    ['adr-lbl', 3, ".Lh"],
                    ['str-x', 0, 2, 16],
                    ['str-x', 3, 2, 24],
                    ['str-x', 2, 28, 208],
                    [lbl, ".Lh"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "catch record field store outside the verified catch-enter sequence"
        ],
        [
            "a64-neg-w6-catch-enter-frameless",
            true,
            xav_a64_dump(
                "xfn_w6e14",
                [
                    [lbl, "xfn_w6e14"],
                    ['ldr-x', 1, 28, 208],
                    ['add-i', 2, 1, 32],
                    ['add-i12', 0, 28, 15],
                    ['add-i', 0, 0, 1952],
                    ['cmp-r', 2, 0],
                    [bcond, "cs", ".Lh"],
                    ['stp-off', 1, 29, 2, 0],
                    ['mov-rr', 0, 31],
                    ['str-x', 0, 2, 16],
                    ['adr-lbl', 0, ".Lh"],
                    ['str-x', 0, 2, 24],
                    ['str-x', 2, 28, 208],
                    ['ldr-x', 16, 28, 208],
                    ['ldr-x', 16, 16, 0],
                    ['str-x', 16, 28, 208],
                    [lbl, ".Lh"],
                    [ret]
                ]
            ),
            "catch record installed outside an active x29 frame"
        ],
        [
            "a64-neg-w6-paired-catch-enter-alias",
            true,
            xav_a64_dump(
                "xfn_w6e15",
                [
                    [lbl, "xfn_w6e15"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['ldr-x', 1, 28, 208],
                    ['add-i', 2, 1, 32],
                    ['add-i12', 0, 28, 15],
                    ['add-i', 0, 0, 1952],
                    ['cmp-r', 2, 0],
                    [bcond, "cs", ".Lh"],
                    ['stp-off', 1, 29, 2, 0],
                    ['mov-rr', 0, 31],
                    ['adr-lbl', 0, ".Lh"],
                    ['stp-off', 0, 0, 2, 2],
                    ['str-x', 2, 28, 208],
                    [lbl, ".Lh"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "catch record field store outside the verified catch-enter sequence"
        ]
    ].

%% Build a framed function (32-byte locals) running `body`; used by the review fixtures.
% local
% -spec xav_a64_w6_framed(string(), list()) -> list().
xav_a64_w6_framed(Fname, Body) ->
    xav_a64_dump(
        Fname,
        ([[lbl, Fname], ['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31], ['sub-i', 31, 31, 32]] ++ (Body ++ [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [ret]]))
    ).

%% Negative W6 fixtures (independent review of the W6 hardening): register-offset index operands, static-address taint
%% laundered through stack/TC words or FP registers, and catch records re-installed while live or built from a stale top.
% local
% -spec xav_a64_neg_w6_review_cases() -> list().
xav_a64_neg_w6_review_cases() ->
    [
        [
            "a64-neg-w6-rv-ldr-rx-frame-index",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6f1",
                [
                    [movz, 2, 4, 0],
                    [movk, 2, 4096, 1],
                    ['stur-x', 2, 29, -16],
                    [movz, 1, 65520, 0],
                    [movk, 1, 65535, 1],
                    [movk, 1, 65535, 2],
                    [movk, 1, 65535, 3],
                    ['ldr-rx', 0, 1, 29, 0]
                ]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-rv-ldr-rx-tc-index",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6f2",
                [
                    [movz, 2, 4, 0],
                    [movk, 2, 4096, 1],
                    ['str-x', 2, 28, 512],
                    [movz, 1, 512, 0],
                    ['ldr-rx', 0, 1, 28, 0]
                ]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-rv-ldr-rx-static-index",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6f3",
                [['adr-lbl-add', 1, "xstr_7", 2], [movz, 2, 6, 0], ['ldr-rx', 0, 2, 1, 0]]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-rv-str-rx-frame-index",
            true,
            xav_a64_w6_framed("xfn_w6f4", [[movz, 1, 40, 0], ['str-rx', 0, 1, 29, 0]]),
            "forbidden indexed store with frame/stack/TC index x29"
        ],
        [
            "a64-neg-w6-rv-str-rx-tc-index",
            true,
            xav_a64_dump("xfn_w6f5", [[lbl, "xfn_w6f5"], [movz, 1, 504, 0], ['str-rx', 0, 1, 28, 0], [ret]]),
            "forbidden indexed store with frame/stack/TC index x28"
        ],
        [
            "a64-neg-w6-rv-str-rx-stack-index",
            true,
            xav_a64_w6_framed("xfn_w6f6", [['mov-rr', 2, 31], [movz, 1, 48, 0], ['str-rw', 0, 1, 2, 0]]),
            "forbidden indexed store with frame/stack/TC index x2"
        ],
        [
            "a64-neg-w6-rv-str-rx-static-index",
            true,
            xav_a64_dump(
                "xfn_w6f7",
                [[lbl, "xfn_w6f7"], ['adr-lbl', 1, "xjtbl_w6"], [movz, 2, 0, 0], ['str-rx', 0, 2, 1, 0], [ret]]
            ),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-w6-rv-sa-stack-spill",
            true,
            xav_a64_w6_framed(
                "xfn_w6f8",
                [['adr-lbl', 1, "xjtbl_w6"], ['stur-x', 1, 29, -16], ['ldur-x', 2, 29, -16], ['str-x', 0, 2, 0]]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-tc-spill",
            true,
            xav_a64_dump(
                "xfn_w6f9",
                [
                    [lbl, "xfn_w6f9"],
                    ['adr-lbl', 1, "xjtbl_w6"],
                    ['str-x', 1, 28, 512],
                    ['ldr-x', 2, 28, 512],
                    ['str-x', 0, 2, 0],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-partial-spill",
            true,
            xav_a64_w6_framed(
                "xfn_w6f10",
                [
                    ['adr-lbl', 1, "xjtbl_w6"],
                    ['stur-x', 1, 29, -16],
                    ['stur-w', 3, 29, -16],
                    ['ldur-x', 2, 29, -16],
                    ['str-x', 0, 2, 0]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-below-sp",
            true,
            xav_a64_w6_framed(
                "xfn_w6f11",
                [['stp-pre', 3, 4, 31, -2], ['ldp-post', 3, 4, 31, 2], ['ldur-x', 2, 31, -16], ['str-x', 0, 2, 0]]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-fmov",
            true,
            xav_a64_dump(
                "xfn_w6f12",
                [
                    [lbl, "xfn_w6f12"],
                    ['adr-lbl', 1, "xjtbl_w6"],
                    ['fmov-dx', 0, 1],
                    ['fmov-xd', 2, 0],
                    ['str-x', 0, 2, 0],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-scvtf",
            true,
            xav_a64_dump(
                "xfn_w6f13",
                [
                    [lbl, "xfn_w6f13"],
                    ['adr-lbl', 1, "xclo_w6"],
                    ['scvtf-dx', 0, 1],
                    ['fadd-d', 3, 0, 4],
                    ['fcvtzs-xd', 2, 3],
                    ['str-x', 0, 2, 0],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-fp-reload",
            true,
            xav_a64_w6_framed(
                "xfn_w6f14",
                [
                    ['adr-lbl', 1, "xjtbl_w6"],
                    ['stur-x', 1, 29, -16],
                    ['ldur-d', 0, 29, -16],
                    ['fmov-xd', 2, 0],
                    ['str-x', 0, 2, 0]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-fp-spill",
            true,
            xav_a64_w6_framed(
                "xfn_w6f21",
                [
                    ['adr-lbl', 1, "xjtbl_w6"],
                    ['fmov-dx', 0, 1],
                    ['stur-d', 0, 29, -16],
                    ['ldur-x', 2, 29, -16],
                    ['str-x', 0, 2, 0]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-neon-lane",
            true,
            xav_a64_dump(
                "xfn_w6f22",
                [
                    [lbl, "xfn_w6f22"],
                    ['adr-lbl', 1, "xjtbl_w6"],
                    ['v-dup-gpr', d2, 0, 1],
                    ['v-umov-d', 2, 0, 1],
                    ['str-x', 0, 2, 0],
                    [ret]
                ]
            ),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-spill-static-load",
            true,
            xav_a64_w6_clo_call(
                "xfn_w6f15",
                [
                    ['adr-lbl-add', 1, "xstr_7", 2],
                    ['stur-x', 1, 29, -16],
                    ['ldur-x', 2, 29, -16],
                    ['ldur-x', 0, 2, 6]
                ]
            ),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-rv-reinstall-initial-frame",
            true,
            xav_a64_w6_framed(
                "xfn_w6f16",
                [
                    ['ldr-x', 1, 28, 208],
                    [cbz, 1, ".Li"],
                    [b, ".Lo"],
                    [lbl, ".Li"],
                    ['add-i12', 2, 28, 2],
                    ['add-i', 2, 2, 512],
                    ['stp-off', 1, 29, 2, 0],
                    ['mov-rr', 0, 31],
                    ['str-x', 0, 2, 16],
                    ['adr-lbl', 0, ".Lo"],
                    ['str-x', 0, 2, 24],
                    ['str-x', 2, 28, 208],
                    ['ldr-x', 5, 28, 208],
                    ['add-i12', 3, 28, 2],
                    ['add-i', 3, 3, 512],
                    ['stp-off', 5, 29, 3, 0],
                    ['mov-rr', 0, 31],
                    ['str-x', 0, 3, 16],
                    ['adr-lbl', 0, ".Lo"],
                    ['str-x', 0, 3, 24],
                    ['str-x', 3, 28, 208],
                    [lbl, ".Lo"]
                ]
            ),
            "TC initial catch frame installed while the catch top may be non-null"
        ],
        [
            "a64-neg-w6-rv-reinstall-record",
            true,
            xav_a64_w6_install_then(
                "xfn_w6f17",
                [
                    ['ldr-x', 5, 28, 208],
                    ['stp-off', 5, 29, 2, 0],
                    ['mov-rr', 0, 31],
                    ['str-x', 0, 2, 16],
                    ['adr-lbl', 0, ".Lh"],
                    ['str-x', 0, 2, 24],
                    ['str-x', 2, 28, 208]
                ]
            ),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-w6-rv-record-stale-top",
            true,
            xav_a64_w6_install_then(
                "xfn_w6f18",
                [
                    ['add-i', 3, 1, 32],
                    [movz, 12, 63392, 0],
                    ['add-r', 11, 28, 12],
                    ['cmp-r', 3, 11],
                    [bcond, "cs", "rt_err_catch_depth"],
                    ['stp-off', 1, 29, 3, 0],
                    ['mov-rr', 0, 31],
                    ['str-x', 0, 3, 16],
                    ['adr-lbl', 0, ".Lh"],
                    ['str-x', 0, 3, 24],
                    ['str-x', 3, 28, 208]
                ]
            ),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-w6-rv-record-from-link",
            true,
            xav_a64_w6_framed(
                "xfn_w6f19",
                [
                    ['ldr-x', 1, 28, 208],
                    ['ldr-x', 4, 1, 0],
                    ['add-i', 2, 4, 32],
                    [movz, 12, 63392, 0],
                    ['add-r', 11, 28, 12],
                    ['cmp-r', 2, 11],
                    [bcond, "cs", ".Lo"],
                    ['stp-off', 1, 29, 2, 0],
                    ['mov-rr', 0, 31],
                    ['str-x', 0, 2, 16],
                    ['adr-lbl', 0, ".Lo"],
                    ['str-x', 0, 2, 24],
                    ['str-x', 2, 28, 208],
                    [lbl, ".Lo"]
                ]
            ),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-w6-rv-initial-frame-after-call",
            true,
            xav_a64_w6_framed(
                "xfn_w6f20",
                [
                    ['ldr-x', 1, 28, 208],
                    [cbz, 1, ".Li"],
                    [b, ".Lo"],
                    [lbl, ".Li"],
                    [bl, "rt_b_car"],
                    ['ldr-x', 1, 28, 208],
                    ['add-i12', 2, 28, 2],
                    ['add-i', 2, 2, 512],
                    ['stp-off', 1, 29, 2, 0],
                    ['mov-rr', 0, 31],
                    ['str-x', 0, 2, 16],
                    ['adr-lbl', 0, ".Lo"],
                    ['str-x', 0, 2, 24],
                    ['str-x', 2, 28, 208],
                    [lbl, ".Lo"]
                ]
            ),
            "TC initial catch frame installed while the catch top may be non-null"
        ],
        [
            "a64-neg-w6-rv-unwind-sa-gpr",
            true,
            xav_a64_w6_catch_fn(
                "xfn_w6f21",
                [['adr-lbl', 19, "xjtbl_w6"], [movz, 0, 0, 0], ['mov-rr', 1, 31], [bl, "rt_b_error"]],
                [['str-x', 0, 19, 0]]
            ),
            "forbidden store through static code/data label address x19"
        ],
        [
            "a64-neg-w6-rv-unwind-sa-fp",
            true,
            xav_a64_w6_catch_fn(
                "xfn_w6f22",
                [
                    ['adr-lbl', 0, "xjtbl_w6"],
                    ['fmov-dx', 8, 0],
                    [movz, 0, 0, 0],
                    ['mov-rr', 1, 31],
                    [bl, "rt_b_error"]
                ],
                [['fmov-xd', 1, 8], ['str-x', 0, 1, 0]]
            ),
            "forbidden store through static code/data label address x1"
        ]
    ].

%% Positive W6 fixtures: real closure provenance shapes (spill/reload across a call, static closure, csel with nil,
%% TC extra argument, verified rt_tail_guard / rt_alloc_clo / rt_b_funcall uses), d8..d15 save/restore, and the
%% fused multi-value catch-return unwind tail (A8).
% local
% -spec xav_a64_w6_pos_cases() -> list().
xav_a64_w6_pos_cases() ->
    [
        [
            "a64-pos-w6-a7-spill-reload",
            true,
            xav_a64_w6_clo_call("xfn_w6p1", [['stur-x', 0, 29, -16], [bl, "rt_b_cons"], ['ldur-x', 0, 29, -16]])
        ],
        [
            "a64-pos-w6-a7-static-clo",
            true,
            xav_a64_w6_clo_call("xfn_w6p2", [['adr-lbl-add', 0, "xclo_w6p2", 4]])
        ],
        [
            "a64-pos-w6-a7-csel-nil",
            true,
            xav_a64_w6_clo_call("xfn_w6p3", [[movz, 16, 7, 0], [csel, 0, 0, 16, "gt"]])
        ],
        ["a64-pos-w6-a7-tc-extra-arg", true, xav_a64_w6_clo_call("xfn_w6p4", [['ldr-x', 0, 28, 512]])],
        ["a64-pos-w6-a7-call-result", true, xav_a64_w6_clo_call("xfn_w6p5", [[bl, "rt_b_car"]])],
        [
            "a64-pos-w6-a7-tail-guard-entry",
            true,
            xav_a64_w6_tail_guard("xfn_w6p6", [['adr-lbl', 10, "xfn_w6sib"]])
        ],
        [
            "a64-pos-w6-a7-tail-guard-clo",
            true,
            xav_a64_w6_tail_guard(
                "xfn_w6p7",
                [
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", "rt_err_notfn"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 10, 9, 4]
                ]
            )
        ],
        [
            "a64-pos-w6-a7-alloc-clo",
            true,
            xav_a64_dump2(
                "xfn_w6p8",
                [
                    [lbl, "xfn_w6p8"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl', 0, "xfn_w6sib"],
                    [movz, 1, 1, 0],
                    [movz, 2, 1, 0],
                    [movz, 3, 7, 0],
                    [bl, "rt_alloc_clo"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w6-a7-funcall-argv",
            true,
            xav_a64_dump(
                "xfn_w6p9",
                [
                    [lbl, "xfn_w6p9"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stur-x', 0, 29, -16],
                    [movz, 0, 1, 0],
                    ['sub-i', 1, 29, 16],
                    [bl, "rt_b_funcall"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w6-a6-pair-save-restore",
            true,
            xav_a64_dump(
                "xfn_w6p10",
                [
                    [lbl, "xfn_w6p10"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['stp-d-off', 9, 8, 29, -2],
                    ['fmov-dx', 8, 0],
                    ['fadd-d', 9, 8, 8],
                    [bl, "rt_b_cons"],
                    ['ldp-d-off', 9, 8, 29, -2],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w6-a6-q-save-restore",
            true,
            xav_a64_dump(
                "xfn_w6p11",
                [
                    [lbl, "xfn_w6p11"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['str-q', 8, 31, 0],
                    ['v-add', s4, 8, 0, 1],
                    ['v-dup-elt', s4, 8, 8, 0],
                    ['ldr-q', 8, 31, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w6-rv-literal-spill-across-call",
            true,
            xav_a64_w6_framed(
                "xfn_w6p15",
                [
                    ['adr-lbl-add', 0, "xstr_7", 2],
                    ['stur-x', 0, 29, -16],
                    [bl, "rt_b_car"],
                    ['ldur-x', 0, 29, -16],
                    [movz, 1, 7, 0],
                    [bl, "rt_b_cons"]
                ]
            )
        ],
        ["a64-pos-w6-rv-ldr-rx-heap", true, xav_a64_w6_clo_call("xfn_w6p16", [['ldr-rx', 0, 1, 2, 1]])],
        [
            "a64-pos-w6-rv-static-f64-scvtf",
            true,
            xav_a64_w6_framed(
                "xfn_w6p18",
                [
                    ['adr-lbl-add', 0, "xba_df64_1", 5],
                    ['tst-bm', 0, 0, 2],
                    [bcond, "ne", ".Lz"],
                    [sbfm, 0, 0, 3, 63],
                    ['scvtf-dx', 0, 0],
                    ['fmov-dd', 1, 0],
                    [lbl, ".Lz"]
                ]
            )
        ],
        [
            "a64-pos-w6-rv-str-rx-heap",
            true,
            xav_a64_dump("xfn_w6p17", [[lbl, "xfn_w6p17"], ['str-rx', 3, 1, 2, 1], [ret]])
        ],
        ["a64-pos-w6-catch-fn-call", true, xav_a64_w6_catch_fn("xfn_w6p13", [[bl, "rt_b_car"]], nil)],
        [
            "a64-pos-w6-catch-fn-throw",
            true,
            xav_a64_w6_catch_fn("xfn_w6p14", [[movz, 0, 0, 0], ['mov-rr', 1, 31], [bl, "rt_b_error"]], nil)
        ],
        [
            "a64-pos-w6-a8-fused-mv-catch-ret",
            true,
            xav_a64_dump(
                "xfn_w6p12",
                [
                    [lbl, "xfn_w6p12"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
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
            "a64-pos-w6-catch-enter-paired-5",
            true,
            xav_a64_dump(
                "xfn_w6p19",
                [
                    [lbl, "xfn_w6p19"],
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
                    ['ldr-x', 1, 28, 208],
                    [cbz, 1, ".Lz"],
                    ['add-i', 2, 1, 32],
                    ['add-i12', 0, 28, 15],
                    ['add-i', 0, 0, 1952],
                    ['cmp-r', 2, 0],
                    [bcond, "cs", "rt_err_catch_depth"],
                    [b, ".Lg"],
                    [lbl, ".Lz"],
                    ['add-i12', 2, 28, 2],
                    ['add-i', 2, 2, 512],
                    [lbl, ".Lg"],
                    ['stp-off', 1, 29, 2, 0],
                    ['mov-rr', 0, 31],
                    ['adr-lbl', 16, ".Lh"],
                    ['stp-off', 0, 16, 2, 2],
                    ['str-x', 2, 28, 208],
                    [movz, 0, 7, 0],
                    [bl, "rt_b_car"],
                    ['ldr-x', 16, 28, 208],
                    ['ldr-x', 16, 16, 0],
                    ['str-x', 16, 28, 208],
                    [b, ".Ld"],
                    [lbl, ".Lh"],
                    ['ldp-off', 20, 19, 29, -3],
                    ['ldp-off', 22, 21, 29, -5],
                    ['ldp-off', 24, 23, 29, -7],
                    ['ldur-x', 25, 29, -72],
                    ['ldp-d-off', 9, 8, 29, -11],
                    ['ldp-d-off', 11, 10, 29, -13],
                    ['ldp-d-off', 13, 12, 29, -15],
                    ['ldp-d-off', 15, 14, 29, -17],
                    [lbl, ".Ld"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-vec-sub-bitwise-ishld",
            true,
            xav_a64_dump(
                "xfn_w7p1",
                [
                    [lbl, "xfn_w7p1"],
                    ['v-sub', d2, 0, 1, 2],
                    ['v-fsub', d2, 3, 0, 1],
                    ['v-fsub', s4, 4, 2, 3],
                    ['v-and', b16, 5, 0, 1],
                    ['v-eor', b16, 6, 5, 2],
                    ['v-eor', 7, 6, 3],
                    ['dmb-ishld'],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-vec-sub-d8-save-restore",
            true,
            xav_a64_dump(
                "xfn_w7p2",
                [
                    [lbl, "xfn_w7p2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    ['str-q', 8, 31, 0],
                    ['v-fsub', d2, 8, 0, 1],
                    ['v-eor', 8, 8, 2],
                    ['ldr-q', 8, 31, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-cmp-ne-fallthrough-staged-err",
            true,
            xav_a64_dump(
                "xfn_a64_ne_ub1",
                [
                    [lbl, "xfn_a64_ne_ub1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 16],
                    [movz, 16, 7, 0],
                    ['stur-x', 16, 29, -16],
                    ['cmp-i', 0, 1],
                    [bcond, "ne", ".Lskip"],
                    ['sub-i', 1, 29, 16],
                    [bl, "rt_b_error"],
                    [lbl, ".Lskip"],
                    [movz, 0, 7, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ]
    ].

%% Negative AArch64 MIR fixtures for v-sub/v-fsub/v-and/v-eor operand validation, d8..d15 saves, and fsa-m taint.
% local
% -spec xav_a64_neg_vec_cases() -> list().
xav_a64_neg_vec_cases() ->
    [
        [
            "a64-neg-v-fsub-bad-arr",
            nil,
            xav_a64_dump("xfn_w7n1", [[lbl, "xfn_w7n1"], ['v-fsub', b16, 0, 1, 2], [ret]]),
            "invalid NEON 3-reg"
        ],
        [
            "a64-neg-v-and-bad-arr",
            nil,
            xav_a64_dump("xfn_w7n2", [[lbl, "xfn_w7n2"], ['v-and', s4, 0, 1, 2], [ret]]),
            "invalid NEON 3-reg"
        ],
        [
            "a64-neg-v-eor-bad-arr",
            nil,
            xav_a64_dump("xfn_w7n3", [[lbl, "xfn_w7n3"], ['v-eor', d2, 0, 1, 2], [ret]]),
            "invalid NEON v-eor"
        ],
        [
            "a64-neg-v-eor-4arg-bad-reg",
            nil,
            xav_a64_dump("xfn_w7n4", [[lbl, "xfn_w7n4"], ['v-eor', 32, 0, 1], [ret]]),
            "invalid NEON v-eor"
        ],
        [
            "a64-neg-v-sub-bad-reg",
            nil,
            xav_a64_dump("xfn_w7n5", [[lbl, "xfn_w7n5"], ['v-sub', d2, 32, 0, 1], [ret]]),
            "invalid NEON 3-reg"
        ],
        [
            "a64-neg-v-fsub-d8-clobber",
            nil,
            xav_a64_dump("xfn_w7n6", [[lbl, "xfn_w7n6"], ['v-fsub', d2, 8, 0, 1], [ret]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-sub-d9-clobber",
            nil,
            xav_a64_dump("xfn_w7n7", [[lbl, "xfn_w7n7"], ['v-sub', s4, 9, 0, 1], [ret]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-and-d10-clobber",
            nil,
            xav_a64_dump("xfn_w7n8", [[lbl, "xfn_w7n8"], ['v-and', b16, 10, 0, 1], [ret]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-eor-5arg-d11-clobber",
            nil,
            xav_a64_dump("xfn_w7n9", [[lbl, "xfn_w7n9"], ['v-eor', b16, 11, 0, 1], [ret]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-eor-4arg-d12-clobber",
            nil,
            xav_a64_dump("xfn_w7n10", [[lbl, "xfn_w7n10"], ['v-eor', 12, 0, 1], [ret]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-eor-4arg-fsa-launder",
            nil,
            xav_a64_dump(
                "xfn_w7n11",
                [
                    [lbl, "xfn_w7n11"],
                    ['adr-lbl', 0, "xglb_secret"],
                    ['fmov-dx', 0, 0],
                    ['v-eor', 1, 0, 2],
                    ['fmov-xd', 3, 1],
                    ['str-x', 4, 3, 0],
                    [ret]
                ]
            ),
            "static code/data label"
        ]
    ].

%% Positive AArch64 fixtures for R1074: jump-table `mov-rr` copy `ubnd`, GC stack-slot in-place `and-bm` tag-tests,
%% and callee-saved `x19` `k48` discriminant propagation across `bl`.
% -spec xav_a64_pos_r1074_cases() -> list().
xav_a64_pos_r1074_cases() ->
    Sink = [[lbl, "xfn_r1074s"], [movz, 5, 7, 0], ['stur-x', 5, 0, -2], [movz, 0, 7, 0], [ret]],
    Hlp = [[lbl, "xfn_r1074h"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]],
    [
        [
            "a64-pos-r1074-jtbl-mov-rr-copy-ubnd",
            nil,
            xav_a64_jtbl_dump(
                "xfn_r1074jp",
                [
                    [lbl, "xfn_r1074jp"],
                    [sbfm, 16, 0, 3, 63],
                    ['mov-rr', 17, 16],
                    ['cmp-i', 16, 2],
                    [bcond, "cs", "xjtd_r1074"],
                    ['adr-lbl', 16, "xjtbl_r1074"],
                    ['ldr-rx', 16, 16, 17, 1],
                    [br, 16],
                    [lbl, "xjta_r1074"],
                    [movz, 0, 7, 0],
                    [ret],
                    [lbl, "xjtd_r1074"],
                    [movz, 0, 15, 0],
                    [ret]
                ],
                [["xjtbl_r1074", "xjta_r1074", "xjtd_r1074"]]
            )
        ],
        [
            "a64-pos-r1074-gc-slot-andbm-cbnz",
            nil,
            xav_a64_csp_t_dump(
                "xfn_r1074gp1",
                2,
                [
                    [lbl, "xfn_r1074gp1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    [movz, 16, 2, 0],
                    ['stp-off', 19, 16, 29, -2],
                    ['stur-x', 0, 29, -24],
                    ['ldur-x', 6, 29, -24],
                    ['and-bm', 6, 6, 0, 2],
                    [cbnz, 6, ".Lno"],
                    ['ldur-x', 0, 29, -24],
                    [ubfm, 2, 0, 62, 61],
                    ['stur-x', 2, 29, -24],
                    [bl, "rt_b_cons"],
                    [lbl, ".Lno"],
                    ['ldur-x', 19, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r1074-gc-slot-andbm-cmp-bne",
            nil,
            xav_a64_csp_t_dump(
                "xfn_r1074gp2",
                2,
                [
                    [lbl, "xfn_r1074gp2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    [movz, 16, 2, 0],
                    ['stp-off', 19, 16, 29, -2],
                    ['stur-x', 0, 29, -24],
                    ['ldur-x', 6, 29, -24],
                    ['and-bm', 6, 6, 0, 2],
                    ['cmp-i', 6, 0],
                    [bcond, "ne", ".Lno"],
                    ['ldur-x', 0, 29, -24],
                    [ubfm, 2, 0, 62, 61],
                    ['stur-x', 2, 29, -24],
                    [bl, "rt_b_cons"],
                    [lbl, ".Lno"],
                    ['ldur-x', 19, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-r1074-sa-find-k48-x19-bl",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r1074kp",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r1074kp"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_r1074kg"],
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
                            [bl, "xfn_r1074s"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r1074kg",
                        1,
                        32,
                        true,
                        [
                            [lbl, "xfn_r1074kg"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            [movz, 16, 1, 0],
                            ['stp-off', 19, 16, 29, -2],
                            [cbz, 0, ".Lok"],
                            [movz, 19, 12104, 0],
                            [movk, 19, 341, 1],
                            [bl, "xfn_r1074h"],
                            ['mov-rr', 1, 0],
                            ['mov-rr', 0, 19],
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
                            ['ldur-x', 19, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_r1074h", 0, 32, true, Hlp],
                    ["xfn_r1074s", 0, 32, true, Sink]
                ]
            ]
        ]
    ].

%% Negative AArch64 fixtures for R1074: clobbered/OOB `mov-rr` jump-table copies, clobbered stack-slot/NZCV tag-tests,
%% and caller-saved `x9` or non-GC-safe `x19` `k48` across `bl`.
% -spec xav_a64_neg_r1074_cases() -> list().
xav_a64_neg_r1074_cases() ->
    Sink = [[lbl, "xfn_r1074sn"], [movz, 5, 7, 0], ['stur-x', 5, 0, -2], [movz, 0, 7, 0], [ret]],
    Hlp = [[lbl, "xfn_r1074hn"], ['adr-lbl-add', 0, "xstr_7", 2], [ret]],
    [
        [
            "a64-neg-r1074-jtbl-mov-rr-clob",
            nil,
            xav_a64_jtbl_dump(
                "xfn_r1074jn1",
                [
                    [lbl, "xfn_r1074jn1"],
                    [sbfm, 16, 0, 3, 63],
                    ['mov-rr', 17, 16],
                    ['add-i', 17, 17, 1],
                    ['cmp-i', 16, 2],
                    [bcond, "cs", "xjtd_r1074n1"],
                    ['adr-lbl', 16, "xjtbl_r1074n1"],
                    ['ldr-rx', 16, 16, 17, 1],
                    [br, 16],
                    [lbl, "xjta_r1074n1"],
                    [movz, 0, 7, 0],
                    [ret],
                    [lbl, "xjtd_r1074n1"],
                    [movz, 0, 15, 0],
                    [ret]
                ],
                [["xjtbl_r1074n1", "xjta_r1074n1", "xjtd_r1074n1"]]
            ),
            "not proven in [0, 2)"
        ],
        [
            "a64-neg-r1074-jtbl-mov-rr-oob",
            nil,
            xav_a64_jtbl_dump(
                "xfn_r1074jn2",
                [
                    [lbl, "xfn_r1074jn2"],
                    [sbfm, 16, 0, 3, 63],
                    ['mov-rr', 17, 16],
                    ['cmp-i', 16, 3],
                    [bcond, "cs", "xjtd_r1074n2"],
                    ['adr-lbl', 16, "xjtbl_r1074n2"],
                    ['ldr-rx', 16, 16, 17, 1],
                    [br, 16],
                    [lbl, "xjta_r1074n2"],
                    [movz, 0, 7, 0],
                    [ret],
                    [lbl, "xjtd_r1074n2"],
                    [movz, 0, 15, 0],
                    [ret]
                ],
                [["xjtbl_r1074n2", "xjta_r1074n2", "xjtd_r1074n2"]]
            ),
            "exceeds table span 2"
        ],
        [
            "a64-neg-r1074-gc-slot-andbm-clob-slot",
            nil,
            xav_a64_csp_t_dump(
                "xfn_r1074gn1",
                2,
                [
                    [lbl, "xfn_r1074gn1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    [movz, 16, 2, 0],
                    ['stp-off', 19, 16, 29, -2],
                    ['stur-x', 0, 29, -24],
                    ['ldur-x', 6, 29, -24],
                    ['and-bm', 6, 6, 0, 2],
                    ['stur-x', 1, 29, -24],
                    [cbnz, 6, ".Lno"],
                    ['ldur-x', 0, 29, -24],
                    [ubfm, 2, 0, 62, 61],
                    ['stur-x', 2, 29, -24],
                    [bl, "rt_b_cons"],
                    [lbl, ".Lno"],
                    ['ldur-x', 19, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "R1 violation"
        ],
        [
            "a64-neg-r1074-gc-slot-andbm-clob-flags",
            nil,
            xav_a64_csp_t_dump(
                "xfn_r1074gn2",
                2,
                [
                    [lbl, "xfn_r1074gn2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    [movz, 16, 2, 0],
                    ['stp-off', 19, 16, 29, -2],
                    ['stur-x', 0, 29, -24],
                    ['ldur-x', 6, 29, -24],
                    ['and-bm', 6, 6, 0, 2],
                    ['cmp-i', 6, 0],
                    ['cmp-i', 1, 0],
                    [bcond, "ne", ".Lno"],
                    ['ldur-x', 0, 29, -24],
                    [ubfm, 2, 0, 62, 61],
                    ['stur-x', 2, 29, -24],
                    [bl, "rt_b_cons"],
                    [lbl, ".Lno"],
                    ['ldur-x', 19, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "R1 violation"
        ],
        [
            "a64-neg-r1074-sa-find-k48-x9-bl",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r1074kn1",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r1074kn1"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_r1074kg1"],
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
                            [bl, "xfn_r1074sn"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r1074kg1",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r1074kg1"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [cbz, 0, ".Lok"],
                            [movz, 9, 12104, 0],
                            [movk, 9, 341, 1],
                            [bl, "xfn_r1074hn"],
                            ['mov-rr', 1, 0],
                            ['mov-rr', 0, 9],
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
                    ["xfn_r1074hn", 0, 32, true, Hlp],
                    ["xfn_r1074sn", 0, 32, true, Sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
        ],
        [
            "a64-neg-r1074-sa-find-k48-x19-tag1-bl",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r1074kn2",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r1074kn2"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['str-x', 31, 28, 224],
                            [bl, "xfn_r1074kg2"],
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
                            [bl, "xfn_r1074sn"],
                            [lbl, ".Lskip"],
                            [movz, 0, 7, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_r1074kg2",
                        1,
                        32,
                        true,
                        [
                            [lbl, "xfn_r1074kg2"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            [movz, 16, 1, 0],
                            ['stp-off', 19, 16, 29, -2],
                            [cbz, 0, ".Lok"],
                            [movz, 19, 12105, 0],
                            [movk, 19, 341, 1],
                            [bl, "xfn_r1074hn"],
                            ['mov-rr', 1, 0],
                            ['mov-rr', 0, 19],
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
                            ['ldur-x', 19, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_r1074hn", 0, 32, true, Hlp],
                    ["xfn_r1074sn", 0, 32, true, Sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
        ]
    ].

%% Alien semantics helpers

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

