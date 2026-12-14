// [Alien pure view (rust) | 30 fns, 0 structs | 0 effectful]

/// Build a 5-element AArch64 MIR dump fixture (no jump-table metadata).
// local
fn xav_a64_dump(fname: String, insts: Vec<Val>) -> Vec<Val> {
    vec![sym("xa-air-a64-mir-dump"), "a64-test", None, None, vec![vec![fname, 0, 32, true, insts]]]
}

/// Build a two-function AArch64 MIR dump fixture (a verified sibling entry `xfn_w6sib` for tail-guard / closure targets).
// local
fn xav_a64_dump2(fname: String, insts: Vec<Val>) -> Vec<Val> {
    vec![
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        None,
        None,
        vec![
            vec![fname, 0, 32, true, insts],
            vec!["xfn_w6sib", 0, 32, true, vec![vec![sym("lbl"), "xfn_w6sib"], vec![sym("ret")]]]
        ]
    ]
}

/// Build a 6-element AArch64 MIR dump fixture with explicit ordered jump-table metadata.
// local
fn xav_a64_jtbl_dump(fname: String, insts: Vec<Val>, jtbls: Vec<Val>) -> Vec<Val> {
    vec![
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        None,
        None,
        vec![vec![fname, 0, 32, true, insts, jtbls]]
    ]
}

/// Drive the shared ACR policy through the AArch64 verifier's direct call path.
// local
fn xav_a64_acr_call(tgt: String) -> Vec<Val> {
    xav_a64_dump("xfn_a64_acr_policy", append(
        vec![
            vec![sym("lbl"), "xfn_a64_acr_policy"],
            vec![sym("stp-pre"), 29, 30, 31, -2],
            vec![sym("mov-rr"), 29, 31]
        ],
        cons(
            vec![sym("bl"), tgt],
            vec![vec![sym("mov-rr"), 31, 29], vec![sym("ldp-post"), 29, 30, 31, 2], vec![sym("ret")]]
        )
    ))
}

/// Check AArch64 label admission only. The shared policy test asserts the arity table separately.
// local
fn xav_a64_acr_pos(specs: Vec<(String, i64)>, acc: Vec<Val>) -> Vec<Val> {
    if specs.is_none() {
        acc
    } else {
        let tgt = head(head(specs));
        xav_a64_acr_pos(tail(specs), cons(vec![concat("a64-acr-public-", tgt), None, xav_a64_acr_call(tgt)], acc))
    }
}

/// Check that AArch64 cannot call the same internal labels rejected on x86-64.
// local
fn xav_a64_acr_neg(targets: Vec<String>, acc: Vec<Val>) -> Vec<Val> {
    if targets.is_none() {
        acc
    } else {
        let tgt = head(targets);
        xav_a64_acr_neg(tail(targets), cons(
            vec![
                concat("a64-acr-internal-", tgt),
                None,
                xav_a64_acr_call(tgt),
                concat("non-user-callable runtime routine: ", tgt)
            ],
            acc
        ))
    }
}

/// Positive AArch64 MIR fixtures `(name strict-also-p dump)`.
// local
fn xav_a64_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-frameless-leaf",
            true,
            xav_a64_dump("xfn_a64p1", vec![
                vec![sym("lbl"), "xfn_a64p1"],
                vec![sym("add-i"), 0, 0, 8],
                vec![sym("dmb-ish")],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-framed-cs-call",
            true,
            xav_a64_dump("xfn_a64p2", vec![
                vec![sym("lbl"), "xfn_a64p2"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 32],
                vec![sym("movz"), 16, 2, 0],
                vec![sym("stur-x"), 16, 29, -8],
                vec![sym("stp-off"), 20, 19, 29, -3],
                vec![sym("mov-rr"), 19, 0],
                vec![sym("mov-rr"), 20, 1],
                vec![sym("bl"), "rt_b_cons"],
                vec![sym("ldp-off"), 20, 19, 29, -3],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-jtbl-cmp-cs",
            true,
            xav_a64_jtbl_dump("xfn_a64p3", vec![
                vec![sym("lbl"), "xfn_a64p3"],
                vec![sym("cmp-i"), 0, 2],
                vec![sym("bcond"), "cs", "xjtd_p3"],
                vec![sym("adr-lbl"), 16, "xjtbl_p3"],
                vec![sym("ldr-rx"), 16, 16, 0, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_p3"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("ret")],
                vec![sym("lbl"), "xjtd_p3"],
                vec![sym("movz"), 0, 15, 0],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_p3", "xjta_p3", "xjtd_p3"]])
        ],
        vec![
            "a64-pos-jtbl-and-bm",
            true,
            xav_a64_jtbl_dump("xfn_a64p4", vec![
                vec![sym("lbl"), "xfn_a64p4"],
                vec![sym("and-bm"), 1, 0, 0, 1],
                vec![sym("adr-lbl"), 16, "xjtbl_p4"],
                vec![sym("ldr-rx"), 16, 16, 1, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_p4"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("ret")],
                vec![sym("lbl"), "xjtd_p4"],
                vec![sym("movz"), 0, 15, 0],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_p4", "xjta_p4", "xjtd_p4", "xjtd_p4", "xjtd_p4"]])
        ],
        vec![
            "a64-pos-heap-bump-alloc",
            true,
            xav_a64_dump("xfn_a64p5", vec![
                vec![sym("lbl"), "xfn_a64p5"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("add-i"), 16, 27, 24],
                vec![sym("cmp-r"), 16, 26],
                vec![sym("bcond"), "hi", ".Lslow"],
                vec![sym("mov-rr"), 0, 27],
                vec![sym("mov-rr"), 27, 16],
                vec![sym("b"), ".Ldone"],
                vec![sym("lbl"), ".Lslow"],
                vec![sym("movz"), 0, 24, 0],
                vec![sym("bl"), "rt_alloc"],
                vec![sym("lbl"), ".Ldone"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-verified-clo-blr",
            true,
            xav_a64_dump("xfn_a64p6", vec![
                vec![sym("lbl"), "xfn_a64p6"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", ".Lslow"],
                vec![sym("mov-rr"), 9, 0],
                vec![sym("ldur-x"), 16, 9, 4],
                vec![sym("blr"), 16],
                vec![sym("b"), ".Ldone"],
                vec![sym("lbl"), ".Lslow"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("lbl"), ".Ldone"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-strict-pure-clo",
            true,
            xav_a64_dump("xfn_a64p7", vec![vec![sym("lbl"), "xfn_a64p7"], vec![sym("adr-lbl-add"), 0, "rt_clo_car", 4], vec![sym("ret")]])
        ],
        vec![
            "a64-pos-tierA-ffi",
            None,
            xav_a64_dump("xfn_a64p8", vec![
                vec![sym("lbl"), "xfn_a64p8"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("bl"), "rt_ffi_read_u8"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-strict-u64-helpers",
            true,
            xav_a64_dump("xfn_a64p9", vec![
                vec![sym("lbl"), "xfn_a64p9"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("bl"), "rt_w1d_val_to_low_u64"],
                vec![sym("bl"), "rt_w1d_u64_to_val"],
                vec![sym("adr-lbl-add"), 0, "rt_clo_u64_add", 4],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ]
    ]
}

/// Negative AArch64 MIR fixtures group 1: privileged/system ops, standalone brk, x18, and unvalidated br/blr.
// local
fn xav_a64_neg_priv_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-priv-svc",
            None,
            xav_a64_dump("xfn_a64n1", vec![
                vec![sym("lbl"), "xfn_a64n1"],
                vec![sym("movz"), 8, 93, 0],
                vec![sym("svc"), 0],
                vec![sym("ret")]
            ]),
            "forbidden privileged/system instruction: svc"
        ],
        vec![
            "a64-neg-priv-hvc",
            true,
            xav_a64_dump("xfn_a64n2", vec![vec![sym("lbl"), "xfn_a64n2"], vec![sym("hvc"), 0], vec![sym("ret")]]),
            "forbidden privileged/system instruction under --strict-unpriv: hvc"
        ],
        vec![
            "a64-neg-priv-smc",
            true,
            xav_a64_dump("xfn_a64n3", vec![vec![sym("lbl"), "xfn_a64n3"], vec![sym("smc"), 0], vec![sym("ret")]]),
            "forbidden privileged/system instruction under --strict-unpriv: smc"
        ],
        vec![
            "a64-neg-priv-msr-tpidr",
            None,
            xav_a64_dump("xfn_a64n4", vec![vec![sym("lbl"), "xfn_a64n4"], vec![sym("msr-tpidr"), 0], vec![sym("ret")]]),
            "forbidden privileged/system instruction: msr-tpidr"
        ],
        vec![
            "a64-neg-priv-mrs-tpidr",
            None,
            xav_a64_dump("xfn_a64n5", vec![vec![sym("lbl"), "xfn_a64n5"], vec![sym("mrs-tpidr"), 0], vec![sym("ret")]]),
            "forbidden privileged/system instruction: mrs-tpidr"
        ],
        vec![
            "a64-neg-priv-dc-cvau",
            None,
            xav_a64_dump("xfn_a64n6", vec![vec![sym("lbl"), "xfn_a64n6"], vec![sym("dc-cvau"), 0], vec![sym("ret")]]),
            "forbidden privileged/system instruction: dc-cvau"
        ],
        vec![
            "a64-neg-standalone-brk",
            None,
            xav_a64_dump("xfn_a64n7", vec![vec![sym("lbl"), "xfn_a64n7"], vec![sym("brk"), 0], vec![sym("ret")]]),
            "forbidden standalone brk"
        ],
        vec![
            "a64-neg-write-x18",
            None,
            xav_a64_dump("xfn_a64n8", vec![vec![sym("lbl"), "xfn_a64n8"], vec![sym("movz"), 18, 1, 0], vec![sym("ret")]]),
            "forbidden write to platform register x18"
        ],
        vec![
            "a64-neg-unvalidated-br",
            None,
            xav_a64_dump("xfn_a64n9", vec![vec![sym("lbl"), "xfn_a64n9"], vec![sym("br"), 0]]),
            "unvalidated indirect branch br x0"
        ],
        vec![
            "a64-neg-unvalidated-blr",
            None,
            xav_a64_dump("xfn_a64n10", vec![
                vec![sym("lbl"), "xfn_a64n10"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("blr"), 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unvalidated indirect call blr x0"
        ],
        vec![
            "a64-neg-d4a-mrs-disallowed-sysreg",
            None,
            xav_a64_dump("xfn_a64n11", vec![vec![sym("lbl"), "xfn_a64n11"], vec![sym("mrs-sysreg"), 0, 16512], vec![sym("ret")]]),
            "disallowed mrs-sysreg encoding: 16512"
        ],
        vec![
            "a64-neg-d4a-msr-readonly-sysreg",
            None,
            xav_a64_dump("xfn_a64n12", vec![vec![sym("lbl"), "xfn_a64n12"], vec![sym("msr-sysreg"), 0, 22816], vec![sym("ret")]]),
            "disallowed msr-sysreg encoding: 22816"
        ],
        vec![
            "a64-neg-d4a-msr-from-x28",
            None,
            xav_a64_dump("xfn_a64n13", vec![vec![sym("lbl"), "xfn_a64n13"], vec![sym("msr-sysreg"), 28, 24345], vec![sym("ret")]]),
            "forbidden msr-sysreg from x28"
        ]
    ]
}

/// Negative AArch64 MIR fixtures group 2: stack alignment, frame pairing, below-SP writes, x29/x30 & callee-saved.
// local
fn xav_a64_neg_frame_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-unaligned-sp",
            None,
            xav_a64_dump("xfn_a64n11", vec![
                vec![sym("lbl"), "xfn_a64n11"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 8],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unaligned stack pointer sp"
        ],
        vec![
            "a64-neg-write-below-sp",
            None,
            xav_a64_dump("xfn_a64n12", vec![vec![sym("lbl"), "xfn_a64n12"], vec![sym("stur-x"), 0, 31, -8], vec![sym("ret")]]),
            "write below stack pointer sp"
        ],
        vec![
            "a64-neg-x29-clobber-saved-lr",
            None,
            xav_a64_dump("xfn_a64n13", vec![
                vec![sym("lbl"), "xfn_a64n13"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stur-x"), 0, 29, 8],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "overwrites saved x29/x30"
        ],
        vec![
            "a64-neg-x29-below-sp",
            None,
            xav_a64_dump("xfn_a64n14", vec![
                vec![sym("lbl"), "xfn_a64n14"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stur-x"), 0, 29, -32],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "write below stack pointer sp"
        ],
        vec![
            "a64-neg-corrupt-x29",
            None,
            xav_a64_dump("xfn_a64n15", vec![vec![sym("lbl"), "xfn_a64n15"], vec![sym("movz"), 29, 0, 0], vec![sym("ret")]]),
            "corrupted frame pointer x29"
        ],
        vec![
            "a64-neg-corrupt-x30",
            None,
            xav_a64_dump("xfn_a64n16", vec![vec![sym("lbl"), "xfn_a64n16"], vec![sym("movz"), 30, 0, 0], vec![sym("ret")]]),
            "corrupted link register x30"
        ],
        vec![
            "a64-neg-unbalanced-ret",
            None,
            xav_a64_dump("xfn_a64n17", vec![
                vec![sym("lbl"), "xfn_a64n17"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("ret")]
            ]),
            "unbalanced x29/x30 frame"
        ],
        vec![
            "a64-neg-call-unsaved-x30",
            None,
            xav_a64_dump("xfn_a64n18", vec![vec![sym("lbl"), "xfn_a64n18"], vec![sym("bl"), "rt_b_cons"], vec![sym("ret")]]),
            "clobbers unsaved link register x30"
        ],
        vec![
            "a64-neg-unrestored-x19",
            None,
            xav_a64_dump("xfn_a64n19", vec![
                vec![sym("lbl"), "xfn_a64n19"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("movz"), 19, 42, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register"
        ]
    ]
}

/// Negative AArch64 MIR fixtures group 3: heap/TC integrity (x26/x27/x28), Tier A/B call policy, and branches/jtbls.
// local
fn xav_a64_neg_policy_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-clobber-x28",
            None,
            xav_a64_dump("xfn_a64n20", vec![vec![sym("lbl"), "xfn_a64n20"], vec![sym("movz"), 28, 0, 0], vec![sym("ret")]]),
            "forbidden modification of TC register x28"
        ],
        vec![
            "a64-neg-private-tc-store",
            None,
            xav_a64_dump("xfn_a64n21", vec![vec![sym("lbl"), "xfn_a64n21"], vec![sym("str-x"), 0, 28, 504], vec![sym("ret")]]),
            "forbidden write to private TC slot [x28 + 504]"
        ],
        vec![
            "a64-neg-clobber-x26",
            None,
            xav_a64_dump("xfn_a64n22", vec![vec![sym("lbl"), "xfn_a64n22"], vec![sym("movz"), 26, 0, 0], vec![sym("ret")]]),
            "forbidden modification of heap-limit register x26"
        ],
        vec![
            "a64-neg-corrupt-x27",
            None,
            xav_a64_dump("xfn_a64n23", vec![vec![sym("lbl"), "xfn_a64n23"], vec![sym("movz"), 27, 0, 0], vec![sym("ret")]]),
            "corrupted heap pointer x27"
        ],
        vec![
            "a64-neg-unaligned-x27",
            None,
            xav_a64_dump("xfn_a64n24", vec![vec![sym("lbl"), "xfn_a64n24"], vec![sym("add-i"), 27, 27, 3], vec![sym("ret")]]),
            "unaligned or non-positive heap pointer bump on x27"
        ],
        vec![
            "a64-neg-unguarded-x27-mov",
            None,
            xav_a64_dump("xfn_a64n25", vec![
                vec![sym("lbl"), "xfn_a64n25"],
                vec![sym("add-i"), 16, 27, 24],
                vec![sym("mov-rr"), 27, 16],
                vec![sym("ret")]
            ]),
            "corrupted heap pointer x27"
        ],
        vec![
            "a64-neg-call-rt-pal",
            None,
            xav_a64_dump("xfn_a64n26", vec![
                vec![sym("lbl"), "xfn_a64n26"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("bl"), "rt_pal_mprotect"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "non-user-callable runtime routine: rt_pal_mprotect"
        ],
        vec![
            "a64-neg-call-rt-gc-run",
            None,
            xav_a64_dump("xfn_a64n27", vec![
                vec![sym("lbl"), "xfn_a64n27"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("bl"), "rt_gc_run"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "non-user-callable runtime routine: rt_gc_run"
        ],
        vec![
            "a64-neg-strict-write-file",
            true,
            xav_a64_dump("xfn_a64n28", vec![
                vec![sym("lbl"), "xfn_a64n28"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("bl"), "rt_b_write_file"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file"
        ],
        vec![
            "a64-neg-strict-ffi",
            true,
            xav_a64_dump("xfn_a64n29", vec![
                vec![sym("lbl"), "xfn_a64n29"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("bl"), "rt_ffi_read_u8"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8"
        ],
        vec![
            "a64-neg-strict-clo-write",
            true,
            xav_a64_dump("xfn_a64n30", vec![
                vec![sym("lbl"), "xfn_a64n30"],
                vec![sym("adr-lbl-add"), 0, "rt_clo_write_file", 4],
                vec![sym("ret")]
            ]),
            "forbidden adr-lbl of effectful builtin closure under --strict-unpriv: rt_clo_write_file"
        ],
        vec![
            "a64-neg-strict-cross-unit",
            true,
            xav_a64_dump("xfn_a64n31", vec![
                vec![sym("lbl"), "xfn_a64n31"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("bl"), "xfn_external_unverified"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden cross-unit call/jump under --strict-unpriv: xfn_external_unverified"
        ],
        vec![
            "a64-neg-undef-local-br",
            None,
            xav_a64_dump("xfn_a64n32", vec![vec![sym("lbl"), "xfn_a64n32"], vec![sym("b"), ".Lmissing_target"]]),
            "branch to undefined local label: .Lmissing_target"
        ],
        vec![
            "a64-neg-jtbl-oob",
            None,
            xav_a64_jtbl_dump("xfn_a64n33", vec![
                vec![sym("lbl"), "xfn_a64n33"],
                vec![sym("cmp-i"), 0, 3],
                vec![sym("bcond"), "cs", "xjtd_n33"],
                vec![sym("adr-lbl"), 16, "xjtbl_n33"],
                vec![sym("ldr-rx"), 16, 16, 0, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_n33"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("ret")],
                vec![sym("lbl"), "xjtd_n33"],
                vec![sym("movz"), 0, 15, 0],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_n33", "xjta_n33", "xjtd_n33"]]),
            "exceeds table span 2"
        ],
        vec![
            "a64-neg-jtbl-signed-ge",
            None,
            xav_a64_jtbl_dump("xfn_a64n34", vec![
                vec![sym("lbl"), "xfn_a64n34"],
                vec![sym("cmp-i"), 0, 2],
                vec![sym("bcond"), "ge", "xjtd_n34"],
                vec![sym("adr-lbl"), 16, "xjtbl_n34"],
                vec![sym("ldr-rx"), 16, 16, 0, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_n34"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("ret")],
                vec![sym("lbl"), "xjtd_n34"],
                vec![sym("movz"), 0, 15, 0],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_n34", "xjta_n34", "xjtd_n34"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "a64-neg-jtbl-nometa",
            None,
            xav_a64_dump("xfn_a64n35", vec![
                vec![sym("lbl"), "xfn_a64n35"],
                vec![sym("movz"), 0, 0, 0],
                vec![sym("adr-lbl"), 16, "xjtbl_n35"],
                vec![sym("ldr-rx"), 16, 16, 0, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_n35"],
                vec![sym("ret")]
            ]),
            "missing jump-table metadata for xjtbl_n35"
        ],
        vec![
            "a64-neg-fp-copy-clobber-lr",
            None,
            xav_a64_dump("xfn_a64n36", vec![
                vec![sym("lbl"), "xfn_a64n36"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("add-i"), 17, 29, 8],
                vec![sym("str-x"), 0, 17, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "overwrites saved x29/x30"
        ],
        vec![
            "a64-neg-fp-copy-below-sp",
            None,
            xav_a64_dump("xfn_a64n37", vec![
                vec![sym("lbl"), "xfn_a64n37"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("sub-i"), 17, 29, 512],
                vec![sym("str-x"), 0, 17, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "write below stack pointer sp"
        ],
        vec![
            "a64-neg-tc-copy-private-store",
            None,
            xav_a64_dump("xfn_a64n38", vec![
                vec![sym("lbl"), "xfn_a64n38"],
                vec![sym("add-i"), 17, 28, 504],
                vec![sym("str-x"), 0, 17, 0],
                vec![sym("ret")]
            ]),
            "forbidden write to private TC slot [x28 + 504]"
        ],
        vec![
            "a64-neg-adr-str-rt-global",
            None,
            xav_a64_dump("xfn_a64n39", vec![
                vec![sym("lbl"), "xfn_a64n39"],
                vec![sym("adr-str-x"), 0, 17, "rt_sa_main_tc"],
                vec![sym("ret")]
            ]),
            "forbidden adr-str-x to non-global/counter label: rt_sa_main_tc"
        ]
    ]
}

/// Negative AArch64 MIR fixtures group 4: adversarial red-team hardening (C1-C4, H1-H3, M1-M4).
// local
fn xav_a64_neg_hardening_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-c1-stp-pre-x28",
            None,
            xav_a64_dump("xfn_a64c1a", vec![vec![sym("lbl"), "xfn_a64c1a"], vec![sym("stp-pre"), 0, 1, 28, 8], vec![sym("ret")]]),
            "forbidden stp-pre writeback on non-sp base x28"
        ],
        vec![
            "a64-neg-c1-ldp-post-x28",
            None,
            xav_a64_dump("xfn_a64c1b", vec![vec![sym("lbl"), "xfn_a64c1b"], vec![sym("ldp-post"), 0, 1, 28, 2], vec![sym("ret")]]),
            "forbidden ldp-post writeback on non-sp base x28"
        ],
        vec![
            "a64-neg-c2-launder-orr-x28",
            None,
            xav_a64_dump("xfn_a64c2a", vec![
                vec![sym("lbl"), "xfn_a64c2a"],
                vec![sym("orr-r"), 0, 31, 28],
                vec![sym("str-x"), 1, 0, 504],
                vec![sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        vec![
            "a64-neg-c2-launder-add-lsl-x28",
            None,
            xav_a64_dump("xfn_a64c2b", vec![
                vec![sym("lbl"), "xfn_a64c2b"],
                vec![sym("movz"), 1, 0, 0],
                vec![sym("add-r-lsl"), 0, 28, 1, 0],
                vec![sym("str-x"), 1, 0, 504],
                vec![sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        vec![
            "a64-neg-c2-launder-csel-x29",
            None,
            xav_a64_dump("xfn_a64c2c", vec![
                vec![sym("lbl"), "xfn_a64c2c"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("csel"), 0, 29, 1, "eq"],
                vec![sym("str-x"), 2, 0, 8],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        vec![
            "a64-neg-c2-launder-fmov-x28",
            None,
            xav_a64_dump("xfn_a64c2d", vec![
                vec![sym("lbl"), "xfn_a64c2d"],
                vec![sym("fmov-dx"), 0, 28],
                vec![sym("fmov-xd"), 1, 0],
                vec![sym("str-x"), 2, 1, 504],
                vec![sym("ret")]
            ]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD"
        ],
        vec![
            "a64-neg-c2-escape-x28-mem",
            None,
            xav_a64_dump("xfn_a64c2e", vec![vec![sym("lbl"), "xfn_a64c2e"], vec![sym("str-x"), 28, 0, 0], vec![sym("ret")]]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-c2-tc-base-reload",
            None,
            xav_a64_dump("xfn_a64c2f", vec![
                vec![sym("lbl"), "xfn_a64c2f"],
                vec![sym("ldr-x"), 0, 28, 0],
                vec![sym("str-x"), 1, 0, 504],
                vec![sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        vec![
            "a64-neg-c3-unframed-sp-alias",
            None,
            xav_a64_dump("xfn_a64c3", vec![
                vec![sym("lbl"), "xfn_a64c3"],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("stur-x"), 1, 0, -16],
                vec![sym("ret")]
            ]),
            "write below stack pointer sp"
        ],
        vec![
            "a64-neg-c4-onesided-ptr-merge",
            None,
            xav_a64_dump("xfn_a64c4", vec![
                vec![sym("lbl"), "xfn_a64c4"],
                vec![sym("cbz"), 1, ".Lc4_b"],
                vec![sym("movz"), 0, 0, 0],
                vec![sym("b"), ".Lc4_m"],
                vec![sym("lbl"), ".Lc4_b"],
                vec![sym("mov-rr"), 0, 28],
                vec![sym("lbl"), ".Lc4_m"],
                vec![sym("str-x"), 2, 0, 504],
                vec![sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        vec![
            "a64-neg-h1-sp-clobber-saved-fp",
            None,
            xav_a64_dump("xfn_a64h1a", vec![
                vec![sym("lbl"), "xfn_a64h1a"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("str-x"), 0, 31, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "overwrites saved x29/x30 or caller frame"
        ],
        vec![
            "a64-neg-h1-sp-clobber-cs-save",
            None,
            xav_a64_dump("xfn_a64h1b", vec![
                vec![sym("lbl"), "xfn_a64h1b"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stur-x"), 19, 29, -16],
                vec![sym("movz"), 19, 99, 0],
                vec![sym("str-x"), 0, 31, 0],
                vec![sym("ldur-x"), 19, 29, -16],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register"
        ],
        vec![
            "a64-neg-h2-unk-x2-store",
            None,
            xav_a64_dump("xfn_a64h2", vec![
                vec![sym("lbl"), "xfn_a64h2"],
                vec![sym("orr-r"), 2, 31, 28],
                vec![sym("str-x"), 0, 2, 0],
                vec![sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x2"
        ],
        vec![
            "a64-neg-h3-flag-sp-escape",
            None,
            xav_a64_dump("xfn_a64h3a", vec![
                vec![sym("lbl"), "xfn_a64h3a"],
                vec![sym("ldr-x"), 9, 28, 208],
                vec![sym("cbz"), 9, ".Lh3a"],
                vec![sym("ldr-x"), 29, 9, 8],
                vec![sym("mov-rr"), 31, 16],
                vec![sym("ret")],
                vec![sym("lbl"), ".Lh3a"],
                vec![sym("ret")]
            ]),
            "corrupted frame pointer x29"
        ],
        vec![
            "a64-neg-h3-fake-unwind-tail",
            None,
            xav_a64_dump("xfn_a64h3b", vec![
                vec![sym("lbl"), "xfn_a64h3b"],
                vec![sym("ldr-x"), 29, 9, 8],
                vec![sym("ldr-x"), 16, 9, 16],
                vec![sym("mov-rr"), 31, 16],
                vec![sym("ldr-x"), 16, 9, 24],
                vec![sym("br"), 16]
            ]),
            "catch unwind tail without verified non-null catch-top in x9"
        ],
        vec![
            "a64-neg-m1-unchecked-x27-bump",
            None,
            xav_a64_dump("xfn_a64m1", vec![vec![sym("lbl"), "xfn_a64m1"], vec![sym("add-i"), 27, 27, 16], vec![sym("ret")]]),
            "unchecked heap pointer bump on x27 without x26 limit proof"
        ],
        vec![
            "a64-neg-m3-paciasp",
            None,
            xav_a64_dump("xfn_a64m3a", vec![vec![sym("lbl"), "xfn_a64m3a"], vec![sym("paciasp")], vec![sym("ret")]]),
            "forbidden privileged/system instruction: paciasp"
        ],
        vec![
            "a64-neg-m3-autiasp",
            None,
            xav_a64_dump("xfn_a64m3b", vec![vec![sym("lbl"), "xfn_a64m3b"], vec![sym("autiasp")], vec![sym("ret")]]),
            "forbidden privileged/system instruction: autiasp"
        ],
        vec![
            "a64-neg-m3-bti",
            None,
            xav_a64_dump("xfn_a64m3c", vec![vec![sym("lbl"), "xfn_a64m3c"], vec![sym("bti")], vec![sym("ret")]]),
            "forbidden privileged/system instruction: bti"
        ],
        vec![
            "a64-neg-m3-retaa",
            None,
            xav_a64_dump("xfn_a64m3d", vec![vec![sym("lbl"), "xfn_a64m3d"], vec![sym("retaa")]]),
            "forbidden privileged/system instruction: retaa"
        ],
        vec![
            "a64-neg-m3-braa",
            None,
            xav_a64_dump("xfn_a64m3e", vec![vec![sym("lbl"), "xfn_a64m3e"], vec![sym("braa"), 0, 1]]),
            "forbidden privileged/system instruction: braa"
        ],
        vec![
            "a64-neg-m3-dc-zva",
            None,
            xav_a64_dump("xfn_a64m3f", vec![vec![sym("lbl"), "xfn_a64m3f"], vec![sym("dc-zva"), 0], vec![sym("ret")]]),
            "forbidden privileged/system instruction: dc-zva"
        ],
        vec![
            "a64-neg-m3-dc-civac",
            true,
            xav_a64_dump("xfn_a64m3g", vec![vec![sym("lbl"), "xfn_a64m3g"], vec![sym("dc-civac"), 0], vec![sym("ret")]]),
            "forbidden privileged/system instruction under --strict-unpriv: dc-civac"
        ],
        vec![
            "a64-neg-m3-mrs-cntvct",
            None,
            xav_a64_dump("xfn_a64m3h", vec![vec![sym("lbl"), "xfn_a64m3h"], vec![sym("mrs-cntvct"), 0], vec![sym("ret")]]),
            "forbidden privileged/system instruction: mrs-cntvct"
        ],
        vec![
            "a64-neg-m3-sys",
            None,
            xav_a64_dump("xfn_a64m3i", vec![vec![sym("lbl"), "xfn_a64m3i"], vec![sym("sys"), 0, 0, 0, 0], vec![sym("ret")]]),
            "forbidden privileged/system instruction: sys"
        ],
        vec![
            "a64-neg-m4-and-bm-sp",
            None,
            xav_a64_dump("xfn_a64m4", vec![vec![sym("lbl"), "xfn_a64m4"], vec![sym("and-bm"), 31, 0, 0, 3], vec![sym("ret")]]),
            "invalid logical bitmask operand (rd=31 writes sp)"
        ],
        vec![
            "a64-neg-tc-wide-stp-spill",
            None,
            xav_a64_dump("xfn_a64tw", vec![vec![sym("lbl"), "xfn_a64tw"], vec![sym("stp-q-off"), 0, 1, 28, 16], vec![sym("ret")]]),
            "forbidden write to private TC slot [x28 + 256]"
        ],
        vec![
            "a64-neg-clo-self-clobber-and",
            None,
            xav_a64_dump("xfn_a64csc", vec![
                vec![sym("lbl"), "xfn_a64csc"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("and-bm"), 0, 0, 0, 2],
                vec![sym("cmp-i"), 0, 4],
                vec![sym("bcond"), "ne", ".Lbad"],
                vec![sym("ldur-x"), 16, 0, 4],
                vec![sym("blr"), 16],
                vec![sym("lbl"), ".Lbad"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unvalidated indirect call blr x16"
        ]
    ]
}

/// Negative AArch64 MIR fixtures group 5: Round-2 adversarial fixes (A-1..A-3, B-H1, B-H2).
// local
fn xav_a64_neg_round2_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-a1-crec-merge-launder",
            None,
            xav_a64_dump("xfn_a64a1", vec![
                vec![sym("lbl"), "xfn_a64a1"],
                vec![sym("cbz"), 1, ".La1_b"],
                vec![sym("movz"), 17, 8704, 0],
                vec![sym("add-r"), 2, 28, 17],
                vec![sym("b"), ".La1_m"],
                vec![sym("lbl"), ".La1_b"],
                vec![sym("movz"), 2, 0, 0],
                vec![sym("lbl"), ".La1_m"],
                vec![sym("str-x"), 0, 2, 0],
                vec![sym("ret")]
            ]),
            "unverified catch record field store at [x28 + 8704]"
        ],
        vec![
            "a64-neg-a2-adr-str-escape-x28",
            None,
            xav_a64_dump("xfn_a64a2", vec![vec![sym("lbl"), "xfn_a64a2"], vec![sym("adr-str-x"), 28, 17, "xglb_leak"], vec![sym("ret")]]),
            "forbidden adr-str-x escaping TC/frame/stack pointer"
        ],
        vec![
            "a64-neg-a3-casal-clobber-x28",
            None,
            xav_a64_dump("xfn_a64a3a", vec![vec![sym("lbl"), "xfn_a64a3a"], vec![sym("casal-x"), 28, 0, 1], vec![sym("ret")]]),
            "forbidden modification of TC register x28"
        ],
        vec![
            "a64-neg-a3-casal-clobber-x19",
            None,
            xav_a64_dump("xfn_a64a3c", vec![vec![sym("lbl"), "xfn_a64a3c"], vec![sym("casal-x"), 19, 0, 1], vec![sym("ret")]]),
            "unrestored callee-saved register"
        ],
        vec![
            "a64-neg-a3-casal-escape-x28",
            None,
            xav_a64_dump("xfn_a64a3b", vec![vec![sym("lbl"), "xfn_a64a3b"], vec![sym("casal-x"), 0, 28, 1], vec![sym("ret")]]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-bh1-stale-hp-pre",
            None,
            xav_a64_dump("xfn_a64bh1", vec![
                vec![sym("lbl"), "xfn_a64bh1"],
                vec![sym("add-i"), 16, 27, 2048],
                vec![sym("cmp-r"), 16, 26],
                vec![sym("bcond"), "hi", ".Lbh1_s"],
                vec![sym("add-i"), 27, 27, 2048],
                vec![sym("cmp-r"), 16, 26],
                vec![sym("bcond"), "hi", ".Lbh1_s"],
                vec![sym("add-i"), 27, 27, 2048],
                vec![sym("ret")],
                vec![sym("lbl"), ".Lbh1_s"],
                vec![sym("ret")]
            ]),
            "unchecked heap pointer bump on x27 without x26 limit proof"
        ],
        vec![
            "a64-neg-bh2-clobber-saved-x9",
            None,
            xav_a64_dump("xfn_a64bh2", vec![
                vec![sym("lbl"), "xfn_a64bh2"],
                vec![sym("ldr-x"), 9, 28, 208],
                vec![sym("cbz"), 9, ".Lbh2_z"],
                vec![sym("stp-pre"), 9, 30, 31, -2],
                vec![sym("str-x"), 0, 31, 0],
                vec![sym("ldp-post"), 9, 30, 31, 2],
                vec![sym("ldr-x"), 29, 9, 8],
                vec![sym("ldr-x"), 16, 9, 16],
                vec![sym("mov-rr"), 31, 16],
                vec![sym("ldr-x"), 16, 9, 24],
                vec![sym("br"), 16],
                vec![sym("lbl"), ".Lbh2_z"],
                vec![sym("ret")]
            ]),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ]
    ]
}

/// Negative AArch64 MIR fixtures group 6 (B4 red-team, part 1): the B4-1 ldp-post x29/x30 reload and B4-3 catch
/// record head fixes, then LSE/exclusive/indexed stores, TC span edges, sp arithmetic and frame pairing shapes.
// local
fn xav_a64_neg_b4_cases_a() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-b4-ldp-post-x30",
            None,
            xav_a64_dump("xfn_b4n1", vec![
                vec![sym("lbl"), "xfn_b4n1"],
                vec![sym("stp-pre"), 0, 1, 31, -2],
                vec![sym("ldp-post"), 1, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ],
        vec![
            "a64-neg-b4-ldp-post-x29",
            None,
            xav_a64_dump("xfn_b4n2", vec![
                vec![sym("lbl"), "xfn_b4n2"],
                vec![sym("stp-pre"), 0, 1, 31, -2],
                vec![sym("ldp-post"), 29, 2, 31, 2],
                vec![sym("ret")]
            ]),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ],
        vec![
            "a64-neg-b4-ldp-post-9-30-unverified",
            None,
            xav_a64_dump("xfn_b4n3", vec![
                vec![sym("lbl"), "xfn_b4n3"],
                vec![sym("stp-pre"), 9, 0, 31, -2],
                vec![sym("ldp-post"), 9, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "ldp-post reloads x29/x30 from an unverified stack slot"
        ],
        vec![
            "a64-neg-b4-fps-unframed-clobber-lr",
            true,
            xav_a64_dump("xfn_b4r1", vec![
                vec![sym("lbl"), "xfn_b4r1"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("str-x"), 0, 31, 8],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "store overwrites saved x29/x30 or caller frame"
        ],
        vec![
            "a64-neg-b4-forge-initial-frame-handler",
            true,
            xav_a64_dump("xfn_b4r2", vec![
                vec![sym("lbl"), "xfn_b4r2"],
                vec![sym("add-i12"), 1, 28, 2],
                vec![sym("add-i"), 1, 1, 512],
                vec![sym("str-x"), 0, 1, 24],
                vec![sym("str-x"), 1, 28, 208],
                vec![sym("ldr-x"), 9, 28, 208],
                vec![sym("cbz"), 9, ".Lb4r2"],
                vec![sym("ldr-x"), 29, 9, 8],
                vec![sym("ldr-x"), 16, 9, 16],
                vec![sym("mov-rr"), 31, 16],
                vec![sym("ldr-x"), 16, 9, 24],
                vec![sym("br"), 16],
                vec![sym("lbl"), ".Lb4r2"],
                vec![sym("ret")]
            ]),
            "unverified catch record field store at [x28 + 8728]"
        ],
        vec![
            "a64-neg-b4-catch-top-integer",
            true,
            xav_a64_dump("xfn_b4r3", vec![
                vec![sym("lbl"), "xfn_b4r3"],
                vec![sym("movz"), 0, 4660, 0],
                vec![sym("str-x"), 0, 28, 208],
                vec![sym("ret")]
            ]),
            "catch top [x28 + 208] set to an unverified catch record"
        ],
        vec![
            "a64-neg-b4-catch-top-str-w-212",
            true,
            xav_a64_dump("xfn_b4r6", vec![
                vec![sym("lbl"), "xfn_b4r6"],
                vec![sym("movz"), 0, 4660, 0],
                vec![sym("str-w"), 0, 28, 212],
                vec![sym("ret")]
            ]),
            "forbidden write to private TC slot [x28 + 212]"
        ],
        vec![
            "a64-neg-b4-catch-top-str-b-209",
            true,
            xav_a64_dump("xfn_b4r7", vec![
                vec![sym("lbl"), "xfn_b4r7"],
                vec![sym("movz"), 0, 52, 0],
                vec![sym("str-b"), 0, 28, 209],
                vec![sym("ret")]
            ]),
            "forbidden write to private TC slot [x28 + 209]"
        ],
        vec![
            "a64-neg-b4-catch-top-stur-204",
            true,
            xav_a64_dump("xfn_b4r8", vec![
                vec![sym("lbl"), "xfn_b4r8"],
                vec![sym("movz"), 0, 52, 0],
                vec![sym("stur-x"), 0, 28, 204],
                vec![sym("ret")]
            ]),
            "forbidden write to private TC slot [x28 + 204]"
        ],
        vec![
            "a64-neg-b4-crec-handler-integer",
            true,
            xav_a64_dump("xfn_b4r4", vec![
                vec![sym("lbl"), "xfn_b4r4"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("ldr-x"), 9, 28, 208],
                vec![sym("add-i"), 10, 9, 32],
                vec![sym("movz"), 12, 63392, 0],
                vec![sym("add-r"), 11, 28, 12],
                vec![sym("cmp-r"), 10, 11],
                vec![sym("bcond"), "cs", ".Lb4r4"],
                vec![sym("movz"), 0, 4660, 0],
                vec![sym("str-x"), 9, 10, 0],
                vec![sym("str-x"), 29, 10, 8],
                vec![sym("mov-rr"), 12, 31],
                vec![sym("str-x"), 12, 10, 16],
                vec![sym("str-x"), 0, 10, 24],
                vec![sym("str-x"), 10, 28, 208],
                vec![sym("lbl"), ".Lb4r4"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "catch record field store outside the verified catch-enter sequence"
        ],
        vec![
            "a64-neg-b4-stp-head-wrong-field",
            true,
            xav_a64_dump("xfn_b4r5", vec![
                vec![sym("lbl"), "xfn_b4r5"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("add-i12"), 2, 28, 2],
                vec![sym("add-i"), 2, 2, 528],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unverified catch record field store at [x28 + 8720]"
        ],
        vec![
            "a64-neg-b4-crec-stp-head-plain",
            true,
            xav_a64_dump("xfn_b4n4", vec![
                vec![sym("lbl"), "xfn_b4n4"],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("add-i"), 2, 1, 32],
                vec![sym("movz"), 12, 63392, 0],
                vec![sym("add-r"), 11, 28, 12],
                vec![sym("cmp-r"), 2, 11],
                vec![sym("bcond"), "cs", ".Lf"],
                vec![sym("movz"), 0, 5, 0],
                vec![sym("stp-off"), 0, 29, 2, 0],
                vec![sym("lbl"), ".Lf"],
                vec![sym("ret")]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-b4-crec-stp-head-not-fp",
            true,
            xav_a64_dump("xfn_b4n5", vec![
                vec![sym("lbl"), "xfn_b4n5"],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("add-i"), 2, 1, 32],
                vec![sym("movz"), 12, 63392, 0],
                vec![sym("add-r"), 11, 28, 12],
                vec![sym("cmp-r"), 2, 11],
                vec![sym("bcond"), "cs", ".Lf"],
                vec![sym("stp-off"), 1, 29, 2, 1],
                vec![sym("lbl"), ".Lf"],
                vec![sym("ret")]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-b4-stlxr-x28",
            None,
            xav_a64_dump("xfn_b4n6", vec![vec![sym("lbl"), "xfn_b4n6"], vec![sym("stlxr-x"), 1, 0, 28], vec![sym("ret")]]),
            "forbidden indexed/atomic store through frame/stack/TC base x28"
        ],
        vec![
            "a64-neg-b4-ldaddal-sp",
            None,
            xav_a64_dump("xfn_b4n7", vec![vec![sym("lbl"), "xfn_b4n7"], vec![sym("ldaddal-x"), 0, 1, 31], vec![sym("ret")]]),
            "forbidden indexed/atomic store through frame/stack/TC base x31"
        ],
        vec![
            "a64-neg-b4-swpal-x29",
            None,
            xav_a64_dump("xfn_b4n8", vec![
                vec![sym("lbl"), "xfn_b4n8"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("swpal-x"), 0, 1, 29],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden indexed/atomic store through frame/stack/TC base x29"
        ],
        vec![
            "a64-neg-b4-str-rx-sp",
            None,
            xav_a64_dump("xfn_b4n9", vec![vec![sym("lbl"), "xfn_b4n9"], vec![sym("str-rx"), 0, 31, 1, 0], vec![sym("ret")]]),
            "forbidden indexed/atomic store through frame/stack/TC base x31"
        ],
        vec![
            "a64-neg-b4-stur-neg-tc",
            None,
            xav_a64_dump("xfn_b4n10", vec![vec![sym("lbl"), "xfn_b4n10"], vec![sym("stur-x"), 0, 28, -8], vec![sym("ret")]]),
            "forbidden write to private TC slot [x28 + -8]"
        ],
        vec![
            "a64-neg-b4-tc-pair-span",
            None,
            xav_a64_dump("xfn_b4n11", vec![vec![sym("lbl"), "xfn_b4n11"], vec![sym("stp-off"), 0, 1, 28, 32], vec![sym("ret")]]),
            "forbidden write to private TC slot [x28 + 256]"
        ],
        vec![
            "a64-neg-b4-sp-add-ext-dyn",
            None,
            xav_a64_dump("xfn_b4n12", vec![vec![sym("lbl"), "xfn_b4n12"], vec![sym("add-ext"), 31, 31, 0], vec![sym("ret")]]),
            "unknown dynamic sp adjustment"
        ],
        vec![
            "a64-neg-b4-sp-mov-rr",
            None,
            xav_a64_dump("xfn_b4n13", vec![vec![sym("lbl"), "xfn_b4n13"], vec![sym("mov-rr"), 31, 0], vec![sym("ret")]]),
            "untracked modification of sp"
        ],
        vec![
            "a64-neg-b4-sp-from-gpr",
            None,
            xav_a64_dump("xfn_b4n14", vec![vec![sym("lbl"), "xfn_b4n14"], vec![sym("add-i"), 31, 0, 16], vec![sym("ret")]]),
            "sp set from non-sp base register"
        ],
        vec![
            "a64-neg-b4-sp-unaligned-sub12",
            None,
            xav_a64_dump("xfn_b4n15", vec![vec![sym("lbl"), "xfn_b4n15"], vec![sym("sub-i"), 31, 31, 24], vec![sym("ret")]]),
            "unaligned stack pointer sp (-24)"
        ],
        vec![
            "a64-neg-b4-sp-raise-unframed",
            None,
            xav_a64_dump("xfn_b4n16", vec![vec![sym("lbl"), "xfn_b4n16"], vec![sym("add-i"), 31, 31, 16], vec![sym("ret")]]),
            "stack pointer sp raised above frame base"
        ],
        vec![
            "a64-neg-b4-stp-pre-positive",
            None,
            xav_a64_dump("xfn_b4n17", vec![vec![sym("lbl"), "xfn_b4n17"], vec![sym("stp-pre"), 0, 1, 31, 2], vec![sym("ret")]]),
            "unbalanced or out-of-frame stp-pre on sp"
        ],
        vec![
            "a64-neg-b4-ldp-post-above-entry",
            None,
            xav_a64_dump("xfn_b4n18", vec![vec![sym("lbl"), "xfn_b4n18"], vec![sym("ldp-post"), 0, 1, 31, 2], vec![sym("ret")]]),
            "unbalanced ldp-post on sp"
        ],
        vec![
            "a64-neg-b4-x30-adr",
            None,
            xav_a64_dump("xfn_b4n19", vec![
                vec![sym("lbl"), "xfn_b4n19"],
                vec![sym("adr-lbl"), 30, ".Lx"],
                vec![sym("lbl"), ".Lx"],
                vec![sym("ret")]
            ]),
            "corrupted link register x30"
        ],
        vec![
            "a64-neg-b4-x29-ldp-off",
            None,
            xav_a64_dump("xfn_b4n20", vec![
                vec![sym("lbl"), "xfn_b4n20"],
                vec![sym("stp-pre"), 0, 1, 31, -2],
                vec![sym("ldp-off"), 29, 0, 31, 0],
                vec![sym("ldp-post"), 2, 3, 31, 2],
                vec![sym("ret")]
            ]),
            "corrupted frame pointer x29"
        ],
        vec![
            "a64-neg-b4-x25-ldp-post",
            None,
            xav_a64_dump("xfn_b4n21", vec![
                vec![sym("lbl"), "xfn_b4n21"],
                vec![sym("stp-pre"), 0, 1, 31, -2],
                vec![sym("ldp-post"), 25, 0, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register"
        ],
        vec![
            "a64-neg-b4-cs-wrong-slot",
            None,
            xav_a64_dump("xfn_b4n22", vec![
                vec![sym("lbl"), "xfn_b4n22"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stur-x"), 19, 29, -16],
                vec![sym("stur-x"), 0, 29, -8],
                vec![sym("movz"), 19, 1, 0],
                vec![sym("ldur-x"), 19, 29, -8],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register"
        ],
        vec![
            "a64-neg-b4-blr-frameless",
            None,
            xav_a64_dump("xfn_b4n23", vec![
                vec![sym("lbl"), "xfn_b4n23"],
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", ".Lx"],
                vec![sym("mov-rr"), 9, 0],
                vec![sym("ldur-x"), 16, 0, 4],
                vec![sym("blr"), 16],
                vec![sym("lbl"), ".Lx"],
                vec![sym("ret")]
            ]),
            "call clobbers unsaved link register x30"
        ],
        vec![
            "a64-neg-b4-x18-ldp-off",
            None,
            xav_a64_dump("xfn_b4n24", vec![
                vec![sym("lbl"), "xfn_b4n24"],
                vec![sym("stp-pre"), 0, 1, 31, -2],
                vec![sym("ldp-off"), 18, 0, 31, 0],
                vec![sym("ldp-post"), 2, 3, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden write to platform register x18"
        ]
    ]
}

/// Negative AArch64 MIR fixtures group 7 (B4 red-team, part 2): reserved registers, provenance laundering into FP and
/// global stores, call/branch policy, operand shapes, and the B4-2 and-bm0 jump-table bound fix with table edges.
// local
fn xav_a64_neg_b4_cases_b() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-b4-x28-ldaddal-rt",
            None,
            xav_a64_dump("xfn_b4n25", vec![vec![sym("lbl"), "xfn_b4n25"], vec![sym("ldaddal-x"), 0, 28, 1], vec![sym("ret")]]),
            "forbidden modification of TC register x28"
        ],
        vec![
            "a64-neg-b4-x26-csel",
            None,
            xav_a64_dump("xfn_b4n26", vec![vec![sym("lbl"), "xfn_b4n26"], vec![sym("csel"), 26, 0, 1, "eq"], vec![sym("ret")]]),
            "forbidden modification of heap-limit register x26"
        ],
        vec![
            "a64-neg-b4-x27-bump-12",
            None,
            xav_a64_dump("xfn_b4n27", vec![
                vec![sym("lbl"), "xfn_b4n27"],
                vec![sym("movz"), 1, 12, 0],
                vec![sym("add-r"), 27, 27, 1],
                vec![sym("ret")]
            ]),
            "unchecked heap pointer bump on x27 without x26 limit proof"
        ],
        vec![
            "a64-neg-b4-x27-ld-wrong-tc",
            None,
            xav_a64_dump("xfn_b4n28", vec![vec![sym("lbl"), "xfn_b4n28"], vec![sym("ldr-x"), 27, 28, 8], vec![sym("ret")]]),
            "corrupted heap pointer x27"
        ],
        vec![
            "a64-neg-b4-adr-str-code",
            None,
            xav_a64_dump("xfn_b4n29", vec![vec![sym("lbl"), "xfn_b4n29"], vec![sym("adr-str-x"), 0, 17, "xfn_b4n29"], vec![sym("ret")]]),
            "forbidden adr-str-x to non-global/counter label: xfn_b4n"
        ],
        vec![
            "a64-neg-b4-tc-add-r-unk",
            None,
            xav_a64_dump("xfn_b4n30", vec![
                vec![sym("lbl"), "xfn_b4n30"],
                vec![sym("add-r"), 0, 28, 1],
                vec![sym("str-x"), 2, 0, 504],
                vec![sym("ret")]
            ]),
            "store through unknown-offset frame/TC pointer x0"
        ],
        vec![
            "a64-neg-b4-fmov-sx-x28",
            None,
            xav_a64_dump("xfn_b4n31", vec![vec![sym("lbl"), "xfn_b4n31"], vec![sym("fmov-sx"), 0, 28], vec![sym("ret")]]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        vec![
            "a64-neg-b4-scvtf-x29",
            None,
            xav_a64_dump("xfn_b4n32", vec![
                vec![sym("lbl"), "xfn_b4n32"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("scvtf-dx"), 0, 29],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        vec![
            "a64-neg-b4-vdup-x28",
            None,
            xav_a64_dump("xfn_b4n33", vec![vec![sym("lbl"), "xfn_b4n33"], vec![sym("v-dup-gpr"), sym("d2"), 0, 28], vec![sym("ret")]]),
            "forbidden move of TC/frame/stack pointer into FP/SIMD register"
        ],
        vec![
            "a64-neg-b4-bl-data",
            None,
            xav_a64_dump("xfn_b4n34", vec![
                vec![sym("lbl"), "xfn_b4n34"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("bl"), "xstr_1"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "forbidden transfer to data/closure label: xstr_1"
        ],
        vec![
            "a64-neg-b4-b-rt-gc",
            None,
            xav_a64_dump("xfn_b4n35", vec![vec![sym("lbl"), "xfn_b4n35"], vec![sym("b"), "rt_gc_run"]]),
            "non-user-callable runtime routine: rt_gc_run"
        ],
        vec![
            "a64-neg-b4-tail-framed",
            None,
            xav_a64_dump("xfn_b4n36", vec![
                vec![sym("lbl"), "xfn_b4n36"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("b"), "xfn:other"]
            ]),
            "tail branch to xfn:other with unbalanced x29/x30 frame still active"
        ],
        vec![
            "a64-neg-b4-nested-frame",
            None,
            xav_a64_dump("xfn_b4n37", vec![
                vec![sym("lbl"), "xfn_b4n37"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("ret")]
            ]),
            "nested stp-pre x29/x30 while frame is active"
        ],
        vec![
            "a64-neg-b4-cond-fall-off",
            None,
            xav_a64_dump("xfn_b4n38", vec![
                vec![sym("lbl"), "xfn_b4n38"],
                vec![sym("cbz"), 0, ".Lx"],
                vec![sym("lbl"), ".Lx"],
                vec![sym("cbz"), 1, ".Lx"]
            ]),
            "conditional branch falls off end of function"
        ],
        vec![
            "a64-neg-b4-unknown-op",
            None,
            xav_a64_dump("xfn_b4n39", vec![vec![sym("lbl"), "xfn_b4n39"], vec![sym("frobnicate"), 1, 2], vec![sym("ret")]]),
            "unknown or disallowed AArch64 opcode: frobnicate"
        ],
        vec![
            "a64-neg-b4-ldp-post-same-reg",
            None,
            xav_a64_dump("xfn_b4n40", vec![
                vec![sym("lbl"), "xfn_b4n40"],
                vec![sym("stp-pre"), 0, 1, 31, -2],
                vec![sym("ldp-post"), 0, 0, 31, 2],
                vec![sym("ret")]
            ]),
            "invalid ldp-post operand"
        ],
        vec![
            "a64-neg-b4-stlxr-status-alias",
            None,
            xav_a64_dump("xfn_b4n41", vec![vec![sym("lbl"), "xfn_b4n41"], vec![sym("stlxr-x"), 1, 1, 0], vec![sym("ret")]]),
            "invalid stlxr operand"
        ],
        vec![
            "a64-neg-b4-orr-bm0-sp",
            None,
            xav_a64_dump("xfn_b4n42", vec![vec![sym("lbl"), "xfn_b4n42"], vec![sym("orr-bm0"), 31, 0, 0, 3], vec![sym("ret")]]),
            "invalid logical bitmask operand (rd=31 writes sp)"
        ],
        vec![
            "a64-neg-b4-cbz-xzr",
            None,
            xav_a64_dump("xfn_b4n43", vec![
                vec![sym("lbl"), "xfn_b4n43"],
                vec![sym("cbz"), 31, ".Lx"],
                vec![sym("lbl"), ".Lx"],
                vec![sym("ret")]
            ]),
            "invalid cbz/cbnz operand"
        ],
        vec![
            "a64-neg-b4-no-entry-label",
            None,
            xav_a64_dump("xfn_b4n44", vec![vec![sym("lbl"), "xfn_other"], vec![sym("ret")]]),
            "AArch64 function must start with (lbl"
        ],
        vec![
            "a64-neg-b4-add-ext-sp-unaligned",
            None,
            xav_a64_dump("xfn_b4n45", vec![
                vec![sym("lbl"), "xfn_b4n45"],
                vec![sym("movz"), 1, 24, 0],
                vec![sym("sub-ext"), 31, 31, 1],
                vec![sym("ret")]
            ]),
            "unaligned or out-of-range sp ext adjustment"
        ],
        vec![
            "a64-neg-b4-stp-pre-out-of-frame",
            None,
            xav_a64_dump("xfn_b4n46", vec![
                vec![sym("lbl"), "xfn_b4n46"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("stp-pre"), 0, 1, 31, 0],
                vec![sym("ret")]
            ]),
            "unbalanced or out-of-frame stp-pre on sp"
        ],
        vec![
            "a64-neg-b4-tc-ffi-slot-strict",
            true,
            xav_a64_dump("xfn_b4n47", vec![
                vec![sym("lbl"), "xfn_b4n47"],
                vec![sym("add-i12"), 17, 28, 17],
                vec![sym("str-x"), 0, 17, 384],
                vec![sym("ret")]
            ]),
            "forbidden write to private TC slot [x28 + 70016]"
        ],
        vec![
            "a64-neg-b4-x27-ld-ffi-strict",
            true,
            xav_a64_dump("xfn_b4n48", vec![
                vec![sym("lbl"), "xfn_b4n48"],
                vec![sym("add-i12"), 17, 28, 17],
                vec![sym("ldr-x"), 27, 17, 384],
                vec![sym("ret")]
            ]),
            "corrupted heap pointer x27"
        ],
        vec![
            "a64-neg-b4-jtbl-and-bm0",
            None,
            xav_a64_jtbl_dump("xfn_b4j1", vec![
                vec![sym("lbl"), "xfn_b4j1"],
                vec![sym("and-bm0"), 1, 0, 0, 1],
                vec![sym("adr-lbl"), 16, "xjtbl_b4j1"],
                vec![sym("ldr-rx"), 16, 16, 1, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_b4j1"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("ret")],
                vec![sym("lbl"), "xjtd_b4j1"],
                vec![sym("movz"), 0, 15, 0],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_b4j1", "xjta_b4j1", "xjtd_b4j1", "xjtd_b4j1", "xjtd_b4j1"]]),
            "index x1 not proven in [0, 4)"
        ],
        vec![
            "a64-neg-b4-jtbl-hi-span",
            None,
            xav_a64_jtbl_dump("xfn_b4j2", vec![
                vec![sym("lbl"), "xfn_b4j2"],
                vec![sym("cmp-i"), 0, 3],
                vec![sym("bcond"), "hi", "xjtd_b4j2"],
                vec![sym("adr-lbl"), 16, "xjtbl_b4j2"],
                vec![sym("ldr-rx"), 16, 16, 0, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_b4j2"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("ret")],
                vec![sym("lbl"), "xjtd_b4j2"],
                vec![sym("movz"), 0, 15, 0],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_b4j2", "xjta_b4j2", "xjtd_b4j2", "xjtd_b4j2"]]),
            "bound 4 exceeds table span 3"
        ],
        vec![
            "a64-neg-b4-jtbl-idx-is-base",
            None,
            xav_a64_jtbl_dump("xfn_b4j3", vec![
                vec![sym("lbl"), "xfn_b4j3"],
                vec![sym("and-bm"), 16, 0, 0, 1],
                vec![sym("adr-lbl"), 16, "xjtbl_b4j3"],
                vec![sym("ldr-rx"), 16, 16, 16, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_b4j3"],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3"]]),
            "unvalidated indirect branch br x16"
        ],
        vec![
            "a64-neg-b4-jtbl-unscaled",
            None,
            xav_a64_jtbl_dump("xfn_b4j4", vec![
                vec![sym("lbl"), "xfn_b4j4"],
                vec![sym("and-bm"), 1, 0, 0, 1],
                vec![sym("adr-lbl"), 16, "xjtbl_b4j4"],
                vec![sym("ldr-rx"), 16, 16, 1, 0],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_b4j4"],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4"]]),
            "unvalidated indirect branch br x16"
        ],
        vec![
            "a64-neg-b4-jtbl-nonlocal-slot",
            None,
            xav_a64_jtbl_dump("xfn_b4j5", vec![
                vec![sym("lbl"), "xfn_b4j5"],
                vec![sym("and-bm"), 1, 0, 0, 0],
                vec![sym("adr-lbl"), 16, "xjtbl_b4j5"],
                vec![sym("ldr-rx"), 16, 16, 1, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_b4j5"],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_b4j5", "xjta_b4j5", "xfn_other"]]),
            "target xfn_other is not a local label"
        ],
        vec![
            "a64-neg-b4-jtbl-cbz-other-reg",
            None,
            xav_a64_jtbl_dump("xfn_b4j6", vec![
                vec![sym("lbl"), "xfn_b4j6"],
                vec![sym("cbz"), 1, ".Lb4j6"],
                vec![sym("ret")],
                vec![sym("lbl"), ".Lb4j6"],
                vec![sym("adr-lbl"), 16, "xjtbl_b4j6"],
                vec![sym("ldr-rx"), 16, 16, 0, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_b4j6"],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_b4j6", "xjta_b4j6"]]),
            "index x0 not proven in [0, 1)"
        ]
    ]
}

/// B4 positive fixtures: the real h.catch.enter record head written as one {previous top, x29} pair (rejected as a
/// pointer escape before B4-3; it returns nil, as a TC address left in x0 is a refused result) and the verified
/// catch-top spill `stp-pre 9 30` / `ldp-post 9 30` around a call.
// local
fn xav_a64_b4_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-b4-catch-enter-pair",
            true,
            xav_a64_dump("xfn_b4p1", vec![
                vec![sym("lbl"), "xfn_b4p1"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("cbz"), 1, ".Lb4p1i"],
                vec![sym("add-i"), 2, 1, 32],
                vec![sym("add-i12"), 0, 28, 15],
                vec![sym("add-i"), 0, 0, 1952],
                vec![sym("cmp-r"), 2, 0],
                vec![sym("bcond"), "cs", ".Lb4p1f"],
                vec![sym("b"), ".Lb4p1g"],
                vec![sym("lbl"), ".Lb4p1i"],
                vec![sym("add-i12"), 2, 28, 2],
                vec![sym("add-i"), 2, 2, 512],
                vec![sym("lbl"), ".Lb4p1g"],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 2, 16],
                vec![sym("adr-lbl"), 0, ".Lb4p1h"],
                vec![sym("str-x"), 0, 2, 24],
                vec![sym("str-x"), 2, 28, 208],
                vec![sym("ldr-x"), 16, 28, 208],
                vec![sym("ldr-x"), 16, 16, 0],
                vec![sym("str-x"), 16, 28, 208],
                vec![sym("lbl"), ".Lb4p1h"],
                vec![sym("lbl"), ".Lb4p1f"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-b4-catch-top-spill",
            true,
            xav_a64_dump("xfn_b4p2", vec![
                vec![sym("lbl"), "xfn_b4p2"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("ldr-x"), 9, 28, 208],
                vec![sym("cbz"), 9, "rt_unwind_return"],
                vec![sym("stp-pre"), 9, 30, 31, -2],
                vec![sym("bl"), "rt_b_cons"],
                vec![sym("ldp-post"), 9, 30, 31, 2],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ]
    ]
}

/// Build a framed function that runs `pre`, tag-4 guards x0, copies it into x9 and calls its code word with `blr`
/// (the W6 closure-provenance fixtures vary only how x0 is produced).
// local
fn xav_a64_w6_clo_call(fname: String, pre: Vec<Val>) -> Vec<Val> {
    xav_a64_dump(fname, append(
        vec![
            vec![sym("lbl"), fname],
            vec![sym("stp-pre"), 29, 30, 31, -2],
            vec![sym("mov-rr"), 29, 31],
            vec![sym("sub-i"), 31, 31, 32]
        ],
        append(
            pre,
            vec![
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", ".Lx"],
                vec![sym("ldur-x"), 17, 0, 12],
                vec![sym("cmp-i"), 17, 1],
                vec![sym("bcond"), "ne", ".Lx"],
                vec![sym("mov-rr"), 9, 0],
                vec![sym("ldur-x"), 16, 0, 4],
                vec![sym("blr"), 16],
                vec![sym("lbl"), ".Lx"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]
        )
    ))
}

/// Build a frameless function that runs `pre`, then tail-calls rt_tail_guard (guard code 1 in x11).
// local
fn xav_a64_w6_tail_guard(fname: String, pre: Vec<Val>) -> Vec<Val> {
    xav_a64_dump2(fname, append(
        vec![vec![sym("lbl"), fname]],
        append(pre, vec![vec![sym("movz"), 11, 1, 0], vec![sym("b"), "rt_tail_guard"]])
    ))
}

/// Negative W6 fixtures (A7 closure provenance, part 1): forged values reaching the tag-4 guard through constants,
/// label addresses, ALU results, merges, FP moves, own stack slots, thread-context words and static data loads.
// local
fn xav_a64_neg_w6_a7_cases_a() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-w6-a7-data-label-blr",
            true,
            xav_a64_dump("xfn_t", vec![
                vec![sym("lbl"), "xfn_t"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_7", 4],
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", ".Lx"],
                vec![sym("ldur-x"), 16, 0, 4],
                vec![sym("blr"), 16],
                vec![sym("lbl"), ".Lx"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-movz-movk-blr",
            true,
            xav_a64_w6_clo_call("xfn_w6a2", vec![vec![sym("movz"), 0, 4, 0], vec![sym("movk"), 0, 4096, 1]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-data-label-br",
            true,
            xav_a64_dump("xfn_w6a3", vec![
                vec![sym("lbl"), "xfn_w6a3"],
                vec![sym("adr-lbl-add"), 0, "xstr_7", 4],
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", ".Lx"],
                vec![sym("mov-rr"), 9, 0],
                vec![sym("ldur-x"), 16, 0, 4],
                vec![sym("br"), 16],
                vec![sym("lbl"), ".Lx"],
                vec![sym("ret")]
            ]),
            "unvalidated indirect branch br x16"
        ],
        vec![
            "a64-neg-w6-a7-movz-movk-br",
            true,
            xav_a64_dump("xfn_w6a4", vec![
                vec![sym("lbl"), "xfn_w6a4"],
                vec![sym("movz"), 0, 4, 0],
                vec![sym("movk"), 0, 4096, 1],
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", ".Lx"],
                vec![sym("mov-rr"), 9, 0],
                vec![sym("ldur-x"), 16, 0, 4],
                vec![sym("br"), 16],
                vec![sym("lbl"), ".Lx"],
                vec![sym("ret")]
            ]),
            "unvalidated indirect branch br x16"
        ],
        vec![
            "a64-neg-w6-a7-alu-param",
            true,
            xav_a64_w6_clo_call("xfn_w6a5", vec![vec![sym("add-i"), 0, 0, 4]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-local-label",
            None,
            xav_a64_w6_clo_call("xfn_w6a6", vec![vec![sym("adr-lbl-add"), 0, ".Lx", 4]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-fn-entry",
            true,
            xav_a64_w6_clo_call("xfn_w6a7", vec![vec![sym("adr-lbl-add"), 0, "xfn_w6a7", 4]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-stack-launder",
            true,
            xav_a64_w6_clo_call("xfn_w6a8", vec![
                vec![sym("movz"), 0, 4, 0],
                vec![sym("movk"), 0, 4096, 1],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldur-x"), 0, 29, -16]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-stack-uninit",
            true,
            xav_a64_w6_clo_call("xfn_w6a9", vec![vec![sym("ldur-x"), 0, 29, -16]]),
            "read of unwritten stack bytes"
        ],
        vec![
            "a64-neg-w6-a7-stack-partial",
            true,
            xav_a64_w6_clo_call("xfn_w6a10", vec![
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("stur-w"), 1, 29, -12],
                vec![sym("ldur-x"), 0, 29, -16]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-stack-released",
            true,
            xav_a64_w6_clo_call("xfn_w6a11", vec![
                vec![sym("stp-pre"), 0, 1, 31, -2],
                vec![sym("ldp-post"), 2, 3, 31, 2],
                vec![sym("ldur-x"), 0, 31, -16]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-tc-extra-arg",
            true,
            xav_a64_w6_clo_call("xfn_w6a12", vec![
                vec![sym("movz"), 1, 4, 0],
                vec![sym("movk"), 1, 4096, 1],
                vec![sym("str-x"), 1, 28, 512],
                vec![sym("ldr-x"), 0, 28, 512]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-tc-mv-root",
            true,
            xav_a64_w6_clo_call("xfn_w6a13", vec![
                vec![sym("movz"), 1, 4, 0],
                vec![sym("movk"), 1, 4096, 1],
                vec![sym("str-x"), 1, 28, 240],
                vec![sym("ldr-x"), 0, 28, 240]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-tc-partial",
            true,
            xav_a64_w6_clo_call("xfn_w6a14", vec![vec![sym("str-w"), 1, 28, 512], vec![sym("ldr-x"), 0, 28, 512]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-merge",
            true,
            xav_a64_w6_clo_call("xfn_w6a15", vec![
                vec![sym("cbz"), 1, ".La"],
                vec![sym("movz"), 0, 4, 0],
                vec![sym("movk"), 0, 4096, 1],
                vec![sym("lbl"), ".La"]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-csel",
            true,
            xav_a64_w6_clo_call("xfn_w6a16", vec![vec![sym("movz"), 2, 4, 0], vec![sym("movk"), 2, 4096, 1], vec![sym("csel"), 0, 0, 2, "eq"]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-fmov-launder",
            true,
            xav_a64_w6_clo_call("xfn_w6a17", vec![
                vec![sym("movz"), 1, 4, 0],
                vec![sym("movk"), 1, 4096, 1],
                vec![sym("fmov-dx"), 0, 1],
                vec![sym("fmov-xd"), 0, 0]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-static-str-load",
            true,
            xav_a64_w6_clo_call("xfn_w6a18", vec![vec![sym("adr-lbl-add"), 1, "xstr_7", 2], vec![sym("ldur-x"), 0, 1, 6]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-static-pool-load",
            true,
            xav_a64_w6_clo_call("xfn_w6a19", vec![vec![sym("adr-lbl"), 1, "xba_dfk_1"], vec![sym("add-i"), 1, 1, 0], vec![sym("ldr-x"), 0, 1, 0]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-partial-load",
            true,
            xav_a64_w6_clo_call("xfn_w6a20", vec![vec![sym("ldr-w"), 0, 1, 0]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-x27-launder",
            true,
            xav_a64_w6_clo_call("xfn_w6a21", vec![
                vec![sym("movz"), 1, 4, 0],
                vec![sym("movk"), 1, 4096, 1],
                vec![sym("str-x"), 1, 27, 0],
                vec![sym("ldr-x"), 0, 27, 0]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-unk-ptr-load",
            true,
            xav_a64_w6_clo_call("xfn_w6a22", vec![vec![sym("orr-r"), 2, 31, 28], vec![sym("ldr-x"), 0, 2, 512]]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-a7-movz-tag4",
            true,
            xav_a64_w6_clo_call("xfn_w6a23", vec![vec![sym("movz"), 0, 4100, 0]]),
            "unvalidated indirect call blr x16"
        ]
    ]
}

/// Negative W6 fixtures (A7 closure provenance, part 2): the closure environment x9 and the runtime sinks that call a
/// register-supplied closure or code address (rt_call_clo*, rt_b_funcall / rt_b_apply argv[0], rt_tail_guard x10,
/// rt_alloc_clo code pointer).
// local
fn xav_a64_neg_w6_a7_cases_b() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-w6-a7-x9-env-blr",
            true,
            xav_a64_dump("xfn_w6b1", vec![
                vec![sym("lbl"), "xfn_w6b1"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", ".Lx"],
                vec![sym("adr-lbl-add"), 9, "xstr_7", 4],
                vec![sym("ldur-x"), 16, 0, 4],
                vec![sym("blr"), 16],
                vec![sym("lbl"), ".Lx"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "closure call blr x16 without a guarded closure environment in x9"
        ],
        vec![
            "a64-neg-w6-a7-x9-env-br",
            true,
            xav_a64_dump("xfn_w6b2", vec![
                vec![sym("lbl"), "xfn_w6b2"],
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", ".Lx"],
                vec![sym("movz"), 9, 4, 0],
                vec![sym("ldur-x"), 16, 0, 4],
                vec![sym("br"), 16],
                vec![sym("lbl"), ".Lx"],
                vec![sym("ret")]
            ]),
            "closure tail br x16 without a guarded closure environment in x9"
        ],
        vec![
            "a64-neg-w6-a7-x9-env-clobbered",
            true,
            xav_a64_dump("xfn_w6b3", vec![
                vec![sym("lbl"), "xfn_w6b3"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", ".Lx"],
                vec![sym("mov-rr"), 9, 0],
                vec![sym("add-i"), 9, 9, 0],
                vec![sym("ldur-x"), 16, 0, 4],
                vec![sym("blr"), 16],
                vec![sym("lbl"), ".Lx"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "closure call blr x16 without a guarded closure environment in x9"
        ],
        vec![
            "a64-neg-w6-a7-call-clo-forged",
            true,
            xav_a64_dump("xfn_w6b4", vec![
                vec![sym("lbl"), "xfn_w6b4"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("movz"), 0, 4, 0],
                vec![sym("movk"), 0, 4096, 1],
                vec![sym("movz"), 1, 0, 0],
                vec![sym("bl"), "rt_call_clo"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ],
        vec![
            "a64-neg-w6-a7-call-clo-data-label",
            None,
            xav_a64_dump("xfn_w6b5", vec![
                vec![sym("lbl"), "xfn_w6b5"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl-add"), 0, "xstr_7", 4],
                vec![sym("bl"), "rt_call_clo"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "closure dispatcher rt_call_clo called with an unverified closure value in x0"
        ],
        vec![
            "a64-neg-w6-a7-funcall-argv-forged",
            true,
            xav_a64_dump("xfn_w6b6", vec![
                vec![sym("lbl"), "xfn_w6b6"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("movz"), 2, 4, 0],
                vec![sym("movk"), 2, 4096, 1],
                vec![sym("stur-x"), 2, 29, -16],
                vec![sym("movz"), 0, 1, 0],
                vec![sym("sub-i"), 1, 29, 16],
                vec![sym("bl"), "rt_b_funcall"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "closure dispatcher rt_b_funcall called with an unverified closure value in argv[0]"
        ],
        vec![
            "a64-neg-w6-a7-apply-argv-unknown",
            true,
            xav_a64_dump("xfn_w6b7", vec![
                vec![sym("lbl"), "xfn_w6b7"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("movz"), 0, 2, 0],
                vec![sym("bl"), "rt_b_apply"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "closure dispatcher rt_b_apply called with an unverified closure value in argv[0]"
        ],
        vec![
            "a64-neg-w6-a7-tail-guard-int",
            true,
            xav_a64_w6_tail_guard("xfn_w6b8", vec![vec![sym("movz"), 10, 4096, 0]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        vec![
            "a64-neg-w6-a7-tail-guard-cond",
            true,
            xav_a64_dump("xfn_w6b9", vec![
                vec![sym("lbl"), "xfn_w6b9"],
                vec![sym("movz"), 10, 4096, 0],
                vec![sym("movz"), 11, 1, 0],
                vec![sym("cbz"), 0, "rt_tail_guard"],
                vec![sym("ret")]
            ]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        vec![
            "a64-neg-w6-a7-tail-guard-disp",
            true,
            xav_a64_w6_tail_guard("xfn_w6b10", vec![
                vec![sym("adr-lbl"), 10, "rt_call_clo"],
                vec![sym("movz"), 0, 4, 0],
                vec![sym("movk"), 0, 4096, 1]
            ]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        vec![
            "a64-neg-w6-a7-tail-guard-trap",
            None,
            xav_a64_w6_tail_guard("xfn_w6b11", vec![vec![sym("adr-lbl"), 10, "rt_unwind_return"]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        vec![
            "a64-neg-w6-a7-tail-guard-self",
            None,
            xav_a64_w6_tail_guard("xfn_w6b12", vec![vec![sym("adr-lbl"), 10, "rt_tail_guard"]]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        vec![
            "a64-neg-w6-a7-tail-guard-no-env",
            true,
            xav_a64_w6_tail_guard("xfn_w6b13", vec![
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", "rt_err_notfn"],
                vec![sym("ldur-x"), 10, 0, 4]
            ]),
            "rt_tail_guard target x10 is not a verified closure code word or function entry"
        ],
        vec![
            "a64-neg-w6-a7-alloc-clo-int",
            true,
            xav_a64_dump("xfn_w6b14", vec![
                vec![sym("lbl"), "xfn_w6b14"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("movz"), 0, 4096, 0],
                vec![sym("movz"), 1, 1, 0],
                vec![sym("movz"), 2, 1, 0],
                vec![sym("movz"), 3, 7, 0],
                vec![sym("bl"), "rt_alloc_clo"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ],
        vec![
            "a64-neg-w6-a7-alloc-clo-disp",
            true,
            xav_a64_dump("xfn_w6b15", vec![
                vec![sym("lbl"), "xfn_w6b15"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl"), 0, "rt_b_funcall"],
                vec![sym("bl"), "rt_alloc_clo"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ],
        vec![
            "a64-neg-w6-a7-alloc-clo-data",
            true,
            xav_a64_dump("xfn_w6b16", vec![
                vec![sym("lbl"), "xfn_w6b16"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl"), 0, "xstr_7"],
                vec![sym("bl"), "rt_alloc_clo"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ],
        vec![
            "a64-neg-w6-a7-alloc-clo-entry-plus",
            true,
            xav_a64_dump2("xfn_w6b17", vec![
                vec![sym("lbl"), "xfn_w6b17"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl"), 0, "xfn_w6sib"],
                vec![sym("add-i"), 0, 0, 4],
                vec![sym("bl"), "rt_alloc_clo"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "rt_alloc_clo code pointer x0 is not a verified function entry"
        ]
    ]
}

/// Negative W6 fixtures (A6): unsaved writes of the callee-saved FP/SIMD registers d8..d15 (scalar, load, NEON lane and
/// vector destinations), wrong-slot / partial / overwritten restores, and tail exits with a dirty register.
// local
fn xav_a64_neg_w6_a6_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-w6-a6-fmov-dx-d8",
            true,
            xav_a64_dump("xfn_t", vec![vec![sym("lbl"), "xfn_t"], vec![sym("fmov-dx"), 8, 0], vec![sym("ret")]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-fadd-d8",
            true,
            xav_a64_dump("xfn_t", vec![vec![sym("lbl"), "xfn_t"], vec![sym("fadd-d"), 8, 0, 1], vec![sym("ret")]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-ldr-q8",
            true,
            xav_a64_dump("xfn_t", vec![vec![sym("lbl"), "xfn_t"], vec![sym("ldr-q"), 8, 0, 0], vec![sym("ret")]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-movi0-d8",
            true,
            xav_a64_dump("xfn_t", vec![vec![sym("lbl"), "xfn_t"], vec![sym("v-movi0"), 8], vec![sym("ret")]]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-dup-elt-d15",
            true,
            xav_a64_dump("xfn_w6c5", vec![vec![sym("lbl"), "xfn_w6c5"], vec![sym("v-dup-elt"), sym("s4"), 15, 0, 1], vec![sym("ret")]]),
            "unrestored callee-saved register(s) mask=16384"
        ],
        vec![
            "a64-neg-w6-a6-v-add-d9",
            true,
            xav_a64_dump("xfn_w6c6", vec![vec![sym("lbl"), "xfn_w6c6"], vec![sym("v-add"), sym("s4"), 9, 0, 1], vec![sym("ret")]]),
            "unrestored callee-saved register(s) mask=256"
        ],
        vec![
            "a64-neg-w6-a6-scvtf-d12",
            true,
            xav_a64_dump("xfn_w6c7", vec![vec![sym("lbl"), "xfn_w6c7"], vec![sym("scvtf-dx"), 12, 0], vec![sym("ret")]]),
            "unrestored callee-saved register(s) mask=2048"
        ],
        vec![
            "a64-neg-w6-a6-fmadd-d13",
            true,
            xav_a64_dump("xfn_w6c8", vec![vec![sym("lbl"), "xfn_w6c8"], vec![sym("fmadd-d"), 13, 0, 1, 2], vec![sym("ret")]]),
            "unrestored callee-saved register(s) mask=4096"
        ],
        vec![
            "a64-neg-w6-a6-ldp-d-unsaved",
            true,
            xav_a64_dump("xfn_w6c9", vec![
                vec![sym("lbl"), "xfn_w6c9"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stp-off"), 0, 1, 29, -2],
                vec![sym("ldp-d-off"), 10, 11, 29, -2],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=1536"
        ],
        vec![
            "a64-neg-w6-a6-wrong-slot",
            true,
            xav_a64_dump("xfn_w6c10", vec![
                vec![sym("lbl"), "xfn_w6c10"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stur-d"), 8, 29, -16],
                vec![sym("stur-x"), 0, 29, -8],
                vec![sym("fmov-dx"), 8, 0],
                vec![sym("ldur-d"), 8, 29, -8],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-partial-restore",
            true,
            xav_a64_dump("xfn_w6c11", vec![
                vec![sym("lbl"), "xfn_w6c11"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stur-d"), 8, 29, -16],
                vec![sym("fmov-dx"), 8, 0],
                vec![sym("ldur-s"), 8, 29, -16],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-save-overwritten",
            true,
            xav_a64_dump("xfn_w6c12", vec![
                vec![sym("lbl"), "xfn_w6c12"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stur-d"), 8, 29, -16],
                vec![sym("fmov-dx"), 8, 0],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldur-d"), 8, 29, -16],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-dirty-save",
            true,
            xav_a64_dump("xfn_w6c13", vec![
                vec![sym("lbl"), "xfn_w6c13"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("fmov-dx"), 8, 0],
                vec![sym("stur-d"), 8, 29, -16],
                vec![sym("ldur-d"), 8, 29, -16],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-gpr-restore-keeps-fp",
            true,
            xav_a64_dump("xfn_w6c14", vec![
                vec![sym("lbl"), "xfn_w6c14"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stur-x"), 19, 29, -16],
                vec![sym("movz"), 19, 1, 0],
                vec![sym("fmov-dx"), 8, 0],
                vec![sym("ldur-x"), 19, 29, -16],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-q-save-clobbered",
            true,
            xav_a64_dump("xfn_w6c15", vec![
                vec![sym("lbl"), "xfn_w6c15"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 32],
                vec![sym("stur-q"), 8, 29, -32],
                vec![sym("v-add"), sym("s4"), 8, 0, 1],
                vec![sym("stur-x"), 0, 29, -32],
                vec![sym("ldur-q"), 8, 29, -32],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-tail-dirty",
            None,
            xav_a64_dump("xfn_w6c16", vec![vec![sym("lbl"), "xfn_w6c16"], vec![sym("fmov-dd"), 8, 0], vec![sym("b"), "xfn:other"]]),
            "tail branch to xfn:other with unrestored callee-saved register(s) mask=128"
        ],
        vec![
            "a64-neg-w6-a6-cond-tail-dirty",
            None,
            xav_a64_dump("xfn_w6c17", vec![
                vec![sym("lbl"), "xfn_w6c17"],
                vec![sym("fsqrt-d"), 14, 0],
                vec![sym("cbz"), 0, "xfn:other"],
                vec![sym("fmov-dd"), 14, 0],
                vec![sym("ret")]
            ]),
            "conditional tail branch to xfn:other with unrestored callee-saved register(s) mask=8192"
        ]
    ]
}

/// Negative W6 fixtures (A8 fused unwind tail, bonus red team): the fused `ldp-off 29 16 9 1` tail needs a verified
/// catch top, runtime cells and code labels are not loadable by `adr-ldr-x`, and nothing may be stored through a static
/// label address (jump tables, static closures, code and literals live in the writable image).
// local
fn xav_a64_neg_w6_b_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-w6-a8-fused-tail-unverified",
            true,
            xav_a64_dump("xfn_w6d1", vec![
                vec![sym("lbl"), "xfn_w6d1"],
                vec![sym("ldp-off"), 29, 16, 9, 1],
                vec![sym("mov-rr"), 31, 16],
                vec![sym("ldr-x"), 16, 9, 24],
                vec![sym("br"), 16]
            ]),
            "catch unwind tail without verified non-null catch-top in x9"
        ],
        vec![
            "a64-neg-w6-a8-fused-not-tail",
            true,
            xav_a64_dump("xfn_w6d2", vec![
                vec![sym("lbl"), "xfn_w6d2"],
                vec![sym("ldr-x"), 9, 28, 208],
                vec![sym("cbz"), 9, "rt_unwind_return"],
                vec![sym("ldp-off"), 29, 16, 9, 1],
                vec![sym("mov-rr"), 31, 16],
                vec![sym("ret")]
            ]),
            "corrupted frame pointer x29"
        ],
        vec![
            "a64-neg-w6-adr-ldr-main-tc",
            true,
            xav_a64_dump("xfn_w6d3", vec![
                vec![sym("lbl"), "xfn_w6d3"],
                vec![sym("adr-ldr-x"), 0, "rt_sa_main_tc"],
                vec![sym("str-x"), 1, 0, 504],
                vec![sym("ret")]
            ]),
            "forbidden adr-ldr-x of runtime cell: rt_sa_main_tc"
        ],
        vec![
            "a64-neg-w6-adr-lbl-main-tc",
            None,
            xav_a64_dump("xfn_w6d4", vec![
                vec![sym("lbl"), "xfn_w6d4"],
                vec![sym("adr-lbl"), 0, "rt_sa_main_tc"],
                vec![sym("ldr-x"), 0, 0, 0],
                vec![sym("str-x"), 1, 0, 504],
                vec![sym("ret")]
            ]),
            "forbidden adr-lbl of runtime data or internal label: rt_sa_main_tc"
        ],
        vec![
            "a64-neg-w6-adr-lbl-rt-internal",
            None,
            xav_a64_dump("xfn_w6d5", vec![vec![sym("lbl"), "xfn_w6d5"], vec![sym("adr-lbl"), 0, "rt_gc_run"], vec![sym("ret")]]),
            "forbidden adr-lbl of runtime data or internal label: rt_gc_run"
        ],
        vec![
            "a64-neg-w6-adr-ldr-jtbl",
            None,
            xav_a64_dump("xfn_w6d6", vec![vec![sym("lbl"), "xfn_w6d6"], vec![sym("adr-ldr-x"), 0, "xjtbl_w6"], vec![sym("ret")]]),
            "forbidden adr-ldr-x of code or jump-table label: xjtbl_w6"
        ],
        vec![
            "a64-neg-w6-adr-ldr-fn-entry",
            None,
            xav_a64_dump("xfn_w6d7", vec![vec![sym("lbl"), "xfn_w6d7"], vec![sym("adr-ldr-x"), 0, "xfn_w6d7"], vec![sym("ret")]]),
            "forbidden adr-ldr-x of code or jump-table label: xfn_w6d7"
        ],
        vec![
            "a64-neg-w6-adr-ldr-local",
            None,
            xav_a64_dump("xfn_w6d8", vec![
                vec![sym("lbl"), "xfn_w6d8"],
                vec![sym("adr-ldr-x"), 0, ".Lx"],
                vec![sym("lbl"), ".Lx"],
                vec![sym("ret")]
            ]),
            "forbidden adr-ldr-x of code or jump-table label: .Lx"
        ],
        vec![
            "a64-neg-w6-jtbl-overwrite",
            true,
            xav_a64_jtbl_dump("xfn_w6d9", vec![
                vec![sym("lbl"), "xfn_w6d9"],
                vec![sym("adr-lbl"), 1, "xjtbl_w6d9"],
                vec![sym("movz"), 2, 4096, 0],
                vec![sym("str-x"), 2, 1, 0],
                vec![sym("movz"), 0, 0, 0],
                vec![sym("adr-lbl"), 16, "xjtbl_w6d9"],
                vec![sym("ldr-rx"), 16, 16, 0, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_w6d9"],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_w6d9", "xjta_w6d9"]]),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-w6-static-clo-overwrite",
            true,
            xav_a64_w6_clo_call("xfn_w6d10", vec![
                vec![sym("adr-lbl"), 1, "xclo_w6"],
                vec![sym("movz"), 2, 4096, 0],
                vec![sym("str-x"), 2, 1, 8],
                vec![sym("adr-lbl-add"), 0, "xclo_w6", 4]
            ]),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-w6-code-overwrite",
            true,
            xav_a64_dump("xfn_w6d11", vec![
                vec![sym("lbl"), "xfn_w6d11"],
                vec![sym("adr-lbl"), 0, "xfn_w6d11"],
                vec![sym("str-x"), 1, 0, 0],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x0"
        ],
        vec![
            "a64-neg-w6-static-derived-store",
            true,
            xav_a64_dump("xfn_w6d12", vec![
                vec![sym("lbl"), "xfn_w6d12"],
                vec![sym("adr-lbl-add"), 1, "xclo_w6", 4],
                vec![sym("add-i"), 2, 1, 4],
                vec![sym("stp-off"), 3, 4, 2, 0],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-literal-store",
            true,
            xav_a64_dump("xfn_w6d13", vec![
                vec![sym("lbl"), "xfn_w6d13"],
                vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                vec![sym("str-b"), 0, 1, 14],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-w6-static-atomic",
            true,
            xav_a64_dump("xfn_w6d14", vec![
                vec![sym("lbl"), "xfn_w6d14"],
                vec![sym("adr-lbl"), 2, "xjtbl_w6"],
                vec![sym("ldaddal-x"), 0, 1, 2],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-static-loaded-base",
            true,
            xav_a64_dump("xfn_w6d15", vec![
                vec![sym("lbl"), "xfn_w6d15"],
                vec![sym("adr-lbl"), 1, "xjtbl_w6"],
                vec![sym("ldr-x"), 2, 1, 0],
                vec![sym("str-x"), 0, 2, 0],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ]
    ]
}

/// Build a real-shaped catch function: a 144-byte frame saving x19..x25 and d8..d15, the compiler catch-enter sequence
/// installing handler `.Lh`, the protected code `mid`, the record pop, and a handler running `hnd` before restoring every
/// callee-saved register and joining the epilogue.
// local
fn xav_a64_w6_catch_fn(fname: String, mid: Vec<Val>, hnd: Vec<Val>) -> Vec<Val> {
    xav_a64_dump(fname, append(
        vec![vec![sym("lbl"), fname]],
        append(
            vec![
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 144],
                vec![sym("stp-off"), 20, 19, 29, -3],
                vec![sym("stp-off"), 22, 21, 29, -5],
                vec![sym("stp-off"), 24, 23, 29, -7],
                vec![sym("stur-x"), 25, 29, -72],
                vec![sym("stp-d-off"), 9, 8, 29, -11],
                vec![sym("stp-d-off"), 11, 10, 29, -13],
                vec![sym("stp-d-off"), 13, 12, 29, -15],
                vec![sym("stp-d-off"), 15, 14, 29, -17],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("cbz"), 1, ".Li"],
                vec![sym("add-i"), 2, 1, 32],
                vec![sym("add-i12"), 0, 28, 15],
                vec![sym("add-i"), 0, 0, 1952],
                vec![sym("cmp-r"), 2, 0],
                vec![sym("bcond"), "cs", ".Lf"],
                vec![sym("b"), ".Lg"],
                vec![sym("lbl"), ".Li"],
                vec![sym("add-i12"), 2, 28, 2],
                vec![sym("add-i"), 2, 2, 512],
                vec![sym("lbl"), ".Lg"],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 2, 16],
                vec![sym("adr-lbl"), 0, ".Lh"],
                vec![sym("str-x"), 0, 2, 24],
                vec![sym("str-x"), 2, 28, 208]
            ],
            append(
                mid,
                append(
                    vec![
                        vec![sym("ldr-x"), 16, 28, 208],
                        vec![sym("ldr-x"), 16, 16, 0],
                        vec![sym("str-x"), 16, 28, 208],
                        vec![sym("b"), ".Lj"],
                        vec![sym("lbl"), ".Lh"]
                    ],
                    append(
                        hnd,
                        vec![
                            vec![sym("ldp-off"), 20, 19, 29, -3],
                            vec![sym("ldp-off"), 22, 21, 29, -5],
                            vec![sym("ldp-off"), 24, 23, 29, -7],
                            vec![sym("ldur-x"), 25, 29, -72],
                            vec![sym("ldp-d-off"), 9, 8, 29, -11],
                            vec![sym("ldp-d-off"), 11, 10, 29, -13],
                            vec![sym("ldp-d-off"), 13, 12, 29, -15],
                            vec![sym("ldp-d-off"), 15, 14, 29, -17],
                            vec![sym("lbl"), ".Lj"],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")],
                            vec![sym("lbl"), ".Lf"],
                            vec![sym("bl"), "rt_err_catch_depth"],
                            vec![sym("brk"), 0]
                        ]
                    )
                )
            )
        )
    ))
}

/// Build a small framed function that installs a catch record with handler `.Lh` and then runs `tail-insts`.
// local
fn xav_a64_w6_install_then(fname: String, tail_insts: Vec<Val>) -> Vec<Val> {
    xav_a64_dump(fname, append(
        vec![vec![sym("lbl"), fname]],
        append(
            vec![
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("add-i"), 2, 1, 32],
                vec![sym("add-i12"), 0, 28, 15],
                vec![sym("add-i"), 0, 0, 1952],
                vec![sym("cmp-r"), 2, 0],
                vec![sym("bcond"), "cs", ".Lh"],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 2, 16],
                vec![sym("adr-lbl"), 0, ".Lh"],
                vec![sym("str-x"), 0, 2, 24],
                vec![sym("str-x"), 2, 28, 208]
            ],
            append(
                tail_insts,
                vec![
                    vec![sym("lbl"), ".Lh"],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        )
    ))
}

/// Negative W6 fixtures (catch handlers, bonus red team): a handler block entered only by the unwinder is verified with
/// the unwind-entry state, record fields change only through the exact catch-enter sequence, an installed record pins
/// the frame (no ret, tail exit or inline unwind tail), and every potential throw needs a known handler stack.
// local
fn xav_a64_neg_w6_catch_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-w6-handler-x18",
            true,
            xav_a64_w6_catch_fn("xfn_w6e1", vec![vec![sym("bl"), "rt_b_car"]], vec![vec![sym("movz"), 18, 0, 0]]),
            "forbidden write to platform register x18"
        ],
        vec![
            "a64-neg-w6-handler-private-tc",
            true,
            xav_a64_w6_catch_fn("xfn_w6e2", vec![vec![sym("bl"), "rt_b_car"]], vec![vec![sym("str-x"), 0, 28, 504]]),
            "forbidden write to private TC slot [x28 + 504]"
        ],
        vec![
            "a64-neg-w6-handler-below-sp",
            true,
            xav_a64_w6_catch_fn("xfn_w6e3", vec![vec![sym("bl"), "rt_b_car"]], vec![vec![sym("stur-x"), 0, 31, -16]]),
            "write below stack pointer sp"
        ],
        vec![
            "a64-neg-w6-handler-save-overwritten",
            true,
            xav_a64_w6_catch_fn("xfn_w6e4", vec![vec![sym("stur-x"), 0, 29, -16], vec![sym("bl"), "rt_b_car"]], None),
            "ret with unrestored callee-saved register(s) mask=1"
        ],
        vec![
            "a64-neg-w6-handler-rewritten",
            true,
            xav_a64_w6_catch_fn("xfn_w6e5", vec![
                vec![sym("add-i12"), 3, 28, 2],
                vec![sym("add-i"), 3, 3, 512],
                vec![sym("adr-lbl"), 0, ".Lj"],
                vec![sym("str-x"), 0, 3, 24],
                vec![sym("bl"), "rt_b_car"]
            ], None),
            "catch record field store outside the verified catch-enter sequence"
        ],
        vec![
            "a64-neg-w6-record-sp-rewritten",
            true,
            xav_a64_w6_catch_fn("xfn_w6e6", vec![vec![sym("sub-i"), 0, 31, 16], vec![sym("str-x"), 0, 2, 16], vec![sym("bl"), "rt_b_car"]], None),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-w6-throw-above-record-sp",
            true,
            xav_a64_w6_catch_fn("xfn_w6e7", vec![vec![sym("add-i"), 31, 31, 16], vec![sym("bl"), "rt_b_car"], vec![sym("sub-i"), 31, 31, 16]], None),
            "potential throw outside the frame of its installed catch record"
        ],
        vec![
            "a64-neg-w6-handler-stack-unknown",
            true,
            xav_a64_w6_catch_fn("xfn_w6e8", vec![vec![sym("ldr-x"), 5, 28, 208], vec![sym("str-x"), 5, 28, 208], vec![sym("bl"), "rt_b_car"]], None),
            "potential throw with an unknown catch handler stack"
        ],
        vec![
            "a64-neg-w6-ret-record-installed",
            true,
            xav_a64_w6_install_then("xfn_w6e9", vec![vec![sym("mov-rr"), 31, 29], vec![sym("ldp-post"), 29, 30, 31, 2], vec![sym("ret")]]),
            "ret with own catch record still installed"
        ],
        vec![
            "a64-neg-w6-tail-record-installed",
            None,
            xav_a64_w6_install_then("xfn_w6e10", vec![vec![sym("mov-rr"), 31, 29], vec![sym("ldp-post"), 29, 30, 31, 2], vec![sym("b"), "xfn:other"]]),
            "tail branch to xfn:other with own catch record still installed"
        ],
        vec![
            "a64-neg-w6-unwind-tail-record-installed",
            true,
            xav_a64_w6_install_then("xfn_w6e11", vec![
                vec![sym("ldr-x"), 9, 28, 208],
                vec![sym("cbz"), 9, "rt_unwind_return"],
                vec![sym("ldr-x"), 29, 9, 8],
                vec![sym("ldr-x"), 16, 9, 16],
                vec![sym("mov-rr"), 31, 16],
                vec![sym("ldr-x"), 16, 9, 24],
                vec![sym("br"), 16]
            ]),
            "catch unwind tail with own catch record still installed"
        ],
        vec![
            "a64-neg-w6-handler-stack-merge",
            true,
            xav_a64_w6_install_then("xfn_w6e12", vec![
                vec![sym("cbz"), 3, ".Lm"],
                vec![sym("ldr-x"), 16, 28, 208],
                vec![sym("ldr-x"), 16, 16, 0],
                vec![sym("str-x"), 16, 28, 208],
                vec![sym("lbl"), ".Lm"],
                vec![sym("nop")]
            ]),
            "catch handler stack mismatch at CFG merge"
        ],
        vec![
            "a64-neg-w6-catch-enter-reordered",
            true,
            xav_a64_dump("xfn_w6e13", vec![
                vec![sym("lbl"), "xfn_w6e13"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("add-i"), 2, 1, 32],
                vec![sym("add-i12"), 0, 28, 15],
                vec![sym("add-i"), 0, 0, 1952],
                vec![sym("cmp-r"), 2, 0],
                vec![sym("bcond"), "cs", ".Lh"],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("adr-lbl"), 3, ".Lh"],
                vec![sym("str-x"), 0, 2, 16],
                vec![sym("str-x"), 3, 2, 24],
                vec![sym("str-x"), 2, 28, 208],
                vec![sym("lbl"), ".Lh"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "catch record field store outside the verified catch-enter sequence"
        ],
        vec![
            "a64-neg-w6-catch-enter-frameless",
            true,
            xav_a64_dump("xfn_w6e14", vec![
                vec![sym("lbl"), "xfn_w6e14"],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("add-i"), 2, 1, 32],
                vec![sym("add-i12"), 0, 28, 15],
                vec![sym("add-i"), 0, 0, 1952],
                vec![sym("cmp-r"), 2, 0],
                vec![sym("bcond"), "cs", ".Lh"],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 2, 16],
                vec![sym("adr-lbl"), 0, ".Lh"],
                vec![sym("str-x"), 0, 2, 24],
                vec![sym("str-x"), 2, 28, 208],
                vec![sym("ldr-x"), 16, 28, 208],
                vec![sym("ldr-x"), 16, 16, 0],
                vec![sym("str-x"), 16, 28, 208],
                vec![sym("lbl"), ".Lh"],
                vec![sym("ret")]
            ]),
            "catch record installed outside an active x29 frame"
        ],
        vec![
            "a64-neg-w6-paired-catch-enter-alias",
            true,
            xav_a64_dump("xfn_w6e15", vec![
                vec![sym("lbl"), "xfn_w6e15"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("add-i"), 2, 1, 32],
                vec![sym("add-i12"), 0, 28, 15],
                vec![sym("add-i"), 0, 0, 1952],
                vec![sym("cmp-r"), 2, 0],
                vec![sym("bcond"), "cs", ".Lh"],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("adr-lbl"), 0, ".Lh"],
                vec![sym("stp-off"), 0, 0, 2, 2],
                vec![sym("str-x"), 2, 28, 208],
                vec![sym("lbl"), ".Lh"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]),
            "catch record field store outside the verified catch-enter sequence"
        ]
    ]
}

/// Build a framed function (32-byte locals) running `body`; used by the review fixtures.
// local
fn xav_a64_w6_framed(fname: String, body: Vec<Val>) -> Vec<Val> {
    xav_a64_dump(fname, append(
        vec![
            vec![sym("lbl"), fname],
            vec![sym("stp-pre"), 29, 30, 31, -2],
            vec![sym("mov-rr"), 29, 31],
            vec![sym("sub-i"), 31, 31, 32]
        ],
        append(
            body,
            vec![vec![sym("mov-rr"), 31, 29], vec![sym("ldp-post"), 29, 30, 31, 2], vec![sym("ret")]]
        )
    ))
}

/// Negative W6 fixtures (independent review of the W6 hardening): register-offset index operands, static-address taint
/// laundered through stack/TC words or FP registers, and catch records re-installed while live or built from a stale top.
// local
fn xav_a64_neg_w6_review_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-w6-rv-ldr-rx-frame-index",
            true,
            xav_a64_w6_clo_call("xfn_w6f1", vec![
                vec![sym("movz"), 2, 4, 0],
                vec![sym("movk"), 2, 4096, 1],
                vec![sym("stur-x"), 2, 29, -16],
                vec![sym("movz"), 1, 65520, 0],
                vec![sym("movk"), 1, 65535, 1],
                vec![sym("movk"), 1, 65535, 2],
                vec![sym("movk"), 1, 65535, 3],
                vec![sym("ldr-rx"), 0, 1, 29, 0]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-rv-ldr-rx-tc-index",
            true,
            xav_a64_w6_clo_call("xfn_w6f2", vec![
                vec![sym("movz"), 2, 4, 0],
                vec![sym("movk"), 2, 4096, 1],
                vec![sym("str-x"), 2, 28, 512],
                vec![sym("movz"), 1, 512, 0],
                vec![sym("ldr-rx"), 0, 1, 28, 0]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-rv-ldr-rx-static-index",
            true,
            xav_a64_w6_clo_call("xfn_w6f3", vec![
                vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                vec![sym("movz"), 2, 6, 0],
                vec![sym("ldr-rx"), 0, 2, 1, 0]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-rv-str-rx-frame-index",
            true,
            xav_a64_w6_framed("xfn_w6f4", vec![vec![sym("movz"), 1, 40, 0], vec![sym("str-rx"), 0, 1, 29, 0]]),
            "forbidden indexed store with frame/stack/TC index x29"
        ],
        vec![
            "a64-neg-w6-rv-str-rx-tc-index",
            true,
            xav_a64_dump("xfn_w6f5", vec![
                vec![sym("lbl"), "xfn_w6f5"],
                vec![sym("movz"), 1, 504, 0],
                vec![sym("str-rx"), 0, 1, 28, 0],
                vec![sym("ret")]
            ]),
            "forbidden indexed store with frame/stack/TC index x28"
        ],
        vec![
            "a64-neg-w6-rv-str-rx-stack-index",
            true,
            xav_a64_w6_framed("xfn_w6f6", vec![vec![sym("mov-rr"), 2, 31], vec![sym("movz"), 1, 48, 0], vec![sym("str-rw"), 0, 1, 2, 0]]),
            "forbidden indexed store with frame/stack/TC index x2"
        ],
        vec![
            "a64-neg-w6-rv-str-rx-static-index",
            true,
            xav_a64_dump("xfn_w6f7", vec![
                vec![sym("lbl"), "xfn_w6f7"],
                vec![sym("adr-lbl"), 1, "xjtbl_w6"],
                vec![sym("movz"), 2, 0, 0],
                vec![sym("str-rx"), 0, 2, 1, 0],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x1"
        ],
        vec![
            "a64-neg-w6-rv-sa-stack-spill",
            true,
            xav_a64_w6_framed("xfn_w6f8", vec![
                vec![sym("adr-lbl"), 1, "xjtbl_w6"],
                vec![sym("stur-x"), 1, 29, -16],
                vec![sym("ldur-x"), 2, 29, -16],
                vec![sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-rv-sa-tc-spill",
            true,
            xav_a64_dump("xfn_w6f9", vec![
                vec![sym("lbl"), "xfn_w6f9"],
                vec![sym("adr-lbl"), 1, "xjtbl_w6"],
                vec![sym("str-x"), 1, 28, 512],
                vec![sym("ldr-x"), 2, 28, 512],
                vec![sym("str-x"), 0, 2, 0],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-rv-sa-partial-spill",
            true,
            xav_a64_w6_framed("xfn_w6f10", vec![
                vec![sym("adr-lbl"), 1, "xjtbl_w6"],
                vec![sym("stur-x"), 1, 29, -16],
                vec![sym("stur-w"), 3, 29, -16],
                vec![sym("ldur-x"), 2, 29, -16],
                vec![sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-rv-sa-below-sp",
            true,
            xav_a64_w6_framed("xfn_w6f11", vec![
                vec![sym("stp-pre"), 3, 4, 31, -2],
                vec![sym("ldp-post"), 3, 4, 31, 2],
                vec![sym("ldur-x"), 2, 31, -16],
                vec![sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-rv-sa-fmov",
            true,
            xav_a64_dump("xfn_w6f12", vec![
                vec![sym("lbl"), "xfn_w6f12"],
                vec![sym("adr-lbl"), 1, "xjtbl_w6"],
                vec![sym("fmov-dx"), 0, 1],
                vec![sym("fmov-xd"), 2, 0],
                vec![sym("str-x"), 0, 2, 0],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-rv-sa-scvtf",
            true,
            xav_a64_dump("xfn_w6f13", vec![
                vec![sym("lbl"), "xfn_w6f13"],
                vec![sym("adr-lbl"), 1, "xclo_w6"],
                vec![sym("scvtf-dx"), 0, 1],
                vec![sym("fadd-d"), 3, 0, 4],
                vec![sym("fcvtzs-xd"), 2, 3],
                vec![sym("str-x"), 0, 2, 0],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-rv-sa-fp-reload",
            true,
            xav_a64_w6_framed("xfn_w6f14", vec![
                vec![sym("adr-lbl"), 1, "xjtbl_w6"],
                vec![sym("stur-x"), 1, 29, -16],
                vec![sym("ldur-d"), 0, 29, -16],
                vec![sym("fmov-xd"), 2, 0],
                vec![sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-rv-sa-fp-spill",
            true,
            xav_a64_w6_framed("xfn_w6f21", vec![
                vec![sym("adr-lbl"), 1, "xjtbl_w6"],
                vec![sym("fmov-dx"), 0, 1],
                vec![sym("stur-d"), 0, 29, -16],
                vec![sym("ldur-x"), 2, 29, -16],
                vec![sym("str-x"), 0, 2, 0]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-rv-sa-neon-lane",
            true,
            xav_a64_dump("xfn_w6f22", vec![
                vec![sym("lbl"), "xfn_w6f22"],
                vec![sym("adr-lbl"), 1, "xjtbl_w6"],
                vec![sym("v-dup-gpr"), sym("d2"), 0, 1],
                vec![sym("v-umov-d"), 2, 0, 1],
                vec![sym("str-x"), 0, 2, 0],
                vec![sym("ret")]
            ]),
            "forbidden store through static code/data label address x2"
        ],
        vec![
            "a64-neg-w6-rv-sa-spill-static-load",
            true,
            xav_a64_w6_clo_call("xfn_w6f15", vec![
                vec![sym("adr-lbl-add"), 1, "xstr_7", 2],
                vec![sym("stur-x"), 1, 29, -16],
                vec![sym("ldur-x"), 2, 29, -16],
                vec![sym("ldur-x"), 0, 2, 6]
            ]),
            "unvalidated indirect call blr x16"
        ],
        vec![
            "a64-neg-w6-rv-reinstall-initial-frame",
            true,
            xav_a64_w6_framed("xfn_w6f16", vec![
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("cbz"), 1, ".Li"],
                vec![sym("b"), ".Lo"],
                vec![sym("lbl"), ".Li"],
                vec![sym("add-i12"), 2, 28, 2],
                vec![sym("add-i"), 2, 2, 512],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 2, 16],
                vec![sym("adr-lbl"), 0, ".Lo"],
                vec![sym("str-x"), 0, 2, 24],
                vec![sym("str-x"), 2, 28, 208],
                vec![sym("ldr-x"), 5, 28, 208],
                vec![sym("add-i12"), 3, 28, 2],
                vec![sym("add-i"), 3, 3, 512],
                vec![sym("stp-off"), 5, 29, 3, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 3, 16],
                vec![sym("adr-lbl"), 0, ".Lo"],
                vec![sym("str-x"), 0, 3, 24],
                vec![sym("str-x"), 3, 28, 208],
                vec![sym("lbl"), ".Lo"]
            ]),
            "TC initial catch frame installed while the catch top may be non-null"
        ],
        vec![
            "a64-neg-w6-rv-reinstall-record",
            true,
            xav_a64_w6_install_then("xfn_w6f17", vec![
                vec![sym("ldr-x"), 5, 28, 208],
                vec![sym("stp-off"), 5, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 2, 16],
                vec![sym("adr-lbl"), 0, ".Lh"],
                vec![sym("str-x"), 0, 2, 24],
                vec![sym("str-x"), 2, 28, 208]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-w6-rv-record-stale-top",
            true,
            xav_a64_w6_install_then("xfn_w6f18", vec![
                vec![sym("add-i"), 3, 1, 32],
                vec![sym("movz"), 12, 63392, 0],
                vec![sym("add-r"), 11, 28, 12],
                vec![sym("cmp-r"), 3, 11],
                vec![sym("bcond"), "cs", "rt_err_catch_depth"],
                vec![sym("stp-off"), 1, 29, 3, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 3, 16],
                vec![sym("adr-lbl"), 0, ".Lh"],
                vec![sym("str-x"), 0, 3, 24],
                vec![sym("str-x"), 3, 28, 208]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-w6-rv-record-from-link",
            true,
            xav_a64_w6_framed("xfn_w6f19", vec![
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("ldr-x"), 4, 1, 0],
                vec![sym("add-i"), 2, 4, 32],
                vec![sym("movz"), 12, 63392, 0],
                vec![sym("add-r"), 11, 28, 12],
                vec![sym("cmp-r"), 2, 11],
                vec![sym("bcond"), "cs", ".Lo"],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 2, 16],
                vec![sym("adr-lbl"), 0, ".Lo"],
                vec![sym("str-x"), 0, 2, 24],
                vec![sym("str-x"), 2, 28, 208],
                vec![sym("lbl"), ".Lo"]
            ]),
            "forbidden store escaping TC/frame/stack pointer to memory"
        ],
        vec![
            "a64-neg-w6-rv-initial-frame-after-call",
            true,
            xav_a64_w6_framed("xfn_w6f20", vec![
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("cbz"), 1, ".Li"],
                vec![sym("b"), ".Lo"],
                vec![sym("lbl"), ".Li"],
                vec![sym("bl"), "rt_b_car"],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("add-i12"), 2, 28, 2],
                vec![sym("add-i"), 2, 2, 512],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("str-x"), 0, 2, 16],
                vec![sym("adr-lbl"), 0, ".Lo"],
                vec![sym("str-x"), 0, 2, 24],
                vec![sym("str-x"), 2, 28, 208],
                vec![sym("lbl"), ".Lo"]
            ]),
            "TC initial catch frame installed while the catch top may be non-null"
        ],
        vec![
            "a64-neg-w6-rv-unwind-sa-gpr",
            true,
            xav_a64_w6_catch_fn("xfn_w6f21", vec![
                vec![sym("adr-lbl"), 19, "xjtbl_w6"],
                vec![sym("movz"), 0, 0, 0],
                vec![sym("mov-rr"), 1, 31],
                vec![sym("bl"), "rt_b_error"]
            ], vec![vec![sym("str-x"), 0, 19, 0]]),
            "forbidden store through static code/data label address x19"
        ],
        vec![
            "a64-neg-w6-rv-unwind-sa-fp",
            true,
            xav_a64_w6_catch_fn("xfn_w6f22", vec![
                vec![sym("adr-lbl"), 0, "xjtbl_w6"],
                vec![sym("fmov-dx"), 8, 0],
                vec![sym("movz"), 0, 0, 0],
                vec![sym("mov-rr"), 1, 31],
                vec![sym("bl"), "rt_b_error"]
            ], vec![vec![sym("fmov-xd"), 1, 8], vec![sym("str-x"), 0, 1, 0]]),
            "forbidden store through static code/data label address x1"
        ]
    ]
}

/// Positive W6 fixtures: real closure provenance shapes (spill/reload across a call, static closure, csel with nil,
/// TC extra argument, verified rt_tail_guard / rt_alloc_clo / rt_b_funcall uses), d8..d15 save/restore, and the
/// fused multi-value catch-return unwind tail (A8).
// local
fn xav_a64_w6_pos_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-pos-w6-a7-spill-reload",
            true,
            xav_a64_w6_clo_call("xfn_w6p1", vec![vec![sym("stur-x"), 0, 29, -16], vec![sym("bl"), "rt_b_cons"], vec![sym("ldur-x"), 0, 29, -16]])
        ],
        vec![
            "a64-pos-w6-a7-static-clo",
            true,
            xav_a64_w6_clo_call("xfn_w6p2", vec![vec![sym("adr-lbl-add"), 0, "xclo_w6p2", 4]])
        ],
        vec![
            "a64-pos-w6-a7-csel-nil",
            true,
            xav_a64_w6_clo_call("xfn_w6p3", vec![vec![sym("movz"), 16, 7, 0], vec![sym("csel"), 0, 0, 16, "gt"]])
        ],
        vec![
            "a64-pos-w6-a7-tc-extra-arg",
            true,
            xav_a64_w6_clo_call("xfn_w6p4", vec![vec![sym("ldr-x"), 0, 28, 512]])
        ],
        vec![
            "a64-pos-w6-a7-call-result",
            true,
            xav_a64_w6_clo_call("xfn_w6p5", vec![vec![sym("bl"), "rt_b_car"]])
        ],
        vec![
            "a64-pos-w6-a7-tail-guard-entry",
            true,
            xav_a64_w6_tail_guard("xfn_w6p6", vec![vec![sym("adr-lbl"), 10, "xfn_w6sib"]])
        ],
        vec![
            "a64-pos-w6-a7-tail-guard-clo",
            true,
            xav_a64_w6_tail_guard("xfn_w6p7", vec![
                vec![sym("and-bm"), 17, 0, 0, 2],
                vec![sym("cmp-i"), 17, 4],
                vec![sym("bcond"), "ne", "rt_err_notfn"],
                vec![sym("mov-rr"), 9, 0],
                vec![sym("ldur-x"), 10, 9, 4]
            ])
        ],
        vec![
            "a64-pos-w6-a7-alloc-clo",
            true,
            xav_a64_dump2("xfn_w6p8", vec![
                vec![sym("lbl"), "xfn_w6p8"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("adr-lbl"), 0, "xfn_w6sib"],
                vec![sym("movz"), 1, 1, 0],
                vec![sym("movz"), 2, 1, 0],
                vec![sym("movz"), 3, 7, 0],
                vec![sym("bl"), "rt_alloc_clo"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-w6-a7-funcall-argv",
            true,
            xav_a64_dump("xfn_w6p9", vec![
                vec![sym("lbl"), "xfn_w6p9"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("movz"), 0, 1, 0],
                vec![sym("sub-i"), 1, 29, 16],
                vec![sym("bl"), "rt_b_funcall"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-w6-a6-pair-save-restore",
            true,
            xav_a64_dump("xfn_w6p10", vec![
                vec![sym("lbl"), "xfn_w6p10"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("stp-d-off"), 9, 8, 29, -2],
                vec![sym("fmov-dx"), 8, 0],
                vec![sym("fadd-d"), 9, 8, 8],
                vec![sym("bl"), "rt_b_cons"],
                vec![sym("ldp-d-off"), 9, 8, 29, -2],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-w6-a6-q-save-restore",
            true,
            xav_a64_dump("xfn_w6p11", vec![
                vec![sym("lbl"), "xfn_w6p11"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("str-q"), 8, 31, 0],
                vec![sym("v-add"), sym("s4"), 8, 0, 1],
                vec![sym("v-dup-elt"), sym("s4"), 8, 8, 0],
                vec![sym("ldr-q"), 8, 31, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-w6-rv-literal-spill-across-call",
            true,
            xav_a64_w6_framed("xfn_w6p15", vec![
                vec![sym("adr-lbl-add"), 0, "xstr_7", 2],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("bl"), "rt_b_car"],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("movz"), 1, 7, 0],
                vec![sym("bl"), "rt_b_cons"]
            ])
        ],
        vec![
            "a64-pos-w6-rv-ldr-rx-heap",
            true,
            xav_a64_w6_clo_call("xfn_w6p16", vec![vec![sym("ldr-rx"), 0, 1, 2, 1]])
        ],
        vec![
            "a64-pos-w6-rv-static-f64-scvtf",
            true,
            xav_a64_w6_framed("xfn_w6p18", vec![
                vec![sym("adr-lbl-add"), 0, "xba_df64_1", 5],
                vec![sym("tst-bm"), 0, 0, 2],
                vec![sym("bcond"), "ne", ".Lz"],
                vec![sym("sbfm"), 0, 0, 3, 63],
                vec![sym("scvtf-dx"), 0, 0],
                vec![sym("fmov-dd"), 1, 0],
                vec![sym("lbl"), ".Lz"]
            ])
        ],
        vec![
            "a64-pos-w6-rv-str-rx-heap",
            true,
            xav_a64_dump("xfn_w6p17", vec![vec![sym("lbl"), "xfn_w6p17"], vec![sym("str-rx"), 3, 1, 2, 1], vec![sym("ret")]])
        ],
        vec![
            "a64-pos-w6-catch-fn-call",
            true,
            xav_a64_w6_catch_fn("xfn_w6p13", vec![vec![sym("bl"), "rt_b_car"]], None)
        ],
        vec![
            "a64-pos-w6-catch-fn-throw",
            true,
            xav_a64_w6_catch_fn("xfn_w6p14", vec![vec![sym("movz"), 0, 0, 0], vec![sym("mov-rr"), 1, 31], vec![sym("bl"), "rt_b_error"]], None)
        ],
        vec![
            "a64-pos-w6-a8-fused-mv-catch-ret",
            true,
            xav_a64_dump("xfn_w6p12", vec![
                vec![sym("lbl"), "xfn_w6p12"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("ldr-x"), 9, 28, 208],
                vec![sym("cbz"), 9, "rt_unwind_return"],
                vec![sym("movz"), 16, 2, 0],
                vec![sym("str-x"), 16, 28, 216],
                vec![sym("ldr-x"), 16, 9, 8],
                vec![sym("str-x"), 16, 28, 224],
                vec![sym("ldr-x"), 16, 9, 0],
                vec![sym("str-x"), 16, 28, 208],
                vec![sym("ldp-off"), 29, 16, 9, 1],
                vec![sym("mov-rr"), 31, 16],
                vec![sym("ldr-x"), 16, 9, 24],
                vec![sym("br"), 16]
            ])
        ],
        vec![
            "a64-pos-w6-catch-enter-paired-5",
            true,
            xav_a64_dump("xfn_w6p19", vec![
                vec![sym("lbl"), "xfn_w6p19"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 144],
                vec![sym("stp-off"), 20, 19, 29, -3],
                vec![sym("stp-off"), 22, 21, 29, -5],
                vec![sym("stp-off"), 24, 23, 29, -7],
                vec![sym("stur-x"), 25, 29, -72],
                vec![sym("stp-d-off"), 9, 8, 29, -11],
                vec![sym("stp-d-off"), 11, 10, 29, -13],
                vec![sym("stp-d-off"), 13, 12, 29, -15],
                vec![sym("stp-d-off"), 15, 14, 29, -17],
                vec![sym("ldr-x"), 1, 28, 208],
                vec![sym("cbz"), 1, ".Lz"],
                vec![sym("add-i"), 2, 1, 32],
                vec![sym("add-i12"), 0, 28, 15],
                vec![sym("add-i"), 0, 0, 1952],
                vec![sym("cmp-r"), 2, 0],
                vec![sym("bcond"), "cs", "rt_err_catch_depth"],
                vec![sym("b"), ".Lg"],
                vec![sym("lbl"), ".Lz"],
                vec![sym("add-i12"), 2, 28, 2],
                vec![sym("add-i"), 2, 2, 512],
                vec![sym("lbl"), ".Lg"],
                vec![sym("stp-off"), 1, 29, 2, 0],
                vec![sym("mov-rr"), 0, 31],
                vec![sym("adr-lbl"), 16, ".Lh"],
                vec![sym("stp-off"), 0, 16, 2, 2],
                vec![sym("str-x"), 2, 28, 208],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("bl"), "rt_b_car"],
                vec![sym("ldr-x"), 16, 28, 208],
                vec![sym("ldr-x"), 16, 16, 0],
                vec![sym("str-x"), 16, 28, 208],
                vec![sym("b"), ".Ld"],
                vec![sym("lbl"), ".Lh"],
                vec![sym("ldp-off"), 20, 19, 29, -3],
                vec![sym("ldp-off"), 22, 21, 29, -5],
                vec![sym("ldp-off"), 24, 23, 29, -7],
                vec![sym("ldur-x"), 25, 29, -72],
                vec![sym("ldp-d-off"), 9, 8, 29, -11],
                vec![sym("ldp-d-off"), 11, 10, 29, -13],
                vec![sym("ldp-d-off"), 13, 12, 29, -15],
                vec![sym("ldp-d-off"), 15, 14, 29, -17],
                vec![sym("lbl"), ".Ld"],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-vec-sub-bitwise-ishld",
            true,
            xav_a64_dump("xfn_w7p1", vec![
                vec![sym("lbl"), "xfn_w7p1"],
                vec![sym("v-sub"), sym("d2"), 0, 1, 2],
                vec![sym("v-fsub"), sym("d2"), 3, 0, 1],
                vec![sym("v-fsub"), sym("s4"), 4, 2, 3],
                vec![sym("v-and"), sym("b16"), 5, 0, 1],
                vec![sym("v-eor"), sym("b16"), 6, 5, 2],
                vec![sym("v-eor"), 7, 6, 3],
                vec![sym("dmb-ishld")],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-vec-sub-d8-save-restore",
            true,
            xav_a64_dump("xfn_w7p2", vec![
                vec![sym("lbl"), "xfn_w7p2"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("str-q"), 8, 31, 0],
                vec![sym("v-fsub"), sym("d2"), 8, 0, 1],
                vec![sym("v-eor"), 8, 8, 2],
                vec![sym("ldr-q"), 8, 31, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ],
        vec![
            "a64-pos-cmp-ne-fallthrough-staged-err",
            true,
            xav_a64_dump("xfn_a64_ne_ub1", vec![
                vec![sym("lbl"), "xfn_a64_ne_ub1"],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("movz"), 16, 7, 0],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("cmp-i"), 0, 1],
                vec![sym("bcond"), "ne", ".Lskip"],
                vec![sym("sub-i"), 1, 29, 16],
                vec![sym("bl"), "rt_b_error"],
                vec![sym("lbl"), ".Lskip"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ])
        ]
    ]
}

/// Negative AArch64 MIR fixtures for v-sub/v-fsub/v-and/v-eor operand validation, d8..d15 saves, and fsa-m taint.
// local
fn xav_a64_neg_vec_cases() -> Vec<Val> {
    vec![
        vec![
            "a64-neg-v-fsub-bad-arr",
            None,
            xav_a64_dump("xfn_w7n1", vec![vec![sym("lbl"), "xfn_w7n1"], vec![sym("v-fsub"), sym("b16"), 0, 1, 2], vec![sym("ret")]]),
            "invalid NEON 3-reg"
        ],
        vec![
            "a64-neg-v-and-bad-arr",
            None,
            xav_a64_dump("xfn_w7n2", vec![vec![sym("lbl"), "xfn_w7n2"], vec![sym("v-and"), sym("s4"), 0, 1, 2], vec![sym("ret")]]),
            "invalid NEON 3-reg"
        ],
        vec![
            "a64-neg-v-eor-bad-arr",
            None,
            xav_a64_dump("xfn_w7n3", vec![vec![sym("lbl"), "xfn_w7n3"], vec![sym("v-eor"), sym("d2"), 0, 1, 2], vec![sym("ret")]]),
            "invalid NEON v-eor"
        ],
        vec![
            "a64-neg-v-eor-4arg-bad-reg",
            None,
            xav_a64_dump("xfn_w7n4", vec![vec![sym("lbl"), "xfn_w7n4"], vec![sym("v-eor"), 32, 0, 1], vec![sym("ret")]]),
            "invalid NEON v-eor"
        ],
        vec![
            "a64-neg-v-sub-bad-reg",
            None,
            xav_a64_dump("xfn_w7n5", vec![vec![sym("lbl"), "xfn_w7n5"], vec![sym("v-sub"), sym("d2"), 32, 0, 1], vec![sym("ret")]]),
            "invalid NEON 3-reg"
        ],
        vec![
            "a64-neg-v-fsub-d8-clobber",
            None,
            xav_a64_dump("xfn_w7n6", vec![vec![sym("lbl"), "xfn_w7n6"], vec![sym("v-fsub"), sym("d2"), 8, 0, 1], vec![sym("ret")]]),
            "callee-saved"
        ],
        vec![
            "a64-neg-v-sub-d9-clobber",
            None,
            xav_a64_dump("xfn_w7n7", vec![vec![sym("lbl"), "xfn_w7n7"], vec![sym("v-sub"), sym("s4"), 9, 0, 1], vec![sym("ret")]]),
            "callee-saved"
        ],
        vec![
            "a64-neg-v-and-d10-clobber",
            None,
            xav_a64_dump("xfn_w7n8", vec![vec![sym("lbl"), "xfn_w7n8"], vec![sym("v-and"), sym("b16"), 10, 0, 1], vec![sym("ret")]]),
            "callee-saved"
        ],
        vec![
            "a64-neg-v-eor-5arg-d11-clobber",
            None,
            xav_a64_dump("xfn_w7n9", vec![vec![sym("lbl"), "xfn_w7n9"], vec![sym("v-eor"), sym("b16"), 11, 0, 1], vec![sym("ret")]]),
            "callee-saved"
        ],
        vec![
            "a64-neg-v-eor-4arg-d12-clobber",
            None,
            xav_a64_dump("xfn_w7n10", vec![vec![sym("lbl"), "xfn_w7n10"], vec![sym("v-eor"), 12, 0, 1], vec![sym("ret")]]),
            "callee-saved"
        ],
        vec![
            "a64-neg-v-eor-4arg-fsa-launder",
            None,
            xav_a64_dump("xfn_w7n11", vec![
                vec![sym("lbl"), "xfn_w7n11"],
                vec![sym("adr-lbl"), 0, "xglb_secret"],
                vec![sym("fmov-dx"), 0, 0],
                vec![sym("v-eor"), 1, 0, 2],
                vec![sym("fmov-xd"), 3, 1],
                vec![sym("str-x"), 4, 3, 0],
                vec![sym("ret")]
            ]),
            "static code/data label"
        ]
    ]
}

/// Positive AArch64 fixtures for R1074: jump-table `mov-rr` copy `ubnd`, GC stack-slot in-place `and-bm` tag-tests,
/// and callee-saved `x19` `k48` discriminant propagation across `bl`.
pub fn xav_a64_pos_r1074_cases() -> Vec<Val> {
    let sink = vec![
        vec![sym("lbl"), "xfn_r1074s"],
        vec![sym("movz"), 5, 7, 0],
        vec![sym("stur-x"), 5, 0, -2],
        vec![sym("movz"), 0, 7, 0],
        vec![sym("ret")]
    ];
    let hlp = vec![vec![sym("lbl"), "xfn_r1074h"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]];
    vec![
        vec![
            "a64-pos-r1074-jtbl-mov-rr-copy-ubnd",
            None,
            xav_a64_jtbl_dump("xfn_r1074jp", vec![
                vec![sym("lbl"), "xfn_r1074jp"],
                vec![sym("sbfm"), 16, 0, 3, 63],
                vec![sym("mov-rr"), 17, 16],
                vec![sym("cmp-i"), 16, 2],
                vec![sym("bcond"), "cs", "xjtd_r1074"],
                vec![sym("adr-lbl"), 16, "xjtbl_r1074"],
                vec![sym("ldr-rx"), 16, 16, 17, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_r1074"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("ret")],
                vec![sym("lbl"), "xjtd_r1074"],
                vec![sym("movz"), 0, 15, 0],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_r1074", "xjta_r1074", "xjtd_r1074"]])
        ],
        vec![
            "a64-pos-r1074-gc-slot-andbm-cbnz",
            None,
            xav_a64_csp_t_dump(
                "xfn_r1074gp1",
                2,
                vec![
                    vec![sym("lbl"), "xfn_r1074gp1"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("movz"), 16, 2, 0],
                    vec![sym("stp-off"), 19, 16, 29, -2],
                    vec![sym("stur-x"), 0, 29, -24],
                    vec![sym("ldur-x"), 6, 29, -24],
                    vec![sym("and-bm"), 6, 6, 0, 2],
                    vec![sym("cbnz"), 6, ".Lno"],
                    vec![sym("ldur-x"), 0, 29, -24],
                    vec![sym("ubfm"), 2, 0, 62, 61],
                    vec![sym("stur-x"), 2, 29, -24],
                    vec![sym("bl"), "rt_b_cons"],
                    vec![sym("lbl"), ".Lno"],
                    vec![sym("ldur-x"), 19, 29, -16],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r1074-gc-slot-andbm-cmp-bne",
            None,
            xav_a64_csp_t_dump(
                "xfn_r1074gp2",
                2,
                vec![
                    vec![sym("lbl"), "xfn_r1074gp2"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("movz"), 16, 2, 0],
                    vec![sym("stp-off"), 19, 16, 29, -2],
                    vec![sym("stur-x"), 0, 29, -24],
                    vec![sym("ldur-x"), 6, 29, -24],
                    vec![sym("and-bm"), 6, 6, 0, 2],
                    vec![sym("cmp-i"), 6, 0],
                    vec![sym("bcond"), "ne", ".Lno"],
                    vec![sym("ldur-x"), 0, 29, -24],
                    vec![sym("ubfm"), 2, 0, 62, 61],
                    vec![sym("stur-x"), 2, 29, -24],
                    vec![sym("bl"), "rt_b_cons"],
                    vec![sym("lbl"), ".Lno"],
                    vec![sym("ldur-x"), 19, 29, -16],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            )
        ],
        vec![
            "a64-pos-r1074-sa-find-k48-x19-bl",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r1074kp",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r1074kp"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_r1074kg"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_r1074s"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r1074kg",
                        1,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r1074kg"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("movz"), 16, 1, 0],
                            vec![sym("stp-off"), 19, 16, 29, -2],
                            vec![sym("cbz"), 0, ".Lok"],
                            vec![sym("movz"), 19, 12104, 0],
                            vec![sym("movk"), 19, 341, 1],
                            vec![sym("bl"), "xfn_r1074h"],
                            vec![sym("mov-rr"), 1, 0],
                            vec![sym("mov-rr"), 0, 19],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldur-x"), 19, 29, -16],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_r1074h", 0, 32, true, hlp],
                    vec!["xfn_r1074s", 0, 32, true, sink]
                ]
            ]
        ]
    ]
}

/// Negative AArch64 fixtures for R1074: clobbered/OOB `mov-rr` jump-table copies, clobbered stack-slot/NZCV tag-tests,
/// and caller-saved `x9` or non-GC-safe `x19` `k48` across `bl`.
pub fn xav_a64_neg_r1074_cases() -> Vec<Val> {
    let sink = vec![
        vec![sym("lbl"), "xfn_r1074sn"],
        vec![sym("movz"), 5, 7, 0],
        vec![sym("stur-x"), 5, 0, -2],
        vec![sym("movz"), 0, 7, 0],
        vec![sym("ret")]
    ];
    let hlp = vec![vec![sym("lbl"), "xfn_r1074hn"], vec![sym("adr-lbl-add"), 0, "xstr_7", 2], vec![sym("ret")]];
    vec![
        vec![
            "a64-neg-r1074-jtbl-mov-rr-clob",
            None,
            xav_a64_jtbl_dump("xfn_r1074jn1", vec![
                vec![sym("lbl"), "xfn_r1074jn1"],
                vec![sym("sbfm"), 16, 0, 3, 63],
                vec![sym("mov-rr"), 17, 16],
                vec![sym("add-i"), 17, 17, 1],
                vec![sym("cmp-i"), 16, 2],
                vec![sym("bcond"), "cs", "xjtd_r1074n1"],
                vec![sym("adr-lbl"), 16, "xjtbl_r1074n1"],
                vec![sym("ldr-rx"), 16, 16, 17, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_r1074n1"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("ret")],
                vec![sym("lbl"), "xjtd_r1074n1"],
                vec![sym("movz"), 0, 15, 0],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_r1074n1", "xjta_r1074n1", "xjtd_r1074n1"]]),
            "not proven in [0, 2)"
        ],
        vec![
            "a64-neg-r1074-jtbl-mov-rr-oob",
            None,
            xav_a64_jtbl_dump("xfn_r1074jn2", vec![
                vec![sym("lbl"), "xfn_r1074jn2"],
                vec![sym("sbfm"), 16, 0, 3, 63],
                vec![sym("mov-rr"), 17, 16],
                vec![sym("cmp-i"), 16, 3],
                vec![sym("bcond"), "cs", "xjtd_r1074n2"],
                vec![sym("adr-lbl"), 16, "xjtbl_r1074n2"],
                vec![sym("ldr-rx"), 16, 16, 17, 1],
                vec![sym("br"), 16],
                vec![sym("lbl"), "xjta_r1074n2"],
                vec![sym("movz"), 0, 7, 0],
                vec![sym("ret")],
                vec![sym("lbl"), "xjtd_r1074n2"],
                vec![sym("movz"), 0, 15, 0],
                vec![sym("ret")]
            ], vec![vec!["xjtbl_r1074n2", "xjta_r1074n2", "xjtd_r1074n2"]]),
            "exceeds table span 2"
        ],
        vec![
            "a64-neg-r1074-gc-slot-andbm-clob-slot",
            None,
            xav_a64_csp_t_dump(
                "xfn_r1074gn1",
                2,
                vec![
                    vec![sym("lbl"), "xfn_r1074gn1"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("movz"), 16, 2, 0],
                    vec![sym("stp-off"), 19, 16, 29, -2],
                    vec![sym("stur-x"), 0, 29, -24],
                    vec![sym("ldur-x"), 6, 29, -24],
                    vec![sym("and-bm"), 6, 6, 0, 2],
                    vec![sym("stur-x"), 1, 29, -24],
                    vec![sym("cbnz"), 6, ".Lno"],
                    vec![sym("ldur-x"), 0, 29, -24],
                    vec![sym("ubfm"), 2, 0, 62, 61],
                    vec![sym("stur-x"), 2, 29, -24],
                    vec![sym("bl"), "rt_b_cons"],
                    vec![sym("lbl"), ".Lno"],
                    vec![sym("ldur-x"), 19, 29, -16],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "R1 violation"
        ],
        vec![
            "a64-neg-r1074-gc-slot-andbm-clob-flags",
            None,
            xav_a64_csp_t_dump(
                "xfn_r1074gn2",
                2,
                vec![
                    vec![sym("lbl"), "xfn_r1074gn2"],
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("sub-i"), 31, 31, 32],
                    vec![sym("movz"), 16, 2, 0],
                    vec![sym("stp-off"), 19, 16, 29, -2],
                    vec![sym("stur-x"), 0, 29, -24],
                    vec![sym("ldur-x"), 6, 29, -24],
                    vec![sym("and-bm"), 6, 6, 0, 2],
                    vec![sym("cmp-i"), 6, 0],
                    vec![sym("cmp-i"), 1, 0],
                    vec![sym("bcond"), "ne", ".Lno"],
                    vec![sym("ldur-x"), 0, 29, -24],
                    vec![sym("ubfm"), 2, 0, 62, 61],
                    vec![sym("stur-x"), 2, 29, -24],
                    vec![sym("bl"), "rt_b_cons"],
                    vec![sym("lbl"), ".Lno"],
                    vec![sym("ldur-x"), 19, 29, -16],
                    vec![sym("mov-rr"), 31, 29],
                    vec![sym("ldp-post"), 29, 30, 31, 2],
                    vec![sym("ret")]
                ]
            ),
            "R1 violation"
        ],
        vec![
            "a64-neg-r1074-sa-find-k48-x9-bl",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r1074kn1",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r1074kn1"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_r1074kg1"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_r1074sn"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r1074kg1",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r1074kg1"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("cbz"), 0, ".Lok"],
                            vec![sym("movz"), 9, 12104, 0],
                            vec![sym("movk"), 9, 341, 1],
                            vec![sym("bl"), "xfn_r1074hn"],
                            vec![sym("mov-rr"), 1, 0],
                            vec![sym("mov-rr"), 0, 9],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_r1074hn", 0, 32, true, hlp],
                    vec!["xfn_r1074sn", 0, 32, true, sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
        ],
        vec![
            "a64-neg-r1074-sa-find-k48-x19-tag1-bl",
            true,
            vec![
                sym("xa-air-a64-mir-dump"),
                "a64-test",
                None,
                None,
                vec![
                    vec![
                        "xfn_r1074kn2",
                        0,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r1074kn2"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("str-x"), 31, 28, 224],
                            vec![sym("bl"), "xfn_r1074kg2"],
                            vec![sym("ldp-off"), 17, 16, 28, 27],
                            vec![sym("cmp-r"), 16, 29],
                            vec![sym("movz"), 16, 7, 0],
                            vec![sym("ccmp-i"), 17, 1, 4, "eq"],
                            vec![sym("csel"), 1, 1, 16, "gt"],
                            vec![sym("movz"), 16, 12096, 0],
                            vec![sym("movk"), 16, 341, 1],
                            vec![sym("cmp-r"), 0, 16],
                            vec![sym("bcond"), "ne", ".Lskip"],
                            vec![sym("mov-rr"), 0, 1],
                            vec![sym("bl"), "xfn_r1074sn"],
                            vec![sym("lbl"), ".Lskip"],
                            vec![sym("movz"), 0, 7, 0],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        "xfn_r1074kg2",
                        1,
                        32,
                        true,
                        vec![
                            vec![sym("lbl"), "xfn_r1074kg2"],
                            vec![sym("stp-pre"), 29, 30, 31, -2],
                            vec![sym("mov-rr"), 29, 31],
                            vec![sym("sub-i"), 31, 31, 16],
                            vec![sym("movz"), 16, 1, 0],
                            vec![sym("stp-off"), 19, 16, 29, -2],
                            vec![sym("cbz"), 0, ".Lok"],
                            vec![sym("movz"), 19, 12105, 0],
                            vec![sym("movk"), 19, 341, 1],
                            vec![sym("bl"), "xfn_r1074hn"],
                            vec![sym("mov-rr"), 1, 0],
                            vec![sym("mov-rr"), 0, 19],
                            vec![sym("b"), ".Ltm"],
                            vec![sym("lbl"), ".Lok"],
                            vec![sym("movz"), 0, 12096, 0],
                            vec![sym("movk"), 0, 341, 1],
                            vec![sym("movz"), 1, 7, 0],
                            vec![sym("lbl"), ".Ltm"],
                            vec![sym("movz"), 16, 2, 0],
                            vec![sym("str-x"), 16, 28, 216],
                            vec![sym("ldr-x"), 16, 29, 0],
                            vec![sym("str-x"), 16, 28, 224],
                            vec![sym("ldur-x"), 19, 29, -16],
                            vec![sym("mov-rr"), 31, 29],
                            vec![sym("ldp-post"), 29, 30, 31, 2],
                            vec![sym("ret")]
                        ]
                    ],
                    vec!["xfn_r1074hn", 0, 32, true, hlp],
                    vec!["xfn_r1074sn", 0, 32, true, sink]
                ]
            ],
            "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
        ]
    ]
}

