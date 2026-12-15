# [Alien pure view (python) | 36 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None

# Negative security regressions attacking NHR r12/r13 dominance, fake mid-stream headers, trap/unwind calls while
# r12/r13 borrowed, offset-0 saves, indirect rsp-aliased slot overwrites, and symbol shadowing.
# local
def xav_pol_neg_s1_nhr_cases() -> list[Any]:
    return [
        [
            "s1-neg-nhr-unordered-write-after-pop",
            True,
            xav_pol_dump("xfn_s1n23", 0, [[0, "xfn_s1n23"], [18, 12], [19, 12], [4, 12, 42], [21]]),
            "unauthorized write to nursery pointer r12"
        ],
        [
            "s1-neg-nhr-dead-block-live-read-r12",
            True,
            xav_pol_dump(
                "xfn_s1n24",
                0,
                [[0, "xfn_s1n24"], [1, 0, 12], [21], [0, 90], [18, 12], [19, 12], [21]]
            ),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        [
            "s1-neg-nhr-pre-init-read-r12",
            True,
            xav_pol_dump("xfn_s1n25", 0, [[0, "xfn_s1n25"], [18, 12], [1, 0, 12], [19, 12], [21]]),
            "R4 violation: read of unsaved/uninitialized heap reg r12"
        ],
        [
            "s1-neg-nhr-setcc-leak-upper-r13",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25b",
                        0,
                        112,
                        None,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25c",
                        0,
                        112,
                        None,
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
            True,
            xav_pol_dump(
                "xfn_s1n26",
                0,
                [[0, "xfn_s1n26"], [18, 12], [4, 12, 1], [28, 7, 7], [5, "e", 80], [19, 12], [21], [0, 80], [21]]
            ),
            "R3 violation: ret with non-zero rsp=-8"
        ],
        [
            "s1-neg-nhr-push-rax-pop-r12",
            True,
            xav_pol_dump("xfn_s1n27", 0, [[0, "xfn_s1n27"], [18, 0], [19, 12], [18, 12], [19, 12], [21]]),
            "unauthorized write to nursery pointer r12"
        ],
        [
            "s1-neg-nhr-midstream-fake-header",
            True,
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
            True,
            xav_pol_dump(
                "xfn_s1n29",
                0,
                [[0, "xfn_s1n29"], [18, 5], [1, 5, 4], [20, 0], [3, 5, 0, 3], [1, 4, 5], [19, 5], [21]]
            ),
            "R3/R4 write overlaps protected frame header/retaddr"
        ],
        [
            "s1-neg-soffs-unframed-offset0-save",
            True,
            xav_pol_dump("xfn_s1n30", 0, [[0, "xfn_s1n30"], [3, 4, 0, 3], [21]]),
            "unframed write overlaps saved rbp/caller frame"
        ],
        [
            "s1-neg-compact-r12-calls-unwind-sibling",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n31",
                        0,
                        80,
                        True,
                        [[0, "xfn_s1n31"], [18, 12], [4, 12, 9], [9, "xfn_s1n31_uw"], [19, 12], [21]]
                    ],
                    ["xfn_s1n31_uw", 0, 80, True, [[0, "xfn_s1n31_uw"], [4, 7, 7], [7, "rt_unwind_return"]]]
                ]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-framed-nhr-calls-b-error-sibling",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n32",
                        0,
                        80,
                        True,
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
                    ["xfn_s1n32_err", 0, 80, True, [[0, "xfn_s1n32_err"], [4, 7, 0], [4, 6, 0], [7, "rt_b_error"]]]
                ]
            ),
            "xfn_s1n32@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ],
        [
            "s1-neg-compact-r12-tierA-calls-prim-oob",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n33",
                        0,
                        80,
                        True,
                        [[0, "xfn_s1n33"], [18, 12], [4, 12, 9], [9, "xfn_s1n33_oob"], [19, 12], [21]]
                    ],
                    [
                        "xfn_s1n33_oob",
                        0,
                        80,
                        True,
                        [[0, "xfn_s1n33_oob"], [12, 4, 8], [9, "rt_prim_oob"], [11, 4, 8], [21]]
                    ]
                ]
            ),
            "R4 violation: trap-reaching call xfn_s1n33_oob while r12/r13 compact-saved"
        ],
        [
            "s1-neg-compact-r12-direct-unwind-return",
            True,
            xav_pol_dump(
                "xfn_s1n34",
                0,
                [[0, "xfn_s1n34"], [18, 12], [4, 12, 9], [4, 7, 7], [9, "rt_unwind_return"], [19, 12], [21]]
            ),
            "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
        ],
        [
            "s1-neg-compact-merge-r12-vs-rax",
            True,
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
            True,
            xav_pol_dump(
                "xfn_s1n36",
                0,
                [[0, "xfn_s1n36"], [18, 12], [14, 0, 4, 0], [3, 0, 0, 1], [19, 12], [21]]
            ),
            "R3/R4 write overwrites saved callee-saved register slot"
        ],
        [
            "s1-neg-nhr-shadow-rt-symbol",
            True,
            xav_pol_dump("rt_alloc", 0, [[0, "rt_alloc"], [4, 0, 1], [21]]),
            "forbidden rt_* label definition in user/std IR: rt_alloc"
        ],
        [
            "s1-neg-nhr-jtbl-skipped-restore",
            True,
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
    ]

# S1 no-heap-regs read guard across CFG joins: an arm that skips the write or reloads the save slot reaches the
# join holding the caller's heap register, so the read after the join must stay rejected (key 39 merges by OR).
# local
def xav_pol_neg_s1_nhr_join_cases() -> list[Any]:
    return [
        [
            "s1-neg-nhr-join-skips-write-r13",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25d",
                        0,
                        112,
                        None,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25e",
                        0,
                        112,
                        None,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25f",
                        0,
                        80,
                        True,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n25g",
                        0,
                        80,
                        True,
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
    ]

# Framed unguarded 0x5A5A5A23 no-heap-regs fixture: saves r12 at [rbp-16] and r13 at [rbp-24] (rsp=-40, `body`
# starts at index 7), runs `body`, then restores both registers and returns.
# local
def xav_pol_nhr_fr_dump(fname: str, body: list[Any]) -> list[Any]:
    return xav_pol_dump(
        fname,
        0,
        append(
            [[0, fname], [18, 5], [1, 5, 4], [20, 1515870755], [12, 4, 24], [3, 5, -16, 12], [3, 5, -24, 13]],
            append(body, [[2, 12, 5, -16], [2, 13, 5, -24], [1, 4, 5], [19, 5], [21]])
        )
    )

# S1 no-heap-regs save-slot reads: a live r12/r13 save slot holds the caller's heap register, so every load that may
# read it other than the exact `(2 12|13 5 <slot>)` restore is refused, whatever its base, width or register file,
# and so is the two-function leak of the caller's r13 into a GC-root register.
# local
def xav_pol_neg_s1_nhr_slot_cases() -> list[Any]:
    slot = "R4 violation: read of saved heap-register slot in no-heap-regs function"
    return [
        [
            "s1-neg-nhr-slot-rsp-alias-join-r13",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n49",
                        0,
                        112,
                        None,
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
            ("xfn_s1n49@13: " + slot)
        ],
        [
            "s1-neg-nhr-slot-fp-copy-reload",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n50", [[1, 9, 5], [2, 13, 9, -24], [1, 0, 13]]),
            ("xfn_s1n50@8: " + slot)
        ],
        [
            "s1-neg-nhr-slot-lea-reload",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n51", [[14, 9, 5, -24], [2, 13, 9, 0], [1, 0, 13]]),
            ("xfn_s1n51@8: " + slot)
        ],
        [
            "s1-neg-nhr-slot-partial-mov32",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n52", [[135, 13, 5, -24], [1, 0, 13]]),
            ("xfn_s1n52@7: " + slot)
        ],
        [
            "s1-neg-nhr-slot-partial-movzx8",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n53", [[38, 13, 5, -24], [1, 0, 13]]),
            ("xfn_s1n53@7: " + slot)
        ],
        [
            "s1-neg-nhr-slot-partial-movsx16",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n54", [[143, 13, 5, -24], [1, 0, 13]]),
            ("xfn_s1n54@7: " + slot)
        ],
        [
            "s1-neg-nhr-slot-direct-read-rax",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n55", [[2, 0, 5, -24]]),
            ("xfn_s1n55@7: " + slot)
        ],
        [
            "s1-neg-nhr-slot-xmm-roundtrip",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n56", [[95, 0, 5, -24], [80, 13, 0], [1, 0, 13]]),
            ("xfn_s1n56@7: " + slot)
        ],
        [
            "s1-neg-nhr-slot-unknown-offset-fp",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n57", [[1, 9, 5], [23, 9, 7], [2, 13, 9, -24], [1, 0, 13]]),
            "xfn_s1n57@9: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-slot-framed-sib",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n58", [[4, 9, -3], [44, 13, 5, 9], [1, 0, 13]]),
            "xfn_s1n58@8: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-slot-compact-sib",
            True,
            xav_pol_dump("xfn_s1n59", 0, [[0, "xfn_s1n59"], [18, 12], [4, 9, 0], [44, 0, 4, 9], [19, 12], [21]]),
            "xfn_s1n59@3: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-slot-two-fn-gc-root",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n60",
                        2,
                        80,
                        True,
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
                        True,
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
            ("xfn_s1n60_leak@7: " + slot)
        ]
    ]

# More S1 no-heap-regs save-slot and caller-frame reads: a slot reloaded into the other heap register, a slot read
# after its restore, wide and misaligned overlaps, the caller's rbp in a compact frame, a SIB frame index, and callees
# reading a borrowing caller's slots above their return address at known and unknown offsets or via their saved rbp.
# local
def xav_pol_neg_s1_nhr_slot2_cases() -> list[Any]:
    slot = "R4 violation: read of saved heap-register slot in no-heap-regs function"
    caller = "R4 violation: no-heap-regs function reads its caller's frame"
    return [
        [
            "s1-neg-nhr-slot-cross-reg-reload",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n61", [[2, 12, 5, -24], [1, 0, 12]]),
            ("xfn_s1n61@7: " + slot)
        ],
        [
            "s1-neg-nhr-slot-read-after-restore",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n62", [[4, 12, 1], [2, 12, 5, -16], [2, 0, 5, -16]]),
            ("xfn_s1n62@9: " + slot)
        ],
        [
            "s1-neg-nhr-slot-ymm-wide",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n63", [[106, 0, 5, -24]]),
            ("xfn_s1n63@7: " + slot)
        ],
        [
            "s1-neg-nhr-slot-misaligned",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n64", [[2, 0, 5, -20]]),
            ("xfn_s1n64@7: " + slot)
        ],
        [
            "s1-neg-nhr-slot-compact-caller-rbp",
            True,
            xav_pol_dump("xfn_s1n65", 0, [[0, "xfn_s1n65"], [18, 12], [2, 0, 5, -16], [19, 12], [21]]),
            "xfn_s1n65@2: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-slot-sib-frame-index",
            True,
            xav_pol_nhr_fr_dump("xfn_s1n66", [[14, 9, 5, -24], [4, 10, 0], [187, 0, 10, 9]]),
            "xfn_s1n66@9: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-callee-reads-caller-slot",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n67",
                        0,
                        80,
                        True,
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
                    ["xfn_s1n67_leaf", 0, 80, True, [[0, "xfn_s1n67_leaf"], [2, 0, 4, 24], [21]]]
                ]
            ),
            ("xfn_s1n67_leaf@1: " + caller)
        ],
        [
            "s1-neg-nhr-framed-callee-reads-caller-slot",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n68",
                        0,
                        80,
                        True,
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
                        True,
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
            ("xfn_s1n68_g@7: " + caller)
        ],
        [
            "s1-neg-nhr-leaf-reads-first-caller-word",
            True,
            xav_pol_dump("xfn_s1n69", 0, [[0, "xfn_s1n69"], [2, 0, 4, 8], [21]]),
            ("xfn_s1n69@1: " + caller)
        ],
        [
            "s1-neg-nhr-callee-unknown-offset-caller-slot",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n70",
                        0,
                        80,
                        True,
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
                    ["xfn_s1n70_leaf", 0, 80, True, [[0, "xfn_s1n70_leaf"], [1, 9, 4], [23, 9, 7], [2, 0, 9, 0], [21]]]
                ]
            ),
            "xfn_s1n70_leaf@3: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-callee-sib-caller-slot",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n71",
                        0,
                        80,
                        True,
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
                    ["xfn_s1n71_leaf", 0, 80, True, [[0, "xfn_s1n71_leaf"], [4, 9, 3], [44, 0, 4, 9], [21]]]
                ]
            ),
            "xfn_s1n71_leaf@2: R4 violation: SIB load through a frame register in no-heap-regs function"
        ],
        [
            "s1-neg-nhr-callee-saved-rbp-caller-slot",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n73",
                        0,
                        80,
                        True,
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
                        True,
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
            True,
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
            True,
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
    ]

# Positive twins of S1-N49..S1-N74: with r12/r13 saved, a no-heap-regs function still spills and reloads its own
# frame word through rbp, rsp and an rbp copy (GPR and XMM), loads through argument pointers (qword, movsd, SIB) and
# borrows r12 again after its exact restore, and a leaf may still load its return address word or its own pushes.
# local
def xav_pol_pos_s1_nhr_slot_cases() -> list[Any]:
    return [
        [
            "s1-pos-nhr-own-spill-reload-while-saved",
            True,
            xav_pol_nhr_fr_dump("xfn_s1p8", [
                [4, 13, 2],
                [3, 5, -32, 13],
                [2, 0, 5, -32],
                [2, 1, 4, 0],
                [1, 9, 5],
                [2, 2, 9, -32],
                [95, 0, 4, 0]
            ])
        ],
        [
            "s1-pos-nhr-arg-loads-while-saved",
            True,
            xav_pol_nhr_fr_dump("xfn_s1p9", [[2, 0, 7, 8], [95, 1, 7, 16], [44, 2, 7, 6]])
        ],
        [
            "s1-pos-nhr-reborrow-after-restore",
            True,
            xav_pol_nhr_fr_dump("xfn_s1p10", [[4, 12, 1], [2, 12, 5, -16], [4, 12, 3], [1, 0, 12]])
        ],
        [
            "s1-pos-nhr-leaf-reads-own-return-address",
            True,
            xav_pol_dump("xfn_s1p11", 0, [[0, "xfn_s1p11"], [2, 1, 4, 0], [4, 1, 0], [4, 0, 8], [21]])
        ],
        [
            "s1-pos-nhr-compact-reads-own-push-slot",
            True,
            xav_pol_dump("xfn_s1p12", 0, [[0, "xfn_s1p12"], [18, 3], [2, 1, 4, 0], [4, 0, 8], [19, 3], [21]])
        ]
    ]

# Framed unguarded 0x5A5A5A23 no-heap-regs fixture that saves and restores r12 at [rbp-16] and r13 at [rbp-24], then
# tears its frame down (`mov rsp, rbp` at index 9, rsp=-8) and runs `tail`.
# local
def xav_pol_nhr_td_dump(fname: str, tail_2: list[Any]) -> list[Any]:
    return xav_pol_dump(
        fname,
        0,
        append(
            [
                [0, fname],
                [18, 5],
                [1, 5, 4],
                [20, 1515870755],
                [12, 4, 24],
                [3, 5, -16, 12],
                [3, 5, -24, 13],
                [2, 12, 5, -16],
                [2, 13, 5, -24],
                [1, 4, 5]
            ],
            tail_2
        )
    )

# Framed no-heap-regs fixture shaped like xa-be-x64-emit-v-extract-mem: xmm15 saved at [rsp], zeroed and staged at
# [rbp-48] (`mid` starts at index 9; the bytes [rbp-32, rbp-24) above the vector were never written), then `mid`, the
# xmm15 restore, `add rsp, 16` (which rewrites the flags) and the epilogue.
# local
def xav_pol_nhr_lane_dump(fname: str, mid: list[Any]) -> list[Any]:
    return xav_pol_dump(
        fname,
        0,
        append(
            [
                [0, fname],
                [18, 5],
                [1, 5, 4],
                [20, 0],
                [12, 4, 40],
                [12, 4, 16],
                [98, 4, 0, 15],
                [168, 15, 15],
                [98, 5, -48, 15]
            ],
            append(mid, [[97, 15, 4, 0], [11, 4, 16], [1, 0, 11], [1, 4, 5], [19, 5], [21]])
        )
    )

# S1 no-heap-regs dead stack bytes (R170 HIGH-1): pop, add rsp and `mov rsp, rbp` free stack bytes that still hold a
# caller's r12, r13 or rbp, so a function may load only bytes it wrote since it last allocated them, whatever reads them
# (GPR, XMM, lock xadd / xchg / cmpxchg or pop) and on every path; here `push r13; pop r13; sub rsp, 8` re-exposes one.
# local
def xav_pol_neg_s1_nhr_dead_cases() -> list[Any]:
    u = "R4 violation: read of stack bytes this frame has not written since allocating them"
    return [
        [
            "s1-neg-nhr-dead-slot-mov",
            True,
            xav_pol_dump(
                "xfn_s1n75",
                0,
                [[0, "xfn_s1n75"], [18, 13], [19, 13], [12, 4, 8], [2, 0, 4, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n75@4: " + u)
        ],
        [
            "s1-neg-nhr-dead-slot-pop",
            True,
            xav_pol_dump("xfn_s1n76", 0, [[0, "xfn_s1n76"], [18, 13], [19, 13], [12, 4, 8], [19, 0], [21]]),
            ("xfn_s1n76@4: " + u)
        ],
        [
            "s1-neg-nhr-dead-slot-xmm",
            True,
            xav_pol_dump(
                "xfn_s1n77",
                0,
                [[0, "xfn_s1n77"], [18, 12], [19, 12], [12, 4, 8], [95, 0, 4, 0], [80, 0, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n77@4: " + u)
        ],
        [
            "s1-neg-nhr-dead-slot-xadd",
            True,
            xav_pol_dump(
                "xfn_s1n78",
                0,
                [[0, "xfn_s1n78"], [18, 13], [19, 13], [12, 4, 8], [4, 0, 0], [72, 4, 0, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n78@5: " + u)
        ],
        [
            "s1-neg-nhr-dead-slot-xchg",
            True,
            xav_pol_dump(
                "xfn_s1n79",
                0,
                [[0, "xfn_s1n79"], [18, 13], [19, 13], [12, 4, 8], [4, 0, 0], [73, 4, 0, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n79@5: " + u)
        ],
        [
            "s1-neg-nhr-dead-slot-cmpxchg",
            True,
            xav_pol_dump(
                "xfn_s1n80",
                0,
                [[0, "xfn_s1n80"], [18, 13], [19, 13], [12, 4, 8], [4, 0, 0], [74, 4, 0, 0], [11, 4, 8], [21]]
            ),
            ("xfn_s1n80@5: " + u)
        ],
        [
            "s1-neg-nhr-dead-slot-byte-store",
            True,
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
            ("xfn_s1n81@6: " + u)
        ],
        [
            "s1-neg-nhr-dead-slot-one-arm",
            True,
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
            ("xfn_s1n82@10: " + u)
        ],
        [
            "s1-neg-nhr-dead-slot-crossed-arms",
            True,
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
            ("xfn_s1n98@9: " + u)
        ],
        [
            "s1-neg-nhr-dead-slot-two-fn-gc-root",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n83",
                        2,
                        80,
                        True,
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
                        True,
                        [[0, "xfn_s1n83_leak"], [18, 13], [19, 13], [12, 4, 8], [2, 0, 4, 0], [11, 4, 8], [21]]
                    ]
                ]
            ),
            ("xfn_s1n83_leak@4: " + u)
        ]
    ]

# More S1 dead stack bytes: a framed no-heap-regs frame torn down and re-allocated by sub rsp or by a fresh frame, the
# caller's rbp reloaded after `push rbp; pop rbp` (alone, by pop, and in a three-function GC-root chain), a dead
# callee's frame read below the caller's rsp, and near misses of the x64 lane idiom (xav-amir-us-shift-out-p).
# local
def xav_pol_neg_s1_nhr_dead2_cases() -> list[Any]:
    u = "R4 violation: read of stack bytes this frame has not written since allocating them"
    rbp_leak = [[18, 5], [19, 5], [12, 4, 8], [2, 9, 4, 0], [2, 0, 9, -16], [11, 4, 8], [21]]
    return [
        [
            "s1-neg-nhr-teardown-sub-rsp",
            True,
            xav_pol_nhr_td_dump("xfn_s1n84", [[12, 4, 24], [2, 0, 4, 0], [11, 4, 24], [19, 5], [21]]),
            ("xfn_s1n84@11: " + u)
        ],
        [
            "s1-neg-nhr-teardown-pop-rbp-sub-rsp",
            True,
            xav_pol_nhr_td_dump("xfn_s1n85", [[19, 5], [12, 4, 32], [2, 0, 4, 0], [11, 4, 32], [21]]),
            ("xfn_s1n85@12: " + u)
        ],
        [
            "s1-neg-nhr-teardown-reframe",
            True,
            xav_pol_nhr_td_dump("xfn_s1n86", [[19, 5], [18, 5], [1, 5, 4], [20, 0], [12, 4, 24], [2, 0, 5, -24], [1, 4, 5], [19, 5], [21]]),
            ("xfn_s1n86@15: " + u)
        ],
        [
            "s1-neg-nhr-dead-saved-rbp",
            True,
            xav_pol_dump("xfn_s1n87", 0, cons([0, "xfn_s1n87"], rbp_leak)),
            ("xfn_s1n87@4: " + u)
        ],
        [
            "s1-neg-nhr-dead-saved-rbp-pop",
            True,
            xav_pol_dump(
                "xfn_s1n88",
                0,
                [[0, "xfn_s1n88"], [18, 5], [19, 5], [12, 4, 8], [19, 9], [2, 0, 9, -16], [21]]
            ),
            ("xfn_s1n88@4: " + u)
        ],
        [
            "s1-neg-nhr-dead-saved-rbp-three-fn",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n89",
                        2,
                        80,
                        True,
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
                        True,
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
                    ["xfn_s1n89_leaf", 0, 80, True, cons([0, "xfn_s1n89_leaf"], rbp_leak)]
                ]
            ),
            ("xfn_s1n89_leaf@4: " + u)
        ],
        [
            "s1-neg-nhr-dead-callee-frame",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n90",
                        0,
                        80,
                        True,
                        [[0, "xfn_s1n90"], [12, 4, 8], [9, "xfn_s1n90_g"], [12, 4, 16], [2, 0, 4, 0], [11, 4, 24], [21]]
                    ],
                    ["xfn_s1n90_g", 0, 80, True, [[0, "xfn_s1n90_g"], [18, 13], [19, 13], [21]]]
                ]
            ),
            ("xfn_s1n90@4: " + u)
        ],
        [
            "s1-neg-nhr-dead-callee-frame-pop",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n91",
                        0,
                        80,
                        True,
                        [[0, "xfn_s1n91"], [12, 4, 8], [9, "xfn_s1n91_g"], [12, 4, 16], [19, 0], [11, 4, 16], [21]]
                    ],
                    ["xfn_s1n91_g", 0, 80, True, [[0, "xfn_s1n91_g"], [18, 13], [19, 13], [21]]]
                ]
            ),
            ("xfn_s1n91@4: " + u)
        ],
        [
            "s1-neg-nhr-lane-no-shift",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n92", [[2, 11, 5, -36]]),
            ("xfn_s1n92@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-short-shift",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n93", [[2, 11, 5, -36], [34, 11, 24], [36, 11, 24]]),
            ("xfn_s1n93@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-setc-cf",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n94", [[2, 11, 5, -36], [34, 11, 32], [140, "b", 0]]),
            ("xfn_s1n94@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-other-reg",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n95", [[2, 11, 5, -36], [34, 9, 32], [36, 9, 32]]),
            ("xfn_s1n95@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-low-bytes",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n96", [[142, 5, -24, 0], [2, 11, 5, -28], [34, 11, 32], [36, 11, 32]]),
            ("xfn_s1n96@10: " + u)
        ],
        [
            "s1-neg-nhr-lane-label-between",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n97", [[2, 11, 5, -36], [0, 99], [34, 11, 32], [36, 11, 32]]),
            ("xfn_s1n97@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-sar-first",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n99", [[2, 11, 5, -36], [36, 11, 32], [36, 11, 32]]),
            ("xfn_s1n99@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-xmm-load",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n100", [[95, 11, 5, -36], [34, 11, 32], [36, 11, 32]]),
            ("xfn_s1n100@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-label-after-shl",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n101", [[2, 11, 5, -36], [34, 11, 32], [0, 98], [36, 11, 32]]),
            ("xfn_s1n101@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-jo-after-sar",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n102", [[2, 11, 5, -36], [34, 11, 32], [36, 11, 32], [5, "o", 99], [0, 99]]),
            ("xfn_s1n102@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-cmov-after-shl",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n103", [[2, 11, 5, -36], [34, 11, 32], [76, "o", 0, 11], [36, 11, 32]]),
            ("xfn_s1n103@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-jcc-before-cmp",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n104", [[2, 11, 5, -36], [34, 11, 32], [5, "o", 99], [10, 11, 0], [0, 99], [36, 11, 32]]),
            ("xfn_s1n104@9: " + u)
        ],
        [
            "s1-neg-nhr-lane-adc-before-cmp",
            True,
            xav_pol_nhr_lane_dump("xfn_s1n105", [[2, 11, 5, -36], [34, 11, 32], [29, 0, 0], [10, 11, 0], [36, 11, 32]]),
            ("xfn_s1n105@9: " + u)
        ]
    ]

# Positive twins of S1-N75..S1-N97: a no-heap-regs function may read stack bytes it rewrote since allocating them (a
# qword imm, both arms of a join, two dwords, the byte it stored, a 16-byte XMM store) or its own push, and the x64
# v.extract-mem lane idiom may load past the staged vector when its shl discards every unwritten byte and the flags
# are rewritten before anything reads them.
# local
def xav_pol_pos_s1_nhr_dead_cases() -> list[Any]:
    return [
        [
            "s1-pos-nhr-dead-slot-rewritten",
            True,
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
            True,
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
            True,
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
            True,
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
            True,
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
            True,
            xav_pol_nhr_td_dump("xfn_s1p18", [[12, 4, 8], [3, 4, 0, 7], [2, 1, 4, 0], [4, 0, 8], [11, 4, 8], [19, 5], [21]])
        ],
        [
            "s1-pos-nhr-dead-slot-push-pop",
            True,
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
            True,
            xav_pol_nhr_lane_dump("xfn_s1p20", [[2, 11, 5, -36], [34, 11, 32], [36, 11, 32]])
        ],
        [
            "s1-pos-nhr-lane-i16",
            True,
            xav_pol_nhr_lane_dump("xfn_s1p21", [[2, 11, 5, -34], [34, 11, 48], [36, 11, 48]])
        ],
        [
            "s1-pos-nhr-lane-u8",
            True,
            xav_pol_nhr_lane_dump("xfn_s1p22", [[2, 11, 5, -33], [34, 11, 56], [35, 11, 56]])
        ],
        [
            "s1-pos-nhr-lane-cmp-rewrites-flags",
            True,
            xav_pol_nhr_lane_dump("xfn_s1p23", [[2, 11, 5, -36], [34, 11, 32], [1, 9, 11], [10, 9, 0], [36, 11, 32]])
        ]
    ]

# Neon-Rev R189 scope seals: a framed `0x5A5A5A__` push-i binds r12/r13 to its frame only in a mir-nhr function (a
# header elsewhere, or an invalid sentinel, is refused, never a slot count), and EVERY function may load only stack
# bytes it wrote since allocating them, never through a SIB or unknown-offset frame address nor above its return
# address, so no caller harvests a mir-nhr callee's dead r12/r13 save and no callee reads its caller's dead bytes.
# local
def xav_pol_neg_s1_nhr_scope_cases() -> list[Any]:
    u = "R4 violation: read of stack bytes this frame has not written since allocating them"
    h = "R4 violation: no-heap-regs frame header push-i "
    o = " outside no-heap-regs function"
    return [
        [
            "s1-neg-nhr-hdr-pre-prologue",
            True,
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
            True,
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
            True,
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
            True,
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
            True,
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
            ("xfn_s1n107@3: " + h + "1515870722" + o)
        ],
        [
            "s1-neg-nhr-hdr-gc-function",
            True,
            xav_pol_dump(
                "xfn_s1n108",
                1,
                [[0, "xfn_s1n108"], [18, 5], [1, 5, 4], [20, 1515870755], [4, 0, 7], [1, 4, 5], [19, 5], [21]]
            ),
            ("xfn_s1n108@3: " + h + "1515870755" + o)
        ],
        [
            "s1-neg-nhr-hdr-invalid-sentinel",
            True,
            xav_pol_dump(
                "xfn_s1n109",
                0,
                [[0, "xfn_s1n109"], [18, 5], [1, 5, 4], [20, 1515870754], [1, 4, 5], [19, 5], [21]]
            ),
            "xfn_s1n109@3: R4 violation: malformed no-heap-regs frame header push-i 1515870754"
        ],
        [
            "s1-neg-prologue-count-gc-skips",
            True,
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
            True,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n110_g", 0, 80, True, [[0, "xfn_s1n110_g"], [18, 12], [19, 12], [21]]],
                    [
                        "xfn_s1n110",
                        1,
                        80,
                        True,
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
            ("xfn_s1n110@9: " + u)
        ],
        [
            "s1-neg-dead-callee-r13-reframe-root",
            True,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n111_g", 0, 80, True, [[0, "xfn_s1n111_g"], [18, 13], [19, 13], [21]]],
                    [
                        "xfn_s1n111",
                        1,
                        80,
                        True,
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
            ("xfn_s1n111@14: " + u)
        ],
        [
            "s1-neg-dead-callee-r13-unframed",
            True,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n112_g", 0, 80, True, [[0, "xfn_s1n112_g"], [18, 13], [19, 13], [21]]],
                    [
                        "xfn_s1n112",
                        0,
                        80,
                        True,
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
            ("xfn_s1n112@4: " + u)
        ],
        [
            "s1-neg-dead-callee-sib-rsp",
            True,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n113_g", 0, 80, True, [[0, "xfn_s1n113_g"], [18, 13], [19, 13], [21]]],
                    [
                        "xfn_s1n113",
                        0,
                        80,
                        True,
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
            True,
            xav_pol_fns_dump(
                [
                    ["xfn_s1n114_g", 0, 80, True, [[0, "xfn_s1n114_g"], [18, 12], [19, 12], [21]]],
                    [
                        "xfn_s1n114",
                        1,
                        80,
                        True,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n115",
                        1,
                        80,
                        True,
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
                    ["xfn_s1n115_g", 0, 80, True, [[0, "xfn_s1n115_g"], [18, 13], [19, 13], [21]]],
                    [
                        "xfn_s1n115_c",
                        1,
                        80,
                        True,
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
            True,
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
            True,
            xav_pol_dump("xfn_s1n117", 0, [[0, "xfn_s1n117"], [2, 0, 5, 16], [4, 0, 0], [21], [20, 1]]),
            "xfn_s1n117@1: R4 violation: load through a frame address of unknown offset"
        ]
    ]

# No-heap-regs frame (header 0x5A5A5A56: r12 slot [rbp-40], r13 slot [rbp-48]) staging a 16-byte vector at [rbp-64],
# running `mid`, then restoring both slots: the x64 v.extract-mem lane load `(2 11 5 -52)` reads lane 3 and the low
# dword of the live r13 slot.
# local
def xav_pol_nhr_lane_slot_dump(fname: str, mid: list[Any]) -> list[Any]:
    return xav_pol_dump(
        fname,
        0,
        append(
            append(
                [
                    [0, fname],
                    [18, 5],
                    [1, 5, 4],
                    [20, 1515870806],
                    [12, 4, 56],
                    [3, 5, -40, 12],
                    [3, 5, -48, 13],
                    [98, 5, -64, 15]
                ],
                mid
            ),
            [[2, 12, 5, -40], [2, 13, 5, -48], [4, 0, 7], [1, 4, 5], [19, 5], [21]]
        )
    )

# Lane over-reads into a live r12/r13 save slot: admitted only when the next `shl` discards every slot byte and no
# flag reader sees the bit it shifts out (xav-amir-nhr-slot-lane-err), as for unwritten bytes.
# local
def xav_pol_neg_s1_nhr_lane_slot_cases() -> list[Any]:
    m = "@8: R4 violation: read of saved heap-register slot in no-heap-regs function"
    return [
        [
            "s1-neg-nhr-lane-slot-no-shift",
            True,
            xav_pol_nhr_lane_slot_dump("xfn_s1n122", [[2, 11, 5, -52], [4, 11, 0]]),
            ("xfn_s1n122" + m)
        ],
        [
            "s1-neg-nhr-lane-slot-short-shift",
            True,
            xav_pol_nhr_lane_slot_dump("xfn_s1n123", [[2, 11, 5, -52], [34, 11, 16], [36, 11, 16], [4, 0, 0], [23, 0, 11]]),
            ("xfn_s1n123" + m)
        ],
        [
            "s1-neg-nhr-lane-slot-cf-read",
            True,
            xav_pol_nhr_lane_slot_dump("xfn_s1n124", [[2, 11, 5, -52], [34, 11, 32], [5, "b", 99], [36, 11, 32], [4, 0, 0], [23, 0, 11], [0, 99]]),
            ("xfn_s1n124" + m)
        ]
    ]

# Positive twins: a GC-capable function reads its return address word and its own spill, and a borrowing caller calls
# mir-nhr callees whose header prologue sits after a hoisted early exit or on a cold path (xav-amir-nhr-pro-hdr).
# local
def xav_pol_pos_s1_nhr_scope_cases() -> list[Any]:
    return [
        [
            "s1-pos-gc-reads-return-address",
            True,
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
            True,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1p26",
                        0,
                        80,
                        True,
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
                        True,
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
            True,
            xav_pol_nhr_lane_slot_dump("xfn_s1p28", [[2, 11, 5, -52], [34, 11, 32], [36, 11, 32], [4, 0, 0], [23, 0, 11]])
        ],
        [
            "s1-pos-nhr-hdr-on-cold-path",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1p27",
                        0,
                        80,
                        True,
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
                        True,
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
    ]

# Every case of `cases` twice, its strict flag ignored: in Tier A, and as `<name>-strict` in Tier B (--strict-unpriv).
# local
def xav_pol_both_tiers(cases: list[Any], acc: list[Any]) -> list[Any]:
    if (cases is None):
        return reverse(acc)
    else:
        c = head(cases)
        return xav_pol_both_tiers(tail(cases), cons(
            [(nth(0, c) + "-strict"), True, nth(2, c), nth(3, c)],
            cons([nth(0, c), None, nth(2, c), nth(3, c)], acc)
        ))

# Body of function `fname` whose balanced `sub rsp; ...; add rsp` prefix (the shape of nhr-pos-shrink-prefix-moves-rsp)
# plants a `0x5A5A5A23` header and forged r12/r13 words at [entry-16..entry-32), the frame's `[rbp-8]`, `[rbp-16]` and
# `[rbp-24]` once `push rbp; mov rbp, rsp` runs, followed by `tail`.
# local
def xav_pol_fphdr_plant_insts(fname: str, tail_2: list[Any]) -> list[Any]:
    return append(
        [
            [0, fname],
            [12, 4, 32],
            [4, 0, 3735928559],
            [3, 4, 0, 0],
            [3, 4, 8, 0],
            [4, 0, 1515870755],
            [3, 4, 16, 0],
            [11, 4, 32],
            [18, 5],
            [1, 5, 4]
        ],
        tail_2
    )

# Neon-Rev R225 CRIT-1 seals: rt_restore_heap_regs reloads r12/r13 as the `[rbp-8]` word of every frame on the rbp
# chain names, so no trap may be reached while rbp names this frame but `[rbp-8]` holds a word earlier code left
# there: after `mov rbp, rsp` until the prologue push-i writes it (Way A plants the word before `push rbp`, Way B
# between `push rbp` and `mov rbp, rsp`) only a call of a trap, whose return address overwrites the word, may run,
# and after `mov rsp, rbp` frees it nothing may until `pop rbp` (xav-amir-fp-hdr-err).
# local
def xav_pol_neg_s1_nhr_fphdr_cases() -> list[Any]:
    v = " R4 violation: call/trap "
    bh = " before the prologue push-i writes the frame header [rbp-8]"
    ah = " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names"
    return xav_pol_both_tiers([
        [
            "s1-neg-fphdr-way-a-jmp-trap",
            None,
            xav_pol_dump("xfn_s1n125", 0, xav_pol_fphdr_plant_insts("xfn_s1n125", [[7, "rt_err_type"]])),
            ("xfn_s1n125@10:" + v + "rt_err_type" + bh)
        ],
        [
            "s1-neg-fphdr-way-a-jcc-trap-gc",
            None,
            xav_pol_dump(
                "xfn_s1n126",
                1,
                xav_pol_fphdr_plant_insts("xfn_s1n126", [
                    [10, 7, 0],
                    [5, "ne", "rt_err_type"],
                    [20, 1],
                    [12, 4, 8],
                    [4, 0, 7],
                    [3, 5, -16, 0],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ])
            ),
            ("xfn_s1n126@11:" + v + "rt_err_type" + bh)
        ],
        [
            "s1-neg-fphdr-way-a-call-trapping-callee",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n128",
                        0,
                        80,
                        True,
                        xav_pol_fphdr_plant_insts("xfn_s1n128", [[9, "xfn_s1n128_t"], [20, 0], [4, 0, 7], [1, 4, 5], [19, 5], [21]])
                    ],
                    ["xfn_s1n128_t", 0, 80, True, [[0, "xfn_s1n128_t"], [7, "rt_err_type"]]]
                ]
            ),
            ("xfn_s1n128@10:" + v + "xfn_s1n128_t" + bh)
        ],
        [
            "s1-neg-fphdr-way-b-jmp-trap",
            None,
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
            ("xfn_s1n129@8:" + v + "rt_err_type" + bh)
        ],
        [
            "s1-neg-r387-compact-post-push-sguard",
            None,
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
            None,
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
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_r387n3",
                        0,
                        80,
                        True,
                        [[0, "xfn_r387n3"], [18, 12], [4, 12, 9], [9, "xfn_r387n3_c"], [19, 12], [21]]
                    ],
                    [
                        "xfn_r387n3_c",
                        0,
                        80,
                        True,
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
            None,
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
            None,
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
            ("xfn_s1n130@9:" + v + "rt_err_type" + bh)
        ],
        [
            "s1-neg-fphdr-epilogue-jmp-trap",
            None,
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
            ("xfn_s1n132@9:" + v + "rt_err_type" + ah)
        ],
        [
            "s1-neg-fphdr-epilogue-call-trap-gc",
            None,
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
            ("xfn_s1n133@12:" + v + "rt_err_type" + ah)
        ],
        [
            "s1-neg-fphdr-epilogue-sub-store-jcc",
            None,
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
            ("xfn_s1n134@12:" + v + "rt_err_type" + ah)
        ],
        [
            "s1-neg-fphdr-epilogue-reframe-trap",
            None,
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
            ("xfn_s1n135@11:" + v + "rt_err_type" + bh)
        ],
        [
            "s1-neg-fphdr-epilogue-join-trap",
            None,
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
            ("xfn_s1n136@10:" + v + "rt_err_type" + ah)
        ]
    ], None)

# Neon-Rev R225 HIGH-1 seals: a flag-only cmp/test (op 10, 13, 22, 28) of r12 or r13 in a mir-nhr function steps
# through xav-amir-nhr-read-err instead of the xav-amir-exec-blk fast path (xav-amir-nhr-flag-read-p).
# local
def xav_pol_neg_s1_nhr_cmp_cases() -> list[Any]:
    r12 = " R4 violation: read of unsaved/uninitialized heap reg r12"
    r13 = " R4 violation: read of unsaved/uninitialized heap reg r13"
    return xav_pol_both_tiers([
        [
            "s1-neg-nhr-cmp-test-r13-oracle",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_s1n137",
                        2,
                        80,
                        True,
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
                        True,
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
            ("xfn_s1n137_leak@4:" + r13)
        ],
        [
            "s1-neg-nhr-cmp-r12-before-save-setcc",
            None,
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
            ("xfn_s1n138@5:" + r12)
        ],
        [
            "s1-neg-nhr-cmp-imm-r12-prefix",
            None,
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
            ("xfn_s1n139@1:" + r12)
        ],
        [
            "s1-neg-nhr-test-imm-r13-saved-unwritten",
            None,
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
            ("xfn_s1n140@6:" + r13)
        ],
        [
            "s1-neg-nhr-cmp-r13-rsi-prefix",
            None,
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
            ("xfn_s1n141@1:" + r13)
        ]
    ], xav_pol_neg_l1_l2_cases())

# Build an unprivileged AIR-bound x86-64 MIR dump with one function `fname` and instruction list `insts`.
# local
def xav_pol_air_bound_dump(fname: str, insts: list[Any]) -> list[Any]:
    return [
        sym("xa-air-mir-dump-v2"),
        "l2-neg",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [sym("block"), sym("b0"), [[sym("a"), sym("val")]], [sym("ret"), sym("a")]]
            ]
        ],
        [[fname, 0, 16, True, insts, None, [sym("ev"), 1]]]
    ]

# L1-Opus (x86-64 r12 nursery headroom) and L2-Opus (D4a privileged ops in unprivileged AIR-bound MIR in default mode).
# local
def xav_pol_neg_l1_l2_cases() -> list[Any]:
    return append(xav_pol_both_tiers([
        [
            "l1-neg-x64-r12-del-limit-check",
            None,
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
            None,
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
            None,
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
            None,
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
            None,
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
            None,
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
            None,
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
    ], None), append([
        [
            "l2-neg-x64-unpriv-air-in",
            None,
            xav_pol_air_bound_dump("xfn_l2n1", [[0, "xfn_l2n1"], [227], [4, 0, 7], [21]]),
            "xfn_l2n1@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 227"
        ],
        [
            "l2-neg-x64-unpriv-air-wrmsr",
            None,
            xav_pol_air_bound_dump("xfn_l2n2", [[0, "xfn_l2n2"], [234], [4, 0, 7], [21]]),
            "xfn_l2n2@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 234"
        ],
        [
            "l2-neg-x64-unpriv-air-hlt-dead",
            None,
            xav_pol_air_bound_dump("xfn_l2n3", [[0, "xfn_l2n3"], [4, 0, 7], [21], [237]]),
            "xfn_l2n3@3: forbidden privileged ISA op in unprivileged AIR-bound MIR: 237"
        ],
        [
            "t2-neg-x64-raw-mv-tail-rt",
            None,
            [
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_bad_mv",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("x"), sym("y")]]
                    ],
                    [
                        sym("func"),
                        "caller",
                        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [
                                sym("="),
                                [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
                                [sym("call"), [sym("sym"), sym("f_bad_mv")], sym("a"), sym("b")],
                                [
                                    sym("attr"),
                                    sym("abi"),
                                    [[sym("raw-mv")], [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val"), sym("val")]]
                                ]
                            ],
                            [sym("ret"), sym("r1")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "f_bad_mv"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "caller"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        [
            "t2-neg-x64-raw-mv-tail-op8",
            None,
            [
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_sv",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("x")]]
                    ],
                    [
                        sym("func"),
                        "f_bad_mv",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("x"), sym("y")]]
                    ],
                    [
                        sym("func"),
                        "caller",
                        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [
                                sym("="),
                                [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
                                [sym("call"), [sym("sym"), sym("f_bad_mv")], sym("a"), sym("b")],
                                [
                                    sym("attr"),
                                    sym("abi"),
                                    [[sym("raw-mv")], [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val"), sym("val")]]
                                ]
                            ],
                            [sym("ret"), sym("r1")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "f_sv"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ],
                    [
                        "xfn_f_bad_mv",
                        0,
                        0,
                        0,
                        [[0, "xfn_f_bad_mv"], [8, "xfn_f_sv"]],
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "f_bad_mv"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "caller"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ]
    ], xav_pol_neg_t2_rmv_cases()))

# Tier-2 x86-64 raw-mv indirect tail-jump (T05) and copied gs:[0] TC mv-count/mv-roots write negatives.
# local
def xav_pol_neg_t2_rmv_cases() -> list[Any]:
    return append([
        [
            "t2-neg-x64-raw-mv-tail-op60",
            None,
            [
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_bad_mv",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("x"), sym("y")]]
                    ],
                    [
                        sym("func"),
                        "sv",
                        [[sym("a"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("a")]]
                    ],
                    [
                        sym("func"),
                        "caller",
                        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [
                                sym("="),
                                [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
                                [sym("call"), [sym("sym"), sym("f_bad_mv")], sym("a"), sym("b")],
                                [
                                    sym("attr"),
                                    sym("abi"),
                                    [[sym("raw-mv")], [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val"), sym("val")]]
                                ]
                            ],
                            [sym("ret"), sym("r1")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "f_bad_mv"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ],
                    [
                        "xfn_sv",
                        0,
                        0,
                        0,
                        [[0, "xfn_sv"], [1, 0, 7], [21]],
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "sv"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "caller"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        [
            "t2-neg-x64-raw-mv-tc216-gs0-copy",
            None,
            [
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "xfn_mv",
                        [[sym("a"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), sym("closed-world"), sym("raw-mv")],
                        [sym("block"), sym("b0"), [[sym("a"), sym("val")]], [sym("ret"), sym("a"), sym("a")]]
                    ]
                ],
                [
                    [
                        "xfn_mv",
                        0,
                        16,
                        True,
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val"), sym("val")], [sym("raw-mv")]],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_mv@6: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
        ],
        [
            "t2-neg-x64-raw-mv-tc240-gs0-copy",
            None,
            [
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "xfn_mv",
                        [[sym("a"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), sym("closed-world"), sym("raw-mv")],
                        [sym("block"), sym("b0"), [[sym("a"), sym("val")]], [sym("ret"), sym("a"), sym("a")]]
                    ]
                ],
                [
                    [
                        "xfn_mv",
                        0,
                        16,
                        True,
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val"), sym("val")], [sym("raw-mv")]],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_mv@6: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
        ]
    ], append(
        xav_pol_neg_bsx_fpx_cases(),
        append(
            xav_pol_neg_t2_wrs_zgrd_cases(),
            append(
                xav_t2_neg_r1074_loop_phi_cases(),
                append(
                    xav_pol_neg_bsx_nz_prespill_cases(),
                    append(xav_pol_neg_fx_flag_slot_cases(), xav_pol_neg_fxret_adr_cases())
                )
            )
        )
    ))

# Negative controls for raw-mv `rt_x64_wr_slow`/`$f64` clobber seeding and `xav-zero-guard-shape` flag/cc bounds.
# local
def xav_pol_neg_t2_wrs_zgrd_cases() -> list[Any]:
    return [
        [
            "t2-neg-x64-raw-mv-wr-slow-clobbers-r11",
            None,
            [
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_wrs_bad",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("x"), sym("y")]]
                    ],
                    [
                        sym("func"),
                        "caller",
                        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [
                                sym("="),
                                [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
                                [sym("call"), [sym("sym"), sym("f_wrs_bad")], sym("a"), sym("b")],
                                [
                                    sym("attr"),
                                    sym("abi"),
                                    [[sym("raw-mv")], [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val"), sym("val")]]
                                ]
                            ],
                            [sym("ret"), sym("r1")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "f_wrs_bad"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "caller"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        [
            "t2-neg-x64-raw-mv-f64-clobbers-rax",
            None,
            [
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_dbl$f64",
                        [[sym("x"), sym("f64")]],
                        sym("->"),
                        [sym("f64")],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("x")]]
                    ],
                    [
                        sym("func"),
                        "caller",
                        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [
                                sym("="),
                                [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
                                [sym("call"), [sym("sym"), sym("f_rmv_f64")], sym("a"), sym("b")],
                                [
                                    sym("attr"),
                                    sym("abi"),
                                    [[sym("raw-mv")], [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val"), sym("val")]]
                                ]
                            ],
                            [sym("ret"), sym("r1")]
                        ]
                    ],
                    [
                        sym("func"),
                        "f_rmv_f64",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("x"), sym("y")]]
                    ]
                ],
                [
                    [
                        "xfn_f_dbl$f64",
                        0,
                        0,
                        0,
                        [[0, "xfn_f_dbl$f64"], [168, 0, 0], [21]],
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "f_dbl$f64"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("f64")], [sym("rets"), sym("f64")], sym("legacy")],
                                [sym("layout"), [0, sym("f64"), sym("fp"), sym("xmm0")]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "caller"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "f_rmv_f64"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ],
        [
            "zgrd-neg-and-rr-ucomisd-clobbers-flags",
            None,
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
            None,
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
    ]

# Negative regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards.
# local
def xav_pol_neg_bsx_fpx_cases() -> list[Any]:
    cal = ["xfn_bsxc_h", 0, 0, True, [[0, "xfn_bsxc_h"], [4, 0, 7], [21]]]
    return [
        [
            "bsx-neg-clob-bsr-cmovne-rsi",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_n1",
                        0,
                        0,
                        True,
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
                    cal
                ]
            ),
            "xfn_bsxc_n1@12: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-clob-bsr-dead-src",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_n2",
                        0,
                        0,
                        True,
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
                    cal
                ]
            ),
            "xfn_bsxc_n2@11: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-clob-bsr-dead-cmov-src",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_n3",
                        0,
                        0,
                        True,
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
                    cal
                ]
            ),
            "xfn_bsxc_n3@11: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-clob-bsr-self-src",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_n4",
                        0,
                        0,
                        True,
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
                    cal
                ]
            ),
            "xfn_bsxc_n4@11: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "fpx-neg-unguarded-f16c",
            None,
            xav_pol_dump("xfn_fpx_n1", 0, [[0, "xfn_fpx_n1"], [225, 0, 0], [4, 0, 7], [21]]),
            "xfn_fpx_n1@1: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-unguarded-fma3",
            None,
            xav_pol_dump("xfn_fpx_n2", 0, [[0, "xfn_fpx_n2"], [215, 0, 1, 2], [4, 0, 7], [21]]),
            "xfn_fpx_n2@1: numeric SIMD opcode 215 requires proven rt_has_avx2_fma guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-wrong-flag-fma-for-f16c",
            None,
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
            None,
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
            None,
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
            None,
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
            None,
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
            None,
            xav_pol_dump(
                "xfn_fpx_n8",
                0,
                [[0, "xfn_fpx_n8"], [4, 0, 7], [21], [0, 9207], [225, 0, 0], [4, 0, 7], [21]]
            ),
            "xfn_fpx_n8@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-unguarded-sse41",
            None,
            xav_pol_dump("xfn_fpx_n9", 0, [[0, "xfn_fpx_n9"], [262, 0, 1, 9], [4, 0, 7], [21]]),
            "xfn_fpx_n9@1: numeric SIMD opcode 262 requires proven rt_has_sse41 guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-wrong-flag-f16c-for-sse41",
            None,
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
            None,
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
            True,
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
            True,
            xav_pol_dump(
                "xfn_wrs_n2",
                0,
                [[0, "xfn_wrs_n2"], [4, 10, 4096], [9, "rt_x64_wr_slow"], [2, 0, 11, 0], [4, 0, 7], [21]]
            ),
            "xfn_wrs_n2@3: memory access through call-clobbered register r11"
        ],
        [
            "wrslow-neg-tc-ptr-in-r10",
            True,
            xav_pol_dump(
                "xfn_wrs_n3",
                0,
                [[0, "xfn_wrs_n3"], [70, 10, 0], [9, "rt_x64_wr_slow"], [4, 0, 7], [21]]
            ),
            "xfn_wrs_n3@2: thread-context pointer passed in r10 to rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-frame-ptr-in-r10",
            True,
            xav_pol_dump(
                "xfn_wrs_n4",
                0,
                [[0, "xfn_wrs_n4"], [1, 10, 4], [9, "rt_x64_wr_slow"], [4, 0, 7], [21]]
            ),
            "xfn_wrs_n4@2: frame pointer passed in r10 to rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-lea-rip",
            True,
            xav_pol_dump("xfn_wrs_n5", 0, [[0, "xfn_wrs_n5"], [15, 0, "rt_x64_wr_slow"], [4, 0, 7], [21]]),
            "xfn_wrs_n5@1: forbidden lea-rip of trap/unwind/non-local label: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-jmp",
            True,
            xav_pol_dump("xfn_wrs_n6", 0, [[0, "xfn_wrs_n6"], [4, 0, 7], [4, 10, 4096], [7, "rt_x64_wr_slow"]]),
            "xfn_wrs_n6@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-jmp-short",
            True,
            xav_pol_dump("xfn_wrs_n7", 0, [[0, "xfn_wrs_n7"], [4, 0, 7], [4, 10, 4096], [8, "rt_x64_wr_slow"]]),
            "xfn_wrs_n7@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-jcc",
            True,
            xav_pol_dump(
                "xfn_wrs_n8",
                0,
                [[0, "xfn_wrs_n8"], [28, 7, 7], [5, "e", "rt_x64_wr_slow"], [4, 0, 7], [21]]
            ),
            "xfn_wrs_n8@2: forbidden conditional branch to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-forbid-quad-lbl",
            True,
            xav_pol_dump("xfn_wrs_n9", 0, [[0, "xfn_wrs_n9"], [4, 0, 7], [21], [47, "rt_x64_wr_slow"]]),
            "xfn_wrs_n9@3: quad-label data word names a non-entry code label or forbidden runtime label: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-tail-tc-escape",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_wrs_tc_cal",
                        1,
                        80,
                        True,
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
                        True,
                        [[0, "xfn_wrs_tc_lau"], [70, 0, 0], [4, 10, 4096], [7, "rt_x64_wr_slow"]]
                    ]
                ]
            ),
            "xfn_wrs_tc_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "wrslow-neg-tail-fp-launder",
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_wrs_fp_cal",
                        1,
                        80,
                        True,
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
                        True,
                        [[0, "xfn_wrs_fp_lau"], [1, 0, 4], [4, 10, 4096], [7, "rt_x64_wr_slow"]]
                    ]
                ]
            ),
            "xfn_wrs_fp_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
        ],
        [
            "fpx-neg-unguarded-avx512-vpmullq",
            None,
            xav_pol_dump("xfn_fpx_n12", 0, [[0, "xfn_fpx_n12"], [264, 0, 1, 2], [4, 0, 7], [21]]),
            "xfn_fpx_n12@1: numeric SIMD opcode 264 requires proven rt_has_avx512vl_dq guard or byte-grounded CPU feature evidence"
        ],
        [
            "fpx-neg-wrong-flag-avx2-for-avx512-vprolq",
            None,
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
    ]

# Positive regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards.
# local
def xav_pol_pos_bsx_fpx_cases() -> list[Any]:
    cal = ["xfn_bsxc_hp", 0, 0, True, [[0, "xfn_bsxc_hp"], [4, 0, 7], [21]]]
    return [
        [
            "bsx-pos-clob-bsr-cmove-rsi-vec-ref",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_p1",
                        0,
                        0,
                        True,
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
                    cal
                ]
            )
        ],
        [
            "bsx-pos-clob-bsf-cmove-rsi-vec-ref",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bsxc_p2",
                        0,
                        0,
                        True,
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
                    cal
                ]
            )
        ],
        [
            "fpx-pos-f16c-widen-guarded-je",
            None,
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
            None,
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
            None,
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
            None,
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
            True,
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
            True,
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
            None,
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
            True,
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
    ]

# Positive twins: a mir-nhr function compares its saved, fully written r12 in every cmp/test form, a GC function's
# nursery compares keep the fast path, a trap while rbp still names the caller's frame (after `push rbp`) or after the
# second prologue's push-i, a prologue path joining an epilogue path at `pop rbp`, and the compiler's trap frame
# `push rbp; mov rbp, rsp; call trap`, whose return address fills `[rbp-8]` (over a planted word too), still verify.
# local
def xav_pol_pos_s1_nhr_fphdr_cases() -> list[Any]:
    return append(
        [
            [
                "s1-pos-fphdr-leaf-trap-frame",
                True,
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
                True,
                xav_pol_dump("xfn_s1p35", 0, xav_pol_fphdr_plant_insts("xfn_s1p35", [[9, "rt_err_type"], [75]]))
            ],
            [
                "s1-pos-nhr-cmp-saved-written-r12",
                True,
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
                True,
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
                True,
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
                True,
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
                True,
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
                True,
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
                None,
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
                None,
                xav_pol_fns_dump(
                    [
                        [
                            "xfn_r387p2_top",
                            0,
                            80,
                            True,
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
                            True,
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
        ],
        append(
            xav_pol_pos_bsx_fpx_cases(),
            append(
                xav_pol_pos_t2_wrs_zgrd_cases(),
                append(
                    xav_t2_pos_r1074_loop_phi_cases(),
                    append(
                        xav_pol_pos_bsx_nz_prespill_cases(),
                        append(xav_pol_pos_fx_flag_slot_cases(), xav_pol_pos_fxret_adr_cases())
                    )
                )
            )
        )
    )

# Positive regressions for raw-mv `rt_x64_wr_slow`/`rax-only`/`cca-set`/`setcc+movzx` seeding, `rt_x64_wr_slow`
# `aux.fx` preservation, and `xav-zero-guard-shape` (`and-rr` + pure XMM `pxor` + full x86-64 `setcc` cc-negation).
# local
def xav_pol_pos_t2_wrs_zgrd_cases() -> list[Any]:
    return [
        [
            "t2-pos-x64-raw-mv-wr-slow-gc-slot",
            None,
            [
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_wrs_mv",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("x"), sym("y"), sym("x")]]
                    ],
                    [
                        sym("func"),
                        "caller",
                        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [
                                sym("="),
                                [[sym("r0"), sym("val")], [sym("r1"), sym("val")], [sym("r2"), sym("val")]],
                                [sym("call"), [sym("sym"), sym("f_wrs_mv")], sym("a"), sym("b")],
                                [
                                    sym("attr"),
                                    sym("abi"),
                                    [
                                        [sym("raw-mv")],
                                        [sym("params"), sym("val"), sym("val")],
                                        [sym("rets"), sym("val"), sym("val"), sym("val")]
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("r2")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "f_wrs_mv"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "caller"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            "t2-pos-x64-raw-mv-rax-only-and-cca",
            None,
            [
                sym("xa-air-mir-dump-v2"),
                "m4b",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_rt_mv",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [sym("block"), sym("entry"), None, [sym("ret"), sym("x"), sym("y")]]
                    ],
                    [
                        sym("func"),
                        "caller",
                        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                        sym("->"),
                        [sym("val")],
                        [
                            sym("block"),
                            sym("entry"),
                            None,
                            [
                                sym("="),
                                [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
                                [sym("call"), [sym("sym"), sym("f_rt_mv")], sym("a"), sym("b")],
                                [
                                    sym("attr"),
                                    sym("abi"),
                                    [[sym("raw-mv")], [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val"), sym("val")]]
                                ]
                            ],
                            [sym("ret"), sym("r1")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "f_rt_mv"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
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
                        None,
                        [
                            sym("ev"),
                            1,
                            [sym("air-fn"), "caller"],
                            [
                                sym("tier2-v1"),
                                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            "wrs-pos-preserves-aux-fx",
            None,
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
            None,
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
            None,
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
            None,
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
    ]

# Positive regressions for pre-spill closure-guard alias preservation across GS/ALU/running-GC ops, NHR `bsf+cmove`
# full-def on `r13`, must-nonzero `bsf`/`bsr` guards (`sar`/`xor` + `je`), and zero-polarity tag-7 fixnum implications.
# local
def xav_pol_pos_bsx_nz_prespill_cases() -> list[Any]:
    cal = ["xfn_bnzp_h", 0, 0, True, [[0, "xfn_bnzp_h"], [4, 0, 7], [21]]]
    return [
        [
            "clo-pos-prespill-gs-imul-gcd",
            None,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnp2",
                        0,
                        112,
                        None,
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
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnp3",
                        0,
                        0,
                        True,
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
                    cal
                ]
            )
        ],
        [
            "bsx-pos-nz-xor-je-crossblk-bsr",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnp4",
                        1,
                        0,
                        True,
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
                    cal
                ]
            )
        ],
        [
            "impl-pos-tag7-zero-polarity-and-zmask-union",
            None,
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
    ]

# Negative regressions for `op 142` pre-spill overwrites, NHR `bsf` leaks, invalid nonzero guards, and tag-7 polarity/clobbers.
# local
def xav_pol_neg_bsx_nz_prespill_cases() -> list[Any]:
    cal = ["xfn_bnzn_h", 0, 0, True, [[0, "xfn_bnzn_h"], [4, 0, 7], [21]]]
    return [
        [
            "clo-neg-prespill-imm142-overwrite",
            None,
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
            None,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn3",
                        0,
                        112,
                        None,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn4",
                        0,
                        112,
                        None,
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
            True,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn5",
                        0,
                        112,
                        None,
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
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn6",
                        0,
                        0,
                        True,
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
                    cal
                ]
            ),
            "xfn_bnn6@12: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-nz-cmp-nonzero-je-bsf",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn7",
                        0,
                        0,
                        True,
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
                    cal
                ]
            ),
            "xfn_bnn7@12: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-nz-join-drops-bsf",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn8",
                        1,
                        0,
                        True,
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
                    cal
                ]
            ),
            "xfn_bnn8@15: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "bsx-neg-nz-clobbered-between-bsf",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_bnn9",
                        1,
                        0,
                        True,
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
                    cal
                ]
            ),
            "xfn_bnn9@13: call-clobbered register passed in rsi to rt_b_vec_ref"
        ],
        [
            "impl-neg-tag7-wrong-branch-jne",
            None,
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
            None,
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
            True,
            xav_pol_dump("xfn_avxc_n1", 0, [[0, "xfn_avxc_n1"], [270, 0, 1, 2, 32], [4, 0, 7], [21]]),
            "xfn_avxc_n1@1: invalid vcmppd operand in op 270"
        ],
        [
            "avx2-neg-vcmppd-arity4",
            True,
            xav_pol_dump("xfn_avxc_n2", 0, [[0, "xfn_avxc_n2"], [270, 0, 1, 2], [4, 0, 7], [21]]),
            "xfn_avxc_n2@1: invalid vcmppd operand in op 270"
        ],
        [
            "avx2-neg-vpcmpgtb-badreg",
            True,
            xav_pol_dump("xfn_avxc_n3", 0, [[0, "xfn_avxc_n3"], [268, 16, 1, 2], [4, 0, 7], [21]]),
            "xfn_avxc_n3@1: invalid VEX yyy operand in op 268"
        ],
        [
            "avx2-neg-vmovmskpd-raw-root",
            True,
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
            True,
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
    ]

# Build an x86-64 Tier-2 `-v2` dump for loop-carried unique-call `(phi call:C#0 param:grad)` + per-phi heap-clean
# epoch `pc:*`: `mode` is `'ok` (clean loop), `'no-upd` (backedge omits `mov rdi, rax`), `'hwrite` (heap store before
# `l.load`), or `'two-calls` (two distinct call sites to callee in the loop).
# local
def xav_t2_r1074_loop_phi_dump(mode: str) -> list[Any]:
    f15 = [
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64"),
        sym("f64")
    ]
    cparams = cons(sym("val"), append(f15, [sym("f64")]))
    cabi = [[sym("raw-f64-v2")], cons(sym("params"), cparams), [sym("rets"), sym("val")]]
    clayout = [
        [0, sym("val"), sym("gpr"), 0],
        [1, sym("f64"), sym("fp"), sym("xmm0")],
        [2, sym("f64"), sym("fp"), sym("xmm1")],
        [3, sym("f64"), sym("fp"), sym("xmm2")],
        [4, sym("f64"), sym("fp"), sym("xmm3")],
        [5, sym("f64"), sym("fp"), sym("xmm4")],
        [6, sym("f64"), sym("fp"), sym("xmm5")],
        [7, sym("f64"), sym("fp"), sym("xmm6")],
        [8, sym("f64"), sym("fp"), sym("xmm7")],
        [9, sym("f64"), sym("fp"), sym("xmm8")],
        [10, sym("f64"), sym("fp"), sym("xmm9")],
        [11, sym("f64"), sym("fp"), sym("xmm10")],
        [12, sym("f64"), sym("fp"), sym("xmm11")],
        [13, sym("f64"), sym("fp"), sym("xmm12")],
        [14, sym("f64"), sym("fp"), sym("xmm13")],
        [15, sym("f64"), sym("fp"), sym("xmm14")],
        [16, sym("f64"), sym("tier2"), 0]
    ]
    air_cal = [
        sym("func"),
        "f_lp",
        [
            [sym("g"), sym("val")],
            [sym("a0"), sym("f64")],
            [sym("a1"), sym("f64")],
            [sym("a2"), sym("f64")],
            [sym("a3"), sym("f64")],
            [sym("a4"), sym("f64")],
            [sym("a5"), sym("f64")],
            [sym("a6"), sym("f64")],
            [sym("a7"), sym("f64")],
            [sym("a8"), sym("f64")],
            [sym("a9"), sym("f64")],
            [sym("a10"), sym("f64")],
            [sym("a11"), sym("f64")],
            [sym("a12"), sym("f64")],
            [sym("a13"), sym("f64")],
            [sym("a14"), sym("f64")],
            [sym("s0"), sym("f64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), [sym("conv"), sym("raw-f64-v2")]],
        [sym("block"), sym("entry"), None, [sym("ret"), sym("g")]]
    ]
    air_loop = ([
        sym("block"),
        sym("body"),
        [[sym("bp"), sym("val")]],
        [sym("l.store"), [sym("type"), sym("f64")], sym("bp"), [sym("i"), 59], sym("x")],
        [
            sym("="),
            [sym("lv"), sym("f64")],
            [sym("l.load"), [sym("type"), sym("f64")], sym("bp"), [sym("i"), 59]]
        ],
        [
            sym("="),
            [sym("r"), sym("val")],
            [
                sym("call"),
                [sym("sym"), sym("f_lp")],
                sym("bp"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("lv")
            ],
            [sym("attr"), sym("abi"), cabi]
        ],
        [sym("jump"), sym("body"), sym("r")]
    ] if al_eq(mode, sym("hwrite")) else ([
        sym("block"),
        sym("body"),
        [[sym("bp"), sym("val")]],
        [
            sym("="),
            [sym("lv"), sym("f64")],
            [sym("l.load"), [sym("type"), sym("f64")], sym("bp"), [sym("i"), 59]]
        ],
        [
            sym("="),
            [sym("r0"), sym("val")],
            [
                sym("call"),
                [sym("sym"), sym("f_lp")],
                sym("bp"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("lv")
            ],
            [sym("attr"), sym("abi"), cabi]
        ],
        [
            sym("="),
            [sym("r"), sym("val")],
            [
                sym("call"),
                [sym("sym"), sym("f_lp")],
                sym("r0"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("lv")
            ],
            [sym("attr"), sym("abi"), cabi]
        ],
        [sym("jump"), sym("body"), sym("r")]
    ] if al_eq(mode, sym("two-calls")) else [
        sym("block"),
        sym("body"),
        [[sym("bp"), sym("val")]],
        [
            sym("="),
            [sym("lv"), sym("f64")],
            [sym("l.load"), [sym("type"), sym("f64")], sym("bp"), [sym("i"), 59]]
        ],
        [
            sym("="),
            [sym("r"), sym("val")],
            [
                sym("call"),
                [sym("sym"), sym("f_lp")],
                sym("bp"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("x"),
                sym("lv")
            ],
            [sym("attr"), sym("abi"), cabi]
        ],
        [sym("jump"), sym("body"), sym("r")]
    ]))
    mir_cal = [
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
        None,
        [
            sym("ev"),
            1,
            [sym("air-fn"), "f_lp"],
            [
                sym("tier2-v1"),
                [sym("sig"), cons(sym("params"), cparams), [sym("rets"), sym("val")], [sym("raw-f64-v2")]],
                cons(sym("layout"), clayout),
                1,
                0,
                [sym("entry-copy"), 5, 6, [0, "s0", 5, 0]],
                [sym("calls")]
            ]
        ]
    ]
    mir_body = ([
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
    ] if al_eq(mode, sym("no-upd")) else ([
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
    ] if al_eq(mode, sym("hwrite")) else ([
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
    ] if al_eq(mode, sym("two-calls")) else [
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
    ])))
    t2_calls = ([[10, "xfn_f_lp", 1, [0, "lv", 9]]] if al_eq(mode, sym("no-upd")) else ([[9, "xfn_f_lp", 1, [0, "lv", 8]]] if al_eq(mode, sym("hwrite")) else ([[8, "xfn_f_lp", 1, [0, "lv", 7]], [11, "xfn_f_lp", 1, [0, "lv", 10]]] if al_eq(mode, sym("two-calls")) else [[8, "xfn_f_lp", 1, [0, "lv", 7]]])))
    return [
        sym("xa-air-mir-dump-v2"),
        "m4b",
        None,
        [
            sym("air-module"),
            "m",
            air_cal,
            [
                sym("func"),
                "lp_drv",
                [[sym("grad"), sym("val")], [sym("x"), sym("f64")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("grad"), sym("val")], [sym("x"), sym("f64")]],
                    [sym("jump"), sym("body"), sym("grad")]
                ],
                air_loop
            ]
        ],
        [
            mir_cal,
            [
                "xfn_lp_drv",
                (1 if al_eq(mode, sym("no-upd")) else 0),
                32,
                0,
                mir_body,
                None,
                [
                    sym("ev"),
                    1,
                    [sym("air-fn"), "lp_drv"],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("f64")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("f64"), sym("fp"), sym("xmm0")]],
                        0,
                        16,
                        [sym("entry-copy"), 0, 0],
                        cons(sym("calls"), t2_calls)
                    ]
                ]
            ]
        ]
    ]

# Positive x86-64 Tier-2 loop-carried unique-call `(phi ...)` + `pc:*` fixture (R1074).
# local
def xav_t2_pos_r1074_loop_phi_cases() -> list[Any]:
    return [["t2-pos-r1074-loop-phi-uniq-call", None, xav_t2_r1074_loop_phi_dump(sym("ok"))]]

# Negative x86-64 Tier-2 loop-carried `(phi ...)` fixtures (R1074): missing backedge update, heap write before load,
# and two calls to the same callee in one loop.
# local
def xav_t2_neg_r1074_loop_phi_cases() -> list[Any]:
    return [
        [
            "t2-neg-r1074-loop-phi-missing-backedge",
            None,
            xav_t2_r1074_loop_phi_dump(sym("no-upd")),
            "Tier-2 out slot 0 stores token 'inst:8', expected '(load (phi call:f_lp#0 param:grad) 59)' for 'lv'"
        ],
        [
            "t2-neg-r1074-loop-phi-heap-write-before-load",
            None,
            xav_t2_r1074_loop_phi_dump(sym("hwrite")),
            "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
        ],
        [
            "t2-neg-r1074-loop-phi-two-calls-in-loop",
            None,
            xav_t2_r1074_loop_phi_dump(sym("two-calls")),
            "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
        ]
    ]

# Positive regression for `xav-fx-flag-slot-edge`: `mov rax, [rbp-56]; test al, 7; sete al; movzx rax, al;
# [nil-init other slots]; test rax, rax; je fail` refines `[rbp-56]` (initially `'nfx`) as a proven fixnum on fallthrough.
# local
def xav_pol_pos_fx_flag_slot_cases() -> list[Any]:
    return [
        [
            "fx-flag-slot-pos-intervening-nil-store",
            None,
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
    ]

# Adversarial negative regressions for `xav-fx-flag-slot-edge`: intervening overwrite of the tested slot,
# wrong `setne`+`je` polarity, and clobber of the materialized flag register must all reject with R1 violation.
# local
def xav_pol_neg_fx_flag_slot_cases() -> list[Any]:
    return [
        [
            "fx-flag-slot-neg-intervening-overwrite",
            None,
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
            None,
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
            None,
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
    ]

# Positive controls for `xav-fxret-step-noncall` (`op 56/57/61/27` fixnum preservation) and R2-03 SIMD lane extraction
# (`movdqu` + unaligned high-lane `mov` + `shl 32; sar 32` clearing `cd.adr` on clean raw SIMD spill slots).
# local
def xav_pol_pos_fxret_adr_cases() -> list[Any]:
    return [
        [
            "fxret-pos-op56-src-fixnum-and-neg-shl",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_fxrp1_cal",
                        0,
                        32,
                        True,
                        [[0, "xfn_fxrp1_cal"], [4, 7, 16], [56, 0, 7], [61, 0], [57, 0], [21]]
                    ],
                    [
                        "xfn_fxrp1_drv",
                        1,
                        80,
                        True,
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
            None,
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
    ]

# Adversarial negative regressions sealing `xav-fxret` soundness bypasses (`jne`/`je` self-fallthrough spoof,
# inverted `op 56` `mov-rr32` operand) and interprocedural R2-03 address-provenance leaks across `ret` and `call`.
# local
def xav_pol_neg_fxret_adr_cases() -> list[Any]:
    return [
        [
            "fxret-neg-self-fallthrough-jne-spoof",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_fxrn1_cal",
                        0,
                        32,
                        True,
                        [[0, "xfn_fxrn1_cal"], [1, 0, 7], [13, 0, 7], [5, "ne", 1], [0, 1], [21]]
                    ],
                    [
                        "xfn_fxrn1_drv",
                        1,
                        80,
                        True,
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
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_fxrn2_cal",
                        0,
                        32,
                        True,
                        [[0, "xfn_fxrn2_cal"], [1, 0, 7], [13, 0, 7], [5, "e", 1], [0, 1], [21]]
                    ],
                    [
                        "xfn_fxrn2_drv",
                        1,
                        80,
                        True,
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
            None,
            xav_pol_fns_dump(
                [
                    ["xfn_fxrn3_cal", 0, 32, True, [[0, "xfn_fxrn3_cal"], [4, 0, 0], [56, 0, 7], [21]]],
                    [
                        "xfn_fxrn3_drv",
                        1,
                        80,
                        True,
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
            None,
            xav_pol_dump("xfn_adrn1", 0, [[0, "xfn_adrn1"], [1, 0, 12], [21]]),
            "xfn_adrn1@2: address-derived or raw allocation pointer in rax passed to <return>"
        ],
        [
            "r203-neg-ret-leaks-masked-retaddr",
            None,
            xav_pol_dump(
                "xfn_adrn2",
                0,
                [[0, "xfn_adrn2"], [18, 5], [1, 5, 4], [20, 0], [2, 0, 5, 8], [31, 0, -8], [1, 4, 5], [19, 5], [21]]
            ),
            "xfn_adrn2@8: address-derived or raw allocation pointer in rax passed to <return>"
        ],
        [
            "r203-neg-ret-leaks-untag-hdr-ptr",
            None,
            xav_pol_dump("xfn_adrn3", 0, [[0, "xfn_adrn3"], [14, 0, 7, -5], [21]]),
            "xfn_adrn3@2: address-derived or raw allocation pointer in rax passed to <return>"
        ],
        [
            "r203-neg-call-passes-r12-to-user-fn",
            None,
            xav_pol_fns_dump(
                [
                    [
                        "xfn_adrn4_sink",
                        1,
                        80,
                        True,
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
                        True,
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
    ]

