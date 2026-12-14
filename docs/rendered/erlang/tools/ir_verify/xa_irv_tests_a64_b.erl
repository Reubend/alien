% [Alien pure view (erlang) | 53 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xav_run_fs_irv_tests/2, xav_run_a64_selftest/4]).

%% Negative W7-4 fixtures (W6-A open R3): the sandbox fuel word [x28 + 328] takes only the compiler fuel tick (the
%% current fuel minus a positive immediate, stored right after its subs-i and right before its b.lt trap), so guest
%% code can neither reset nor raise its own budget nor run it past zero into a signed wraparound.
% local
% -spec xav_a64_neg_w7_fuel_cases() -> list().
xav_a64_neg_w7_fuel_cases() ->
    [
        [
            "a64-neg-w7-fuel-const-reset",
            nil,
            xav_a64_dump("xfn_w7a1", [[lbl, "xfn_w7a1"], [movz, 16, 1000, 0], ['str-x', 16, 28, 328], [ret]]),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-increment",
            nil,
            xav_a64_dump(
                "xfn_w7a2",
                [[lbl, "xfn_w7a2"], ['ldr-x', 16, 28, 328], ['add-i', 16, 16, 1000], ['str-x', 16, 28, 328], [ret]]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-noop-store",
            nil,
            xav_a64_dump("xfn_w7a3", [[lbl, "xfn_w7a3"], ['ldr-x', 16, 28, 328], ['str-x', 16, 28, 328], [ret]]),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-fp-store",
            nil,
            xav_a64_dump("xfn_w7a4", [[lbl, "xfn_w7a4"], ['str-d', 0, 28, 328], [ret]]),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-two-copies",
            nil,
            xav_a64_dump(
                "xfn_w7a5",
                [
                    [lbl, "xfn_w7a5"],
                    ['ldr-x', 16, 28, 328],
                    ['ldr-x', 17, 28, 328],
                    ['subs-i', 16, 16, 100],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    ['subs-i', 17, 17, 1],
                    ['str-x', 17, 28, 328],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    [ret]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-tc-alias-store",
            nil,
            xav_a64_dump(
                "xfn_w7a6",
                [[lbl, "xfn_w7a6"], ['add-i', 1, 28, 328], [movz, 16, 1000, 0], ['str-x', 16, 1, 0], [ret]]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-sub-zero",
            nil,
            xav_a64_dump(
                "xfn_w7a7",
                [[lbl, "xfn_w7a7"], ['ldr-x', 16, 28, 328], ['subs-i', 16, 16, 0], ['str-x', 16, 28, 328], [ret]]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-stale-across-bl",
            nil,
            xav_a64_dump(
                "xfn_w7a8",
                [
                    [lbl, "xfn_w7a8"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['sub-i', 31, 31, 32],
                    ['stur-x', 19, 29, -16],
                    ['ldr-x', 19, 28, 328],
                    ['subs-i', 19, 19, 1],
                    [bl, "rt_b_cons"],
                    ['str-x', 19, 28, 328],
                    ['ldur-x', 19, 29, -16],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-pair-store",
            nil,
            xav_a64_dump("xfn_w7a9", [[lbl, "xfn_w7a9"], ['stp-off', 0, 1, 28, 41], [ret]]),
            "forbidden write to private TC slot [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-merge-forged",
            nil,
            xav_a64_dump(
                "xfn_w7a10",
                [
                    [lbl, "xfn_w7a10"],
                    ['ldr-x', 16, 28, 328],
                    [cbz, 0, ".Lw7f"],
                    [movz, 16, 9, 0],
                    [lbl, ".Lw7f"],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    [ret]
                ]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-sub-reg",
            nil,
            xav_a64_dump(
                "xfn_w7a11",
                [[lbl, "xfn_w7a11"], ['ldr-x', 16, 28, 328], ['sub-r', 16, 16, 1], ['str-x', 16, 28, 328], [ret]]
            ),
            "sandbox fuel [x28 + 328]"
        ],
        [
            "a64-neg-w7-fuel-fd-loop-wrap",
            nil,
            xav_a64_dump(
                "xfn_w7a12",
                [
                    [lbl, "xfn_w7a12"],
                    ['ldr-x', 16, 28, 328],
                    [lbl, ".Lw7l"],
                    ['subs-i', 16, 16, 4095],
                    [cbnz, 0, ".Lw7l"],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    [ret]
                ]
            ),
            "sandbox fuel [x28 + 328] written"
        ],
        [
            "a64-neg-w7-fuel-store-no-trap",
            nil,
            xav_a64_dump(
                "xfn_w7a13",
                [
                    [lbl, "xfn_w7a13"],
                    ['ldr-x', 16, 28, 328],
                    ['subs-i', 16, 16, 4095],
                    ['str-x', 16, 28, 328],
                    [ret]
                ]
            ),
            "not directly followed by the b.lt"
        ],
        [
            "a64-neg-w7-fuel-trap-bogus-label",
            nil,
            xav_a64_dump(
                "xfn_w7a14",
                [
                    [lbl, "xfn_w7a14"],
                    ['ldr-x', 16, 28, 328],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", ".Lw7n"],
                    [ret],
                    [lbl, ".Lw7n"],
                    [ret]
                ]
            ),
            "not directly followed by the b.lt"
        ],
        [
            "a64-neg-w7-fuel-sub-not-adjacent",
            nil,
            xav_a64_dump(
                "xfn_w7a15",
                [
                    [lbl, "xfn_w7a15"],
                    ['ldr-x', 16, 28, 328],
                    ['subs-i', 16, 16, 1],
                    [movz, 0, 0, 0],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    [ret]
                ]
            ),
            "not directly after the subs-i"
        ],
        [
            "a64-neg-w7-fuel-sub-no-flags",
            nil,
            xav_a64_dump(
                "xfn_w7a16",
                [
                    [lbl, "xfn_w7a16"],
                    ['ldr-x', 16, 28, 328],
                    ['sub-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    [ret]
                ]
            ),
            "sandbox fuel [x28 + 328] written"
        ],
        [
            "a64-neg-w7-fuel-trap-not-lt",
            nil,
            xav_a64_dump(
                "xfn_w7a17",
                [
                    [lbl, "xfn_w7a17"],
                    ['ldr-x', 16, 28, 328],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "le", "rt_sandbox_fuel_err"],
                    [ret]
                ]
            ),
            "not directly followed by the b.lt"
        ]
    ].

%% Negative W7-4 fixtures (closure environments, the AArch64 X8 port): a function that reads x9 on entry (its closure
%% environment, an inter-procedural summary) is never entered by a direct, conditional or rt_tail_guard transfer with a
%% forged x9 (since W9-3 such a transfer is refused unless it is the reader's own, keeping its entry x9).
% local
% -spec xav_a64_neg_w7_env_cases() -> list().
xav_a64_neg_w7_env_cases() ->
    [
        [
            "a64-neg-w7-env-direct-tail",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_w7e20", 0, 32, true, [[lbl, "xfn_w7e20"], [movz, 9, 4096, 0], [b, "xfn_lam_w7e20"]]],
                    [
                        "xfn_lam_w7e20",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_lam_w7e20"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldur-x', 0, 9, 36],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [blr, 16],
                            [lbl, ".Lx"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-direct-call",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w7e21",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w7e21"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['add-i', 9, 0, 64],
                            [bl, "xfn_lam_w7e21"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_lam_w7e21",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_lam_w7e21"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldur-x', 0, 9, 36],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [blr, 16],
                            [lbl, ".Lx"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-cond-tail",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w7e22",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_w7e22"], [movz, 9, 4096, 0], [cbz, 0, "xfn_lam_w7e22"], [ret]]
                    ],
                    [
                        "xfn_lam_w7e22",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_lam_w7e22"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldur-x', 0, 9, 36],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [blr, 16],
                            [lbl, ".Lx"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-tailguard-entry",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w7e23",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w7e23"],
                            [movz, 9, 4096, 0],
                            ['adr-lbl', 10, "xfn_lam_w7e23"],
                            [movz, 11, 1, 0],
                            [b, "rt_tail_guard"]
                        ]
                    ],
                    [
                        "xfn_lam_w7e23",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_lam_w7e23"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldur-x', 0, 9, 36],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [blr, 16],
                            [lbl, ".Lx"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "rt_tail_guard target x10"
        ],
        [
            "a64-neg-w7-env-forward",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_w7e24", 0, 32, true, [[lbl, "xfn_w7e24"], [movz, 9, 4096, 0], [b, "xfn_w7e24f"]]],
                    ["xfn_w7e24f", 0, 32, true, [[lbl, "xfn_w7e24f"], [b, "xfn_lam_w7e24"]]],
                    [
                        "xfn_lam_w7e24",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_lam_w7e24"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldur-x', 0, 9, 36],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [blr, 16],
                            [lbl, ".Lx"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-spill-reload-read",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_w7e25", 0, 32, true, [[lbl, "xfn_w7e25"], [movz, 9, 4096, 0], [b, "xfn_lam_w7e25"]]],
                    [
                        "xfn_lam_w7e25",
                        0,
                        48,
                        true,
                        [
                            [lbl, "xfn_lam_w7e25"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stur-x', 9, 29, -16],
                            ['ldur-x', 9, 29, -16],
                            ['ldur-x', 0, 9, 36],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-spill-w-read",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_w7e26", 0, 32, true, [[lbl, "xfn_w7e26"], [movz, 9, 4096, 0], [b, "xfn_lam_w7e26"]]],
                    [
                        "xfn_lam_w7e26",
                        0,
                        48,
                        true,
                        [
                            [lbl, "xfn_lam_w7e26"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stur-x', 9, 29, -16],
                            ['ldur-w', 0, 29, -16],
                            ['ldur-x', 9, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-spill-alias-read",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_w7e27", 0, 32, true, [[lbl, "xfn_w7e27"], [movz, 9, 4096, 0], [b, "xfn_lam_w7e27"]]],
                    [
                        "xfn_lam_w7e27",
                        0,
                        48,
                        true,
                        [
                            [lbl, "xfn_lam_w7e27"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['sub-i', 1, 29, 16],
                            ['stur-x', 9, 29, -16],
                            ['ldr-x', 0, 1, 0],
                            ['ldur-x', 9, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-w7-env-spill-tailguard",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_w7e28", 0, 32, true, [[lbl, "xfn_w7e28"], [movz, 9, 4096, 0], [b, "xfn_w7e28_fwd"]]],
                    [
                        "xfn_w7e28_fwd",
                        0,
                        48,
                        true,
                        [
                            [lbl, "xfn_w7e28_fwd"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['adr-lbl', 10, "xfn_lam_w7e28"],
                            ['stur-x', 9, 29, -16],
                            ['ldur-x', 9, 29, -16],
                            [movz, 11, 1, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [b, "rt_tail_guard"]
                        ]
                    ],
                    ["xfn_lam_w7e28", 0, 32, true, [[lbl, "xfn_lam_w7e28"], ['ldur-x', 0, 9, 36], [ret]]]
                ]
            ],
            "reads x9 as its closure environment"
        ]
    ].

%% Positive W7-4 fixtures: the compiler fuel tick at an entry, at a loop header, through a copy and through an exact
%% TC pointer copy, and closure bodies re-entering themselves with their unmodified entry x9 (Tier A and Tier B).
% local
% -spec xav_a64_w7_fuel_pos_cases() -> list().
xav_a64_w7_fuel_pos_cases() ->
    [
        [
            "a64-pos-w7-fuel-entry-tick",
            true,
            xav_a64_dump(
                "xfn_w7ap1",
                [
                    [lbl, "xfn_w7ap1"],
                    ['ldr-x', 16, 28, 328],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w7-fuel-loop-tick",
            true,
            xav_a64_dump(
                "xfn_w7ap2",
                [
                    [lbl, "xfn_w7ap2"],
                    [movz, 0, 0, 0],
                    [lbl, ".Lw7h"],
                    ['ldr-x', 16, 28, 328],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    ['add-i', 0, 0, 8],
                    ['cmp-i', 0, 80],
                    [bcond, "lt", ".Lw7h"],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w7-fuel-copy-tick",
            true,
            xav_a64_dump(
                "xfn_w7ap3",
                [
                    [lbl, "xfn_w7ap3"],
                    ['ldr-x', 16, 28, 328],
                    ['mov-rr', 17, 16],
                    ['subs-i', 17, 17, 4],
                    ['str-x', 17, 28, 328],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w7-fuel-tc-alias-tick",
            true,
            xav_a64_dump(
                "xfn_w7ap4",
                [
                    [lbl, "xfn_w7ap4"],
                    ['add-i', 1, 28, 320],
                    ['ldr-x', 16, 1, 8],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 1, 8],
                    [bcond, "lt", "rt_sandbox_fuel_err"],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w7-env-self-tail",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_lam_w7ap5",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_lam_w7ap5"],
                            ['ldur-x', 0, 9, 36],
                            [cbz, 0, ".Lq"],
                            [b, "xfn_lam_w7ap5"],
                            [lbl, ".Lq"],
                            [ret]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-w9-env-self-call",
            true,
            xav_a64_w87_call(
                "xfn_w7ap6",
                [
                    ['adr-lbl', 0, "xfn_lam_w7ap6"],
                    [movz, 1, 8, 0],
                    [movz, 2, 1, 0],
                    [movz, 3, 7, 0],
                    [bl, "rt_alloc_clo"]
                ],
                [
                    [
                        "xfn_lam_w7ap6",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_lam_w7ap6"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldur-x', 0, 9, 36],
                            [cbz, 0, ".Lq"],
                            [bl, "xfn_lam_w7ap6"],
                            [lbl, ".Lq"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            )
        ],
        [
            "a64-pos-w7-env-spill-slowpath",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_w7ap7", 0, 32, true, [[lbl, "xfn_w7ap7"], [movz, 9, 4096, 0], [b, "xfn_w7ap7_callee"]]],
                    [
                        "xfn_w7ap7_callee",
                        0,
                        48,
                        true,
                        [
                            [lbl, "xfn_w7ap7_callee"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stur-x', 9, 29, -16],
                            [movz, 0, 24, 0],
                            [bl, "rt_alloc"],
                            ['ldur-x', 9, 29, -16],
                            [movz, 0, 0, 0],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Negative W8-1 fixtures: a blr / br / rt_tail_guard closure transfer passes the very closure its code word came from
%% as the environment x9 (two guarded closures, a swapped or stale environment), a root entrypoint never reads x9, and
%% a cold fuel trap stub only calls or branches to rt_sandbox_fuel_err.
% local
% -spec xav_a64_neg_w8_cases() -> list().
xav_a64_neg_w8_cases() ->
    [
        [
            "a64-neg-w8-mixed-blr",
            nil,
            xav_a64_dump(
                "xfn_w8a1",
                [
                    [lbl, "xfn_w8a1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['ldur-x', 16, 0, 4],
                    ['mov-rr', 9, 1],
                    [blr, 16],
                    [lbl, ".Lx"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-mixed-br",
            nil,
            xav_a64_dump(
                "xfn_w8a2",
                [
                    [lbl, "xfn_w8a2"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['ldur-x', 16, 0, 4],
                    ['mov-rr', 9, 1],
                    [br, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-mixed-tailguard",
            nil,
            xav_a64_dump(
                "xfn_w8a3",
                [
                    [lbl, "xfn_w8a3"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['ldur-x', 10, 0, 4],
                    ['mov-rr', 9, 1],
                    [movz, 11, 1, 0],
                    [b, "rt_tail_guard"],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "rt_tail_guard through x10 with the code word of a guarded closure other than the closure environment x9"
        ],
        [
            "a64-neg-w8-env-swap-after-load",
            nil,
            xav_a64_dump(
                "xfn_w8a4",
                [
                    [lbl, "xfn_w8a4"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 9, 4],
                    ['mov-rr', 9, 1],
                    [br, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-stale-env-copy",
            nil,
            xav_a64_dump(
                "xfn_w8a5",
                [
                    [lbl, "xfn_w8a5"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['mov-rr', 2, 9],
                    ['mov-rr', 9, 1],
                    ['ldur-x', 16, 2, 4],
                    [br, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-root-reads-x9",
            nil,
            xav_a64_dump("xfn_w8a6", [[lbl, "xfn_w8a6"], ['ldur-x', 0, 9, 36], [ret]]),
            "root entrypoint reads x9 as its closure environment"
        ],
        [
            "a64-neg-w8-root-forward",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_w8a7", 0, 32, true, [[lbl, "xfn_w8a7"], [b, "xfn_lam_w8a7"]]],
                    ["xfn_lam_w8a7", 0, 32, true, [[lbl, "xfn_lam_w8a7"], ['ldur-x', 0, 9, 36], [ret]]]
                ]
            ],
            "xfn_w8a7@1: function xfn_lam_w8a7 reads x9 as its closure environment but is entered directly"
        ],
        [
            "a64-neg-w8-root-top-init",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn___air_top_init", 0, 32, true, [[lbl, "xfn___air_top_init"], ['ldur-x', 0, 9, 36], [ret]]],
                    [
                        "xfn_w8a8",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w8a8"],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            [b, "xfn___air_top_init"],
                            [lbl, ".Lx"],
                            [ret]
                        ]
                    ]
                ]
            ],
            "root entrypoint reads x9 as its closure environment"
        ],
        [
            "a64-neg-w8-fuel-stub-branch-back",
            nil,
            xav_a64_dump(
                "xfn_w8a9",
                [
                    [lbl, "xfn_w8a9"],
                    [movz, 0, 0, 0],
                    [lbl, ".Lw8h"],
                    ['ldr-x', 16, 28, 328],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", ".Lsbf_w8"],
                    ['add-i', 0, 0, 8],
                    ['cmp-i', 0, 80],
                    [bcond, "lt", ".Lw8h"],
                    [ret],
                    [lbl, ".Lsbf_w8"],
                    [b, ".Lw8h"]
                ]
            ),
            "not directly followed by the b.lt"
        ],
        [
            "a64-neg-w8-fuel-stub-cond-back",
            nil,
            xav_a64_dump(
                "xfn_w8a10",
                [
                    [lbl, "xfn_w8a10"],
                    [movz, 0, 0, 0],
                    [lbl, ".Lw8h"],
                    ['ldr-x', 16, 28, 328],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", ".Lsbf_w8"],
                    ['add-i', 0, 0, 8],
                    ['cmp-i', 0, 80],
                    [bcond, "lt", ".Lw8h"],
                    [ret],
                    [lbl, ".Lsbf_w8"],
                    [cbz, 0, ".Lw8h"],
                    [bl, "rt_sandbox_fuel_err"],
                    [brk, 0]
                ]
            ),
            "not directly followed by the b.lt"
        ]
    ].

%% Negative W8-1 review R2 fixtures: a closure body that branches back to its entry with a forged x9, environment
%% readers without a verified producer (a dead lambda stub, a reader-only cycle), csel or a CFG join putting another
%% guarded closure in x9, and a cold fuel trap stub behind two labels.
% local
% -spec xav_a64_neg_w8r2_cases() -> list().
xav_a64_neg_w8r2_cases() ->
    [
        [
            "a64-neg-w8-self-branch-env",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w8a11",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w8a11"],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [br, 16],
                            [lbl, ".Lx"],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_w8a11f",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w8a11f"],
                            ['ldur-x', 0, 9, 36],
                            [cbz, 0, ".Lq"],
                            [movz, 9, 4096, 0],
                            [b, "xfn_w8a11f"],
                            [lbl, ".Lq"],
                            [ret]
                        ]
                    ]
                ]
            ],
            "branch back to the entry of a function that reads x9"
        ],
        [
            "a64-neg-w8-dead-lambda-stub",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_w8a12", 0, 32, true, [[lbl, "xfn_w8a12"], ['ldur-x', 0, 9, 36], [ret]]],
                    ["xfn_lam_w8a12", 0, 32, true, [[lbl, "xfn_lam_w8a12"], [b, "xfn_w8a12"]]]
                ]
            ],
            "root entrypoint reads x9 as its closure environment"
        ],
        [
            "a64-neg-w8-mutual-recursion",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w8a13a",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_w8a13a"], ['ldur-x', 0, 9, 36], ['adr-lbl', 1, "xfn_w8a13b"], [ret]]
                    ],
                    [
                        "xfn_w8a13b",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_w8a13b"], ['ldur-x', 0, 9, 36], ['adr-lbl', 1, "xfn_w8a13a"], [ret]]
                    ]
                ]
            ],
            "root entrypoint reads x9 as its closure environment"
        ],
        [
            "a64-neg-w8-csel-env",
            nil,
            xav_a64_dump(
                "xfn_w8a14",
                [
                    [lbl, "xfn_w8a14"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 9, 4],
                    ['cmp-i', 2, 0],
                    [csel, 9, 0, 1, "eq"],
                    [br, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "closure environment"
        ],
        [
            "a64-neg-w8-merge-env",
            nil,
            xav_a64_dump(
                "xfn_w8a15",
                [
                    [lbl, "xfn_w8a15"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    [cbz, 2, ".La"],
                    ['mov-rr', 9, 0],
                    [b, ".Lb"],
                    [lbl, ".La"],
                    ['mov-rr', 9, 1],
                    [lbl, ".Lb"],
                    ['ldur-x', 16, 0, 4],
                    [br, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "mixed closure code word and environment"
        ],
        [
            "a64-neg-w8-fuel-stub-label-chain",
            nil,
            xav_a64_dump(
                "xfn_w8a16",
                [
                    [lbl, "xfn_w8a16"],
                    [movz, 0, 0, 0],
                    [lbl, ".Lw8h"],
                    ['ldr-x', 16, 28, 328],
                    ['subs-i', 16, 16, 1],
                    ['str-x', 16, 28, 328],
                    [bcond, "lt", ".Lsbf_w8"],
                    ['add-i', 0, 0, 8],
                    ['cmp-i', 0, 80],
                    [bcond, "lt", ".Lw8h"],
                    [ret],
                    [lbl, ".Lsbf_w8"],
                    [lbl, ".Lsbf2_w8"],
                    [b, ".Lw8h"]
                ]
            ),
            "not directly followed by the b.lt"
        ]
    ].

%% Positive W8-1 fixtures: closure transfers whose environment x9 is the closure the code word came from (copied
%% before the load, loaded through x9 itself, one of two guarded closures, through rt_tail_guard), and a dead closure
%% body that reads x9 (no root entrypoint).
% local
% -spec xav_a64_w8_pos_cases() -> list().
xav_a64_w8_pos_cases() ->
    [
        [
            "a64-pos-w8-copy-then-load",
            true,
            xav_a64_dump(
                "xfn_w8ap1",
                [
                    [lbl, "xfn_w8ap1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 1],
                    ['ldur-x', 16, 1, 4],
                    [blr, 16],
                    [lbl, ".Lx"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w8-load-via-x9",
            true,
            xav_a64_dump(
                "xfn_w8ap2",
                [
                    [lbl, "xfn_w8ap2"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 9, 4],
                    [br, 16],
                    [lbl, ".Lx"],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w8-tailguard-env",
            true,
            xav_a64_dump(
                "xfn_w8ap3",
                [
                    [lbl, "xfn_w8ap3"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 1],
                    ['ldur-x', 10, 1, 4],
                    [movz, 11, 1, 0],
                    [b, "rt_tail_guard"],
                    [lbl, ".Lx"],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w8-dead-lambda-reader",
            true,
            xav_a64_dump("xfn_lam_w8ap4", [[lbl, "xfn_lam_w8ap4"], ['ldur-x', 0, 9, 36], [ret]])
        ]
    ].

%% Build a W8-7 AArch64 fixture: function `fname` running `pre` (which leaves a closure in x0), then the guarded closure
%% call through x0's code word with x0 as the environment x9, plus the extra function entries `more`.
% local
% -spec xav_a64_w87_call(string(), list(), list()) -> list().
xav_a64_w87_call(Fname, Pre, More) ->
    [
        'xa-air-a64-mir-dump',
        "a64-test",
        nil,
        nil,
        al_cons([
            Fname,
            0,
            32,
            true,
            ([[lbl, Fname], ['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31]] ++ (Pre ++ [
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
        ], More)
    ].

%% A one-instruction-body AArch64 closure body `fname` reading its first captured slot `[x9 + 36]`.
% local
% -spec xav_a64_w87_reader(string()) -> list().
xav_a64_w87_reader(Fname) ->
    [Fname, 0, 32, true, [[lbl, Fname], ['ldur-x', 0, 9, 36], [ret]]].

%% Negative W8-7 fixtures: a static closure record (40 bytes, no captured slot) never reaches a closure body that reads
%% its captured values from x9 (its own code word, rt_call_clo, another function, a direct, rt_tail_guard or back-edge
%% transfer, a frame spill), and a same-unit record (or, in Tier B, any record) names a function of the dump.
% local
% -spec xav_a64_neg_w87_cases() -> list().
xav_a64_neg_w87_cases() ->
    [
        [
            "a64-neg-w87-sclo-codeword-call",
            nil,
            xav_a64_w87_call(
                "xfn_w87a1",
                [['adr-lbl-add', 0, "xclo_lam_t_8751", 4]],
                [xav_a64_w87_reader("xfn_lam_8751")]
            ),
            "xfn_w87a1: static closure record xclo_lam_t_8751 materialized for xfn_lam_8751, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-callclo",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w87a2",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w87a2"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xclo_lam_f4_8752", 4],
                            [movz, 1, 0, 0],
                            [bl, "rt_call_clo"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    xav_a64_w87_reader("xfn_lam_8752")
                ]
            ],
            "xfn_w87a2: static closure record xclo_lam_f4_8752 materialized for xfn_lam_8752, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-pass-value",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w87a3",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_w87a3"], ['adr-lbl-add', 0, "xclo_lam_t_8753", 4], [b, "xfn_w87a3b"]]
                    ],
                    al_nth(0, al_nth(4, xav_a64_w87_call("xfn_w87a3b", nil, nil))),
                    xav_a64_w87_reader("xfn_lam_8753")
                ]
            ],
            "xfn_w87a3: static closure record xclo_lam_t_8753 materialized for xfn_lam_8753, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-direct-env",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w87a4",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w87a4"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xclo_w87a4", 4],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            [bl, "xfn_lam_8754"],
                            [lbl, ".Lx"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    xav_a64_w87_reader("xfn_lam_8754")
                ]
            ],
            "xfn_w87a4@8: function xfn_lam_8754 reads x9 as its closure environment but is entered with a static closure record in x9"
        ],
        [
            "a64-neg-w87-sclo-tailguard-entry",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w87a5",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w87a5"],
                            ['adr-lbl-add', 0, "xclo_w87a5", 4],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            ['adr-lbl', 10, "xfn_lam_8755"],
                            [movz, 11, 1, 0],
                            [b, "rt_tail_guard"],
                            [lbl, ".Lx"],
                            [ret]
                        ]
                    ],
                    xav_a64_w87_reader("xfn_lam_8755")
                ]
            ],
            "xfn_w87a5@8: rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w87-sclo-back-edge",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    al_nth(0, al_nth(4, xav_a64_w87_call("xfn_w87a6", nil, nil))),
                    [
                        "xfn_w87a6p",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w87a6p"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Ly"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 0, 4],
                            [blr, 16],
                            [lbl, ".Ly"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_lam_8756",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_lam_8756"],
                            ['ldur-x', 0, 9, 36],
                            [cbz, 0, ".Lq"],
                            ['adr-lbl-add', 9, "xclo_w87a6", 4],
                            ['and-bm', 17, 9, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lq"],
                            [b, "xfn_lam_8756"],
                            [lbl, ".Lq"],
                            [ret]
                        ]
                    ]
                ]
            ],
            "xfn_lam_8756@7: branch back to the entry of a function that reads x9 as its closure environment with an x9 that is not a guarded closure (or is a static closure record)"
        ],
        [
            "a64-neg-w87-sclo-spill-env",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w87a7",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w87a7"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['adr-lbl-add', 0, "xclo_w87a7", 4],
                            ['stur-x', 0, 29, -16],
                            ['ldur-x', 9, 29, -16],
                            ['and-bm', 17, 9, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            [bl, "xfn_lam_8757"],
                            [lbl, ".Lx"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    xav_a64_w87_reader("xfn_lam_8757")
                ]
            ],
            "xfn_w87a7@10: function xfn_lam_8757 reads x9 as its closure environment but is entered with a static closure record in x9"
        ],
        [
            "a64-neg-w87-sclo-undefined",
            nil,
            xav_a64_w87_call("xfn_w87a8", [['adr-lbl-add', 0, "xclo_lam_t_8758", 4]], nil),
            "xfn_w87a8: static closure record xclo_lam_t_8758 of a function this dump does not define"
        ],
        [
            "a64-neg-w87-sclo-objpfx-lambda",
            nil,
            xav_a64_dump(
                "xfn_w87a9",
                [[lbl, "xfn_w87a9"], ['adr-lbl-add', 0, "o5a1_xclo_lam_f2_8759", 4], [ret]]
            ),
            "xfn_w87a9: static closure record o5a1_xclo_lam_f2_8759 of a function this dump does not define"
        ],
        [
            "a64-neg-w87-sclo-toplevel-reader",
            nil,
            xav_a64_w87_call(
                "xfn_w87a10",
                [['adr-lbl-add', 0, "xclo_w87a10r", 4]],
                [
                    xav_a64_w87_reader("xfn_w87a10r"),
                    [
                        "xfn_w87a10p",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w87a10p"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Ly"],
                            ['mov-rr', 9, 0],
                            [bl, "xfn_w87a10r"],
                            [lbl, ".Ly"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ),
            "xfn_w87a10: static closure record xclo_w87a10r materialized for xfn_w87a10r, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-forwarding-reader",
            nil,
            xav_a64_w87_call(
                "xfn_w87a11",
                [['adr-lbl-add', 0, "xclo_lam_t_8760", 4]],
                [
                    ["xfn_lam_8760", 0, 32, true, [[lbl, "xfn_lam_8760"], [b, "xfn_lam_8761"]]],
                    xav_a64_w87_reader("xfn_lam_8761")
                ]
            ),
            "xfn_w87a11: static closure record xclo_lam_t_8760 materialized for xfn_lam_8760, which reads x9"
        ],
        [
            "a64-neg-w87-sclo-cross-unit-tier-b",
            true,
            xav_a64_dump("xfn_w87a12", [[lbl, "xfn_w87a12"], ['adr-lbl-add', 0, "xclo:w87ext", 4], [ret]]),
            "xfn_w87a12: static closure record xclo:w87ext of a function this dump does not define"
        ],
        [
            "a64-neg-r85-ext-xfn-colon-reader",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn:r85g1", 0, 32, true, [[lbl, "xfn:r85g1"], ['adr-lbl', 11, "xfn:r85e1"], [ret]]],
                    xav_a64_w87_reader("xfn:r85e1")
                ]
            ],
            "xfn:r85e1: externally callable entry reads x9 as its closure environment on entry; another unit can enter it without a verified environment"
        ],
        [
            "a64-neg-r85-ext-objpfx-reader",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["o5a1_xfn_r85g2", 0, 32, true, [[lbl, "o5a1_xfn_r85g2"], ['adr-lbl', 11, "o5a1_xfn_r85e2"], [ret]]],
                    xav_a64_w87_reader("o5a1_xfn_r85e2")
                ]
            ],
            "o5a1_xfn_r85e2: externally callable entry reads x9 as its closure environment on entry; another unit can enter it without a verified environment"
        ],
        [
            "a64-neg-r85-ext-alien-reader",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_r85g3",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_r85g3"],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            [b, "alien_r85e3"],
                            [lbl, ".Lx"],
                            [ret]
                        ]
                    ],
                    xav_a64_w87_reader("alien_r85e3")
                ]
            ],
            "forbidden AArch64 MIR function label outside the user code namespaces: alien_r85e3"
        ],
        [
            "a64-neg-r85-cross-unit-xfn-colon-tier-b",
            true,
            xav_a64_dump("xfn_r85a4", [[lbl, "xfn_r85a4"], ['adr-lbl', 0, "xfn:r85ext"], [ret]]),
            "xfn_r85a4@1: forbidden cross-unit code address under --strict-unpriv: xfn:r85ext"
        ]
    ].

%% Negative R85b fixtures (HIGH-1, MED-1, LOW-1): caller-side cross-unit non-exported targets (`b`/`adr-lbl`/
%% `rt_tail_guard`), AArch64 function-label namespace checks, non-canonical `<pfx>xclo_lam_*` unit-private records,
%% and `adr-ldr-x` namespace-aware rejections.
% local
% -spec xav_a64_neg_r85b_cases() -> list().
xav_a64_neg_r85b_cases() ->
    [
        [
            "a64-neg-r85b-b-plain-evil",
            nil,
            xav_a64_dump("xfn_r85b1", [[lbl, "xfn_r85b1"], [movz, 9, 42, 0], [b, "evil"]]),
            "xfn_r85b1@2: forbidden cross-unit call/jump to non-exported label: evil"
        ],
        [
            "a64-neg-r85b-b-pfxlam",
            nil,
            xav_a64_dump("xfn_r85b2", [[lbl, "xfn_r85b2"], [movz, 9, 42, 0], [b, "o5a1_xfn_lam_0"]]),
            "xfn_r85b2@2: forbidden cross-unit call/jump to non-exported label: o5a1_xfn_lam_0"
        ],
        [
            "a64-neg-r85b-b-bare-xfn",
            nil,
            xav_a64_dump("xfn_r85b3", [[lbl, "xfn_r85b3"], [movz, 9, 42, 0], [b, "xfn_evil"]]),
            "xfn_r85b3@2: forbidden cross-unit call/jump to non-exported label: xfn_evil"
        ],
        [
            "a64-neg-r85b-b-deadlam",
            nil,
            xav_a64_dump("xfn_r85b4", [[lbl, "xfn_r85b4"], [movz, 9, 42, 0], [b, "xfn_lam_78"]]),
            "xfn_r85b4@2: forbidden cross-unit call/jump to non-exported label: xfn_lam_78"
        ],
        [
            "a64-neg-r85b-tg-plain-evil",
            nil,
            xav_a64_dump(
                "xfn_r85b5",
                [[lbl, "xfn_r85b5"], ['adr-lbl', 10, "evil"], [movz, 9, 42, 0], [b, "rt_tail_guard"]]
            ),
            "xfn_r85b5@3: rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-r85b-adr-pfxlam",
            nil,
            xav_a64_dump(
                "xfn_r85b6",
                [[lbl, "xfn_r85b6"], ['adr-lbl', 10, "o5a1_xfn_lam_0"], [movz, 9, 42, 0], [b, "rt_tail_guard"]]
            ),
            "xfn_r85b6@1: forbidden cross-unit adr-lbl of non-exported code label: o5a1_xfn_lam_0"
        ],
        [
            "a64-neg-r85b-fn-lbl-plain",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "ground",
                        0,
                        32,
                        true,
                        [
                            [lbl, "ground"],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            [b, "evil"],
                            [lbl, ".Lx"],
                            [ret]
                        ]
                    ],
                    xav_a64_w87_reader("evil")
                ]
            ],
            "forbidden AArch64 MIR function label outside the user code namespaces: ground"
        ],
        [
            "a64-neg-r85b-fn-lbl-dash",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "o-5_xfn:g",
                        0,
                        32,
                        true,
                        [
                            [lbl, "o-5_xfn:g"],
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lx"],
                            ['mov-rr', 9, 0],
                            [b, "o-5_xfn:evil"],
                            [lbl, ".Lx"],
                            [ret]
                        ]
                    ],
                    xav_a64_w87_reader("o-5_xfn:evil")
                ]
            ],
            "forbidden AArch64 MIR function label outside the user code namespaces: o-5_xfn:g"
        ],
        [
            "a64-neg-r85b-ext-pfx-colon-reader",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["o5a1_xfn:r85g3", 0, 32, true, [[lbl, "o5a1_xfn:r85g3"], ['adr-lbl', 11, "o5a1_xfn:r85e3"], [ret]]],
                    xav_a64_w87_reader("o5a1_xfn:r85e3")
                ]
            ],
            "o5a1_xfn:r85e3: externally callable entry reads x9 as its closure environment on entry; another unit can enter it without a verified environment"
        ],
        [
            "a64-neg-r85b-sclo-pfxlam-noncanon",
            nil,
            xav_a64_dump(
                "xfn_r85b10",
                [
                    [lbl, "xfn_r85b10"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "o5a1_xclo_lam_foo", 4],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 0, 4],
                    [blr, 16],
                    [lbl, ".Lx"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "xfn_r85b10: static closure record o5a1_xclo_lam_foo of a function this dump does not define"
        ],
        [
            "a64-neg-r85b-adr-ldr-xfn-colon",
            nil,
            xav_a64_dump("xfn_r85b11", [[lbl, "xfn_r85b11"], ['adr-ldr-x', 0, "xfn:foo"], [ret]]),
            "xfn_r85b11@1: forbidden adr-ldr-x of code or jump-table label: xfn:foo"
        ],
        [
            "a64-neg-r85b-adr-ldr-pfx-xfn",
            nil,
            xav_a64_dump("xfn_r85b12", [[lbl, "xfn_r85b12"], ['adr-ldr-x', 0, "o5a1_xfn_foo"], [ret]]),
            "xfn_r85b12@1: forbidden adr-ldr-x of code or jump-table label: o5a1_xfn_foo"
        ],
        [
            "a64-neg-r85b-adr-ldr-pfx-jtbl",
            nil,
            xav_a64_dump("xfn_r85b13", [[lbl, "xfn_r85b13"], ['adr-ldr-x', 0, "o5a1_xjtbl_3"], [ret]]),
            "xfn_r85b13@1: forbidden adr-ldr-x of code or jump-table label: o5a1_xjtbl_3"
        ],
        [
            "a64-neg-r85b-adr-ldr-alien",
            nil,
            xav_a64_dump("xfn_r85b14", [[lbl, "xfn_r85b14"], ['adr-ldr-x', 0, "alien_foo"], [ret]]),
            "xfn_r85b14@1: forbidden adr-ldr-x of code or jump-table label: alien_foo"
        ],
        [
            "a64-neg-r85c-xaotop-reader",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_r85c1", 0, 32, true, [[lbl, "xfn_r85c1"], ['adr-lbl', 11, "xfn_xa_top_o9c3_"], [ret]]],
                    xav_a64_w87_reader("xfn_xa_top_o9c3_")
                ]
            ],
            "xfn_xa_top_o9c3_: root entrypoint reads x9 as its closure environment on entry, but no verified caller in this dump passes it one"
        ],
        [
            "a64-neg-r85c-mid-xfn-colon-lbl",
            nil,
            xav_a64_dump(
                "xfn:r85cg",
                [
                    [lbl, "xfn:r85cg"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    [lbl, "xfn:mid"],
                    ['ldur-x', 0, 9, 36],
                    [lbl, ".Lx"],
                    [ret]
                ]
            ),
            "xfn:r85cg@5: forbidden AArch64 label definition outside local code namespaces: xfn:mid"
        ],
        [
            "a64-neg-r85d-wp-top-reader",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_r85d1", 0, 32, true, [[lbl, "xfn_r85d1"], ['adr-lbl', 11, "xfn_r85d1e"], [ret]]],
                    xav_a64_w87_reader("xfn_r85d1e")
                ]
            ],
            "xfn_r85d1e: top-level function reads x9 as its closure environment on entry; the host enters it through its static closure record"
        ],
        [
            "a64-neg-r85d-wp-top-fwd",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_r85d2", 0, 32, true, [[lbl, "xfn_r85d2"], ['adr-lbl', 11, "xfn_r85d2e"], [ret]]],
                    ["xfn_r85d2e", 0, 32, true, [[lbl, "xfn_r85d2e"], [b, "xfn_lam_85d2"]]],
                    xav_a64_w87_reader("xfn_lam_85d2")
                ]
            ],
            "xfn_r85d2e@1: function xfn_lam_85d2 reads x9 as its closure environment but is entered directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
        ]
    ].

%% Positive W8-7 fixtures: static closure records of functions that never read x9 (called through their code word,
%% handed to rt_call_clo), a capturing lambda reached only through its heap closure, and (Tier A only) the exported
%% record of another unit.
% local
% -spec xav_a64_w87_pos_cases() -> list().
xav_a64_w87_pos_cases() ->
    [
        [
            "a64-pos-w87-sclo-codeword-call",
            true,
            xav_a64_w87_call(
                "xfn_w87ap1",
                [['adr-lbl-add', 0, "xclo_lam_t_8771", 4]],
                [["xfn_lam_8771", 0, 32, true, [[lbl, "xfn_lam_8771"], [movz, 0, 7, 0], [ret]]]]
            )
        ],
        [
            "a64-pos-w87-sclo-callclo",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_w87ap2",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_w87ap2"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl-add', 0, "xclo_lam_f4_8772", 4],
                            [movz, 1, 0, 0],
                            [bl, "rt_call_clo"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    ["xfn_lam_8772", 0, 32, true, [[lbl, "xfn_lam_8772"], [movz, 0, 8, 0], [ret]]]
                ]
            ]
        ],
        [
            "a64-pos-w87-sclo-heap-capturing-sibling",
            true,
            xav_a64_w87_call(
                "xfn_w87ap3",
                [
                    ['adr-lbl', 0, "xfn_lam_8773"],
                    [movz, 1, 8, 0],
                    [movz, 2, 8, 0],
                    [movz, 3, 7, 0],
                    [bl, "rt_alloc_clo"],
                    ['adr-lbl-add', 1, "xclo_lam_t_8774", 4]
                ],
                [
                    xav_a64_w87_reader("xfn_lam_8773"),
                    ["xfn_lam_8774", 0, 32, true, [[lbl, "xfn_lam_8774"], [movz, 0, 7, 0], [ret]]]
                ]
            )
        ],
        [
            "a64-pos-w87-sclo-cross-unit-export",
            nil,
            xav_a64_dump("xfn_w87ap4", [[lbl, "xfn_w87ap4"], ['adr-lbl-add', 0, "xclo:w87ext", 4], [ret]])
        ],
        [
            "a64-pos-r85-sclo-xclo-colon-call",
            true,
            xav_a64_w87_call(
                "xfn:r85ap5",
                [['adr-lbl-add', 0, "xclo:r85h5", 4]],
                [["xfn:r85h5", 0, 32, true, [[lbl, "xfn:r85h5"], [movz, 0, 7, 0], [ret]]]]
            )
        ]
    ].

%% W9-3 AArch64 dump: function `fname` allocating a heap closure for `code` with `nenv` captured slots (rt_alloc_clo),
%% guarding it into x9 and then running `tail` (the transfer under test, from instruction 12) inside its frame, plus
%% the extra function entries `more`.
% local
% -spec xav_a64_w93_heap(string(), string(), integer(), list(), list()) -> list().
xav_a64_w93_heap(Fname, Code, Nenv, Tail, More) ->
    [
        'xa-air-a64-mir-dump',
        "a64-test",
        nil,
        nil,
        al_cons([
            Fname,
            0,
            32,
            true,
            ([
                [lbl, Fname],
                ['stp-pre', 29, 30, 31, -2],
                ['mov-rr', 29, 31],
                ['adr-lbl', 0, Code],
                [movz, 1, 8, 0],
                [movz, 2, Nenv, 0],
                [movz, 3, 7, 0],
                [bl, "rt_alloc_clo"],
                ['and-bm', 17, 0, 0, 2],
                ['cmp-i', 17, 4],
                [bcond, "ne", ".Lw93x"],
                ['mov-rr', 9, 0]
            ] ++ (Tail ++ [[lbl, ".Lw93x"], ['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [ret]]))
        ], More)
    ].

%% W9-3 AArch64 function entry `fname` whose body is `insts` after its entry label.
% local
% -spec xav_a64_w93_fn(string(), list()) -> list().
xav_a64_w93_fn(Fname, Insts) ->
    [Fname, 0, 32, true, al_cons([lbl, Fname], Insts)].

%% W9-3 AArch64 closure body `fname` that copies x9 into x4 (as compiled lambdas do), calls its first captured slot as a
%% closure after an arity-`k` guard and dereferences the result: x4 is an argument of that call only when `k` is at
%% least 5 (xav-env-a-clo-use).
% local
% -spec xav_a64_w93_clo_reader(string(), integer()) -> list().
xav_a64_w93_clo_reader(Fname, K) ->
    xav_a64_w93_fn(
        Fname,
        [
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            ['mov-rr', 4, 9],
            ['ldur-x', 1, 9, 36],
            ['and-bm', 17, 1, 0, 2],
            ['cmp-i', 17, 4],
            [bcond, "ne", ".Lq"],
            ['ldur-x', 17, 1, 12],
            ['cmp-i', 17, K],
            [bcond, "ne", ".Lq"],
            ['mov-rr', 9, 1],
            ['ldur-x', 16, 1, 4],
            [blr, 16],
            ['ldur-x', 2, 0, 7],
            [lbl, ".Lq"],
            ['mov-rr', 31, 29],
            ['ldp-post', 29, 30, 31, 2],
            [ret]
        ]
    ).

%% The closure call through x0's own code word (x9 its closure) that ends most W9-3 capture-count fixtures.
% local
% -spec xav_a64_w93_own_call() -> list().
xav_a64_w93_own_call() ->
    [['ldur-x', 17, 0, 12], ['cmp-i', 17, 1], [bcond, "ne", ".Lw93x"], ['ldur-x', 16, 0, 4], [blr, 16]].

%% Negative W9-3 fixtures (direct entry): a function that reads x9 on entry is entered only through the code word of
%% its own closure or by itself with its unmodified entry x9, so another function's guarded heap closure (a direct,
%% conditional or rt_tail_guard transfer), a guarded parameter, a static record laundered through a call return or
%% the heap, and a branch or call back to its own entry with another closure are refused.
% local
% -spec xav_a64_neg_w93_entry_cases() -> list().
xav_a64_neg_w93_entry_cases() ->
    Rd = "reads x9 as its closure environment but is entered directly, not through the code word of its own closure",
    Other = fun(Nm) -> xav_a64_w93_fn(Nm, [[movz, 0, 7, 0], [ret]]) end,
    [
        [
            "a64-neg-w93-heap-other-direct-b",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a1",
                "xfn_lam_9381o",
                0,
                [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [b, "xfn_lam_9381"]],
                [Other("xfn_lam_9381o"), xav_a64_w87_reader("xfn_lam_9381")]
            ),
            ("xfn_w93a1@14: function xfn_lam_9381 " ++ Rd)
        ],
        [
            "a64-neg-w93-heap-other-direct-bl",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a2",
                "xfn_lam_9382o",
                0,
                [[bl, "xfn_lam_9382"]],
                [Other("xfn_lam_9382o"), xav_a64_w87_reader("xfn_lam_9382")]
            ),
            ("xfn_w93a2@12: function xfn_lam_9382 " ++ Rd)
        ],
        [
            "a64-neg-w93-heap-other-tailguard-entry",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a3",
                "xfn_lam_9383o",
                0,
                [
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    ['adr-lbl', 10, "xfn_lam_9383"],
                    [movz, 11, 1, 0],
                    [b, "rt_tail_guard"]
                ],
                [Other("xfn_lam_9383o"), xav_a64_w87_reader("xfn_lam_9383")]
            ),
            "xfn_w93a3@16: rt_tail_guard target x10 is the entry of another function that reads x9 as its closure environment"
        ],
        [
            "a64-neg-w93-heap-other-cond-branch",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a4",
                "xfn_lam_9384o",
                0,
                [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], [cbz, 1, "xfn_lam_9384"], [ret]],
                [Other("xfn_lam_9384o"), xav_a64_w87_reader("xfn_lam_9384")]
            ),
            ("xfn_w93a4@14: function xfn_lam_9384 " ++ Rd)
        ],
        [
            "a64-neg-w93-param-direct-b",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    xav_a64_w93_fn(
                        "xfn_w93a5",
                        [
                            ['and-bm', 17, 0, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lq"],
                            ['mov-rr', 9, 0],
                            [b, "xfn_lam_9385"],
                            [lbl, ".Lq"],
                            [ret]
                        ]
                    ),
                    xav_a64_w87_reader("xfn_lam_9385")
                ]
            ],
            ("xfn_w93a5@5: function xfn_lam_9385 " ++ Rd)
        ],
        [
            "a64-neg-w93-launder-call-return",
            nil,
            xav_a64_w87_call(
                "xfn_w93a6",
                [
                    [bl, "xfn_w93a6r"],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lx"],
                    ['mov-rr', 9, 0],
                    [bl, "xfn_lam_9386"]
                ],
                [
                    xav_a64_w93_fn("xfn_w93a6r", [['adr-lbl-add', 0, "xclo_w93a6r", 4], [ret]]),
                    xav_a64_w87_reader("xfn_lam_9386")
                ]
            ),
            "xfn_w93a6@8: function xfn_lam_9386 reads x9 as its closure environment but is entered with a static closure record in x9 (no captured slots)"
        ],
        [
            "a64-neg-w93-launder-heap-store",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    xav_a64_w93_fn(
                        "xfn_w93a7",
                        [
                            ['adr-lbl-add', 0, "xclo_w93a7", 4],
                            ['stur-x', 0, 1, 7],
                            ['ldur-x', 2, 1, 7],
                            ['and-bm', 17, 2, 0, 2],
                            ['cmp-i', 17, 4],
                            [bcond, "ne", ".Lq"],
                            ['mov-rr', 9, 2],
                            [b, "xfn_lam_9387"],
                            [lbl, ".Lq"],
                            [ret]
                        ]
                    ),
                    xav_a64_w87_reader("xfn_lam_9387")
                ]
            ],
            ("xfn_w93a7@8: function xfn_lam_9387 " ++ Rd)
        ],
        [
            "a64-neg-w93-back-edge-other-closure",
            nil,
            xav_a64_dump(
                "xfn_lam_9388",
                [
                    [lbl, "xfn_lam_9388"],
                    ['ldur-x', 0, 9, 36],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lq"],
                    ['mov-rr', 9, 1],
                    [b, "xfn_lam_9388"],
                    [lbl, ".Lq"],
                    [ret]
                ]
            ),
            "xfn_lam_9388@6: branch back to the entry of a function that reads x9 as its closure environment with an x9 other than its unmodified entry closure"
        ],
        [
            "a64-neg-w93-self-call-other-closure",
            nil,
            xav_a64_dump(
                "xfn_lam_9389",
                [
                    [lbl, "xfn_lam_9389"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['ldur-x', 0, 9, 36],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lq"],
                    ['mov-rr', 9, 1],
                    [bl, "xfn_lam_9389"],
                    [lbl, ".Lq"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "xfn_lam_9389@8: function xfn_lam_9389 reads x9 as its closure environment but is entered again with an x9 other than its unmodified entry closure"
        ],
        [
            "a64-neg-w93-self-tailguard-other-closure",
            nil,
            xav_a64_dump(
                "xfn_lam_9390",
                [
                    [lbl, "xfn_lam_9390"],
                    ['ldur-x', 0, 9, 36],
                    ['and-bm', 17, 1, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lq"],
                    ['mov-rr', 9, 1],
                    ['adr-lbl', 10, "xfn_lam_9390"],
                    [movz, 11, 1, 0],
                    [b, "rt_tail_guard"],
                    [lbl, ".Lq"],
                    [ret]
                ]
            ),
            "xfn_lam_9390@8: rt_tail_guard target x10 is not a verified closure code word or function entry"
        ]
    ].

%% Negative W9-3 fixtures (capture count, and the fxxor / movk audit of xa_irv_a64.aln): rt_alloc_clo must allocate
%% at least the captured slots its closure body reads (a short or zero count, a count that is no constant, an
%% unbounded extent, an undefined body, a tail transfer); a movk on a code-address marker is no exact constant (it made
%% an `sub-ext sp` move sp by a whole code address while the verifier counted 16 bytes); a register in both unk-m and
%% ctop-m stays in the pointer mask (`fxor` is bitwise OR there).
% local
% -spec xav_a64_neg_w93_alloc_cases() -> list().
xav_a64_neg_w93_alloc_cases() ->
    Wd = ", whose closure environment escapes or is read at an unknown offset",
    [
        [
            "a64-neg-w93-alloc-short",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a11",
                "xfn_lam_9391",
                1,
                xav_a64_w93_own_call(),
                [xav_a64_w93_fn("xfn_lam_9391", [['ldur-x', 0, 9, 44], [ret]])]
            ),
            "xfn_w93a11@7: rt_alloc_clo of xfn_lam_9391 allocates 1 captured slots, but its body reads 2"
        ],
        [
            "a64-neg-w93-alloc-zero",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a12",
                "xfn_lam_9392",
                0,
                xav_a64_w93_own_call(),
                [xav_a64_w87_reader("xfn_lam_9392")]
            ),
            "xfn_w93a12@7: rt_alloc_clo of xfn_lam_9392 allocates 0 captured slots, but its body reads 1"
        ],
        [
            "a64-neg-w93-alloc-nonconst-nenv",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    xav_a64_w93_fn(
                        "xfn_w93a13",
                        [
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl', 0, "xfn_lam_9393"],
                            [movz, 1, 8, 0],
                            ['mov-rr', 2, 5],
                            [movz, 3, 7, 0],
                            [bl, "rt_alloc_clo"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ),
                    xav_a64_w87_reader("xfn_lam_9393")
                ]
            ],
            "xfn_w93a13@7: rt_alloc_clo of xfn_lam_9393 (its body reads 1 captured slots) with no same-block constant nenv in x2"
        ],
        [
            "a64-neg-w93-alloc-indexed-env",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a14",
                "xfn_lam_9394",
                8,
                xav_a64_w93_own_call(),
                [xav_a64_w93_fn("xfn_lam_9394", [[movz, 1, 0, 0], ['ldr-rx', 0, 9, 1, 1], [ret]])]
            ),
            ("xfn_w93a14@7: rt_alloc_clo of xfn_lam_9394" ++ Wd)
        ],
        [
            "a64-neg-w93-alloc-env-escape",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a15",
                "xfn_lam_9395",
                8,
                xav_a64_w93_own_call(),
                [xav_a64_w93_fn("xfn_lam_9395", [['stur-x', 9, 1, 7], ['ldur-x', 0, 9, 36], [ret]])]
            ),
            ("xfn_w93a15@7: rt_alloc_clo of xfn_lam_9395" ++ Wd)
        ],
        [
            "a64-neg-w93-alloc-env-launder-call",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a16",
                "xfn_lam_9396",
                8,
                xav_a64_w93_own_call(),
                [
                    xav_a64_w93_fn(
                        "xfn_lam_9396",
                        [
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['mov-rr', 0, 9],
                            [bl, "xfn_w93a16i"],
                            ['ldur-x', 1, 0, 44],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ),
                    xav_a64_w93_fn("xfn_w93a16i", [[ret]])
                ]
            ),
            ("xfn_w93a16@7: rt_alloc_clo of xfn_lam_9396" ++ Wd)
        ],
        [
            "a64-neg-w93-alloc-derived-offset",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a17",
                "xfn_lam_9397",
                1,
                xav_a64_w93_own_call(),
                [xav_a64_w93_fn("xfn_lam_9397", [['add-i', 1, 9, 8], ['ldur-x', 0, 1, 36], [ret]])]
            ),
            "xfn_w93a17@7: rt_alloc_clo of xfn_lam_9397 allocates 1 captured slots, but its body reads 2"
        ],
        [
            "a64-neg-w93-alloc-copy-read",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a18",
                "xfn_lam_9398",
                2,
                xav_a64_w93_own_call(),
                [xav_a64_w93_fn("xfn_lam_9398", [['mov-rr', 1, 9], ['ldur-x', 0, 1, 52], [ret]])]
            ),
            "xfn_w93a18@7: rt_alloc_clo of xfn_lam_9398 allocates 2 captured slots, but its body reads 3"
        ],
        [
            "a64-neg-w93-alloc-loop-pointer",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a19",
                "xfn_lam_9399",
                8,
                xav_a64_w93_own_call(),
                [
                    xav_a64_w93_fn(
                        "xfn_lam_9399",
                        [
                            ['add-i', 1, 9, 36],
                            [lbl, ".Lw93l"],
                            ['ldur-x', 0, 1, 0],
                            ['add-i', 1, 1, 8],
                            [cbnz, 0, ".Lw93l"],
                            [ret]
                        ]
                    )
                ]
            ),
            ("xfn_w93a19@7: rt_alloc_clo of xfn_lam_9399" ++ Wd)
        ],
        [
            "a64-neg-w93-alloc-env-closure-arg",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a25",
                "xfn_lam_9402",
                8,
                xav_a64_w93_own_call(),
                [xav_a64_w93_clo_reader("xfn_lam_9402", 5)]
            ),
            ("xfn_w93a25@7: rt_alloc_clo of xfn_lam_9402" ++ Wd)
        ],
        [
            "a64-neg-w93-alloc-env-self-store",
            nil,
            xav_a64_w93_heap(
                "xfn_w93a26",
                "xfn_lam_9403",
                1,
                xav_a64_w93_own_call(),
                [
                    xav_a64_w93_fn(
                        "xfn_lam_9403",
                        [['stur-x', 9, 9, 36], ['ldur-x', 1, 9, 36], ['ldur-x', 0, 1, 44], [ret]]
                    )
                ]
            ),
            ("xfn_w93a26@7: rt_alloc_clo of xfn_lam_9403" ++ Wd)
        ],
        [
            "a64-neg-w93-alloc-arity-short",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    xav_a64_w93_fn(
                        "xfn_w93a27",
                        [
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl', 0, "xfn_lam_9404"],
                            [movz, 1, 1, 0],
                            [movz, 2, 0, 0],
                            [movz, 3, 7, 0],
                            [bl, "rt_alloc_clo"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ),
                    xav_a64_w93_fn("xfn_lam_9404", [['mov-rr', 0, 4], [ret]])
                ]
            ],
            "xfn_w93a27@7: rt_alloc_clo of xfn_lam_9404 declares arity 1 in x1, but its body reads 5 argument registers"
        ],
        [
            "a64-neg-w93-alloc-arity-nonconst",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    xav_a64_w93_fn(
                        "xfn_w93a28",
                        [
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl', 0, "xfn_lam_9405"],
                            ['mov-rr', 1, 5],
                            [movz, 2, 0, 0],
                            [movz, 3, 7, 0],
                            [bl, "rt_alloc_clo"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ),
                    xav_a64_w93_fn("xfn_lam_9405", [['add-i', 0, 0, 8], [ret]])
                ]
            ],
            "xfn_w93a28@7: rt_alloc_clo of xfn_lam_9405 declares arity <no same-block constant> in x1, but its body reads 1 argument registers"
        ],
        [
            "a64-neg-w93-alloc-undefined",
            nil,
            xav_a64_w93_heap("xfn_w93a20", "xfn_lam_9400", 8, xav_a64_w93_own_call(), nil),
            "xfn_w93a20@3: forbidden cross-unit adr-lbl of non-exported code label: xfn_lam_9400"
        ],
        [
            "a64-neg-w93-alloc-tail-short",
            nil,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    xav_a64_w93_fn(
                        "xfn_w93a21",
                        [
                            ['adr-lbl', 0, "xfn_lam_9401"],
                            [movz, 1, 8, 0],
                            [movz, 2, 0, 0],
                            [movz, 3, 7, 0],
                            [b, "rt_alloc_clo"]
                        ]
                    ),
                    xav_a64_w87_reader("xfn_lam_9401")
                ]
            ],
            "xfn_w93a21@5: rt_alloc_clo of xfn_lam_9401 allocates 0 captured slots, but its body reads 1"
        ],
        [
            "a64-neg-w93-movk-mark-sp",
            nil,
            xav_a64_dump(
                "xfn_w93a22",
                [
                    [lbl, "xfn_w93a22"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl', 1, "xfn_w93a22"],
                    [movk, 1, 16, 0],
                    ['sub-ext', 31, 31, 1],
                    [movz, 2, 7, 0],
                    ['stur-x', 2, 31, 0],
                    ['add-ext', 31, 31, 1],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "xfn_w93a22@5: unknown dynamic sp adjustment"
        ],
        [
            "a64-neg-w93-ptrmask-overlap-adr-str",
            nil,
            xav_a64_dump(
                "xfn_w93a23",
                [[lbl, "xfn_w93a23"], ['ldr-x', 1, 28, 208], ['adr-str-x', 1, 16, "xglb_w93a23"], [ret]]
            ),
            "xfn_w93a23@2: forbidden adr-str-x escaping TC/frame/stack pointer to global"
        ],
        [
            "a64-neg-w93-ptrmask-overlap-fmov",
            nil,
            xav_a64_dump("xfn_w93a24", [[lbl, "xfn_w93a24"], ['ldr-x', 1, 28, 208], ['fmov-dx', 0, 1], [ret]]),
            "xfn_w93a24@2: forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ]
    ].

%% Positive W9-3 fixtures: rt_alloc_clo covering every captured slot the body reads (exactly, through a derived pointer,
%% or none beyond the closure head), a body re-entering itself with its unmodified entry x9 (rt_tail_guard, a branch
%% after a copy round trip), and a movk on a tracked constant that stays exact.
% local
% -spec xav_a64_w93_pos_cases() -> list().
xav_a64_w93_pos_cases() ->
    [
        [
            "a64-pos-w93-alloc-exact",
            true,
            xav_a64_w93_heap(
                "xfn_w93ap1",
                "xfn_lam_9411",
                3,
                xav_a64_w93_own_call(),
                [
                    xav_a64_w93_fn(
                        "xfn_lam_9411",
                        [['ldur-x', 0, 9, 36], ['ldur-x', 1, 9, 44], ['ldur-x', 2, 9, 52], [ret]]
                    )
                ]
            )
        ],
        [
            "a64-pos-w93-alloc-head-only",
            true,
            xav_a64_w93_heap(
                "xfn_w93ap2",
                "xfn_lam_9412",
                0,
                xav_a64_w93_own_call(),
                [xav_a64_w93_fn("xfn_lam_9412", [['ldur-x', 0, 9, 4], ['ldur-x', 1, 9, 28], [ret]])]
            )
        ],
        [
            "a64-pos-w93-alloc-derived",
            true,
            xav_a64_w93_heap(
                "xfn_w93ap3",
                "xfn_lam_9413",
                2,
                xav_a64_w93_own_call(),
                [xav_a64_w93_fn("xfn_lam_9413", [['add-i', 1, 9, 8], ['ldur-x', 0, 1, 36], [ret]])]
            )
        ],
        [
            "a64-pos-w93-self-tailguard",
            true,
            xav_a64_dump(
                "xfn_lam_9414",
                [
                    [lbl, "xfn_lam_9414"],
                    ['ldur-x', 0, 9, 36],
                    [cbz, 0, ".Lq"],
                    ['adr-lbl', 10, "xfn_lam_9414"],
                    [movz, 11, 1, 0],
                    [b, "rt_tail_guard"],
                    [lbl, ".Lq"],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w93-copy-round-trip-back-edge",
            true,
            xav_a64_dump(
                "xfn_lam_9415",
                [
                    [lbl, "xfn_lam_9415"],
                    ['mov-rr', 1, 9],
                    ['ldur-x', 0, 9, 36],
                    ['mov-rr', 9, 1],
                    [cbz, 0, ".Lq"],
                    [b, "xfn_lam_9415"],
                    [lbl, ".Lq"],
                    [ret]
                ]
            )
        ],
        [
            "a64-pos-w93-stale-env-copy-closure-call",
            true,
            xav_a64_w93_heap(
                "xfn_w93ap7",
                "xfn_lam_9416",
                1,
                xav_a64_w93_own_call(),
                [xav_a64_w93_clo_reader("xfn_lam_9416", 1)]
            )
        ],
        [
            "a64-pos-w93-alloc-arity-exact",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    xav_a64_w93_fn(
                        "xfn_w93ap8",
                        [
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl', 0, "xfn_lam_9417"],
                            [movz, 1, 2, 0],
                            [movz, 2, 0, 0],
                            [movz, 3, 7, 0],
                            [bl, "rt_alloc_clo"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ),
                    xav_a64_w93_fn("xfn_lam_9417", [['add-r', 0, 0, 1], [ret]])
                ]
            ]
        ],
        [
            "a64-pos-w93-arity0-funcall-tail",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    xav_a64_w93_fn(
                        "xfn_w93ap9",
                        [
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl', 0, "xfn_lam_9418"],
                            [movz, 1, 0, 0],
                            [movz, 2, 1, 0],
                            [movz, 3, 7, 0],
                            [bl, "rt_alloc_clo"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ),
                    xav_a64_w93_fn("xfn_lam_9418", [['ldur-x', 0, 9, 36], [b, "xfn_w93ap9f"]]),
                    xav_a64_w93_fn(
                        "xfn_w93ap9f",
                        [
                            ['and-bm', 1, 0, 0, 2],
                            ['cmp-i', 1, 4],
                            [bcond, "ne", ".Lq"],
                            ['ldur-x', 17, 0, 12],
                            [cbnz, 17, ".Lq"],
                            ['mov-rr', 9, 0],
                            ['ldur-x', 16, 9, 4],
                            [br, 16],
                            [lbl, ".Lq"],
                            [ret]
                        ]
                    )
                ]
            ]
        ],
        [
            "a64-pos-w93-mv2-return-arity0",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    xav_a64_w93_fn(
                        "xfn_w93ap10",
                        [
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['adr-lbl', 0, "xfn_lam_9419"],
                            [movz, 1, 0, 0],
                            [movz, 2, 1, 0],
                            [movz, 3, 7, 0],
                            [bl, "rt_alloc_clo"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ),
                    xav_a64_w93_fn(
                        "xfn_lam_9419",
                        [
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['ldur-x', 0, 9, 36],
                            ['mov-rr', 1, 0],
                            [movz, 16, 2, 0],
                            ['str-x', 16, 28, 216],
                            ['ldr-x', 16, 29, 0],
                            ['str-x', 16, 28, 224],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    )
                ]
            ]
        ],
        [
            "a64-pos-w93-movk-const-sp",
            true,
            xav_a64_dump(
                "xfn_w93ap6",
                [
                    [lbl, "xfn_w93ap6"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    [movz, 1, 16, 0],
                    [movk, 1, 0, 1],
                    ['sub-ext', 31, 31, 1],
                    [movz, 2, 7, 0],
                    ['stur-x', 2, 31, 0],
                    ['add-ext', 31, 31, 1],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            )
        ]
    ].

%% Positive AArch64 ISR x9 save/reload regressions: single-exit, multi-exit, and tail-merged epilogues restoring
%% an entry-block x9 save only at epilogue tails are not x9 closure-environment reads.
% local
% -spec xav_a64_isr_x9_pos_cases() -> list().
xav_a64_isr_x9_pos_cases() ->
    [
        [
            "a64-pos-isr-x9-save-reload",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64p1a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64p1a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 9, 4096, 0],
                            [bl, "xfn_isr_a64p1b"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_isr_a64p1b",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64p1b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stur-x', 9, 29, -16],
                            [movz, 9, 0, 0],
                            [movz, 0, 7, 0],
                            ['ldur-x', 9, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-isr-x9-multi-exit",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64p2",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64p2"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stp-off', 9, 10, 29, -2],
                            ['cmp-i', 1, 8],
                            [bcond, "lt", 29],
                            [movz, 0, 29, 0],
                            ['ldp-off', 9, 10, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, 29],
                            [movn, 0, 0, 0],
                            ['ldp-off', 9, 10, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-isr-x9-tail-merged-epi",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64p3",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64p3"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stp-off', 9, 10, 29, -2],
                            ['cmp-i', 1, 8],
                            [bcond, "ge", ".Lge"],
                            [movn, 0, 0, 0],
                            ['ldp-off', 9, 10, 29, -2],
                            [b, ".Ltm_0"],
                            [lbl, ".Lge"],
                            [movz, 0, 0, 0],
                            ['ldp-off', 9, 10, 29, -2],
                            [lbl, ".Ltm_0"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ],
        [
            "a64-pos-isr-arg-save-loop",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-alien-s",
                nil,
                nil,
                [
                    [
                        "isr_loop_p",
                        0,
                        32,
                        true,
                        [
                            [lbl, "isr_loop_p"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 29, -2],
                            ['mov-rr', 19, 0],
                            [movz, 20, 0, 0],
                            [lbl, 1],
                            ['cmp-r', 20, 19],
                            [bcond, "ge", 2],
                            ['mov-rr', 0, 20],
                            [movz, 1, 1, 0],
                            [bl, "isr_hlp_p"],
                            ['add-i', 20, 20, 1],
                            [b, 1],
                            [lbl, 2],
                            ['mov-rr', 0, 20],
                            ['ldp-off', 19, 20, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "isr_hlp_p",
                        0,
                        48,
                        true,
                        [
                            [lbl, "isr_hlp_p"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 48],
                            ['stp-off', 3, 2, 29, -2],
                            ['stp-off', 5, 4, 29, -4],
                            ['stp-off', 7, 6, 29, -6],
                            ['add-r', 0, 0, 1],
                            ['ldp-off', 3, 2, 29, -2],
                            ['ldp-off', 5, 4, 29, -4],
                            ['ldp-off', 7, 6, 29, -6],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Negative AArch64 ISR x9 save/reload regressions: mid-body reload, sp-based ldp-off/ldr-w/ldp-post laundering,
%% add-ext sp aliasing, and multi-exit closure-env reads must still mark the callee as an x9 closure-environment reader.
% local
% -spec xav_a64_isr_x9_neg_cases() -> list().
xav_a64_isr_x9_neg_cases() ->
    [
        [
            "a64-neg-isr-x9-mid-reload",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64n1a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n1a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 9, 4096, 0],
                            [bl, "xfn_isr_a64n1b"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_isr_a64n1b",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n1b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stur-x', 9, 29, -16],
                            ['ldur-x', 0, 29, -16],
                            ['ldur-x', 9, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-arg-mid-reload",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-alien-s",
                nil,
                nil,
                [
                    [
                        "isr_loop_n1",
                        0,
                        32,
                        true,
                        [
                            [lbl, "isr_loop_n1"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 29, -2],
                            ['mov-rr', 19, 0],
                            [movz, 20, 0, 0],
                            [lbl, 1],
                            ['cmp-r', 20, 19],
                            [bcond, "ge", 2],
                            ['mov-rr', 0, 20],
                            [movz, 1, 1, 0],
                            [bl, "isr_hlp_n1"],
                            ['add-i', 20, 20, 1],
                            [b, 1],
                            [lbl, 2],
                            ['mov-rr', 0, 20],
                            ['ldp-off', 19, 20, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "isr_hlp_n1",
                        0,
                        32,
                        true,
                        [
                            [lbl, "isr_hlp_n1"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 3, 2, 29, -2],
                            ['ldur-x', 0, 29, -16],
                            ['ldp-off', 3, 2, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "call-clobbered dead register passed in x3 to isr_hlp_n1"
        ],
        [
            "a64-neg-isr-arg-mv-store",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-alien-s",
                nil,
                nil,
                [
                    [
                        "isr_loop_n2",
                        0,
                        32,
                        true,
                        [
                            [lbl, "isr_loop_n2"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 19, 20, 29, -2],
                            ['mov-rr', 19, 0],
                            [movz, 20, 0, 0],
                            [lbl, 1],
                            ['cmp-r', 20, 19],
                            [bcond, "ge", 2],
                            ['mov-rr', 0, 20],
                            [movz, 1, 1, 0],
                            [bl, "isr_hlp_n2"],
                            ['add-i', 20, 20, 1],
                            [b, 1],
                            [lbl, 2],
                            ['mov-rr', 0, 20],
                            ['ldp-off', 19, 20, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "isr_hlp_n2",
                        0,
                        32,
                        true,
                        [
                            [lbl, "isr_hlp_n2"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 32],
                            ['stp-off', 3, 2, 29, -2],
                            [movz, 16, 4, 0],
                            ['stur-x', 16, 28, 216],
                            ['add-r', 0, 0, 1],
                            ['ldp-off', 3, 2, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "call-clobbered dead register passed in x2 to isr_hlp_n2"
        ],
        [
            "a64-neg-isr-x9-sp-ldpoff",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64n2a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n2a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 9, 4096, 0],
                            [bl, "xfn_isr_a64n2b"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_isr_a64n2b",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n2b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stur-x', 9, 29, -16],
                            ['ldp-off', 0, 1, 31, 0],
                            ['ldur-x', 2, 0, 36],
                            ['ldur-x', 9, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-sp-ldrw",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64n3a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n3a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 9, 4096, 0],
                            [bl, "xfn_isr_a64n3b"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_isr_a64n3b",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n3b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stur-x', 9, 29, -16],
                            ['ldr-w', 0, 31, 0],
                            ['ldur-x', 9, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-add-ext-sp",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64n4a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n4a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 9, 4096, 0],
                            [bl, "xfn_isr_a64n4b"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_isr_a64n4b",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n4b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stur-x', 9, 29, -16],
                            [movz, 1, 0, 0],
                            ['add-ext', 0, 31, 1],
                            ['ldur-x', 2, 0, 0],
                            ['ldur-x', 9, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-ldp-post-sp",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64n5a",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n5a"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 9, 4096, 0],
                            [bl, "xfn_isr_a64n5b"],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    [
                        "xfn_isr_a64n5b",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n5b"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stur-x', 9, 29, -16],
                            ['ldp-post', 0, 1, 31, 2],
                            ['ldur-x', 9, 29, -16],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-multi-exit-env-read",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64n6",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n6"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stp-off', 9, 10, 29, -2],
                            ['cmp-i', 1, 8],
                            [bcond, "ge", ".Lge"],
                            ['ldr-x', 0, 9, 8],
                            ['ldp-off', 9, 10, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lge"],
                            [movz, 0, 0, 0],
                            ['ldp-off', 9, 10, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ],
        [
            "a64-neg-isr-x9-tail-merge-bad-jump",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_isr_a64n7",
                        0,
                        32,
                        true,
                        [
                            [lbl, "xfn_isr_a64n7"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            ['sub-i', 31, 31, 16],
                            ['stp-off', 9, 10, 29, -2],
                            ['cmp-i', 1, 8],
                            [bcond, "ge", ".Lge"],
                            ['ldp-off', 9, 10, 29, -2],
                            [b, ".Lbad"],
                            [lbl, ".Lbad"],
                            ['mov-rr', 0, 9],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret],
                            [lbl, ".Lge"],
                            [movz, 0, 0, 0],
                            ['ldp-off', 9, 10, 29, -2],
                            ['mov-rr', 31, 29],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ]
                ]
            ],
            "reads x9 as its closure environment"
        ]
    ].

%% Frame-link negatives (R141): a load that may read a saved frame link (the own saved x29 through x29, its sp alias, a
%% pair, a partial or misaligned word, a caller-frame word, a stale word below sp, the caller's frame record through x29
%% of an unframed function or a catch record, a register-offset frame load) is an unknown-offset frame pointer, so the
%% store through it into the caller's frame record (its saved x30 included), its escape and its return are refused, an
%% FP/SIMD load of it is refused outright, and `ret` may not return a frame, stack or TC pointer in x0.
% local
% -spec xav_a64_neg_frame_link_cases() -> list().
xav_a64_neg_frame_link_cases() ->
    Un = "store through unknown-offset frame/TC pointer x",
    Rx = "ret returns a frame/stack/TC pointer in x0",
    Fp = "saved frame link escapes into an FP/SIMD register",
    [
        [
            "a64-neg-link-saved-x29-store-x30",
            true,
            xav_a64_w6_framed("xfn_lnka01", [['ldr-x', 9, 29, 0], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]),
            ("xfn_lnka01@6: " ++ Un ++ "9")
        ],
        [
            "a64-neg-link-saved-x29-sp-alias",
            true,
            xav_a64_w6_framed("xfn_lnka02", [['ldr-x', 9, 31, 32], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]),
            ("xfn_lnka02@6: " ++ Un ++ "9")
        ],
        [
            "a64-neg-link-below-sp-return",
            true,
            xav_a64_w6_framed("xfn_lnka03", [['ldur-x', 0, 31, -16]]),
            ("xfn_lnka03@7: " ++ Rx)
        ],
        [
            "a64-neg-link-caller-frame-word",
            true,
            xav_a64_w6_framed("xfn_lnka04", [['ldr-x', 9, 29, 16], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]),
            ("xfn_lnka04@6: " ++ Un ++ "9")
        ],
        [
            "a64-neg-link-unframed-caller-record",
            true,
            xav_a64_dump(
                "xfn_lnka05",
                [[lbl, "xfn_lnka05"], ['ldr-x', 9, 29, 0], [movz, 0, 4096, 0], ['str-x', 0, 9, 8], [ret]]
            ),
            ("xfn_lnka05@3: " ++ Un ++ "9")
        ],
        [
            "a64-neg-link-ldp-pair",
            true,
            xav_a64_w6_framed("xfn_lnka06", [['ldp-off', 9, 10, 29, 0], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]),
            ("xfn_lnka06@6: " ++ Un ++ "9")
        ],
        [
            "a64-neg-link-fp-load-d",
            true,
            xav_a64_w6_framed(
                "xfn_lnka07",
                [['ldr-d', 0, 29, 0], ['fmov-xd', 9, 0], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]
            ),
            ("xfn_lnka07@4: " ++ Fp)
        ],
        [
            "a64-neg-link-fp-load-q",
            true,
            xav_a64_w6_framed(
                "xfn_lnka08",
                [['ldr-q', 0, 29, 0], ['fmov-xd', 9, 0], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]
            ),
            ("xfn_lnka08@4: " ++ Fp)
        ],
        [
            "a64-neg-link-partial-w",
            true,
            xav_a64_w6_framed("xfn_lnka09", [['ldr-w', 9, 29, 0], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]),
            ("xfn_lnka09@6: " ++ Un ++ "9")
        ],
        [
            "a64-neg-link-two-hop",
            true,
            xav_a64_w6_framed(
                "xfn_lnka10",
                [['ldr-x', 9, 29, 0], ['ldr-x', 10, 9, 0], [movz, 0, 4096, 0], ['str-x', 0, 10, 8]]
            ),
            ("xfn_lnka10@7: " ++ Un ++ "10")
        ],
        [
            "a64-neg-link-copy",
            true,
            xav_a64_w6_framed(
                "xfn_lnka11",
                [['ldr-x', 9, 29, 0], ['mov-rr', 10, 9], [movz, 0, 4096, 0], ['str-x', 0, 10, 8]]
            ),
            ("xfn_lnka11@7: " ++ Un ++ "10")
        ],
        [
            "a64-neg-link-add",
            true,
            xav_a64_w6_framed(
                "xfn_lnka12",
                [['ldr-x', 9, 29, 0], ['add-i', 10, 9, 8], [movz, 0, 4096, 0], ['str-x', 0, 10, 0]]
            ),
            ("xfn_lnka12@7: " ++ Un ++ "10")
        ],
        [
            "a64-neg-link-escape-store",
            true,
            xav_a64_w6_framed("xfn_lnka13", [['ldr-x', 9, 29, 0], ['str-x', 9, 31, 0]]),
            "xfn_lnka13@5: forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-link-misaligned",
            true,
            xav_a64_w6_framed("xfn_lnka14", [['ldur-x', 9, 29, 4], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]),
            ("xfn_lnka14@6: " ++ Un ++ "9")
        ],
        [
            "a64-neg-link-unframed-sp-caller-word",
            true,
            xav_a64_dump(
                "xfn_lnka15",
                [[lbl, "xfn_lnka15"], ['ldr-x', 9, 31, 0], [movz, 0, 4096, 0], ['str-x', 0, 9, 8], [ret]]
            ),
            ("xfn_lnka15@3: " ++ Un ++ "9")
        ],
        [
            "a64-neg-link-catch-record-x29",
            true,
            xav_a64_w6_framed(
                "xfn_lnka16",
                [['ldr-x', 9, 28, 208], ['ldr-x', 10, 9, 8], [movz, 0, 4096, 0], ['str-x', 0, 10, 8]]
            ),
            ("xfn_lnka16@7: " ++ Un ++ "10")
        ],
        [
            "a64-neg-link-reg-offset-return",
            true,
            xav_a64_w6_framed("xfn_lnka17", [[movz, 10, 0, 0], ['ldr-rx', 0, 29, 10, 0]]),
            ("xfn_lnka17@8: " ++ Rx)
        ],
        [
            "a64-neg-ret-saved-x29",
            true,
            xav_a64_dump(
                "xfn_lnka18",
                [
                    [lbl, "xfn_lnka18"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['ldr-x', 0, 29, 0],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            ("xfn_lnka18@6: " ++ Rx)
        ],
        [
            "a64-neg-ret-x29",
            true,
            xav_a64_dump("xfn_lnka19", [[lbl, "xfn_lnka19"], ['mov-rr', 0, 29], [ret]]),
            ("xfn_lnka19@2: " ++ Rx)
        ],
        [
            "a64-neg-ret-sp",
            true,
            xav_a64_dump("xfn_lnka20", [[lbl, "xfn_lnka20"], ['mov-rr', 0, 31], [ret]]),
            ("xfn_lnka20@2: " ++ Rx)
        ],
        [
            "a64-neg-ret-tc",
            true,
            xav_a64_dump("xfn_lnka21", [[lbl, "xfn_lnka21"], ['mov-rr', 0, 28], [ret]]),
            ("xfn_lnka21@2: " ++ Rx)
        ]
    ].

%% Frame-link positives (R141): the saved x30 and own stack words still load, a heap word still spills, a saved x29 only
%% compared with x29 stays harmless, and the compiled multi-value publication of the caller's frame pointer (a load of
%% the saved x29 stored as the multi-value marker [x28 + 224]) still verifies.
% local
% -spec xav_a64_frame_link_pos_cases() -> list().
xav_a64_frame_link_pos_cases() ->
    [
        [
            "a64-pos-link-saved-x30-compare",
            true,
            xav_a64_w6_framed("xfn_lnkb01", [['ldr-x', 9, 29, 8], ['cmp-i', 9, 0]])
        ],
        [
            "a64-pos-link-own-slot-reload",
            true,
            xav_a64_w6_framed(
                "xfn_lnkb02",
                [[movz, 9, 7, 0], ['str-x', 9, 31, 0], ['ldr-x', 10, 31, 0], ['mov-rr', 0, 10]]
            )
        ],
        [
            "a64-pos-link-heap-load-spill",
            true,
            xav_a64_w6_framed("xfn_lnkb03", [['ldr-x', 9, 0, 0], ['str-x', 9, 31, 0]])
        ],
        [
            "a64-pos-link-saved-x29-compare",
            true,
            xav_a64_w6_framed("xfn_lnkb04", [['ldr-x', 9, 29, 0], ['cmp-r', 9, 29]])
        ],
        [
            "a64-pos-link-mv-marker-caller-fp",
            true,
            xav_a64_w6_framed(
                "xfn_lnkb05",
                [[movz, 16, 2, 0], ['str-x', 16, 28, 216], ['ldr-x', 16, 29, 0], ['str-x', 16, 28, 224]]
            )
        ]
    ].

%% TC-link negatives (R141b): the multi-value marker [x28 + 224] holds the caller's frame pointer (any function may
%% publish its saved x29 there), so every reload of it, and of any other private TC word, is an unknown-offset pointer
%% or refused: an FP/SIMD load whose span leaves the plain-data TC ranges (single, pair, partial, through x28, a TC
%% pointer or a register offset, own x29, the TC base, the unwind record), an acquire or exclusive load through a TC
%% pointer, a register-offset load with x28, a TC pointer or an unknown-offset pointer as base or index, and GPR loads of
%% the xa-try / sandbox unwind record [344, 400) or of spans crossing a plain range's end.
% local
% -spec xav_a64_neg_tc_link_cases() -> list().
xav_a64_neg_tc_link_cases() ->
    Un = "store through unknown-offset frame/TC pointer x",
    Rx = "ret returns a frame/stack/TC pointer in x0",
    Es = "forbidden store escaping TC/frame/stack pointer to memory",
    Fp = "private thread-context word escapes into an FP/SIMD register",
    Pub = [['ldr-x', 16, 29, 0], ['str-x', 16, 28, 224]],
    [
        [
            "a64-neg-tcl-fp-ldr-d-marker",
            true,
            xav_a64_w6_framed(
                "xfn_tcla01",
                (Pub ++ [['ldr-d', 0, 28, 224], ['fmov-xd', 9, 0], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]])
            ),
            ("xfn_tcla01@6: " ++ Fp)
        ],
        [
            "a64-neg-tcl-fp-ldr-d-marker-ret",
            true,
            xav_a64_w6_framed("xfn_tcla02", (Pub ++ [['ldr-d', 0, 28, 224], ['fmov-xd', 0, 0]])),
            ("xfn_tcla02@6: " ++ Fp)
        ],
        [
            "a64-neg-tcl-fp-ldp-d-span",
            true,
            xav_a64_w6_framed(
                "xfn_tcla03",
                (Pub ++ [['ldp-d-off', 0, 1, 28, 27], ['fmov-xd', 9, 1], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]])
            ),
            ("xfn_tcla03@6: " ++ Fp)
        ],
        [
            "a64-neg-tcl-fp-ldur-q-span",
            true,
            xav_a64_w6_framed(
                "xfn_tcla04",
                (Pub ++ [['ldur-q', 0, 28, 216], ['v-umov-d', 9, 0, 1], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]])
            ),
            ("xfn_tcla04@6: " ++ Fp)
        ],
        [
            "a64-neg-tcl-fp-ldur-s-halves",
            true,
            xav_a64_w6_framed(
                "xfn_tcla05",
                (Pub ++ [
                    ['ldur-s', 0, 28, 224],
                    ['ldur-s', 1, 28, 228],
                    ['fmov-xs', 9, 0],
                    ['fmov-xs', 10, 1],
                    ['orr-r-lsl', 0, 9, 10, 32]
                ])
            ),
            ("xfn_tcla05@6: " ++ Fp)
        ],
        [
            "a64-neg-tcl-fp-tc-alias",
            true,
            xav_a64_w6_framed(
                "xfn_tcla06",
                [
                    ['ldr-x', 16, 29, 0],
                    ['add-i', 11, 28, 224],
                    ['str-x', 16, 11, 0],
                    ['ldr-d', 0, 11, 0],
                    ['fmov-xd', 9, 0],
                    [movz, 0, 4096, 0],
                    ['str-x', 0, 9, 8]
                ]
            ),
            "xfn_tcla06@6: forbidden MV count/marker store through non-x28 TC copy [x28 + 224]"
        ],
        [
            "a64-neg-tcl-fp-tc-alias-load",
            true,
            xav_a64_w6_framed(
                "xfn_tcla06b",
                [
                    ['ldr-x', 16, 29, 0],
                    ['str-x', 16, 28, 224],
                    ['add-i', 11, 28, 224],
                    ['ldr-d', 0, 11, 0],
                    ['fmov-xd', 9, 0],
                    [movz, 0, 4096, 0],
                    ['str-x', 0, 9, 8]
                ]
            ),
            ("xfn_tcla06b@7: " ++ Fp)
        ],
        [
            "a64-neg-tcl-fp-own-x29",
            true,
            xav_a64_w6_framed(
                "xfn_tcla07",
                [
                    ['str-x', 29, 28, 224],
                    ['ldr-d', 0, 28, 224],
                    ['fmov-xd', 9, 0],
                    [movz, 0, 4096, 0],
                    ['str-x', 0, 9, 8]
                ]
            ),
            ("xfn_tcla07@5: " ++ Fp)
        ],
        [
            "a64-neg-tcl-fp-tc-base",
            true,
            xav_a64_w6_framed(
                "xfn_tcla08",
                [['ldr-d', 0, 28, 0], ['fmov-xd', 9, 0], [movz, 0, 0, 0], ['str-x', 0, 9, 208]]
            ),
            ("xfn_tcla08@4: " ++ Fp)
        ],
        [
            "a64-neg-tcl-fp-ldp-q-span",
            true,
            xav_a64_w6_framed(
                "xfn_tcla09",
                (Pub ++ [['ldp-q-off', 0, 1, 28, 13], ['fmov-xd', 9, 1], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]])
            ),
            ("xfn_tcla09@6: " ++ Fp)
        ],
        [
            "a64-neg-tcl-fp-unwind-record",
            true,
            xav_a64_w6_framed(
                "xfn_tcla10",
                [['ldr-d', 0, 28, 344], ['fmov-xd', 9, 0], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]
            ),
            ("xfn_tcla10@4: " ++ Fp)
        ],
        [
            "a64-neg-tcl-ldar-marker",
            true,
            xav_a64_w6_framed(
                "xfn_tclb01",
                (Pub ++ [['add-i', 10, 28, 224], ['ldar-x', 9, 10], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]])
            ),
            ("xfn_tclb01@9: " ++ Un ++ "9")
        ],
        [
            "a64-neg-tcl-ldaxr-marker",
            true,
            xav_a64_w6_framed(
                "xfn_tclb02",
                (Pub ++ [['add-i', 10, 28, 224], ['ldaxr-x', 9, 10], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]])
            ),
            ("xfn_tclb02@9: " ++ Un ++ "9")
        ],
        [
            "a64-neg-tcl-ldar-w-halves",
            true,
            xav_a64_w6_framed(
                "xfn_tclb03",
                (Pub ++ [
                    ['add-i', 10, 28, 224],
                    ['ldar-w', 9, 10],
                    ['add-i', 11, 28, 228],
                    ['ldar-w', 12, 11],
                    ['orr-r-lsl', 9, 9, 12, 32],
                    [movz, 0, 4096, 0],
                    ['str-x', 0, 9, 8]
                ])
            ),
            ("xfn_tclb03@12: " ++ Un ++ "9")
        ],
        [
            "a64-neg-tcl-ldar-ret",
            true,
            xav_a64_w6_framed("xfn_tclb04", (Pub ++ [['add-i', 10, 28, 224], ['ldar-x', 0, 10]])),
            ("xfn_tclb04@10: " ++ Rx)
        ],
        [
            "a64-neg-tcl-ldar-tc-base",
            true,
            xav_a64_w6_framed("xfn_tclb05", [['ldar-x', 9, 28], [movz, 0, 0, 0], ['str-x', 0, 9, 208]]),
            ("xfn_tclb05@6: " ++ Un ++ "9")
        ],
        [
            "a64-neg-tcl-ldr-rx-base-ret",
            true,
            xav_a64_w6_framed("xfn_tclc01", (Pub ++ [[movz, 10, 224, 0], ['ldr-rx', 0, 28, 10, 0]])),
            ("xfn_tclc01@10: " ++ Rx)
        ],
        [
            "a64-neg-tcl-ldr-rx-index-ret",
            true,
            xav_a64_w6_framed("xfn_tclc02", (Pub ++ [[movz, 10, 224, 0], ['ldr-rx', 0, 10, 28, 0]])),
            ("xfn_tclc02@10: " ++ Rx)
        ],
        [
            "a64-neg-tcl-ldr-rx-heap-launder",
            true,
            xav_a64_w6_framed(
                "xfn_tclc03",
                (Pub ++ [
                    [movz, 10, 224, 0],
                    ['ldr-rx', 9, 28, 10, 0],
                    ['str-x', 9, 0, 0],
                    ['ldr-x', 11, 0, 0],
                    [movz, 0, 4096, 0],
                    ['str-x', 0, 11, 8]
                ])
            ),
            ("xfn_tclc03@8: " ++ Es)
        ],
        [
            "a64-neg-tcl-ldr-rd-heap-launder",
            true,
            xav_a64_w6_framed(
                "xfn_tclc04",
                (Pub ++ [
                    [movz, 10, 224, 0],
                    ['ldr-rd', 0, 28, 10, 0],
                    ['fmov-xd', 9, 0],
                    ['str-x', 9, 0, 0],
                    ['ldr-x', 11, 0, 0],
                    [movz, 0, 4096, 0],
                    ['str-x', 0, 11, 8]
                ])
            ),
            ("xfn_tclc04@7: " ++ Fp)
        ],
        [
            "a64-neg-tcl-ldr-rx-tc-alias-ret",
            true,
            xav_a64_w6_framed(
                "xfn_tclc05",
                (Pub ++ [['add-i', 11, 28, 200], [movz, 10, 24, 0], ['ldr-rx', 0, 11, 10, 0]])
            ),
            ("xfn_tclc05@11: " ++ Rx)
        ],
        [
            "a64-neg-tcl-ldr-rx-unk-index-ret",
            true,
            xav_a64_w6_framed(
                "xfn_tclc06",
                (Pub ++ [['ldr-x', 12, 28, 224], [movz, 10, 0, 0], ['ldr-rx', 0, 10, 12, 0]])
            ),
            ("xfn_tclc06@11: " ++ Rx)
        ],
        [
            "a64-neg-tcl-unwind-host-x29",
            true,
            xav_a64_w6_framed("xfn_tcld01", [['ldr-x', 9, 28, 344], [movz, 0, 4096, 0], ['str-x', 0, 9, 8]]),
            ("xfn_tcld01@6: " ++ Un ++ "9")
        ],
        [
            "a64-neg-tcl-unwind-host-sp-ret",
            true,
            xav_a64_w6_framed("xfn_tcld02", [['ldr-x', 0, 28, 352]]),
            ("xfn_tcld02@7: " ++ Rx)
        ],
        [
            "a64-neg-tcl-span-crosses-344",
            true,
            xav_a64_w6_framed("xfn_tcld03", [['add-i', 11, 28, 320], ['ldur-x', 9, 11, 20], ['str-x', 9, 0, 0]]),
            ("xfn_tcld03@6: " ++ Es)
        ],
        [
            "a64-neg-tcl-span-crosses-8704",
            true,
            xav_a64_w6_framed(
                "xfn_tcld04",
                [
                    ['add-i', 11, 28, 4095],
                    ['add-i', 11, 11, 4095],
                    ['add-i', 11, 11, 510],
                    ['ldur-x', 9, 11, 0],
                    ['str-x', 9, 0, 0]
                ]
            ),
            ("xfn_tcld04@8: " ++ Es)
        ]
    ].

%% TC-link positives (R141b): plain-data TC words still load into GPR and FP/SIMD registers (single, pair, partial and
%% acquire loads, spans ending exactly at a range's end) and spill to the heap, and a GPR reload of the multi-value
%% marker may still be compared.
% local
% -spec xav_a64_tc_link_pos_cases() -> list().
xav_a64_tc_link_pos_cases() ->
    [
        [
            "a64-pos-tcl-fp-plain",
            true,
            xav_a64_w6_framed(
                "xfn_tclp01",
                [
                    ['ldr-d', 0, 28, 232],
                    ['ldr-q', 1, 28, 512],
                    ['ldp-d-off', 2, 3, 28, 29],
                    ['ldur-s', 4, 28, 216],
                    ['ldr-d', 5, 28, 328],
                    ['ldp-q-off', 6, 7, 28, 33]
                ]
            )
        ],
        [
            "a64-pos-tcl-acquire-plain",
            true,
            xav_a64_w6_framed(
                "xfn_tclp02",
                [
                    ['add-i', 10, 28, 232],
                    ['ldar-x', 9, 10],
                    ['str-x', 9, 0, 0],
                    ['add-i', 11, 28, 512],
                    ['ldaxr-w', 12, 11],
                    ['str-x', 12, 0, 8]
                ]
            )
        ],
        [
            "a64-pos-tcl-gpr-plain",
            true,
            xav_a64_w6_framed(
                "xfn_tclp03",
                [
                    ['ldr-x', 9, 28, 216],
                    ['str-x', 9, 0, 0],
                    ['ldr-x', 10, 28, 336],
                    ['str-x', 10, 0, 8],
                    ['ldr-x', 11, 28, 320],
                    ['str-x', 11, 0, 16],
                    ['add-i12', 13, 28, 15],
                    ['ldr-x', 12, 13, 4056],
                    ['str-x', 12, 0, 24]
                ]
            )
        ],
        [
            "a64-pos-tcl-span-edges",
            true,
            xav_a64_w6_framed(
                "xfn_tclp04",
                [
                    ['ldr-x', 9, 28, 256],
                    ['str-x', 9, 0, 0],
                    ['ldr-x', 10, 28, 8696],
                    ['str-x', 10, 0, 8],
                    ['ldr-x', 11, 28, 496],
                    ['str-x', 11, 0, 16],
                    ['ldr-x', 12, 28, 168],
                    ['str-x', 12, 0, 24]
                ]
            )
        ],
        [
            "a64-pos-tcl-marker-compare",
            true,
            xav_a64_w6_framed("xfn_tclp05", [['ldr-x', 16, 28, 224], ['cmp-r', 16, 29]])
        ]
    ].

%% Negatives (R141c): an `adr-lbl` result holds a symbolic code-address marker, never a byte offset, so adding one
%% label address to x28, x29, sp or an exact stack pointer and subtracting another (both markers cancel in the verifier,
%% not at run time) yields an unknown-offset pointer; and a catch handler starts with x9 (the popped record), x19..x25
%% and every x8..x27 that held a frame, TC or catch pointer before the throw as unknown-offset pointers, and x16 (the
%% handler address) static-address tainted.
% local
% -spec xav_a64_neg_r141c_cases() -> list().
xav_a64_neg_r141c_cases() ->
    Un = "store through unknown-offset frame/TC pointer x",
    Rx = "ret returns a frame/stack/TC pointer in x0",
    Es = "forbidden store escaping TC/frame/stack pointer to memory",
    Pub = [['ldr-x', 16, 29, 0], ['str-x', 16, 28, 224]],
    Lb = [[lbl, ".L1"], [nop], [nop], [lbl, ".L2"], ['adr-lbl', 11, ".L1"], ['adr-lbl', 12, ".L2"]],
    Ld = [['str-x', 9, 0, 0], ['ldr-x', 11, 0, 0], [movz, 0, 4096, 0], ['str-x', 0, 11, 8]],
    [
        [
            "a64-neg-r141c-lbl-tc-marker-ret",
            true,
            xav_a64_w6_framed(
                "xfn_r141c01",
                (Pub ++ (Lb ++ [['add-r', 10, 28, 11], ['sub-r', 10, 10, 12], ['ldr-x', 0, 10, 232]]))
            ),
            ("xfn_r141c01@17: " ++ Rx)
        ],
        [
            "a64-neg-r141c-lbl-tc-marker-launder",
            true,
            xav_a64_w6_framed(
                "xfn_r141c02",
                (Pub ++ (Lb ++ ([['add-r', 10, 28, 11], ['sub-r', 10, 10, 12], ['ldr-x', 9, 10, 232]] ++ Ld)))
            ),
            ("xfn_r141c02@15: " ++ Es)
        ],
        [
            "a64-neg-r141c-lbl-tc-marker-fp",
            true,
            xav_a64_w6_framed(
                "xfn_r141c03",
                (Pub ++ (Lb ++ [['add-r', 10, 28, 11], ['sub-r', 10, 10, 12], ['ldr-d', 0, 10, 232], ['fmov-xd', 0, 0]]))
            ),
            "xfn_r141c03@14: saved frame link escapes into an FP/SIMD register"
        ],
        [
            "a64-neg-r141c-lbl-x29-link",
            true,
            xav_a64_w6_framed(
                "xfn_r141c04",
                (Lb ++ ([['add-r', 10, 29, 12], ['sub-r', 10, 10, 11], ['ldur-x', 9, 10, -8]] ++ Ld))
            ),
            ("xfn_r141c04@13: " ++ Es)
        ],
        [
            "a64-neg-r141c-lbl-unwind-record",
            true,
            xav_a64_w6_framed(
                "xfn_r141c05",
                (Lb ++ ([['add-r', 10, 28, 12], ['sub-r', 10, 10, 11], ['ldr-x', 9, 10, 336]] ++ Ld))
            ),
            ("xfn_r141c05@13: " ++ Es)
        ],
        [
            "a64-neg-r141c-lbl-fn-entry",
            true,
            xav_a64_dump2(
                "xfn_r141c06",
                [
                    [lbl, "xfn_r141c06"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['ldr-x', 16, 29, 0],
                    ['str-x', 16, 28, 224],
                    ['adr-lbl', 11, "xfn_w6sib"],
                    ['adr-lbl', 12, "xfn_r141c06"],
                    ['add-r', 10, 28, 11],
                    ['sub-r', 10, 10, 12],
                    ['ldr-x', 0, 10, 232],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            ("xfn_r141c06@11: " ++ Rx)
        ],
        [
            "a64-neg-r141c-lbl-sp-ext",
            true,
            xav_a64_dump(
                "xfn_r141c07",
                [[lbl, "xfn_r141c07"] | al_cons(['sub-i', 31, 31, 16], (Lb ++ [
                    ['add-ext', 10, 31, 12],
                    ['sub-ext', 10, 10, 11],
                    ['ldr-x', 0, 10, 8],
                    ['add-i', 31, 31, 16],
                    [ret]
                ]))]
            ),
            ("xfn_r141c07@12: " ++ Rx)
        ],
        [
            "a64-neg-r141c-catch-x19-link",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r141c08",
                [['ldr-x', 19, 29, 0], [b, "rt_prim_oob"]],
                [[movz, 0, 4096, 0], ['str-x', 0, 19, 8]]
            ),
            ("xfn_r141c08@38: " ++ Un ++ "19")
        ],
        [
            "a64-neg-r141c-catch-x20-tc",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r141c09",
                [['mov-rr', 20, 28], [b, "rt_prim_oob"]],
                [[movz, 0, 0, 0], ['str-x', 0, 20, 496]]
            ),
            ("xfn_r141c09@38: " ++ Un ++ "20")
        ],
        [
            "a64-neg-r141c-catch-x19-ret",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r141c10",
                [['ldr-x', 19, 29, 0], [bl, "rt_b_car"], ['ldur-x', 19, 29, -16]],
                [['mov-rr', 0, 19]]
            ),
            ("xfn_r141c10@50: " ++ Rx)
        ],
        [
            "a64-neg-r141c-catch-x9-record",
            true,
            xav_a64_r141c_x9_catch("xfn_r141c11", [[movz, 0, 0, 0], ['str-x', 0, 9, 24]]),
            ("xfn_r141c11@38: " ++ Un ++ "9")
        ],
        [
            "a64-neg-r141c-catch-x22-thrower",
            true,
            xav_a64_w6_catch_fn("xfn_r141c16", [[bl, "rt_b_car"]], [[movz, 0, 0, 0], ['str-x', 0, 22, 0]]),
            ("xfn_r141c16@37: " ++ Un ++ "22")
        ],
        [
            "a64-neg-r141c-catch-x10-scratch",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r141c12",
                [['ldr-x', 10, 29, 0], [bl, "rt_b_car"]],
                [[movz, 0, 4096, 0], ['str-x', 0, 10, 8]]
            ),
            ("xfn_r141c12@38: " ++ Un ++ "10")
        ],
        [
            "a64-neg-r141c-catch-x11-trap",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r141c13",
                [['add-i', 11, 29, 0], [cbz, 4, "rt_prim_oob"]],
                [[movz, 0, 0, 0], ['str-x', 0, 11, 8]]
            ),
            ("xfn_r141c13@38: " ++ Un ++ "11")
        ],
        [
            "a64-neg-r141c-catch-x21-stack",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r141c14",
                [['add-i', 21, 31, 0], [bl, "rt_b_car"], ['ldur-x', 21, 29, -32]],
                [[movz, 0, 0, 0], ['str-x', 0, 21, 0]]
            ),
            ("xfn_r141c14@39: " ++ Un ++ "21")
        ],
        [
            "a64-neg-r141c-catch-x16-label",
            true,
            xav_a64_w6_catch_fn("xfn_r141c15", [[bl, "rt_b_car"]], [[movz, 0, 0, 0], ['str-x', 0, 16, 0]]),
            "xfn_r141c15@37: forbidden store through static code/data label address x16"
        ]
    ].

%% Build `xav-a64-w6-catch-fn` around the protected call `bl rt_b_car` with an x9 write ahead of the prologue, so a
%% handler that reads x9 does not make the function an entry reader of a closure environment.
% local
% -spec xav_a64_r141c_x9_catch(string(), list()) -> list().
xav_a64_r141c_x9_catch(Fname, Hnd) ->
    Is = al_nth(4, al_car(al_nth(4, xav_a64_w6_catch_fn(Fname, [[bl, "rt_b_car"]], Hnd)))),
    xav_a64_dump(Fname, [al_car(Is) | al_cons([movz, 9, 0, 0], al_cdr(Is))]).

%% Positives (R141c): non-negative constants still give exact TC and frame offsets, and a handler may use the delivered
%% x0 and rewrite x9 and the callee-saved registers while pre-throw pointers it never reads stay unused.
% local
% -spec xav_a64_r141c_pos_cases() -> list().
xav_a64_r141c_pos_cases() ->
    [
        [
            "a64-pos-r141c-const-offsets",
            true,
            xav_a64_w6_framed(
                "xfn_r141cp1",
                [
                    [movz, 11, 232, 0],
                    ['add-r', 10, 28, 11],
                    ['ldr-x', 0, 10, 0],
                    [movz, 11, 16, 0],
                    ['add-r', 10, 31, 11],
                    ['str-x', 0, 10, 0],
                    [movz, 11, 8, 0],
                    ['sub-r', 10, 29, 11],
                    ['str-x', 0, 10, 0]
                ]
            )
        ],
        [
            "a64-pos-r141c-catch-handler",
            true,
            xav_a64_r141c_x9_catch(
                "xfn_r141cp2",
                [['mov-rr', 3, 0], [movz, 9, 1, 0], [movz, 19, 0, 0], ['orr-r', 0, 19, 9], ['str-x', 3, 31, 0]]
            )
        ],
        [
            "a64-pos-r141c-catch-unused-ptrs",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r141cp3",
                [['ldr-x', 1, 29, 0], ['add-i', 11, 29, 0], ['mov-rr', 12, 28], [bl, "rt_b_car"]],
                [['mov-rr', 3, 0]]
            )
        ],
        [
            "a64-pos-r141c-catch-mv-receive",
            true,
            xav_a64_w6_catch_fn(
                "xfn_r141cp4",
                [[bl, "rt_b_car"]],
                [
                    ['ldp-off', 17, 16, 28, 27],
                    ['cmp-r', 16, 29],
                    [movz, 16, 7, 0],
                    ['ccmp-i', 17, 1, 4, "eq"],
                    [csel, 1, 1, 16, "gt"],
                    ['ccmp-i', 17, 2, 4, "gt"],
                    [csel, 2, 2, 16, "gt"],
                    ['str-x', 31, 28, 224],
                    ['stp-off', 1, 2, 0, 0]
                ]
            )
        ]
    ].

%% Run all synthetic positive AArch64 fixtures under Tier A (and Tier B where marked).
% local
% -spec xav_a64_run_pos_loop(list(), list(), list(), integer()) -> {boolean(), integer(), string() | nil}.
xav_a64_run_pos_loop(Cases, RtA, RtB, Cnt) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> {values, true, Cnt, nil};
        false ->
            C = al_car(Cases),
            Nm = al_nth(0, C),
            AlsoB = al_nth(1, C),
            Dump = al_nth(2, C),
            {values, Ok1, M1, _A1, _F1, _I1} = xav_a64_verify_form_rt(Dump, RtA),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> {values, nil, Cnt, ("A64 positive failed (Tier A): " ++ Nm ++ " -> " ++ M1)};
                false -> case al_truthy(AlsoB) of
                    true -> {values, Ok2, M2, _A2, _F2, _I2} = xav_a64_verify_form_rt(Dump, RtB),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, Cnt, ("A64 positive failed (Tier B): " ++ Nm ++ " -> " ++ M2)};
                        false -> xav_a64_run_pos_loop(al_cdr(Cases), RtA, RtB, al_wrap((Cnt + 1)))
                    end;
                    false -> xav_a64_run_pos_loop(al_cdr(Cases), RtA, RtB, al_wrap((Cnt + 1)))
                end
            end
    end.

%% Run all synthetic negative AArch64 fixtures and verify every case fails with its expected substring.
% local
% -spec xav_a64_run_neg_loop(list(), list(), list(), integer()) -> {boolean(), integer(), string() | nil}.
xav_a64_run_neg_loop(Cases, RtA, RtB, Cnt) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> {values, true, Cnt, nil};
        false ->
            C = al_car(Cases),
            Nm = al_nth(0, C),
            StrictOnly = al_nth(1, C),
            Dump = al_nth(2, C),
            Want = al_nth(3, C),
            Tbls = case al_truthy(StrictOnly) of
                true -> RtB;
                false -> RtA
            end,
            {values, Ok, Msg, _A, _F, _I} = xav_a64_verify_form_rt(Dump, Tbls),
            case al_truthy(Ok) of
                true -> {values, nil, Cnt, ("A64 negative unexpectedly passed: " ++ Nm)};
                false -> case (not al_truthy(xav_str_contains_p(Msg, Want))) of
                    true -> {values, nil, Cnt, ("A64 negative wrong reason: " ++ Nm ++ " (want \"" ++ Want ++ "\", got \"" ++ Msg ++ "\")")};
                    false -> xav_a64_run_neg_loop(al_cdr(Cases), RtA, RtB, al_wrap((Cnt + 1)))
                end
            end
    end.

%% Extract the quoted Typed Alien-S module list from `(def xa-os-s-kernel-mod-src () '(...))` in `forms`.
% local
xav_a64_find_os_s_mod(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            F = al_car(Forms),
            ((is_list(F) andalso F =/= []) andalso
                (xav_list_len(F) >= 4) andalso
                (xav_air_id(al_nth(0, F)) =:= "def") andalso
                (xav_air_id(al_nth(1, F)) =:= "xa-os-s-kernel-mod-src") andalso
                al_pairp(al_nth(3, F)) andalso
                (xav_air_id(al_car(al_nth(3, F))) =:= "quote"))
        end) of
            true -> al_nth(1, al_nth(3, al_car(Forms)));
            false -> xav_a64_find_os_s_mod(al_cdr(Forms))
        end
    end.

%% Serialize a list of top-level forms into newline-separated S-expression source text.
% local
% -spec xav_a64_forms_to_src_loop(list(), list()) -> string().
xav_a64_forms_to_src_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xav_a64_forms_to_src_loop(al_cdr(Xs), ["\n" | al_cons(format_sexp(al_car(Xs)), Acc)])
    end.

%% Verify real compiled AArch64 MIR dumps of `examples/hello_pure.aln`, `examples/alien_os/os_kernel.aln`
%% (Tier B --strict-unpriv), and `tests/alien_s_os_selftest.aln` Layer-0 kernel module (Tier B --strict-unpriv).
% local
% !caps: (!fs !exec !try)
% -spec xav_a64_run_real_dumps(string(), string(), list(), list(), any()) -> {boolean(), integer(), integer(), list(), string() | nil}.
xav_a64_run_real_dumps(Comp, Td, RtA, RtB, Verbose) ->
    OsPath = "examples/alien_os/os_kernel.aln",
    SPath = "tests/alien_s_os_selftest.aln",
    HpPath = "examples/hello_pure.aln",
    OsBundle = xav_path_join(Td, "a64_os_kernel_bundle.aln"),
    SModFile = xav_path_join(Td, "a64_alien_s_os_mod.aln"),
    case (not (al_truthy(xav_file_exists_p(HpPath)) andalso
        al_truthy(xav_file_exists_p(OsPath)) andalso
        al_truthy(xav_file_exists_p(SPath)) andalso
        al_truthy(xav_file_exists_p("lib/json_scan.aln")) andalso
        al_truthy(xav_file_exists_p("lib/json.aln")) andalso
        al_truthy(xav_file_exists_p("lib/str.aln")) andalso
        al_truthy(xav_file_exists_p("lib/os_sys.aln")) andalso
        al_truthy(xav_file_exists_p("lib/os_vfs.aln")))) of
        true -> {values, nil, 0, 0, nil, "missing real AArch64 self-test source file"};
        false -> OsSrc = bytes_concat(
            [
                read_file("lib/json_scan.aln"),
                "\n",
                read_file("lib/json.aln"),
                "\n",
                read_file("lib/str.aln"),
                "\n",
                read_file("lib/os_sys.aln"),
                "\n",
                read_file("lib/os_vfs.aln"),
                "\n",
                read_file(OsPath)
            ]
        ),
        _W1 = write_file(OsBundle, OsSrc),
        SParsed = parse_lisp(read_file(SPath)),
        SMod = xav_a64_find_os_s_mod(SParsed),
        case (not (is_list(SMod) andalso SMod =/= [])) of
            true -> {values, nil, 0, 0, nil, "could not extract xa-os-s-kernel-mod-src from tests/alien_s_os_selftest.aln"};
            false ->
                _W2 = write_file(SModFile, xav_a64_forms_to_src_loop(SMod, nil)),
                {values, Ok1, M1, _A1, Mf1, Mi1} = xav_a64_verify_lisp_rt(Comp, HpPath, Td, "st_a64_hp", nil, RtA),
                case (Ok1 =:= nil orelse Ok1 =:= []) of
                    true -> {values, nil, 0, 0, nil, ("A64 real dump hello_pure -O1 failed: " ++ M1)};
                    false ->
                        {values, Ok2, M2, _A2, Mf2, Mi2} = xav_a64_verify_lisp_rt(Comp, OsBundle, Td, "st_a64_os_o1", nil, RtB),
                        case (Ok2 =:= nil orelse Ok2 =:= []) of
                            true -> {values, nil, 0, 0, nil, ("A64 real dump os_kernel -O1 (--strict-unpriv) failed: " ++ M2)};
                            false ->
                                {values, Ok3, M3, _A3, Mf3, Mi3} = xav_a64_verify_lisp_rt(Comp, OsBundle, Td, "st_a64_os_o2", true, RtB),
                                case (Ok3 =:= nil orelse Ok3 =:= []) of
                                    true -> {values, nil, 0, 0, nil, ("A64 real dump os_kernel -O2 (--strict-unpriv) failed: " ++ M3)};
                                    false ->
                                        {values, Ok4, M4, _A4, Mf4, Mi4} = xav_a64_verify_s_lisp_rt(Comp, SModFile, Td, "st_a64_s_os", RtB),
                                        case (Ok4 =:= nil orelse Ok4 =:= []) of
                                            true -> {values, nil, 0, 0, nil, ("A64 real dump alien_s_os_selftest (--strict-unpriv) failed: " ++ M4)};
                                            false ->
                                                TotF = al_wrap((Mf1 + al_wrap((Mf2 + al_wrap((Mf3 + Mf4)))))),
                                                TotI = al_wrap((Mi1 + al_wrap((Mi2 + al_wrap((Mi3 + Mi4)))))),
                                                Logs = case al_truthy(Verbose) of
                                                    true ->
                                                        [
                                                            ("  [OK] A64 hello_pure -O1: fns=" ++ al_str(Mf1) ++ " insts=" ++ al_str(Mi1)),
                                                            ("  [OK] A64 os_kernel -O1 (--strict-unpriv): fns=" ++ al_str(Mf2) ++ " insts=" ++ al_str(Mi2)),
                                                            ("  [OK] A64 os_kernel -O2 (--strict-unpriv): fns=" ++ al_str(Mf3) ++ " insts=" ++ al_str(Mi3)),
                                                            ("  [OK] A64 alien_s_os_selftest (--strict-unpriv): fns=" ++ al_str(Mf4) ++ " insts=" ++ al_str(Mi4))
                                                        ];
                                                    false -> nil
                                                end,
                                                {values, true, TotF, TotI, Logs, nil}
                                        end
                                end
                        end
                end
        end
    end.

%% AArch64 negative cases refusing the x86-64-only raw-pointer vector scratch helpers (direct `bl` and `adr-lbl`).
% local
% -spec xav_a64_neg_vscr_cases() -> list().
xav_a64_neg_vscr_cases() ->
    [
        [
            "a64-neg-vscr-fma-v2f64",
            true,
            xav_a64_w6_framed("xfn_a64vscr1", [['add-i', 0, 29, 0], [bl, "rt_fma_soft_v2f64"], [movz, 0, 7, 0]]),
            "x86-64-only scratch helper on AArch64: rt_fma_soft_v2f64"
        ],
        [
            "a64-neg-vscr-fma-v4f32",
            true,
            xav_a64_w6_framed("xfn_a64vscr2", [['add-i', 0, 29, 0], [bl, "rt_fma_soft_v4f32"], [movz, 0, 7, 0]]),
            "x86-64-only scratch helper on AArch64: rt_fma_soft_v4f32"
        ],
        [
            "a64-neg-vscr-f16-narrow",
            true,
            xav_a64_w6_framed("xfn_a64vscr3", [['mov-rr', 0, 28], [bl, "rt_f16_narrow_v"], [movz, 0, 7, 0]]),
            "x86-64-only scratch helper on AArch64: rt_f16_narrow_v"
        ],
        [
            "a64-neg-vscr-f16-widen",
            true,
            xav_a64_w6_framed(
                "xfn_a64vscr4",
                [['add-i', 0, 29, 0], [movz, 1, 999, 0], [bl, "rt_f16_widen_v"], [movz, 0, 7, 0]]
            ),
            "x86-64-only scratch helper on AArch64: rt_f16_widen_v"
        ],
        [
            "a64-neg-vscr-adr-lbl",
            true,
            xav_a64_w6_framed("xfn_a64vscr5", [['adr-lbl', 10, "rt_fma_soft_v2f64"], [movz, 0, 7, 0]]),
            "forbidden adr-lbl of runtime data or internal label: rt_fma_soft_v2f64"
        ],
        [
            "a64-neg-x64-wr-slow",
            true,
            xav_a64_w6_framed("xfn_a64wrs1", [[bl, "rt_x64_wr_slow"], [movz, 0, 7, 0]]),
            "x86-64-only helper on AArch64: rt_x64_wr_slow"
        ],
        [
            "a64-neg-x64-wr-slow-adr-lbl",
            true,
            xav_a64_w6_framed("xfn_a64wrs2", [['adr-lbl', 10, "rt_x64_wr_slow"], [movz, 0, 7, 0]]),
            "forbidden adr-lbl of runtime data or internal label: rt_x64_wr_slow"
        ]
    ].

%% Synthetic AArch64 CT-verifier SIMD taint cases: secret in vn (pos 3) or vm (pos 4) must taint public vd (pos 2)
%% through v-smin/v-smax/v-sub/v-and and trip the cbz sink, and v-fsub must reject a secret operand as an FP sink.
% local
% -spec xav_a64_ct_simd_cases() -> list().
xav_a64_ct_simd_cases() ->
    [
        [
            "a64-ct-v-smin-vn",
            "xfn_ct_smin1",
            "secret",
            [
                [lbl, "xfn_ct_smin1"],
                ['fmov-dx', 1, 0],
                ['v-movi0', 2],
                ['v-movi0', 3],
                ['v-smin', s4, 3, 1, 2],
                ['fmov-xd', 2, 3],
                [cbz, 2, ".L1"],
                [lbl, ".L1"],
                [ret]
            ]
        ],
        [
            "a64-ct-v-smin-vm",
            "xfn_ct_smin2",
            "secret",
            [
                [lbl, "xfn_ct_smin2"],
                ['fmov-dx', 1, 0],
                ['v-movi0', 2],
                ['v-movi0', 3],
                ['v-smin', s4, 3, 2, 1],
                ['fmov-xd', 2, 3],
                [cbz, 2, ".L1"],
                [lbl, ".L1"],
                [ret]
            ]
        ],
        [
            "a64-ct-v-smax-vn",
            "xfn_ct_smax1",
            "secret",
            [
                [lbl, "xfn_ct_smax1"],
                ['fmov-dx', 1, 0],
                ['v-movi0', 2],
                ['v-movi0', 3],
                ['v-smax', s4, 3, 1, 2],
                ['fmov-xd', 2, 3],
                [cbz, 2, ".L1"],
                [lbl, ".L1"],
                [ret]
            ]
        ],
        [
            "a64-ct-v-smax-vm",
            "xfn_ct_smax2",
            "secret",
            [
                [lbl, "xfn_ct_smax2"],
                ['fmov-dx', 1, 0],
                ['v-movi0', 2],
                ['v-movi0', 3],
                ['v-smax', s4, 3, 2, 1],
                ['fmov-xd', 2, 3],
                [cbz, 2, ".L1"],
                [lbl, ".L1"],
                [ret]
            ]
        ],
        [
            "a64-ct-v-sub-vn",
            "xfn_ct_sub1",
            "secret",
            [
                [lbl, "xfn_ct_sub1"],
                ['fmov-dx', 1, 0],
                ['v-movi0', 2],
                ['v-movi0', 3],
                ['v-sub', s4, 3, 1, 2],
                ['fmov-xd', 2, 3],
                [cbz, 2, ".L1"],
                [lbl, ".L1"],
                [ret]
            ]
        ],
        [
            "a64-ct-v-sub-vm",
            "xfn_ct_sub2",
            "secret",
            [
                [lbl, "xfn_ct_sub2"],
                ['fmov-dx', 1, 0],
                ['v-movi0', 2],
                ['v-movi0', 3],
                ['v-sub', s4, 3, 2, 1],
                ['fmov-xd', 2, 3],
                [cbz, 2, ".L1"],
                [lbl, ".L1"],
                [ret]
            ]
        ],
        [
            "a64-ct-v-and-vn",
            "xfn_ct_and1",
            "secret",
            [
                [lbl, "xfn_ct_and1"],
                ['fmov-dx', 1, 0],
                ['v-movi0', 2],
                ['v-movi0', 3],
                ['v-and', b16, 3, 1, 2],
                ['fmov-xd', 2, 3],
                [cbz, 2, ".L1"],
                [lbl, ".L1"],
                [ret]
            ]
        ],
        [
            "a64-ct-v-and-vm",
            "xfn_ct_and2",
            "secret",
            [
                [lbl, "xfn_ct_and2"],
                ['fmov-dx', 1, 0],
                ['v-movi0', 2],
                ['v-movi0', 3],
                ['v-and', b16, 3, 2, 1],
                ['fmov-xd', 2, 3],
                [cbz, 2, ".L1"],
                [lbl, ".L1"],
                [ret]
            ]
        ],
        [
            "a64-ct-v-fsub-fp-sink",
            "xfn_ct_fsub1",
            "floating-point MIR opcode v-fsub",
            [
                [lbl, "xfn_ct_fsub1"],
                ['fmov-dx', 1, 0],
                ['v-movi0', 2],
                ['v-movi0', 3],
                ['v-fsub', s4, 3, 1, 2],
                [ret]
            ]
        ]
    ].

%% Run every AArch64 CT SIMD taint case via `xcb-check-mir`, asserting each rejects with its expected violation substring.
% local
% -spec xav_a64_run_ct_simd_loop(list(), list(), integer()) -> {boolean(), integer(), string() | nil}.
xav_a64_run_ct_simd_loop(Cases, RtA, Cnt) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> {values, true, Cnt, nil};
        false ->
            C = al_car(Cases),
            Nm = al_nth(0, C),
            Lbl = al_nth(1, C),
            Want = al_nth(2, C),
            Insts = al_nth(3, C),
            Mir = [[Lbl, 0, 0, true, Insts]],
            {values, Ok, Msg, Viols} = xcb_check_mir(nil, Mir, Lbl, [0], #{}, nil, RtA, "a64"),
            Joined = bytes_concat(xav_list_fold(fun(Acc, V) -> [al_str(V) | al_cons(" ", Acc)] end, nil, Viols)),
            case al_truthy(Ok) of
                true -> {values, nil, Cnt, ("A64 CT SIMD negative unexpectedly passed: " ++ Nm)};
                false -> case (not al_truthy(xav_str_contains_p(Joined, Want))) of
                    true -> {values, nil, Cnt, ("A64 CT SIMD wrong reason: " ++ Nm ++ " (want \"" ++ Want ++ "\", got \"" ++ Joined ++ "\" / " ++ Msg ++ ")")};
                    false -> xav_a64_run_ct_simd_loop(al_cdr(Cases), RtA, al_wrap((Cnt + 1)))
                end
            end
    end.

%% Positive A64-W2 D4a fixtures: fixed-op TTBR0_EL1, TLBI ASIDE1IS/VAE1IS, DAIFSet/Clr #2, SGI, CNTVCT in non-strict mode.
% local
% -spec xav_a64_w2_d4a_pos_cases() -> list().
xav_a64_w2_d4a_pos_cases() ->
    [
        [
            "a64-pos-d4a-ttbr0",
            nil,
            xav_a64_dump(
                "xfn_a64w2p1",
                [[lbl, "xfn_a64w2p1"], ['mrs-sysreg', 1, 16640], ['msr-sysreg', 0, 16640], [isb], [ret]]
            )
        ],
        [
            "a64-pos-d4a-tlbi-asid",
            nil,
            xav_a64_dump(
                "xfn_a64w2p2",
                [[lbl, "xfn_a64w2p2"], ['dsb-ishst'], ['tlbi-aside1is', 0], ['dsb-ish'], [isb], [ret]]
            )
        ],
        [
            "a64-pos-d4a-tlbi-va",
            nil,
            xav_a64_dump(
                "xfn_a64w2p3",
                [[lbl, "xfn_a64w2p3"], ['dsb-ishst'], ['tlbi-vae1is', 0], ['dsb-ish'], [isb], [ret]]
            )
        ],
        [
            "a64-pos-d4a-daif-irq",
            nil,
            xav_a64_dump("xfn_a64w2p4", [[lbl, "xfn_a64w2p4"], ['msr-daifset', 2], ['msr-daifclr', 2], [ret]])
        ],
        [
            "a64-pos-d4a-sgi-cntvct",
            nil,
            xav_a64_dump(
                "xfn_a64w2p5",
                [
                    [lbl, "xfn_a64w2p5"],
                    ['mrs-sysreg', 0, 24322],
                    ['dsb-ishst'],
                    ['msr-sysreg', 1, 18013],
                    [isb],
                    [ret]
                ]
            )
        ]
    ].

%% Negative A64-W2 D4a fixtures: operand/allowlist checks in non-strict mode and strict rejection (reachable + dead).
% local
% -spec xav_a64_w2_d4a_neg_cases() -> list().
xav_a64_w2_d4a_neg_cases() ->
    Sp = "forbidden privileged/system instruction under --strict-unpriv: ",
    [
        [
            "a64-neg-d4a-strict-tlbi-asid",
            true,
            xav_a64_dump("xfn_a64w2n1", [[lbl, "xfn_a64w2n1"], ['tlbi-aside1is', 0], [ret]]),
            ("xfn_a64w2n1@1: " ++ Sp ++ "tlbi-aside1is")
        ],
        [
            "a64-neg-d4a-strict-tlbi-va",
            true,
            xav_a64_dump("xfn_a64w2n2", [[lbl, "xfn_a64w2n2"], ['tlbi-vae1is', 0], [ret]]),
            ("xfn_a64w2n2@1: " ++ Sp ++ "tlbi-vae1is")
        ],
        [
            "a64-neg-d4a-strict-daifset",
            true,
            xav_a64_dump("xfn_a64w2n3", [[lbl, "xfn_a64w2n3"], ['msr-daifset', 2], [ret]]),
            ("xfn_a64w2n3@1: " ++ Sp ++ "msr-daifset")
        ],
        [
            "a64-neg-d4a-strict-daifclr",
            true,
            xav_a64_dump("xfn_a64w2n4", [[lbl, "xfn_a64w2n4"], ['msr-daifclr', 2], [ret]]),
            ("xfn_a64w2n4@1: " ++ Sp ++ "msr-daifclr")
        ],
        [
            "a64-neg-d4a-strict-dead-tlbi",
            true,
            xav_a64_dump("xfn_a64w2n5", [[lbl, "xfn_a64w2n5"], [movz, 0, 1, 0], [ret], ['tlbi-aside1is', 0]]),
            ("xfn_a64w2n5@3: " ++ Sp ++ "tlbi-aside1is")
        ],
        [
            "a64-neg-d4a-strict-dead-daif",
            true,
            xav_a64_dump("xfn_a64w2n6", [[lbl, "xfn_a64w2n6"], [movz, 0, 1, 0], [ret], ['msr-daifclr', 2]]),
            ("xfn_a64w2n6@3: " ++ Sp ++ "msr-daifclr")
        ],
        [
            "a64-neg-d4a-strict-ttbr0",
            true,
            xav_a64_dump("xfn_a64w2n7", [[lbl, "xfn_a64w2n7"], ['msr-sysreg', 0, 16640], [ret]]),
            ("xfn_a64w2n7@1: " ++ Sp ++ "msr-sysreg")
        ],
        [
            "a64-neg-d4a-tlbi-asid-x28",
            nil,
            xav_a64_dump("xfn_a64w2n8", [[lbl, "xfn_a64w2n8"], ['tlbi-aside1is', 28], [ret]]),
            "forbidden tlbi-aside1is from x28"
        ],
        [
            "a64-neg-d4a-tlbi-asid-badreg",
            nil,
            xav_a64_dump("xfn_a64w2n9", [[lbl, "xfn_a64w2n9"], ['tlbi-aside1is', 31], [ret]]),
            "invalid tlbi-aside1is register operand"
        ],
        [
            "a64-neg-d4a-tlbi-va-x28",
            nil,
            xav_a64_dump("xfn_a64w2n10", [[lbl, "xfn_a64w2n10"], ['tlbi-vae1is', 28], [ret]]),
            "forbidden tlbi-vae1is from x28"
        ],
        [
            "a64-neg-d4a-daifset-imm15",
            nil,
            xav_a64_dump("xfn_a64w2n11", [[lbl, "xfn_a64w2n11"], ['msr-daifset', 15], [ret]]),
            "disallowed msr-daifset immediate (only #2 IRQ mask allowed): 15"
        ],
        [
            "a64-neg-d4a-daifclr-imm0",
            nil,
            xav_a64_dump("xfn_a64w2n12", [[lbl, "xfn_a64w2n12"], ['msr-daifclr', 0], [ret]]),
            "disallowed msr-daifclr immediate (only #2 IRQ mask allowed): 0"
        ],
        [
            "a64-neg-d4a-daifset-oob",
            nil,
            xav_a64_dump("xfn_a64w2n13", [[lbl, "xfn_a64w2n13"], ['msr-daifset', 16], [ret]]),
            "invalid msr-daifset immediate"
        ],
        [
            "a64-neg-d4a-ttbr0-x28",
            nil,
            xav_a64_dump("xfn_a64w2n14", [[lbl, "xfn_a64w2n14"], ['msr-sysreg', 28, 16640], [ret]]),
            "forbidden msr-sysreg from x28"
        ],
        [
            "a64-neg-d4a-tlbi-asid-tc-derived",
            nil,
            xav_a64_dump(
                "xfn_a64w2n15",
                [[lbl, "xfn_a64w2n15"], ['mov-rr', 0, 28], ['tlbi-aside1is', 0], [ret]]
            ),
            "forbidden tlbi-aside1is from TC/unknown pointer x0"
        ],
        [
            "a64-neg-d4a-tlbi-va-tc-derived",
            nil,
            xav_a64_dump(
                "xfn_a64w2n16",
                [[lbl, "xfn_a64w2n16"], ['add-i', 0, 28, 16], ['tlbi-vae1is', 0], [ret]]
            ),
            "forbidden tlbi-vae1is from TC/unknown pointer x0"
        ],
        [
            "a64-neg-d4a-ttbr0-tc-derived",
            nil,
            xav_a64_dump(
                "xfn_a64w2n17",
                [[lbl, "xfn_a64w2n17"], ['mov-rr', 0, 28], ['msr-sysreg', 0, 16640], [ret]]
            ),
            "forbidden msr-sysreg from TC/unknown pointer x0"
        ],
        [
            "a64-neg-d4a-ttbr0-unk-derived",
            nil,
            xav_a64_dump(
                "xfn_a64w2n18",
                [[lbl, "xfn_a64w2n18"], ['add-r', 0, 28, 1], ['msr-sysreg', 0, 16640], [ret]]
            ),
            "forbidden msr-sysreg from TC/unknown pointer x0"
        ]
    ].

%% Positive R181b fixtures: valid 32-bit unsigned division `udiv32` accepted under both Tier A and `--strict-unpriv`.
% local
% -spec xav_a64_r181b_pos_cases() -> list().
xav_a64_r181b_pos_cases() ->
    [
        [
            "a64-pos-r181b-udiv32",
            true,
            xav_a64_dump("xfn_r181bp1", [[lbl, "xfn_r181bp1"], [movz, 1, 7, 0], [udiv32, 0, 0, 1], [ret]])
        ]
    ].

%% Negative R181b fixtures: unreachable dead-block D4a privileged ops rejected under `--strict-unpriv` (single and
%% multi-function dumps) and `udiv32` operand, reserved-reg, pointer-taint, static-label-taint, and closure-eligibility checks.
% local
% -spec xav_a64_neg_r181b_cases() -> list().
xav_a64_neg_r181b_cases() ->
    Sp = "forbidden privileged/system instruction under --strict-unpriv: ",
    [
        [
            "a64-neg-r181b-dead-hvc",
            true,
            xav_a64_dump("xfn_r181b01", [[lbl, "xfn_r181b01"], [movz, 0, 7, 0], [ret], [hvc, 0]]),
            ("xfn_r181b01@3: " ++ Sp ++ "hvc")
        ],
        [
            "a64-neg-r181b-dead-smc",
            true,
            xav_a64_dump("xfn_r181b02", [[lbl, "xfn_r181b02"], [movz, 0, 7, 0], [ret], [smc, 0]]),
            ("xfn_r181b02@3: " ++ Sp ++ "smc")
        ],
        [
            "a64-neg-r181b-dead-wfi",
            true,
            xav_a64_dump("xfn_r181b03", [[lbl, "xfn_r181b03"], [movz, 0, 7, 0], [ret], [wfi]]),
            ("xfn_r181b03@3: " ++ Sp ++ "wfi")
        ],
        [
            "a64-neg-r181b-dead-mrs",
            true,
            xav_a64_dump(
                "xfn_r181b04",
                [[lbl, "xfn_r181b04"], [movz, 0, 7, 0], [ret], ['mrs-sysreg', 0, 24322]]
            ),
            ("xfn_r181b04@3: " ++ Sp ++ "mrs-sysreg")
        ],
        [
            "a64-neg-r181b-dead-msr",
            true,
            xav_a64_dump(
                "xfn_r181b05",
                [[lbl, "xfn_r181b05"], [movz, 0, 7, 0], [ret], ['msr-sysreg', 0, 24345]]
            ),
            ("xfn_r181b05@3: " ++ Sp ++ "msr-sysreg")
        ],
        [
            "a64-neg-r181b-dead-dc-cvac",
            true,
            xav_a64_dump("xfn_r181b06", [[lbl, "xfn_r181b06"], [movz, 0, 7, 0], [ret], ['dc-cvac', 0]]),
            ("xfn_r181b06@3: " ++ Sp ++ "dc-cvac")
        ],
        [
            "a64-neg-r181b-dead-dc-civac",
            true,
            xav_a64_dump("xfn_r181b07", [[lbl, "xfn_r181b07"], [movz, 0, 7, 0], [ret], ['dc-civac', 0]]),
            ("xfn_r181b07@3: " ++ Sp ++ "dc-civac")
        ],
        [
            "a64-neg-r181b-dead-dc-ivac",
            true,
            xav_a64_dump("xfn_r181b08", [[lbl, "xfn_r181b08"], [movz, 0, 7, 0], [ret], ['dc-ivac', 0]]),
            ("xfn_r181b08@3: " ++ Sp ++ "dc-ivac")
        ],
        [
            "a64-neg-r181b-dead-ic-ivau",
            true,
            xav_a64_dump("xfn_r181b09", [[lbl, "xfn_r181b09"], [movz, 0, 7, 0], [ret], ['ic-ivau', 0]]),
            ("xfn_r181b09@3: " ++ Sp ++ "ic-ivau")
        ],
        [
            "a64-neg-r181b-dead-multifn-hvc",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_r181b10a", 0, 32, true, [[lbl, "xfn_r181b10a"], [movz, 0, 7, 0], [ret]]],
                    [
                        "xfn_r181b10b",
                        0,
                        32,
                        true,
                        [[lbl, "xfn_r181b10b"], [movz, 0, 7, 0], [ret], [hvc, 0], [smc, 0], [wfi]]
                    ]
                ]
            ],
            ("xfn_r181b10b@3: " ++ Sp ++ "hvc")
        ],
        [
            "a64-neg-r181b-udiv32-ptr-taint",
            true,
            xav_a64_dump("xfn_r181b11", [[lbl, "xfn_r181b11"], [movz, 1, 2, 0], [udiv32, 0, 28, 1], [ret]]),
            "xfn_r181b11@3: ret returns a frame/stack/TC pointer in x0"
        ],
        [
            "a64-neg-r181b-udiv32-rm-ptr-taint",
            true,
            xav_a64_dump("xfn_r181b16", [[lbl, "xfn_r181b16"], [movz, 1, 2, 0], [udiv32, 0, 1, 28], [ret]]),
            "xfn_r181b16@3: ret returns a frame/stack/TC pointer in x0"
        ],
        [
            "a64-neg-r181b-udiv32-sa-taint",
            true,
            xav_a64_dump(
                "xfn_r181b12",
                [
                    [lbl, "xfn_r181b12"],
                    ['adr-lbl', 2, "xglb_u32"],
                    [movz, 1, 2, 0],
                    [udiv32, 2, 2, 1],
                    ['str-x', 0, 2, 0],
                    [ret]
                ]
            ),
            "xfn_r181b12@4: forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-r181b-udiv32-forged-clo",
            true,
            xav_a64_w6_clo_call("xfn_r181b13", [[movz, 1, 2, 0], [udiv32, 0, 0, 1]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-r181b-udiv32-bad-reg",
            true,
            xav_a64_dump("xfn_r181b14", [[lbl, "xfn_r181b14"], [udiv32, 0, 32, 1], [ret]]),
            "xfn_r181b14@1: invalid 3-reg operand"
        ],
        [
            "a64-neg-r181b-udiv32-x18",
            true,
            xav_a64_dump("xfn_r181b15", [[lbl, "xfn_r181b15"], [udiv32, 18, 0, 1], [ret]]),
            "xfn_r181b15@1: forbidden write to platform register x18"
        ]
    ].

%% Negative AArch64 fixtures: inter-procedural live-in argument-mask leaks across `bl` and tail `b`,
%% call-clobbered dead argument leaks into user callees, and `raw-mv` `ret` returning a call-clobbered dead `x1`.
% local
% -spec xav_a64_neg_m8_interproc_cases() -> list().
xav_a64_neg_m8_interproc_cases() ->
    CalleeX1 = ["xfn_m8_c1", 0, 0, nil, [[lbl, "xfn_m8_c1"], ['mov-rr', 0, 1], [ret]]],
    CalleeX2 = ["xfn_m8_c2", 0, 0, nil, [[lbl, "xfn_m8_c2"], ['mov-rr', 0, 2], [ret]]],
    Clob = ["xfn_m8_w", 0, 0, nil, [[lbl, "xfn_m8_w"], [movz, 0, 8, 0], [ret]]],
    [
        [
            "a64-neg-m8-interproc-bl-ptr",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_m8_01",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_m8_01"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 8, 0],
                            ['mov-rr', 1, 29],
                            [bl, "xfn_m8_c1"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    CalleeX1
                ]
            ],
            "frame/stack/TC pointer passed in x1 to xfn_m8_c1"
        ],
        [
            "a64-neg-m8-interproc-tail-b-ptr",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    ["xfn_m8_02", 0, 0, nil, [[lbl, "xfn_m8_02"], [movz, 0, 8, 0], ['mov-rr', 2, 28], [b, "xfn_m8_c2"]]],
                    CalleeX2
                ]
            ],
            "frame/stack/TC pointer passed in x2 to xfn_m8_c2"
        ],
        [
            "a64-neg-m8-interproc-bl-cd",
            true,
            [
                'xa-air-a64-mir-dump',
                "a64-test",
                nil,
                nil,
                [
                    [
                        "xfn_m8_03",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_m8_03"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [movz, 0, 8, 0],
                            [bl, "xfn_m8_w"],
                            ['mov-rr', 1, 3],
                            [bl, "xfn_m8_c1"],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ]
                    ],
                    Clob,
                    CalleeX1
                ]
            ],
            "call-clobbered dead register passed in x1 to xfn_m8_c1"
        ],
        [
            "a64-neg-m8-raw-mv-ret-cd",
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
                        rmv_leak,
                        nil,
                        '->',
                        [val, val],
                        [attrs, 'raw-mv', 'closed-world'],
                        [
                            block,
                            entry,
                            nil,
                            ['=', [v0, val], ['h.const', [i, 1]]],
                            ['=', [v1, val], ['h.const', [i, 2]]],
                            [ret, v0, v1]
                        ]
                    ],
                    [
                        func,
                        helper,
                        nil,
                        '->',
                        [val],
                        [attrs, 'loop-opt'],
                        [block, entry, nil, ['=', [v0, val], ['h.const', [i, 1]]], [ret, v0]]
                    ]
                ],
                [
                    [
                        "xfn_m8_04",
                        0,
                        16,
                        nil,
                        [
                            [lbl, "xfn_m8_04"],
                            ['stp-pre', 29, 30, 31, -2],
                            ['mov-rr', 29, 31],
                            [bl, "xfn_m8_w"],
                            [movz, 0, 8, 0],
                            ['ldp-post', 29, 30, 31, 2],
                            [ret]
                        ],
                        nil,
                        [
                            ev,
                            1,
                            ['air-fn', "rmv_leak"],
                            [
                                'tier2-v1',
                                [sig, [params], [rets, val, val], ['raw-mv']],
                                [layout],
                                0,
                                0,
                                ['entry-copy', 0, 0],
                                [calls]
                            ]
                        ]
                    ],
                    Clob
                ]
            ],
            "ret returns a call-clobbered dead register in x1"
        ],
        [
            "a64-neg-rt-clo-name-adr",
            true,
            xav_a64_dump(
                "xfn_a64_rtclonm1",
                [
                    [lbl, "xfn_a64_rtclonm1"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "rt_clo_name", 4],
                    [movz, 1, 0, 0],
                    [bl, "rt_call_clo"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden adr-lbl of runtime data or internal label: rt_clo_name"
        ],
        [
            "a64-neg-rt-clo-name-table-blr",
            true,
            xav_a64_dump(
                "xfn_a64_rtclonm2",
                [
                    [lbl, "xfn_a64_rtclonm2"],
                    ['stp-pre', 29, 30, 31, -2],
                    ['mov-rr', 29, 31],
                    ['adr-lbl-add', 0, "rt_clo_name_in_table", 4],
                    ['and-bm', 17, 0, 0, 2],
                    ['cmp-i', 17, 4],
                    [bcond, "ne", ".Lerr"],
                    ['mov-rr', 9, 0],
                    ['ldur-x', 16, 0, 4],
                    [blr, 16],
                    [lbl, ".Lerr"],
                    ['mov-rr', 31, 29],
                    ['ldp-post', 29, 30, 31, 2],
                    [ret]
                ]
            ),
            "forbidden adr-lbl of runtime data or internal label: rt_clo_name_in_table"
        ]
    ].

%% Build a minimal x86-64 MIR dump wrapping `insts` under `xfn_fsp`.
% local
% -spec xav_fs_x64_dump(list()) -> list().
xav_fs_x64_dump(Insts) ->
    ['xa-air-mir-dump', "fs-x64", nil, nil, [["xfn_fsp", 0, 0, true, al_cons([0, "xfn_fsp"], Insts)]]].

%% Build a minimal versioned AArch64 `-v2` MIR dump wrapping `insts` under `leaf_fsa`.
% local
% -spec xav_fs_a64_v2_dump(list()) -> list().
xav_fs_a64_v2_dump(Insts) ->
    [
        'xa-air-a64-mir-dump-v2',
        "a64-alien-s",
        nil,
        nil,
        [
            [
                "leaf_fsa",
                0,
                32,
                true,
                al_cons([lbl, "leaf_fsa"], Insts),
                nil,
                [ev, 1, ['csp-v1', 0, -1, [imap], [def], [use], [calls]]]
            ]
        ]
    ].

%% Verify every `(label dump want-ok substr)` row in `rows` using `xav-verify-dump-form-bound-rt` with `rt-tbls`, `req-arch`, and `fs-p`.
% local
% -spec xav_fs_run_rows(list(), list(), any(), boolean()) -> string() | nil.
xav_fs_run_rows(Rows, RtTbls, ReqArch, FsP) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false ->
            R = al_car(Rows),
            Lbl = al_nth(0, R),
            Dump = al_nth(1, R),
            WantOk = al_nth(2, R),
            SubS = al_nth(3, R),
            {values, Ok, Msg, _Af, _Mf, _Mi} = xav_verify_dump_form_bound_rt(Dump, RtTbls, ReqArch, FsP),
            case (al_truthy(WantOk) andalso (not al_truthy(Ok))) of
                true -> ("fs-irv positive failed [" ++ Lbl ++ "]: " ++ Msg);
                false -> case ((not al_truthy(WantOk)) andalso al_truthy(Ok)) of
                    true -> ("fs-irv negative unexpectedly passed [" ++ Lbl ++ "]");
                    false -> case ((not al_truthy(WantOk)) andalso
                        is_list(SubS) andalso
                        (not al_truthy(xav_str_contains_p(Msg, SubS)))) of
                        true -> ("fs-irv negative wrong msg [" ++ Lbl ++ "]: got '" ++ Msg ++ "' expected '" ++ SubS ++ "'");
                        false -> xav_fs_run_rows(al_cdr(Rows), RtTbls, ReqArch, FsP)
                    end
                end
            end
    end.

%% Check every x86-64 0-arg privileged opcode in `ops` fails under `rt-b` and passes under `rt-bp`.
% local
% -spec xav_fs_check_x64_ops(list(), list(), list()) -> string() | nil.
xav_fs_check_x64_ops(Ops, RtB, RtBp) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            Op = al_car(Ops),
            D = xav_fs_x64_dump([[Op], [4, 0, 7], [21]]),
            {values, Ok1, _M1, _A1, _F1, _I1} = xav_verify_air_form_rt(D, RtB),
            {values, Ok2, M2, _A2, _F2, _I2} = xav_verify_air_form_rt(D, RtBp),
            case al_truthy(Ok1) of
                true -> ("fs-irv x64 op " ++ al_str(Op) ++ " unexpectedly passed --strict-unpriv");
                false -> case (not al_truthy(Ok2)) of
                    true -> ("fs-irv x64 op " ++ al_str(Op) ++ " failed --strict-unpriv --allow-priv-isa: " ++ M2);
                    false -> xav_fs_check_x64_ops(al_cdr(Ops), RtB, RtBp)
                end
            end
    end.

%% Test x86-64 `--strict-unpriv` vs `--strict-unpriv --allow-priv-isa` allowlist and negative security boundaries.
% local
% -spec xav_fs_test_x64_priv_isa(list(), list()) -> string() | nil.
xav_fs_test_x64_priv_isa(RtB, RtBp) ->
    E0 = xav_fs_check_x64_ops([227, 228, 229, 230, 231, 232, 233, 234, 237], RtB, RtBp),
    case (not (E0 =:= nil orelse E0 =:= [])) of
        true -> E0;
        false ->
            xav_fs_run_rows(
                [
                    ["x64-pos-rdtsc", xav_fs_x64_dump([[68], [4, 0, 7], [21]]), true, nil],
                    [
                        "x64-pos-cpuid",
                        xav_fs_x64_dump([[18, 3], [4, 0, 0], [4, 1, 0], [103], [19, 3], [4, 0, 7], [21]]),
                        true,
                        nil
                    ],
                    [
                        "x64-pos-cpuid-slot-reuse",
                        xav_fs_x64_dump(
                            [
                                [18, 5],
                                [1, 5, 4],
                                [20, 0],
                                [12, 4, 48],
                                [3, 5, -32, 3],
                                [4, 0, 0],
                                [4, 1, 0],
                                [103],
                                [2, 3, 5, -32],
                                [3, 5, -32, 1],
                                [4, 0, 7],
                                [1, 4, 5],
                                [19, 5],
                                [21]
                            ]
                        ),
                        true,
                        nil
                    ],
                    [
                        "x64-neg-cpuid-clobber-after-restore",
                        xav_fs_x64_dump(
                            [
                                [18, 5],
                                [1, 5, 4],
                                [20, 0],
                                [12, 4, 48],
                                [3, 5, -32, 3],
                                [4, 0, 0],
                                [4, 1, 0],
                                [103],
                                [2, 3, 5, -32],
                                [4, 3, 1],
                                [4, 0, 7],
                                [1, 4, 5],
                                [19, 5],
                                [21]
                            ]
                        ),
                        nil,
                        "unsaved callee-saved reg rbx"
                    ],
                    ["x64-pos-rdrand", xav_fs_x64_dump([[235, 0], [4, 0, 7], [21]]), true, nil],
                    ["x64-pos-rdseed", xav_fs_x64_dump([[236, 0], [4, 0, 7], [21]]), true, nil],
                    ["x64-neg-syscall", xav_fs_x64_dump([[53], [4, 0, 7], [21]]), nil, "forbidden raw syscall"],
                    ["x64-neg-rdgsbase", xav_fs_x64_dump([[177, 0], [4, 0, 7], [21]]), nil, "forbidden rdgsbase"],
                    ["x64-neg-wrgsbase", xav_fs_x64_dump([[178, 0], [4, 0, 7], [21]]), nil, "forbidden wrgsbase"],
                    [
                        "x64-neg-ind-call",
                        xav_fs_x64_dump([[18, 5], [1, 5, 4], [20, 0], [59, 0], [1, 4, 5], [19, 5], [21]]),
                        nil,
                        "call"
                    ],
                    ["x64-neg-ind-jmp", xav_fs_x64_dump([[60, 0]]), nil, "jmp"],
                    ["x64-neg-gs-write", xav_fs_x64_dump([[71, 0, 0], [4, 0, 7], [21]]), nil, "gs:"],
                    [
                        "x64-neg-rt-ffi",
                        xav_fs_x64_dump([[18, 5], [1, 5, 4], [20, 0], [12, 4, 8], [9, "rt_b_ffi_call"], [4, 0, 7], [1, 4, 5], [19, 5], [21]]),
                        nil,
                        "rt_b_ffi_call"
                    ],
                    [
                        "x64-neg-rt-io",
                        xav_fs_x64_dump(
                            [
                                [18, 5],
                                [1, 5, 4],
                                [20, 0],
                                [12, 4, 8],
                                [9, "rt_b_read_file"],
                                [4, 0, 7],
                                [1, 4, 5],
                                [19, 5],
                                [21]
                            ]
                        ),
                        nil,
                        "rt_b_read_file"
                    ],
                    [
                        "x64-neg-rt-fd-open",
                        xav_fs_x64_dump([[18, 5], [1, 5, 4], [20, 0], [12, 4, 8], [9, "rt_b_fd_open"], [4, 0, 7], [1, 4, 5], [19, 5], [21]]),
                        nil,
                        "rt_b_fd_open"
                    ],
                    [
                        "x64-neg-cross-unit",
                        xav_fs_x64_dump([[18, 5], [1, 5, 4], [20, 0], [12, 4, 8], [9, "xfn_ext_other"], [4, 0, 7], [1, 4, 5], [19, 5], [21]]),
                        nil,
                        "cross-unit"
                    ],
                    ["x64-neg-cpuid-rbx", xav_fs_x64_dump([[4, 0, 0], [103], [4, 0, 7], [21]]), nil, "rbx"]
                ],
                RtBp,
                "x86-64",
                true
            )
    end.

%% Check every sysreg encoding in `encs` with `op` (`mrs-sysreg` or `msr-sysreg`) fails under `rt-b` and passes under `rt-bp`.
% local
% -spec xav_fs_check_a64_sysregs(any(), list(), list(), list()) -> string() | nil.
xav_fs_check_a64_sysregs(Op, Encs, RtB, RtBp) ->
    case (Encs =:= nil orelse Encs =:= []) of
        true -> nil;
        false ->
            Enc = al_car(Encs),
            D = xav_fs_a64_v2_dump([[Op, 0, Enc], [movz, 0, 7, 0], [ret]]),
            {values, Ok1, _M1, _A1, _F1, _I1} = xav_a64_verify_form_rt(D, RtB),
            {values, Ok2, M2, _A2, _F2, _I2} = xav_a64_verify_form_rt(D, RtBp),
            case al_truthy(Ok1) of
                true -> ("fs-irv a64 " ++ al_str(Op) ++ " " ++ al_str(Enc) ++ " unexpectedly passed --strict-unpriv");
                false -> case (not al_truthy(Ok2)) of
                    true -> ("fs-irv a64 " ++ al_str(Op) ++ " " ++ al_str(Enc) ++ " failed --strict-unpriv --allow-priv-isa: " ++ M2);
                    false -> xav_fs_check_a64_sysregs(Op, al_cdr(Encs), RtB, RtBp)
                end
            end
    end.

%% Check every AArch64 instruction in `ins-list` fails under plain `--strict-unpriv` (`rt-b`) and passes under `rt-bp`.
% local
% -spec xav_fs_check_a64_priv_ops(list(), list(), list()) -> string() | nil.
xav_fs_check_a64_priv_ops(InsList, RtB, RtBp) ->
    case (InsList =:= nil orelse InsList =:= []) of
        true -> nil;
        false ->
            Ins = al_car(InsList),
            D = xav_fs_a64_v2_dump([Ins, [movz, 0, 7, 0], [ret]]),
            {values, Ok1, _M1, _A1, _F1, _I1} = xav_a64_verify_form_rt(D, RtB),
            {values, Ok2, M2, _A2, _F2, _I2} = xav_a64_verify_form_rt(D, RtBp),
            case al_truthy(Ok1) of
                true -> ("fs-irv a64 " ++ al_str(al_car(Ins)) ++ " unexpectedly passed --strict-unpriv");
                false -> case (not al_truthy(Ok2)) of
                    true -> ("fs-irv a64 " ++ al_str(al_car(Ins)) ++ " failed --strict-unpriv --allow-priv-isa: " ++ M2);
                    false -> xav_fs_check_a64_priv_ops(al_cdr(InsList), RtB, RtBp)
                end
            end
    end.

%% Test AArch64 `--strict-unpriv` vs `--strict-unpriv --allow-priv-isa` (all 27 sysregs, `hvc/smc #0`, barriers, and negatives).
% local
% -spec xav_fs_test_a64_priv_isa(list(), list()) -> string() | nil.
xav_fs_test_a64_priv_isa(RtB, RtBp) ->
    RoRw = [
        16389,
        16432,
        16944,
        17984,
        17986,
        17987,
        18011,
        18016,
        18018,
        18019,
        18020,
        18021,
        18022,
        18023,
        22816,
        22817,
        24320,
        24322,
        24344,
        24345,
        24346
    ],
    WoRw = [
        16944,
        17985,
        17987,
        18009,
        18013,
        18014,
        18015,
        18017,
        18019,
        18020,
        18021,
        18022,
        18023,
        24344,
        24345,
        24346
    ],
    E1 = xav_fs_check_a64_sysregs('mrs-sysreg', RoRw, RtB, RtBp),
    E2 = case (E1 =:= nil orelse E1 =:= []) of
        true -> xav_fs_check_a64_sysregs('msr-sysreg', WoRw, RtB, RtBp);
        false -> E1
    end,
    E3 = case (E2 =:= nil orelse E2 =:= []) of
        true ->
            xav_fs_check_a64_priv_ops(
                [[hvc, 0], [smc, 0], [wfi], ['dc-cvac', 0], ['dc-civac', 0], ['dc-ivac', 0], ['ic-ivau', 0]],
                RtB,
                RtBp
            );
        false -> E2
    end,
    case (not (E3 =:= nil orelse E3 =:= [])) of
        true -> E3;
        false ->
            xav_fs_run_rows(
                [
                    [
                        "a64-pos-fences",
                        xav_fs_a64_v2_dump([['dmb-oshld'], ['dmb-osh'], ['dsb-sy'], ['dsb-ish'], ['dsb-ishst'], [isb], [movz, 0, 7, 0], [ret]]),
                        true,
                        nil
                    ],
                    [
                        "a64-pos-llsc-stp-pre-x13x14",
                        xav_fs_a64_v2_dump(
                            [
                                ['stp-pre', 29, 30, 31, -2],
                                ['mov-rr', 29, 31],
                                ['sub-i', 31, 31, 32],
                                ['stp-pre', 13, 14, 31, -2],
                                [movz, 13, 1, 0],
                                [movz, 14, 2, 0],
                                ['ldp-post', 13, 14, 31, 2],
                                [movz, 0, 7, 0],
                                ['mov-rr', 31, 29],
                                ['ldp-post', 29, 30, 31, 2],
                                [ret]
                            ]
                        ),
                        true,
                        nil
                    ],
                    [
                        "a64-neg-llsc-stp-pre-x13-ret",
                        xav_fs_a64_v2_dump(
                            [
                                ['stp-pre', 29, 30, 31, -2],
                                ['mov-rr', 29, 31],
                                ['sub-i', 31, 31, 32],
                                ['stp-pre', 13, 14, 31, -2],
                                [movz, 13, 1, 0],
                                [movz, 14, 2, 0],
                                ['ldp-post', 13, 14, 31, 2],
                                ['mov-rr', 0, 13],
                                ['mov-rr', 31, 29],
                                ['ldp-post', 29, 30, 31, 2],
                                [ret]
                            ]
                        ),
                        nil,
                        "call-clobbered dead register"
                    ],
                    [
                        "a64-neg-mrs-16640",
                        xav_fs_a64_v2_dump([['mrs-sysreg', 0, 16640], [ret]]),
                        nil,
                        "disallowed mrs-sysreg encoding: 16640"
                    ],
                    [
                        "a64-neg-msr-16640",
                        xav_fs_a64_v2_dump([['msr-sysreg', 0, 16640], [ret]]),
                        nil,
                        "disallowed msr-sysreg encoding: 16640"
                    ],
                    [
                        "a64-neg-mrs-unlisted",
                        xav_fs_a64_v2_dump([['mrs-sysreg', 0, 16512], [ret]]),
                        nil,
                        "disallowed mrs-sysreg encoding: 16512"
                    ],
                    [
                        "a64-neg-mrs-wo",
                        xav_fs_a64_v2_dump([['mrs-sysreg', 0, 18013], [ret]]),
                        nil,
                        "disallowed mrs-sysreg encoding: 18013"
                    ],
                    [
                        "a64-neg-msr-ro",
                        xav_fs_a64_v2_dump([['msr-sysreg', 0, 24322], [ret]]),
                        nil,
                        "disallowed msr-sysreg encoding: 24322"
                    ],
                    [
                        "a64-neg-msr-x28",
                        xav_fs_a64_v2_dump([['msr-sysreg', 28, 24345], [ret]]),
                        nil,
                        "forbidden msr-sysreg from x28"
                    ],
                    [
                        "a64-neg-msr-tc-copy",
                        xav_fs_a64_v2_dump([['mov-rr', 0, 28], ['msr-sysreg', 0, 24345], [ret]]),
                        nil,
                        "TC/unknown pointer"
                    ],
                    [
                        "a64-neg-dc-cvac-x28",
                        xav_fs_a64_v2_dump([['dc-cvac', 28], [ret]]),
                        nil,
                        "forbidden dc-cvac from x28"
                    ],
                    [
                        "a64-neg-dc-civac-x28",
                        xav_fs_a64_v2_dump([['dc-civac', 28], [ret]]),
                        nil,
                        "forbidden dc-civac from x28"
                    ],
                    [
                        "a64-neg-dc-ivac-x28",
                        xav_fs_a64_v2_dump([['dc-ivac', 28], [ret]]),
                        nil,
                        "forbidden dc-ivac from x28"
                    ],
                    [
                        "a64-neg-ic-ivau-x28",
                        xav_fs_a64_v2_dump([['ic-ivau', 28], [ret]]),
                        nil,
                        "forbidden ic-ivau from x28"
                    ],
                    [
                        "a64-neg-dc-cvac-tc",
                        xav_fs_a64_v2_dump([['mov-rr', 0, 28], ['dc-cvac', 0], [ret]]),
                        nil,
                        "TC/unknown pointer"
                    ],
                    [
                        "a64-neg-dc-civac-tc",
                        xav_fs_a64_v2_dump([['add-i', 0, 28, 16], ['dc-civac', 0], [ret]]),
                        nil,
                        "TC/unknown pointer"
                    ],
                    [
                        "a64-pos-dc-cvac-sp-derived",
                        xav_fs_a64_v2_dump([['add-i', 0, 31, 0], ['dc-cvac', 0], [movz, 0, 7, 0], [ret]]),
                        true,
                        nil
                    ],
                    [
                        "a64-neg-dc-ivac-x29-frame",
                        xav_fs_a64_v2_dump(
                            [
                                ['stp-pre', 29, 30, 31, -2],
                                ['mov-rr', 29, 31],
                                ['dc-ivac', 29],
                                ['mov-rr', 31, 29],
                                ['ldp-post', 29, 30, 31, 2],
                                [ret]
                            ]
                        ),
                        nil,
                        "frame pointer x29"
                    ],
                    [
                        "a64-neg-dc-ivac-sp-derived",
                        xav_fs_a64_v2_dump([['add-i', 0, 31, 0], ['dc-ivac', 0], [ret]]),
                        nil,
                        "frame/stack/TC/unknown pointer"
                    ],
                    [
                        "a64-neg-dc-ivac-unk",
                        xav_fs_a64_v2_dump([['add-r', 0, 28, 1], ['dc-ivac', 0], [ret]]),
                        nil,
                        "TC/unknown pointer"
                    ],
                    [
                        "a64-neg-ic-ivau-unk",
                        xav_fs_a64_v2_dump([['add-r', 0, 28, 1], ['ic-ivau', 0], [ret]]),
                        nil,
                        "TC/unknown pointer"
                    ],
                    ["a64-neg-hvc-1", xav_fs_a64_v2_dump([[hvc, 1], [ret]]), nil, "only #0 allowed"],
                    ["a64-neg-smc-1", xav_fs_a64_v2_dump([[smc, 1], [ret]]), nil, "only #0 allowed"],
                    [
                        "a64-neg-dead-hvc-1",
                        xav_fs_a64_v2_dump([[movz, 0, 7, 0], [ret], [hvc, 1]]),
                        nil,
                        "only #0 allowed"
                    ],
                    ["a64-neg-tlbi-asid", xav_fs_a64_v2_dump([['tlbi-aside1is', 0], [ret]]), nil, "tlbi-aside1is"],
                    ["a64-neg-tlbi-va", xav_fs_a64_v2_dump([['tlbi-vae1is', 0], [ret]]), nil, "tlbi-vae1is"],
                    ["a64-neg-daifset", xav_fs_a64_v2_dump([['msr-daifset', 2], [ret]]), nil, "msr-daifset"],
                    ["a64-neg-daifclr", xav_fs_a64_v2_dump([['msr-daifclr', 2], [ret]]), nil, "msr-daifclr"],
                    [
                        "a64-neg-dead-tlbi",
                        xav_fs_a64_v2_dump([[movz, 0, 7, 0], [ret], ['tlbi-aside1is', 0]]),
                        nil,
                        "tlbi-aside1is"
                    ],
                    [
                        "a64-neg-svc",
                        xav_fs_a64_v2_dump([[svc, 0], [ret]]),
                        nil,
                        "forbidden privileged/system instruction: svc"
                    ],
                    [
                        "a64-neg-blr",
                        xav_fs_a64_v2_dump(
                            [
                                ['stp-pre', 29, 30, 31, -2],
                                ['mov-rr', 29, 31],
                                [blr, 0],
                                ['mov-rr', 31, 29],
                                ['ldp-post', 29, 30, 31, 2],
                                [ret]
                            ]
                        ),
                        nil,
                        "unvalidated indirect call blr"
                    ],
                    [
                        "a64-neg-rt-io",
                        xav_fs_a64_v2_dump(
                            [
                                ['stp-pre', 29, 30, 31, -2],
                                ['mov-rr', 29, 31],
                                [bl, "rt_b_read_file"],
                                [movz, 0, 7, 0],
                                ['mov-rr', 31, 29],
                                ['ldp-post', 29, 30, 31, 2],
                                [ret]
                            ]
                        ),
                        nil,
                        "rt_b_read_file"
                    ],
                    [
                        "a64-neg-rt-fd-open",
                        xav_fs_a64_v2_dump(
                            [
                                ['stp-pre', 29, 30, 31, -2],
                                ['mov-rr', 29, 31],
                                [bl, "rt_b_fd_open"],
                                [movz, 0, 7, 0],
                                ['mov-rr', 31, 29],
                                ['ldp-post', 29, 30, 31, 2],
                                [ret]
                            ]
                        ),
                        nil,
                        "rt_b_fd_open"
                    ],
                    [
                        "a64-neg-rt-ffi",
                        xav_fs_a64_v2_dump(
                            [
                                ['stp-pre', 29, 30, 31, -2],
                                ['mov-rr', 29, 31],
                                [bl, "rt_b_ffi_call"],
                                [movz, 0, 7, 0],
                                ['mov-rr', 31, 29],
                                ['ldp-post', 29, 30, 31, 2],
                                [ret]
                            ]
                        ),
                        nil,
                        "rt_b_ffi_call"
                    ]
                ],
                RtBp,
                "aarch64",
                true
            )
    end.

%% Verify all hosted and freestanding `--target` aliases parse to the expected `(arch arch-explicit fs-target)` triple.
% local
% -spec xav_fs_check_target_aliases(list()) -> string() | nil.
xav_fs_check_target_aliases(Cases) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            C = al_car(Cases),
            Tr = al_nth(0, C),
            Wa = al_nth(1, C),
            Wfs = al_nth(2, C),
            Argv = case al_truthy(Wfs) of
                true -> ["--target", Tr, "--strict-unpriv", "--allow-priv-isa"];
                false -> ["--target", Tr, "--strict-unpriv"]
            end,
            Pr = xav_parse_args_loop(Argv, xav_default_cfg()),
            case al_null(al_car(Pr)) of
                true -> ("fs-irv target parse failed for " ++ Tr ++ ": " ++ al_str(al_cdr(Pr)));
                false -> case (not (maps:get("arch", al_cdr(Pr), nil) =:= Wa)) of
                    true -> ("fs-irv wrong arch for " ++ Tr);
                    false -> case (not al_truthy(maps:get("arch-explicit", al_cdr(Pr), nil))) of
                        true -> ("fs-irv missing arch-explicit for " ++ Tr);
                        false -> case (not ((not al_null(maps:get("fs-target", al_cdr(Pr), nil))) =:= Wfs)) of
                            true -> ("fs-irv wrong fs-target for " ++ Tr);
                            false -> case (not al_truthy(maps:get("strict-unpriv", al_cdr(Pr), nil))) of
                                true -> ("fs-irv missing strict-unpriv for " ++ Tr);
                                false -> case (not ((not al_null(maps:get("allow-priv-isa", al_cdr(Pr), nil))) =:= Wfs)) of
                                    true -> ("fs-irv wrong allow-priv-isa for " ++ Tr);
                                    false -> xav_fs_check_target_aliases(al_cdr(Cases))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Test CLI `--target` aliases and format-preserving `(isa, kind)` dump-root ISA binding (matching, cross-ISA, standalone AIR, auto-detect).
% local
% -spec xav_fs_test_target_and_root_binding(list(), list()) -> string() | nil.
xav_fs_test_target_and_root_binding(RtA, RtB) ->
    E0 = xav_fs_check_target_aliases(
        [
            ["x86-64-none", "x86-64", true],
            ["x86_64-none", "x86-64", true],
            ["x86_64-unknown-none", "x86-64", true],
            ["x86-64-unknown-none", "x86-64", true],
            ["x86_64-none-elf", "x86-64", true],
            ["aarch64-none", "aarch64", true],
            ["arm64-none", "aarch64", true],
            ["aarch64-unknown-none", "aarch64", true],
            ["aarch64-none-elf", "aarch64", true],
            ["x86_64-linux", "x86-64", nil],
            ["x86-64-linux", "x86-64", nil],
            ["aarch64-linux", "aarch64", nil]
        ]
    ),
    BadT = xav_parse_args_loop(["--target", "riscv64-none"], xav_default_cfg()),
    X64V1 = xav_fs_x64_dump([[4, 0, 7], [21]]),
    X64V2 = [
        'xa-air-mir-dump-v2',
        "fs-v2",
        nil,
        nil,
        [["xfn_fsv2", 0, 0, true, [[0, "xfn_fsv2"], [4, 0, 7], [21]], nil, [ev, 1, sec]]]
    ],
    A64V2 = xav_fs_a64_v2_dump([[movz, 0, 7, 0], [ret]]),
    A64V1 = [
        'xa-air-a64-mir-dump',
        "a64-alien-s",
        nil,
        nil,
        [["leaf_v1", 0, 32, true, [[lbl, "leaf_v1"], [movz, 0, 7, 0], [ret]]]]
    ],
    AirOk = ['air-module', m, [func, f, nil, '->', [val], [block, entry, nil, [ret, nil]]]],
    RtLeg = xav_a64_csp_legacy_tbls(RtB),
    case (not (E0 =:= nil orelse E0 =:= [])) of
        true -> E0;
        false -> case al_truthy(al_car(BadT)) of
            true -> "fs-irv invalid --target riscv64-none unexpectedly parsed";
            false -> case xav_fs_run_rows(
                [
                    ["bind-fs-x64-v1", X64V1, true, nil],
                    ["bind-fs-x64-v2", X64V2, true, nil],
                    ["bind-fs-x64-rej-a64v2", A64V2, nil, "does not match"],
                    ["bind-fs-x64-rej-a64v1", A64V1, nil, "does not match"],
                    ["bind-fs-x64-rej-air", AirOk, nil, "requires a MIR dump"]
                ],
                RtB,
                "x86-64",
                true
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_fs_run_rows(
                        [
                            ["bind-fs-a64-v2", A64V2, true, nil],
                            ["bind-fs-a64-v1-noleg", A64V1, nil, "requires --legacy-dump"],
                            ["bind-fs-a64-rej-x64v1", X64V1, nil, "does not match"],
                            ["bind-fs-a64-rej-x64v2", X64V2, nil, "does not match"],
                            ["bind-fs-a64-rej-air", AirOk, nil, "requires a MIR dump"]
                        ],
                        RtB,
                        "aarch64",
                        true
                    ) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_fs_run_rows([["bind-fs-a64-v1-leg", A64V1, true, nil]], RtLeg, "aarch64", true) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xav_fs_run_rows(
                                        [
                                            ["bind-hosted-x64-v2", X64V2, true, nil],
                                            ["bind-hosted-x64-air", AirOk, true, nil],
                                            ["bind-hosted-x64-rej-a64", A64V2, nil, "does not match"]
                                        ],
                                        RtA,
                                        "x86-64",
                                        nil
                                    ) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case xav_fs_run_rows(
                                                [
                                                    ["bind-hosted-a64-v2", A64V2, true, nil],
                                                    ["bind-hosted-a64-rej-x64", X64V2, nil, "does not match"]
                                                ],
                                                RtA,
                                                "aarch64",
                                                nil
                                            ) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    xav_fs_run_rows(
                                                        [
                                                            ["bind-auto-x64-v1", X64V1, true, nil],
                                                            ["bind-auto-x64-v2", X64V2, true, nil],
                                                            ["bind-auto-a64-v2", A64V2, true, nil],
                                                            ["bind-auto-air", AirOk, true, nil]
                                                        ],
                                                        RtA,
                                                        nil,
                                                        nil
                                                    )
                                            end
                                    end
                            end
                    end
            end
        end
    end.

%% Test CLI flag guards: --target/--arch disagreement or freestanding override (L1), --allow-priv-isa / *-none --target
%% requiring --strict-unpriv (L2/L-b), and duplicate --target / --arch rejection (L-c).
% local
% -spec xav_fs_test_cli_guards() -> string() | nil.
xav_fs_test_cli_guards() ->
    C1 = xav_parse_args_loop(
        ["--target", "x86-64-none", "--arch", "aarch64", "--strict-unpriv"],
        xav_default_cfg()
    ),
    C2 = xav_parse_args_loop(
        ["--arch", "aarch64", "--target", "x86-64-none", "--strict-unpriv"],
        xav_default_cfg()
    ),
    C3 = xav_parse_args_loop(
        ["--target", "x86-64-none", "--arch", "x86-64", "--strict-unpriv"],
        xav_default_cfg()
    ),
    C4 = xav_parse_args_loop(
        ["--arch", "x86-64", "--target", "x86-64-none", "--strict-unpriv"],
        xav_default_cfg()
    ),
    C5 = xav_parse_args_loop(["--target", "x86_64-linux", "--arch", "aarch64"], xav_default_cfg()),
    C6 = xav_parse_args_loop(["--target", "x86_64-linux", "--arch", "x86-64"], xav_default_cfg()),
    C7 = xav_parse_args_loop(["--allow-priv-isa"], xav_default_cfg()),
    C8 = xav_parse_args_loop(["--target", "aarch64-none", "--allow-priv-isa"], xav_default_cfg()),
    C9 = xav_parse_args_loop(
        ["--target", "aarch64-none", "--strict-unpriv", "--allow-priv-isa"],
        xav_default_cfg()
    ),
    C10 = xav_parse_args_loop(["--target", "x86-64-none"], xav_default_cfg()),
    C11 = xav_parse_args_loop(["--target", "aarch64-none"], xav_default_cfg()),
    C12 = xav_parse_args_loop(
        ["--target", "x86-64-none", "--target", "aarch64-none", "--strict-unpriv"],
        xav_default_cfg()
    ),
    C13 = xav_parse_args_loop(["--arch", "x86-64", "--arch", "aarch64"], xav_default_cfg()),
    C14 = xav_parse_args_loop(
        ["--target", "x86-64-linux", "--strict-unpriv", "--allow-priv-isa"],
        xav_default_cfg()
    ),
    C15 = xav_parse_args_loop(
        ["--target", "aarch64-linux", "--strict-unpriv", "--allow-priv-isa"],
        xav_default_cfg()
    ),
    C16 = xav_parse_args_loop(["--strict-unpriv", "--allow-priv-isa"], xav_default_cfg()),
    C17 = xav_parse_args_loop(["--jobs", "2305843009213693953"], xav_default_cfg()),
    C18 = xav_parse_args_loop(["--jobs", "99999999999999999999999"], xav_default_cfg()),
    C19 = xav_parse_args_loop(["--jobs", "8"], xav_default_cfg()),
    case al_truthy(al_car(C1)) of
        true -> "fs-irv L1 failed: --target x86-64-none --arch aarch64 unexpectedly parsed";
        false -> case al_truthy(al_car(C2)) of
            true -> "fs-irv L1 failed: --arch aarch64 --target x86-64-none unexpectedly parsed";
            false -> case al_truthy(al_car(C3)) of
                true -> "fs-irv L1 failed: --target x86-64-none --arch x86-64 unexpectedly parsed";
                false -> case al_truthy(al_car(C4)) of
                    true -> "fs-irv L1 failed: --arch x86-64 --target x86-64-none unexpectedly parsed";
                    false -> case al_truthy(al_car(C5)) of
                        true -> "fs-irv L1 failed: --target x86_64-linux --arch aarch64 unexpectedly parsed";
                        false -> case (al_null(al_car(C6)) orelse
                            (not (maps:get("arch", al_cdr(C6), nil) =:= "x86-64")) orelse
                            al_truthy(maps:get("fs-target", al_cdr(C6), nil))) of
                            true -> "fs-irv L1 failed: agreeing hosted --target/--arch rejected";
                            false -> case al_truthy(al_car(C7)) of
                                true -> "fs-irv L2 failed: bare --allow-priv-isa unexpectedly parsed";
                                false -> case al_truthy(al_car(C8)) of
                                    true -> "fs-irv L2 failed: --allow-priv-isa without --strict-unpriv unexpectedly parsed";
                                    false -> case al_null(al_car(C9)) of
                                        true -> "fs-irv L2 failed: --strict-unpriv --allow-priv-isa rejected";
                                        false -> case al_truthy(al_car(C10)) of
                                            true -> "fs-irv L-b failed: --target x86-64-none without --strict-unpriv unexpectedly parsed";
                                            false -> case al_truthy(al_car(C11)) of
                                                true -> "fs-irv L-b failed: --target aarch64-none without --strict-unpriv unexpectedly parsed";
                                                false -> case al_truthy(al_car(C12)) of
                                                    true -> "fs-irv L-c failed: duplicate --target unexpectedly parsed";
                                                    false -> case al_truthy(al_car(C13)) of
                                                        true -> "fs-irv L-c failed: duplicate --arch unexpectedly parsed";
                                                        false -> case al_truthy(al_car(C14)) of
                                                            true -> "fs-irv L4 failed: hosted --target x86-64-linux --strict-unpriv --allow-priv-isa unexpectedly parsed";
                                                            false -> case al_truthy(al_car(C15)) of
                                                                true -> "fs-irv L4 failed: hosted --target aarch64-linux --strict-unpriv --allow-priv-isa unexpectedly parsed";
                                                                false -> case al_truthy(al_car(C16)) of
                                                                    true -> "fs-irv L4 failed: --strict-unpriv --allow-priv-isa without *-none --target unexpectedly parsed";
                                                                    false -> case al_truthy(al_car(C17)) of
                                                                        true -> "cli-jobs failed: 61-bit wraparound --jobs 2305843009213693953 unexpectedly parsed";
                                                                        false -> case al_truthy(al_car(C18)) of
                                                                            true -> "cli-jobs failed: huge --jobs unexpectedly parsed";
                                                                            false -> case (al_null(al_car(C19)) orelse (not (maps:get("jobs", al_cdr(C19), nil) =:= 8))) of
                                                                                true -> "cli-jobs failed: valid --jobs 8 rejected";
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
                    end
                end
            end
        end
    end.

%% Run all Wave-2a freestanding target, dump-root ISA binding, and `--strict-unpriv --allow-priv-isa` regression tests.
% -spec xav_run_fs_irv_tests(list(), list()) -> string() | nil.
xav_run_fs_irv_tests(RtA, RtB) ->
    RtBp = xav_rt_with_allow_priv_isa(RtB),
    case xav_fs_test_x64_priv_isa(RtB, RtBp) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xav_fs_test_a64_priv_isa(RtB, RtBp) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xav_fs_test_target_and_root_binding(RtA, RtB) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xav_fs_test_cli_guards()
                    end
            end
    end.

%% Run the complete AArch64 MIR verifier self-test suite (positives + negatives + CT SIMD taint + real compiled dumps).
%% Returns a result vector `#(ok-p n-neg n-pos logs err-or-summary)` for the parallel self-test pool.
% !caps: (!fs !exec !try)
% -spec xav_run_a64_selftest(string(), string(), list(), any()) -> list().
xav_run_a64_selftest(Comp, Td, RtA, Verbose) ->
    RtB = xav_make_rt_tables_opts(true),
    Negs = xav_a64_acr_neg(
        xav_pol_acr_internal(),
        (xav_a64_neg_priv_cases() ++ (xav_a64_neg_frame_cases() ++ (xav_a64_neg_policy_cases() ++ (xav_a64_neg_hardening_cases() ++ (xav_a64_neg_round2_cases() ++ (xav_a64_neg_b4_cases_a() ++ (xav_a64_neg_b4_cases_b() ++ (xav_a64_neg_w6_a7_cases_a() ++ (xav_a64_neg_w6_a7_cases_b() ++ (xav_a64_neg_w6_a6_cases() ++ (xav_a64_neg_w6_b_cases() ++ (xav_a64_neg_w6_catch_cases() ++ (xav_a64_neg_w6_review_cases() ++ (xav_a64_neg_vec_cases() ++ (xav_a64_neg_w7_fuel_cases() ++ (xav_a64_neg_w7_env_cases() ++ (xav_a64_neg_w8_cases() ++ (xav_a64_neg_w8r2_cases() ++ (xav_a64_neg_w87_cases() ++ (xav_a64_neg_r85b_cases() ++ (xav_a64_neg_w93_entry_cases() ++ (xav_a64_neg_w93_alloc_cases() ++ (xav_a64_isr_x9_neg_cases() ++ (xav_a64_neg_frame_link_cases() ++ (xav_a64_neg_tc_link_cases() ++ (xav_a64_neg_r141c_cases() ++ (xav_a64_neg_vscr_cases() ++ (xav_a64_neg_r159_cases() ++ (xav_a64_neg_r159_cases_b() ++ (xav_a64_neg_r159b_cases() ++ (xav_a64_neg_r159b_cases_b() ++ (xav_a64_neg_r159c_cases() ++ (xav_a64_neg_r159c_cases_b() ++ (xav_a64_neg_r181b_cases() ++ (xav_a64_w2_d4a_neg_cases() ++ (xav_a64_neg_r191_staged_cases() ++ (xav_a64_neg_r191_unwritten_cases() ++ (xav_a64_neg_r191b_cd_cases() ++ (xav_a64_neg_r191c_cases_a() ++ (xav_a64_neg_r191c_cases_b() ++ (xav_a64_neg_r191d_cases_a() ++ (xav_a64_neg_r191d_cases_b() ++ (xav_a64_neg_r191e_cases_a() ++ (xav_a64_neg_r191e_cases_b() ++ (xav_a64_neg_r191f_cases_a() ++ (xav_a64_neg_r191f_cases_b() ++ (xav_a64_neg_r191g_cases_a() ++ (xav_a64_neg_r191g_cases_b() ++ (xav_a64_neg_r191h_cases_a() ++ (xav_a64_neg_r191h_cases_b() ++ (xav_a64_neg_r191h_cases_c() ++ (xav_a64_neg_r191i_cases() ++ (xav_a64_neg_m8_interproc_cases() ++ (xav_a64_neg_r1074_cases() ++ xav_a64_neg_csp_cases()))))))))))))))))))))))))))))))))))))))))))))))))))))))
    ),
    Poss = xav_a64_acr_pos(
        xav_pol_acr_public(),
        (xav_a64_pos_cases() ++ (xav_a64_b4_pos_cases() ++ (xav_a64_w6_pos_cases() ++ (xav_a64_w7_fuel_pos_cases() ++ (xav_a64_w8_pos_cases() ++ (xav_a64_w87_pos_cases() ++ (xav_a64_w93_pos_cases() ++ (xav_a64_isr_x9_pos_cases() ++ (xav_a64_frame_link_pos_cases() ++ (xav_a64_tc_link_pos_cases() ++ (xav_a64_r141c_pos_cases() ++ (xav_a64_r159_pos_cases() ++ (xav_a64_r159b_pos_cases() ++ (xav_a64_r159c_pos_cases() ++ (xav_a64_r181b_pos_cases() ++ (xav_a64_w2_d4a_pos_cases() ++ (xav_a64_r191_pos_cases() ++ (xav_a64_r191d_pos_cases() ++ (xav_a64_r191e_pos_cases() ++ (xav_a64_r191f_pos_cases() ++ (xav_a64_r191g_pos_cases() ++ (xav_a64_r191h_pos_cases() ++ (xav_a64_pos_r1074_cases() ++ xav_a64_csp_pos_cases())))))))))))))))))))))))
    ),
    {values, Okp, Np, Errp} = xav_a64_run_pos_loop(Poss, xav_a64_csp_legacy_tbls(RtA), xav_a64_csp_legacy_tbls(RtB), 0),
    case (Okp =:= nil orelse Okp =:= []) of
        true -> al_vec([nil, 0, Np, nil, Errp]);
        false ->
            {values, Okn, Nn, Errn} = xav_a64_run_neg_loop(Negs, xav_a64_csp_legacy_tbls(RtA), xav_a64_csp_legacy_tbls(RtB), 0),
            case (Okn =:= nil orelse Okn =:= []) of
                true -> al_vec([nil, Nn, Np, nil, Errn]);
                false ->
                    Fse = xav_run_fs_irv_tests(RtA, RtB),
                    case (not (Fse =:= nil orelse Fse =:= [])) of
                        true -> al_vec([nil, Nn, Np, nil, Fse]);
                        false ->
                            Rc = xav_a64_csp_run_real(Comp, Td, RtA),
                            case is_list(Rc) of
                                true -> al_vec([nil, Nn, Np, nil, Rc]);
                                false ->
                                    {values, Okct, Nct, Errct} = xav_a64_run_ct_simd_loop(xav_a64_ct_simd_cases(), RtA, 0),
                                    case (Okct =:= nil orelse Okct =:= []) of
                                        true -> al_vec([nil, Nn, Np, nil, Errct]);
                                        false ->
                                            {values, Okr, Rf, Ri, Logs, Errr} = xav_a64_run_real_dumps(Comp, Td, RtA, RtB, Verbose),
                                            case (Okr =:= nil orelse Okr =:= []) of
                                                true -> al_vec([nil, Nn, Np, Logs, Errr]);
                                                false ->
                                                    al_vec([
                                                        true,
                                                        al_wrap((al_wrap((Nn + Nct)) + Rc)),
                                                        Np,
                                                        Logs,
                                                        ("a64_fns=" ++ al_str(Rf) ++ " a64_insts=" ++ al_str(Ri))
                                                    ])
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

