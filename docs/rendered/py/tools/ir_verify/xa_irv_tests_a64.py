# [Alien pure view (python) | 30 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Build a 5-element AArch64 MIR dump fixture (no jump-table metadata).
# local
def xav_a64_dump(fname: str, insts: list[Any]) -> list[Any]:
    return [sym("xa-air-a64-mir-dump"), "a64-test", None, None, [[fname, 0, 32, True, insts]]]

# Build a two-function AArch64 MIR dump fixture (a verified sibling entry `xfn_w6sib` for tail-guard / closure targets).
# local
def xav_a64_dump2(fname: str, insts: list[Any]) -> list[Any]:
    return [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        None,
        None,
        [[fname, 0, 32, True, insts], ["xfn_w6sib", 0, 32, True, [[sym("lbl"), "xfn_w6sib"], [sym("ret")]]]]
    ]

# Build a 6-element AArch64 MIR dump fixture with explicit ordered jump-table metadata.
# local
def xav_a64_jtbl_dump(fname: str, insts: list[Any], jtbls: list[Any]) -> list[Any]:
    return [sym("xa-air-a64-mir-dump"), "a64-test", None, None, [[fname, 0, 32, True, insts, jtbls]]]

# Drive the shared ACR policy through the AArch64 verifier's direct call path.
# local
def xav_a64_acr_call(tgt: str) -> list[Any]:
    return xav_a64_dump("xfn_a64_acr_policy", append(
        [[sym("lbl"), "xfn_a64_acr_policy"], [sym("stp-pre"), 29, 30, 31, -2], [sym("mov-rr"), 29, 31]],
        cons([sym("bl"), tgt], [[sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("ret")]])
    ))

# Check AArch64 label admission only. The shared policy test asserts the arity table separately.
# local
def xav_a64_acr_pos(specs: list[tuple[str, int]], acc: list[Any]) -> list[Any]:
    if (specs is None):
        return acc
    else:
        tgt = head(head(specs))
        return xav_a64_acr_pos(tail(specs), cons([("a64-acr-public-" + tgt), None, xav_a64_acr_call(tgt)], acc))

# Check that AArch64 cannot call the same internal labels rejected on x86-64.
# local
def xav_a64_acr_neg(targets: list[str], acc: list[Any]) -> list[Any]:
    if (targets is None):
        return acc
    else:
        tgt = head(targets)
        return xav_a64_acr_neg(tail(targets), cons(
            [
                ("a64-acr-internal-" + tgt),
                None,
                xav_a64_acr_call(tgt),
                ("non-user-callable runtime routine: " + tgt)
            ],
            acc
        ))

# Positive AArch64 MIR fixtures `(name strict-also-p dump)`.
# local
def xav_a64_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-frameless-leaf",
            True,
            xav_a64_dump("xfn_a64p1", [[sym("lbl"), "xfn_a64p1"], [sym("add-i"), 0, 0, 8], [sym("dmb-ish")], [sym("ret")]])
        ],
        [
            "a64-pos-framed-cs-call",
            True,
            xav_a64_dump("xfn_a64p2", [
                [sym("lbl"), "xfn_a64p2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stur-x"), 16, 29, -8],
                [sym("stp-off"), 20, 19, 29, -3],
                [sym("mov-rr"), 19, 0],
                [sym("mov-rr"), 20, 1],
                [sym("bl"), "rt_b_cons"],
                [sym("ldp-off"), 20, 19, 29, -3],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-jtbl-cmp-cs",
            True,
            xav_a64_jtbl_dump("xfn_a64p3", [
                [sym("lbl"), "xfn_a64p3"],
                [sym("cmp-i"), 0, 2],
                [sym("bcond"), "cs", "xjtd_p3"],
                [sym("adr-lbl"), 16, "xjtbl_p3"],
                [sym("ldr-rx"), 16, 16, 0, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_p3"],
                [sym("movz"), 0, 7, 0],
                [sym("ret")],
                [sym("lbl"), "xjtd_p3"],
                [sym("movz"), 0, 15, 0],
                [sym("ret")]
            ], [["xjtbl_p3", "xjta_p3", "xjtd_p3"]])
        ],
        [
            "a64-pos-jtbl-and-bm",
            True,
            xav_a64_jtbl_dump("xfn_a64p4", [
                [sym("lbl"), "xfn_a64p4"],
                [sym("and-bm"), 1, 0, 0, 1],
                [sym("adr-lbl"), 16, "xjtbl_p4"],
                [sym("ldr-rx"), 16, 16, 1, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_p4"],
                [sym("movz"), 0, 7, 0],
                [sym("ret")],
                [sym("lbl"), "xjtd_p4"],
                [sym("movz"), 0, 15, 0],
                [sym("ret")]
            ], [["xjtbl_p4", "xjta_p4", "xjtd_p4", "xjtd_p4", "xjtd_p4"]])
        ],
        [
            "a64-pos-heap-bump-alloc",
            True,
            xav_a64_dump("xfn_a64p5", [
                [sym("lbl"), "xfn_a64p5"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("add-i"), 16, 27, 24],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Lslow"],
                [sym("mov-rr"), 0, 27],
                [sym("mov-rr"), 27, 16],
                [sym("b"), ".Ldone"],
                [sym("lbl"), ".Lslow"],
                [sym("movz"), 0, 24, 0],
                [sym("bl"), "rt_alloc"],
                [sym("lbl"), ".Ldone"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-verified-clo-blr",
            True,
            xav_a64_dump("xfn_a64p6", [
                [sym("lbl"), "xfn_a64p6"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lslow"],
                [sym("mov-rr"), 9, 0],
                [sym("ldur-x"), 16, 9, 4],
                [sym("blr"), 16],
                [sym("b"), ".Ldone"],
                [sym("lbl"), ".Lslow"],
                [sym("movz"), 0, 7, 0],
                [sym("lbl"), ".Ldone"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-strict-pure-clo",
            True,
            xav_a64_dump("xfn_a64p7", [[sym("lbl"), "xfn_a64p7"], [sym("adr-lbl-add"), 0, "rt_clo_car", 4], [sym("ret")]])
        ],
        [
            "a64-pos-tierA-ffi",
            None,
            xav_a64_dump("xfn_a64p8", [
                [sym("lbl"), "xfn_a64p8"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("bl"), "rt_ffi_read_u8"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-strict-u64-helpers",
            True,
            xav_a64_dump("xfn_a64p9", [
                [sym("lbl"), "xfn_a64p9"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("bl"), "rt_w1d_val_to_low_u64"],
                [sym("bl"), "rt_w1d_u64_to_val"],
                [sym("adr-lbl-add"), 0, "rt_clo_u64_add", 4],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ]
    ]

# Negative AArch64 MIR fixtures group 1: privileged/system ops, standalone brk, x18, and unvalidated br/blr.
# local
def xav_a64_neg_priv_cases() -> list[Any]:
    return [
        [
            "a64-neg-priv-svc",
            None,
            xav_a64_dump("xfn_a64n1", [[sym("lbl"), "xfn_a64n1"], [sym("movz"), 8, 93, 0], [sym("svc"), 0], [sym("ret")]]),
            "forbidden privileged/system instruction: svc"
        ],
        [
            "a64-neg-priv-hvc",
            True,
            xav_a64_dump("xfn_a64n2", [[sym("lbl"), "xfn_a64n2"], [sym("hvc"), 0], [sym("ret")]]),
            "forbidden privileged/system instruction under --strict-unpriv: hvc"
        ],
        [
            "a64-neg-priv-smc",
            True,
            xav_a64_dump("xfn_a64n3", [[sym("lbl"), "xfn_a64n3"], [sym("smc"), 0], [sym("ret")]]),
            "forbidden privileged/system instruction under --strict-unpriv: smc"
        ],
        [
            "a64-neg-priv-msr-tpidr",
            None,
            xav_a64_dump("xfn_a64n4", [[sym("lbl"), "xfn_a64n4"], [sym("msr-tpidr"), 0], [sym("ret")]]),
            "forbidden privileged/system instruction: msr-tpidr"
        ],
        [
            "a64-neg-priv-mrs-tpidr",
            None,
            xav_a64_dump("xfn_a64n5", [[sym("lbl"), "xfn_a64n5"], [sym("mrs-tpidr"), 0], [sym("ret")]]),
            "forbidden privileged/system instruction: mrs-tpidr"
        ],
        [
            "a64-neg-priv-dc-cvau",
            None,
            xav_a64_dump("xfn_a64n6", [[sym("lbl"), "xfn_a64n6"], [sym("dc-cvau"), 0], [sym("ret")]]),
            "forbidden privileged/system instruction: dc-cvau"
        ],
        [
            "a64-neg-standalone-brk",
            None,
            xav_a64_dump("xfn_a64n7", [[sym("lbl"), "xfn_a64n7"], [sym("brk"), 0], [sym("ret")]]),
            "forbidden standalone brk"
        ],
        [
            "a64-neg-write-x18",
            None,
            xav_a64_dump("xfn_a64n8", [[sym("lbl"), "xfn_a64n8"], [sym("movz"), 18, 1, 0], [sym("ret")]]),
            "forbidden write to platform register x18"
        ],
        [
            "a64-neg-unvalidated-br",
            None,
            xav_a64_dump("xfn_a64n9", [[sym("lbl"), "xfn_a64n9"], [sym("br"), 0]]),
            "unvalidated indirect branch br x0"
        ],
        [
            "a64-neg-unvalidated-blr",
            None,
            xav_a64_dump("xfn_a64n10", [
                [sym("lbl"), "xfn_a64n10"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("blr"), 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unvalidated indirect call blr x0"
        ],
        [
            "a64-neg-d4a-mrs-disallowed-sysreg",
            None,
            xav_a64_dump("xfn_a64n11", [[sym("lbl"), "xfn_a64n11"], [sym("mrs-sysreg"), 0, 16512], [sym("ret")]]),
            "disallowed mrs-sysreg encoding: 16512"
        ],
        [
            "a64-neg-d4a-msr-readonly-sysreg",
            None,
            xav_a64_dump("xfn_a64n12", [[sym("lbl"), "xfn_a64n12"], [sym("msr-sysreg"), 0, 22816], [sym("ret")]]),
            "disallowed msr-sysreg encoding: 22816"
        ],
        [
            "a64-neg-d4a-msr-from-x28",
            None,
            xav_a64_dump("xfn_a64n13", [[sym("lbl"), "xfn_a64n13"], [sym("msr-sysreg"), 28, 24345], [sym("ret")]]),
            "forbidden msr-sysreg from x28"
        ]
    ]

# Negative AArch64 MIR fixtures group 2: stack alignment, frame pairing, below-SP writes, x29/x30 & callee-saved.
# local
def xav_a64_neg_frame_cases() -> list[Any]:
    return [
        [
            "a64-neg-unaligned-sp",
            None,
            xav_a64_dump("xfn_a64n11", [
                [sym("lbl"), "xfn_a64n11"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 8],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unaligned stack pointer sp"
        ],
        [
            "a64-neg-write-below-sp",
            None,
            xav_a64_dump("xfn_a64n12", [[sym("lbl"), "xfn_a64n12"], [sym("stur-x"), 0, 31, -8], [sym("ret")]]),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-x29-clobber-saved-lr",
            None,
            xav_a64_dump("xfn_a64n13", [
                [sym("lbl"), "xfn_a64n13"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stur-x"), 0, 29, 8],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "overwrites saved x29/x30"
        ],
        [
            "a64-neg-x29-below-sp",
            None,
            xav_a64_dump("xfn_a64n14", [
                [sym("lbl"), "xfn_a64n14"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stur-x"), 0, 29, -32],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-corrupt-x29",
            None,
            xav_a64_dump("xfn_a64n15", [[sym("lbl"), "xfn_a64n15"], [sym("movz"), 29, 0, 0], [sym("ret")]]),
            "corrupted frame pointer x29"
        ],
        [
            "a64-neg-corrupt-x30",
            None,
            xav_a64_dump("xfn_a64n16", [[sym("lbl"), "xfn_a64n16"], [sym("movz"), 30, 0, 0], [sym("ret")]]),
            "corrupted link register x30"
        ],
        [
            "a64-neg-unbalanced-ret",
            None,
            xav_a64_dump("xfn_a64n17", [
                [sym("lbl"), "xfn_a64n17"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("ret")]
            ]),
            "unbalanced x29/x30 frame"
        ],
        [
            "a64-neg-call-unsaved-x30",
            None,
            xav_a64_dump("xfn_a64n18", [[sym("lbl"), "xfn_a64n18"], [sym("bl"), "rt_b_cons"], [sym("ret")]]),
            "clobbers unsaved link register x30"
        ],
        [
            "a64-neg-unrestored-x19",
            None,
            xav_a64_dump("xfn_a64n19", [
                [sym("lbl"), "xfn_a64n19"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("movz"), 19, 42, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register"
        ]
    ]

# Negative AArch64 MIR fixtures group 3: heap/TC integrity (x26/x27/x28), Tier A/B call policy, and branches/jtbls.
# local
def xav_a64_neg_policy_cases() -> list[Any]:
    return [
        [
            "a64-neg-clobber-x28",
            None,
            xav_a64_dump("xfn_a64n20", [[sym("lbl"), "xfn_a64n20"], [sym("movz"), 28, 0, 0], [sym("ret")]]),
            "forbidden modification of TC register x28"
        ],
        [
            "a64-neg-private-tc-store",
            None,
            xav_a64_dump("xfn_a64n21", [[sym("lbl"), "xfn_a64n21"], [sym("str-x"), 0, 28, 504], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + 504]"
        ],
        [
            "a64-neg-clobber-x26",
            None,
            xav_a64_dump("xfn_a64n22", [[sym("lbl"), "xfn_a64n22"], [sym("movz"), 26, 0, 0], [sym("ret")]]),
            "forbidden modification of heap-limit register x26"
        ],
        [
            "a64-neg-corrupt-x27",
            None,
            xav_a64_dump("xfn_a64n23", [[sym("lbl"), "xfn_a64n23"], [sym("movz"), 27, 0, 0], [sym("ret")]]),
            "corrupted heap pointer x27"
        ],
        [
            "a64-neg-unaligned-x27",
            None,
            xav_a64_dump("xfn_a64n24", [[sym("lbl"), "xfn_a64n24"], [sym("add-i"), 27, 27, 3], [sym("ret")]]),
            "unaligned or non-positive heap pointer bump on x27"
        ],
        [
            "a64-neg-unguarded-x27-mov",
            None,
            xav_a64_dump("xfn_a64n25", [[sym("lbl"), "xfn_a64n25"], [sym("add-i"), 16, 27, 24], [sym("mov-rr"), 27, 16], [sym("ret")]]),
            "corrupted heap pointer x27"
        ],
        [
            "a64-neg-call-rt-pal",
            None,
            xav_a64_dump("xfn_a64n26", [
                [sym("lbl"), "xfn_a64n26"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("bl"), "rt_pal_mprotect"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "non-user-callable runtime routine: rt_pal_mprotect"
        ],
        [
            "a64-neg-call-rt-gc-run",
            None,
            xav_a64_dump("xfn_a64n27", [
                [sym("lbl"), "xfn_a64n27"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("bl"), "rt_gc_run"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "non-user-callable runtime routine: rt_gc_run"
        ],
        [
            "a64-neg-strict-write-file",
            True,
            xav_a64_dump("xfn_a64n28", [
                [sym("lbl"), "xfn_a64n28"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("bl"), "rt_b_write_file"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file"
        ],
        [
            "a64-neg-strict-ffi",
            True,
            xav_a64_dump("xfn_a64n29", [
                [sym("lbl"), "xfn_a64n29"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("bl"), "rt_ffi_read_u8"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8"
        ],
        [
            "a64-neg-strict-clo-write",
            True,
            xav_a64_dump("xfn_a64n30", [[sym("lbl"), "xfn_a64n30"], [sym("adr-lbl-add"), 0, "rt_clo_write_file", 4], [sym("ret")]]),
            "forbidden adr-lbl of effectful builtin closure under --strict-unpriv: rt_clo_write_file"
        ],
        [
            "a64-neg-strict-cross-unit",
            True,
            xav_a64_dump("xfn_a64n31", [
                [sym("lbl"), "xfn_a64n31"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("bl"), "xfn_external_unverified"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden cross-unit call/jump under --strict-unpriv: xfn_external_unverified"
        ],
        [
            "a64-neg-undef-local-br",
            None,
            xav_a64_dump("xfn_a64n32", [[sym("lbl"), "xfn_a64n32"], [sym("b"), ".Lmissing_target"]]),
            "branch to undefined local label: .Lmissing_target"
        ],
        [
            "a64-neg-jtbl-oob",
            None,
            xav_a64_jtbl_dump("xfn_a64n33", [
                [sym("lbl"), "xfn_a64n33"],
                [sym("cmp-i"), 0, 3],
                [sym("bcond"), "cs", "xjtd_n33"],
                [sym("adr-lbl"), 16, "xjtbl_n33"],
                [sym("ldr-rx"), 16, 16, 0, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_n33"],
                [sym("movz"), 0, 7, 0],
                [sym("ret")],
                [sym("lbl"), "xjtd_n33"],
                [sym("movz"), 0, 15, 0],
                [sym("ret")]
            ], [["xjtbl_n33", "xjta_n33", "xjtd_n33"]]),
            "exceeds table span 2"
        ],
        [
            "a64-neg-jtbl-signed-ge",
            None,
            xav_a64_jtbl_dump("xfn_a64n34", [
                [sym("lbl"), "xfn_a64n34"],
                [sym("cmp-i"), 0, 2],
                [sym("bcond"), "ge", "xjtd_n34"],
                [sym("adr-lbl"), 16, "xjtbl_n34"],
                [sym("ldr-rx"), 16, 16, 0, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_n34"],
                [sym("movz"), 0, 7, 0],
                [sym("ret")],
                [sym("lbl"), "xjtd_n34"],
                [sym("movz"), 0, 15, 0],
                [sym("ret")]
            ], [["xjtbl_n34", "xjta_n34", "xjtd_n34"]]),
            "not proven in [0, 2)"
        ],
        [
            "a64-neg-jtbl-nometa",
            None,
            xav_a64_dump("xfn_a64n35", [
                [sym("lbl"), "xfn_a64n35"],
                [sym("movz"), 0, 0, 0],
                [sym("adr-lbl"), 16, "xjtbl_n35"],
                [sym("ldr-rx"), 16, 16, 0, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_n35"],
                [sym("ret")]
            ]),
            "missing jump-table metadata for xjtbl_n35"
        ],
        [
            "a64-neg-fp-copy-clobber-lr",
            None,
            xav_a64_dump("xfn_a64n36", [
                [sym("lbl"), "xfn_a64n36"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("add-i"), 17, 29, 8],
                [sym("str-x"), 0, 17, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "overwrites saved x29/x30"
        ],
        [
            "a64-neg-fp-copy-below-sp",
            None,
            xav_a64_dump("xfn_a64n37", [
                [sym("lbl"), "xfn_a64n37"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("sub-i"), 17, 29, 512],
                [sym("str-x"), 0, 17, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-tc-copy-private-store",
            None,
            xav_a64_dump("xfn_a64n38", [[sym("lbl"), "xfn_a64n38"], [sym("add-i"), 17, 28, 504], [sym("str-x"), 0, 17, 0], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + 504]"
        ],
        [
            "a64-neg-adr-str-rt-global",
            None,
            xav_a64_dump("xfn_a64n39", [[sym("lbl"), "xfn_a64n39"], [sym("adr-str-x"), 0, 17, "rt_sa_main_tc"], [sym("ret")]]),
            "forbidden adr-str-x to non-global/counter label: rt_sa_main_tc"
        ]
    ]

# Negative AArch64 MIR fixtures group 4: adversarial red-team hardening (C1-C4, H1-H3, M1-M4).
# local
def xav_a64_neg_hardening_cases() -> list[Any]:
    return [
        [
            "a64-neg-c1-stp-pre-x28",
            None,
            xav_a64_dump("xfn_a64c1a", [[sym("lbl"), "xfn_a64c1a"], [sym("stp-pre"), 0, 1, 28, 8], [sym("ret")]]),
            "forbidden stp-pre writeback on non-sp base x28"
        ],
        [
            "a64-neg-c1-ldp-post-x28",
            None,
            xav_a64_dump("xfn_a64c1b", [[sym("lbl"), "xfn_a64c1b"], [sym("ldp-post"), 0, 1, 28, 2], [sym("ret")]]),
            "forbidden ldp-post writeback on non-sp base x28"
        ],
        [
            "a64-neg-c2-launder-orr-x28",
            None,
            xav_a64_dump("xfn_a64c2a", [[sym("lbl"), "xfn_a64c2a"], [sym("orr-r"), 0, 31, 28], [sym("str-x"), 1, 0, 504], [sym("ret")]]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-c2-launder-add-lsl-x28",
            None,
            xav_a64_dump("xfn_a64c2b", [
                [sym("lbl"), "xfn_a64c2b"],
                [sym("movz"), 1, 0, 0],
                [sym("add-r-lsl"), 0, 28, 1, 0],
                [sym("str-x"), 1, 0, 504],
                [sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-c2-launder-csel-x29",
            None,
            xav_a64_dump("xfn_a64c2c", [
                [sym("lbl"), "xfn_a64c2c"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("csel"), 0, 29, 1, "eq"],
                [sym("str-x"), 2, 0, 8],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-c2-launder-fmov-x28",
            None,
            xav_a64_dump("xfn_a64c2d", [
                [sym("lbl"), "xfn_a64c2d"],
                [sym("fmov-dx"), 0, 28],
                [sym("fmov-xd"), 1, 0],
                [sym("str-x"), 2, 1, 504],
                [sym("ret")]
            ]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD"
        ],
        [
            "a64-neg-c2-escape-x28-mem",
            None,
            xav_a64_dump("xfn_a64c2e", [[sym("lbl"), "xfn_a64c2e"], [sym("str-x"), 28, 0, 0], [sym("ret")]]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-c2-tc-base-reload",
            None,
            xav_a64_dump("xfn_a64c2f", [[sym("lbl"), "xfn_a64c2f"], [sym("ldr-x"), 0, 28, 0], [sym("str-x"), 1, 0, 504], [sym("ret")]]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-c3-unframed-sp-alias",
            None,
            xav_a64_dump("xfn_a64c3", [[sym("lbl"), "xfn_a64c3"], [sym("mov-rr"), 0, 31], [sym("stur-x"), 1, 0, -16], [sym("ret")]]),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-c4-onesided-ptr-merge",
            None,
            xav_a64_dump("xfn_a64c4", [
                [sym("lbl"), "xfn_a64c4"],
                [sym("cbz"), 1, ".Lc4_b"],
                [sym("movz"), 0, 0, 0],
                [sym("b"), ".Lc4_m"],
                [sym("lbl"), ".Lc4_b"],
                [sym("mov-rr"), 0, 28],
                [sym("lbl"), ".Lc4_m"],
                [sym("str-x"), 2, 0, 504],
                [sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-h1-sp-clobber-saved-fp",
            None,
            xav_a64_dump("xfn_a64h1a", [
                [sym("lbl"), "xfn_a64h1a"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("str-x"), 0, 31, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "overwrites saved x29/x30 or caller frame"
        ],
        [
            "a64-neg-h1-sp-clobber-cs-save",
            None,
            xav_a64_dump("xfn_a64h1b", [
                [sym("lbl"), "xfn_a64h1b"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stur-x"), 19, 29, -16],
                [sym("movz"), 19, 99, 0],
                [sym("str-x"), 0, 31, 0],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register"
        ],
        [
            "a64-neg-h2-unk-x2-store",
            None,
            xav_a64_dump("xfn_a64h2", [[sym("lbl"), "xfn_a64h2"], [sym("orr-r"), 2, 31, 28], [sym("str-x"), 0, 2, 0], [sym("ret")]]),
            "store through unknown-offset frame/TC pointer x2"
        ],
        [
            "a64-neg-h3-flag-sp-escape",
            None,
            xav_a64_dump("xfn_a64h3a", [
                [sym("lbl"), "xfn_a64h3a"],
                [sym("ldr-x"), 9, 28, 208],
                [sym("cbz"), 9, ".Lh3a"],
                [sym("ldr-x"), 29, 9, 8],
                [sym("mov-rr"), 31, 16],
                [sym("ret")],
                [sym("lbl"), ".Lh3a"],
                [sym("ret")]
            ]),
            "corrupted frame pointer x29"
        ],
        [
            "a64-neg-h3-fake-unwind-tail",
            None,
            xav_a64_dump("xfn_a64h3b", [
                [sym("lbl"), "xfn_a64h3b"],
                [sym("ldr-x"), 29, 9, 8],
                [sym("ldr-x"), 16, 9, 16],
                [sym("mov-rr"), 31, 16],
                [sym("ldr-x"), 16, 9, 24],
                [sym("br"), 16]
            ]),
            "catch unwind tail without verified non-null catch-top in x9"
        ],
        [
            "a64-neg-m1-unchecked-x27-bump",
            None,
            xav_a64_dump("xfn_a64m1", [[sym("lbl"), "xfn_a64m1"], [sym("add-i"), 27, 27, 16], [sym("ret")]]),
            "unchecked heap pointer bump on x27 without x26 limit proof"
        ],
        [
            "a64-neg-m3-paciasp",
            None,
            xav_a64_dump("xfn_a64m3a", [[sym("lbl"), "xfn_a64m3a"], [sym("paciasp")], [sym("ret")]]),
            "forbidden privileged/system instruction: paciasp"
        ],
        [
            "a64-neg-m3-autiasp",
            None,
            xav_a64_dump("xfn_a64m3b", [[sym("lbl"), "xfn_a64m3b"], [sym("autiasp")], [sym("ret")]]),
            "forbidden privileged/system instruction: autiasp"
        ],
        [
            "a64-neg-m3-bti",
            None,
            xav_a64_dump("xfn_a64m3c", [[sym("lbl"), "xfn_a64m3c"], [sym("bti")], [sym("ret")]]),
            "forbidden privileged/system instruction: bti"
        ],
        [
            "a64-neg-m3-retaa",
            None,
            xav_a64_dump("xfn_a64m3d", [[sym("lbl"), "xfn_a64m3d"], [sym("retaa")]]),
            "forbidden privileged/system instruction: retaa"
        ],
        [
            "a64-neg-m3-braa",
            None,
            xav_a64_dump("xfn_a64m3e", [[sym("lbl"), "xfn_a64m3e"], [sym("braa"), 0, 1]]),
            "forbidden privileged/system instruction: braa"
        ],
        [
            "a64-neg-m3-dc-zva",
            None,
            xav_a64_dump("xfn_a64m3f", [[sym("lbl"), "xfn_a64m3f"], [sym("dc-zva"), 0], [sym("ret")]]),
            "forbidden privileged/system instruction: dc-zva"
        ],
        [
            "a64-neg-m3-dc-civac",
            True,
            xav_a64_dump("xfn_a64m3g", [[sym("lbl"), "xfn_a64m3g"], [sym("dc-civac"), 0], [sym("ret")]]),
            "forbidden privileged/system instruction under --strict-unpriv: dc-civac"
        ],
        [
            "a64-neg-m3-mrs-cntvct",
            None,
            xav_a64_dump("xfn_a64m3h", [[sym("lbl"), "xfn_a64m3h"], [sym("mrs-cntvct"), 0], [sym("ret")]]),
            "forbidden privileged/system instruction: mrs-cntvct"
        ],
        [
            "a64-neg-m3-sys",
            None,
            xav_a64_dump("xfn_a64m3i", [[sym("lbl"), "xfn_a64m3i"], [sym("sys"), 0, 0, 0, 0], [sym("ret")]]),
            "forbidden privileged/system instruction: sys"
        ],
        [
            "a64-neg-m4-and-bm-sp",
            None,
            xav_a64_dump("xfn_a64m4", [[sym("lbl"), "xfn_a64m4"], [sym("and-bm"), 31, 0, 0, 3], [sym("ret")]]),
            "invalid logical bitmask operand (rd=31 writes sp)"
        ],
        [
            "a64-neg-tc-wide-stp-spill",
            None,
            xav_a64_dump("xfn_a64tw", [[sym("lbl"), "xfn_a64tw"], [sym("stp-q-off"), 0, 1, 28, 16], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + 256]"
        ],
        [
            "a64-neg-clo-self-clobber-and",
            None,
            xav_a64_dump("xfn_a64csc", [
                [sym("lbl"), "xfn_a64csc"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("and-bm"), 0, 0, 0, 2],
                [sym("cmp-i"), 0, 4],
                [sym("bcond"), "ne", ".Lbad"],
                [sym("ldur-x"), 16, 0, 4],
                [sym("blr"), 16],
                [sym("lbl"), ".Lbad"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unvalidated indirect call blr x16"
        ]
    ]

# Negative AArch64 MIR fixtures group 5: Round-2 adversarial fixes (A-1..A-3, B-H1, B-H2).
# local
def xav_a64_neg_round2_cases() -> list[Any]:
    return [
        [
            "a64-neg-a1-crec-merge-launder",
            None,
            xav_a64_dump("xfn_a64a1", [
                [sym("lbl"), "xfn_a64a1"],
                [sym("cbz"), 1, ".La1_b"],
                [sym("movz"), 17, 8704, 0],
                [sym("add-r"), 2, 28, 17],
                [sym("b"), ".La1_m"],
                [sym("lbl"), ".La1_b"],
                [sym("movz"), 2, 0, 0],
                [sym("lbl"), ".La1_m"],
                [sym("str-x"), 0, 2, 0],
                [sym("ret")]
            ]),
            "unverified catch record field store at [x28 + 8704]"
        ],
        [
            "a64-neg-a2-adr-str-escape-x28",
            None,
            xav_a64_dump("xfn_a64a2", [[sym("lbl"), "xfn_a64a2"], [sym("adr-str-x"), 28, 17, "xglb_leak"], [sym("ret")]]),
            "forbidden adr-str-x escaping TC/frame/stack pointer"
        ],
        [
            "a64-neg-a3-casal-clobber-x28",
            None,
            xav_a64_dump("xfn_a64a3a", [[sym("lbl"), "xfn_a64a3a"], [sym("casal-x"), 28, 0, 1], [sym("ret")]]),
            "forbidden modification of TC register x28"
        ],
        [
            "a64-neg-a3-casal-clobber-x19",
            None,
            xav_a64_dump("xfn_a64a3c", [[sym("lbl"), "xfn_a64a3c"], [sym("casal-x"), 19, 0, 1], [sym("ret")]]),
            "unrestored callee-saved register"
        ],
        [
            "a64-neg-a3-casal-escape-x28",
            None,
            xav_a64_dump("xfn_a64a3b", [[sym("lbl"), "xfn_a64a3b"], [sym("casal-x"), 0, 28, 1], [sym("ret")]]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-bh1-stale-hp-pre",
            None,
            xav_a64_dump("xfn_a64bh1", [
                [sym("lbl"), "xfn_a64bh1"],
                [sym("add-i"), 16, 27, 2048],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Lbh1_s"],
                [sym("add-i"), 27, 27, 2048],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Lbh1_s"],
                [sym("add-i"), 27, 27, 2048],
                [sym("ret")],
                [sym("lbl"), ".Lbh1_s"],
                [sym("ret")]
            ]),
            "unchecked heap pointer bump on x27 without x26 limit proof"
        ],
        [
            "a64-neg-bh2-clobber-saved-x9",
            None,
            xav_a64_dump("xfn_a64bh2", [
                [sym("lbl"), "xfn_a64bh2"],
                [sym("ldr-x"), 9, 28, 208],
                [sym("cbz"), 9, ".Lbh2_z"],
                [sym("stp-pre"), 9, 30, 31, -2],
                [sym("str-x"), 0, 31, 0],
                [sym("ldp-post"), 9, 30, 31, 2],
                [sym("ldr-x"), 29, 9, 8],
                [sym("ldr-x"), 16, 9, 16],
                [sym("mov-rr"), 31, 16],
                [sym("ldr-x"), 16, 9, 24],
                [sym("br"), 16],
                [sym("lbl"), ".Lbh2_z"],
                [sym("ret")]
            ]),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ]
    ]

# Negative AArch64 MIR fixtures group 6 (B4 red-team, part 1): the B4-1 ldp-post x29/x30 reload and B4-3 catch
# record head fixes, then LSE/exclusive/indexed stores, TC span edges, sp arithmetic and frame pairing shapes.
# local
def xav_a64_neg_b4_cases_a() -> list[Any]:
    return [
        [
            "a64-neg-b4-ldp-post-x30",
            None,
            xav_a64_dump("xfn_b4n1", [
                [sym("lbl"), "xfn_b4n1"],
                [sym("stp-pre"), 0, 1, 31, -2],
                [sym("ldp-post"), 1, 30, 31, 2],
                [sym("ret")]
            ]),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ],
        [
            "a64-neg-b4-ldp-post-x29",
            None,
            xav_a64_dump("xfn_b4n2", [
                [sym("lbl"), "xfn_b4n2"],
                [sym("stp-pre"), 0, 1, 31, -2],
                [sym("ldp-post"), 29, 2, 31, 2],
                [sym("ret")]
            ]),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ],
        [
            "a64-neg-b4-ldp-post-9-30-unverified",
            None,
            xav_a64_dump("xfn_b4n3", [
                [sym("lbl"), "xfn_b4n3"],
                [sym("stp-pre"), 9, 0, 31, -2],
                [sym("ldp-post"), 9, 30, 31, 2],
                [sym("ret")]
            ]),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ],
        [
            "a64-neg-b4-fps-unframed-clobber-lr",
            True,
            xav_a64_dump("xfn_b4r1", [
                [sym("lbl"), "xfn_b4r1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("str-x"), 0, 31, 8],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "store overwrites saved x29/x30 or caller frame"
        ],
        [
            "a64-neg-b4-forge-initial-frame-handler",
            True,
            xav_a64_dump("xfn_b4r2", [
                [sym("lbl"), "xfn_b4r2"],
                [sym("add-i12"), 1, 28, 2],
                [sym("add-i"), 1, 1, 512],
                [sym("str-x"), 0, 1, 24],
                [sym("str-x"), 1, 28, 208],
                [sym("ldr-x"), 9, 28, 208],
                [sym("cbz"), 9, ".Lb4r2"],
                [sym("ldr-x"), 29, 9, 8],
                [sym("ldr-x"), 16, 9, 16],
                [sym("mov-rr"), 31, 16],
                [sym("ldr-x"), 16, 9, 24],
                [sym("br"), 16],
                [sym("lbl"), ".Lb4r2"],
                [sym("ret")]
            ]),
            "unverified catch record field store at [x28 + 8728]"
        ],
        [
            "a64-neg-b4-catch-top-integer",
            True,
            xav_a64_dump("xfn_b4r3", [[sym("lbl"), "xfn_b4r3"], [sym("movz"), 0, 4660, 0], [sym("str-x"), 0, 28, 208], [sym("ret")]]),
            "catch top [x28 + 208] set to an unverified catch record"
        ],
        [
            "a64-neg-b4-catch-top-str-w-212",
            True,
            xav_a64_dump("xfn_b4r6", [[sym("lbl"), "xfn_b4r6"], [sym("movz"), 0, 4660, 0], [sym("str-w"), 0, 28, 212], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + 212]"
        ],
        [
            "a64-neg-b4-catch-top-str-b-209",
            True,
            xav_a64_dump("xfn_b4r7", [[sym("lbl"), "xfn_b4r7"], [sym("movz"), 0, 52, 0], [sym("str-b"), 0, 28, 209], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + 209]"
        ],
        [
            "a64-neg-b4-catch-top-stur-204",
            True,
            xav_a64_dump("xfn_b4r8", [[sym("lbl"), "xfn_b4r8"], [sym("movz"), 0, 52, 0], [sym("stur-x"), 0, 28, 204], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + 204]"
        ],
        [
            "a64-neg-b4-crec-handler-integer",
            True,
            xav_a64_dump("xfn_b4r4", [
                [sym("lbl"), "xfn_b4r4"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("ldr-x"), 9, 28, 208],
                [sym("add-i"), 10, 9, 32],
                [sym("movz"), 12, 63392, 0],
                [sym("add-r"), 11, 28, 12],
                [sym("cmp-r"), 10, 11],
                [sym("bcond"), "cs", ".Lb4r4"],
                [sym("movz"), 0, 4660, 0],
                [sym("str-x"), 9, 10, 0],
                [sym("str-x"), 29, 10, 8],
                [sym("mov-rr"), 12, 31],
                [sym("str-x"), 12, 10, 16],
                [sym("str-x"), 0, 10, 24],
                [sym("str-x"), 10, 28, 208],
                [sym("lbl"), ".Lb4r4"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "catch record field store outside the verified catch-enter sequence"
        ],
        [
            "a64-neg-b4-stp-head-wrong-field",
            True,
            xav_a64_dump("xfn_b4r5", [
                [sym("lbl"), "xfn_b4r5"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("ldr-x"), 1, 28, 208],
                [sym("add-i12"), 2, 28, 2],
                [sym("add-i"), 2, 2, 528],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unverified catch record field store at [x28 + 8720]"
        ],
        [
            "a64-neg-b4-crec-stp-head-plain",
            True,
            xav_a64_dump("xfn_b4n4", [
                [sym("lbl"), "xfn_b4n4"],
                [sym("ldr-x"), 1, 28, 208],
                [sym("add-i"), 2, 1, 32],
                [sym("movz"), 12, 63392, 0],
                [sym("add-r"), 11, 28, 12],
                [sym("cmp-r"), 2, 11],
                [sym("bcond"), "cs", ".Lf"],
                [sym("movz"), 0, 5, 0],
                [sym("stp-off"), 0, 29, 2, 0],
                [sym("lbl"), ".Lf"],
                [sym("ret")]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-b4-crec-stp-head-not-fp",
            True,
            xav_a64_dump("xfn_b4n5", [
                [sym("lbl"), "xfn_b4n5"],
                [sym("ldr-x"), 1, 28, 208],
                [sym("add-i"), 2, 1, 32],
                [sym("movz"), 12, 63392, 0],
                [sym("add-r"), 11, 28, 12],
                [sym("cmp-r"), 2, 11],
                [sym("bcond"), "cs", ".Lf"],
                [sym("stp-off"), 1, 29, 2, 1],
                [sym("lbl"), ".Lf"],
                [sym("ret")]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-b4-stlxr-x28",
            None,
            xav_a64_dump("xfn_b4n6", [[sym("lbl"), "xfn_b4n6"], [sym("stlxr-x"), 1, 0, 28], [sym("ret")]]),
            "forbidden indexed/atomic store through frame/stack/TC base x28"
        ],
        [
            "a64-neg-b4-ldaddal-sp",
            None,
            xav_a64_dump("xfn_b4n7", [[sym("lbl"), "xfn_b4n7"], [sym("ldaddal-x"), 0, 1, 31], [sym("ret")]]),
            "forbidden indexed/atomic store through frame/stack/TC base x31"
        ],
        [
            "a64-neg-b4-swpal-x29",
            None,
            xav_a64_dump("xfn_b4n8", [
                [sym("lbl"), "xfn_b4n8"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("swpal-x"), 0, 1, 29],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden indexed/atomic store through frame/stack/TC base x29"
        ],
        [
            "a64-neg-b4-str-rx-sp",
            None,
            xav_a64_dump("xfn_b4n9", [[sym("lbl"), "xfn_b4n9"], [sym("str-rx"), 0, 31, 1, 0], [sym("ret")]]),
            "forbidden indexed/atomic store through frame/stack/TC base x31"
        ],
        [
            "a64-neg-b4-stur-neg-tc",
            None,
            xav_a64_dump("xfn_b4n10", [[sym("lbl"), "xfn_b4n10"], [sym("stur-x"), 0, 28, -8], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + -8]"
        ],
        [
            "a64-neg-b4-tc-pair-span",
            None,
            xav_a64_dump("xfn_b4n11", [[sym("lbl"), "xfn_b4n11"], [sym("stp-off"), 0, 1, 28, 32], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + 256]"
        ],
        [
            "a64-neg-b4-sp-add-ext-dyn",
            None,
            xav_a64_dump("xfn_b4n12", [[sym("lbl"), "xfn_b4n12"], [sym("add-ext"), 31, 31, 0], [sym("ret")]]),
            "unknown dynamic sp adjustment"
        ],
        [
            "a64-neg-b4-sp-mov-rr",
            None,
            xav_a64_dump("xfn_b4n13", [[sym("lbl"), "xfn_b4n13"], [sym("mov-rr"), 31, 0], [sym("ret")]]),
            "untracked modification of sp"
        ],
        [
            "a64-neg-b4-sp-from-gpr",
            None,
            xav_a64_dump("xfn_b4n14", [[sym("lbl"), "xfn_b4n14"], [sym("add-i"), 31, 0, 16], [sym("ret")]]),
            "sp set from non-sp base register"
        ],
        [
            "a64-neg-b4-sp-unaligned-sub12",
            None,
            xav_a64_dump("xfn_b4n15", [[sym("lbl"), "xfn_b4n15"], [sym("sub-i"), 31, 31, 24], [sym("ret")]]),
            "unaligned stack pointer sp (-24)"
        ],
        [
            "a64-neg-b4-sp-raise-unframed",
            None,
            xav_a64_dump("xfn_b4n16", [[sym("lbl"), "xfn_b4n16"], [sym("add-i"), 31, 31, 16], [sym("ret")]]),
            "stack pointer sp raised above frame base"
        ],
        [
            "a64-neg-b4-stp-pre-positive",
            None,
            xav_a64_dump("xfn_b4n17", [[sym("lbl"), "xfn_b4n17"], [sym("stp-pre"), 0, 1, 31, 2], [sym("ret")]]),
            "unbalanced or out-of-frame stp-pre on sp"
        ],
        [
            "a64-neg-b4-ldp-post-above-entry",
            None,
            xav_a64_dump("xfn_b4n18", [[sym("lbl"), "xfn_b4n18"], [sym("ldp-post"), 0, 1, 31, 2], [sym("ret")]]),
            "unbalanced ldp-post on sp"
        ],
        [
            "a64-neg-b4-x30-adr",
            None,
            xav_a64_dump("xfn_b4n19", [[sym("lbl"), "xfn_b4n19"], [sym("adr-lbl"), 30, ".Lx"], [sym("lbl"), ".Lx"], [sym("ret")]]),
            "corrupted link register x30"
        ],
        [
            "a64-neg-b4-x29-ldp-off",
            None,
            xav_a64_dump("xfn_b4n20", [
                [sym("lbl"), "xfn_b4n20"],
                [sym("stp-pre"), 0, 1, 31, -2],
                [sym("ldp-off"), 29, 0, 31, 0],
                [sym("ldp-post"), 2, 3, 31, 2],
                [sym("ret")]
            ]),
            "corrupted frame pointer x29"
        ],
        [
            "a64-neg-b4-x25-ldp-post",
            None,
            xav_a64_dump("xfn_b4n21", [
                [sym("lbl"), "xfn_b4n21"],
                [sym("stp-pre"), 0, 1, 31, -2],
                [sym("ldp-post"), 25, 0, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register"
        ],
        [
            "a64-neg-b4-cs-wrong-slot",
            None,
            xav_a64_dump("xfn_b4n22", [
                [sym("lbl"), "xfn_b4n22"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stur-x"), 19, 29, -16],
                [sym("stur-x"), 0, 29, -8],
                [sym("movz"), 19, 1, 0],
                [sym("ldur-x"), 19, 29, -8],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register"
        ],
        [
            "a64-neg-b4-blr-frameless",
            None,
            xav_a64_dump("xfn_b4n23", [
                [sym("lbl"), "xfn_b4n23"],
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lx"],
                [sym("mov-rr"), 9, 0],
                [sym("ldur-x"), 16, 0, 4],
                [sym("blr"), 16],
                [sym("lbl"), ".Lx"],
                [sym("ret")]
            ]),
            "call clobbers unsaved link register x30"
        ],
        [
            "a64-neg-b4-x18-ldp-off",
            None,
            xav_a64_dump("xfn_b4n24", [
                [sym("lbl"), "xfn_b4n24"],
                [sym("stp-pre"), 0, 1, 31, -2],
                [sym("ldp-off"), 18, 0, 31, 0],
                [sym("ldp-post"), 2, 3, 31, 2],
                [sym("ret")]
            ]),
            "forbidden write to platform register x18"
        ]
    ]

# Negative AArch64 MIR fixtures group 7 (B4 red-team, part 2): reserved registers, provenance laundering into FP and
# global stores, call/branch policy, operand shapes, and the B4-2 and-bm0 jump-table bound fix with table edges.
# local
def xav_a64_neg_b4_cases_b() -> list[Any]:
    return [
        [
            "a64-neg-b4-x28-ldaddal-rt",
            None,
            xav_a64_dump("xfn_b4n25", [[sym("lbl"), "xfn_b4n25"], [sym("ldaddal-x"), 0, 28, 1], [sym("ret")]]),
            "forbidden modification of TC register x28"
        ],
        [
            "a64-neg-b4-x26-csel",
            None,
            xav_a64_dump("xfn_b4n26", [[sym("lbl"), "xfn_b4n26"], [sym("csel"), 26, 0, 1, "eq"], [sym("ret")]]),
            "forbidden modification of heap-limit register x26"
        ],
        [
            "a64-neg-b4-x27-bump-12",
            None,
            xav_a64_dump("xfn_b4n27", [[sym("lbl"), "xfn_b4n27"], [sym("movz"), 1, 12, 0], [sym("add-r"), 27, 27, 1], [sym("ret")]]),
            "unchecked heap pointer bump on x27 without x26 limit proof"
        ],
        [
            "a64-neg-b4-x27-ld-wrong-tc",
            None,
            xav_a64_dump("xfn_b4n28", [[sym("lbl"), "xfn_b4n28"], [sym("ldr-x"), 27, 28, 8], [sym("ret")]]),
            "corrupted heap pointer x27"
        ],
        [
            "a64-neg-b4-adr-str-code",
            None,
            xav_a64_dump("xfn_b4n29", [[sym("lbl"), "xfn_b4n29"], [sym("adr-str-x"), 0, 17, "xfn_b4n29"], [sym("ret")]]),
            "forbidden adr-str-x to non-global/counter label: xfn_b4n"
        ],
        [
            "a64-neg-b4-tc-add-r-unk",
            None,
            xav_a64_dump("xfn_b4n30", [[sym("lbl"), "xfn_b4n30"], [sym("add-r"), 0, 28, 1], [sym("str-x"), 2, 0, 504], [sym("ret")]]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        [
            "a64-neg-b4-fmov-sx-x28",
            None,
            xav_a64_dump("xfn_b4n31", [[sym("lbl"), "xfn_b4n31"], [sym("fmov-sx"), 0, 28], [sym("ret")]]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        [
            "a64-neg-b4-scvtf-x29",
            None,
            xav_a64_dump("xfn_b4n32", [
                [sym("lbl"), "xfn_b4n32"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("scvtf-dx"), 0, 29],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        [
            "a64-neg-b4-vdup-x28",
            None,
            xav_a64_dump("xfn_b4n33", [[sym("lbl"), "xfn_b4n33"], [sym("v-dup-gpr"), sym("d2"), 0, 28], [sym("ret")]]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        [
            "a64-neg-b4-bl-data",
            None,
            xav_a64_dump("xfn_b4n34", [
                [sym("lbl"), "xfn_b4n34"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("bl"), "xstr_1"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "forbidden transfer to data/closure label: xstr_1"
        ],
        [
            "a64-neg-b4-b-rt-gc",
            None,
            xav_a64_dump("xfn_b4n35", [[sym("lbl"), "xfn_b4n35"], [sym("b"), "rt_gc_run"]]),
            "non-user-callable runtime routine: rt_gc_run"
        ],
        [
            "a64-neg-b4-tail-framed",
            None,
            xav_a64_dump("xfn_b4n36", [
                [sym("lbl"), "xfn_b4n36"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("b"), "xfn:other"]
            ]),
            "tail branch to xfn:other with unbalanced x29/x30 frame still active"
        ],
        [
            "a64-neg-b4-nested-frame",
            None,
            xav_a64_dump("xfn_b4n37", [
                [sym("lbl"), "xfn_b4n37"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("ret")]
            ]),
            "nested stp-pre x29/x30 while frame is active"
        ],
        [
            "a64-neg-b4-cond-fall-off",
            None,
            xav_a64_dump("xfn_b4n38", [[sym("lbl"), "xfn_b4n38"], [sym("cbz"), 0, ".Lx"], [sym("lbl"), ".Lx"], [sym("cbz"), 1, ".Lx"]]),
            "conditional branch falls off end of function"
        ],
        [
            "a64-neg-b4-unknown-op",
            None,
            xav_a64_dump("xfn_b4n39", [[sym("lbl"), "xfn_b4n39"], [sym("frobnicate"), 1, 2], [sym("ret")]]),
            "unknown or disallowed AArch64 opcode: frobnicate"
        ],
        [
            "a64-neg-b4-ldp-post-same-reg",
            None,
            xav_a64_dump("xfn_b4n40", [
                [sym("lbl"), "xfn_b4n40"],
                [sym("stp-pre"), 0, 1, 31, -2],
                [sym("ldp-post"), 0, 0, 31, 2],
                [sym("ret")]
            ]),
            "invalid ldp-post operand"
        ],
        [
            "a64-neg-b4-stlxr-status-alias",
            None,
            xav_a64_dump("xfn_b4n41", [[sym("lbl"), "xfn_b4n41"], [sym("stlxr-x"), 1, 1, 0], [sym("ret")]]),
            "invalid stlxr operand"
        ],
        [
            "a64-neg-b4-orr-bm0-sp",
            None,
            xav_a64_dump("xfn_b4n42", [[sym("lbl"), "xfn_b4n42"], [sym("orr-bm0"), 31, 0, 0, 3], [sym("ret")]]),
            "invalid logical bitmask operand (rd=31 writes sp)"
        ],
        [
            "a64-neg-b4-cbz-xzr",
            None,
            xav_a64_dump("xfn_b4n43", [[sym("lbl"), "xfn_b4n43"], [sym("cbz"), 31, ".Lx"], [sym("lbl"), ".Lx"], [sym("ret")]]),
            "invalid cbz/cbnz operand"
        ],
        [
            "a64-neg-b4-no-entry-label",
            None,
            xav_a64_dump("xfn_b4n44", [[sym("lbl"), "xfn_other"], [sym("ret")]]),
            "AArch64 function must start with (lbl"
        ],
        [
            "a64-neg-b4-add-ext-sp-unaligned",
            None,
            xav_a64_dump("xfn_b4n45", [[sym("lbl"), "xfn_b4n45"], [sym("movz"), 1, 24, 0], [sym("sub-ext"), 31, 31, 1], [sym("ret")]]),
            "unaligned or out-of-range sp ext adjustment"
        ],
        [
            "a64-neg-b4-stp-pre-out-of-frame",
            None,
            xav_a64_dump("xfn_b4n46", [
                [sym("lbl"), "xfn_b4n46"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("stp-pre"), 0, 1, 31, 0],
                [sym("ret")]
            ]),
            "unbalanced or out-of-frame stp-pre on sp"
        ],
        [
            "a64-neg-b4-tc-ffi-slot-strict",
            True,
            xav_a64_dump("xfn_b4n47", [[sym("lbl"), "xfn_b4n47"], [sym("add-i12"), 17, 28, 17], [sym("str-x"), 0, 17, 384], [sym("ret")]]),
            "forbidden write to private TC slot [x28 + 70016]"
        ],
        [
            "a64-neg-b4-x27-ld-ffi-strict",
            True,
            xav_a64_dump("xfn_b4n48", [[sym("lbl"), "xfn_b4n48"], [sym("add-i12"), 17, 28, 17], [sym("ldr-x"), 27, 17, 384], [sym("ret")]]),
            "corrupted heap pointer x27"
        ],
        [
            "a64-neg-b4-jtbl-and-bm0",
            None,
            xav_a64_jtbl_dump("xfn_b4j1", [
                [sym("lbl"), "xfn_b4j1"],
                [sym("and-bm0"), 1, 0, 0, 1],
                [sym("adr-lbl"), 16, "xjtbl_b4j1"],
                [sym("ldr-rx"), 16, 16, 1, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_b4j1"],
                [sym("movz"), 0, 7, 0],
                [sym("ret")],
                [sym("lbl"), "xjtd_b4j1"],
                [sym("movz"), 0, 15, 0],
                [sym("ret")]
            ], [["xjtbl_b4j1", "xjta_b4j1", "xjtd_b4j1", "xjtd_b4j1", "xjtd_b4j1"]]),
            "index x1 not proven in [0, 4)"
        ],
        [
            "a64-neg-b4-jtbl-hi-span",
            None,
            xav_a64_jtbl_dump("xfn_b4j2", [
                [sym("lbl"), "xfn_b4j2"],
                [sym("cmp-i"), 0, 3],
                [sym("bcond"), "hi", "xjtd_b4j2"],
                [sym("adr-lbl"), 16, "xjtbl_b4j2"],
                [sym("ldr-rx"), 16, 16, 0, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_b4j2"],
                [sym("movz"), 0, 7, 0],
                [sym("ret")],
                [sym("lbl"), "xjtd_b4j2"],
                [sym("movz"), 0, 15, 0],
                [sym("ret")]
            ], [["xjtbl_b4j2", "xjta_b4j2", "xjtd_b4j2", "xjtd_b4j2"]]),
            "bound 4 exceeds table span 3"
        ],
        [
            "a64-neg-b4-jtbl-idx-is-base",
            None,
            xav_a64_jtbl_dump("xfn_b4j3", [
                [sym("lbl"), "xfn_b4j3"],
                [sym("and-bm"), 16, 0, 0, 1],
                [sym("adr-lbl"), 16, "xjtbl_b4j3"],
                [sym("ldr-rx"), 16, 16, 16, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_b4j3"],
                [sym("ret")]
            ], [["xjtbl_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3"]]),
            "unvalidated indirect branch br x16"
        ],
        [
            "a64-neg-b4-jtbl-unscaled",
            None,
            xav_a64_jtbl_dump("xfn_b4j4", [
                [sym("lbl"), "xfn_b4j4"],
                [sym("and-bm"), 1, 0, 0, 1],
                [sym("adr-lbl"), 16, "xjtbl_b4j4"],
                [sym("ldr-rx"), 16, 16, 1, 0],
                [sym("br"), 16],
                [sym("lbl"), "xjta_b4j4"],
                [sym("ret")]
            ], [["xjtbl_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4"]]),
            "unvalidated indirect branch br x16"
        ],
        [
            "a64-neg-b4-jtbl-nonlocal-slot",
            None,
            xav_a64_jtbl_dump("xfn_b4j5", [
                [sym("lbl"), "xfn_b4j5"],
                [sym("and-bm"), 1, 0, 0, 0],
                [sym("adr-lbl"), 16, "xjtbl_b4j5"],
                [sym("ldr-rx"), 16, 16, 1, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_b4j5"],
                [sym("ret")]
            ], [["xjtbl_b4j5", "xjta_b4j5", "xfn_other"]]),
            "target xfn_other is not a local label"
        ],
        [
            "a64-neg-b4-jtbl-cbz-other-reg",
            None,
            xav_a64_jtbl_dump("xfn_b4j6", [
                [sym("lbl"), "xfn_b4j6"],
                [sym("cbz"), 1, ".Lb4j6"],
                [sym("ret")],
                [sym("lbl"), ".Lb4j6"],
                [sym("adr-lbl"), 16, "xjtbl_b4j6"],
                [sym("ldr-rx"), 16, 16, 0, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_b4j6"],
                [sym("ret")]
            ], [["xjtbl_b4j6", "xjta_b4j6"]]),
            "index x0 not proven in [0, 1)"
        ]
    ]

# B4 positive fixtures: the real h.catch.enter record head written as one {previous top, x29} pair (rejected as a
# pointer escape before B4-3; it returns nil, as a TC address left in x0 is a refused result) and the verified
# catch-top spill `stp-pre 9 30` / `ldp-post 9 30` around a call.
# local
def xav_a64_b4_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-b4-catch-enter-pair",
            True,
            xav_a64_dump("xfn_b4p1", [
                [sym("lbl"), "xfn_b4p1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("ldr-x"), 1, 28, 208],
                [sym("cbz"), 1, ".Lb4p1i"],
                [sym("add-i"), 2, 1, 32],
                [sym("add-i12"), 0, 28, 15],
                [sym("add-i"), 0, 0, 1952],
                [sym("cmp-r"), 2, 0],
                [sym("bcond"), "cs", ".Lb4p1f"],
                [sym("b"), ".Lb4p1g"],
                [sym("lbl"), ".Lb4p1i"],
                [sym("add-i12"), 2, 28, 2],
                [sym("add-i"), 2, 2, 512],
                [sym("lbl"), ".Lb4p1g"],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 2, 16],
                [sym("adr-lbl"), 0, ".Lb4p1h"],
                [sym("str-x"), 0, 2, 24],
                [sym("str-x"), 2, 28, 208],
                [sym("ldr-x"), 16, 28, 208],
                [sym("ldr-x"), 16, 16, 0],
                [sym("str-x"), 16, 28, 208],
                [sym("lbl"), ".Lb4p1h"],
                [sym("lbl"), ".Lb4p1f"],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-b4-catch-top-spill",
            True,
            xav_a64_dump("xfn_b4p2", [
                [sym("lbl"), "xfn_b4p2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("ldr-x"), 9, 28, 208],
                [sym("cbz"), 9, "rt_unwind_return"],
                [sym("stp-pre"), 9, 30, 31, -2],
                [sym("bl"), "rt_b_cons"],
                [sym("ldp-post"), 9, 30, 31, 2],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ]
    ]

# Build a framed function that runs `pre`, tag-4 guards x0, copies it into x9 and calls its code word with `blr`
# (the W6 closure-provenance fixtures vary only how x0 is produced).
# local
def xav_a64_w6_clo_call(fname: str, pre: list[Any]) -> list[Any]:
    return xav_a64_dump(fname, append(
        [
            [sym("lbl"), fname],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("sub-i"), 31, 31, 32]
        ],
        append(
            pre,
            [
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lx"],
                [sym("ldur-x"), 17, 0, 12],
                [sym("cmp-i"), 17, 1],
                [sym("bcond"), "ne", ".Lx"],
                [sym("mov-rr"), 9, 0],
                [sym("ldur-x"), 16, 0, 4],
                [sym("blr"), 16],
                [sym("lbl"), ".Lx"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]
        )
    ))

# Build a frameless function that runs `pre`, then tail-calls rt_tail_guard (guard code 1 in x11).
# local
def xav_a64_w6_tail_guard(fname: str, pre: list[Any]) -> list[Any]:
    return xav_a64_dump2(fname, append([[sym("lbl"), fname]], append(pre, [[sym("movz"), 11, 1, 0], [sym("b"), "rt_tail_guard"]])))

# Negative W6 fixtures (A7 closure provenance, part 1): forged values reaching the tag-4 guard through constants,
# label addresses, ALU results, merges, FP moves, own stack slots, thread-context words and static data loads.
# local
def xav_a64_neg_w6_a7_cases_a() -> list[Any]:
    return [
        [
            "a64-neg-w6-a7-data-label-blr",
            True,
            xav_a64_dump("xfn_t", [
                [sym("lbl"), "xfn_t"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_7", 4],
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lx"],
                [sym("ldur-x"), 16, 0, 4],
                [sym("blr"), 16],
                [sym("lbl"), ".Lx"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-movz-movk-blr",
            True,
            xav_a64_w6_clo_call("xfn_w6a2", [[sym("movz"), 0, 4, 0], [sym("movk"), 0, 4096, 1]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-data-label-br",
            True,
            xav_a64_dump("xfn_w6a3", [
                [sym("lbl"), "xfn_w6a3"],
                [sym("adr-lbl-add"), 0, "xstr_7", 4],
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lx"],
                [sym("mov-rr"), 9, 0],
                [sym("ldur-x"), 16, 0, 4],
                [sym("br"), 16],
                [sym("lbl"), ".Lx"],
                [sym("ret")]
            ]),
            "unvalidated indirect branch br x16"
        ],
        [
            "a64-neg-w6-a7-movz-movk-br",
            True,
            xav_a64_dump("xfn_w6a4", [
                [sym("lbl"), "xfn_w6a4"],
                [sym("movz"), 0, 4, 0],
                [sym("movk"), 0, 4096, 1],
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lx"],
                [sym("mov-rr"), 9, 0],
                [sym("ldur-x"), 16, 0, 4],
                [sym("br"), 16],
                [sym("lbl"), ".Lx"],
                [sym("ret")]
            ]),
            "unvalidated indirect branch br x16"
        ],
        [
            "a64-neg-w6-a7-alu-param",
            True,
            xav_a64_w6_clo_call("xfn_w6a5", [[sym("add-i"), 0, 0, 4]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-local-label",
            None,
            xav_a64_w6_clo_call("xfn_w6a6", [[sym("adr-lbl-add"), 0, ".Lx", 4]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-fn-entry",
            True,
            xav_a64_w6_clo_call("xfn_w6a7", [[sym("adr-lbl-add"), 0, "xfn_w6a7", 4]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-stack-launder",
            True,
            xav_a64_w6_clo_call("xfn_w6a8", [
                [sym("movz"), 0, 4, 0],
                [sym("movk"), 0, 4096, 1],
                [sym("stur-x"), 0, 29, -16],
                [sym("ldur-x"), 0, 29, -16]
            ]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-stack-uninit",
            True,
            xav_a64_w6_clo_call("xfn_w6a9", [[sym("ldur-x"), 0, 29, -16]]),
            "read of unwritten stack bytes"
        ],
        [
            "a64-neg-w6-a7-stack-partial",
            True,
            xav_a64_w6_clo_call("xfn_w6a10", [[sym("stur-x"), 0, 29, -16], [sym("stur-w"), 1, 29, -12], [sym("ldur-x"), 0, 29, -16]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-stack-released",
            True,
            xav_a64_w6_clo_call("xfn_w6a11", [[sym("stp-pre"), 0, 1, 31, -2], [sym("ldp-post"), 2, 3, 31, 2], [sym("ldur-x"), 0, 31, -16]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-tc-extra-arg",
            True,
            xav_a64_w6_clo_call("xfn_w6a12", [
                [sym("movz"), 1, 4, 0],
                [sym("movk"), 1, 4096, 1],
                [sym("str-x"), 1, 28, 512],
                [sym("ldr-x"), 0, 28, 512]
            ]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-tc-mv-root",
            True,
            xav_a64_w6_clo_call("xfn_w6a13", [
                [sym("movz"), 1, 4, 0],
                [sym("movk"), 1, 4096, 1],
                [sym("str-x"), 1, 28, 240],
                [sym("ldr-x"), 0, 28, 240]
            ]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-tc-partial",
            True,
            xav_a64_w6_clo_call("xfn_w6a14", [[sym("str-w"), 1, 28, 512], [sym("ldr-x"), 0, 28, 512]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-merge",
            True,
            xav_a64_w6_clo_call("xfn_w6a15", [[sym("cbz"), 1, ".La"], [sym("movz"), 0, 4, 0], [sym("movk"), 0, 4096, 1], [sym("lbl"), ".La"]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-csel",
            True,
            xav_a64_w6_clo_call("xfn_w6a16", [[sym("movz"), 2, 4, 0], [sym("movk"), 2, 4096, 1], [sym("csel"), 0, 0, 2, "eq"]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-fmov-launder",
            True,
            xav_a64_w6_clo_call("xfn_w6a17", [[sym("movz"), 1, 4, 0], [sym("movk"), 1, 4096, 1], [sym("fmov-dx"), 0, 1], [sym("fmov-xd"), 0, 0]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-static-str-load",
            True,
            xav_a64_w6_clo_call("xfn_w6a18", [[sym("adr-lbl-add"), 1, "xstr_7", 2], [sym("ldur-x"), 0, 1, 6]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-static-pool-load",
            True,
            xav_a64_w6_clo_call("xfn_w6a19", [[sym("adr-lbl"), 1, "xba_dfk_1"], [sym("add-i"), 1, 1, 0], [sym("ldr-x"), 0, 1, 0]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-partial-load",
            True,
            xav_a64_w6_clo_call("xfn_w6a20", [[sym("ldr-w"), 0, 1, 0]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-x27-launder",
            True,
            xav_a64_w6_clo_call("xfn_w6a21", [
                [sym("movz"), 1, 4, 0],
                [sym("movk"), 1, 4096, 1],
                [sym("str-x"), 1, 27, 0],
                [sym("ldr-x"), 0, 27, 0]
            ]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-unk-ptr-load",
            True,
            xav_a64_w6_clo_call("xfn_w6a22", [[sym("orr-r"), 2, 31, 28], [sym("ldr-x"), 0, 2, 512]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-a7-movz-tag4",
            True,
            xav_a64_w6_clo_call("xfn_w6a23", [[sym("movz"), 0, 4100, 0]]),
            "unvalidated indirect call blr x16"
        ]
    ]

# Negative W6 fixtures (A7 closure provenance, part 2): the closure environment x9 and the runtime sinks that call a
# register-supplied closure or code address (rt_call_clo*, rt_b_funcall / rt_b_apply argv[0], rt_tail_guard x10,
# rt_alloc_clo code pointer).
# local
def xav_a64_neg_w6_a7_cases_b() -> list[Any]:
    return [
        [
            "a64-neg-w6-a7-x9-env-blr",
            True,
            xav_a64_dump("xfn_w6b1", [
                [sym("lbl"), "xfn_w6b1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lx"],
                [sym("adr-lbl-add"), 9, "xstr_7", 4],
                [sym("ldur-x"), 16, 0, 4],
                [sym("blr"), 16],
                [sym("lbl"), ".Lx"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "closure call blr x16 without a guarded closure environment in x9"
        ],
        [
            "a64-neg-w6-a7-x9-env-br",
            True,
            xav_a64_dump("xfn_w6b2", [
                [sym("lbl"), "xfn_w6b2"],
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lx"],
                [sym("movz"), 9, 4, 0],
                [sym("ldur-x"), 16, 0, 4],
                [sym("br"), 16],
                [sym("lbl"), ".Lx"],
                [sym("ret")]
            ]),
            "closure tail br x16 without a guarded closure environment in x9"
        ],
        [
            "a64-neg-w6-a7-x9-env-clobbered",
            True,
            xav_a64_dump("xfn_w6b3", [
                [sym("lbl"), "xfn_w6b3"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", ".Lx"],
                [sym("mov-rr"), 9, 0],
                [sym("add-i"), 9, 9, 0],
                [sym("ldur-x"), 16, 0, 4],
                [sym("blr"), 16],
                [sym("lbl"), ".Lx"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "closure call blr x16 without a guarded closure environment in x9"
        ],
        [
            "a64-neg-w6-a7-call-clo-forged",
            True,
            xav_a64_dump("xfn_w6b4", [
                [sym("lbl"), "xfn_w6b4"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("movz"), 0, 4, 0],
                [sym("movk"), 0, 4096, 1],
                [sym("movz"), 1, 0, 0],
                [sym("bl"), "rt_call_clo"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ],
        [
            "a64-neg-w6-a7-call-clo-data-label",
            None,
            xav_a64_dump("xfn_w6b5", [
                [sym("lbl"), "xfn_w6b5"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl-add"), 0, "xstr_7", 4],
                [sym("bl"), "rt_call_clo"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ],
        [
            "a64-neg-w6-a7-funcall-argv-forged",
            True,
            xav_a64_dump("xfn_w6b6", [
                [sym("lbl"), "xfn_w6b6"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("movz"), 2, 4, 0],
                [sym("movk"), 2, 4096, 1],
                [sym("stur-x"), 2, 29, -16],
                [sym("movz"), 0, 1, 0],
                [sym("sub-i"), 1, 29, 16],
                [sym("bl"), "rt_b_funcall"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "closure dispatcher rt_b_funcall called with an unverified closure value in argv[0]"
        ],
        [
            "a64-neg-w6-a7-apply-argv-unknown",
            True,
            xav_a64_dump("xfn_w6b7", [
                [sym("lbl"), "xfn_w6b7"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("movz"), 0, 2, 0],
                [sym("bl"), "rt_b_apply"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "closure dispatcher rt_b_apply called with an unverified closure value in argv[0]"
        ],
        [
            "a64-neg-w6-a7-tail-guard-int",
            True,
            xav_a64_w6_tail_guard("xfn_w6b8", [[sym("movz"), 10, 4096, 0]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-cond",
            True,
            xav_a64_dump("xfn_w6b9", [
                [sym("lbl"), "xfn_w6b9"],
                [sym("movz"), 10, 4096, 0],
                [sym("movz"), 11, 1, 0],
                [sym("cbz"), 0, "rt_tail_guard"],
                [sym("ret")]
            ]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-disp",
            True,
            xav_a64_w6_tail_guard("xfn_w6b10", [[sym("adr-lbl"), 10, "rt_call_clo"], [sym("movz"), 0, 4, 0], [sym("movk"), 0, 4096, 1]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-trap",
            None,
            xav_a64_w6_tail_guard("xfn_w6b11", [[sym("adr-lbl"), 10, "rt_unwind_return"]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-self",
            None,
            xav_a64_w6_tail_guard("xfn_w6b12", [[sym("adr-lbl"), 10, "rt_tail_guard"]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-tail-guard-no-env",
            True,
            xav_a64_w6_tail_guard("xfn_w6b13", [
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", "rt_err_notfn"],
                [sym("ldur-x"), 10, 0, 4]
            ]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        [
            "a64-neg-w6-a7-alloc-clo-int",
            True,
            xav_a64_dump("xfn_w6b14", [
                [sym("lbl"), "xfn_w6b14"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("movz"), 0, 4096, 0],
                [sym("movz"), 1, 1, 0],
                [sym("movz"), 2, 1, 0],
                [sym("movz"), 3, 7, 0],
                [sym("bl"), "rt_alloc_clo"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ],
        [
            "a64-neg-w6-a7-alloc-clo-disp",
            True,
            xav_a64_dump("xfn_w6b15", [
                [sym("lbl"), "xfn_w6b15"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl"), 0, "rt_b_funcall"],
                [sym("bl"), "rt_alloc_clo"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ],
        [
            "a64-neg-w6-a7-alloc-clo-data",
            True,
            xav_a64_dump("xfn_w6b16", [
                [sym("lbl"), "xfn_w6b16"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl"), 0, "xstr_7"],
                [sym("bl"), "rt_alloc_clo"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ],
        [
            "a64-neg-w6-a7-alloc-clo-entry-plus",
            True,
            xav_a64_dump2("xfn_w6b17", [
                [sym("lbl"), "xfn_w6b17"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl"), 0, "xfn_w6sib"],
                [sym("add-i"), 0, 0, 4],
                [sym("bl"), "rt_alloc_clo"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ]
    ]

# Negative W6 fixtures (A6): unsaved writes of the callee-saved FP/SIMD registers d8..d15 (scalar, load, NEON lane and
# vector destinations), wrong-slot / partial / overwritten restores, and tail exits with a dirty register.
# local
def xav_a64_neg_w6_a6_cases() -> list[Any]:
    return [
        [
            "a64-neg-w6-a6-fmov-dx-d8",
            True,
            xav_a64_dump("xfn_t", [[sym("lbl"), "xfn_t"], [sym("fmov-dx"), 8, 0], [sym("ret")]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-fadd-d8",
            True,
            xav_a64_dump("xfn_t", [[sym("lbl"), "xfn_t"], [sym("fadd-d"), 8, 0, 1], [sym("ret")]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-ldr-q8",
            True,
            xav_a64_dump("xfn_t", [[sym("lbl"), "xfn_t"], [sym("ldr-q"), 8, 0, 0], [sym("ret")]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-movi0-d8",
            True,
            xav_a64_dump("xfn_t", [[sym("lbl"), "xfn_t"], [sym("v-movi0"), 8], [sym("ret")]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-dup-elt-d15",
            True,
            xav_a64_dump("xfn_w6c5", [[sym("lbl"), "xfn_w6c5"], [sym("v-dup-elt"), sym("s4"), 15, 0, 1], [sym("ret")]]),
            "unrestored callee-saved register(s) mask=16384"
        ],
        [
            "a64-neg-w6-a6-v-add-d9",
            True,
            xav_a64_dump("xfn_w6c6", [[sym("lbl"), "xfn_w6c6"], [sym("v-add"), sym("s4"), 9, 0, 1], [sym("ret")]]),
            "unrestored callee-saved register(s) mask=256"
        ],
        [
            "a64-neg-w6-a6-scvtf-d12",
            True,
            xav_a64_dump("xfn_w6c7", [[sym("lbl"), "xfn_w6c7"], [sym("scvtf-dx"), 12, 0], [sym("ret")]]),
            "unrestored callee-saved register(s) mask=2048"
        ],
        [
            "a64-neg-w6-a6-fmadd-d13",
            True,
            xav_a64_dump("xfn_w6c8", [[sym("lbl"), "xfn_w6c8"], [sym("fmadd-d"), 13, 0, 1, 2], [sym("ret")]]),
            "unrestored callee-saved register(s) mask=4096"
        ],
        [
            "a64-neg-w6-a6-ldp-d-unsaved",
            True,
            xav_a64_dump("xfn_w6c9", [
                [sym("lbl"), "xfn_w6c9"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stp-off"), 0, 1, 29, -2],
                [sym("ldp-d-off"), 10, 11, 29, -2],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=1536"
        ],
        [
            "a64-neg-w6-a6-wrong-slot",
            True,
            xav_a64_dump("xfn_w6c10", [
                [sym("lbl"), "xfn_w6c10"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stur-d"), 8, 29, -16],
                [sym("stur-x"), 0, 29, -8],
                [sym("fmov-dx"), 8, 0],
                [sym("ldur-d"), 8, 29, -8],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-partial-restore",
            True,
            xav_a64_dump("xfn_w6c11", [
                [sym("lbl"), "xfn_w6c11"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stur-d"), 8, 29, -16],
                [sym("fmov-dx"), 8, 0],
                [sym("ldur-s"), 8, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-save-overwritten",
            True,
            xav_a64_dump("xfn_w6c12", [
                [sym("lbl"), "xfn_w6c12"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stur-d"), 8, 29, -16],
                [sym("fmov-dx"), 8, 0],
                [sym("stur-x"), 0, 29, -16],
                [sym("ldur-d"), 8, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-dirty-save",
            True,
            xav_a64_dump("xfn_w6c13", [
                [sym("lbl"), "xfn_w6c13"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("fmov-dx"), 8, 0],
                [sym("stur-d"), 8, 29, -16],
                [sym("ldur-d"), 8, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-gpr-restore-keeps-fp",
            True,
            xav_a64_dump("xfn_w6c14", [
                [sym("lbl"), "xfn_w6c14"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stur-x"), 19, 29, -16],
                [sym("movz"), 19, 1, 0],
                [sym("fmov-dx"), 8, 0],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-q-save-clobbered",
            True,
            xav_a64_dump("xfn_w6c15", [
                [sym("lbl"), "xfn_w6c15"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("stur-q"), 8, 29, -32],
                [sym("v-add"), sym("s4"), 8, 0, 1],
                [sym("stur-x"), 0, 29, -32],
                [sym("ldur-q"), 8, 29, -32],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-tail-dirty",
            None,
            xav_a64_dump("xfn_w6c16", [[sym("lbl"), "xfn_w6c16"], [sym("fmov-dd"), 8, 0], [sym("b"), "xfn:other"]]),
            "tail branch to xfn:other with unrestored callee-saved register(s) mask=128"
        ],
        [
            "a64-neg-w6-a6-cond-tail-dirty",
            None,
            xav_a64_dump("xfn_w6c17", [
                [sym("lbl"), "xfn_w6c17"],
                [sym("fsqrt-d"), 14, 0],
                [sym("cbz"), 0, "xfn:other"],
                [sym("fmov-dd"), 14, 0],
                [sym("ret")]
            ]),
            "conditional tail branch to xfn:other with unrestored callee-saved register(s) mask=8192"
        ]
    ]

# Negative W6 fixtures (A8 fused unwind tail, bonus red team): the fused `ldp-off 29 16 9 1` tail needs a verified
# catch top, runtime cells and code labels are not loadable by `adr-ldr-x`, and nothing may be stored through a static
# label address (jump tables, static closures, code and literals live in the writable image).
# local
def xav_a64_neg_w6_b_cases() -> list[Any]:
    return [
        [
            "a64-neg-w6-a8-fused-tail-unverified",
            True,
            xav_a64_dump("xfn_w6d1", [
                [sym("lbl"), "xfn_w6d1"],
                [sym("ldp-off"), 29, 16, 9, 1],
                [sym("mov-rr"), 31, 16],
                [sym("ldr-x"), 16, 9, 24],
                [sym("br"), 16]
            ]),
            "catch unwind tail without verified non-null catch-top in x9"
        ],
        [
            "a64-neg-w6-a8-fused-not-tail",
            True,
            xav_a64_dump("xfn_w6d2", [
                [sym("lbl"), "xfn_w6d2"],
                [sym("ldr-x"), 9, 28, 208],
                [sym("cbz"), 9, "rt_unwind_return"],
                [sym("ldp-off"), 29, 16, 9, 1],
                [sym("mov-rr"), 31, 16],
                [sym("ret")]
            ]),
            "corrupted frame pointer x29"
        ],
        [
            "a64-neg-w6-adr-ldr-main-tc",
            True,
            xav_a64_dump("xfn_w6d3", [
                [sym("lbl"), "xfn_w6d3"],
                [sym("adr-ldr-x"), 0, "rt_sa_main_tc"],
                [sym("str-x"), 1, 0, 504],
                [sym("ret")]
            ]),
            "forbidden adr-ldr-x of runtime cell: rt_sa_main_tc"
        ],
        [
            "a64-neg-w6-adr-lbl-main-tc",
            None,
            xav_a64_dump("xfn_w6d4", [
                [sym("lbl"), "xfn_w6d4"],
                [sym("adr-lbl"), 0, "rt_sa_main_tc"],
                [sym("ldr-x"), 0, 0, 0],
                [sym("str-x"), 1, 0, 504],
                [sym("ret")]
            ]),
            "forbidden adr-lbl of runtime data or internal label: rt_sa_main_tc"
        ],
        [
            "a64-neg-w6-adr-lbl-rt-internal",
            None,
            xav_a64_dump("xfn_w6d5", [[sym("lbl"), "xfn_w6d5"], [sym("adr-lbl"), 0, "rt_gc_run"], [sym("ret")]]),
            "forbidden adr-lbl of runtime data or internal label: rt_gc_run"
        ],
        [
            "a64-neg-w6-adr-ldr-jtbl",
            None,
            xav_a64_dump("xfn_w6d6", [[sym("lbl"), "xfn_w6d6"], [sym("adr-ldr-x"), 0, "xjtbl_w6"], [sym("ret")]]),
            "forbidden adr-ldr-x of code or jump-table label: xjtbl_w6"
        ],
        [
            "a64-neg-w6-adr-ldr-fn-entry",
            None,
            xav_a64_dump("xfn_w6d7", [[sym("lbl"), "xfn_w6d7"], [sym("adr-ldr-x"), 0, "xfn_w6d7"], [sym("ret")]]),
            "forbidden adr-ldr-x of code or jump-table label: xfn_w6d7"
        ],
        [
            "a64-neg-w6-adr-ldr-local",
            None,
            xav_a64_dump("xfn_w6d8", [[sym("lbl"), "xfn_w6d8"], [sym("adr-ldr-x"), 0, ".Lx"], [sym("lbl"), ".Lx"], [sym("ret")]]),
            "forbidden adr-ldr-x of code or jump-table label: .Lx"
        ],
        [
            "a64-neg-w6-jtbl-overwrite",
            True,
            xav_a64_jtbl_dump("xfn_w6d9", [
                [sym("lbl"), "xfn_w6d9"],
                [sym("adr-lbl"), 1, "xjtbl_w6d9"],
                [sym("movz"), 2, 4096, 0],
                [sym("str-x"), 2, 1, 0],
                [sym("movz"), 0, 0, 0],
                [sym("adr-lbl"), 16, "xjtbl_w6d9"],
                [sym("ldr-rx"), 16, 16, 0, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_w6d9"],
                [sym("ret")]
            ], [["xjtbl_w6d9", "xjta_w6d9"]]),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-w6-static-clo-overwrite",
            True,
            xav_a64_w6_clo_call("xfn_w6d10", [
                [sym("adr-lbl"), 1, "xclo_w6"],
                [sym("movz"), 2, 4096, 0],
                [sym("str-x"), 2, 1, 8],
                [sym("adr-lbl-add"), 0, "xclo_w6", 4]
            ]),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-w6-code-overwrite",
            True,
            xav_a64_dump("xfn_w6d11", [[sym("lbl"), "xfn_w6d11"], [sym("adr-lbl"), 0, "xfn_w6d11"], [sym("str-x"), 1, 0, 0], [sym("ret")]]),
            "forbidden store through static code/data label address x0"
        ],
        [
            "a64-neg-w6-static-derived-store",
            True,
            xav_a64_dump("xfn_w6d12", [
                [sym("lbl"), "xfn_w6d12"],
                [sym("adr-lbl-add"), 1, "xclo_w6", 4],
                [sym("add-i"), 2, 1, 4],
                [sym("stp-off"), 3, 4, 2, 0],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-literal-store",
            True,
            xav_a64_dump("xfn_w6d13", [
                [sym("lbl"), "xfn_w6d13"],
                [sym("adr-lbl-add"), 1, "xstr_7", 2],
                [sym("str-b"), 0, 1, 14],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-w6-static-atomic",
            True,
            xav_a64_dump("xfn_w6d14", [
                [sym("lbl"), "xfn_w6d14"],
                [sym("adr-lbl"), 2, "xjtbl_w6"],
                [sym("ldaddal-x"), 0, 1, 2],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-static-loaded-base",
            True,
            xav_a64_dump("xfn_w6d15", [
                [sym("lbl"), "xfn_w6d15"],
                [sym("adr-lbl"), 1, "xjtbl_w6"],
                [sym("ldr-x"), 2, 1, 0],
                [sym("str-x"), 0, 2, 0],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ]
    ]

# Build a real-shaped catch function: a 144-byte frame saving x19..x25 and d8..d15, the compiler catch-enter sequence
# installing handler `.Lh`, the protected code `mid`, the record pop, and a handler running `hnd` before restoring every
# callee-saved register and joining the epilogue.
# local
def xav_a64_w6_catch_fn(fname: str, mid: list[Any], hnd: list[Any]) -> list[Any]:
    return xav_a64_dump(fname, append(
        [[sym("lbl"), fname]],
        append(
            [
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 144],
                [sym("stp-off"), 20, 19, 29, -3],
                [sym("stp-off"), 22, 21, 29, -5],
                [sym("stp-off"), 24, 23, 29, -7],
                [sym("stur-x"), 25, 29, -72],
                [sym("stp-d-off"), 9, 8, 29, -11],
                [sym("stp-d-off"), 11, 10, 29, -13],
                [sym("stp-d-off"), 13, 12, 29, -15],
                [sym("stp-d-off"), 15, 14, 29, -17],
                [sym("ldr-x"), 1, 28, 208],
                [sym("cbz"), 1, ".Li"],
                [sym("add-i"), 2, 1, 32],
                [sym("add-i12"), 0, 28, 15],
                [sym("add-i"), 0, 0, 1952],
                [sym("cmp-r"), 2, 0],
                [sym("bcond"), "cs", ".Lf"],
                [sym("b"), ".Lg"],
                [sym("lbl"), ".Li"],
                [sym("add-i12"), 2, 28, 2],
                [sym("add-i"), 2, 2, 512],
                [sym("lbl"), ".Lg"],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 2, 16],
                [sym("adr-lbl"), 0, ".Lh"],
                [sym("str-x"), 0, 2, 24],
                [sym("str-x"), 2, 28, 208]
            ],
            append(
                mid,
                append(
                    [
                        [sym("ldr-x"), 16, 28, 208],
                        [sym("ldr-x"), 16, 16, 0],
                        [sym("str-x"), 16, 28, 208],
                        [sym("b"), ".Lj"],
                        [sym("lbl"), ".Lh"]
                    ],
                    append(
                        hnd,
                        [
                            [sym("ldp-off"), 20, 19, 29, -3],
                            [sym("ldp-off"), 22, 21, 29, -5],
                            [sym("ldp-off"), 24, 23, 29, -7],
                            [sym("ldur-x"), 25, 29, -72],
                            [sym("ldp-d-off"), 9, 8, 29, -11],
                            [sym("ldp-d-off"), 11, 10, 29, -13],
                            [sym("ldp-d-off"), 13, 12, 29, -15],
                            [sym("ldp-d-off"), 15, 14, 29, -17],
                            [sym("lbl"), ".Lj"],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")],
                            [sym("lbl"), ".Lf"],
                            [sym("bl"), "rt_err_catch_depth"],
                            [sym("brk"), 0]
                        ]
                    )
                )
            )
        )
    ))

# Build a small framed function that installs a catch record with handler `.Lh` and then runs `tail-insts`.
# local
def xav_a64_w6_install_then(fname: str, tail_insts: list[Any]) -> list[Any]:
    return xav_a64_dump(fname, append(
        [[sym("lbl"), fname]],
        append(
            [
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("ldr-x"), 1, 28, 208],
                [sym("add-i"), 2, 1, 32],
                [sym("add-i12"), 0, 28, 15],
                [sym("add-i"), 0, 0, 1952],
                [sym("cmp-r"), 2, 0],
                [sym("bcond"), "cs", ".Lh"],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 2, 16],
                [sym("adr-lbl"), 0, ".Lh"],
                [sym("str-x"), 0, 2, 24],
                [sym("str-x"), 2, 28, 208]
            ],
            append(
                tail_insts,
                [[sym("lbl"), ".Lh"], [sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("ret")]]
            )
        )
    ))

# Negative W6 fixtures (catch handlers, bonus red team): a handler block entered only by the unwinder is verified with
# the unwind-entry state, record fields change only through the exact catch-enter sequence, an installed record pins
# the frame (no ret, tail exit or inline unwind tail), and every potential throw needs a known handler stack.
# local
def xav_a64_neg_w6_catch_cases() -> list[Any]:
    return [
        [
            "a64-neg-w6-handler-x18",
            True,
            xav_a64_w6_catch_fn("xfn_w6e1", [[sym("bl"), "rt_b_car"]], [[sym("movz"), 18, 0, 0]]),
            "forbidden write to platform register x18"
        ],
        [
            "a64-neg-w6-handler-private-tc",
            True,
            xav_a64_w6_catch_fn("xfn_w6e2", [[sym("bl"), "rt_b_car"]], [[sym("str-x"), 0, 28, 504]]),
            "forbidden write to private TC slot [x28 + 504]"
        ],
        [
            "a64-neg-w6-handler-below-sp",
            True,
            xav_a64_w6_catch_fn("xfn_w6e3", [[sym("bl"), "rt_b_car"]], [[sym("stur-x"), 0, 31, -16]]),
            "write below stack pointer sp"
        ],
        [
            "a64-neg-w6-handler-save-overwritten",
            True,
            xav_a64_w6_catch_fn("xfn_w6e4", [[sym("stur-x"), 0, 29, -16], [sym("bl"), "rt_b_car"]], None),
            "ret with unrestored callee-saved register(s) mask=1"
        ],
        [
            "a64-neg-w6-handler-rewritten",
            True,
            xav_a64_w6_catch_fn("xfn_w6e5", [
                [sym("add-i12"), 3, 28, 2],
                [sym("add-i"), 3, 3, 512],
                [sym("adr-lbl"), 0, ".Lj"],
                [sym("str-x"), 0, 3, 24],
                [sym("bl"), "rt_b_car"]
            ], None),
            "catch record field store outside the verified catch-enter sequence"
        ],
        [
            "a64-neg-w6-record-sp-rewritten",
            True,
            xav_a64_w6_catch_fn("xfn_w6e6", [[sym("sub-i"), 0, 31, 16], [sym("str-x"), 0, 2, 16], [sym("bl"), "rt_b_car"]], None),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-w6-throw-above-record-sp",
            True,
            xav_a64_w6_catch_fn("xfn_w6e7", [[sym("add-i"), 31, 31, 16], [sym("bl"), "rt_b_car"], [sym("sub-i"), 31, 31, 16]], None),
            "potential throw outside the frame of its installed catch record"
        ],
        [
            "a64-neg-w6-handler-stack-unknown",
            True,
            xav_a64_w6_catch_fn("xfn_w6e8", [[sym("ldr-x"), 5, 28, 208], [sym("str-x"), 5, 28, 208], [sym("bl"), "rt_b_car"]], None),
            "potential throw with an unknown catch handler stack"
        ],
        [
            "a64-neg-w6-ret-record-installed",
            True,
            xav_a64_w6_install_then("xfn_w6e9", [[sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("ret")]]),
            "ret with own catch record still installed"
        ],
        [
            "a64-neg-w6-tail-record-installed",
            None,
            xav_a64_w6_install_then("xfn_w6e10", [[sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("b"), "xfn:other"]]),
            "tail branch to xfn:other with own catch record still installed"
        ],
        [
            "a64-neg-w6-unwind-tail-record-installed",
            True,
            xav_a64_w6_install_then("xfn_w6e11", [
                [sym("ldr-x"), 9, 28, 208],
                [sym("cbz"), 9, "rt_unwind_return"],
                [sym("ldr-x"), 29, 9, 8],
                [sym("ldr-x"), 16, 9, 16],
                [sym("mov-rr"), 31, 16],
                [sym("ldr-x"), 16, 9, 24],
                [sym("br"), 16]
            ]),
            "catch unwind tail with own catch record still installed"
        ],
        [
            "a64-neg-w6-handler-stack-merge",
            True,
            xav_a64_w6_install_then("xfn_w6e12", [
                [sym("cbz"), 3, ".Lm"],
                [sym("ldr-x"), 16, 28, 208],
                [sym("ldr-x"), 16, 16, 0],
                [sym("str-x"), 16, 28, 208],
                [sym("lbl"), ".Lm"],
                [sym("nop")]
            ]),
            "catch handler stack mismatch at CFG merge"
        ],
        [
            "a64-neg-w6-catch-enter-reordered",
            True,
            xav_a64_dump("xfn_w6e13", [
                [sym("lbl"), "xfn_w6e13"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("ldr-x"), 1, 28, 208],
                [sym("add-i"), 2, 1, 32],
                [sym("add-i12"), 0, 28, 15],
                [sym("add-i"), 0, 0, 1952],
                [sym("cmp-r"), 2, 0],
                [sym("bcond"), "cs", ".Lh"],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("adr-lbl"), 3, ".Lh"],
                [sym("str-x"), 0, 2, 16],
                [sym("str-x"), 3, 2, 24],
                [sym("str-x"), 2, 28, 208],
                [sym("lbl"), ".Lh"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "catch record field store outside the verified catch-enter sequence"
        ],
        [
            "a64-neg-w6-catch-enter-frameless",
            True,
            xav_a64_dump("xfn_w6e14", [
                [sym("lbl"), "xfn_w6e14"],
                [sym("ldr-x"), 1, 28, 208],
                [sym("add-i"), 2, 1, 32],
                [sym("add-i12"), 0, 28, 15],
                [sym("add-i"), 0, 0, 1952],
                [sym("cmp-r"), 2, 0],
                [sym("bcond"), "cs", ".Lh"],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 2, 16],
                [sym("adr-lbl"), 0, ".Lh"],
                [sym("str-x"), 0, 2, 24],
                [sym("str-x"), 2, 28, 208],
                [sym("ldr-x"), 16, 28, 208],
                [sym("ldr-x"), 16, 16, 0],
                [sym("str-x"), 16, 28, 208],
                [sym("lbl"), ".Lh"],
                [sym("ret")]
            ]),
            "catch record installed outside an active x29 frame"
        ],
        [
            "a64-neg-w6-paired-catch-enter-alias",
            True,
            xav_a64_dump("xfn_w6e15", [
                [sym("lbl"), "xfn_w6e15"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("ldr-x"), 1, 28, 208],
                [sym("add-i"), 2, 1, 32],
                [sym("add-i12"), 0, 28, 15],
                [sym("add-i"), 0, 0, 1952],
                [sym("cmp-r"), 2, 0],
                [sym("bcond"), "cs", ".Lh"],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("adr-lbl"), 0, ".Lh"],
                [sym("stp-off"), 0, 0, 2, 2],
                [sym("str-x"), 2, 28, 208],
                [sym("lbl"), ".Lh"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "catch record field store outside the verified catch-enter sequence"
        ]
    ]

# Build a framed function (32-byte locals) running `body`; used by the review fixtures.
# local
def xav_a64_w6_framed(fname: str, body: list[Any]) -> list[Any]:
    return xav_a64_dump(fname, append(
        [
            [sym("lbl"), fname],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("sub-i"), 31, 31, 32]
        ],
        append(body, [[sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], [sym("ret")]])
    ))

# Negative W6 fixtures (independent review of the W6 hardening): register-offset index operands, static-address taint
# laundered through stack/TC words or FP registers, and catch records re-installed while live or built from a stale top.
# local
def xav_a64_neg_w6_review_cases() -> list[Any]:
    return [
        [
            "a64-neg-w6-rv-ldr-rx-frame-index",
            True,
            xav_a64_w6_clo_call("xfn_w6f1", [
                [sym("movz"), 2, 4, 0],
                [sym("movk"), 2, 4096, 1],
                [sym("stur-x"), 2, 29, -16],
                [sym("movz"), 1, 65520, 0],
                [sym("movk"), 1, 65535, 1],
                [sym("movk"), 1, 65535, 2],
                [sym("movk"), 1, 65535, 3],
                [sym("ldr-rx"), 0, 1, 29, 0]
            ]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-rv-ldr-rx-tc-index",
            True,
            xav_a64_w6_clo_call("xfn_w6f2", [
                [sym("movz"), 2, 4, 0],
                [sym("movk"), 2, 4096, 1],
                [sym("str-x"), 2, 28, 512],
                [sym("movz"), 1, 512, 0],
                [sym("ldr-rx"), 0, 1, 28, 0]
            ]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-rv-ldr-rx-static-index",
            True,
            xav_a64_w6_clo_call("xfn_w6f3", [[sym("adr-lbl-add"), 1, "xstr_7", 2], [sym("movz"), 2, 6, 0], [sym("ldr-rx"), 0, 2, 1, 0]]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-rv-str-rx-frame-index",
            True,
            xav_a64_w6_framed("xfn_w6f4", [[sym("movz"), 1, 40, 0], [sym("str-rx"), 0, 1, 29, 0]]),
            "forbidden indexed store with frame/stack/TC index x29"
        ],
        [
            "a64-neg-w6-rv-str-rx-tc-index",
            True,
            xav_a64_dump("xfn_w6f5", [[sym("lbl"), "xfn_w6f5"], [sym("movz"), 1, 504, 0], [sym("str-rx"), 0, 1, 28, 0], [sym("ret")]]),
            "forbidden indexed store with frame/stack/TC index x28"
        ],
        [
            "a64-neg-w6-rv-str-rx-stack-index",
            True,
            xav_a64_w6_framed("xfn_w6f6", [[sym("mov-rr"), 2, 31], [sym("movz"), 1, 48, 0], [sym("str-rw"), 0, 1, 2, 0]]),
            "forbidden indexed store with frame/stack/TC index x2"
        ],
        [
            "a64-neg-w6-rv-str-rx-static-index",
            True,
            xav_a64_dump("xfn_w6f7", [
                [sym("lbl"), "xfn_w6f7"],
                [sym("adr-lbl"), 1, "xjtbl_w6"],
                [sym("movz"), 2, 0, 0],
                [sym("str-rx"), 0, 2, 1, 0],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x1"
        ],
        [
            "a64-neg-w6-rv-sa-stack-spill",
            True,
            xav_a64_w6_framed("xfn_w6f8", [
                [sym("adr-lbl"), 1, "xjtbl_w6"],
                [sym("stur-x"), 1, 29, -16],
                [sym("ldur-x"), 2, 29, -16],
                [sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-tc-spill",
            True,
            xav_a64_dump("xfn_w6f9", [
                [sym("lbl"), "xfn_w6f9"],
                [sym("adr-lbl"), 1, "xjtbl_w6"],
                [sym("str-x"), 1, 28, 512],
                [sym("ldr-x"), 2, 28, 512],
                [sym("str-x"), 0, 2, 0],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-partial-spill",
            True,
            xav_a64_w6_framed("xfn_w6f10", [
                [sym("adr-lbl"), 1, "xjtbl_w6"],
                [sym("stur-x"), 1, 29, -16],
                [sym("stur-w"), 3, 29, -16],
                [sym("ldur-x"), 2, 29, -16],
                [sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-below-sp",
            True,
            xav_a64_w6_framed("xfn_w6f11", [
                [sym("stp-pre"), 3, 4, 31, -2],
                [sym("ldp-post"), 3, 4, 31, 2],
                [sym("ldur-x"), 2, 31, -16],
                [sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-fmov",
            True,
            xav_a64_dump("xfn_w6f12", [
                [sym("lbl"), "xfn_w6f12"],
                [sym("adr-lbl"), 1, "xjtbl_w6"],
                [sym("fmov-dx"), 0, 1],
                [sym("fmov-xd"), 2, 0],
                [sym("str-x"), 0, 2, 0],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-scvtf",
            True,
            xav_a64_dump("xfn_w6f13", [
                [sym("lbl"), "xfn_w6f13"],
                [sym("adr-lbl"), 1, "xclo_w6"],
                [sym("scvtf-dx"), 0, 1],
                [sym("fadd-d"), 3, 0, 4],
                [sym("fcvtzs-xd"), 2, 3],
                [sym("str-x"), 0, 2, 0],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-fp-reload",
            True,
            xav_a64_w6_framed("xfn_w6f14", [
                [sym("adr-lbl"), 1, "xjtbl_w6"],
                [sym("stur-x"), 1, 29, -16],
                [sym("ldur-d"), 0, 29, -16],
                [sym("fmov-xd"), 2, 0],
                [sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-fp-spill",
            True,
            xav_a64_w6_framed("xfn_w6f21", [
                [sym("adr-lbl"), 1, "xjtbl_w6"],
                [sym("fmov-dx"), 0, 1],
                [sym("stur-d"), 0, 29, -16],
                [sym("ldur-x"), 2, 29, -16],
                [sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-neon-lane",
            True,
            xav_a64_dump("xfn_w6f22", [
                [sym("lbl"), "xfn_w6f22"],
                [sym("adr-lbl"), 1, "xjtbl_w6"],
                [sym("v-dup-gpr"), sym("d2"), 0, 1],
                [sym("v-umov-d"), 2, 0, 1],
                [sym("str-x"), 0, 2, 0],
                [sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        [
            "a64-neg-w6-rv-sa-spill-static-load",
            True,
            xav_a64_w6_clo_call("xfn_w6f15", [
                [sym("adr-lbl-add"), 1, "xstr_7", 2],
                [sym("stur-x"), 1, 29, -16],
                [sym("ldur-x"), 2, 29, -16],
                [sym("ldur-x"), 0, 2, 6]
            ]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-w6-rv-reinstall-initial-frame",
            True,
            xav_a64_w6_framed("xfn_w6f16", [
                [sym("ldr-x"), 1, 28, 208],
                [sym("cbz"), 1, ".Li"],
                [sym("b"), ".Lo"],
                [sym("lbl"), ".Li"],
                [sym("add-i12"), 2, 28, 2],
                [sym("add-i"), 2, 2, 512],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 2, 16],
                [sym("adr-lbl"), 0, ".Lo"],
                [sym("str-x"), 0, 2, 24],
                [sym("str-x"), 2, 28, 208],
                [sym("ldr-x"), 5, 28, 208],
                [sym("add-i12"), 3, 28, 2],
                [sym("add-i"), 3, 3, 512],
                [sym("stp-off"), 5, 29, 3, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 3, 16],
                [sym("adr-lbl"), 0, ".Lo"],
                [sym("str-x"), 0, 3, 24],
                [sym("str-x"), 3, 28, 208],
                [sym("lbl"), ".Lo"]
            ]),
            "TC initial catch frame installed while the catch top may be non-null"
        ],
        [
            "a64-neg-w6-rv-reinstall-record",
            True,
            xav_a64_w6_install_then("xfn_w6f17", [
                [sym("ldr-x"), 5, 28, 208],
                [sym("stp-off"), 5, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 2, 16],
                [sym("adr-lbl"), 0, ".Lh"],
                [sym("str-x"), 0, 2, 24],
                [sym("str-x"), 2, 28, 208]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-w6-rv-record-stale-top",
            True,
            xav_a64_w6_install_then("xfn_w6f18", [
                [sym("add-i"), 3, 1, 32],
                [sym("movz"), 12, 63392, 0],
                [sym("add-r"), 11, 28, 12],
                [sym("cmp-r"), 3, 11],
                [sym("bcond"), "cs", "rt_err_catch_depth"],
                [sym("stp-off"), 1, 29, 3, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 3, 16],
                [sym("adr-lbl"), 0, ".Lh"],
                [sym("str-x"), 0, 3, 24],
                [sym("str-x"), 3, 28, 208]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-w6-rv-record-from-link",
            True,
            xav_a64_w6_framed("xfn_w6f19", [
                [sym("ldr-x"), 1, 28, 208],
                [sym("ldr-x"), 4, 1, 0],
                [sym("add-i"), 2, 4, 32],
                [sym("movz"), 12, 63392, 0],
                [sym("add-r"), 11, 28, 12],
                [sym("cmp-r"), 2, 11],
                [sym("bcond"), "cs", ".Lo"],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 2, 16],
                [sym("adr-lbl"), 0, ".Lo"],
                [sym("str-x"), 0, 2, 24],
                [sym("str-x"), 2, 28, 208],
                [sym("lbl"), ".Lo"]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        [
            "a64-neg-w6-rv-initial-frame-after-call",
            True,
            xav_a64_w6_framed("xfn_w6f20", [
                [sym("ldr-x"), 1, 28, 208],
                [sym("cbz"), 1, ".Li"],
                [sym("b"), ".Lo"],
                [sym("lbl"), ".Li"],
                [sym("bl"), "rt_b_car"],
                [sym("ldr-x"), 1, 28, 208],
                [sym("add-i12"), 2, 28, 2],
                [sym("add-i"), 2, 2, 512],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("str-x"), 0, 2, 16],
                [sym("adr-lbl"), 0, ".Lo"],
                [sym("str-x"), 0, 2, 24],
                [sym("str-x"), 2, 28, 208],
                [sym("lbl"), ".Lo"]
            ]),
            "TC initial catch frame installed while the catch top may be non-null"
        ],
        [
            "a64-neg-w6-rv-unwind-sa-gpr",
            True,
            xav_a64_w6_catch_fn("xfn_w6f21", [
                [sym("adr-lbl"), 19, "xjtbl_w6"],
                [sym("movz"), 0, 0, 0],
                [sym("mov-rr"), 1, 31],
                [sym("bl"), "rt_b_error"]
            ], [[sym("str-x"), 0, 19, 0]]),
            "forbidden store through static code/data label address x19"
        ],
        [
            "a64-neg-w6-rv-unwind-sa-fp",
            True,
            xav_a64_w6_catch_fn("xfn_w6f22", [
                [sym("adr-lbl"), 0, "xjtbl_w6"],
                [sym("fmov-dx"), 8, 0],
                [sym("movz"), 0, 0, 0],
                [sym("mov-rr"), 1, 31],
                [sym("bl"), "rt_b_error"]
            ], [[sym("fmov-xd"), 1, 8], [sym("str-x"), 0, 1, 0]]),
            "forbidden store through static code/data label address x1"
        ]
    ]

# Positive W6 fixtures: real closure provenance shapes (spill/reload across a call, static closure, csel with nil,
# TC extra argument, verified rt_tail_guard / rt_alloc_clo / rt_b_funcall uses), d8..d15 save/restore, and the
# fused multi-value catch-return unwind tail (A8).
# local
def xav_a64_w6_pos_cases() -> list[Any]:
    return [
        [
            "a64-pos-w6-a7-spill-reload",
            True,
            xav_a64_w6_clo_call("xfn_w6p1", [[sym("stur-x"), 0, 29, -16], [sym("bl"), "rt_b_cons"], [sym("ldur-x"), 0, 29, -16]])
        ],
        [
            "a64-pos-w6-a7-static-clo",
            True,
            xav_a64_w6_clo_call("xfn_w6p2", [[sym("adr-lbl-add"), 0, "xclo_w6p2", 4]])
        ],
        [
            "a64-pos-w6-a7-csel-nil",
            True,
            xav_a64_w6_clo_call("xfn_w6p3", [[sym("movz"), 16, 7, 0], [sym("csel"), 0, 0, 16, "gt"]])
        ],
        ["a64-pos-w6-a7-tc-extra-arg", True, xav_a64_w6_clo_call("xfn_w6p4", [[sym("ldr-x"), 0, 28, 512]])],
        ["a64-pos-w6-a7-call-result", True, xav_a64_w6_clo_call("xfn_w6p5", [[sym("bl"), "rt_b_car"]])],
        [
            "a64-pos-w6-a7-tail-guard-entry",
            True,
            xav_a64_w6_tail_guard("xfn_w6p6", [[sym("adr-lbl"), 10, "xfn_w6sib"]])
        ],
        [
            "a64-pos-w6-a7-tail-guard-clo",
            True,
            xav_a64_w6_tail_guard("xfn_w6p7", [
                [sym("and-bm"), 17, 0, 0, 2],
                [sym("cmp-i"), 17, 4],
                [sym("bcond"), "ne", "rt_err_notfn"],
                [sym("mov-rr"), 9, 0],
                [sym("ldur-x"), 10, 9, 4]
            ])
        ],
        [
            "a64-pos-w6-a7-alloc-clo",
            True,
            xav_a64_dump2("xfn_w6p8", [
                [sym("lbl"), "xfn_w6p8"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("adr-lbl"), 0, "xfn_w6sib"],
                [sym("movz"), 1, 1, 0],
                [sym("movz"), 2, 1, 0],
                [sym("movz"), 3, 7, 0],
                [sym("bl"), "rt_alloc_clo"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-w6-a7-funcall-argv",
            True,
            xav_a64_dump("xfn_w6p9", [
                [sym("lbl"), "xfn_w6p9"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stur-x"), 0, 29, -16],
                [sym("movz"), 0, 1, 0],
                [sym("sub-i"), 1, 29, 16],
                [sym("bl"), "rt_b_funcall"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-w6-a6-pair-save-restore",
            True,
            xav_a64_dump("xfn_w6p10", [
                [sym("lbl"), "xfn_w6p10"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("stp-d-off"), 9, 8, 29, -2],
                [sym("fmov-dx"), 8, 0],
                [sym("fadd-d"), 9, 8, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("ldp-d-off"), 9, 8, 29, -2],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-w6-a6-q-save-restore",
            True,
            xav_a64_dump("xfn_w6p11", [
                [sym("lbl"), "xfn_w6p11"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("str-q"), 8, 31, 0],
                [sym("v-add"), sym("s4"), 8, 0, 1],
                [sym("v-dup-elt"), sym("s4"), 8, 8, 0],
                [sym("ldr-q"), 8, 31, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-w6-rv-literal-spill-across-call",
            True,
            xav_a64_w6_framed("xfn_w6p15", [
                [sym("adr-lbl-add"), 0, "xstr_7", 2],
                [sym("stur-x"), 0, 29, -16],
                [sym("bl"), "rt_b_car"],
                [sym("ldur-x"), 0, 29, -16],
                [sym("movz"), 1, 7, 0],
                [sym("bl"), "rt_b_cons"]
            ])
        ],
        ["a64-pos-w6-rv-ldr-rx-heap", True, xav_a64_w6_clo_call("xfn_w6p16", [[sym("ldr-rx"), 0, 1, 2, 1]])],
        [
            "a64-pos-w6-rv-static-f64-scvtf",
            True,
            xav_a64_w6_framed("xfn_w6p18", [
                [sym("adr-lbl-add"), 0, "xba_df64_1", 5],
                [sym("tst-bm"), 0, 0, 2],
                [sym("bcond"), "ne", ".Lz"],
                [sym("sbfm"), 0, 0, 3, 63],
                [sym("scvtf-dx"), 0, 0],
                [sym("fmov-dd"), 1, 0],
                [sym("lbl"), ".Lz"]
            ])
        ],
        [
            "a64-pos-w6-rv-str-rx-heap",
            True,
            xav_a64_dump("xfn_w6p17", [[sym("lbl"), "xfn_w6p17"], [sym("str-rx"), 3, 1, 2, 1], [sym("ret")]])
        ],
        [
            "a64-pos-w6-catch-fn-call",
            True,
            xav_a64_w6_catch_fn("xfn_w6p13", [[sym("bl"), "rt_b_car"]], None)
        ],
        [
            "a64-pos-w6-catch-fn-throw",
            True,
            xav_a64_w6_catch_fn("xfn_w6p14", [[sym("movz"), 0, 0, 0], [sym("mov-rr"), 1, 31], [sym("bl"), "rt_b_error"]], None)
        ],
        [
            "a64-pos-w6-a8-fused-mv-catch-ret",
            True,
            xav_a64_dump("xfn_w6p12", [
                [sym("lbl"), "xfn_w6p12"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("ldr-x"), 9, 28, 208],
                [sym("cbz"), 9, "rt_unwind_return"],
                [sym("movz"), 16, 2, 0],
                [sym("str-x"), 16, 28, 216],
                [sym("ldr-x"), 16, 9, 8],
                [sym("str-x"), 16, 28, 224],
                [sym("ldr-x"), 16, 9, 0],
                [sym("str-x"), 16, 28, 208],
                [sym("ldp-off"), 29, 16, 9, 1],
                [sym("mov-rr"), 31, 16],
                [sym("ldr-x"), 16, 9, 24],
                [sym("br"), 16]
            ])
        ],
        [
            "a64-pos-w6-catch-enter-paired-5",
            True,
            xav_a64_dump("xfn_w6p19", [
                [sym("lbl"), "xfn_w6p19"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 144],
                [sym("stp-off"), 20, 19, 29, -3],
                [sym("stp-off"), 22, 21, 29, -5],
                [sym("stp-off"), 24, 23, 29, -7],
                [sym("stur-x"), 25, 29, -72],
                [sym("stp-d-off"), 9, 8, 29, -11],
                [sym("stp-d-off"), 11, 10, 29, -13],
                [sym("stp-d-off"), 13, 12, 29, -15],
                [sym("stp-d-off"), 15, 14, 29, -17],
                [sym("ldr-x"), 1, 28, 208],
                [sym("cbz"), 1, ".Lz"],
                [sym("add-i"), 2, 1, 32],
                [sym("add-i12"), 0, 28, 15],
                [sym("add-i"), 0, 0, 1952],
                [sym("cmp-r"), 2, 0],
                [sym("bcond"), "cs", "rt_err_catch_depth"],
                [sym("b"), ".Lg"],
                [sym("lbl"), ".Lz"],
                [sym("add-i12"), 2, 28, 2],
                [sym("add-i"), 2, 2, 512],
                [sym("lbl"), ".Lg"],
                [sym("stp-off"), 1, 29, 2, 0],
                [sym("mov-rr"), 0, 31],
                [sym("adr-lbl"), 16, ".Lh"],
                [sym("stp-off"), 0, 16, 2, 2],
                [sym("str-x"), 2, 28, 208],
                [sym("movz"), 0, 7, 0],
                [sym("bl"), "rt_b_car"],
                [sym("ldr-x"), 16, 28, 208],
                [sym("ldr-x"), 16, 16, 0],
                [sym("str-x"), 16, 28, 208],
                [sym("b"), ".Ld"],
                [sym("lbl"), ".Lh"],
                [sym("ldp-off"), 20, 19, 29, -3],
                [sym("ldp-off"), 22, 21, 29, -5],
                [sym("ldp-off"), 24, 23, 29, -7],
                [sym("ldur-x"), 25, 29, -72],
                [sym("ldp-d-off"), 9, 8, 29, -11],
                [sym("ldp-d-off"), 11, 10, 29, -13],
                [sym("ldp-d-off"), 13, 12, 29, -15],
                [sym("ldp-d-off"), 15, 14, 29, -17],
                [sym("lbl"), ".Ld"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-vec-sub-bitwise-ishld",
            True,
            xav_a64_dump("xfn_w7p1", [
                [sym("lbl"), "xfn_w7p1"],
                [sym("v-sub"), sym("d2"), 0, 1, 2],
                [sym("v-fsub"), sym("d2"), 3, 0, 1],
                [sym("v-fsub"), sym("s4"), 4, 2, 3],
                [sym("v-and"), sym("b16"), 5, 0, 1],
                [sym("v-eor"), sym("b16"), 6, 5, 2],
                [sym("v-eor"), 7, 6, 3],
                [sym("dmb-ishld")],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-vec-sub-d8-save-restore",
            True,
            xav_a64_dump("xfn_w7p2", [
                [sym("lbl"), "xfn_w7p2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("str-q"), 8, 31, 0],
                [sym("v-fsub"), sym("d2"), 8, 0, 1],
                [sym("v-eor"), 8, 8, 2],
                [sym("ldr-q"), 8, 31, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-pos-cmp-ne-fallthrough-staged-err",
            True,
            xav_a64_dump("xfn_a64_ne_ub1", [
                [sym("lbl"), "xfn_a64_ne_ub1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -16],
                [sym("cmp-i"), 0, 1],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("sub-i"), 1, 29, 16],
                [sym("bl"), "rt_b_error"],
                [sym("lbl"), ".Lskip"],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ]
    ]

# Negative AArch64 MIR fixtures for v-sub/v-fsub/v-and/v-eor operand validation, d8..d15 saves, and fsa-m taint.
# local
def xav_a64_neg_vec_cases() -> list[Any]:
    return [
        [
            "a64-neg-v-fsub-bad-arr",
            None,
            xav_a64_dump("xfn_w7n1", [[sym("lbl"), "xfn_w7n1"], [sym("v-fsub"), sym("b16"), 0, 1, 2], [sym("ret")]]),
            "invalid NEON 3-reg"
        ],
        [
            "a64-neg-v-and-bad-arr",
            None,
            xav_a64_dump("xfn_w7n2", [[sym("lbl"), "xfn_w7n2"], [sym("v-and"), sym("s4"), 0, 1, 2], [sym("ret")]]),
            "invalid NEON 3-reg"
        ],
        [
            "a64-neg-v-eor-bad-arr",
            None,
            xav_a64_dump("xfn_w7n3", [[sym("lbl"), "xfn_w7n3"], [sym("v-eor"), sym("d2"), 0, 1, 2], [sym("ret")]]),
            "invalid NEON v-eor"
        ],
        [
            "a64-neg-v-eor-4arg-bad-reg",
            None,
            xav_a64_dump("xfn_w7n4", [[sym("lbl"), "xfn_w7n4"], [sym("v-eor"), 32, 0, 1], [sym("ret")]]),
            "invalid NEON v-eor"
        ],
        [
            "a64-neg-v-sub-bad-reg",
            None,
            xav_a64_dump("xfn_w7n5", [[sym("lbl"), "xfn_w7n5"], [sym("v-sub"), sym("d2"), 32, 0, 1], [sym("ret")]]),
            "invalid NEON 3-reg"
        ],
        [
            "a64-neg-v-fsub-d8-clobber",
            None,
            xav_a64_dump("xfn_w7n6", [[sym("lbl"), "xfn_w7n6"], [sym("v-fsub"), sym("d2"), 8, 0, 1], [sym("ret")]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-sub-d9-clobber",
            None,
            xav_a64_dump("xfn_w7n7", [[sym("lbl"), "xfn_w7n7"], [sym("v-sub"), sym("s4"), 9, 0, 1], [sym("ret")]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-and-d10-clobber",
            None,
            xav_a64_dump("xfn_w7n8", [[sym("lbl"), "xfn_w7n8"], [sym("v-and"), sym("b16"), 10, 0, 1], [sym("ret")]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-eor-5arg-d11-clobber",
            None,
            xav_a64_dump("xfn_w7n9", [[sym("lbl"), "xfn_w7n9"], [sym("v-eor"), sym("b16"), 11, 0, 1], [sym("ret")]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-eor-4arg-d12-clobber",
            None,
            xav_a64_dump("xfn_w7n10", [[sym("lbl"), "xfn_w7n10"], [sym("v-eor"), 12, 0, 1], [sym("ret")]]),
            "callee-saved"
        ],
        [
            "a64-neg-v-eor-4arg-fsa-launder",
            None,
            xav_a64_dump("xfn_w7n11", [
                [sym("lbl"), "xfn_w7n11"],
                [sym("adr-lbl"), 0, "xglb_secret"],
                [sym("fmov-dx"), 0, 0],
                [sym("v-eor"), 1, 0, 2],
                [sym("fmov-xd"), 3, 1],
                [sym("str-x"), 4, 3, 0],
                [sym("ret")]
            ]),
            "static code/data label"
        ]
    ]

# Positive AArch64 fixtures for R1074: jump-table `mov-rr` copy `ubnd`, GC stack-slot in-place `and-bm` tag-tests,
# and callee-saved `x19` `k48` discriminant propagation across `bl`.
def xav_a64_pos_r1074_cases() -> list[Any]:
    sink = [
        [sym("lbl"), "xfn_r1074s"],
        [sym("movz"), 5, 7, 0],
        [sym("stur-x"), 5, 0, -2],
        [sym("movz"), 0, 7, 0],
        [sym("ret")]
    ]
    hlp = [[sym("lbl"), "xfn_r1074h"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
    return [
        [
            "a64-pos-r1074-jtbl-mov-rr-copy-ubnd",
            None,
            xav_a64_jtbl_dump("xfn_r1074jp", [
                [sym("lbl"), "xfn_r1074jp"],
                [sym("sbfm"), 16, 0, 3, 63],
                [sym("mov-rr"), 17, 16],
                [sym("cmp-i"), 16, 2],
                [sym("bcond"), "cs", "xjtd_r1074"],
                [sym("adr-lbl"), 16, "xjtbl_r1074"],
                [sym("ldr-rx"), 16, 16, 17, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_r1074"],
                [sym("movz"), 0, 7, 0],
                [sym("ret")],
                [sym("lbl"), "xjtd_r1074"],
                [sym("movz"), 0, 15, 0],
                [sym("ret")]
            ], [["xjtbl_r1074", "xjta_r1074", "xjtd_r1074"]])
        ],
        [
            "a64-pos-r1074-gc-slot-andbm-cbnz",
            None,
            xav_a64_csp_t_dump(
                "xfn_r1074gp1",
                2,
                [
                    [sym("lbl"), "xfn_r1074gp1"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("movz"), 16, 2, 0],
                    [sym("stp-off"), 19, 16, 29, -2],
                    [sym("stur-x"), 0, 29, -24],
                    [sym("ldur-x"), 6, 29, -24],
                    [sym("and-bm"), 6, 6, 0, 2],
                    [sym("cbnz"), 6, ".Lno"],
                    [sym("ldur-x"), 0, 29, -24],
                    [sym("ubfm"), 2, 0, 62, 61],
                    [sym("stur-x"), 2, 29, -24],
                    [sym("bl"), "rt_b_cons"],
                    [sym("lbl"), ".Lno"],
                    [sym("ldur-x"), 19, 29, -16],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r1074-gc-slot-andbm-cmp-bne",
            None,
            xav_a64_csp_t_dump(
                "xfn_r1074gp2",
                2,
                [
                    [sym("lbl"), "xfn_r1074gp2"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("movz"), 16, 2, 0],
                    [sym("stp-off"), 19, 16, 29, -2],
                    [sym("stur-x"), 0, 29, -24],
                    [sym("ldur-x"), 6, 29, -24],
                    [sym("and-bm"), 6, 6, 0, 2],
                    [sym("cmp-i"), 6, 0],
                    [sym("bcond"), "ne", ".Lno"],
                    [sym("ldur-x"), 0, 29, -24],
                    [sym("ubfm"), 2, 0, 62, 61],
                    [sym("stur-x"), 2, 29, -24],
                    [sym("bl"), "rt_b_cons"],
                    [sym("lbl"), ".Lno"],
                    [sym("ldur-x"), 19, 29, -16],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            )
        ],
        [
            "a64-pos-r1074-sa-find-k48-x19-bl",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r1074kp",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r1074kp"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_r1074kg"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_r1074s"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r1074kg",
                        1,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r1074kg"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("movz"), 16, 1, 0],
                            [sym("stp-off"), 19, 16, 29, -2],
                            [sym("cbz"), 0, ".Lok"],
                            [sym("movz"), 19, 12104, 0],
                            [sym("movk"), 19, 341, 1],
                            [sym("bl"), "xfn_r1074h"],
                            [sym("mov-rr"), 1, 0],
                            [sym("mov-rr"), 0, 19],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldur-x"), 19, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_r1074h", 0, 32, True, hlp],
                    ["xfn_r1074s", 0, 32, True, sink]
                ]
            ]
        ]
    ]

# Negative AArch64 fixtures for R1074: clobbered/OOB `mov-rr` jump-table copies, clobbered stack-slot/NZCV tag-tests,
# and caller-saved `x9` or non-GC-safe `x19` `k48` across `bl`.
def xav_a64_neg_r1074_cases() -> list[Any]:
    sink = [
        [sym("lbl"), "xfn_r1074sn"],
        [sym("movz"), 5, 7, 0],
        [sym("stur-x"), 5, 0, -2],
        [sym("movz"), 0, 7, 0],
        [sym("ret")]
    ]
    hlp = [[sym("lbl"), "xfn_r1074hn"], [sym("adr-lbl-add"), 0, "xstr_7", 2], [sym("ret")]]
    return [
        [
            "a64-neg-r1074-jtbl-mov-rr-clob",
            None,
            xav_a64_jtbl_dump("xfn_r1074jn1", [
                [sym("lbl"), "xfn_r1074jn1"],
                [sym("sbfm"), 16, 0, 3, 63],
                [sym("mov-rr"), 17, 16],
                [sym("add-i"), 17, 17, 1],
                [sym("cmp-i"), 16, 2],
                [sym("bcond"), "cs", "xjtd_r1074n1"],
                [sym("adr-lbl"), 16, "xjtbl_r1074n1"],
                [sym("ldr-rx"), 16, 16, 17, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_r1074n1"],
                [sym("movz"), 0, 7, 0],
                [sym("ret")],
                [sym("lbl"), "xjtd_r1074n1"],
                [sym("movz"), 0, 15, 0],
                [sym("ret")]
            ], [["xjtbl_r1074n1", "xjta_r1074n1", "xjtd_r1074n1"]]),
            "not proven in [0, 2)"
        ],
        [
            "a64-neg-r1074-jtbl-mov-rr-oob",
            None,
            xav_a64_jtbl_dump("xfn_r1074jn2", [
                [sym("lbl"), "xfn_r1074jn2"],
                [sym("sbfm"), 16, 0, 3, 63],
                [sym("mov-rr"), 17, 16],
                [sym("cmp-i"), 16, 3],
                [sym("bcond"), "cs", "xjtd_r1074n2"],
                [sym("adr-lbl"), 16, "xjtbl_r1074n2"],
                [sym("ldr-rx"), 16, 16, 17, 1],
                [sym("br"), 16],
                [sym("lbl"), "xjta_r1074n2"],
                [sym("movz"), 0, 7, 0],
                [sym("ret")],
                [sym("lbl"), "xjtd_r1074n2"],
                [sym("movz"), 0, 15, 0],
                [sym("ret")]
            ], [["xjtbl_r1074n2", "xjta_r1074n2", "xjtd_r1074n2"]]),
            "exceeds table span 2"
        ],
        [
            "a64-neg-r1074-gc-slot-andbm-clob-slot",
            None,
            xav_a64_csp_t_dump(
                "xfn_r1074gn1",
                2,
                [
                    [sym("lbl"), "xfn_r1074gn1"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("movz"), 16, 2, 0],
                    [sym("stp-off"), 19, 16, 29, -2],
                    [sym("stur-x"), 0, 29, -24],
                    [sym("ldur-x"), 6, 29, -24],
                    [sym("and-bm"), 6, 6, 0, 2],
                    [sym("stur-x"), 1, 29, -24],
                    [sym("cbnz"), 6, ".Lno"],
                    [sym("ldur-x"), 0, 29, -24],
                    [sym("ubfm"), 2, 0, 62, 61],
                    [sym("stur-x"), 2, 29, -24],
                    [sym("bl"), "rt_b_cons"],
                    [sym("lbl"), ".Lno"],
                    [sym("ldur-x"), 19, 29, -16],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "R1 violation"
        ],
        [
            "a64-neg-r1074-gc-slot-andbm-clob-flags",
            None,
            xav_a64_csp_t_dump(
                "xfn_r1074gn2",
                2,
                [
                    [sym("lbl"), "xfn_r1074gn2"],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("movz"), 16, 2, 0],
                    [sym("stp-off"), 19, 16, 29, -2],
                    [sym("stur-x"), 0, 29, -24],
                    [sym("ldur-x"), 6, 29, -24],
                    [sym("and-bm"), 6, 6, 0, 2],
                    [sym("cmp-i"), 6, 0],
                    [sym("cmp-i"), 1, 0],
                    [sym("bcond"), "ne", ".Lno"],
                    [sym("ldur-x"), 0, 29, -24],
                    [sym("ubfm"), 2, 0, 62, 61],
                    [sym("stur-x"), 2, 29, -24],
                    [sym("bl"), "rt_b_cons"],
                    [sym("lbl"), ".Lno"],
                    [sym("ldur-x"), 19, 29, -16],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ]
            ),
            "R1 violation"
        ],
        [
            "a64-neg-r1074-sa-find-k48-x9-bl",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r1074kn1",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r1074kn1"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_r1074kg1"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_r1074sn"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r1074kg1",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r1074kg1"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("cbz"), 0, ".Lok"],
                            [sym("movz"), 9, 12104, 0],
                            [sym("movk"), 9, 341, 1],
                            [sym("bl"), "xfn_r1074hn"],
                            [sym("mov-rr"), 1, 0],
                            [sym("mov-rr"), 0, 9],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_r1074hn", 0, 32, True, hlp],
                    ["xfn_r1074sn", 0, 32, True, sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
        ],
        [
            "a64-neg-r1074-sa-find-k48-x19-tag1-bl",
            True,
            [
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                [
                    [
                        "xfn_r1074kn2",
                        0,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r1074kn2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("str-x"), 31, 28, 224],
                            [sym("bl"), "xfn_r1074kg2"],
                            [sym("ldp-off"), 17, 16, 28, 27],
                            [sym("cmp-r"), 16, 29],
                            [sym("movz"), 16, 7, 0],
                            [sym("ccmp-i"), 17, 1, 4, "eq"],
                            [sym("csel"), 1, 1, 16, "gt"],
                            [sym("movz"), 16, 12096, 0],
                            [sym("movk"), 16, 341, 1],
                            [sym("cmp-r"), 0, 16],
                            [sym("bcond"), "ne", ".Lskip"],
                            [sym("mov-rr"), 0, 1],
                            [sym("bl"), "xfn_r1074sn"],
                            [sym("lbl"), ".Lskip"],
                            [sym("movz"), 0, 7, 0],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    [
                        "xfn_r1074kg2",
                        1,
                        32,
                        True,
                        [
                            [sym("lbl"), "xfn_r1074kg2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("movz"), 16, 1, 0],
                            [sym("stp-off"), 19, 16, 29, -2],
                            [sym("cbz"), 0, ".Lok"],
                            [sym("movz"), 19, 12105, 0],
                            [sym("movk"), 19, 341, 1],
                            [sym("bl"), "xfn_r1074hn"],
                            [sym("mov-rr"), 1, 0],
                            [sym("mov-rr"), 0, 19],
                            [sym("b"), ".Ltm"],
                            [sym("lbl"), ".Lok"],
                            [sym("movz"), 0, 12096, 0],
                            [sym("movk"), 0, 341, 1],
                            [sym("movz"), 1, 7, 0],
                            [sym("lbl"), ".Ltm"],
                            [sym("movz"), 16, 2, 0],
                            [sym("str-x"), 16, 28, 216],
                            [sym("ldr-x"), 16, 29, 0],
                            [sym("str-x"), 16, 28, 224],
                            [sym("ldur-x"), 19, 29, -16],
                            [sym("mov-rr"), 31, 29],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ]
                    ],
                    ["xfn_r1074hn", 0, 32, True, hlp],
                    ["xfn_r1074sn", 0, 32, True, sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
        ]
    ]

