% [Alien pure view (erlang) | 36 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([]).

%% Negative security regressions attacking NHR r12/r13 dominance, fake mid-stream headers, trap/unwind calls while
%% r12/r13 borrowed, offset-0 saves, indirect rsp-aliased slot overwrites, and symbol shadowing.
% local
% -spec xav_pol_neg_s1_nhr_cases() -> list().
xav_pol_neg_s1_nhr_cases() ->
    [
        [
            "s1-neg-nhr-unordered-write-after-pop",
            true,
            xav_pol_dump("xfn_s1n23", 0, [[0, "xfn_s1n23"], [18, 12], [19, 12], [4, 12, 42], [21]]),
            "unauthorized write to nursery pointer r12"
        ],
        [
            "s1-neg-nhr-dead-block-live-read-r12",
            true,
            xav_pol_dump(
                "xfn_s1n24",
                0,
                [[0, "xfn_s1n24"], [1, 0, 12], [21], [0, 90], [18, 12], [19, 12], [21]]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        [
            "s1-neg-nhr-pre-init-read-r12",
            true,
            xav_pol_dump("xfn_s1n25", 0, [[0, "xfn_s1n25"], [18, 12], [1, 0, 12], [19, 12], [21]]),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        [
            "s1-neg-nhr-setcc-leak-upper-r13",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25b",
                        0,
                        112,
                        nil,
                        [
                            [0, "xfn_s1n25b"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [28, 7, 7],
                            [140, "e", 13],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        [
            "s1-neg-nhr-setcc-cross-label-zext",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25c",
                        0,
                        112,
                        nil,
                        [
                            [0, "xfn_s1n25c"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [28, 7, 7],
                            [5, "e", 90],
                            [140, "e", 13],
                            [0, 90],
                            [141, 13],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        [
            "s1-neg-nhr-branch-skipped-restore",
            true,
            xav_pol_dump(
                "xfn_s1n26",
                0,
                [[0, "xfn_s1n26"], [18, 12], [4, 12, 1], [28, 7, 7], [5, "e", 80], [19, 12], [21], [0, 80], [21]]
            ),
            "R3 violation: ret with non-zero rsp=-8"
        ],
        [
            "s1-neg-nhr-push-rax-pop-r12",
            true,
            xav_pol_dump("xfn_s1n27", 0, [[0, "xfn_s1n27"], [18, 0], [19, 12], [18, 12], [19, 12], [21]]),
            "unauthorized write to nursery pointer r12"
        ],
        [
            "s1-neg-nhr-midstream-fake-header",
            true,
            xav_pol_dump(
                "xfn_s1n28",
                0,
                [
                    [0, "xfn_s1n28"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 16],
                    [20, 1515870755],
                    [3, 5, -16, 12],
                    [4, 12, 1],
                    [2, 12, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "unauthorized write to nursery pointer r12"
        ],
        [
            "s1-neg-soffs-framed-offset0-save",
            true,
            xav_pol_dump(
                "xfn_s1n29",
                0,
                [[0, "xfn_s1n29"], [18, 5], [1, 5, 4], [20, 0], [3, 5, 0, 3], [1, 4, 5], [19, 5], [21]]
            ),
            "R3/R4 write overlaps protected frame header/retaddr"
        ],
        [
            "s1-neg-soffs-unframed-offset0-save",
            true,
            xav_pol_dump("xfn_s1n30", 0, [[0, "xfn_s1n30"], [3, 4, 0, 3], [21]]),
            "unframed write overlaps saved rbp/caller frame"
        ],
        [
            "s1-neg-compact-r12-calls-unwind-sibling",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n31",
                        0,
                        80,
                        true,
                        [[0, "xfn_s1n31"], [18, 12], [4, 12, 9], [9, "xfn_s1n31_uw"], [19, 12], [21]]
                    ],
                    ["xfn_s1n31_uw", 0, 80, true, [[0, "xfn_s1n31_uw"], [4, 7, 7], [7, "rt_unwind_return"]]]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-framed-nhr-calls-b-error-sibling",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n32",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n32"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 12, 9],
                            [9, "xfn_s1n32_err"],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_s1n32_err", 0, 80, true, [[0, "xfn_s1n32_err"], [4, 7, 0], [4, 6, 0], [7, "rt_b_error"]]]
                ]
            ),
            "xfn_s1n32@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ],
        [
            "s1-neg-compact-r12-tierA-calls-prim-oob",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n33",
                        0,
                        80,
                        true,
                        [[0, "xfn_s1n33"], [18, 12], [4, 12, 9], [9, "xfn_s1n33_oob"], [19, 12], [21]]
                    ],
                    [
                        "xfn_s1n33_oob",
                        0,
                        80,
                        true,
                        [[0, "xfn_s1n33_oob"], [12, 4, 8], [9, "rt_prim_oob"], [11, 4, 8], [21]]
                    ]
                ]
            ),
            "R4 violation: trap-reaching call xfn_s1n33_oob while r12/r13 compact-saved"
        ],
        [
            "s1-neg-compact-r12-direct-unwind-return",
            true,
            xav_pol_dump(
                "xfn_s1n34",
                0,
                [[0, "xfn_s1n34"], [18, 12], [4, 12, 9], [4, 7, 7], [9, "rt_unwind_return"], [19, 12], [21]]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-compact-merge-r12-vs-rax",
            true,
            xav_pol_dump(
                "xfn_s1n35",
                0,
                [
                    [0, "xfn_s1n35"],
                    [28, 7, 7],
                    [5, "e", 80],
                    [18, 12],
                    [7, 81],
                    [0, 80],
                    [18, 0],
                    [0, 81],
                    [19, 0],
                    [21],
                    [0, 90],
                    [19, 12],
                    [21]
                ]
            ),
            "MIR saved-root slot offsets mismatch at merge"
        ],
        [
            "s1-neg-compact-lea-rsp-overwrite-r12",
            true,
            xav_pol_dump(
                "xfn_s1n36",
                0,
                [[0, "xfn_s1n36"], [18, 12], [14, 0, 4, 0], [3, 0, 0, 1], [19, 12], [21]]
            ),
            "R3/R4 write overwrites saved callee-saved register slot"
        ],
        [
            "s1-neg-nhr-shadow-rt-symbol",
            true,
            xav_pol_dump("rt_alloc", 0, [[0, "rt_alloc"], [4, 0, 1], [21]]),
            "forbidden rt_* label definition in user/std IR: rt_alloc"
        ],
        [
            "s1-neg-nhr-jtbl-skipped-restore",
            true,
            xav_pol_jtbl_dump(
                "xfn_s1n38",
                0,
                [
                    [0, "xfn_s1n38"],
                    [18, 12],
                    [4, 12, 1],
                    [31, 7, 1],
                    [15, 11, "xjtbl_s1n38"],
                    [44, 11, 11, 7],
                    [60, 11],
                    [0, "xjta_s1n38"],
                    [19, 12],
                    [21],
                    [0, "xjtd_s1n38"],
                    [21]
                ],
                [["xjtbl_s1n38", "xjta_s1n38", "xjtd_s1n38"]]
            ),
            "R3 violation: ret with non-zero rsp=-8"
        ]
    ].

%% S1 no-heap-regs read guard across CFG joins: an arm that skips the write or reloads the save slot reaches the
%% join holding the caller's heap register, so the read after the join must stay rejected (key 39 merges by OR).
% local
% -spec xav_pol_neg_s1_nhr_join_cases() -> list().
xav_pol_neg_s1_nhr_join_cases() ->
    [
        [
            "s1-neg-nhr-join-skips-write-r13",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25d",
                        0,
                        112,
                        nil,
                        [
                            [0, "xfn_s1n25d"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [28, 7, 7],
                            [5, "e", 91],
                            [7, 92],
                            [0, 91],
                            [4, 13, 2],
                            [7, 92],
                            [0, 92],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        [
            "s1-neg-nhr-join-restored-r13",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25e",
                        0,
                        112,
                        nil,
                        [
                            [0, "xfn_s1n25e"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [28, 7, 7],
                            [4, 13, 2],
                            [5, "e", 91],
                            [2, 13, 5, -24],
                            [7, 92],
                            [0, 91],
                            [7, 92],
                            [0, 92],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        [
            "s1-neg-nhr-join-skips-write-r12",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25f",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n25f"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [28, 7, 7],
                            [5, "e", 91],
                            [7, 92],
                            [0, 91],
                            [4, 12, 2],
                            [7, 92],
                            [0, 92],
                            [1, 0, 12],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        [
            "s1-neg-nhr-join-restored-r12",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25g",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n25g"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [28, 7, 7],
                            [4, 12, 2],
                            [5, "e", 91],
                            [2, 12, 5, -16],
                            [7, 92],
                            [0, 91],
                            [7, 92],
                            [0, 92],
                            [1, 0, 12],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ]
    ].

%% Framed unguarded 0x5A5A5A23 no-heap-regs fixture: saves r12 at [rbp-16] and r13 at [rbp-24] (rsp=-40, `body`
%% starts at index 7), runs `body`, then restores both registers and returns.
% local
% -spec xav_pol_nhr_fr_dump(string(), list()) -> list().
xav_pol_nhr_fr_dump(Fname, Body) ->
    xav_pol_dump(
        Fname,
        0,
        ([[0, Fname], [18, 5], [1, 5, 4], [20, 1515870755], [12, 4, 24], [3, 5, -16, 12], [3, 5, -24, 13]] ++ (Body ++ [[2, 12, 5, -16], [2, 13, 5, -24], [1, 4, 5], [19, 5], [21]]))
    ).

%% S1 no-heap-regs save-slot reads: a live r12/r13 save slot holds the caller's heap register, so every load that may
%% read it other than the exact `(2 12|13 5 <slot>)` restore is refused, whatever its base, width or register file,
%% and so is the two-function leak of the caller's r13 into a GC-root register.
% local
% -spec xav_pol_neg_s1_nhr_slot_cases() -> list().
xav_pol_neg_s1_nhr_slot_cases() ->
    Slot = "R4 violation: read of saved heap-register slot in no-heap-regs function",
    [
        [
            "s1-neg-nhr-slot-rsp-alias-join-r13",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n49",
                        0,
                        112,
                        nil,
                        [
                            [0, "xfn_s1n49"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [28, 7, 7],
                            [4, 13, 2],
                            [5, "e", 91],
                            [2, 13, 4, 8],
                            [7, 92],
                            [0, 91],
                            [7, 92],
                            [0, 92],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            ("xfn_s1n49@13: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-fp-copy-reload",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n50", [[1, 9, 5], [2, 13, 9, -24], [1, 0, 13]]),
            ("xfn_s1n50@8: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-lea-reload",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n51", [[14, 9, 5, -24], [2, 13, 9, 0], [1, 0, 13]]),
            ("xfn_s1n51@8: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-partial-mov32",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n52", [[135, 13, 5, -24], [1, 0, 13]]),
            ("xfn_s1n52@7: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-partial-movzx8",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n53", [[38, 13, 5, -24], [1, 0, 13]]),
            ("xfn_s1n53@7: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-partial-movsx16",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n54", [[143, 13, 5, -24], [1, 0, 13]]),
            ("xfn_s1n54@7: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-direct-read-rax",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n55", [[2, 0, 5, -24]]),
            ("xfn_s1n55@7: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-xmm-roundtrip",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n56", [[95, 0, 5, -24], [80, 13, 0], [1, 0, 13]]),
            ("xfn_s1n56@7: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-unknown-offset-fp",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n57", [[1, 9, 5], [23, 9, 7], [2, 13, 9, -24], [1, 0, 13]]),
            "xfn_s1n57@9: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-slot-framed-sib",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n58", [[4, 9, -3], [44, 13, 5, 9], [1, 0, 13]]),
            "xfn_s1n58@8: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-slot-compact-sib",
            true,
            xav_pol_dump("xfn_s1n59", 0, [[0, "xfn_s1n59"], [18, 12], [4, 9, 0], [44, 0, 4, 9], [19, 12], [21]]),
            "xfn_s1n59@3: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-slot-two-fn-gc-root",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n60",
                        2,
                        80,
                        true,
                        [
                            [0, "xfn_s1n60"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 2],
                            [18, 3],
                            [20, 7],
                            [12, 4, 64],
                            [9, "xfn_s1n60_leak"],
                            [1, 3, 0],
                            [4, 7, 7],
                            [4, 6, 7],
                            [9, "rt_b_cons"],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_s1n60_leak",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n60_leak"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [2, 13, 4, 8],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            ("xfn_s1n60_leak@7: " ++ Slot)
        ]
    ].

%% More S1 no-heap-regs save-slot and caller-frame reads: a slot reloaded into the other heap register, a slot read
%% after its restore, wide and misaligned overlaps, the caller's rbp in a compact frame, a SIB frame index, and callees
%% reading a borrowing caller's slots above their return address at known and unknown offsets or via their saved rbp.
% local
% -spec xav_pol_neg_s1_nhr_slot2_cases() -> list().
xav_pol_neg_s1_nhr_slot2_cases() ->
    Slot = "R4 violation: read of saved heap-register slot in no-heap-regs function",
    Caller = "R4 violation: no-heap-regs function reads its caller's frame",
    [
        [
            "s1-neg-nhr-slot-cross-reg-reload",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n61", [[2, 12, 5, -24], [1, 0, 12]]),
            ("xfn_s1n61@7: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-read-after-restore",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n62", [[4, 12, 1], [2, 12, 5, -16], [2, 0, 5, -16]]),
            ("xfn_s1n62@9: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-ymm-wide",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n63", [[106, 0, 5, -24]]),
            ("xfn_s1n63@7: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-misaligned",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n64", [[2, 0, 5, -20]]),
            ("xfn_s1n64@7: " ++ Slot)
        ],
        [
            "s1-neg-nhr-slot-compact-caller-rbp",
            true,
            xav_pol_dump("xfn_s1n65", 0, [[0, "xfn_s1n65"], [18, 12], [2, 0, 5, -16], [19, 12], [21]]),
            "xfn_s1n65@2: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-slot-sib-frame-index",
            true,
            xav_pol_nhr_fr_dump("xfn_s1n66", [[14, 9, 5, -24], [4, 10, 0], [187, 0, 10, 9]]),
            "xfn_s1n66@9: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-callee-reads-caller-slot",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n67",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n67"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 12, 1],
                            [4, 13, 2],
                            [9, "xfn_s1n67_leaf"],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_s1n67_leaf", 0, 80, true, [[0, "xfn_s1n67_leaf"], [2, 0, 4, 24], [21]]]
                ]
            ),
            ("xfn_s1n67_leaf@1: " ++ Caller)
        ],
        [
            "s1-neg-nhr-framed-callee-reads-caller-slot",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n68",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n68"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 12, 1],
                            [4, 13, 2],
                            [9, "xfn_s1n68_g"],
                            [1, 13, 0],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_s1n68_g",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n68_g"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [2, 0, 5, 32],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            ("xfn_s1n68_g@7: " ++ Caller)
        ],
        [
            "s1-neg-nhr-leaf-reads-first-caller-word",
            true,
            xav_pol_dump("xfn_s1n69", 0, [[0, "xfn_s1n69"], [2, 0, 4, 8], [21]]),
            ("xfn_s1n69@1: " ++ Caller)
        ],
        [
            "s1-neg-nhr-callee-unknown-offset-caller-slot",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n70",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n70"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 12, 1],
                            [4, 13, 2],
                            [4, 7, 24],
                            [9, "xfn_s1n70_leaf"],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_s1n70_leaf", 0, 80, true, [[0, "xfn_s1n70_leaf"], [1, 9, 4], [23, 9, 7], [2, 0, 9, 0], [21]]]
                ]
            ),
            "xfn_s1n70_leaf@3: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-callee-sib-caller-slot",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n71",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n71"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 12, 1],
                            [4, 13, 2],
                            [9, "xfn_s1n71_leaf"],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_s1n71_leaf", 0, 80, true, [[0, "xfn_s1n71_leaf"], [4, 9, 3], [44, 0, 4, 9], [21]]]
                ]
            ),
            "xfn_s1n71_leaf@2: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-callee-saved-rbp-caller-slot",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n73",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n73"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 12, 1],
                            [4, 13, 2],
                            [9, "xfn_s1n73_g"],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_s1n73_g",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n73_g"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [2, 9, 5, 0],
                            [2, 0, 9, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "xfn_s1n73_g@4: R4 violation: no-heap-regs function reads its saved rbp"
        ],
        [
            "s1-neg-nhr-saved-rbp-rsp-alias",
            true,
            xav_pol_dump(
                "xfn_s1n74",
                0,
                [
                    [0, "xfn_s1n74"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [2, 9, 4, 8],
                    [2, 0, 9, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_s1n74@4: R4 violation: no-heap-regs function reads its saved rbp"
        ],
        [
            "s1-neg-acr-actor-two-hop-gc-fn",
            true,
            xav_pol_dump(
                "xfn_s1n72",
                0,
                [
                    [0, "xfn_s1n72"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [70, 1, 122888],
                    [2, 2, 1, 32],
                    [3, 2, 208, 7],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_s1n72@6: store through frame-derived address of unknown offset"
        ]
    ].

%% Positive twins of S1-N49..S1-N74: with r12/r13 saved, a no-heap-regs function still spills and reloads its own
%% frame word through rbp, rsp and an rbp copy (GPR and XMM), loads through argument pointers (qword, movsd, SIB) and
%% borrows r12 again after its exact restore, and a leaf may still load its return address word or its own pushes.
% local
% -spec xav_pol_pos_s1_nhr_slot_cases() -> list().
xav_pol_pos_s1_nhr_slot_cases() ->
    [
        [
            "s1-pos-nhr-own-spill-reload-while-saved",
            true,
            xav_pol_nhr_fr_dump(
                "xfn_s1p8",
                [
                    [4, 13, 2],
                    [3, 5, -32, 13],
                    [2, 0, 5, -32],
                    [2, 1, 4, 0],
                    [1, 9, 5],
                    [2, 2, 9, -32],
                    [95, 0, 4, 0]
                ]
            )
        ],
        [
            "s1-pos-nhr-arg-loads-while-saved",
            true,
            xav_pol_nhr_fr_dump("xfn_s1p9", [[2, 0, 7, 8], [95, 1, 7, 16], [44, 2, 7, 6]])
        ],
        [
            "s1-pos-nhr-reborrow-after-restore",
            true,
            xav_pol_nhr_fr_dump("xfn_s1p10", [[4, 12, 1], [2, 12, 5, -16], [4, 12, 3], [1, 0, 12]])
        ],
        [
            "s1-pos-nhr-leaf-reads-own-return-address",
            true,
            xav_pol_dump("xfn_s1p11", 0, [[0, "xfn_s1p11"], [2, 1, 4, 0], [4, 1, 0], [4, 0, 8], [21]])
        ],
        [
            "s1-pos-nhr-compact-reads-own-push-slot",
            true,
            xav_pol_dump("xfn_s1p12", 0, [[0, "xfn_s1p12"], [18, 3], [2, 1, 4, 0], [4, 0, 8], [19, 3], [21]])
        ]
    ].

%% Framed unguarded 0x5A5A5A23 no-heap-regs fixture that saves and restores r12 at [rbp-16] and r13 at [rbp-24], then
%% tears its frame down (`mov rsp, rbp` at index 9, rsp=-8) and runs `tail`.
% local
% -spec xav_pol_nhr_td_dump(string(), list()) -> list().
xav_pol_nhr_td_dump(Fname, Tail) ->
    xav_pol_dump(
        Fname,
        0,
        ([
            [0, Fname],
            [18, 5],
            [1, 5, 4],
            [20, 1515870755],
            [12, 4, 24],
            [3, 5, -16, 12],
            [3, 5, -24, 13],
            [2, 12, 5, -16],
            [2, 13, 5, -24],
            [1, 4, 5]
        ] ++ Tail)
    ).

%% Framed no-heap-regs fixture shaped like xa-be-x64-emit-v-extract-mem: xmm15 saved at [rsp], zeroed and staged at
%% [rbp-48] (`mid` starts at index 9; the bytes [rbp-32, rbp-24) above the vector were never written), then `mid`, the
%% xmm15 restore, `add rsp, 16` (which rewrites the flags) and the epilogue.
% local
% -spec xav_pol_nhr_lane_dump(string(), list()) -> list().
xav_pol_nhr_lane_dump(Fname, Mid) ->
    xav_pol_dump(
        Fname,
        0,
        ([
            [0, Fname],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 40],
            [12, 4, 16],
            [98, 4, 0, 15],
            [168, 15, 15],
            [98, 5, -48, 15]
        ] ++ (Mid ++ [[97, 15, 4, 0], [11, 4, 16], [1, 0, 11], [1, 4, 5], [19, 5], [21]]))
    ).

%% S1 no-heap-regs dead stack bytes (R170 HIGH-1): pop, add rsp and `mov rsp, rbp` free stack bytes that still hold a
%% caller's r12, r13 or rbp, so a function may load only bytes it wrote since it last allocated them, whatever reads them
%% (GPR, XMM, lock xadd / xchg / cmpxchg or pop) and on every path; here `push r13; pop r13; sub rsp, 8` re-exposes one.
% local
% -spec xav_pol_neg_s1_nhr_dead_cases() -> list().
xav_pol_neg_s1_nhr_dead_cases() ->
    U = "R4 violation: read of stack bytes this frame has not written since allocating them",
    [
        [
            "s1-neg-nhr-dead-slot-mov",
            true,
            xav_pol_dump(
                "xfn_s1n75",
                0,
                [[0, "xfn_s1n75"], [18, 13], [19, 13], [12, 4, 8], [2, 0, 4, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n75@4: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-slot-pop",
            true,
            xav_pol_dump("xfn_s1n76", 0, [[0, "xfn_s1n76"], [18, 13], [19, 13], [12, 4, 8], [19, 0], [21]]),
            ("xfn_s1n76@4: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-slot-xmm",
            true,
            xav_pol_dump(
                "xfn_s1n77",
                0,
                [[0, "xfn_s1n77"], [18, 12], [19, 12], [12, 4, 8], [95, 0, 4, 0], [80, 0, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n77@4: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-slot-xadd",
            true,
            xav_pol_dump(
                "xfn_s1n78",
                0,
                [[0, "xfn_s1n78"], [18, 13], [19, 13], [12, 4, 8], [4, 0, 0], [72, 4, 0, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n78@5: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-slot-xchg",
            true,
            xav_pol_dump(
                "xfn_s1n79",
                0,
                [[0, "xfn_s1n79"], [18, 13], [19, 13], [12, 4, 8], [4, 0, 0], [73, 4, 0, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n79@5: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-slot-cmpxchg",
            true,
            xav_pol_dump(
                "xfn_s1n80",
                0,
                [[0, "xfn_s1n80"], [18, 13], [19, 13], [12, 4, 8], [4, 0, 0], [74, 4, 0, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n80@5: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-slot-byte-store",
            true,
            xav_pol_dump(
                "xfn_s1n81",
                0,
                [
                    [0, "xfn_s1n81"],
                    [18, 13],
                    [19, 13],
                    [12, 4, 8],
                    [4, 0, 0],
                    [39, 4, 0, 0],
                    [2, 0, 4, 0],
                    [11, 4, 8],
                    [21]
                ]
            ),
            ("xfn_s1n81@6: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-slot-one-arm",
            true,
            xav_pol_dump(
                "xfn_s1n82",
                0,
                [
                    [0, "xfn_s1n82"],
                    [18, 13],
                    [19, 13],
                    [12, 4, 8],
                    [28, 7, 7],
                    [5, "e", 91],
                    [7, 92],
                    [0, 91],
                    [142, 4, 0, 8],
                    [0, 92],
                    [2, 1, 4, 0],
                    [11, 4, 8],
                    [21]
                ]
            ),
            ("xfn_s1n82@10: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-slot-crossed-arms",
            true,
            xav_pol_dump(
                "xfn_s1n98",
                0,
                [
                    [0, "xfn_s1n98"],
                    [12, 4, 16],
                    [28, 7, 7],
                    [5, "e", 91],
                    [142, 4, 0, 8],
                    [7, 92],
                    [0, 91],
                    [142, 4, 8, 8],
                    [0, 92],
                    [2, 1, 4, 8],
                    [11, 4, 16],
                    [21]
                ]
            ),
            ("xfn_s1n98@9: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-slot-two-fn-gc-root",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n83",
                        2,
                        80,
                        true,
                        [
                            [0, "xfn_s1n83"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 2],
                            [18, 3],
                            [20, 7],
                            [12, 4, 64],
                            [9, "xfn_s1n83_leak"],
                            [1, 3, 0],
                            [4, 7, 7],
                            [4, 6, 7],
                            [9, "rt_b_cons"],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_s1n83_leak",
                        0,
                        80,
                        true,
                        [[0, "xfn_s1n83_leak"], [18, 13], [19, 13], [12, 4, 8], [2, 0, 4, 0], [11, 4, 8], [21]]
                    ]
                ]
            ),
            ("xfn_s1n83_leak@4: " ++ U)
        ]
    ].

%% More S1 dead stack bytes: a framed no-heap-regs frame torn down and re-allocated by sub rsp or by a fresh frame, the
%% caller's rbp reloaded after `push rbp; pop rbp` (alone, by pop, and in a three-function GC-root chain), a dead
%% callee's frame read below the caller's rsp, and near misses of the x64 lane idiom (xav-amir-us-shift-out-p).
% local
% -spec xav_pol_neg_s1_nhr_dead2_cases() -> list().
xav_pol_neg_s1_nhr_dead2_cases() ->
    U = "R4 violation: read of stack bytes this frame has not written since allocating them",
    RbpLeak = [[18, 5], [19, 5], [12, 4, 8], [2, 9, 4, 0], [2, 0, 9, -16], [11, 4, 8], [21]],
    [
        [
            "s1-neg-nhr-teardown-sub-rsp",
            true,
            xav_pol_nhr_td_dump("xfn_s1n84", [[12, 4, 24], [2, 0, 4, 0], [11, 4, 24], [19, 5], [21]]),
            ("xfn_s1n84@11: " ++ U)
        ],
        [
            "s1-neg-nhr-teardown-pop-rbp-sub-rsp",
            true,
            xav_pol_nhr_td_dump("xfn_s1n85", [[19, 5], [12, 4, 32], [2, 0, 4, 0], [11, 4, 32], [21]]),
            ("xfn_s1n85@12: " ++ U)
        ],
        [
            "s1-neg-nhr-teardown-reframe",
            true,
            xav_pol_nhr_td_dump(
                "xfn_s1n86",
                [[19, 5], [18, 5], [1, 5, 4], [20, 0], [12, 4, 24], [2, 0, 5, -24], [1, 4, 5], [19, 5], [21]]
            ),
            ("xfn_s1n86@15: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-saved-rbp",
            true,
            xav_pol_dump("xfn_s1n87", 0, al_cons([0, "xfn_s1n87"], RbpLeak)),
            ("xfn_s1n87@4: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-saved-rbp-pop",
            true,
            xav_pol_dump(
                "xfn_s1n88",
                0,
                [[0, "xfn_s1n88"], [18, 5], [19, 5], [12, 4, 8], [19, 9], [2, 0, 9, -16], [21]]
            ),
            ("xfn_s1n88@4: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-saved-rbp-three-fn",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n89",
                        2,
                        80,
                        true,
                        [
                            [0, "xfn_s1n89"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 2],
                            [18, 3],
                            [20, 7],
                            [12, 4, 64],
                            [9, "xfn_s1n89_mid"],
                            [1, 3, 0],
                            [4, 7, 7],
                            [4, 6, 7],
                            [9, "rt_b_cons"],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_s1n89_mid",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n89_mid"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 12, 1],
                            [4, 13, 2],
                            [9, "xfn_s1n89_leaf"],
                            [1, 13, 0],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_s1n89_leaf", 0, 80, true, al_cons([0, "xfn_s1n89_leaf"], RbpLeak)]
                ]
            ),
            ("xfn_s1n89_leaf@4: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-callee-frame",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n90",
                        0,
                        80,
                        true,
                        [[0, "xfn_s1n90"], [12, 4, 8], [9, "xfn_s1n90_g"], [12, 4, 16], [2, 0, 4, 0], [11, 4, 24], [21]]
                    ],
                    ["xfn_s1n90_g", 0, 80, true, [[0, "xfn_s1n90_g"], [18, 13], [19, 13], [21]]]
                ]
            ),
            ("xfn_s1n90@4: " ++ U)
        ],
        [
            "s1-neg-nhr-dead-callee-frame-pop",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n91",
                        0,
                        80,
                        true,
                        [[0, "xfn_s1n91"], [12, 4, 8], [9, "xfn_s1n91_g"], [12, 4, 16], [19, 0], [11, 4, 16], [21]]
                    ],
                    ["xfn_s1n91_g", 0, 80, true, [[0, "xfn_s1n91_g"], [18, 13], [19, 13], [21]]]
                ]
            ),
            ("xfn_s1n91@4: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-no-shift",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n92", [[2, 11, 5, -36]]),
            ("xfn_s1n92@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-short-shift",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n93", [[2, 11, 5, -36], [34, 11, 24], [36, 11, 24]]),
            ("xfn_s1n93@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-setc-cf",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n94", [[2, 11, 5, -36], [34, 11, 32], [140, "b", 0]]),
            ("xfn_s1n94@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-other-reg",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n95", [[2, 11, 5, -36], [34, 9, 32], [36, 9, 32]]),
            ("xfn_s1n95@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-low-bytes",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n96", [[142, 5, -24, 0], [2, 11, 5, -28], [34, 11, 32], [36, 11, 32]]),
            ("xfn_s1n96@10: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-label-between",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n97", [[2, 11, 5, -36], [0, 99], [34, 11, 32], [36, 11, 32]]),
            ("xfn_s1n97@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-sar-first",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n99", [[2, 11, 5, -36], [36, 11, 32], [36, 11, 32]]),
            ("xfn_s1n99@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-xmm-load",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n100", [[95, 11, 5, -36], [34, 11, 32], [36, 11, 32]]),
            ("xfn_s1n100@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-label-after-shl",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n101", [[2, 11, 5, -36], [34, 11, 32], [0, 98], [36, 11, 32]]),
            ("xfn_s1n101@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-jo-after-sar",
            true,
            xav_pol_nhr_lane_dump(
                "xfn_s1n102",
                [[2, 11, 5, -36], [34, 11, 32], [36, 11, 32], [5, "o", 99], [0, 99]]
            ),
            ("xfn_s1n102@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-cmov-after-shl",
            true,
            xav_pol_nhr_lane_dump("xfn_s1n103", [[2, 11, 5, -36], [34, 11, 32], [76, "o", 0, 11], [36, 11, 32]]),
            ("xfn_s1n103@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-jcc-before-cmp",
            true,
            xav_pol_nhr_lane_dump(
                "xfn_s1n104",
                [[2, 11, 5, -36], [34, 11, 32], [5, "o", 99], [10, 11, 0], [0, 99], [36, 11, 32]]
            ),
            ("xfn_s1n104@9: " ++ U)
        ],
        [
            "s1-neg-nhr-lane-adc-before-cmp",
            true,
            xav_pol_nhr_lane_dump(
                "xfn_s1n105",
                [[2, 11, 5, -36], [34, 11, 32], [29, 0, 0], [10, 11, 0], [36, 11, 32]]
            ),
            ("xfn_s1n105@9: " ++ U)
        ]
    ].

%% Positive twins of S1-N75..S1-N97: a no-heap-regs function may read stack bytes it rewrote since allocating them (a
%% qword imm, both arms of a join, two dwords, the byte it stored, a 16-byte XMM store) or its own push, and the x64
%% v.extract-mem lane idiom may load past the staged vector when its shl discards every unwritten byte and the flags
%% are rewritten before anything reads them.
% local
% -spec xav_pol_pos_s1_nhr_dead_cases() -> list().
xav_pol_pos_s1_nhr_dead_cases() ->
    [
        [
            "s1-pos-nhr-dead-slot-rewritten",
            true,
            xav_pol_dump(
                "xfn_s1p13",
                0,
                [
                    [0, "xfn_s1p13"],
                    [18, 13],
                    [19, 13],
                    [12, 4, 8],
                    [142, 4, 0, 8],
                    [2, 1, 4, 0],
                    [4, 0, 8],
                    [11, 4, 8],
                    [21]
                ]
            )
        ],
        [
            "s1-pos-nhr-dead-slot-both-arms",
            true,
            xav_pol_dump(
                "xfn_s1p14",
                0,
                [
                    [0, "xfn_s1p14"],
                    [18, 13],
                    [19, 13],
                    [12, 4, 8],
                    [28, 7, 7],
                    [5, "e", 91],
                    [142, 4, 0, 8],
                    [7, 92],
                    [0, 91],
                    [142, 4, 0, 16],
                    [0, 92],
                    [2, 1, 4, 0],
                    [4, 0, 8],
                    [11, 4, 8],
                    [21]
                ]
            )
        ],
        [
            "s1-pos-nhr-dead-slot-two-dwords",
            true,
            xav_pol_dump(
                "xfn_s1p15",
                0,
                [
                    [0, "xfn_s1p15"],
                    [18, 13],
                    [19, 13],
                    [12, 4, 8],
                    [4, 0, 0],
                    [136, 4, 0, 0],
                    [136, 4, 4, 0],
                    [2, 1, 4, 0],
                    [11, 4, 8],
                    [21]
                ]
            )
        ],
        [
            "s1-pos-nhr-dead-slot-byte-roundtrip",
            true,
            xav_pol_dump(
                "xfn_s1p16",
                0,
                [
                    [0, "xfn_s1p16"],
                    [18, 13],
                    [19, 13],
                    [12, 4, 8],
                    [4, 0, 0],
                    [39, 4, 0, 0],
                    [38, 1, 4, 0],
                    [11, 4, 8],
                    [21]
                ]
            )
        ],
        [
            "s1-pos-nhr-dead-slot-xmm-store",
            true,
            xav_pol_dump(
                "xfn_s1p17",
                0,
                [
                    [0, "xfn_s1p17"],
                    [18, 13],
                    [19, 13],
                    [12, 4, 16],
                    [98, 4, 0, 0],
                    [2, 1, 4, 8],
                    [4, 0, 8],
                    [11, 4, 16],
                    [21]
                ]
            )
        ],
        [
            "s1-pos-nhr-teardown-rewritten",
            true,
            xav_pol_nhr_td_dump(
                "xfn_s1p18",
                [[12, 4, 8], [3, 4, 0, 7], [2, 1, 4, 0], [4, 0, 8], [11, 4, 8], [19, 5], [21]]
            )
        ],
        [
            "s1-pos-nhr-dead-slot-push-pop",
            true,
            xav_pol_dump(
                "xfn_s1p19",
                0,
                [
                    [0, "xfn_s1p19"],
                    [18, 13],
                    [19, 13],
                    [18, 7],
                    [19, 1],
                    [12, 4, 8],
                    [11, 4, 8],
                    [18, 7],
                    [19, 1],
                    [4, 0, 8],
                    [21]
                ]
            )
        ],
        [
            "s1-pos-nhr-lane-i32",
            true,
            xav_pol_nhr_lane_dump("xfn_s1p20", [[2, 11, 5, -36], [34, 11, 32], [36, 11, 32]])
        ],
        [
            "s1-pos-nhr-lane-i16",
            true,
            xav_pol_nhr_lane_dump("xfn_s1p21", [[2, 11, 5, -34], [34, 11, 48], [36, 11, 48]])
        ],
        [
            "s1-pos-nhr-lane-u8",
            true,
            xav_pol_nhr_lane_dump("xfn_s1p22", [[2, 11, 5, -33], [34, 11, 56], [35, 11, 56]])
        ],
        [
            "s1-pos-nhr-lane-cmp-rewrites-flags",
            true,
            xav_pol_nhr_lane_dump(
                "xfn_s1p23",
                [[2, 11, 5, -36], [34, 11, 32], [1, 9, 11], [10, 9, 0], [36, 11, 32]]
            )
        ]
    ].

%% Neon-Rev R189 scope seals: a framed `0x5A5A5A__` push-i binds r12/r13 to its frame only in a mir-nhr function (a
%% header elsewhere, or an invalid sentinel, is refused, never a slot count), and EVERY function may load only stack
%% bytes it wrote since allocating them, never through a SIB or unknown-offset frame address nor above its return
%% address, so no caller harvests a mir-nhr callee's dead r12/r13 save and no callee reads its caller's dead bytes.
% local
% -spec xav_pol_neg_s1_nhr_scope_cases() -> list().
xav_pol_neg_s1_nhr_scope_cases() ->
    U = "R4 violation: read of stack bytes this frame has not written since allocating them",
    H = "R4 violation: no-heap-regs frame header push-i ",
    O = " outside no-heap-regs function",
    [
        [
            "s1-neg-nhr-hdr-pre-prologue",
            true,
            xav_pol_dump(
                "xfn_s1n106",
                0,
                [
                    [0, "xfn_s1n106"],
                    [4, 0, 0],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1515870722],
                    [12, 4, 16],
                    [3, 5, -16, 13],
                    [2, 0, 5, -16],
                    [2, 1, 5, 0],
                    [2, 2, 5, 16],
                    [1, 6, 13],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_s1n106@7: R4 violation: read of saved heap-register slot in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-hdr-push-pop-prefix",
            true,
            xav_pol_dump(
                "xfn_s1n119",
                0,
                [
                    [0, "xfn_s1n119"],
                    [18, 3],
                    [19, 3],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1515870722],
                    [12, 4, 16],
                    [3, 5, -16, 13],
                    [2, 0, 5, -16],
                    [2, 1, 5, 0],
                    [2, 2, 5, 16],
                    [1, 6, 13],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_s1n119@8: R4 violation: read of saved heap-register slot in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-hdr-rsp-prefix",
            true,
            xav_pol_dump(
                "xfn_s1n120",
                0,
                [
                    [0, "xfn_s1n120"],
                    [12, 4, 8],
                    [11, 4, 8],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1515870722],
                    [12, 4, 16],
                    [3, 5, -16, 13],
                    [2, 0, 5, -16],
                    [2, 1, 5, 0],
                    [2, 2, 5, 16],
                    [1, 6, 13],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_s1n120@8: R4 violation: read of saved heap-register slot in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-hdr-cold-bridge",
            true,
            xav_pol_dump(
                "xfn_s1n121",
                0,
                [
                    [0, "xfn_s1n121"],
                    [28, 7, 7],
                    [5, "ne", 92],
                    [4, 0, 7],
                    [21],
                    [0, 92],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1515870722],
                    [12, 4, 16],
                    [3, 5, -16, 13],
                    [2, 0, 5, -16],
                    [2, 1, 5, 0],
                    [2, 2, 5, 16],
                    [1, 6, 13],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_s1n121@11: R4 violation: read of saved heap-register slot in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-hdr-gc-reframe",
            true,
            xav_pol_dump(
                "xfn_s1n107",
                0,
                [
                    [0, "xfn_s1n107"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1515870722],
                    [12, 4, 16],
                    [3, 5, -16, 13],
                    [1, 4, 5],
                    [19, 5],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 16],
                    [2, 0, 5, -16],
                    [13, 0, 7],
                    [5, "ne", 1],
                    [3, 5, -16, 0],
                    [4, 7, 0],
                    [4, 6, 0],
                    [9, "rt_b_cons"],
                    [2, 0, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21],
                    [0, 1],
                    [4, 0, 0],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            ("xfn_s1n107@3: " ++ H ++ "1515870722" ++ O)
        ],
        [
            "s1-neg-nhr-hdr-gc-function",
            true,
            xav_pol_dump(
                "xfn_s1n108",
                1,
                [[0, "xfn_s1n108"], [18, 5], [1, 5, 4], [20, 1515870755], [4, 0, 7], [1, 4, 5], [19, 5], [21]]
            ),
            ("xfn_s1n108@3: " ++ H ++ "1515870755" ++ O)
        ],
        [
            "s1-neg-nhr-hdr-invalid-sentinel",
            true,
            xav_pol_dump(
                "xfn_s1n109",
                0,
                [[0, "xfn_s1n109"], [18, 5], [1, 5, 4], [20, 1515870754], [1, 4, 5], [19, 5], [21]]
            ),
            "xfn_s1n109@3: R4 violation: malformed no-heap-regs frame header push-i 1515870754"
        ],
        [
            "s1-neg-prologue-count-gc-skips",
            true,
            xav_pol_dump(
                "xfn_s1n118",
                1,
                [
                    [0, "xfn_s1n118"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 65536],
                    [12, 4, 8],
                    [4, 7, 0],
                    [4, 6, 0],
                    [9, "rt_b_cons"],
                    [3, 5, -16, 0],
                    [4, 7, 0],
                    [4, 6, 0],
                    [9, "rt_b_cons"],
                    [2, 0, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_s1n118@3: prologue push-i 65536 is no GC slot count (the GC scans only counts below 65536)"
        ],
        [
            "s1-neg-dead-callee-r12-gc-caller",
            true,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n110_g", 0, 80, true, [[0, "xfn_s1n110_g"], [18, 12], [19, 12], [21]]],
                    [
                        "xfn_s1n110",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_s1n110"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [12, 4, 16],
                            [4, 0, 0],
                            [3, 5, -16, 0],
                            [9, "xfn_s1n110_g"],
                            [12, 4, 16],
                            [2, 0, 4, 0],
                            [4, 1, 3735928559],
                            [3, 0, 0, 1],
                            [4, 7, 0],
                            [4, 6, 0],
                            [9, "rt_b_cons"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            ("xfn_s1n110@9: " ++ U)
        ],
        [
            "s1-neg-dead-callee-r13-reframe-root",
            true,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n111_g", 0, 80, true, [[0, "xfn_s1n111_g"], [18, 13], [19, 13], [21]]],
                    [
                        "xfn_s1n111",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_s1n111"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [12, 4, 16],
                            [4, 0, 0],
                            [3, 5, -16, 0],
                            [9, "xfn_s1n111_g"],
                            [1, 4, 5],
                            [19, 5],
                            [18, 5],
                            [1, 5, 4],
                            [20, 5],
                            [12, 4, 48],
                            [2, 0, 5, -40],
                            [13, 0, 7],
                            [5, "ne", 1],
                            [4, 1, 0],
                            [3, 5, -16, 0],
                            [3, 5, -24, 1],
                            [3, 5, -32, 1],
                            [3, 5, -40, 1],
                            [3, 5, -48, 1],
                            [4, 7, 0],
                            [4, 6, 0],
                            [9, "rt_b_cons"],
                            [2, 0, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21],
                            [0, 1],
                            [4, 0, 0],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            ("xfn_s1n111@14: " ++ U)
        ],
        [
            "s1-neg-dead-callee-r13-unframed",
            true,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n112_g", 0, 80, true, [[0, "xfn_s1n112_g"], [18, 13], [19, 13], [21]]],
                    [
                        "xfn_s1n112",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n112"],
                            [12, 4, 8],
                            [9, "xfn_s1n112_g"],
                            [12, 4, 16],
                            [2, 0, 4, 0],
                            [11, 4, 24],
                            [21],
                            [20, 1]
                        ]
                    ]
                ]
            ),
            ("xfn_s1n112@4: " ++ U)
        ],
        [
            "s1-neg-dead-callee-sib-rsp",
            true,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n113_g", 0, 80, true, [[0, "xfn_s1n113_g"], [18, 13], [19, 13], [21]]],
                    [
                        "xfn_s1n113",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1n113"],
                            [12, 4, 8],
                            [9, "xfn_s1n113_g"],
                            [12, 4, 16],
                            [4, 1, 0],
                            [187, 0, 4, 1],
                            [4, 0, 0],
                            [11, 4, 24],
                            [21],
                            [20, 1]
                        ]
                    ]
                ]
            ),
            "xfn_s1n113@5: R4 violation: SIB load through a frame register"
        ],
        [
            "s1-neg-dead-callee-unknown-offset",
            true,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n114_g", 0, 80, true, [[0, "xfn_s1n114_g"], [18, 12], [19, 12], [21]]],
                    [
                        "xfn_s1n114",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_s1n114"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [12, 4, 16],
                            [4, 0, 0],
                            [3, 5, -16, 0],
                            [9, "xfn_s1n114_g"],
                            [12, 4, 16],
                            [4, 1, 0],
                            [14, 9, 4, 0],
                            [23, 9, 1],
                            [2, 0, 9, 0],
                            [4, 7, 0],
                            [4, 6, 0],
                            [9, "rt_b_cons"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "xfn_s1n114@12: R4 violation: load through a frame address of unknown offset"
        ],
        [
            "s1-neg-dead-callee-read-by-next-callee",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n115",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_s1n115"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [12, 4, 8],
                            [4, 0, 0],
                            [3, 5, -16, 0],
                            [9, "xfn_s1n115_g"],
                            [12, 4, 16],
                            [9, "xfn_s1n115_c"],
                            [11, 4, 16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_s1n115_g", 0, 80, true, [[0, "xfn_s1n115_g"], [18, 13], [19, 13], [21]]],
                    [
                        "xfn_s1n115_c",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_s1n115_c"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [12, 4, 8],
                            [4, 0, 0],
                            [3, 5, -16, 0],
                            [2, 0, 5, 16],
                            [4, 0, 0],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "xfn_s1n115_c@7: R4 violation: load from the caller's frame above the return address"
        ],
        [
            "s1-neg-nhr-hdr-dead-code-no-authority",
            true,
            xav_pol_dump(
                "xfn_s1n116",
                0,
                [
                    [0, "xfn_s1n116"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 8],
                    [4, 12, 1],
                    [1, 4, 5],
                    [19, 5],
                    [21],
                    [0, 90],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1515870755],
                    [21]
                ]
            ),
            "xfn_s1n116@5: unauthorized write to nursery pointer r12"
        ],
        [
            "s1-neg-unframed-load-through-rbp",
            true,
            xav_pol_dump("xfn_s1n117", 0, [[0, "xfn_s1n117"], [2, 0, 5, 16], [4, 0, 0], [21], [20, 1]]),
            "xfn_s1n117@1: R4 violation: load through a frame address of unknown offset"
        ]
    ].

%% No-heap-regs frame (header 0x5A5A5A56: r12 slot [rbp-40], r13 slot [rbp-48]) staging a 16-byte vector at [rbp-64],
%% running `mid`, then restoring both slots: the x64 v.extract-mem lane load `(2 11 5 -52)` reads lane 3 and the low
%% dword of the live r13 slot.
% local
% -spec xav_pol_nhr_lane_slot_dump(string(), list()) -> list().
xav_pol_nhr_lane_slot_dump(Fname, Mid) ->
    xav_pol_dump(
        Fname,
        0,
        (([
            [0, Fname],
            [18, 5],
            [1, 5, 4],
            [20, 1515870806],
            [12, 4, 56],
            [3, 5, -40, 12],
            [3, 5, -48, 13],
            [98, 5, -64, 15]
        ] ++ Mid) ++ [[2, 12, 5, -40], [2, 13, 5, -48], [4, 0, 7], [1, 4, 5], [19, 5], [21]])
    ).

%% Lane over-reads into a live r12/r13 save slot: admitted only when the next `shl` discards every slot byte and no
%% flag reader sees the bit it shifts out (xav-amir-nhr-slot-lane-err), as for unwritten bytes.
% local
% -spec xav_pol_neg_s1_nhr_lane_slot_cases() -> list().
xav_pol_neg_s1_nhr_lane_slot_cases() ->
    M = "@8: R4 violation: read of saved heap-register slot in no-heap-regs function",
    [
        [
            "s1-neg-nhr-lane-slot-no-shift",
            true,
            xav_pol_nhr_lane_slot_dump("xfn_s1n122", [[2, 11, 5, -52], [4, 11, 0]]),
            ("xfn_s1n122" ++ M)
        ],
        [
            "s1-neg-nhr-lane-slot-short-shift",
            true,
            xav_pol_nhr_lane_slot_dump(
                "xfn_s1n123",
                [[2, 11, 5, -52], [34, 11, 16], [36, 11, 16], [4, 0, 0], [23, 0, 11]]
            ),
            ("xfn_s1n123" ++ M)
        ],
        [
            "s1-neg-nhr-lane-slot-cf-read",
            true,
            xav_pol_nhr_lane_slot_dump(
                "xfn_s1n124",
                [[2, 11, 5, -52], [34, 11, 32], [5, "b", 99], [36, 11, 32], [4, 0, 0], [23, 0, 11], [0, 99]]
            ),
            ("xfn_s1n124" ++ M)
        ]
    ].

%% Positive twins: a GC-capable function reads its return address word and its own spill, and a borrowing caller calls
%% mir-nhr callees whose header prologue sits after a hoisted early exit or on a cold path (xav-amir-nhr-pro-hdr).
% local
% -spec xav_pol_pos_s1_nhr_scope_cases() -> list().
xav_pol_pos_s1_nhr_scope_cases() ->
    [
        [
            "s1-pos-gc-reads-return-address",
            true,
            xav_pol_dump(
                "xfn_s1p24",
                1,
                [
                    [0, "xfn_s1p24"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 8],
                    [4, 0, 0],
                    [3, 5, -16, 0],
                    [2, 1, 5, 8],
                    [4, 1, 0],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "s1-pos-gc-reads-own-spill",
            true,
            xav_pol_dump(
                "xfn_s1p25",
                1,
                [
                    [0, "xfn_s1p25"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 16],
                    [4, 0, 0],
                    [3, 5, -16, 0],
                    [4, 1, 5],
                    [3, 5, -24, 1],
                    [2, 2, 5, -24],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "s1-pos-nhr-hdr-after-early-exit",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1p26",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1p26"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870752],
                            [12, 4, 8],
                            [3, 5, -16, 12],
                            [4, 12, 5],
                            [9, "xfn_s1p26_g"],
                            [2, 12, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_s1p26_g",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1p26_g"],
                            [28, 7, 7],
                            [5, "e", 91],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870752],
                            [12, 4, 8],
                            [3, 5, -16, 12],
                            [4, 12, 1],
                            [1, 0, 12],
                            [2, 12, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21],
                            [0, 91],
                            [4, 0, 7],
                            [21]
                        ]
                    ]
                ]
            )
        ],
        [
            "s1-pos-nhr-lane-slot-shifted-out",
            true,
            xav_pol_nhr_lane_slot_dump(
                "xfn_s1p28",
                [[2, 11, 5, -52], [34, 11, 32], [36, 11, 32], [4, 0, 0], [23, 0, 11]]
            )
        ],
        [
            "s1-pos-nhr-hdr-on-cold-path",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1p27",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1p27"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870752],
                            [12, 4, 8],
                            [3, 5, -16, 12],
                            [4, 12, 5],
                            [9, "xfn_s1p27_g"],
                            [2, 12, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_s1p27_g",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_s1p27_g"],
                            [28, 7, 7],
                            [5, "ne", 92],
                            [4, 0, 7],
                            [21],
                            [0, 92],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870752],
                            [12, 4, 8],
                            [3, 5, -16, 12],
                            [4, 12, 3],
                            [1, 0, 12],
                            [2, 12, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            )
        ]
    ].

%% Every case of `cases` twice, its strict flag ignored: in Tier A, and as `<name>-strict` in Tier B (--strict-unpriv).
% local
% -spec xav_pol_both_tiers(list(), list()) -> list().
xav_pol_both_tiers(Cases, Acc) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cases),
            xav_pol_both_tiers(
                al_cdr(Cases),
                [[(al_nth(0, C) ++ "-strict"), true, al_nth(2, C), al_nth(3, C)] | al_cons([al_nth(0, C), nil, al_nth(2, C), al_nth(3, C)], Acc)]
            )
    end.

%% Body of function `fname` whose balanced `sub rsp; ...; add rsp` prefix (the shape of nhr-pos-shrink-prefix-moves-rsp)
%% plants a `0x5A5A5A23` header and forged r12/r13 words at [entry-16..entry-32), the frame's `[rbp-8]`, `[rbp-16]` and
%% `[rbp-24]` once `push rbp; mov rbp, rsp` runs, followed by `tail`.
% local
% -spec xav_pol_fphdr_plant_insts(string(), list()) -> list().
xav_pol_fphdr_plant_insts(Fname, Tail) ->
    ([
    [0, Fname],
    [12, 4, 32],
    [4, 0, 3735928559],
    [3, 4, 0, 0],
    [3, 4, 8, 0],
    [4, 0, 1515870755],
    [3, 4, 16, 0],
    [11, 4, 32],
    [18, 5],
    [1, 5, 4]
] ++ Tail).

%% Neon-Rev R225 CRIT-1 seals: rt_restore_heap_regs reloads r12/r13 as the `[rbp-8]` word of every frame on the rbp
%% chain names, so no trap may be reached while rbp names this frame but `[rbp-8]` holds a word earlier code left
%% there: after `mov rbp, rsp` until the prologue push-i writes it (Way A plants the word before `push rbp`, Way B
%% between `push rbp` and `mov rbp, rsp`) only a call of a trap, whose return address overwrites the word, may run,
%% and after `mov rsp, rbp` frees it nothing may until `pop rbp` (xav-amir-fp-hdr-err).
% local
% -spec xav_pol_neg_s1_nhr_fphdr_cases() -> list().
xav_pol_neg_s1_nhr_fphdr_cases() ->
    V = " R4 violation: call/trap ",
    Bh = " before the prologue push-i writes the frame header [rbp-8]",
    Ah = " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names",
    xav_pol_both_tiers([
        [
            "s1-neg-fphdr-way-a-jmp-trap",
            nil,
            xav_pol_dump("xfn_s1n125", 0, xav_pol_fphdr_plant_insts("xfn_s1n125", [[7, "rt_err_type"]])),
            ("xfn_s1n125@10:" ++ V ++ "rt_err_type" ++ Bh)
        ],
        [
            "s1-neg-fphdr-way-a-jcc-trap-gc",
            nil,
            xav_pol_dump(
                "xfn_s1n126",
                1,
                xav_pol_fphdr_plant_insts(
                    "xfn_s1n126",
                    [
                        [10, 7, 0],
                        [5, "ne", "rt_err_type"],
                        [20, 1],
                        [12, 4, 8],
                        [4, 0, 7],
                        [3, 5, -16, 0],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                )
            ),
            ("xfn_s1n126@11:" ++ V ++ "rt_err_type" ++ Bh)
        ],
        [
            "s1-neg-fphdr-way-a-call-trapping-callee",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n128",
                        0,
                        80,
                        true,
                        xav_pol_fphdr_plant_insts(
                            "xfn_s1n128",
                            [[9, "xfn_s1n128_t"], [20, 0], [4, 0, 7], [1, 4, 5], [19, 5], [21]]
                        )
                    ],
                    ["xfn_s1n128_t", 0, 80, true, [[0, "xfn_s1n128_t"], [7, "rt_err_type"]]]
                ]
            ),
            ("xfn_s1n128@10:" ++ V ++ "xfn_s1n128_t" ++ Bh)
        ],
        [
            "s1-neg-fphdr-way-b-jmp-trap",
            nil,
            xav_pol_dump(
                "xfn_s1n129",
                0,
                [
                    [0, "xfn_s1n129"],
                    [18, 5],
                    [20, 1515870755],
                    [4, 0, 3735928559],
                    [18, 0],
                    [18, 0],
                    [11, 4, 24],
                    [1, 5, 4],
                    [7, "rt_err_type"]
                ]
            ),
            ("xfn_s1n129@8:" ++ V ++ "rt_err_type" ++ Bh)
        ],
        [
            "s1-neg-r387-compact-post-push-sguard",
            nil,
            xav_pol_dump(
                "xfn_r387n1",
                0,
                [
                    [0, "xfn_r387n1"],
                    [18, 12],
                    [70, 11, 504],
                    [22, 4, 11],
                    [5, "be", "rt_sb_stack_err"],
                    [4, 12, 9],
                    [1, 0, 12],
                    [19, 12],
                    [21]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-r387-compact-backedge-entry-sguard",
            nil,
            xav_pol_dump(
                "xfn_r387n2",
                0,
                [
                    [0, "xfn_r387n2"],
                    [70, 11, 504],
                    [22, 4, 11],
                    [5, "be", "rt_sb_stack_err"],
                    [18, 12],
                    [4, 12, 9],
                    [10, 7, 0],
                    [5, "ne", "xfn_r387n2"],
                    [1, 0, 12],
                    [19, 12],
                    [21]
                ]
            ),
            "MIR stack depth mismatch at merge"
        ],
        [
            "s1-neg-r387-compact-calls-entry-sguard-callee",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_r387n3",
                        0,
                        80,
                        true,
                        [[0, "xfn_r387n3"], [18, 12], [4, 12, 9], [9, "xfn_r387n3_c"], [19, 12], [21]]
                    ],
                    [
                        "xfn_r387n3_c",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_r387n3_c"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 12],
                            [4, 12, 9],
                            [1, 0, 12],
                            [19, 12],
                            [21]
                        ]
                    ]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-r387-compact-selfrec-entry-sguard",
            nil,
            xav_pol_dump(
                "xfn_r387n4",
                0,
                [
                    [0, "xfn_r387n4"],
                    [70, 11, 504],
                    [22, 4, 11],
                    [5, "be", "rt_sb_stack_err"],
                    [18, 12],
                    [4, 12, 9],
                    [9, "xfn_r387n4"],
                    [1, 0, 12],
                    [19, 12],
                    [21]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-fphdr-way-b-jcc-trap-gc",
            nil,
            xav_pol_dump(
                "xfn_s1n130",
                1,
                [
                    [0, "xfn_s1n130"],
                    [18, 5],
                    [20, 1515870755],
                    [4, 0, 3735928559],
                    [18, 0],
                    [18, 0],
                    [11, 4, 24],
                    [1, 5, 4],
                    [10, 7, 0],
                    [5, "ne", "rt_err_type"],
                    [20, 1],
                    [12, 4, 8],
                    [4, 0, 7],
                    [3, 5, -16, 0],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            ("xfn_s1n130@9:" ++ V ++ "rt_err_type" ++ Bh)
        ],
        [
            "s1-neg-fphdr-epilogue-jmp-trap",
            nil,
            xav_pol_dump(
                "xfn_s1n132",
                0,
                [
                    [0, "xfn_s1n132"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [1, 4, 5],
                    [20, 1515870755],
                    [4, 0, 3735928559],
                    [18, 0],
                    [18, 0],
                    [7, "rt_err_type"]
                ]
            ),
            ("xfn_s1n132@9:" ++ V ++ "rt_err_type" ++ Ah)
        ],
        [
            "s1-neg-fphdr-epilogue-call-trap-gc",
            nil,
            xav_pol_dump(
                "xfn_s1n133",
                1,
                [
                    [0, "xfn_s1n133"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 8],
                    [4, 0, 7],
                    [3, 5, -16, 0],
                    [1, 4, 5],
                    [20, 1515870755],
                    [4, 0, 3735928559],
                    [18, 0],
                    [18, 0],
                    [9, "rt_err_type"]
                ]
            ),
            ("xfn_s1n133@12:" ++ V ++ "rt_err_type" ++ Ah)
        ],
        [
            "s1-neg-fphdr-epilogue-sub-store-jcc",
            nil,
            xav_pol_dump(
                "xfn_s1n134",
                0,
                [
                    [0, "xfn_s1n134"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [1, 4, 5],
                    [12, 4, 24],
                    [4, 0, 1515870755],
                    [3, 4, 16, 0],
                    [4, 0, 3735928559],
                    [3, 4, 8, 0],
                    [3, 4, 0, 0],
                    [10, 7, 0],
                    [5, "ne", "rt_err_type"],
                    [11, 4, 24],
                    [19, 5],
                    [4, 0, 7],
                    [21]
                ]
            ),
            ("xfn_s1n134@12:" ++ V ++ "rt_err_type" ++ Ah)
        ],
        [
            "s1-neg-fphdr-epilogue-reframe-trap",
            nil,
            xav_pol_dump(
                "xfn_s1n135",
                0,
                [
                    [0, "xfn_s1n135"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [1, 4, 5],
                    [20, 1515870755],
                    [4, 0, 3735928559],
                    [18, 0],
                    [18, 0],
                    [11, 4, 24],
                    [1, 5, 4],
                    [7, "rt_err_type"]
                ]
            ),
            ("xfn_s1n135@11:" ++ V ++ "rt_err_type" ++ Bh)
        ],
        [
            "s1-neg-fphdr-epilogue-join-trap",
            nil,
            xav_pol_dump(
                "xfn_s1n136",
                0,
                [
                    [0, "xfn_s1n136"],
                    [18, 5],
                    [13, 7, 7],
                    [5, "ne", 96],
                    [1, 5, 4],
                    [20, 0],
                    [4, 0, 7],
                    [1, 4, 5],
                    [0, 96],
                    [13, 6, 7],
                    [5, "ne", "rt_err_type"],
                    [19, 5],
                    [4, 0, 7],
                    [21]
                ]
            ),
            ("xfn_s1n136@10:" ++ V ++ "rt_err_type" ++ Ah)
        ]
    ], nil).

%% Neon-Rev R225 HIGH-1 seals: a flag-only cmp/test (op 10, 13, 22, 28) of r12 or r13 in a mir-nhr function steps
%% through xav-amir-nhr-read-err instead of the xav-amir-exec-blk fast path (xav-amir-nhr-flag-read-p).
% local
% -spec xav_pol_neg_s1_nhr_cmp_cases() -> list().
xav_pol_neg_s1_nhr_cmp_cases() ->
    R12 = " R4 violation: read of unsaved/uninitialized heap reg r12",
    R13 = " R4 violation: read of unsaved/uninitialized heap reg r13",
    xav_pol_both_tiers(
        [
            [
                "s1-neg-nhr-cmp-test-r13-oracle",
                nil,
                xav_pol_fns_dump(
                    [
                        [
                            "xfn_s1n137",
                            2,
                            80,
                            true,
                            [
                                [0, "xfn_s1n137"],
                                [18, 5],
                                [1, 5, 4],
                                [20, 2],
                                [12, 4, 24],
                                [4, 0, 7],
                                [3, 5, -16, 0],
                                [3, 5, -24, 0],
                                [9, "xfn_s1n137_leak"],
                                [3, 5, -16, 0],
                                [4, 7, 7],
                                [4, 6, 7],
                                [9, "rt_b_cons"],
                                [2, 0, 5, -16],
                                [1, 4, 5],
                                [19, 5],
                                [21]
                            ]
                        ],
                        [
                            "xfn_s1n137_leak",
                            0,
                            80,
                            true,
                            [
                                [0, "xfn_s1n137_leak"],
                                [4, 9, 0],
                                [4, 10, 1],
                                [0, 9500],
                                [28, 13, 10],
                                [5, "e", 9501],
                                [25, 9, 10],
                                [0, 9501],
                                [23, 10, 10],
                                [5, "ne", 9500],
                                [1, 0, 9],
                                [13, 0, 7],
                                [5, "ne", "rt_err_type"],
                                [18, 5],
                                [1, 5, 4],
                                [20, 1515870722],
                                [12, 4, 8],
                                [3, 5, -16, 13],
                                [4, 13, 0],
                                [2, 13, 5, -16],
                                [1, 4, 5],
                                [19, 5],
                                [21]
                            ]
                        ]
                    ]
                ),
                ("xfn_s1n137_leak@4:" ++ R13)
            ],
            [
                "s1-neg-nhr-cmp-r12-before-save-setcc",
                nil,
                xav_pol_dump(
                    "xfn_s1n138",
                    0,
                    [
                        [0, "xfn_s1n138"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870752],
                        [12, 4, 8],
                        [22, 6, 12],
                        [140, "l", 0],
                        [141, 0],
                        [3, 5, -16, 12],
                        [4, 12, 1],
                        [2, 12, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ),
                ("xfn_s1n138@5:" ++ R12)
            ],
            [
                "s1-neg-nhr-cmp-imm-r12-prefix",
                nil,
                xav_pol_dump(
                    "xfn_s1n139",
                    0,
                    [
                        [0, "xfn_s1n139"],
                        [10, 12, 0],
                        [5, "ge", 9400],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870752],
                        [12, 4, 8],
                        [3, 5, -16, 12],
                        [4, 12, 1],
                        [2, 12, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21],
                        [0, 9400],
                        [4, 0, 7],
                        [21]
                    ]
                ),
                ("xfn_s1n139@1:" ++ R12)
            ],
            [
                "s1-neg-nhr-test-imm-r13-saved-unwritten",
                nil,
                xav_pol_dump(
                    "xfn_s1n140",
                    0,
                    [
                        [0, "xfn_s1n140"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870722],
                        [12, 4, 8],
                        [3, 5, -16, 13],
                        [13, 13, 1],
                        [5, "e", 9401],
                        [4, 13, 1],
                        [0, 9401],
                        [2, 13, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [4, 0, 7],
                        [21]
                    ]
                ),
                ("xfn_s1n140@6:" ++ R13)
            ],
            [
                "s1-neg-nhr-cmp-r13-rsi-prefix",
                nil,
                xav_pol_dump(
                    "xfn_s1n141",
                    0,
                    [
                        [0, "xfn_s1n141"],
                        [22, 13, 6],
                        [5, "ge", 9400],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870722],
                        [12, 4, 8],
                        [3, 5, -16, 13],
                        [4, 13, 1],
                        [2, 13, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21],
                        [0, 9400],
                        [4, 0, 7],
                        [21]
                    ]
                ),
                ("xfn_s1n141@1:" ++ R13)
            ]
        ],
        xav_pol_neg_l1_l2_cases()
    ).

%% Build an unprivileged AIR-bound x86-64 MIR dump with one function `fname` and instruction list `insts`.
% local
% -spec xav_pol_air_bound_dump(string(), list()) -> list().
xav_pol_air_bound_dump(Fname, Insts) ->
    [
        'xa-air-mir-dump-v2',
        "l2-neg",
        nil,
        [
            'air-module',
            m,
            [func, al_sym(Fname), [[a, val]], '->', [val], [attrs], [block, b0, [[a, val]], [ret, a]]]
        ],
        [[Fname, 0, 16, true, Insts, nil, [ev, 1]]]
    ].

%% L1-Opus (x86-64 r12 nursery headroom) and L2-Opus (D4a privileged ops in unprivileged AIR-bound MIR in default mode).
% local
% -spec xav_pol_neg_l1_l2_cases() -> list().
xav_pol_neg_l1_l2_cases() ->
    (xav_pol_both_tiers(
    [
        [
            "l1-neg-x64-r12-del-limit-check",
            nil,
            xav_pol_dump(
                "xfn_l1n1",
                0,
                [
                    [0, "xfn_l1n1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 8],
                    [1, 0, 12],
                    [11, 12, 16],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_l1n1@6: unauthorized write to nursery pointer r12"
        ],
        [
            "l1-neg-x64-r12-over-bump",
            nil,
            xav_pol_dump(
                "xfn_l1n2",
                0,
                [
                    [0, "xfn_l1n2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 8],
                    [14, 11, 12, 16],
                    [22, 11, 13],
                    [5, "a", 9510],
                    [1, 0, 12],
                    [11, 12, 24],
                    [0, 9510],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_l1n2@9: unauthorized write to nursery pointer r12"
        ],
        [
            "l1-neg-x64-r12-under-rt-alloc",
            nil,
            xav_pol_dump(
                "xfn_l1n3",
                0,
                [
                    [0, "xfn_l1n3"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 8],
                    [14, 11, 12, 48],
                    [22, 11, 13],
                    [5, "a", 9520],
                    [1, 0, 12],
                    [11, 12, 16],
                    [0, 9521],
                    [1, 0, 12],
                    [11, 12, 32],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21],
                    [0, 9520],
                    [4, 7, 24],
                    [9, "rt_alloc"],
                    [14, 12, 0, 16],
                    [7, 9521]
                ]
            ),
            "xfn_l1n3@12: unauthorized write to nursery pointer r12"
        ],
        [
            "l1-neg-x64-r12-under-rt-alloc-rewind",
            nil,
            xav_pol_dump(
                "xfn_l1n4",
                0,
                [
                    [0, "xfn_l1n4"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 8],
                    [4, 7, 16],
                    [9, "rt_alloc"],
                    [14, 12, 0, 24],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_l1n4@7: unauthorized write to nursery pointer r12"
        ],
        [
            "l1-neg-x64-r12-mov-unchecked",
            nil,
            xav_pol_dump(
                "xfn_l1n5",
                0,
                [
                    [0, "xfn_l1n5"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 8],
                    [14, 11, 12, 16],
                    [1, 0, 12],
                    [1, 12, 11],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_l1n5@7: unauthorized write to nursery pointer r12"
        ],
        [
            "l1-neg-x64-r12-large-rt-alloc-g2",
            nil,
            xav_pol_dump(
                "xfn_l1n6",
                0,
                [
                    [0, "xfn_l1n6"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 8],
                    [4, 7, 1048576],
                    [9, "rt_alloc"],
                    [14, 12, 0, 8],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_l1n6@7: unauthorized write to nursery pointer r12"
        ],
        [
            "l1-neg-x64-r12-large-rt-alloc-g3",
            nil,
            xav_pol_dump(
                "xfn_l1n7",
                0,
                [
                    [0, "xfn_l1n7"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 8],
                    [4, 7, 1048576],
                    [9, "rt_alloc"],
                    [14, 12, 0, 8],
                    [11, 12, 1048568],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_l1n7@7: unauthorized write to nursery pointer r12"
        ]
    ],
    nil
) ++ ([
    [
        "l2-neg-x64-unpriv-air-in",
        nil,
        xav_pol_air_bound_dump("xfn_l2n1", [[0, "xfn_l2n1"], [227], [4, 0, 7], [21]]),
        "xfn_l2n1@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 227"
    ],
    [
        "l2-neg-x64-unpriv-air-wrmsr",
        nil,
        xav_pol_air_bound_dump("xfn_l2n2", [[0, "xfn_l2n2"], [234], [4, 0, 7], [21]]),
        "xfn_l2n2@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 234"
    ],
    [
        "l2-neg-x64-unpriv-air-hlt-dead",
        nil,
        xav_pol_air_bound_dump("xfn_l2n3", [[0, "xfn_l2n3"], [4, 0, 7], [21], [237]]),
        "xfn_l2n3@3: forbidden privileged ISA op in unprivileged AIR-bound MIR: 237"
    ],
    [
        "t2-neg-x64-raw-mv-tail-rt",
        nil,
        [
            'xa-air-mir-dump-v2',
            "m4b",
            nil,
            [
                'air-module',
                "m",
                [
                    func,
                    "f_bad_mv",
                    [[x, val], [y, val]],
                    '->',
                    [val, val],
                    [attrs, [conv, 'raw-mv']],
                    [block, entry, nil, [ret, x, y]]
                ],
                [
                    func,
                    "caller",
                    [[a, val], [b, val]],
                    '->',
                    [val],
                    [
                        block,
                        entry,
                        nil,
                        [
                            '=',
                            [[r0, val], [r1, val]],
                            [call, [sym, f_bad_mv], a, b],
                            [attr, abi, [['raw-mv'], [params, val, val], [rets, val, val]]]
                        ],
                        [ret, r1]
                    ]
                ]
            ],
            [
                [
                    "xfn_f_bad_mv",
                    0,
                    0,
                    0,
                    [[0, "xfn_f_bad_mv"], [7, "rt_add2"]],
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "f_bad_mv"],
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
                    "xfn_caller",
                    0,
                    0,
                    0,
                    [
                        [0, "xfn_caller"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [9, "xfn_f_bad_mv"],
                        [1, 0, 2],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ],
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "caller"],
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
        "xfn_caller@9: call-clobbered register passed in rax to <return>"
    ],
    [
        "t2-neg-x64-raw-mv-tail-op8",
        nil,
        [
            'xa-air-mir-dump-v2',
            "m4b",
            nil,
            [
                'air-module',
                "m",
                [func, "f_sv", [[x, val], [y, val]], '->', [val], [block, entry, nil, [ret, x]]],
                [
                    func,
                    "f_bad_mv",
                    [[x, val], [y, val]],
                    '->',
                    [val, val],
                    [attrs, [conv, 'raw-mv']],
                    [block, entry, nil, [ret, x, y]]
                ],
                [
                    func,
                    "caller",
                    [[a, val], [b, val]],
                    '->',
                    [val],
                    [
                        block,
                        entry,
                        nil,
                        [
                            '=',
                            [[r0, val], [r1, val]],
                            [call, [sym, f_bad_mv], a, b],
                            [attr, abi, [['raw-mv'], [params, val, val], [rets, val, val]]]
                        ],
                        [ret, r1]
                    ]
                ]
            ],
            [
                [
                    "xfn_f_sv",
                    0,
                    0,
                    0,
                    [[0, "xfn_f_sv"], [18, 5], [1, 5, 4], [20, 0], [12, 4, 8], [9, "rt_add2"], [1, 4, 5], [19, 5], [21]],
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "f_sv"],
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
                    "xfn_f_bad_mv",
                    0,
                    0,
                    0,
                    [[0, "xfn_f_bad_mv"], [8, "xfn_f_sv"]],
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "f_bad_mv"],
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
                    "xfn_caller",
                    0,
                    0,
                    0,
                    [
                        [0, "xfn_caller"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [9, "xfn_f_bad_mv"],
                        [1, 0, 2],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ],
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "caller"],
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
        "xfn_caller@9: call-clobbered register passed in rax to <return>"
    ]
] ++ xav_pol_neg_t2_rmv_cases())).

%% Tier-2 x86-64 raw-mv indirect tail-jump (T05) and copied gs:[0] TC mv-count/mv-roots write negatives.
% local
% -spec xav_pol_neg_t2_rmv_cases() -> list().
xav_pol_neg_t2_rmv_cases() ->
    ([
    [
        "t2-neg-x64-raw-mv-tail-op60",
        nil,
        [
            'xa-air-mir-dump-v2',
            "m4b",
            nil,
            [
                'air-module',
                "m",
                [
                    func,
                    "f_bad_mv",
                    [[x, val], [y, val]],
                    '->',
                    [val, val],
                    [attrs, [conv, 'raw-mv']],
                    [block, entry, nil, [ret, x, y]]
                ],
                [func, "sv", [[a, val]], '->', [val], [block, entry, nil, [ret, a]]],
                [
                    func,
                    "caller",
                    [[a, val], [b, val]],
                    '->',
                    [val],
                    [
                        block,
                        entry,
                        nil,
                        [
                            '=',
                            [[r0, val], [r1, val]],
                            [call, [sym, f_bad_mv], a, b],
                            [attr, abi, [['raw-mv'], [params, val, val], [rets, val, val]]]
                        ],
                        [ret, r1]
                    ]
                ]
            ],
            [
                [
                    "xfn_f_bad_mv",
                    0,
                    0,
                    0,
                    [[0, "xfn_f_bad_mv"], [4, 10, 7], [15, 11, "xfn_sv"], [60, 11]],
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "f_bad_mv"],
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
                    "xfn_sv",
                    0,
                    0,
                    0,
                    [[0, "xfn_sv"], [1, 0, 7], [21]],
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "sv"],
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
                    "xfn_caller",
                    0,
                    0,
                    0,
                    [
                        [0, "xfn_caller"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 8],
                        [9, "xfn_f_bad_mv"],
                        [1, 0, 2],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ],
                    nil,
                    [
                        ev,
                        1,
                        ['air-fn', "caller"],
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
        "xfn_caller@9: call-clobbered register passed in rax to <return>"
    ],
    [
        "t2-neg-x64-raw-mv-tc216-gs0-copy",
        nil,
        [
            'xa-air-mir-dump-v2',
            "m4b",
            nil,
            [
                'air-module',
                "m",
                [
                    func,
                    "xfn_mv",
                    [[a, val]],
                    '->',
                    [val, val],
                    [attrs, 'closed-world', 'raw-mv'],
                    [block, b0, [[a, val]], [ret, a, a]]
                ]
            ],
            [
                [
                    "xfn_mv",
                    0,
                    16,
                    true,
                    [
                        [0, "xfn_mv"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 16],
                        [70, 1, 0],
                        [3, 1, 216, 0],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ],
                    nil,
                    [
                        ev,
                        1,
                        [
                            'tier2-v1',
                            [sig, [params, val], [rets, val, val], ['raw-mv']],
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
        "xfn_mv@6: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
    ],
    [
        "t2-neg-x64-raw-mv-tc240-gs0-copy",
        nil,
        [
            'xa-air-mir-dump-v2',
            "m4b",
            nil,
            [
                'air-module',
                "m",
                [
                    func,
                    "xfn_mv",
                    [[a, val]],
                    '->',
                    [val, val],
                    [attrs, 'closed-world', 'raw-mv'],
                    [block, b0, [[a, val]], [ret, a, a]]
                ]
            ],
            [
                [
                    "xfn_mv",
                    0,
                    16,
                    true,
                    [
                        [0, "xfn_mv"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 0],
                        [12, 4, 16],
                        [70, 1, 0],
                        [3, 1, 240, 0],
                        [4, 0, 7],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ],
                    nil,
                    [
                        ev,
                        1,
                        [
                            'tier2-v1',
                            [sig, [params, val], [rets, val, val], ['raw-mv']],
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
        "xfn_mv@6: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
    ]
] ++ (xav_pol_neg_bsx_fpx_cases() ++ (xav_pol_neg_t2_wrs_zgrd_cases() ++ (xav_t2_neg_r1074_loop_phi_cases() ++ (xav_pol_neg_bsx_nz_prespill_cases() ++ (xav_pol_neg_fx_flag_slot_cases() ++ xav_pol_neg_fxret_adr_cases())))))).

%% Negative controls for raw-mv `rt_x64_wr_slow`/`$f64` clobber seeding and `xav-zero-guard-shape` flag/cc bounds.
% local
% -spec xav_pol_neg_t2_wrs_zgrd_cases() -> list().
xav_pol_neg_t2_wrs_zgrd_cases() ->
    [
        [
            "t2-neg-x64-raw-mv-wr-slow-clobbers-r11",
            nil,
            [
                'xa-air-mir-dump-v2',
                "m4b",
                nil,
                [
                    'air-module',
                    "m",
                    [
                        func,
                        "f_wrs_bad",
                        [[x, val], [y, val]],
                        '->',
                        [val, val],
                        [attrs, [conv, 'raw-mv']],
                        [block, entry, nil, [ret, x, y]]
                    ],
                    [
                        func,
                        "caller",
                        [[a, val], [b, val]],
                        '->',
                        [val],
                        [
                            block,
                            entry,
                            nil,
                            [
                                '=',
                                [[r0, val], [r1, val]],
                                [call, [sym, f_wrs_bad], a, b],
                                [attr, abi, [['raw-mv'], [params, val, val], [rets, val, val]]]
                            ],
                            [ret, r1]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_f_wrs_bad",
                        0,
                        0,
                        0,
                        [
                            [0, "xfn_f_wrs_bad"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [4, 11, 0],
                            [1, 10, 7],
                            [9, "rt_x64_wr_slow"],
                            [1, 0, 7],
                            [1, 2, 11],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "f_wrs_bad"],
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
                        "xfn_caller",
                        0,
                        0,
                        0,
                        [
                            [0, "xfn_caller"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_f_wrs_bad"],
                            [1, 0, 2],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "caller"],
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
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        [
            "t2-neg-x64-raw-mv-f64-clobbers-rax",
            nil,
            [
                'xa-air-mir-dump-v2',
                "m4b",
                nil,
                [
                    'air-module',
                    "m",
                    [func, "f_dbl$f64", [[x, f64]], '->', [f64], [block, entry, nil, [ret, x]]],
                    [
                        func,
                        "caller",
                        [[a, val], [b, val]],
                        '->',
                        [val],
                        [
                            block,
                            entry,
                            nil,
                            [
                                '=',
                                [[r0, val], [r1, val]],
                                [call, [sym, f_rmv_f64], a, b],
                                [attr, abi, [['raw-mv'], [params, val, val], [rets, val, val]]]
                            ],
                            [ret, r1]
                        ]
                    ],
                    [
                        func,
                        "f_rmv_f64",
                        [[x, val], [y, val]],
                        '->',
                        [val, val],
                        [attrs, [conv, 'raw-mv']],
                        [block, entry, nil, [ret, x, y]]
                    ]
                ],
                [
                    [
                        "xfn_f_dbl$f64",
                        0,
                        0,
                        0,
                        [[0, "xfn_f_dbl$f64"], [168, 0, 0], [21]],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "f_dbl$f64"],
                            [
                                'tier2-v1',
                                [sig, [params, f64], [rets, f64], legacy],
                                [layout, [0, f64, fp, xmm0]],
                                0,
                                0,
                                ['entry-copy', 0, 0],
                                [calls]
                            ]
                        ]
                    ],
                    [
                        "xfn_caller",
                        0,
                        0,
                        0,
                        [
                            [0, "xfn_caller"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_f_rmv_f64"],
                            [1, 0, 2],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "caller"],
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
                        "xfn_f_rmv_f64",
                        0,
                        0,
                        0,
                        [
                            [0, "xfn_f_rmv_f64"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_f_dbl$f64"],
                            [4, 2, 0],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "f_rmv_f64"],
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
                    ]
                ]
            ],
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        [
            "zgrd-neg-and-rr-ucomisd-clobbers-flags",
            nil,
            xav_pol_dump(
                "xfn_zgn1",
                1,
                [
                    [0, "xfn_zgn1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [4, 2, 1],
                    [4, 1, 3],
                    [26, 2, 1],
                    [91, 0, 1],
                    [5, "e", 9610],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21],
                    [0, 9610],
                    [3, 5, -16, 2],
                    [4, 7, 16],
                    [9, "rt_alloc"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_zgn1@17: R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "zgrd-neg-setg-movzx-jge-wrong-cc",
            nil,
            xav_pol_dump(
                "xfn_zgn2",
                1,
                [
                    [0, "xfn_zgn2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [1, 1, 7],
                    [28, 1, 1],
                    [140, "g", 1],
                    [141, 1],
                    [5, "ge", 9611],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21],
                    [0, 9611],
                    [3, 5, -16, 1],
                    [4, 7, 16],
                    [9, "rt_alloc"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_zgn2@17: R1 violation: raw/uninit value live in GC-root slot"
        ]
    ].

%% Negative regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards.
% local
% -spec xav_pol_neg_bsx_fpx_cases() -> list().
xav_pol_neg_bsx_fpx_cases() ->
    Cal = ["xfn_bsxc_h", 0, 0, true, [[0, "xfn_bsxc_h"], [4, 0, 7], [21]]],
    [
        [
            "bsx-neg-clob-bsr-cmovne-rsi",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_n1",
                        0,
                        0,
                        true,
                        [
                            [0, "xfn_bsxc_n1"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_bsxc_h"],
                            [4, 7, 24],
                            [4, 11, 127],
                            [139, 6, 7],
                            [76, "ne", 6, 11],
                            [34, 6, 3],
                            [1, 7, 0],
                            [9, "rt_b_vec_ref"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            ),
            "xfn_bsxc_n1@12: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-clob-bsr-dead-src",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_n2",
                        0,
                        0,
                        true,
                        [
                            [0, "xfn_bsxc_n2"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_bsxc_h"],
                            [4, 11, 127],
                            [139, 6, 2],
                            [76, "e", 6, 11],
                            [34, 6, 3],
                            [1, 7, 0],
                            [9, "rt_b_vec_ref"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            ),
            "xfn_bsxc_n2@11: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-clob-bsr-dead-cmov-src",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_n3",
                        0,
                        0,
                        true,
                        [
                            [0, "xfn_bsxc_n3"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_bsxc_h"],
                            [4, 7, 24],
                            [139, 6, 7],
                            [76, "e", 6, 1],
                            [34, 6, 3],
                            [1, 7, 0],
                            [9, "rt_b_vec_ref"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            ),
            "xfn_bsxc_n3@11: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-clob-bsr-self-src",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_n4",
                        0,
                        0,
                        true,
                        [
                            [0, "xfn_bsxc_n4"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_bsxc_h"],
                            [4, 11, 127],
                            [139, 6, 6],
                            [76, "e", 6, 11],
                            [34, 6, 3],
                            [1, 7, 0],
                            [9, "rt_b_vec_ref"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            ),
            "xfn_bsxc_n4@11: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "fpx-neg-unguarded-f16c",
            nil,
            xav_pol_dump("xfn_fpx_n1", 0, [[0, "xfn_fpx_n1"], [225, 0, 0], [4, 0, 7], [21]]),
            "xfn_fpx_n1@1: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-unguarded-fma3",
            nil,
            xav_pol_dump("xfn_fpx_n2", 0, [[0, "xfn_fpx_n2"], [215, 0, 1, 2], [4, 0, 7], [21]]),
            "xfn_fpx_n2@1: numeric SIMD opcode 215 requires proven rt_has_avx2_fma guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-wrong-flag-fma-for-f16c",
            nil,
            xav_pol_dump(
                "xfn_fpx_n3",
                0,
                [
                    [0, "xfn_fpx_n3"],
                    [16, 1, "rt_has_avx2_fma"],
                    [28, 1, 1],
                    [5, "e", 9201],
                    [225, 0, 0],
                    [0, 9201],
                    [4, 0, 7],
                    [21]
                ]
            ),
            "xfn_fpx_n3@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-wrong-flag-f16c-for-fma",
            nil,
            xav_pol_dump(
                "xfn_fpx_n4",
                0,
                [
                    [0, "xfn_fpx_n4"],
                    [16, 1, "rt_has_f16c"],
                    [28, 1, 1],
                    [5, "e", 9202],
                    [215, 0, 1, 2],
                    [0, 9202],
                    [4, 0, 7],
                    [21]
                ]
            ),
            "xfn_fpx_n4@4: numeric SIMD opcode 215 requires proven rt_has_avx2_fma guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-inverted-branch-f16c",
            nil,
            xav_pol_dump(
                "xfn_fpx_n5",
                0,
                [
                    [0, "xfn_fpx_n5"],
                    [16, 1, "rt_has_f16c"],
                    [28, 1, 1],
                    [5, "ne", 9203],
                    [225, 0, 0],
                    [0, 9203],
                    [4, 0, 7],
                    [21]
                ]
            ),
            "xfn_fpx_n5@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-clobbered-flags-f16c",
            nil,
            xav_pol_dump(
                "xfn_fpx_n6",
                0,
                [
                    [0, "xfn_fpx_n6"],
                    [16, 1, "rt_has_f16c"],
                    [28, 1, 1],
                    [11, 2, 1],
                    [5, "e", 9204],
                    [225, 0, 0],
                    [0, 9204],
                    [4, 0, 7],
                    [21]
                ]
            ),
            "xfn_fpx_n6@5: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-join-bypass-f16c",
            nil,
            xav_pol_dump(
                "xfn_fpx_n7",
                0,
                [
                    [0, "xfn_fpx_n7"],
                    [28, 7, 7],
                    [5, "e", 9205],
                    [16, 1, "rt_has_f16c"],
                    [28, 1, 1],
                    [5, "e", 9206],
                    [0, 9205],
                    [225, 0, 0],
                    [0, 9206],
                    [4, 0, 7],
                    [21]
                ]
            ),
            "xfn_fpx_n7@7: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-unreachable-f16c",
            nil,
            xav_pol_dump(
                "xfn_fpx_n8",
                0,
                [[0, "xfn_fpx_n8"], [4, 0, 7], [21], [0, 9207], [225, 0, 0], [4, 0, 7], [21]]
            ),
            "xfn_fpx_n8@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-unguarded-sse41",
            nil,
            xav_pol_dump("xfn_fpx_n9", 0, [[0, "xfn_fpx_n9"], [262, 0, 1, 9], [4, 0, 7], [21]]),
            "xfn_fpx_n9@1: numeric SIMD opcode 262 requires proven rt_has_sse41 guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-wrong-flag-f16c-for-sse41",
            nil,
            xav_pol_dump(
                "xfn_fpx_n10",
                0,
                [
                    [0, "xfn_fpx_n10"],
                    [16, 1, "rt_has_f16c"],
                    [28, 1, 1],
                    [5, "e", 9208],
                    [262, 0, 1, 9],
                    [0, 9208],
                    [4, 0, 7],
                    [21]
                ]
            ),
            "xfn_fpx_n10@4: numeric SIMD opcode 262 requires proven rt_has_sse41 guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-wrong-flag-sse41-for-f16c",
            nil,
            xav_pol_dump(
                "xfn_fpx_n11",
                0,
                [
                    [0, "xfn_fpx_n11"],
                    [16, 1, "rt_has_sse41"],
                    [28, 1, 1],
                    [5, "e", 9209],
                    [225, 0, 0],
                    [0, 9209],
                    [4, 0, 7],
                    [21]
                ]
            ),
            "xfn_fpx_n11@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        [
            "wrslow-neg-raw-r10-gc-slot",
            true,
            xav_pol_dump(
                "xfn_wrs_n1",
                1,
                [
                    [0, "xfn_wrs_n1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 8],
                    [4, 10, 4096],
                    [9, "rt_x64_wr_slow"],
                    [3, 5, -16, 10],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_wrs_n1@10: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ],
        [
            "wrslow-neg-dead-r11-deref",
            true,
            xav_pol_dump(
                "xfn_wrs_n2",
                0,
                [[0, "xfn_wrs_n2"], [4, 10, 4096], [9, "rt_x64_wr_slow"], [2, 0, 11, 0], [4, 0, 7], [21]]
            ),
            "xfn_wrs_n2@3: memory access through call-clobbered register r11"
        ],
        [
            "wrslow-neg-tc-ptr-in-r10",
            true,
            xav_pol_dump(
                "xfn_wrs_n3",
                0,
                [[0, "xfn_wrs_n3"], [70, 10, 0], [9, "rt_x64_wr_slow"], [4, 0, 7], [21]]
            ),
            "xfn_wrs_n3@2: thread-context pointer passed in r10 to rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-frame-ptr-in-r10",
            true,
            xav_pol_dump(
                "xfn_wrs_n4",
                0,
                [[0, "xfn_wrs_n4"], [1, 10, 4], [9, "rt_x64_wr_slow"], [4, 0, 7], [21]]
            ),
            "xfn_wrs_n4@2: frame pointer passed in r10 to rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-lea-rip",
            true,
            xav_pol_dump("xfn_wrs_n5", 0, [[0, "xfn_wrs_n5"], [15, 0, "rt_x64_wr_slow"], [4, 0, 7], [21]]),
            "xfn_wrs_n5@1: forbidden lea-rip of trap/unwind/non-local label: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-jmp",
            true,
            xav_pol_dump("xfn_wrs_n6", 0, [[0, "xfn_wrs_n6"], [4, 0, 7], [4, 10, 4096], [7, "rt_x64_wr_slow"]]),
            "xfn_wrs_n6@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-jmp-short",
            true,
            xav_pol_dump("xfn_wrs_n7", 0, [[0, "xfn_wrs_n7"], [4, 0, 7], [4, 10, 4096], [8, "rt_x64_wr_slow"]]),
            "xfn_wrs_n7@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-jcc",
            true,
            xav_pol_dump(
                "xfn_wrs_n8",
                0,
                [[0, "xfn_wrs_n8"], [28, 7, 7], [5, "e", "rt_x64_wr_slow"], [4, 0, 7], [21]]
            ),
            "xfn_wrs_n8@2: forbidden conditional branch to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-quad-lbl",
            true,
            xav_pol_dump("xfn_wrs_n9", 0, [[0, "xfn_wrs_n9"], [4, 0, 7], [21], [47, "rt_x64_wr_slow"]]),
            "xfn_wrs_n9@3: quad-label data word names a non-entry code label or forbidden runtime label: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-tail-tc-escape",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_wrs_tc_cal",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_wrs_tc_cal"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [12, 4, 8],
                            [4, 0, 7],
                            [3, 5, -16, 0],
                            [9, "xfn_wrs_tc_lau"],
                            [4, 1, 0],
                            [3, 0, 320, 1],
                            [1, 4, 5],
                            [19, 5],
                            [4, 0, 7],
                            [21]
                        ]
                    ],
                    [
                        "xfn_wrs_tc_lau",
                        0,
                        80,
                        true,
                        [[0, "xfn_wrs_tc_lau"], [70, 0, 0], [4, 10, 4096], [7, "rt_x64_wr_slow"]]
                    ]
                ]
            ),
            "xfn_wrs_tc_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-tail-fp-launder",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_wrs_fp_cal",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_wrs_fp_cal"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [12, 4, 8],
                            [9, "xfn_wrs_fp_lau"],
                            [4, 1, 7],
                            [3, 0, -64, 1],
                            [1, 4, 5],
                            [19, 5],
                            [4, 0, 7],
                            [21]
                        ]
                    ],
                    [
                        "xfn_wrs_fp_lau",
                        0,
                        80,
                        true,
                        [[0, "xfn_wrs_fp_lau"], [1, 0, 4], [4, 10, 4096], [7, "rt_x64_wr_slow"]]
                    ]
                ]
            ),
            "xfn_wrs_fp_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "fpx-neg-unguarded-avx512-vpmullq",
            nil,
            xav_pol_dump("xfn_fpx_n12", 0, [[0, "xfn_fpx_n12"], [264, 0, 1, 2], [4, 0, 7], [21]]),
            "xfn_fpx_n12@1: numeric SIMD opcode 264 requires proven rt_has_avx512vl_dq guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-wrong-flag-avx2-for-avx512-vprolq",
            nil,
            xav_pol_dump(
                "xfn_fpx_n13",
                0,
                [
                    [0, "xfn_fpx_n13"],
                    [16, 1, "rt_has_avx2_fma"],
                    [28, 1, 1],
                    [5, "e", 9210],
                    [265, 0, 1, 31],
                    [0, 9210],
                    [4, 0, 7],
                    [21]
                ]
            ),
            "xfn_fpx_n13@4: numeric SIMD opcode 265 requires proven rt_has_avx512vl_dq guard or byte-grounded CPU feature evidence"
        ]
    ].

%% Positive regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards.
% local
% -spec xav_pol_pos_bsx_fpx_cases() -> list().
xav_pol_pos_bsx_fpx_cases() ->
    Cal = ["xfn_bsxc_hp", 0, 0, true, [[0, "xfn_bsxc_hp"], [4, 0, 7], [21]]],
    [
        [
            "bsx-pos-clob-bsr-cmove-rsi-vec-ref",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_p1",
                        0,
                        0,
                        true,
                        [
                            [0, "xfn_bsxc_p1"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_bsxc_hp"],
                            [4, 7, 24],
                            [4, 11, 127],
                            [139, 6, 7],
                            [76, "e", 6, 11],
                            [34, 6, 3],
                            [1, 7, 0],
                            [9, "rt_b_vec_ref"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            )
        ],
        [
            "bsx-pos-clob-bsf-cmove-rsi-vec-ref",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_p2",
                        0,
                        0,
                        true,
                        [
                            [0, "xfn_bsxc_p2"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_bsxc_hp"],
                            [4, 7, 24],
                            [4, 11, 127],
                            [78, 6, 7],
                            [76, "e", 6, 11],
                            [34, 6, 3],
                            [1, 7, 0],
                            [9, "rt_b_vec_ref"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            )
        ],
        [
            "fpx-pos-f16c-widen-guarded-je",
            nil,
            xav_pol_dump(
                "xfn_fpx_p1",
                0,
                [
                    [0, "xfn_fpx_p1"],
                    [16, 1, "rt_has_f16c"],
                    [28, 1, 1],
                    [5, "e", 9101],
                    [225, 0, 0],
                    [0, 9101],
                    [4, 0, 7],
                    [21]
                ]
            )
        ],
        [
            "fpx-pos-f16c-narrow-guarded-je",
            nil,
            xav_pol_dump(
                "xfn_fpx_p2",
                0,
                [
                    [0, "xfn_fpx_p2"],
                    [16, 1, "rt_has_f16c"],
                    [28, 1, 1],
                    [5, "e", 9102],
                    [226, 0, 0, 0],
                    [0, 9102],
                    [4, 0, 7],
                    [21]
                ]
            )
        ],
        [
            "fpx-pos-fma3-guarded-cmp0-jne",
            nil,
            xav_pol_dump(
                "xfn_fpx_p3",
                0,
                [
                    [0, "xfn_fpx_p3"],
                    [16, 1, "rt_has_avx2_fma"],
                    [10, 1, 0],
                    [5, "ne", 9103],
                    [7, 9104],
                    [0, 9103],
                    [215, 0, 1, 2],
                    [0, 9104],
                    [4, 0, 7],
                    [21]
                ]
            )
        ],
        [
            "fpx-pos-sse41-roundsd-guarded-je",
            nil,
            xav_pol_dump(
                "xfn_fpx_p4",
                0,
                [
                    [0, "xfn_fpx_p4"],
                    [16, 1, "rt_has_sse41"],
                    [28, 1, 1],
                    [5, "e", 9105],
                    [262, 0, 1, 9],
                    [0, 9105],
                    [4, 0, 7],
                    [21]
                ]
            )
        ],
        [
            "wrslow-pos-frameless-preserves-rax",
            true,
            xav_pol_dump(
                "xfn_wrs_p1",
                0,
                [
                    [0, "xfn_wrs_p1"],
                    [1, 0, 7],
                    [4, 10, 4096],
                    [9, "rt_x64_wr_slow"],
                    [28, 10, 10],
                    [5, "e", 9210],
                    [0, 9210],
                    [21]
                ]
            )
        ],
        [
            "wrslow-pos-framed-preserves-gc-tagged",
            true,
            xav_pol_dump(
                "xfn_wrs_p2",
                1,
                [
                    [0, "xfn_wrs_p2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 8],
                    [4, 0, 7],
                    [4, 10, 4096],
                    [9, "rt_x64_wr_slow"],
                    [3, 5, -16, 0],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "fpx-pos-avx512-vpmullq-vprolq-guarded-je",
            nil,
            xav_pol_dump(
                "xfn_fpx_p5",
                0,
                [
                    [0, "xfn_fpx_p5"],
                    [16, 1, "rt_has_avx512vl_dq"],
                    [28, 1, 1],
                    [5, "e", 9106],
                    [264, 0, 1, 2],
                    [265, 0, 0, 31],
                    [0, 9106],
                    [4, 0, 7],
                    [21]
                ]
            )
        ],
        [
            "avx2-pos-cmp-movemask-268-272",
            true,
            xav_pol_dump(
                "xfn_avxc_p1",
                0,
                [
                    [0, "xfn_avxc_p1"],
                    [113, 4, 4, 4],
                    [113, 8, 8, 8],
                    [113, 10, 10, 10],
                    [113, 12, 12, 12],
                    [268, 15, 8, 12],
                    [269, 0, 15, 8],
                    [270, 10, 4, 10, 0],
                    [270, 10, 4, 10, 1],
                    [270, 15, 8, 0, 31],
                    [271, 11, 10],
                    [272, 11, 10],
                    [105],
                    [4, 0, 7],
                    [21]
                ]
            )
        ]
    ].

%% Positive twins: a mir-nhr function compares its saved, fully written r12 in every cmp/test form, a GC function's
%% nursery compares keep the fast path, a trap while rbp still names the caller's frame (after `push rbp`) or after the
%% second prologue's push-i, a prologue path joining an epilogue path at `pop rbp`, and the compiler's trap frame
%% `push rbp; mov rbp, rsp; call trap`, whose return address fills `[rbp-8]` (over a planted word too), still verify.
% local
% -spec xav_pol_pos_s1_nhr_fphdr_cases() -> list().
xav_pol_pos_s1_nhr_fphdr_cases() ->
    ([
    [
        "s1-pos-fphdr-leaf-trap-frame",
        true,
        xav_pol_dump(
            "xfn_s1p34",
            0,
            [
                [0, "xfn_s1p34"],
                [13, 7, 7],
                [5, "ne", 97],
                [1, 0, 7],
                [21],
                [0, 97],
                [18, 5],
                [1, 5, 4],
                [9, "rt_err_not_num"],
                [75]
            ]
        )
    ],
    [
        "s1-pos-fphdr-trap-call-overwrites-planted-word",
        true,
        xav_pol_dump("xfn_s1p35", 0, xav_pol_fphdr_plant_insts("xfn_s1p35", [[9, "rt_err_type"], [75]]))
    ],
    [
        "s1-pos-nhr-cmp-saved-written-r12",
        true,
        xav_pol_dump(
            "xfn_s1p29",
            0,
            [
                [0, "xfn_s1p29"],
                [18, 5],
                [1, 5, 4],
                [20, 1515870752],
                [12, 4, 8],
                [3, 5, -16, 12],
                [1, 12, 7],
                [22, 12, 6],
                [28, 12, 12],
                [10, 12, 5],
                [13, 12, 1],
                [5, "e", 93],
                [4, 0, 7],
                [0, 93],
                [2, 12, 5, -16],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        )
    ],
    [
        "s1-pos-gc-nursery-cmp-r12-r13",
        true,
        xav_pol_dump(
            "xfn_s1p30",
            1,
            [
                [0, "xfn_s1p30"],
                [18, 5],
                [1, 5, 4],
                [20, 1],
                [12, 4, 8],
                [4, 0, 7],
                [3, 5, -16, 0],
                [22, 12, 13],
                [28, 13, 13],
                [10, 13, 0],
                [13, 12, 7],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        )
    ],
    [
        "s1-pos-fphdr-trap-after-push-rbp",
        true,
        xav_pol_dump(
            "xfn_s1p31",
            0,
            [
                [0, "xfn_s1p31"],
                [18, 5],
                [13, 7, 7],
                [5, "ne", "rt_err_type"],
                [1, 5, 4],
                [20, 0],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        )
    ],
    [
        "s1-pos-fphdr-trap-after-reframe-push-i",
        true,
        xav_pol_dump(
            "xfn_s1p32",
            0,
            [
                [0, "xfn_s1p32"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [1, 4, 5],
                [1, 5, 4],
                [20, 0],
                [13, 7, 7],
                [5, "ne", "rt_err_type"],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        )
    ],
    [
        "s1-pos-fphdr-epilogue-join-pop-rbp",
        true,
        xav_pol_dump(
            "xfn_s1p33",
            0,
            [
                [0, "xfn_s1p33"],
                [18, 5],
                [13, 7, 7],
                [5, "ne", 96],
                [1, 5, 4],
                [20, 0],
                [4, 0, 7],
                [1, 4, 5],
                [0, 96],
                [19, 5],
                [4, 0, 7],
                [21]
            ]
        )
    ],
    [
        "l1-pos-x64-r12-batch-headroom",
        true,
        xav_pol_dump(
            "xfn_l1p1",
            0,
            [
                [0, "xfn_l1p1"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 8],
                [14, 11, 12, 48],
                [22, 11, 13],
                [5, "a", 9530],
                [1, 0, 12],
                [11, 12, 16],
                [0, 9531],
                [1, 0, 12],
                [11, 12, 32],
                [4, 0, 7],
                [1, 4, 5],
                [19, 5],
                [21],
                [0, 9530],
                [4, 7, 48],
                [9, "rt_alloc"],
                [14, 12, 0, 16],
                [7, 9531]
            ]
        )
    ],
    [
        "s1-pos-r387-compact-entry-sguard",
        nil,
        xav_pol_dump(
            "xfn_r387p1",
            0,
            [
                [0, "xfn_r387p1"],
                [70, 11, 504],
                [22, 4, 11],
                [5, "be", "rt_sb_stack_err"],
                [18, 14],
                [18, 15],
                [18, 12],
                [18, 13],
                [4, 12, 16],
                [4, 13, 8],
                [1, 0, 12],
                [19, 13],
                [19, 12],
                [19, 15],
                [19, 14],
                [21]
            ]
        )
    ],
    [
        "s1-pos-r387-framed-calls-compact-entry-sguard",
        nil,
        xav_pol_fns_dump(
            [
                [
                    "xfn_r387p2_top",
                    0,
                    80,
                    true,
                    [
                        [0, "xfn_r387p2_top"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1515870755],
                        [12, 4, 24],
                        [3, 5, -16, 12],
                        [3, 5, -24, 13],
                        [4, 12, 16],
                        [9, "xfn_r387p2_leaf"],
                        [2, 12, 5, -16],
                        [2, 13, 5, -24],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                [
                    "xfn_r387p2_leaf",
                    0,
                    80,
                    true,
                    [
                        [0, "xfn_r387p2_leaf"],
                        [70, 11, 504],
                        [22, 4, 11],
                        [5, "be", "rt_sb_stack_err"],
                        [18, 12],
                        [4, 12, 16],
                        [1, 0, 12],
                        [19, 12],
                        [21]
                    ]
                ]
            ]
        )
    ]
] ++ (xav_pol_pos_bsx_fpx_cases() ++ (xav_pol_pos_t2_wrs_zgrd_cases() ++ (xav_t2_pos_r1074_loop_phi_cases() ++ (xav_pol_pos_bsx_nz_prespill_cases() ++ (xav_pol_pos_fx_flag_slot_cases() ++ xav_pol_pos_fxret_adr_cases())))))).

%% Positive regressions for raw-mv `rt_x64_wr_slow`/`rax-only`/`cca-set`/`setcc+movzx` seeding, `rt_x64_wr_slow`
%% `aux.fx` preservation, and `xav-zero-guard-shape` (`and-rr` + pure XMM `pxor` + full x86-64 `setcc` cc-negation).
% local
% -spec xav_pol_pos_t2_wrs_zgrd_cases() -> list().
xav_pol_pos_t2_wrs_zgrd_cases() ->
    [
        [
            "t2-pos-x64-raw-mv-wr-slow-gc-slot",
            nil,
            [
                'xa-air-mir-dump-v2',
                "m4b",
                nil,
                [
                    'air-module',
                    "m",
                    [
                        func,
                        "f_wrs_mv",
                        [[x, val], [y, val]],
                        '->',
                        [val, val, val],
                        [attrs, [conv, 'raw-mv']],
                        [block, entry, nil, [ret, x, y, x]]
                    ],
                    [
                        func,
                        "caller",
                        [[a, val], [b, val]],
                        '->',
                        [val],
                        [
                            block,
                            entry,
                            nil,
                            [
                                '=',
                                [[r0, val], [r1, val], [r2, val]],
                                [call, [sym, f_wrs_mv], a, b],
                                [attr, abi, [['raw-mv'], [params, val, val], [rets, val, val, val]]]
                            ],
                            [ret, r2]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_f_wrs_mv",
                        0,
                        0,
                        0,
                        [
                            [0, "xfn_f_wrs_mv"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [1, 0, 7],
                            [1, 10, 7],
                            [9, "rt_x64_wr_slow"],
                            [28, 10, 10],
                            [140, "e", 1],
                            [141, 1],
                            [34, 1, 3],
                            [1, 2, 6],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "f_wrs_mv"],
                            [
                                'tier2-v1',
                                [sig, [params, val, val], [rets, val, val, val], ['raw-mv']],
                                [layout, [0, val, gpr, 0], [1, val, gpr, 1]],
                                0,
                                0,
                                ['entry-copy', 0, 0],
                                [calls]
                            ]
                        ]
                    ],
                    [
                        "xfn_caller",
                        3,
                        48,
                        0,
                        [
                            [0, "xfn_caller"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 3],
                            [20, 7],
                            [20, 7],
                            [20, 7],
                            [9, "xfn_f_wrs_mv"],
                            [3, 5, -16, 0],
                            [3, 5, -24, 2],
                            [3, 5, -32, 1],
                            [4, 7, 16],
                            [9, "rt_alloc"],
                            [2, 0, 5, -32],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "caller"],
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
            ]
        ],
        [
            "t2-pos-x64-raw-mv-rax-only-and-cca",
            nil,
            [
                'xa-air-mir-dump-v2',
                "m4b",
                nil,
                [
                    'air-module',
                    "m",
                    [
                        func,
                        "f_rt_mv",
                        [[x, val], [y, val]],
                        '->',
                        [val, val],
                        [attrs, [conv, 'raw-mv']],
                        [block, entry, nil, [ret, x, y]]
                    ],
                    [
                        func,
                        "caller",
                        [[a, val], [b, val]],
                        '->',
                        [val],
                        [
                            block,
                            entry,
                            nil,
                            [
                                '=',
                                [[r0, val], [r1, val]],
                                [call, [sym, f_rt_mv], a, b],
                                [attr, abi, [['raw-mv'], [params, val, val], [rets, val, val]]]
                            ],
                            [ret, r1]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_f_rt_mv",
                        0,
                        0,
                        0,
                        [
                            [0, "xfn_f_rt_mv"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [1, 8, 6],
                            [9, "rt_b_vec_len"],
                            [9, "rt_cmp"],
                            [1, 2, 8],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "f_rt_mv"],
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
                        "xfn_caller",
                        1,
                        32,
                        0,
                        [
                            [0, "xfn_caller"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [20, 7],
                            [9, "xfn_f_rt_mv"],
                            [3, 5, -16, 2],
                            [4, 7, 16],
                            [9, "rt_alloc"],
                            [2, 0, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "caller"],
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
            ]
        ],
        [
            "wrs-pos-preserves-aux-fx",
            nil,
            xav_pol_dump(
                "xfn_wrsp1",
                1,
                [
                    [0, "xfn_wrsp1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [4, 8, 16],
                    [1, 10, 7],
                    [9, "rt_x64_wr_slow"],
                    [4, 1, 3],
                    [37, 8, 1],
                    [3, 5, -16, 8],
                    [4, 7, 16],
                    [9, "rt_alloc"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "zgrd-pos-and-rr-pxor-je",
            nil,
            xav_pol_dump(
                "xfn_zgp1",
                1,
                [
                    [0, "xfn_zgp1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [4, 2, 1],
                    [4, 1, 3],
                    [26, 2, 1],
                    [168, 2, 2],
                    [5, "e", 9601],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21],
                    [0, 9601],
                    [3, 5, -16, 2],
                    [4, 7, 16],
                    [9, "rt_alloc"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "zgrd-pos-setg-movzx-jle",
            nil,
            xav_pol_dump(
                "xfn_zgp2",
                1,
                [
                    [0, "xfn_zgp2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [1, 1, 7],
                    [28, 1, 1],
                    [140, "g", 1],
                    [141, 1],
                    [5, "le", 9602],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21],
                    [0, 9602],
                    [3, 5, -16, 1],
                    [4, 7, 16],
                    [9, "rt_alloc"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "fx-pos-and7-gap-intervening-op",
            nil,
            xav_pol_dump(
                "xfn_zgp3",
                2,
                [
                    [0, "xfn_zgp3"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 2],
                    [18, 3],
                    [20, 7],
                    [12, 4, 32],
                    [2, 6, 7, 0],
                    [1, 0, 6],
                    [31, 0, 7],
                    [4, 1, 8],
                    [28, 0, 0],
                    [5, "ne", 9603],
                    [14, 2, 6, -8],
                    [3, 5, -24, 2],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [0, 9603],
                    [4, 0, 7],
                    [2, 3, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ]
    ].

%% Positive regressions for pre-spill closure-guard alias preservation across GS/ALU/running-GC ops, NHR `bsf+cmove`
%% full-def on `r13`, must-nonzero `bsf`/`bsr` guards (`sar`/`xor` + `je`), and zero-polarity tag-7 fixnum implications.
% local
% -spec xav_pol_pos_bsx_nz_prespill_cases() -> list().
xav_pol_pos_bsx_nz_prespill_cases() ->
    Cal = ["xfn_bnzp_h", 0, 0, true, [[0, "xfn_bnzp_h"], [4, 0, 7], [21]]],
    [
        [
            "clo-pos-prespill-gs-imul-gcd",
            nil,
            xav_pol_dump(
                "xfn_bnp1",
                2,
                [
                    [0, "xfn_bnp1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [12, 4, 16],
                    [3, 5, -16, 7],
                    [150, 200, 0],
                    [37, 11, 6],
                    [142, 5, -8, 1],
                    [142, 5, -24, 7],
                    [14, 11, 7, -4],
                    [13, 11, 7],
                    [5, "ne", 9701],
                    [1, 7, 6],
                    [2, 10, 5, -16],
                    [2, 11, 10, 4],
                    [59, 11],
                    [0, 9701],
                    [142, 5, -16, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ],
        [
            "nhr-pos-r13-bsf-cmove",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnp2",
                        0,
                        112,
                        nil,
                        [
                            [0, "xfn_bnp2"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 11, 64],
                            [78, 13, 7],
                            [76, "e", 13, 11],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            )
        ],
        [
            "bsx-pos-nz-sar-je-bsf",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnp3",
                        0,
                        0,
                        true,
                        [
                            [0, "xfn_bnp3"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_bnzp_h"],
                            [36, 0, 3],
                            [5, "e", 9703],
                            [78, 11, 0],
                            [34, 11, 3],
                            [1, 6, 11],
                            [4, 7, 7],
                            [9, "rt_b_vec_ref"],
                            [0, 9703],
                            [4, 0, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            )
        ],
        [
            "bsx-pos-nz-xor-je-crossblk-bsr",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnp4",
                        1,
                        0,
                        true,
                        [
                            [0, "xfn_bnp4"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [9, "xfn_bnzp_h"],
                            [27, 0, 3],
                            [5, "e", 9704],
                            [10, 3, 0],
                            [5, "e", 9704],
                            [139, 11, 0],
                            [33, 11, 63],
                            [34, 11, 3],
                            [1, 6, 11],
                            [1, 7, 3],
                            [9, "rt_b_vec_ref"],
                            [0, 9704],
                            [4, 0, 7],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            )
        ],
        [
            "impl-pos-tag7-zero-polarity-and-zmask-union",
            nil,
            xav_pol_dump(
                "xfn_bnp5",
                2,
                [
                    [0, "xfn_bnp5"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 2],
                    [20, 7],
                    [20, 7],
                    [1, 10, 7],
                    [31, 10, 7],
                    [5, "e", 9705],
                    [10, 10, 6],
                    [5, "ne", 9706],
                    [0, 9705],
                    [28, 10, 10],
                    [5, "ne", 9706],
                    [24, 10, 7],
                    [3, 5, -16, 10],
                    [4, 8, 3],
                    [37, 8, 7],
                    [3, 5, -24, 8],
                    [4, 7, 16],
                    [9, "rt_alloc"],
                    [0, 9706],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ]
    ].

%% Negative regressions for `op 142` pre-spill overwrites, NHR `bsf` leaks, invalid nonzero guards, and tag-7 polarity/clobbers.
% local
% -spec xav_pol_neg_bsx_nz_prespill_cases() -> list().
xav_pol_neg_bsx_nz_prespill_cases() ->
    Cal = ["xfn_bnzn_h", 0, 0, true, [[0, "xfn_bnzn_h"], [4, 0, 7], [21]]],
    [
        [
            "clo-neg-prespill-imm142-overwrite",
            nil,
            xav_pol_dump(
                "xfn_bnn1",
                1,
                [
                    [0, "xfn_bnn1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [3, 5, -16, 7],
                    [142, 5, -16, 7],
                    [14, 11, 7, -4],
                    [13, 11, 7],
                    [5, "ne", 9711],
                    [1, 7, 6],
                    [2, 10, 5, -16],
                    [2, 11, 10, 4],
                    [59, 11],
                    [0, 9711],
                    [142, 5, -16, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_bnn1@13: unverified call-r target r11"
        ],
        [
            "clo-neg-prespill-imm142-misaligned",
            nil,
            xav_pol_dump(
                "xfn_bnn2",
                1,
                [
                    [0, "xfn_bnn2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [12, 4, 16],
                    [3, 5, -16, 7],
                    [142, 5, -28, 0],
                    [14, 11, 7, -4],
                    [13, 11, 7],
                    [5, "ne", 9712],
                    [1, 7, 6],
                    [2, 10, 5, -16],
                    [2, 11, 10, 4],
                    [59, 11],
                    [0, 9712],
                    [142, 5, -16, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_bnn2@14: unverified call-r target r11"
        ],
        [
            "nhr-neg-r13-bsf-lone-read",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn3",
                        0,
                        112,
                        nil,
                        [
                            [0, "xfn_bnn3"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [78, 13, 7],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "xfn_bnn3@11: R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        [
            "nhr-neg-r13-bsf-cmovne",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn4",
                        0,
                        112,
                        nil,
                        [
                            [0, "xfn_bnn4"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 11, 64],
                            [78, 13, 7],
                            [76, "ne", 13, 11],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "xfn_bnn4@12: R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        [
            "nhr-neg-r13-bsf-self-src",
            true,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn5",
                        0,
                        112,
                        nil,
                        [
                            [0, "xfn_bnn5"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1515870755],
                            [12, 4, 24],
                            [3, 5, -16, 12],
                            [3, 5, -24, 13],
                            [4, 11, 64],
                            [78, 13, 13],
                            [76, "e", 13, 11],
                            [1, 0, 13],
                            [2, 12, 5, -16],
                            [2, 13, 5, -24],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "xfn_bnn5@11: R4 violation: read of unsaved/uninitialized heap reg r13"
        ],
        [
            "bsx-neg-nz-sar0-je-bsf",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn6",
                        0,
                        0,
                        true,
                        [
                            [0, "xfn_bnn6"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_bnzn_h"],
                            [36, 0, 0],
                            [5, "e", 9716],
                            [78, 11, 0],
                            [34, 11, 3],
                            [1, 6, 11],
                            [4, 7, 7],
                            [9, "rt_b_vec_ref"],
                            [0, 9716],
                            [4, 0, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            ),
            "xfn_bnn6@12: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-nz-cmp-nonzero-je-bsf",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn7",
                        0,
                        0,
                        true,
                        [
                            [0, "xfn_bnn7"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [9, "xfn_bnzn_h"],
                            [10, 0, 8],
                            [5, "e", 9717],
                            [78, 11, 0],
                            [34, 11, 3],
                            [1, 6, 11],
                            [4, 7, 7],
                            [9, "rt_b_vec_ref"],
                            [0, 9717],
                            [4, 0, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            ),
            "xfn_bnn7@12: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-nz-join-drops-bsf",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn8",
                        1,
                        0,
                        true,
                        [
                            [0, "xfn_bnn8"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [9, "xfn_bnzn_h"],
                            [10, 3, 0],
                            [5, "e", 9718],
                            [28, 0, 0],
                            [5, "e", 9719],
                            [0, 9718],
                            [78, 11, 0],
                            [34, 11, 3],
                            [1, 6, 11],
                            [1, 7, 3],
                            [9, "rt_b_vec_ref"],
                            [0, 9719],
                            [4, 0, 7],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            ),
            "xfn_bnn8@15: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-nz-clobbered-between-bsf",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn9",
                        1,
                        0,
                        true,
                        [
                            [0, "xfn_bnn9"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [9, "xfn_bnzn_h"],
                            [27, 0, 3],
                            [5, "e", 9720],
                            [1, 0, 3],
                            [78, 11, 0],
                            [34, 11, 3],
                            [1, 6, 11],
                            [1, 7, 3],
                            [9, "rt_b_vec_ref"],
                            [0, 9720],
                            [4, 0, 7],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    Cal
                ]
            ),
            "xfn_bnn9@13: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "impl-neg-tag7-wrong-branch-jne",
            nil,
            xav_pol_dump(
                "xfn_bnn10",
                1,
                [
                    [0, "xfn_bnn10"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [1, 10, 7],
                    [31, 10, 7],
                    [5, "e", 9720],
                    [10, 10, 6],
                    [5, "ne", 9722],
                    [0, 9720],
                    [28, 10, 10],
                    [5, "ne", 9721],
                    [0, 9722],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21],
                    [0, 9721],
                    [4, 8, 3],
                    [37, 8, 7],
                    [3, 5, -16, 8],
                    [4, 7, 16],
                    [9, "rt_alloc"],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_bnn10@23: R1 violation: raw/uninit value live in GC-root slot at call rt_alloc"
        ],
        [
            "impl-neg-tag7-witness-clobbered",
            nil,
            xav_pol_dump(
                "xfn_bnn11",
                1,
                [
                    [0, "xfn_bnn11"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [20, 7],
                    [1, 10, 7],
                    [31, 10, 7],
                    [5, "e", 9723],
                    [10, 10, 6],
                    [5, "ne", 9724],
                    [0, 9723],
                    [1, 7, 6],
                    [28, 10, 10],
                    [5, "ne", 9724],
                    [4, 8, 3],
                    [37, 8, 7],
                    [3, 5, -16, 8],
                    [4, 7, 16],
                    [9, "rt_alloc"],
                    [0, 9724],
                    [4, 0, 7],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_bnn11@18: R1 violation: raw/uninit value live in GC-root slot at call rt_alloc"
        ],
        [
            "avx2-neg-vcmppd-imm32",
            true,
            xav_pol_dump("xfn_avxc_n1", 0, [[0, "xfn_avxc_n1"], [270, 0, 1, 2, 32], [4, 0, 7], [21]]),
            "xfn_avxc_n1@1: invalid vcmppd operand in op 270"
        ],
        [
            "avx2-neg-vcmppd-arity4",
            true,
            xav_pol_dump("xfn_avxc_n2", 0, [[0, "xfn_avxc_n2"], [270, 0, 1, 2], [4, 0, 7], [21]]),
            "xfn_avxc_n2@1: invalid vcmppd operand in op 270"
        ],
        [
            "avx2-neg-vpcmpgtb-badreg",
            true,
            xav_pol_dump("xfn_avxc_n3", 0, [[0, "xfn_avxc_n3"], [268, 16, 1, 2], [4, 0, 7], [21]]),
            "xfn_avxc_n3@1: invalid VEX yyy operand in op 268"
        ],
        [
            "avx2-neg-vmovmskpd-raw-root",
            true,
            xav_pol_dump(
                "xfn_avxc_n4",
                1,
                [
                    [0, "xfn_avxc_n4"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1],
                    [12, 4, 8],
                    [142, 5, -16, 7],
                    [113, 1, 1, 1],
                    [272, 0, 1],
                    [3, 5, -16, 0],
                    [9, "rt_b_cons"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_avxc_n4@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ],
        [
            "avx2-neg-vmovmskps-r203-retaddr",
            true,
            xav_pol_dump(
                "xfn_avxc_n5",
                2,
                [
                    [0, "xfn_avxc_n5"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 2],
                    [18, 3],
                    [20, 7],
                    [12, 4, 16],
                    [2, 0, 5, 8],
                    [79, 0, 0],
                    [271, 1, 0],
                    [34, 1, 3],
                    [1, 3, 1],
                    [9, "rt_b_cons"],
                    [2, 3, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "xfn_avxc_n5@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ]
    ].

%% Build an x86-64 Tier-2 `-v2` dump for loop-carried unique-call `(phi call:C#0 param:grad)` + per-phi heap-clean
%% epoch `pc:*`: `mode` is `'ok` (clean loop), `'no-upd` (backedge omits `mov rdi, rax`), `'hwrite` (heap store before
%% `l.load`), or `'two-calls` (two distinct call sites to callee in the loop).
% local
% -spec xav_t2_r1074_loop_phi_dump(atom()) -> list().
xav_t2_r1074_loop_phi_dump(Mode) ->
    F15 = [f64, f64, f64, f64, f64, f64, f64, f64, f64, f64, f64, f64, f64, f64, f64],
    Cparams = al_cons(val, (F15 ++ [f64])),
    Cabi = [['raw-f64-v2'], al_cons(params, Cparams), [rets, val]],
    Clayout = [
        [0, val, gpr, 0],
        [1, f64, fp, xmm0],
        [2, f64, fp, xmm1],
        [3, f64, fp, xmm2],
        [4, f64, fp, xmm3],
        [5, f64, fp, xmm4],
        [6, f64, fp, xmm5],
        [7, f64, fp, xmm6],
        [8, f64, fp, xmm7],
        [9, f64, fp, xmm8],
        [10, f64, fp, xmm9],
        [11, f64, fp, xmm10],
        [12, f64, fp, xmm11],
        [13, f64, fp, xmm12],
        [14, f64, fp, xmm13],
        [15, f64, fp, xmm14],
        [16, f64, tier2, 0]
    ],
    AirCal = [
        func,
        "f_lp",
        [
            [g, val],
            [a0, f64],
            [a1, f64],
            [a2, f64],
            [a3, f64],
            [a4, f64],
            [a5, f64],
            [a6, f64],
            [a7, f64],
            [a8, f64],
            [a9, f64],
            [a10, f64],
            [a11, f64],
            [a12, f64],
            [a13, f64],
            [a14, f64],
            [s0, f64]
        ],
        '->',
        [val],
        [attrs, [conv, 'raw-f64-v2']],
        [block, entry, nil, [ret, g]]
    ],
    AirLoop = case (Mode =:= hwrite) of
        true -> [
            block,
            body,
            [[bp, val]],
            ['l.store', [type, f64], bp, [i, 59], x],
            ['=', [lv, f64], ['l.load', [type, f64], bp, [i, 59]]],
            [
                '=',
                [r, val],
                [call, [sym, f_lp], bp, x, x, x, x, x, x, x, x, x, x, x, x, x, x, x, lv],
                [attr, abi, Cabi]
            ],
            [jump, body, r]
        ];
        false -> case (Mode =:= 'two-calls') of
            true -> [
                block,
                body,
                [[bp, val]],
                ['=', [lv, f64], ['l.load', [type, f64], bp, [i, 59]]],
                [
                    '=',
                    [r0, val],
                    [call, [sym, f_lp], bp, x, x, x, x, x, x, x, x, x, x, x, x, x, x, x, lv],
                    [attr, abi, Cabi]
                ],
                [
                    '=',
                    [r, val],
                    [call, [sym, f_lp], r0, x, x, x, x, x, x, x, x, x, x, x, x, x, x, x, lv],
                    [attr, abi, Cabi]
                ],
                [jump, body, r]
            ];
            false -> [
                block,
                body,
                [[bp, val]],
                ['=', [lv, f64], ['l.load', [type, f64], bp, [i, 59]]],
                [
                    '=',
                    [r, val],
                    [call, [sym, f_lp], bp, x, x, x, x, x, x, x, x, x, x, x, x, x, x, x, lv],
                    [attr, abi, Cabi]
                ],
                [jump, body, r]
            ]
        end
    end,
    MirCal = [
        "xfn_f_lp",
        0,
        16,
        0,
        [
            [0, "xfn_f_lp"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 8],
            [95, 0, 5, 16],
            [1, 0, 7],
            [1, 4, 5],
            [19, 5],
            [21]
        ],
        nil,
        [
            ev,
            1,
            ['air-fn', "f_lp"],
            [
                'tier2-v1',
                [sig, al_cons(params, Cparams), [rets, val], ['raw-f64-v2']],
                al_cons(layout, Clayout),
                1,
                0,
                ['entry-copy', 5, 6, [0, "s0", 5, 0]],
                [calls]
            ]
        ]
    ],
    MirBody = case (Mode =:= 'no-upd') of
        true -> [
            [0, "xfn_lp_drv"],
            [18, 5],
            [1, 5, 4],
            [20, 1],
            [18, 3],
            [12, 4, 16],
            [1, 3, 7],
            [0, 9801],
            [95, 1, 7, 59],
            [96, 4, 0, 1],
            [9, "xfn_f_lp"],
            [1, 7, 3],
            [7, 9801]
        ];
        false -> case (Mode =:= hwrite) of
            true -> [
                [0, "xfn_lp_drv"],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 24],
                [0, 9801],
                [96, 7, 59, 0],
                [95, 1, 7, 59],
                [96, 4, 0, 1],
                [9, "xfn_f_lp"],
                [1, 7, 0],
                [7, 9801]
            ];
            false -> case (Mode =:= 'two-calls') of
                true -> [
                    [0, "xfn_lp_drv"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 24],
                    [0, 9801],
                    [95, 1, 7, 59],
                    [96, 4, 0, 1],
                    [9, "xfn_f_lp"],
                    [1, 7, 0],
                    [96, 4, 0, 1],
                    [9, "xfn_f_lp"],
                    [1, 7, 0],
                    [7, 9801]
                ];
                false -> [
                    [0, "xfn_lp_drv"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 24],
                    [0, 9801],
                    [95, 1, 7, 59],
                    [96, 4, 0, 1],
                    [9, "xfn_f_lp"],
                    [1, 7, 0],
                    [7, 9801]
                ]
            end
        end
    end,
    T2Calls = case (Mode =:= 'no-upd') of
        true -> [[10, "xfn_f_lp", 1, [0, "lv", 9]]];
        false -> case (Mode =:= hwrite) of
            true -> [[9, "xfn_f_lp", 1, [0, "lv", 8]]];
            false -> case (Mode =:= 'two-calls') of
                true -> [[8, "xfn_f_lp", 1, [0, "lv", 7]], [11, "xfn_f_lp", 1, [0, "lv", 10]]];
                false -> [[8, "xfn_f_lp", 1, [0, "lv", 7]]]
            end
        end
    end,
    [
        'xa-air-mir-dump-v2',
        "m4b",
        nil,
        [
            'air-module',
            "m",
            AirCal,
            [
                func,
                "lp_drv",
                [[grad, val], [x, f64]],
                '->',
                [val],
                [attrs],
                [block, entry, [[grad, val], [x, f64]], [jump, body, grad]],
                AirLoop
            ]
        ],
        [
            MirCal,
            [
                "xfn_lp_drv",
                case (Mode =:= 'no-upd') of
                    true -> 1;
                    false -> 0
                end,
                32,
                0,
                MirBody,
                nil,
                [
                    ev,
                    1,
                    ['air-fn', "lp_drv"],
                    [
                        'tier2-v1',
                        [sig, [params, val, f64], [rets, val], legacy],
                        [layout, [0, val, gpr, 0], [1, f64, fp, xmm0]],
                        0,
                        16,
                        ['entry-copy', 0, 0],
                        al_cons(calls, T2Calls)
                    ]
                ]
            ]
        ]
    ].

%% Positive x86-64 Tier-2 loop-carried unique-call `(phi ...)` + `pc:*` fixture (R1074).
% local
% -spec xav_t2_pos_r1074_loop_phi_cases() -> list().
xav_t2_pos_r1074_loop_phi_cases() ->
    [["t2-pos-r1074-loop-phi-uniq-call", nil, xav_t2_r1074_loop_phi_dump(ok)]].

%% Negative x86-64 Tier-2 loop-carried `(phi ...)` fixtures (R1074): missing backedge update, heap write before load,
%% and two calls to the same callee in one loop.
% local
% -spec xav_t2_neg_r1074_loop_phi_cases() -> list().
xav_t2_neg_r1074_loop_phi_cases() ->
    [
        [
            "t2-neg-r1074-loop-phi-missing-backedge",
            nil,
            xav_t2_r1074_loop_phi_dump('no-upd'),
            "Tier-2 out slot 0 stores token 'inst:8', expected '(load (phi call:f_lp#0 param:grad) 59)' for 'lv'"
        ],
        [
            "t2-neg-r1074-loop-phi-heap-write-before-load",
            nil,
            xav_t2_r1074_loop_phi_dump(hwrite),
            "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
        ],
        [
            "t2-neg-r1074-loop-phi-two-calls-in-loop",
            nil,
            xav_t2_r1074_loop_phi_dump('two-calls'),
            "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
        ]
    ].

%% Positive regression for `xav-fx-flag-slot-edge`: `mov rax, [rbp-56]; test al, 7; sete al; movzx rax, al;
%% [nil-init other slots]; test rax, rax; je fail` refines `[rbp-56]` (initially `'nfx`) as a proven fixnum on fallthrough.
% local
% -spec xav_pol_pos_fx_flag_slot_cases() -> list().
xav_pol_pos_fx_flag_slot_cases() ->
    [
        [
            "fx-flag-slot-pos-intervening-nil-store",
            nil,
            xav_pol_dump(
                "xfn_ffsp1",
                2,
                [
                    [0, "xfn_ffsp1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 2],
                    [18, 3],
                    [20, 7],
                    [12, 4, 64],
                    [142, 5, -56, 7],
                    [2, 0, 5, -56],
                    [13, 0, 7],
                    [140, "e", 0],
                    [141, 0],
                    [142, 5, -48, 7],
                    [28, 0, 0],
                    [5, "e", 9730],
                    [2, 1, 5, -56],
                    [14, 2, 1, 8],
                    [3, 5, -24, 2],
                    [9, "rt_b_cons"],
                    [0, 9730],
                    [4, 0, 7],
                    [2, 3, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ]
    ].

%% Adversarial negative regressions for `xav-fx-flag-slot-edge`: intervening overwrite of the tested slot,
%% wrong `setne`+`je` polarity, and clobber of the materialized flag register must all reject with R1 violation.
% local
% -spec xav_pol_neg_fx_flag_slot_cases() -> list().
xav_pol_neg_fx_flag_slot_cases() ->
    [
        [
            "fx-flag-slot-neg-intervening-overwrite",
            nil,
            xav_pol_dump(
                "xfn_ffsn1",
                2,
                [
                    [0, "xfn_ffsn1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 2],
                    [18, 3],
                    [20, 7],
                    [12, 4, 64],
                    [4, 6, 7],
                    [3, 5, -56, 7],
                    [2, 0, 5, -56],
                    [13, 0, 7],
                    [140, "e", 0],
                    [141, 0],
                    [3, 5, -56, 6],
                    [28, 0, 0],
                    [5, "e", 9731],
                    [2, 1, 5, -56],
                    [14, 2, 1, 8],
                    [3, 5, -24, 2],
                    [9, "rt_b_cons"],
                    [0, 9731],
                    [4, 0, 7],
                    [2, 3, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "R1 violation"
        ],
        [
            "fx-flag-slot-neg-wrong-polarity",
            nil,
            xav_pol_dump(
                "xfn_ffsn2",
                2,
                [
                    [0, "xfn_ffsn2"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 2],
                    [18, 3],
                    [20, 7],
                    [12, 4, 64],
                    [142, 5, -56, 7],
                    [2, 0, 5, -56],
                    [13, 0, 7],
                    [140, "ne", 0],
                    [141, 0],
                    [142, 5, -48, 7],
                    [28, 0, 0],
                    [5, "e", 9732],
                    [2, 1, 5, -56],
                    [14, 2, 1, 8],
                    [3, 5, -24, 2],
                    [9, "rt_b_cons"],
                    [0, 9732],
                    [4, 0, 7],
                    [2, 3, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "R1 violation"
        ],
        [
            "fx-flag-slot-neg-flag-clobbered",
            nil,
            xav_pol_dump(
                "xfn_ffsn3",
                2,
                [
                    [0, "xfn_ffsn3"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 2],
                    [18, 3],
                    [20, 7],
                    [12, 4, 64],
                    [142, 5, -56, 7],
                    [2, 0, 5, -56],
                    [13, 0, 7],
                    [140, "e", 0],
                    [141, 0],
                    [4, 0, 1],
                    [28, 0, 0],
                    [5, "e", 9733],
                    [2, 1, 5, -56],
                    [14, 2, 1, 8],
                    [3, 5, -24, 2],
                    [9, "rt_b_cons"],
                    [0, 9733],
                    [4, 0, 7],
                    [2, 3, 5, -16],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            "R1 violation"
        ]
    ].

%% Positive controls for `xav-fxret-step-noncall` (`op 56/57/61/27` fixnum preservation) and R2-03 SIMD lane extraction
%% (`movdqu` + unaligned high-lane `mov` + `shl 32; sar 32` clearing `cd.adr` on clean raw SIMD spill slots).
% local
% -spec xav_pol_pos_fxret_adr_cases() -> list().
xav_pol_pos_fxret_adr_cases() ->
    [
        [
            "fxret-pos-op56-src-fixnum-and-neg-shl",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_fxrp1_cal",
                        0,
                        32,
                        true,
                        [[0, "xfn_fxrp1_cal"], [4, 7, 16], [56, 0, 7], [61, 0], [57, 0], [21]]
                    ],
                    [
                        "xfn_fxrp1_drv",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_fxrp1_drv"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [12, 4, 64],
                            [9, "xfn_fxrp1_cal"],
                            [4, 11, 1],
                            [26, 0, 11],
                            [1, 3, 0],
                            [4, 7, 0],
                            [4, 6, 0],
                            [9, "rt_b_cons"],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            )
        ],
        [
            "r203-pos-simd-lane-shl-clears-adr",
            nil,
            xav_pol_dump(
                "xfn_simdl1",
                0,
                [
                    [0, "xfn_simdl1"],
                    [18, 5],
                    [1, 5, 4],
                    [20, 0],
                    [12, 4, 40],
                    [168, 0, 0],
                    [98, 5, -40, 0],
                    [2, 11, 5, -28],
                    [34, 11, 32],
                    [36, 11, 32],
                    [28, 11, 11],
                    [34, 11, 3],
                    [1, 0, 11],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            )
        ]
    ].

%% Adversarial negative regressions sealing `xav-fxret` soundness bypasses (`jne`/`je` self-fallthrough spoof,
%% inverted `op 56` `mov-rr32` operand) and interprocedural R2-03 address-provenance leaks across `ret` and `call`.
% local
% -spec xav_pol_neg_fxret_adr_cases() -> list().
xav_pol_neg_fxret_adr_cases() ->
    [
        [
            "fxret-neg-self-fallthrough-jne-spoof",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_fxrn1_cal",
                        0,
                        32,
                        true,
                        [[0, "xfn_fxrn1_cal"], [1, 0, 7], [13, 0, 7], [5, "ne", 1], [0, 1], [21]]
                    ],
                    [
                        "xfn_fxrn1_drv",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_fxrn1_drv"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [12, 4, 64],
                            [4, 7, 7],
                            [9, "xfn_fxrn1_cal"],
                            [4, 11, 1],
                            [26, 0, 11],
                            [1, 3, 0],
                            [4, 7, 0],
                            [4, 6, 0],
                            [9, "rt_b_cons"],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "R1 violation: raw unboxed value in callee-saved GC root reg"
        ],
        [
            "fxret-neg-self-fallthrough-je-spoof",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_fxrn2_cal",
                        0,
                        32,
                        true,
                        [[0, "xfn_fxrn2_cal"], [1, 0, 7], [13, 0, 7], [5, "e", 1], [0, 1], [21]]
                    ],
                    [
                        "xfn_fxrn2_drv",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_fxrn2_drv"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [12, 4, 64],
                            [4, 7, 7],
                            [9, "xfn_fxrn2_cal"],
                            [4, 11, 1],
                            [26, 0, 11],
                            [1, 3, 0],
                            [4, 7, 0],
                            [4, 6, 0],
                            [9, "rt_b_cons"],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "R1 violation: raw unboxed value in callee-saved GC root reg"
        ],
        [
            "fxret-neg-op56-movrr32-nonfix-src",
            nil,
            xav_pol_fns_dump(
                [
                    ["xfn_fxrn3_cal", 0, 32, true, [[0, "xfn_fxrn3_cal"], [4, 0, 0], [56, 0, 7], [21]]],
                    [
                        "xfn_fxrn3_drv",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_fxrn3_drv"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [12, 4, 64],
                            [4, 7, 7],
                            [9, "xfn_fxrn3_cal"],
                            [4, 11, 1],
                            [26, 0, 11],
                            [1, 3, 0],
                            [4, 7, 0],
                            [4, 6, 0],
                            [9, "rt_b_cons"],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "R1 violation: raw unboxed value in callee-saved GC root reg"
        ],
        [
            "r203-neg-ret-leaks-r12-alloc-ptr",
            nil,
            xav_pol_dump("xfn_adrn1", 0, [[0, "xfn_adrn1"], [1, 0, 12], [21]]),
            "xfn_adrn1@2: address-derived or raw allocation pointer in rax passed to <return>"
        ],
        [
            "r203-neg-ret-leaks-masked-retaddr",
            nil,
            xav_pol_dump(
                "xfn_adrn2",
                0,
                [[0, "xfn_adrn2"], [18, 5], [1, 5, 4], [20, 0], [2, 0, 5, 8], [31, 0, -8], [1, 4, 5], [19, 5], [21]]
            ),
            "xfn_adrn2@8: address-derived or raw allocation pointer in rax passed to <return>"
        ],
        [
            "r203-neg-ret-leaks-untag-hdr-ptr",
            nil,
            xav_pol_dump("xfn_adrn3", 0, [[0, "xfn_adrn3"], [14, 0, 7, -5], [21]]),
            "xfn_adrn3@2: address-derived or raw allocation pointer in rax passed to <return>"
        ],
        [
            "r203-neg-call-passes-r12-to-user-fn",
            nil,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_adrn4_sink",
                        1,
                        80,
                        true,
                        [
                            [0, "xfn_adrn4_sink"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [12, 4, 64],
                            [1, 3, 7],
                            [4, 7, 0],
                            [4, 6, 0],
                            [9, "rt_b_cons"],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_adrn4_drv",
                        0,
                        80,
                        true,
                        [
                            [0, "xfn_adrn4_drv"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [1, 7, 12],
                            [9, "xfn_adrn4_sink"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ),
            "xfn_adrn4_drv@6: address-derived or raw allocation pointer in rdi passed to xfn_adrn4_sink"
        ]
    ].

%% Alien semantics helpers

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

