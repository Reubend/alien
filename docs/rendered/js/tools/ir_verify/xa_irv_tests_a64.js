// [Alien pure view (js) | 30 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Build a 5-element AArch64 MIR dump fixture (no jump-table metadata). */
// local
/** @param {string} fname @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavA64Dump(fname, insts) {
  return [sym("xa-air-a64-mir-dump"), "a64-test", null, null, [[fname, 0n, 32n, true, insts]]];
}

/** Build a two-function AArch64 MIR dump fixture (a verified sibling entry `xfn_w6sib` for tail-guard / closure targets). */
// local
/** @param {string} fname @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavA64Dump2(fname, insts) {
  return [
    sym("xa-air-a64-mir-dump"),
    "a64-test",
    null,
    null,
    [
      [fname, 0n, 32n, true, insts],
      ["xfn_w6sib", 0n, 32n, true, [[sym("lbl"), "xfn_w6sib"], [sym("ret")]]]
    ]
  ];
}

/** Build a 6-element AArch64 MIR dump fixture with explicit ordered jump-table metadata. */
// local
/** @param {string} fname @param {readonly unknown[]} insts @param {readonly unknown[]} jtbls @returns {readonly unknown[]} */
function xavA64JtblDump(fname, insts, jtbls) {
  return [sym("xa-air-a64-mir-dump"), "a64-test", null, null, [[fname, 0n, 32n, true, insts, jtbls]]];
}

/** Drive the shared ACR policy through the AArch64 verifier's direct call path. */
// local
/** @param {string} tgt @returns {readonly unknown[]} */
function xavA64AcrCall(tgt) {
  return xavA64Dump("xfn_a64_acr_policy", append(
    [
      [sym("lbl"), "xfn_a64_acr_policy"],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n]
    ],
    cons(
      [sym("bl"), tgt],
      [[sym("mov-rr"), 31n, 29n], [sym("ldp-post"), 29n, 30n, 31n, 2n], [sym("ret")]]
    )
  ));
}

/** Check AArch64 label admission only. The shared policy test asserts the arity table separately. */
// local
/** @param {readonly [string, bigint][]} specs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64AcrPos(specs, acc) {
  if ((specs === null)) {
    return acc;
  } else {
    const tgt = head(head(specs));
    return xavA64AcrPos(tail(specs), cons([("a64-acr-public-" + tgt), null, xavA64AcrCall(tgt)], acc));
  }
}

/** Check that AArch64 cannot call the same internal labels rejected on x86-64. */
// local
/** @param {readonly string[]} targets @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64AcrNeg(targets, acc) {
  if ((targets === null)) {
    return acc;
  } else {
    const tgt = head(targets);
    return xavA64AcrNeg(tail(targets), cons(
      [
        ("a64-acr-internal-" + tgt),
        null,
        xavA64AcrCall(tgt),
        ("non-user-callable runtime routine: " + tgt)
      ],
      acc
    ));
  }
}

/** Positive AArch64 MIR fixtures `(name strict-also-p dump)`. */
// local
/** @returns {readonly unknown[]} */
function xavA64PosCases() {
  return [
    [
      "a64-pos-frameless-leaf",
      true,
      xavA64Dump("xfn_a64p1", [[sym("lbl"), "xfn_a64p1"], [sym("add-i"), 0n, 0n, 8n], [sym("dmb-ish")], [sym("ret")]])
    ],
    [
      "a64-pos-framed-cs-call",
      true,
      xavA64Dump("xfn_a64p2", [
        [sym("lbl"), "xfn_a64p2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("movz"), 16n, 2n, 0n],
        [sym("stur-x"), 16n, 29n, -8n],
        [sym("stp-off"), 20n, 19n, 29n, -3n],
        [sym("mov-rr"), 19n, 0n],
        [sym("mov-rr"), 20n, 1n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldp-off"), 20n, 19n, 29n, -3n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-jtbl-cmp-cs",
      true,
      xavA64JtblDump("xfn_a64p3", [
        [sym("lbl"), "xfn_a64p3"],
        [sym("cmp-i"), 0n, 2n],
        [sym("bcond"), "cs", "xjtd_p3"],
        [sym("adr-lbl"), 16n, "xjtbl_p3"],
        [sym("ldr-rx"), 16n, 16n, 0n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_p3"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")],
        [sym("lbl"), "xjtd_p3"],
        [sym("movz"), 0n, 15n, 0n],
        [sym("ret")]
      ], [["xjtbl_p3", "xjta_p3", "xjtd_p3"]])
    ],
    [
      "a64-pos-jtbl-and-bm",
      true,
      xavA64JtblDump("xfn_a64p4", [
        [sym("lbl"), "xfn_a64p4"],
        [sym("and-bm"), 1n, 0n, 0n, 1n],
        [sym("adr-lbl"), 16n, "xjtbl_p4"],
        [sym("ldr-rx"), 16n, 16n, 1n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_p4"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")],
        [sym("lbl"), "xjtd_p4"],
        [sym("movz"), 0n, 15n, 0n],
        [sym("ret")]
      ], [["xjtbl_p4", "xjta_p4", "xjtd_p4", "xjtd_p4", "xjtd_p4"]])
    ],
    [
      "a64-pos-heap-bump-alloc",
      true,
      xavA64Dump("xfn_a64p5", [
        [sym("lbl"), "xfn_a64p5"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("add-i"), 16n, 27n, 24n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Lslow"],
        [sym("mov-rr"), 0n, 27n],
        [sym("mov-rr"), 27n, 16n],
        [sym("b"), ".Ldone"],
        [sym("lbl"), ".Lslow"],
        [sym("movz"), 0n, 24n, 0n],
        [sym("bl"), "rt_alloc"],
        [sym("lbl"), ".Ldone"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-verified-clo-blr",
      true,
      xavA64Dump("xfn_a64p6", [
        [sym("lbl"), "xfn_a64p6"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", ".Lslow"],
        [sym("mov-rr"), 9n, 0n],
        [sym("ldur-x"), 16n, 9n, 4n],
        [sym("blr"), 16n],
        [sym("b"), ".Ldone"],
        [sym("lbl"), ".Lslow"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("lbl"), ".Ldone"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-strict-pure-clo",
      true,
      xavA64Dump("xfn_a64p7", [[sym("lbl"), "xfn_a64p7"], [sym("adr-lbl-add"), 0n, "rt_clo_car", 4n], [sym("ret")]])
    ],
    [
      "a64-pos-tierA-ffi",
      null,
      xavA64Dump("xfn_a64p8", [
        [sym("lbl"), "xfn_a64p8"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("bl"), "rt_ffi_read_u8"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-strict-u64-helpers",
      true,
      xavA64Dump("xfn_a64p9", [
        [sym("lbl"), "xfn_a64p9"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("bl"), "rt_w1d_val_to_low_u64"],
        [sym("bl"), "rt_w1d_u64_to_val"],
        [sym("adr-lbl-add"), 0n, "rt_clo_u64_add", 4n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ]
  ];
}

/** Negative AArch64 MIR fixtures group 1: privileged/system ops, standalone brk, x18, and unvalidated br/blr. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegPrivCases() {
  return [
    [
      "a64-neg-priv-svc",
      null,
      xavA64Dump("xfn_a64n1", [[sym("lbl"), "xfn_a64n1"], [sym("movz"), 8n, 93n, 0n], [sym("svc"), 0n], [sym("ret")]]),
      "forbidden privileged/system instruction: svc"
    ],
    [
      "a64-neg-priv-hvc",
      true,
      xavA64Dump("xfn_a64n2", [[sym("lbl"), "xfn_a64n2"], [sym("hvc"), 0n], [sym("ret")]]),
      "forbidden privileged/system instruction under --strict-unpriv: hvc"
    ],
    [
      "a64-neg-priv-smc",
      true,
      xavA64Dump("xfn_a64n3", [[sym("lbl"), "xfn_a64n3"], [sym("smc"), 0n], [sym("ret")]]),
      "forbidden privileged/system instruction under --strict-unpriv: smc"
    ],
    [
      "a64-neg-priv-msr-tpidr",
      null,
      xavA64Dump("xfn_a64n4", [[sym("lbl"), "xfn_a64n4"], [sym("msr-tpidr"), 0n], [sym("ret")]]),
      "forbidden privileged/system instruction: msr-tpidr"
    ],
    [
      "a64-neg-priv-mrs-tpidr",
      null,
      xavA64Dump("xfn_a64n5", [[sym("lbl"), "xfn_a64n5"], [sym("mrs-tpidr"), 0n], [sym("ret")]]),
      "forbidden privileged/system instruction: mrs-tpidr"
    ],
    [
      "a64-neg-priv-dc-cvau",
      null,
      xavA64Dump("xfn_a64n6", [[sym("lbl"), "xfn_a64n6"], [sym("dc-cvau"), 0n], [sym("ret")]]),
      "forbidden privileged/system instruction: dc-cvau"
    ],
    [
      "a64-neg-standalone-brk",
      null,
      xavA64Dump("xfn_a64n7", [[sym("lbl"), "xfn_a64n7"], [sym("brk"), 0n], [sym("ret")]]),
      "forbidden standalone brk"
    ],
    [
      "a64-neg-write-x18",
      null,
      xavA64Dump("xfn_a64n8", [[sym("lbl"), "xfn_a64n8"], [sym("movz"), 18n, 1n, 0n], [sym("ret")]]),
      "forbidden write to platform register x18"
    ],
    [
      "a64-neg-unvalidated-br",
      null,
      xavA64Dump("xfn_a64n9", [[sym("lbl"), "xfn_a64n9"], [sym("br"), 0n]]),
      "unvalidated indirect branch br x0"
    ],
    [
      "a64-neg-unvalidated-blr",
      null,
      xavA64Dump("xfn_a64n10", [
        [sym("lbl"), "xfn_a64n10"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("blr"), 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unvalidated indirect call blr x0"
    ],
    [
      "a64-neg-d4a-mrs-disallowed-sysreg",
      null,
      xavA64Dump("xfn_a64n11", [[sym("lbl"), "xfn_a64n11"], [sym("mrs-sysreg"), 0n, 16512n], [sym("ret")]]),
      "disallowed mrs-sysreg encoding: 16512"
    ],
    [
      "a64-neg-d4a-msr-readonly-sysreg",
      null,
      xavA64Dump("xfn_a64n12", [[sym("lbl"), "xfn_a64n12"], [sym("msr-sysreg"), 0n, 22816n], [sym("ret")]]),
      "disallowed msr-sysreg encoding: 22816"
    ],
    [
      "a64-neg-d4a-msr-from-x28",
      null,
      xavA64Dump("xfn_a64n13", [[sym("lbl"), "xfn_a64n13"], [sym("msr-sysreg"), 28n, 24345n], [sym("ret")]]),
      "forbidden msr-sysreg from x28"
    ]
  ];
}

/** Negative AArch64 MIR fixtures group 2: stack alignment, frame pairing, below-SP writes, x29/x30 & callee-saved. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegFrameCases() {
  return [
    [
      "a64-neg-unaligned-sp",
      null,
      xavA64Dump("xfn_a64n11", [
        [sym("lbl"), "xfn_a64n11"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 8n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unaligned stack pointer sp"
    ],
    [
      "a64-neg-write-below-sp",
      null,
      xavA64Dump("xfn_a64n12", [[sym("lbl"), "xfn_a64n12"], [sym("stur-x"), 0n, 31n, -8n], [sym("ret")]]),
      "write below stack pointer sp"
    ],
    [
      "a64-neg-x29-clobber-saved-lr",
      null,
      xavA64Dump("xfn_a64n13", [
        [sym("lbl"), "xfn_a64n13"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stur-x"), 0n, 29n, 8n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "overwrites saved x29/x30"
    ],
    [
      "a64-neg-x29-below-sp",
      null,
      xavA64Dump("xfn_a64n14", [
        [sym("lbl"), "xfn_a64n14"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stur-x"), 0n, 29n, -32n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "write below stack pointer sp"
    ],
    [
      "a64-neg-corrupt-x29",
      null,
      xavA64Dump("xfn_a64n15", [[sym("lbl"), "xfn_a64n15"], [sym("movz"), 29n, 0n, 0n], [sym("ret")]]),
      "corrupted frame pointer x29"
    ],
    [
      "a64-neg-corrupt-x30",
      null,
      xavA64Dump("xfn_a64n16", [[sym("lbl"), "xfn_a64n16"], [sym("movz"), 30n, 0n, 0n], [sym("ret")]]),
      "corrupted link register x30"
    ],
    [
      "a64-neg-unbalanced-ret",
      null,
      xavA64Dump("xfn_a64n17", [
        [sym("lbl"), "xfn_a64n17"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("ret")]
      ]),
      "unbalanced x29/x30 frame"
    ],
    [
      "a64-neg-call-unsaved-x30",
      null,
      xavA64Dump("xfn_a64n18", [[sym("lbl"), "xfn_a64n18"], [sym("bl"), "rt_b_cons"], [sym("ret")]]),
      "clobbers unsaved link register x30"
    ],
    [
      "a64-neg-unrestored-x19",
      null,
      xavA64Dump("xfn_a64n19", [
        [sym("lbl"), "xfn_a64n19"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("movz"), 19n, 42n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register"
    ]
  ];
}

/** Negative AArch64 MIR fixtures group 3: heap/TC integrity (x26/x27/x28), Tier A/B call policy, and branches/jtbls. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegPolicyCases() {
  return [
    [
      "a64-neg-clobber-x28",
      null,
      xavA64Dump("xfn_a64n20", [[sym("lbl"), "xfn_a64n20"], [sym("movz"), 28n, 0n, 0n], [sym("ret")]]),
      "forbidden modification of TC register x28"
    ],
    [
      "a64-neg-private-tc-store",
      null,
      xavA64Dump("xfn_a64n21", [[sym("lbl"), "xfn_a64n21"], [sym("str-x"), 0n, 28n, 504n], [sym("ret")]]),
      "forbidden write to private TC slot [x28 + 504]"
    ],
    [
      "a64-neg-clobber-x26",
      null,
      xavA64Dump("xfn_a64n22", [[sym("lbl"), "xfn_a64n22"], [sym("movz"), 26n, 0n, 0n], [sym("ret")]]),
      "forbidden modification of heap-limit register x26"
    ],
    [
      "a64-neg-corrupt-x27",
      null,
      xavA64Dump("xfn_a64n23", [[sym("lbl"), "xfn_a64n23"], [sym("movz"), 27n, 0n, 0n], [sym("ret")]]),
      "corrupted heap pointer x27"
    ],
    [
      "a64-neg-unaligned-x27",
      null,
      xavA64Dump("xfn_a64n24", [[sym("lbl"), "xfn_a64n24"], [sym("add-i"), 27n, 27n, 3n], [sym("ret")]]),
      "unaligned or non-positive heap pointer bump on x27"
    ],
    [
      "a64-neg-unguarded-x27-mov",
      null,
      xavA64Dump("xfn_a64n25", [[sym("lbl"), "xfn_a64n25"], [sym("add-i"), 16n, 27n, 24n], [sym("mov-rr"), 27n, 16n], [sym("ret")]]),
      "corrupted heap pointer x27"
    ],
    [
      "a64-neg-call-rt-pal",
      null,
      xavA64Dump("xfn_a64n26", [
        [sym("lbl"), "xfn_a64n26"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("bl"), "rt_pal_mprotect"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "non-user-callable runtime routine: rt_pal_mprotect"
    ],
    [
      "a64-neg-call-rt-gc-run",
      null,
      xavA64Dump("xfn_a64n27", [
        [sym("lbl"), "xfn_a64n27"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("bl"), "rt_gc_run"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "non-user-callable runtime routine: rt_gc_run"
    ],
    [
      "a64-neg-strict-write-file",
      true,
      xavA64Dump("xfn_a64n28", [
        [sym("lbl"), "xfn_a64n28"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("bl"), "rt_b_write_file"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file"
    ],
    [
      "a64-neg-strict-ffi",
      true,
      xavA64Dump("xfn_a64n29", [
        [sym("lbl"), "xfn_a64n29"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("bl"), "rt_ffi_read_u8"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8"
    ],
    [
      "a64-neg-strict-clo-write",
      true,
      xavA64Dump("xfn_a64n30", [[sym("lbl"), "xfn_a64n30"], [sym("adr-lbl-add"), 0n, "rt_clo_write_file", 4n], [sym("ret")]]),
      "forbidden adr-lbl of effectful builtin closure under --strict-unpriv: rt_clo_write_file"
    ],
    [
      "a64-neg-strict-cross-unit",
      true,
      xavA64Dump("xfn_a64n31", [
        [sym("lbl"), "xfn_a64n31"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("bl"), "xfn_external_unverified"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden cross-unit call/jump under --strict-unpriv: xfn_external_unverified"
    ],
    [
      "a64-neg-undef-local-br",
      null,
      xavA64Dump("xfn_a64n32", [[sym("lbl"), "xfn_a64n32"], [sym("b"), ".Lmissing_target"]]),
      "branch to undefined local label: .Lmissing_target"
    ],
    [
      "a64-neg-jtbl-oob",
      null,
      xavA64JtblDump("xfn_a64n33", [
        [sym("lbl"), "xfn_a64n33"],
        [sym("cmp-i"), 0n, 3n],
        [sym("bcond"), "cs", "xjtd_n33"],
        [sym("adr-lbl"), 16n, "xjtbl_n33"],
        [sym("ldr-rx"), 16n, 16n, 0n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_n33"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")],
        [sym("lbl"), "xjtd_n33"],
        [sym("movz"), 0n, 15n, 0n],
        [sym("ret")]
      ], [["xjtbl_n33", "xjta_n33", "xjtd_n33"]]),
      "exceeds table span 2"
    ],
    [
      "a64-neg-jtbl-signed-ge",
      null,
      xavA64JtblDump("xfn_a64n34", [
        [sym("lbl"), "xfn_a64n34"],
        [sym("cmp-i"), 0n, 2n],
        [sym("bcond"), "ge", "xjtd_n34"],
        [sym("adr-lbl"), 16n, "xjtbl_n34"],
        [sym("ldr-rx"), 16n, 16n, 0n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_n34"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")],
        [sym("lbl"), "xjtd_n34"],
        [sym("movz"), 0n, 15n, 0n],
        [sym("ret")]
      ], [["xjtbl_n34", "xjta_n34", "xjtd_n34"]]),
      "not proven in [0, 2)"
    ],
    [
      "a64-neg-jtbl-nometa",
      null,
      xavA64Dump("xfn_a64n35", [
        [sym("lbl"), "xfn_a64n35"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("adr-lbl"), 16n, "xjtbl_n35"],
        [sym("ldr-rx"), 16n, 16n, 0n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_n35"],
        [sym("ret")]
      ]),
      "missing jump-table metadata for xjtbl_n35"
    ],
    [
      "a64-neg-fp-copy-clobber-lr",
      null,
      xavA64Dump("xfn_a64n36", [
        [sym("lbl"), "xfn_a64n36"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("add-i"), 17n, 29n, 8n],
        [sym("str-x"), 0n, 17n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "overwrites saved x29/x30"
    ],
    [
      "a64-neg-fp-copy-below-sp",
      null,
      xavA64Dump("xfn_a64n37", [
        [sym("lbl"), "xfn_a64n37"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("sub-i"), 17n, 29n, 512n],
        [sym("str-x"), 0n, 17n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "write below stack pointer sp"
    ],
    [
      "a64-neg-tc-copy-private-store",
      null,
      xavA64Dump("xfn_a64n38", [
        [sym("lbl"), "xfn_a64n38"],
        [sym("add-i"), 17n, 28n, 504n],
        [sym("str-x"), 0n, 17n, 0n],
        [sym("ret")]
      ]),
      "forbidden write to private TC slot [x28 + 504]"
    ],
    [
      "a64-neg-adr-str-rt-global",
      null,
      xavA64Dump("xfn_a64n39", [[sym("lbl"), "xfn_a64n39"], [sym("adr-str-x"), 0n, 17n, "rt_sa_main_tc"], [sym("ret")]]),
      "forbidden adr-str-x to non-global/counter label: rt_sa_main_tc"
    ]
  ];
}

/** Negative AArch64 MIR fixtures group 4: adversarial red-team hardening (C1-C4, H1-H3, M1-M4). */
// local
/** @returns {readonly unknown[]} */
function xavA64NegHardeningCases() {
  return [
    [
      "a64-neg-c1-stp-pre-x28",
      null,
      xavA64Dump("xfn_a64c1a", [[sym("lbl"), "xfn_a64c1a"], [sym("stp-pre"), 0n, 1n, 28n, 8n], [sym("ret")]]),
      "forbidden stp-pre writeback on non-sp base x28"
    ],
    [
      "a64-neg-c1-ldp-post-x28",
      null,
      xavA64Dump("xfn_a64c1b", [[sym("lbl"), "xfn_a64c1b"], [sym("ldp-post"), 0n, 1n, 28n, 2n], [sym("ret")]]),
      "forbidden ldp-post writeback on non-sp base x28"
    ],
    [
      "a64-neg-c2-launder-orr-x28",
      null,
      xavA64Dump("xfn_a64c2a", [
        [sym("lbl"), "xfn_a64c2a"],
        [sym("orr-r"), 0n, 31n, 28n],
        [sym("str-x"), 1n, 0n, 504n],
        [sym("ret")]
      ]),
      "store through unknown-offset frame/TC pointer x0"
    ],
    [
      "a64-neg-c2-launder-add-lsl-x28",
      null,
      xavA64Dump("xfn_a64c2b", [
        [sym("lbl"), "xfn_a64c2b"],
        [sym("movz"), 1n, 0n, 0n],
        [sym("add-r-lsl"), 0n, 28n, 1n, 0n],
        [sym("str-x"), 1n, 0n, 504n],
        [sym("ret")]
      ]),
      "store through unknown-offset frame/TC pointer x0"
    ],
    [
      "a64-neg-c2-launder-csel-x29",
      null,
      xavA64Dump("xfn_a64c2c", [
        [sym("lbl"), "xfn_a64c2c"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("csel"), 0n, 29n, 1n, "eq"],
        [sym("str-x"), 2n, 0n, 8n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "store through unknown-offset frame/TC pointer x0"
    ],
    [
      "a64-neg-c2-launder-fmov-x28",
      null,
      xavA64Dump("xfn_a64c2d", [
        [sym("lbl"), "xfn_a64c2d"],
        [sym("fmov-dx"), 0n, 28n],
        [sym("fmov-xd"), 1n, 0n],
        [sym("str-x"), 2n, 1n, 504n],
        [sym("ret")]
      ]),
      "forbidden move of TC/frame/stack pointer into FP/SIMD"
    ],
    [
      "a64-neg-c2-escape-x28-mem",
      null,
      xavA64Dump("xfn_a64c2e", [[sym("lbl"), "xfn_a64c2e"], [sym("str-x"), 28n, 0n, 0n], [sym("ret")]]),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-c2-tc-base-reload",
      null,
      xavA64Dump("xfn_a64c2f", [
        [sym("lbl"), "xfn_a64c2f"],
        [sym("ldr-x"), 0n, 28n, 0n],
        [sym("str-x"), 1n, 0n, 504n],
        [sym("ret")]
      ]),
      "store through unknown-offset frame/TC pointer x0"
    ],
    [
      "a64-neg-c3-unframed-sp-alias",
      null,
      xavA64Dump("xfn_a64c3", [[sym("lbl"), "xfn_a64c3"], [sym("mov-rr"), 0n, 31n], [sym("stur-x"), 1n, 0n, -16n], [sym("ret")]]),
      "write below stack pointer sp"
    ],
    [
      "a64-neg-c4-onesided-ptr-merge",
      null,
      xavA64Dump("xfn_a64c4", [
        [sym("lbl"), "xfn_a64c4"],
        [sym("cbz"), 1n, ".Lc4_b"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("b"), ".Lc4_m"],
        [sym("lbl"), ".Lc4_b"],
        [sym("mov-rr"), 0n, 28n],
        [sym("lbl"), ".Lc4_m"],
        [sym("str-x"), 2n, 0n, 504n],
        [sym("ret")]
      ]),
      "store through unknown-offset frame/TC pointer x0"
    ],
    [
      "a64-neg-h1-sp-clobber-saved-fp",
      null,
      xavA64Dump("xfn_a64h1a", [
        [sym("lbl"), "xfn_a64h1a"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("str-x"), 0n, 31n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "overwrites saved x29/x30 or caller frame"
    ],
    [
      "a64-neg-h1-sp-clobber-cs-save",
      null,
      xavA64Dump("xfn_a64h1b", [
        [sym("lbl"), "xfn_a64h1b"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stur-x"), 19n, 29n, -16n],
        [sym("movz"), 19n, 99n, 0n],
        [sym("str-x"), 0n, 31n, 0n],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register"
    ],
    [
      "a64-neg-h2-unk-x2-store",
      null,
      xavA64Dump("xfn_a64h2", [[sym("lbl"), "xfn_a64h2"], [sym("orr-r"), 2n, 31n, 28n], [sym("str-x"), 0n, 2n, 0n], [sym("ret")]]),
      "store through unknown-offset frame/TC pointer x2"
    ],
    [
      "a64-neg-h3-flag-sp-escape",
      null,
      xavA64Dump("xfn_a64h3a", [
        [sym("lbl"), "xfn_a64h3a"],
        [sym("ldr-x"), 9n, 28n, 208n],
        [sym("cbz"), 9n, ".Lh3a"],
        [sym("ldr-x"), 29n, 9n, 8n],
        [sym("mov-rr"), 31n, 16n],
        [sym("ret")],
        [sym("lbl"), ".Lh3a"],
        [sym("ret")]
      ]),
      "corrupted frame pointer x29"
    ],
    [
      "a64-neg-h3-fake-unwind-tail",
      null,
      xavA64Dump("xfn_a64h3b", [
        [sym("lbl"), "xfn_a64h3b"],
        [sym("ldr-x"), 29n, 9n, 8n],
        [sym("ldr-x"), 16n, 9n, 16n],
        [sym("mov-rr"), 31n, 16n],
        [sym("ldr-x"), 16n, 9n, 24n],
        [sym("br"), 16n]
      ]),
      "catch unwind tail without verified non-null catch-top in x9"
    ],
    [
      "a64-neg-m1-unchecked-x27-bump",
      null,
      xavA64Dump("xfn_a64m1", [[sym("lbl"), "xfn_a64m1"], [sym("add-i"), 27n, 27n, 16n], [sym("ret")]]),
      "unchecked heap pointer bump on x27 without x26 limit proof"
    ],
    [
      "a64-neg-m3-paciasp",
      null,
      xavA64Dump("xfn_a64m3a", [[sym("lbl"), "xfn_a64m3a"], [sym("paciasp")], [sym("ret")]]),
      "forbidden privileged/system instruction: paciasp"
    ],
    [
      "a64-neg-m3-autiasp",
      null,
      xavA64Dump("xfn_a64m3b", [[sym("lbl"), "xfn_a64m3b"], [sym("autiasp")], [sym("ret")]]),
      "forbidden privileged/system instruction: autiasp"
    ],
    [
      "a64-neg-m3-bti",
      null,
      xavA64Dump("xfn_a64m3c", [[sym("lbl"), "xfn_a64m3c"], [sym("bti")], [sym("ret")]]),
      "forbidden privileged/system instruction: bti"
    ],
    [
      "a64-neg-m3-retaa",
      null,
      xavA64Dump("xfn_a64m3d", [[sym("lbl"), "xfn_a64m3d"], [sym("retaa")]]),
      "forbidden privileged/system instruction: retaa"
    ],
    [
      "a64-neg-m3-braa",
      null,
      xavA64Dump("xfn_a64m3e", [[sym("lbl"), "xfn_a64m3e"], [sym("braa"), 0n, 1n]]),
      "forbidden privileged/system instruction: braa"
    ],
    [
      "a64-neg-m3-dc-zva",
      null,
      xavA64Dump("xfn_a64m3f", [[sym("lbl"), "xfn_a64m3f"], [sym("dc-zva"), 0n], [sym("ret")]]),
      "forbidden privileged/system instruction: dc-zva"
    ],
    [
      "a64-neg-m3-dc-civac",
      true,
      xavA64Dump("xfn_a64m3g", [[sym("lbl"), "xfn_a64m3g"], [sym("dc-civac"), 0n], [sym("ret")]]),
      "forbidden privileged/system instruction under --strict-unpriv: dc-civac"
    ],
    [
      "a64-neg-m3-mrs-cntvct",
      null,
      xavA64Dump("xfn_a64m3h", [[sym("lbl"), "xfn_a64m3h"], [sym("mrs-cntvct"), 0n], [sym("ret")]]),
      "forbidden privileged/system instruction: mrs-cntvct"
    ],
    [
      "a64-neg-m3-sys",
      null,
      xavA64Dump("xfn_a64m3i", [[sym("lbl"), "xfn_a64m3i"], [sym("sys"), 0n, 0n, 0n, 0n], [sym("ret")]]),
      "forbidden privileged/system instruction: sys"
    ],
    [
      "a64-neg-m4-and-bm-sp",
      null,
      xavA64Dump("xfn_a64m4", [[sym("lbl"), "xfn_a64m4"], [sym("and-bm"), 31n, 0n, 0n, 3n], [sym("ret")]]),
      "invalid logical bitmask operand (rd=31 writes sp)"
    ],
    [
      "a64-neg-tc-wide-stp-spill",
      null,
      xavA64Dump("xfn_a64tw", [[sym("lbl"), "xfn_a64tw"], [sym("stp-q-off"), 0n, 1n, 28n, 16n], [sym("ret")]]),
      "forbidden write to private TC slot [x28 + 256]"
    ],
    [
      "a64-neg-clo-self-clobber-and",
      null,
      xavA64Dump("xfn_a64csc", [
        [sym("lbl"), "xfn_a64csc"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("and-bm"), 0n, 0n, 0n, 2n],
        [sym("cmp-i"), 0n, 4n],
        [sym("bcond"), "ne", ".Lbad"],
        [sym("ldur-x"), 16n, 0n, 4n],
        [sym("blr"), 16n],
        [sym("lbl"), ".Lbad"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unvalidated indirect call blr x16"
    ]
  ];
}

/** Negative AArch64 MIR fixtures group 5: Round-2 adversarial fixes (A-1..A-3, B-H1, B-H2). */
// local
/** @returns {readonly unknown[]} */
function xavA64NegRound2Cases() {
  return [
    [
      "a64-neg-a1-crec-merge-launder",
      null,
      xavA64Dump("xfn_a64a1", [
        [sym("lbl"), "xfn_a64a1"],
        [sym("cbz"), 1n, ".La1_b"],
        [sym("movz"), 17n, 8704n, 0n],
        [sym("add-r"), 2n, 28n, 17n],
        [sym("b"), ".La1_m"],
        [sym("lbl"), ".La1_b"],
        [sym("movz"), 2n, 0n, 0n],
        [sym("lbl"), ".La1_m"],
        [sym("str-x"), 0n, 2n, 0n],
        [sym("ret")]
      ]),
      "unverified catch record field store at [x28 + 8704]"
    ],
    [
      "a64-neg-a2-adr-str-escape-x28",
      null,
      xavA64Dump("xfn_a64a2", [[sym("lbl"), "xfn_a64a2"], [sym("adr-str-x"), 28n, 17n, "xglb_leak"], [sym("ret")]]),
      "forbidden adr-str-x escaping TC/frame/stack pointer"
    ],
    [
      "a64-neg-a3-casal-clobber-x28",
      null,
      xavA64Dump("xfn_a64a3a", [[sym("lbl"), "xfn_a64a3a"], [sym("casal-x"), 28n, 0n, 1n], [sym("ret")]]),
      "forbidden modification of TC register x28"
    ],
    [
      "a64-neg-a3-casal-clobber-x19",
      null,
      xavA64Dump("xfn_a64a3c", [[sym("lbl"), "xfn_a64a3c"], [sym("casal-x"), 19n, 0n, 1n], [sym("ret")]]),
      "unrestored callee-saved register"
    ],
    [
      "a64-neg-a3-casal-escape-x28",
      null,
      xavA64Dump("xfn_a64a3b", [[sym("lbl"), "xfn_a64a3b"], [sym("casal-x"), 0n, 28n, 1n], [sym("ret")]]),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-bh1-stale-hp-pre",
      null,
      xavA64Dump("xfn_a64bh1", [
        [sym("lbl"), "xfn_a64bh1"],
        [sym("add-i"), 16n, 27n, 2048n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Lbh1_s"],
        [sym("add-i"), 27n, 27n, 2048n],
        [sym("cmp-r"), 16n, 26n],
        [sym("bcond"), "hi", ".Lbh1_s"],
        [sym("add-i"), 27n, 27n, 2048n],
        [sym("ret")],
        [sym("lbl"), ".Lbh1_s"],
        [sym("ret")]
      ]),
      "unchecked heap pointer bump on x27 without x26 limit proof"
    ],
    [
      "a64-neg-bh2-clobber-saved-x9",
      null,
      xavA64Dump("xfn_a64bh2", [
        [sym("lbl"), "xfn_a64bh2"],
        [sym("ldr-x"), 9n, 28n, 208n],
        [sym("cbz"), 9n, ".Lbh2_z"],
        [sym("stp-pre"), 9n, 30n, 31n, -2n],
        [sym("str-x"), 0n, 31n, 0n],
        [sym("ldp-post"), 9n, 30n, 31n, 2n],
        [sym("ldr-x"), 29n, 9n, 8n],
        [sym("ldr-x"), 16n, 9n, 16n],
        [sym("mov-rr"), 31n, 16n],
        [sym("ldr-x"), 16n, 9n, 24n],
        [sym("br"), 16n],
        [sym("lbl"), ".Lbh2_z"],
        [sym("ret")]
      ]),
      "ldp-post reloads x29/x30 from an unverified stack slot"
    ]
  ];
}

/**
 * Negative AArch64 MIR fixtures group 6 (B4 red-team, part 1): the B4-1 ldp-post x29/x30 reload and B4-3 catch
 * record head fixes, then LSE/exclusive/indexed stores, TC span edges, sp arithmetic and frame pairing shapes.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegB4CasesA() {
  return [
    [
      "a64-neg-b4-ldp-post-x30",
      null,
      xavA64Dump("xfn_b4n1", [
        [sym("lbl"), "xfn_b4n1"],
        [sym("stp-pre"), 0n, 1n, 31n, -2n],
        [sym("ldp-post"), 1n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "ldp-post reloads x29/x30 from an unverified stack slot"
    ],
    [
      "a64-neg-b4-ldp-post-x29",
      null,
      xavA64Dump("xfn_b4n2", [
        [sym("lbl"), "xfn_b4n2"],
        [sym("stp-pre"), 0n, 1n, 31n, -2n],
        [sym("ldp-post"), 29n, 2n, 31n, 2n],
        [sym("ret")]
      ]),
      "ldp-post reloads x29/x30 from an unverified stack slot"
    ],
    [
      "a64-neg-b4-ldp-post-9-30-unverified",
      null,
      xavA64Dump("xfn_b4n3", [
        [sym("lbl"), "xfn_b4n3"],
        [sym("stp-pre"), 9n, 0n, 31n, -2n],
        [sym("ldp-post"), 9n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "ldp-post reloads x29/x30 from an unverified stack slot"
    ],
    [
      "a64-neg-b4-fps-unframed-clobber-lr",
      true,
      xavA64Dump("xfn_b4r1", [
        [sym("lbl"), "xfn_b4r1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("str-x"), 0n, 31n, 8n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "store overwrites saved x29/x30 or caller frame"
    ],
    [
      "a64-neg-b4-forge-initial-frame-handler",
      true,
      xavA64Dump("xfn_b4r2", [
        [sym("lbl"), "xfn_b4r2"],
        [sym("add-i12"), 1n, 28n, 2n],
        [sym("add-i"), 1n, 1n, 512n],
        [sym("str-x"), 0n, 1n, 24n],
        [sym("str-x"), 1n, 28n, 208n],
        [sym("ldr-x"), 9n, 28n, 208n],
        [sym("cbz"), 9n, ".Lb4r2"],
        [sym("ldr-x"), 29n, 9n, 8n],
        [sym("ldr-x"), 16n, 9n, 16n],
        [sym("mov-rr"), 31n, 16n],
        [sym("ldr-x"), 16n, 9n, 24n],
        [sym("br"), 16n],
        [sym("lbl"), ".Lb4r2"],
        [sym("ret")]
      ]),
      "unverified catch record field store at [x28 + 8728]"
    ],
    [
      "a64-neg-b4-catch-top-integer",
      true,
      xavA64Dump("xfn_b4r3", [
        [sym("lbl"), "xfn_b4r3"],
        [sym("movz"), 0n, 4660n, 0n],
        [sym("str-x"), 0n, 28n, 208n],
        [sym("ret")]
      ]),
      "catch top [x28 + 208] set to an unverified catch record"
    ],
    [
      "a64-neg-b4-catch-top-str-w-212",
      true,
      xavA64Dump("xfn_b4r6", [
        [sym("lbl"), "xfn_b4r6"],
        [sym("movz"), 0n, 4660n, 0n],
        [sym("str-w"), 0n, 28n, 212n],
        [sym("ret")]
      ]),
      "forbidden write to private TC slot [x28 + 212]"
    ],
    [
      "a64-neg-b4-catch-top-str-b-209",
      true,
      xavA64Dump("xfn_b4r7", [[sym("lbl"), "xfn_b4r7"], [sym("movz"), 0n, 52n, 0n], [sym("str-b"), 0n, 28n, 209n], [sym("ret")]]),
      "forbidden write to private TC slot [x28 + 209]"
    ],
    [
      "a64-neg-b4-catch-top-stur-204",
      true,
      xavA64Dump("xfn_b4r8", [[sym("lbl"), "xfn_b4r8"], [sym("movz"), 0n, 52n, 0n], [sym("stur-x"), 0n, 28n, 204n], [sym("ret")]]),
      "forbidden write to private TC slot [x28 + 204]"
    ],
    [
      "a64-neg-b4-crec-handler-integer",
      true,
      xavA64Dump("xfn_b4r4", [
        [sym("lbl"), "xfn_b4r4"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("ldr-x"), 9n, 28n, 208n],
        [sym("add-i"), 10n, 9n, 32n],
        [sym("movz"), 12n, 63392n, 0n],
        [sym("add-r"), 11n, 28n, 12n],
        [sym("cmp-r"), 10n, 11n],
        [sym("bcond"), "cs", ".Lb4r4"],
        [sym("movz"), 0n, 4660n, 0n],
        [sym("str-x"), 9n, 10n, 0n],
        [sym("str-x"), 29n, 10n, 8n],
        [sym("mov-rr"), 12n, 31n],
        [sym("str-x"), 12n, 10n, 16n],
        [sym("str-x"), 0n, 10n, 24n],
        [sym("str-x"), 10n, 28n, 208n],
        [sym("lbl"), ".Lb4r4"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "catch record field store outside the verified catch-enter sequence"
    ],
    [
      "a64-neg-b4-stp-head-wrong-field",
      true,
      xavA64Dump("xfn_b4r5", [
        [sym("lbl"), "xfn_b4r5"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("add-i12"), 2n, 28n, 2n],
        [sym("add-i"), 2n, 2n, 528n],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unverified catch record field store at [x28 + 8720]"
    ],
    [
      "a64-neg-b4-crec-stp-head-plain",
      true,
      xavA64Dump("xfn_b4n4", [
        [sym("lbl"), "xfn_b4n4"],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("add-i"), 2n, 1n, 32n],
        [sym("movz"), 12n, 63392n, 0n],
        [sym("add-r"), 11n, 28n, 12n],
        [sym("cmp-r"), 2n, 11n],
        [sym("bcond"), "cs", ".Lf"],
        [sym("movz"), 0n, 5n, 0n],
        [sym("stp-off"), 0n, 29n, 2n, 0n],
        [sym("lbl"), ".Lf"],
        [sym("ret")]
      ]),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-b4-crec-stp-head-not-fp",
      true,
      xavA64Dump("xfn_b4n5", [
        [sym("lbl"), "xfn_b4n5"],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("add-i"), 2n, 1n, 32n],
        [sym("movz"), 12n, 63392n, 0n],
        [sym("add-r"), 11n, 28n, 12n],
        [sym("cmp-r"), 2n, 11n],
        [sym("bcond"), "cs", ".Lf"],
        [sym("stp-off"), 1n, 29n, 2n, 1n],
        [sym("lbl"), ".Lf"],
        [sym("ret")]
      ]),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-b4-stlxr-x28",
      null,
      xavA64Dump("xfn_b4n6", [[sym("lbl"), "xfn_b4n6"], [sym("stlxr-x"), 1n, 0n, 28n], [sym("ret")]]),
      "forbidden indexed/atomic store through frame/stack/TC base x28"
    ],
    [
      "a64-neg-b4-ldaddal-sp",
      null,
      xavA64Dump("xfn_b4n7", [[sym("lbl"), "xfn_b4n7"], [sym("ldaddal-x"), 0n, 1n, 31n], [sym("ret")]]),
      "forbidden indexed/atomic store through frame/stack/TC base x31"
    ],
    [
      "a64-neg-b4-swpal-x29",
      null,
      xavA64Dump("xfn_b4n8", [
        [sym("lbl"), "xfn_b4n8"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("swpal-x"), 0n, 1n, 29n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden indexed/atomic store through frame/stack/TC base x29"
    ],
    [
      "a64-neg-b4-str-rx-sp",
      null,
      xavA64Dump("xfn_b4n9", [[sym("lbl"), "xfn_b4n9"], [sym("str-rx"), 0n, 31n, 1n, 0n], [sym("ret")]]),
      "forbidden indexed/atomic store through frame/stack/TC base x31"
    ],
    [
      "a64-neg-b4-stur-neg-tc",
      null,
      xavA64Dump("xfn_b4n10", [[sym("lbl"), "xfn_b4n10"], [sym("stur-x"), 0n, 28n, -8n], [sym("ret")]]),
      "forbidden write to private TC slot [x28 + -8]"
    ],
    [
      "a64-neg-b4-tc-pair-span",
      null,
      xavA64Dump("xfn_b4n11", [[sym("lbl"), "xfn_b4n11"], [sym("stp-off"), 0n, 1n, 28n, 32n], [sym("ret")]]),
      "forbidden write to private TC slot [x28 + 256]"
    ],
    [
      "a64-neg-b4-sp-add-ext-dyn",
      null,
      xavA64Dump("xfn_b4n12", [[sym("lbl"), "xfn_b4n12"], [sym("add-ext"), 31n, 31n, 0n], [sym("ret")]]),
      "unknown dynamic sp adjustment"
    ],
    [
      "a64-neg-b4-sp-mov-rr",
      null,
      xavA64Dump("xfn_b4n13", [[sym("lbl"), "xfn_b4n13"], [sym("mov-rr"), 31n, 0n], [sym("ret")]]),
      "untracked modification of sp"
    ],
    [
      "a64-neg-b4-sp-from-gpr",
      null,
      xavA64Dump("xfn_b4n14", [[sym("lbl"), "xfn_b4n14"], [sym("add-i"), 31n, 0n, 16n], [sym("ret")]]),
      "sp set from non-sp base register"
    ],
    [
      "a64-neg-b4-sp-unaligned-sub12",
      null,
      xavA64Dump("xfn_b4n15", [[sym("lbl"), "xfn_b4n15"], [sym("sub-i"), 31n, 31n, 24n], [sym("ret")]]),
      "unaligned stack pointer sp (-24)"
    ],
    [
      "a64-neg-b4-sp-raise-unframed",
      null,
      xavA64Dump("xfn_b4n16", [[sym("lbl"), "xfn_b4n16"], [sym("add-i"), 31n, 31n, 16n], [sym("ret")]]),
      "stack pointer sp raised above frame base"
    ],
    [
      "a64-neg-b4-stp-pre-positive",
      null,
      xavA64Dump("xfn_b4n17", [[sym("lbl"), "xfn_b4n17"], [sym("stp-pre"), 0n, 1n, 31n, 2n], [sym("ret")]]),
      "unbalanced or out-of-frame stp-pre on sp"
    ],
    [
      "a64-neg-b4-ldp-post-above-entry",
      null,
      xavA64Dump("xfn_b4n18", [[sym("lbl"), "xfn_b4n18"], [sym("ldp-post"), 0n, 1n, 31n, 2n], [sym("ret")]]),
      "unbalanced ldp-post on sp"
    ],
    [
      "a64-neg-b4-x30-adr",
      null,
      xavA64Dump("xfn_b4n19", [[sym("lbl"), "xfn_b4n19"], [sym("adr-lbl"), 30n, ".Lx"], [sym("lbl"), ".Lx"], [sym("ret")]]),
      "corrupted link register x30"
    ],
    [
      "a64-neg-b4-x29-ldp-off",
      null,
      xavA64Dump("xfn_b4n20", [
        [sym("lbl"), "xfn_b4n20"],
        [sym("stp-pre"), 0n, 1n, 31n, -2n],
        [sym("ldp-off"), 29n, 0n, 31n, 0n],
        [sym("ldp-post"), 2n, 3n, 31n, 2n],
        [sym("ret")]
      ]),
      "corrupted frame pointer x29"
    ],
    [
      "a64-neg-b4-x25-ldp-post",
      null,
      xavA64Dump("xfn_b4n21", [
        [sym("lbl"), "xfn_b4n21"],
        [sym("stp-pre"), 0n, 1n, 31n, -2n],
        [sym("ldp-post"), 25n, 0n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register"
    ],
    [
      "a64-neg-b4-cs-wrong-slot",
      null,
      xavA64Dump("xfn_b4n22", [
        [sym("lbl"), "xfn_b4n22"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stur-x"), 19n, 29n, -16n],
        [sym("stur-x"), 0n, 29n, -8n],
        [sym("movz"), 19n, 1n, 0n],
        [sym("ldur-x"), 19n, 29n, -8n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register"
    ],
    [
      "a64-neg-b4-blr-frameless",
      null,
      xavA64Dump("xfn_b4n23", [
        [sym("lbl"), "xfn_b4n23"],
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", ".Lx"],
        [sym("mov-rr"), 9n, 0n],
        [sym("ldur-x"), 16n, 0n, 4n],
        [sym("blr"), 16n],
        [sym("lbl"), ".Lx"],
        [sym("ret")]
      ]),
      "call clobbers unsaved link register x30"
    ],
    [
      "a64-neg-b4-x18-ldp-off",
      null,
      xavA64Dump("xfn_b4n24", [
        [sym("lbl"), "xfn_b4n24"],
        [sym("stp-pre"), 0n, 1n, 31n, -2n],
        [sym("ldp-off"), 18n, 0n, 31n, 0n],
        [sym("ldp-post"), 2n, 3n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden write to platform register x18"
    ]
  ];
}

/**
 * Negative AArch64 MIR fixtures group 7 (B4 red-team, part 2): reserved registers, provenance laundering into FP and
 * global stores, call/branch policy, operand shapes, and the B4-2 and-bm0 jump-table bound fix with table edges.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegB4CasesB() {
  return [
    [
      "a64-neg-b4-x28-ldaddal-rt",
      null,
      xavA64Dump("xfn_b4n25", [[sym("lbl"), "xfn_b4n25"], [sym("ldaddal-x"), 0n, 28n, 1n], [sym("ret")]]),
      "forbidden modification of TC register x28"
    ],
    [
      "a64-neg-b4-x26-csel",
      null,
      xavA64Dump("xfn_b4n26", [[sym("lbl"), "xfn_b4n26"], [sym("csel"), 26n, 0n, 1n, "eq"], [sym("ret")]]),
      "forbidden modification of heap-limit register x26"
    ],
    [
      "a64-neg-b4-x27-bump-12",
      null,
      xavA64Dump("xfn_b4n27", [[sym("lbl"), "xfn_b4n27"], [sym("movz"), 1n, 12n, 0n], [sym("add-r"), 27n, 27n, 1n], [sym("ret")]]),
      "unchecked heap pointer bump on x27 without x26 limit proof"
    ],
    [
      "a64-neg-b4-x27-ld-wrong-tc",
      null,
      xavA64Dump("xfn_b4n28", [[sym("lbl"), "xfn_b4n28"], [sym("ldr-x"), 27n, 28n, 8n], [sym("ret")]]),
      "corrupted heap pointer x27"
    ],
    [
      "a64-neg-b4-adr-str-code",
      null,
      xavA64Dump("xfn_b4n29", [[sym("lbl"), "xfn_b4n29"], [sym("adr-str-x"), 0n, 17n, "xfn_b4n29"], [sym("ret")]]),
      "forbidden adr-str-x to non-global/counter label: xfn_b4n"
    ],
    [
      "a64-neg-b4-tc-add-r-unk",
      null,
      xavA64Dump("xfn_b4n30", [[sym("lbl"), "xfn_b4n30"], [sym("add-r"), 0n, 28n, 1n], [sym("str-x"), 2n, 0n, 504n], [sym("ret")]]),
      "store through unknown-offset frame/TC pointer x0"
    ],
    [
      "a64-neg-b4-fmov-sx-x28",
      null,
      xavA64Dump("xfn_b4n31", [[sym("lbl"), "xfn_b4n31"], [sym("fmov-sx"), 0n, 28n], [sym("ret")]]),
      "forbidden move of TC/frame/stack pointer into FP/SIMD register"
    ],
    [
      "a64-neg-b4-scvtf-x29",
      null,
      xavA64Dump("xfn_b4n32", [
        [sym("lbl"), "xfn_b4n32"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("scvtf-dx"), 0n, 29n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden move of TC/frame/stack pointer into FP/SIMD register"
    ],
    [
      "a64-neg-b4-vdup-x28",
      null,
      xavA64Dump("xfn_b4n33", [[sym("lbl"), "xfn_b4n33"], [sym("v-dup-gpr"), sym("d2"), 0n, 28n], [sym("ret")]]),
      "forbidden move of TC/frame/stack pointer into FP/SIMD register"
    ],
    [
      "a64-neg-b4-bl-data",
      null,
      xavA64Dump("xfn_b4n34", [
        [sym("lbl"), "xfn_b4n34"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("bl"), "xstr_1"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden transfer to data/closure label: xstr_1"
    ],
    [
      "a64-neg-b4-b-rt-gc",
      null,
      xavA64Dump("xfn_b4n35", [[sym("lbl"), "xfn_b4n35"], [sym("b"), "rt_gc_run"]]),
      "non-user-callable runtime routine: rt_gc_run"
    ],
    [
      "a64-neg-b4-tail-framed",
      null,
      xavA64Dump("xfn_b4n36", [
        [sym("lbl"), "xfn_b4n36"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("b"), "xfn:other"]
      ]),
      "tail branch to xfn:other with unbalanced x29/x30 frame still active"
    ],
    [
      "a64-neg-b4-nested-frame",
      null,
      xavA64Dump("xfn_b4n37", [
        [sym("lbl"), "xfn_b4n37"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("ret")]
      ]),
      "nested stp-pre x29/x30 while frame is active"
    ],
    [
      "a64-neg-b4-cond-fall-off",
      null,
      xavA64Dump("xfn_b4n38", [[sym("lbl"), "xfn_b4n38"], [sym("cbz"), 0n, ".Lx"], [sym("lbl"), ".Lx"], [sym("cbz"), 1n, ".Lx"]]),
      "conditional branch falls off end of function"
    ],
    [
      "a64-neg-b4-unknown-op",
      null,
      xavA64Dump("xfn_b4n39", [[sym("lbl"), "xfn_b4n39"], [sym("frobnicate"), 1n, 2n], [sym("ret")]]),
      "unknown or disallowed AArch64 opcode: frobnicate"
    ],
    [
      "a64-neg-b4-ldp-post-same-reg",
      null,
      xavA64Dump("xfn_b4n40", [
        [sym("lbl"), "xfn_b4n40"],
        [sym("stp-pre"), 0n, 1n, 31n, -2n],
        [sym("ldp-post"), 0n, 0n, 31n, 2n],
        [sym("ret")]
      ]),
      "invalid ldp-post operand"
    ],
    [
      "a64-neg-b4-stlxr-status-alias",
      null,
      xavA64Dump("xfn_b4n41", [[sym("lbl"), "xfn_b4n41"], [sym("stlxr-x"), 1n, 1n, 0n], [sym("ret")]]),
      "invalid stlxr operand"
    ],
    [
      "a64-neg-b4-orr-bm0-sp",
      null,
      xavA64Dump("xfn_b4n42", [[sym("lbl"), "xfn_b4n42"], [sym("orr-bm0"), 31n, 0n, 0n, 3n], [sym("ret")]]),
      "invalid logical bitmask operand (rd=31 writes sp)"
    ],
    [
      "a64-neg-b4-cbz-xzr",
      null,
      xavA64Dump("xfn_b4n43", [[sym("lbl"), "xfn_b4n43"], [sym("cbz"), 31n, ".Lx"], [sym("lbl"), ".Lx"], [sym("ret")]]),
      "invalid cbz/cbnz operand"
    ],
    [
      "a64-neg-b4-no-entry-label",
      null,
      xavA64Dump("xfn_b4n44", [[sym("lbl"), "xfn_other"], [sym("ret")]]),
      "AArch64 function must start with (lbl"
    ],
    [
      "a64-neg-b4-add-ext-sp-unaligned",
      null,
      xavA64Dump("xfn_b4n45", [
        [sym("lbl"), "xfn_b4n45"],
        [sym("movz"), 1n, 24n, 0n],
        [sym("sub-ext"), 31n, 31n, 1n],
        [sym("ret")]
      ]),
      "unaligned or out-of-range sp ext adjustment"
    ],
    [
      "a64-neg-b4-stp-pre-out-of-frame",
      null,
      xavA64Dump("xfn_b4n46", [
        [sym("lbl"), "xfn_b4n46"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("stp-pre"), 0n, 1n, 31n, 0n],
        [sym("ret")]
      ]),
      "unbalanced or out-of-frame stp-pre on sp"
    ],
    [
      "a64-neg-b4-tc-ffi-slot-strict",
      true,
      xavA64Dump("xfn_b4n47", [
        [sym("lbl"), "xfn_b4n47"],
        [sym("add-i12"), 17n, 28n, 17n],
        [sym("str-x"), 0n, 17n, 384n],
        [sym("ret")]
      ]),
      "forbidden write to private TC slot [x28 + 70016]"
    ],
    [
      "a64-neg-b4-x27-ld-ffi-strict",
      true,
      xavA64Dump("xfn_b4n48", [
        [sym("lbl"), "xfn_b4n48"],
        [sym("add-i12"), 17n, 28n, 17n],
        [sym("ldr-x"), 27n, 17n, 384n],
        [sym("ret")]
      ]),
      "corrupted heap pointer x27"
    ],
    [
      "a64-neg-b4-jtbl-and-bm0",
      null,
      xavA64JtblDump("xfn_b4j1", [
        [sym("lbl"), "xfn_b4j1"],
        [sym("and-bm0"), 1n, 0n, 0n, 1n],
        [sym("adr-lbl"), 16n, "xjtbl_b4j1"],
        [sym("ldr-rx"), 16n, 16n, 1n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_b4j1"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")],
        [sym("lbl"), "xjtd_b4j1"],
        [sym("movz"), 0n, 15n, 0n],
        [sym("ret")]
      ], [["xjtbl_b4j1", "xjta_b4j1", "xjtd_b4j1", "xjtd_b4j1", "xjtd_b4j1"]]),
      "index x1 not proven in [0, 4)"
    ],
    [
      "a64-neg-b4-jtbl-hi-span",
      null,
      xavA64JtblDump("xfn_b4j2", [
        [sym("lbl"), "xfn_b4j2"],
        [sym("cmp-i"), 0n, 3n],
        [sym("bcond"), "hi", "xjtd_b4j2"],
        [sym("adr-lbl"), 16n, "xjtbl_b4j2"],
        [sym("ldr-rx"), 16n, 16n, 0n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_b4j2"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")],
        [sym("lbl"), "xjtd_b4j2"],
        [sym("movz"), 0n, 15n, 0n],
        [sym("ret")]
      ], [["xjtbl_b4j2", "xjta_b4j2", "xjtd_b4j2", "xjtd_b4j2"]]),
      "bound 4 exceeds table span 3"
    ],
    [
      "a64-neg-b4-jtbl-idx-is-base",
      null,
      xavA64JtblDump("xfn_b4j3", [
        [sym("lbl"), "xfn_b4j3"],
        [sym("and-bm"), 16n, 0n, 0n, 1n],
        [sym("adr-lbl"), 16n, "xjtbl_b4j3"],
        [sym("ldr-rx"), 16n, 16n, 16n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_b4j3"],
        [sym("ret")]
      ], [["xjtbl_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3", "xjta_b4j3"]]),
      "unvalidated indirect branch br x16"
    ],
    [
      "a64-neg-b4-jtbl-unscaled",
      null,
      xavA64JtblDump("xfn_b4j4", [
        [sym("lbl"), "xfn_b4j4"],
        [sym("and-bm"), 1n, 0n, 0n, 1n],
        [sym("adr-lbl"), 16n, "xjtbl_b4j4"],
        [sym("ldr-rx"), 16n, 16n, 1n, 0n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_b4j4"],
        [sym("ret")]
      ], [["xjtbl_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4", "xjta_b4j4"]]),
      "unvalidated indirect branch br x16"
    ],
    [
      "a64-neg-b4-jtbl-nonlocal-slot",
      null,
      xavA64JtblDump("xfn_b4j5", [
        [sym("lbl"), "xfn_b4j5"],
        [sym("and-bm"), 1n, 0n, 0n, 0n],
        [sym("adr-lbl"), 16n, "xjtbl_b4j5"],
        [sym("ldr-rx"), 16n, 16n, 1n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_b4j5"],
        [sym("ret")]
      ], [["xjtbl_b4j5", "xjta_b4j5", "xfn_other"]]),
      "target xfn_other is not a local label"
    ],
    [
      "a64-neg-b4-jtbl-cbz-other-reg",
      null,
      xavA64JtblDump("xfn_b4j6", [
        [sym("lbl"), "xfn_b4j6"],
        [sym("cbz"), 1n, ".Lb4j6"],
        [sym("ret")],
        [sym("lbl"), ".Lb4j6"],
        [sym("adr-lbl"), 16n, "xjtbl_b4j6"],
        [sym("ldr-rx"), 16n, 16n, 0n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_b4j6"],
        [sym("ret")]
      ], [["xjtbl_b4j6", "xjta_b4j6"]]),
      "index x0 not proven in [0, 1)"
    ]
  ];
}

/**
 * B4 positive fixtures: the real h.catch.enter record head written as one {previous top, x29} pair (rejected as a
 * pointer escape before B4-3; it returns nil, as a TC address left in x0 is a refused result) and the verified
 * catch-top spill `stp-pre 9 30` / `ldp-post 9 30` around a call.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64B4PosCases() {
  return [
    [
      "a64-pos-b4-catch-enter-pair",
      true,
      xavA64Dump("xfn_b4p1", [
        [sym("lbl"), "xfn_b4p1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("cbz"), 1n, ".Lb4p1i"],
        [sym("add-i"), 2n, 1n, 32n],
        [sym("add-i12"), 0n, 28n, 15n],
        [sym("add-i"), 0n, 0n, 1952n],
        [sym("cmp-r"), 2n, 0n],
        [sym("bcond"), "cs", ".Lb4p1f"],
        [sym("b"), ".Lb4p1g"],
        [sym("lbl"), ".Lb4p1i"],
        [sym("add-i12"), 2n, 28n, 2n],
        [sym("add-i"), 2n, 2n, 512n],
        [sym("lbl"), ".Lb4p1g"],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 2n, 16n],
        [sym("adr-lbl"), 0n, ".Lb4p1h"],
        [sym("str-x"), 0n, 2n, 24n],
        [sym("str-x"), 2n, 28n, 208n],
        [sym("ldr-x"), 16n, 28n, 208n],
        [sym("ldr-x"), 16n, 16n, 0n],
        [sym("str-x"), 16n, 28n, 208n],
        [sym("lbl"), ".Lb4p1h"],
        [sym("lbl"), ".Lb4p1f"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-b4-catch-top-spill",
      true,
      xavA64Dump("xfn_b4p2", [
        [sym("lbl"), "xfn_b4p2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("ldr-x"), 9n, 28n, 208n],
        [sym("cbz"), 9n, "rt_unwind_return"],
        [sym("stp-pre"), 9n, 30n, 31n, -2n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldp-post"), 9n, 30n, 31n, 2n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ]
  ];
}

/**
 * Build a framed function that runs `pre`, tag-4 guards x0, copies it into x9 and calls its code word with `blr`
 * (the W6 closure-provenance fixtures vary only how x0 is produced).
 */
// local
/** @param {string} fname @param {readonly unknown[]} pre @returns {readonly unknown[]} */
function xavA64W6CloCall(fname, pre) {
  return xavA64Dump(fname, append(
    [
      [sym("lbl"), fname],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n],
      [sym("sub-i"), 31n, 31n, 32n]
    ],
    append(
      pre,
      [
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", ".Lx"],
        [sym("ldur-x"), 17n, 0n, 12n],
        [sym("cmp-i"), 17n, 1n],
        [sym("bcond"), "ne", ".Lx"],
        [sym("mov-rr"), 9n, 0n],
        [sym("ldur-x"), 16n, 0n, 4n],
        [sym("blr"), 16n],
        [sym("lbl"), ".Lx"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]
    )
  ));
}

/** Build a frameless function that runs `pre`, then tail-calls rt_tail_guard (guard code 1 in x11). */
// local
/** @param {string} fname @param {readonly unknown[]} pre @returns {readonly unknown[]} */
function xavA64W6TailGuard(fname, pre) {
  return xavA64Dump2(fname, append(
    [[sym("lbl"), fname]],
    append(pre, [[sym("movz"), 11n, 1n, 0n], [sym("b"), "rt_tail_guard"]])
  ));
}

/**
 * Negative W6 fixtures (A7 closure provenance, part 1): forged values reaching the tag-4 guard through constants,
 * label addresses, ALU results, merges, FP moves, own stack slots, thread-context words and static data loads.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegW6A7CasesA() {
  return [
    [
      "a64-neg-w6-a7-data-label-blr",
      true,
      xavA64Dump("xfn_t", [
        [sym("lbl"), "xfn_t"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_7", 4n],
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", ".Lx"],
        [sym("ldur-x"), 16n, 0n, 4n],
        [sym("blr"), 16n],
        [sym("lbl"), ".Lx"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-movz-movk-blr",
      true,
      xavA64W6CloCall("xfn_w6a2", [[sym("movz"), 0n, 4n, 0n], [sym("movk"), 0n, 4096n, 1n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-data-label-br",
      true,
      xavA64Dump("xfn_w6a3", [
        [sym("lbl"), "xfn_w6a3"],
        [sym("adr-lbl-add"), 0n, "xstr_7", 4n],
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", ".Lx"],
        [sym("mov-rr"), 9n, 0n],
        [sym("ldur-x"), 16n, 0n, 4n],
        [sym("br"), 16n],
        [sym("lbl"), ".Lx"],
        [sym("ret")]
      ]),
      "unvalidated indirect branch br x16"
    ],
    [
      "a64-neg-w6-a7-movz-movk-br",
      true,
      xavA64Dump("xfn_w6a4", [
        [sym("lbl"), "xfn_w6a4"],
        [sym("movz"), 0n, 4n, 0n],
        [sym("movk"), 0n, 4096n, 1n],
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", ".Lx"],
        [sym("mov-rr"), 9n, 0n],
        [sym("ldur-x"), 16n, 0n, 4n],
        [sym("br"), 16n],
        [sym("lbl"), ".Lx"],
        [sym("ret")]
      ]),
      "unvalidated indirect branch br x16"
    ],
    [
      "a64-neg-w6-a7-alu-param",
      true,
      xavA64W6CloCall("xfn_w6a5", [[sym("add-i"), 0n, 0n, 4n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-local-label",
      null,
      xavA64W6CloCall("xfn_w6a6", [[sym("adr-lbl-add"), 0n, ".Lx", 4n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-fn-entry",
      true,
      xavA64W6CloCall("xfn_w6a7", [[sym("adr-lbl-add"), 0n, "xfn_w6a7", 4n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-stack-launder",
      true,
      xavA64W6CloCall("xfn_w6a8", [
        [sym("movz"), 0n, 4n, 0n],
        [sym("movk"), 0n, 4096n, 1n],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldur-x"), 0n, 29n, -16n]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-stack-uninit",
      true,
      xavA64W6CloCall("xfn_w6a9", [[sym("ldur-x"), 0n, 29n, -16n]]),
      "read of unwritten stack bytes"
    ],
    [
      "a64-neg-w6-a7-stack-partial",
      true,
      xavA64W6CloCall("xfn_w6a10", [[sym("stur-x"), 0n, 29n, -16n], [sym("stur-w"), 1n, 29n, -12n], [sym("ldur-x"), 0n, 29n, -16n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-stack-released",
      true,
      xavA64W6CloCall("xfn_w6a11", [
        [sym("stp-pre"), 0n, 1n, 31n, -2n],
        [sym("ldp-post"), 2n, 3n, 31n, 2n],
        [sym("ldur-x"), 0n, 31n, -16n]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-tc-extra-arg",
      true,
      xavA64W6CloCall("xfn_w6a12", [
        [sym("movz"), 1n, 4n, 0n],
        [sym("movk"), 1n, 4096n, 1n],
        [sym("str-x"), 1n, 28n, 512n],
        [sym("ldr-x"), 0n, 28n, 512n]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-tc-mv-root",
      true,
      xavA64W6CloCall("xfn_w6a13", [
        [sym("movz"), 1n, 4n, 0n],
        [sym("movk"), 1n, 4096n, 1n],
        [sym("str-x"), 1n, 28n, 240n],
        [sym("ldr-x"), 0n, 28n, 240n]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-tc-partial",
      true,
      xavA64W6CloCall("xfn_w6a14", [[sym("str-w"), 1n, 28n, 512n], [sym("ldr-x"), 0n, 28n, 512n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-merge",
      true,
      xavA64W6CloCall("xfn_w6a15", [
        [sym("cbz"), 1n, ".La"],
        [sym("movz"), 0n, 4n, 0n],
        [sym("movk"), 0n, 4096n, 1n],
        [sym("lbl"), ".La"]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-csel",
      true,
      xavA64W6CloCall("xfn_w6a16", [[sym("movz"), 2n, 4n, 0n], [sym("movk"), 2n, 4096n, 1n], [sym("csel"), 0n, 0n, 2n, "eq"]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-fmov-launder",
      true,
      xavA64W6CloCall("xfn_w6a17", [
        [sym("movz"), 1n, 4n, 0n],
        [sym("movk"), 1n, 4096n, 1n],
        [sym("fmov-dx"), 0n, 1n],
        [sym("fmov-xd"), 0n, 0n]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-static-str-load",
      true,
      xavA64W6CloCall("xfn_w6a18", [[sym("adr-lbl-add"), 1n, "xstr_7", 2n], [sym("ldur-x"), 0n, 1n, 6n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-static-pool-load",
      true,
      xavA64W6CloCall("xfn_w6a19", [[sym("adr-lbl"), 1n, "xba_dfk_1"], [sym("add-i"), 1n, 1n, 0n], [sym("ldr-x"), 0n, 1n, 0n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-partial-load",
      true,
      xavA64W6CloCall("xfn_w6a20", [[sym("ldr-w"), 0n, 1n, 0n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-x27-launder",
      true,
      xavA64W6CloCall("xfn_w6a21", [
        [sym("movz"), 1n, 4n, 0n],
        [sym("movk"), 1n, 4096n, 1n],
        [sym("str-x"), 1n, 27n, 0n],
        [sym("ldr-x"), 0n, 27n, 0n]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-unk-ptr-load",
      true,
      xavA64W6CloCall("xfn_w6a22", [[sym("orr-r"), 2n, 31n, 28n], [sym("ldr-x"), 0n, 2n, 512n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-a7-movz-tag4",
      true,
      xavA64W6CloCall("xfn_w6a23", [[sym("movz"), 0n, 4100n, 0n]]),
      "unvalidated indirect call blr x16"
    ]
  ];
}

/**
 * Negative W6 fixtures (A7 closure provenance, part 2): the closure environment x9 and the runtime sinks that call a
 * register-supplied closure or code address (rt_call_clo*, rt_b_funcall / rt_b_apply argv[0], rt_tail_guard x10,
 * rt_alloc_clo code pointer).
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegW6A7CasesB() {
  return [
    [
      "a64-neg-w6-a7-x9-env-blr",
      true,
      xavA64Dump("xfn_w6b1", [
        [sym("lbl"), "xfn_w6b1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", ".Lx"],
        [sym("adr-lbl-add"), 9n, "xstr_7", 4n],
        [sym("ldur-x"), 16n, 0n, 4n],
        [sym("blr"), 16n],
        [sym("lbl"), ".Lx"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "closure call blr x16 without a guarded closure environment in x9"
    ],
    [
      "a64-neg-w6-a7-x9-env-br",
      true,
      xavA64Dump("xfn_w6b2", [
        [sym("lbl"), "xfn_w6b2"],
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", ".Lx"],
        [sym("movz"), 9n, 4n, 0n],
        [sym("ldur-x"), 16n, 0n, 4n],
        [sym("br"), 16n],
        [sym("lbl"), ".Lx"],
        [sym("ret")]
      ]),
      "closure tail br x16 without a guarded closure environment in x9"
    ],
    [
      "a64-neg-w6-a7-x9-env-clobbered",
      true,
      xavA64Dump("xfn_w6b3", [
        [sym("lbl"), "xfn_w6b3"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", ".Lx"],
        [sym("mov-rr"), 9n, 0n],
        [sym("add-i"), 9n, 9n, 0n],
        [sym("ldur-x"), 16n, 0n, 4n],
        [sym("blr"), 16n],
        [sym("lbl"), ".Lx"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "closure call blr x16 without a guarded closure environment in x9"
    ],
    [
      "a64-neg-w6-a7-call-clo-forged",
      true,
      xavA64Dump("xfn_w6b4", [
        [sym("lbl"), "xfn_w6b4"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("movz"), 0n, 4n, 0n],
        [sym("movk"), 0n, 4096n, 1n],
        [sym("movz"), 1n, 0n, 0n],
        [sym("bl"), "rt_call_clo"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "closure dispatcher rt_call_clo called with an unverified closure value in x0"
    ],
    [
      "a64-neg-w6-a7-call-clo-data-label",
      null,
      xavA64Dump("xfn_w6b5", [
        [sym("lbl"), "xfn_w6b5"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_7", 4n],
        [sym("bl"), "rt_call_clo"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "closure dispatcher rt_call_clo called with an unverified closure value in x0"
    ],
    [
      "a64-neg-w6-a7-funcall-argv-forged",
      true,
      xavA64Dump("xfn_w6b6", [
        [sym("lbl"), "xfn_w6b6"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("movz"), 2n, 4n, 0n],
        [sym("movk"), 2n, 4096n, 1n],
        [sym("stur-x"), 2n, 29n, -16n],
        [sym("movz"), 0n, 1n, 0n],
        [sym("sub-i"), 1n, 29n, 16n],
        [sym("bl"), "rt_b_funcall"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "closure dispatcher rt_b_funcall called with an unverified closure value in argv[0]"
    ],
    [
      "a64-neg-w6-a7-apply-argv-unknown",
      true,
      xavA64Dump("xfn_w6b7", [
        [sym("lbl"), "xfn_w6b7"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("movz"), 0n, 2n, 0n],
        [sym("bl"), "rt_b_apply"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "closure dispatcher rt_b_apply called with an unverified closure value in argv[0]"
    ],
    [
      "a64-neg-w6-a7-tail-guard-int",
      true,
      xavA64W6TailGuard("xfn_w6b8", [[sym("movz"), 10n, 4096n, 0n]]),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ],
    [
      "a64-neg-w6-a7-tail-guard-cond",
      true,
      xavA64Dump("xfn_w6b9", [
        [sym("lbl"), "xfn_w6b9"],
        [sym("movz"), 10n, 4096n, 0n],
        [sym("movz"), 11n, 1n, 0n],
        [sym("cbz"), 0n, "rt_tail_guard"],
        [sym("ret")]
      ]),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ],
    [
      "a64-neg-w6-a7-tail-guard-disp",
      true,
      xavA64W6TailGuard("xfn_w6b10", [[sym("adr-lbl"), 10n, "rt_call_clo"], [sym("movz"), 0n, 4n, 0n], [sym("movk"), 0n, 4096n, 1n]]),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ],
    [
      "a64-neg-w6-a7-tail-guard-trap",
      null,
      xavA64W6TailGuard("xfn_w6b11", [[sym("adr-lbl"), 10n, "rt_unwind_return"]]),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ],
    [
      "a64-neg-w6-a7-tail-guard-self",
      null,
      xavA64W6TailGuard("xfn_w6b12", [[sym("adr-lbl"), 10n, "rt_tail_guard"]]),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ],
    [
      "a64-neg-w6-a7-tail-guard-no-env",
      true,
      xavA64W6TailGuard("xfn_w6b13", [
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", "rt_err_notfn"],
        [sym("ldur-x"), 10n, 0n, 4n]
      ]),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ],
    [
      "a64-neg-w6-a7-alloc-clo-int",
      true,
      xavA64Dump("xfn_w6b14", [
        [sym("lbl"), "xfn_w6b14"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("movz"), 0n, 4096n, 0n],
        [sym("movz"), 1n, 1n, 0n],
        [sym("movz"), 2n, 1n, 0n],
        [sym("movz"), 3n, 7n, 0n],
        [sym("bl"), "rt_alloc_clo"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "rt_alloc_clo code pointer x0 is not a verified function entry"
    ],
    [
      "a64-neg-w6-a7-alloc-clo-disp",
      true,
      xavA64Dump("xfn_w6b15", [
        [sym("lbl"), "xfn_w6b15"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl"), 0n, "rt_b_funcall"],
        [sym("bl"), "rt_alloc_clo"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "rt_alloc_clo code pointer x0 is not a verified function entry"
    ],
    [
      "a64-neg-w6-a7-alloc-clo-data",
      true,
      xavA64Dump("xfn_w6b16", [
        [sym("lbl"), "xfn_w6b16"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl"), 0n, "xstr_7"],
        [sym("bl"), "rt_alloc_clo"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "rt_alloc_clo code pointer x0 is not a verified function entry"
    ],
    [
      "a64-neg-w6-a7-alloc-clo-entry-plus",
      true,
      xavA64Dump2("xfn_w6b17", [
        [sym("lbl"), "xfn_w6b17"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl"), 0n, "xfn_w6sib"],
        [sym("add-i"), 0n, 0n, 4n],
        [sym("bl"), "rt_alloc_clo"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "rt_alloc_clo code pointer x0 is not a verified function entry"
    ]
  ];
}

/**
 * Negative W6 fixtures (A6): unsaved writes of the callee-saved FP/SIMD registers d8..d15 (scalar, load, NEON lane and
 * vector destinations), wrong-slot / partial / overwritten restores, and tail exits with a dirty register.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegW6A6Cases() {
  return [
    [
      "a64-neg-w6-a6-fmov-dx-d8",
      true,
      xavA64Dump("xfn_t", [[sym("lbl"), "xfn_t"], [sym("fmov-dx"), 8n, 0n], [sym("ret")]]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-fadd-d8",
      true,
      xavA64Dump("xfn_t", [[sym("lbl"), "xfn_t"], [sym("fadd-d"), 8n, 0n, 1n], [sym("ret")]]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-ldr-q8",
      true,
      xavA64Dump("xfn_t", [[sym("lbl"), "xfn_t"], [sym("ldr-q"), 8n, 0n, 0n], [sym("ret")]]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-movi0-d8",
      true,
      xavA64Dump("xfn_t", [[sym("lbl"), "xfn_t"], [sym("v-movi0"), 8n], [sym("ret")]]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-dup-elt-d15",
      true,
      xavA64Dump("xfn_w6c5", [[sym("lbl"), "xfn_w6c5"], [sym("v-dup-elt"), sym("s4"), 15n, 0n, 1n], [sym("ret")]]),
      "unrestored callee-saved register(s) mask=16384"
    ],
    [
      "a64-neg-w6-a6-v-add-d9",
      true,
      xavA64Dump("xfn_w6c6", [[sym("lbl"), "xfn_w6c6"], [sym("v-add"), sym("s4"), 9n, 0n, 1n], [sym("ret")]]),
      "unrestored callee-saved register(s) mask=256"
    ],
    [
      "a64-neg-w6-a6-scvtf-d12",
      true,
      xavA64Dump("xfn_w6c7", [[sym("lbl"), "xfn_w6c7"], [sym("scvtf-dx"), 12n, 0n], [sym("ret")]]),
      "unrestored callee-saved register(s) mask=2048"
    ],
    [
      "a64-neg-w6-a6-fmadd-d13",
      true,
      xavA64Dump("xfn_w6c8", [[sym("lbl"), "xfn_w6c8"], [sym("fmadd-d"), 13n, 0n, 1n, 2n], [sym("ret")]]),
      "unrestored callee-saved register(s) mask=4096"
    ],
    [
      "a64-neg-w6-a6-ldp-d-unsaved",
      true,
      xavA64Dump("xfn_w6c9", [
        [sym("lbl"), "xfn_w6c9"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stp-off"), 0n, 1n, 29n, -2n],
        [sym("ldp-d-off"), 10n, 11n, 29n, -2n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register(s) mask=1536"
    ],
    [
      "a64-neg-w6-a6-wrong-slot",
      true,
      xavA64Dump("xfn_w6c10", [
        [sym("lbl"), "xfn_w6c10"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stur-d"), 8n, 29n, -16n],
        [sym("stur-x"), 0n, 29n, -8n],
        [sym("fmov-dx"), 8n, 0n],
        [sym("ldur-d"), 8n, 29n, -8n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-partial-restore",
      true,
      xavA64Dump("xfn_w6c11", [
        [sym("lbl"), "xfn_w6c11"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stur-d"), 8n, 29n, -16n],
        [sym("fmov-dx"), 8n, 0n],
        [sym("ldur-s"), 8n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-save-overwritten",
      true,
      xavA64Dump("xfn_w6c12", [
        [sym("lbl"), "xfn_w6c12"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stur-d"), 8n, 29n, -16n],
        [sym("fmov-dx"), 8n, 0n],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("ldur-d"), 8n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-dirty-save",
      true,
      xavA64Dump("xfn_w6c13", [
        [sym("lbl"), "xfn_w6c13"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("fmov-dx"), 8n, 0n],
        [sym("stur-d"), 8n, 29n, -16n],
        [sym("ldur-d"), 8n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-gpr-restore-keeps-fp",
      true,
      xavA64Dump("xfn_w6c14", [
        [sym("lbl"), "xfn_w6c14"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stur-x"), 19n, 29n, -16n],
        [sym("movz"), 19n, 1n, 0n],
        [sym("fmov-dx"), 8n, 0n],
        [sym("ldur-x"), 19n, 29n, -16n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-q-save-clobbered",
      true,
      xavA64Dump("xfn_w6c15", [
        [sym("lbl"), "xfn_w6c15"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("stur-q"), 8n, 29n, -32n],
        [sym("v-add"), sym("s4"), 8n, 0n, 1n],
        [sym("stur-x"), 0n, 29n, -32n],
        [sym("ldur-q"), 8n, 29n, -32n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-tail-dirty",
      null,
      xavA64Dump("xfn_w6c16", [[sym("lbl"), "xfn_w6c16"], [sym("fmov-dd"), 8n, 0n], [sym("b"), "xfn:other"]]),
      "tail branch to xfn:other with unrestored callee-saved register(s) mask=128"
    ],
    [
      "a64-neg-w6-a6-cond-tail-dirty",
      null,
      xavA64Dump("xfn_w6c17", [
        [sym("lbl"), "xfn_w6c17"],
        [sym("fsqrt-d"), 14n, 0n],
        [sym("cbz"), 0n, "xfn:other"],
        [sym("fmov-dd"), 14n, 0n],
        [sym("ret")]
      ]),
      "conditional tail branch to xfn:other with unrestored callee-saved register(s) mask=8192"
    ]
  ];
}

/**
 * Negative W6 fixtures (A8 fused unwind tail, bonus red team): the fused `ldp-off 29 16 9 1` tail needs a verified
 * catch top, runtime cells and code labels are not loadable by `adr-ldr-x`, and nothing may be stored through a static
 * label address (jump tables, static closures, code and literals live in the writable image).
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegW6BCases() {
  return [
    [
      "a64-neg-w6-a8-fused-tail-unverified",
      true,
      xavA64Dump("xfn_w6d1", [
        [sym("lbl"), "xfn_w6d1"],
        [sym("ldp-off"), 29n, 16n, 9n, 1n],
        [sym("mov-rr"), 31n, 16n],
        [sym("ldr-x"), 16n, 9n, 24n],
        [sym("br"), 16n]
      ]),
      "catch unwind tail without verified non-null catch-top in x9"
    ],
    [
      "a64-neg-w6-a8-fused-not-tail",
      true,
      xavA64Dump("xfn_w6d2", [
        [sym("lbl"), "xfn_w6d2"],
        [sym("ldr-x"), 9n, 28n, 208n],
        [sym("cbz"), 9n, "rt_unwind_return"],
        [sym("ldp-off"), 29n, 16n, 9n, 1n],
        [sym("mov-rr"), 31n, 16n],
        [sym("ret")]
      ]),
      "corrupted frame pointer x29"
    ],
    [
      "a64-neg-w6-adr-ldr-main-tc",
      true,
      xavA64Dump("xfn_w6d3", [
        [sym("lbl"), "xfn_w6d3"],
        [sym("adr-ldr-x"), 0n, "rt_sa_main_tc"],
        [sym("str-x"), 1n, 0n, 504n],
        [sym("ret")]
      ]),
      "forbidden adr-ldr-x of runtime cell: rt_sa_main_tc"
    ],
    [
      "a64-neg-w6-adr-lbl-main-tc",
      null,
      xavA64Dump("xfn_w6d4", [
        [sym("lbl"), "xfn_w6d4"],
        [sym("adr-lbl"), 0n, "rt_sa_main_tc"],
        [sym("ldr-x"), 0n, 0n, 0n],
        [sym("str-x"), 1n, 0n, 504n],
        [sym("ret")]
      ]),
      "forbidden adr-lbl of runtime data or internal label: rt_sa_main_tc"
    ],
    [
      "a64-neg-w6-adr-lbl-rt-internal",
      null,
      xavA64Dump("xfn_w6d5", [[sym("lbl"), "xfn_w6d5"], [sym("adr-lbl"), 0n, "rt_gc_run"], [sym("ret")]]),
      "forbidden adr-lbl of runtime data or internal label: rt_gc_run"
    ],
    [
      "a64-neg-w6-adr-ldr-jtbl",
      null,
      xavA64Dump("xfn_w6d6", [[sym("lbl"), "xfn_w6d6"], [sym("adr-ldr-x"), 0n, "xjtbl_w6"], [sym("ret")]]),
      "forbidden adr-ldr-x of code or jump-table label: xjtbl_w6"
    ],
    [
      "a64-neg-w6-adr-ldr-fn-entry",
      null,
      xavA64Dump("xfn_w6d7", [[sym("lbl"), "xfn_w6d7"], [sym("adr-ldr-x"), 0n, "xfn_w6d7"], [sym("ret")]]),
      "forbidden adr-ldr-x of code or jump-table label: xfn_w6d7"
    ],
    [
      "a64-neg-w6-adr-ldr-local",
      null,
      xavA64Dump("xfn_w6d8", [[sym("lbl"), "xfn_w6d8"], [sym("adr-ldr-x"), 0n, ".Lx"], [sym("lbl"), ".Lx"], [sym("ret")]]),
      "forbidden adr-ldr-x of code or jump-table label: .Lx"
    ],
    [
      "a64-neg-w6-jtbl-overwrite",
      true,
      xavA64JtblDump("xfn_w6d9", [
        [sym("lbl"), "xfn_w6d9"],
        [sym("adr-lbl"), 1n, "xjtbl_w6d9"],
        [sym("movz"), 2n, 4096n, 0n],
        [sym("str-x"), 2n, 1n, 0n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("adr-lbl"), 16n, "xjtbl_w6d9"],
        [sym("ldr-rx"), 16n, 16n, 0n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_w6d9"],
        [sym("ret")]
      ], [["xjtbl_w6d9", "xjta_w6d9"]]),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-w6-static-clo-overwrite",
      true,
      xavA64W6CloCall("xfn_w6d10", [
        [sym("adr-lbl"), 1n, "xclo_w6"],
        [sym("movz"), 2n, 4096n, 0n],
        [sym("str-x"), 2n, 1n, 8n],
        [sym("adr-lbl-add"), 0n, "xclo_w6", 4n]
      ]),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-w6-code-overwrite",
      true,
      xavA64Dump("xfn_w6d11", [
        [sym("lbl"), "xfn_w6d11"],
        [sym("adr-lbl"), 0n, "xfn_w6d11"],
        [sym("str-x"), 1n, 0n, 0n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-w6-static-derived-store",
      true,
      xavA64Dump("xfn_w6d12", [
        [sym("lbl"), "xfn_w6d12"],
        [sym("adr-lbl-add"), 1n, "xclo_w6", 4n],
        [sym("add-i"), 2n, 1n, 4n],
        [sym("stp-off"), 3n, 4n, 2n, 0n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-literal-store",
      true,
      xavA64Dump("xfn_w6d13", [
        [sym("lbl"), "xfn_w6d13"],
        [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
        [sym("str-b"), 0n, 1n, 14n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-w6-static-atomic",
      true,
      xavA64Dump("xfn_w6d14", [
        [sym("lbl"), "xfn_w6d14"],
        [sym("adr-lbl"), 2n, "xjtbl_w6"],
        [sym("ldaddal-x"), 0n, 1n, 2n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-static-loaded-base",
      true,
      xavA64Dump("xfn_w6d15", [
        [sym("lbl"), "xfn_w6d15"],
        [sym("adr-lbl"), 1n, "xjtbl_w6"],
        [sym("ldr-x"), 2n, 1n, 0n],
        [sym("str-x"), 0n, 2n, 0n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ]
  ];
}

/**
 * Build a real-shaped catch function: a 144-byte frame saving x19..x25 and d8..d15, the compiler catch-enter sequence
 * installing handler `.Lh`, the protected code `mid`, the record pop, and a handler running `hnd` before restoring every
 * callee-saved register and joining the epilogue.
 */
// local
/** @param {string} fname @param {readonly unknown[]} mid @param {readonly unknown[]} hnd @returns {readonly unknown[]} */
function xavA64W6CatchFn(fname, mid, hnd) {
  return xavA64Dump(fname, append(
    [[sym("lbl"), fname]],
    append(
      [
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 144n],
        [sym("stp-off"), 20n, 19n, 29n, -3n],
        [sym("stp-off"), 22n, 21n, 29n, -5n],
        [sym("stp-off"), 24n, 23n, 29n, -7n],
        [sym("stur-x"), 25n, 29n, -72n],
        [sym("stp-d-off"), 9n, 8n, 29n, -11n],
        [sym("stp-d-off"), 11n, 10n, 29n, -13n],
        [sym("stp-d-off"), 13n, 12n, 29n, -15n],
        [sym("stp-d-off"), 15n, 14n, 29n, -17n],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("cbz"), 1n, ".Li"],
        [sym("add-i"), 2n, 1n, 32n],
        [sym("add-i12"), 0n, 28n, 15n],
        [sym("add-i"), 0n, 0n, 1952n],
        [sym("cmp-r"), 2n, 0n],
        [sym("bcond"), "cs", ".Lf"],
        [sym("b"), ".Lg"],
        [sym("lbl"), ".Li"],
        [sym("add-i12"), 2n, 28n, 2n],
        [sym("add-i"), 2n, 2n, 512n],
        [sym("lbl"), ".Lg"],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 2n, 16n],
        [sym("adr-lbl"), 0n, ".Lh"],
        [sym("str-x"), 0n, 2n, 24n],
        [sym("str-x"), 2n, 28n, 208n]
      ],
      append(
        mid,
        append(
          [
            [sym("ldr-x"), 16n, 28n, 208n],
            [sym("ldr-x"), 16n, 16n, 0n],
            [sym("str-x"), 16n, 28n, 208n],
            [sym("b"), ".Lj"],
            [sym("lbl"), ".Lh"]
          ],
          append(
            hnd,
            [
              [sym("ldp-off"), 20n, 19n, 29n, -3n],
              [sym("ldp-off"), 22n, 21n, 29n, -5n],
              [sym("ldp-off"), 24n, 23n, 29n, -7n],
              [sym("ldur-x"), 25n, 29n, -72n],
              [sym("ldp-d-off"), 9n, 8n, 29n, -11n],
              [sym("ldp-d-off"), 11n, 10n, 29n, -13n],
              [sym("ldp-d-off"), 13n, 12n, 29n, -15n],
              [sym("ldp-d-off"), 15n, 14n, 29n, -17n],
              [sym("lbl"), ".Lj"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lf"],
              [sym("bl"), "rt_err_catch_depth"],
              [sym("brk"), 0n]
            ]
          )
        )
      )
    )
  ));
}

/** Build a small framed function that installs a catch record with handler `.Lh` and then runs `tail-insts`. */
// local
/** @param {string} fname @param {readonly unknown[]} tailInsts @returns {readonly unknown[]} */
function xavA64W6InstallThen(fname, tailInsts) {
  return xavA64Dump(fname, append(
    [[sym("lbl"), fname]],
    append(
      [
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("add-i"), 2n, 1n, 32n],
        [sym("add-i12"), 0n, 28n, 15n],
        [sym("add-i"), 0n, 0n, 1952n],
        [sym("cmp-r"), 2n, 0n],
        [sym("bcond"), "cs", ".Lh"],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 2n, 16n],
        [sym("adr-lbl"), 0n, ".Lh"],
        [sym("str-x"), 0n, 2n, 24n],
        [sym("str-x"), 2n, 28n, 208n]
      ],
      append(
        tailInsts,
        [[sym("lbl"), ".Lh"], [sym("mov-rr"), 31n, 29n], [sym("ldp-post"), 29n, 30n, 31n, 2n], [sym("ret")]]
      )
    )
  ));
}

/**
 * Negative W6 fixtures (catch handlers, bonus red team): a handler block entered only by the unwinder is verified with
 * the unwind-entry state, record fields change only through the exact catch-enter sequence, an installed record pins
 * the frame (no ret, tail exit or inline unwind tail), and every potential throw needs a known handler stack.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegW6CatchCases() {
  return [
    [
      "a64-neg-w6-handler-x18",
      true,
      xavA64W6CatchFn("xfn_w6e1", [[sym("bl"), "rt_b_car"]], [[sym("movz"), 18n, 0n, 0n]]),
      "forbidden write to platform register x18"
    ],
    [
      "a64-neg-w6-handler-private-tc",
      true,
      xavA64W6CatchFn("xfn_w6e2", [[sym("bl"), "rt_b_car"]], [[sym("str-x"), 0n, 28n, 504n]]),
      "forbidden write to private TC slot [x28 + 504]"
    ],
    [
      "a64-neg-w6-handler-below-sp",
      true,
      xavA64W6CatchFn("xfn_w6e3", [[sym("bl"), "rt_b_car"]], [[sym("stur-x"), 0n, 31n, -16n]]),
      "write below stack pointer sp"
    ],
    [
      "a64-neg-w6-handler-save-overwritten",
      true,
      xavA64W6CatchFn("xfn_w6e4", [[sym("stur-x"), 0n, 29n, -16n], [sym("bl"), "rt_b_car"]], null),
      "ret with unrestored callee-saved register(s) mask=1"
    ],
    [
      "a64-neg-w6-handler-rewritten",
      true,
      xavA64W6CatchFn("xfn_w6e5", [
        [sym("add-i12"), 3n, 28n, 2n],
        [sym("add-i"), 3n, 3n, 512n],
        [sym("adr-lbl"), 0n, ".Lj"],
        [sym("str-x"), 0n, 3n, 24n],
        [sym("bl"), "rt_b_car"]
      ], null),
      "catch record field store outside the verified catch-enter sequence"
    ],
    [
      "a64-neg-w6-record-sp-rewritten",
      true,
      xavA64W6CatchFn("xfn_w6e6", [[sym("sub-i"), 0n, 31n, 16n], [sym("str-x"), 0n, 2n, 16n], [sym("bl"), "rt_b_car"]], null),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-w6-throw-above-record-sp",
      true,
      xavA64W6CatchFn("xfn_w6e7", [[sym("add-i"), 31n, 31n, 16n], [sym("bl"), "rt_b_car"], [sym("sub-i"), 31n, 31n, 16n]], null),
      "potential throw outside the frame of its installed catch record"
    ],
    [
      "a64-neg-w6-handler-stack-unknown",
      true,
      xavA64W6CatchFn("xfn_w6e8", [[sym("ldr-x"), 5n, 28n, 208n], [sym("str-x"), 5n, 28n, 208n], [sym("bl"), "rt_b_car"]], null),
      "potential throw with an unknown catch handler stack"
    ],
    [
      "a64-neg-w6-ret-record-installed",
      true,
      xavA64W6InstallThen("xfn_w6e9", [[sym("mov-rr"), 31n, 29n], [sym("ldp-post"), 29n, 30n, 31n, 2n], [sym("ret")]]),
      "ret with own catch record still installed"
    ],
    [
      "a64-neg-w6-tail-record-installed",
      null,
      xavA64W6InstallThen("xfn_w6e10", [[sym("mov-rr"), 31n, 29n], [sym("ldp-post"), 29n, 30n, 31n, 2n], [sym("b"), "xfn:other"]]),
      "tail branch to xfn:other with own catch record still installed"
    ],
    [
      "a64-neg-w6-unwind-tail-record-installed",
      true,
      xavA64W6InstallThen("xfn_w6e11", [
        [sym("ldr-x"), 9n, 28n, 208n],
        [sym("cbz"), 9n, "rt_unwind_return"],
        [sym("ldr-x"), 29n, 9n, 8n],
        [sym("ldr-x"), 16n, 9n, 16n],
        [sym("mov-rr"), 31n, 16n],
        [sym("ldr-x"), 16n, 9n, 24n],
        [sym("br"), 16n]
      ]),
      "catch unwind tail with own catch record still installed"
    ],
    [
      "a64-neg-w6-handler-stack-merge",
      true,
      xavA64W6InstallThen("xfn_w6e12", [
        [sym("cbz"), 3n, ".Lm"],
        [sym("ldr-x"), 16n, 28n, 208n],
        [sym("ldr-x"), 16n, 16n, 0n],
        [sym("str-x"), 16n, 28n, 208n],
        [sym("lbl"), ".Lm"],
        [sym("nop")]
      ]),
      "catch handler stack mismatch at CFG merge"
    ],
    [
      "a64-neg-w6-catch-enter-reordered",
      true,
      xavA64Dump("xfn_w6e13", [
        [sym("lbl"), "xfn_w6e13"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("add-i"), 2n, 1n, 32n],
        [sym("add-i12"), 0n, 28n, 15n],
        [sym("add-i"), 0n, 0n, 1952n],
        [sym("cmp-r"), 2n, 0n],
        [sym("bcond"), "cs", ".Lh"],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("adr-lbl"), 3n, ".Lh"],
        [sym("str-x"), 0n, 2n, 16n],
        [sym("str-x"), 3n, 2n, 24n],
        [sym("str-x"), 2n, 28n, 208n],
        [sym("lbl"), ".Lh"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "catch record field store outside the verified catch-enter sequence"
    ],
    [
      "a64-neg-w6-catch-enter-frameless",
      true,
      xavA64Dump("xfn_w6e14", [
        [sym("lbl"), "xfn_w6e14"],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("add-i"), 2n, 1n, 32n],
        [sym("add-i12"), 0n, 28n, 15n],
        [sym("add-i"), 0n, 0n, 1952n],
        [sym("cmp-r"), 2n, 0n],
        [sym("bcond"), "cs", ".Lh"],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 2n, 16n],
        [sym("adr-lbl"), 0n, ".Lh"],
        [sym("str-x"), 0n, 2n, 24n],
        [sym("str-x"), 2n, 28n, 208n],
        [sym("ldr-x"), 16n, 28n, 208n],
        [sym("ldr-x"), 16n, 16n, 0n],
        [sym("str-x"), 16n, 28n, 208n],
        [sym("lbl"), ".Lh"],
        [sym("ret")]
      ]),
      "catch record installed outside an active x29 frame"
    ],
    [
      "a64-neg-w6-paired-catch-enter-alias",
      true,
      xavA64Dump("xfn_w6e15", [
        [sym("lbl"), "xfn_w6e15"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("add-i"), 2n, 1n, 32n],
        [sym("add-i12"), 0n, 28n, 15n],
        [sym("add-i"), 0n, 0n, 1952n],
        [sym("cmp-r"), 2n, 0n],
        [sym("bcond"), "cs", ".Lh"],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("adr-lbl"), 0n, ".Lh"],
        [sym("stp-off"), 0n, 0n, 2n, 2n],
        [sym("str-x"), 2n, 28n, 208n],
        [sym("lbl"), ".Lh"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "catch record field store outside the verified catch-enter sequence"
    ]
  ];
}

/** Build a framed function (32-byte locals) running `body`; used by the review fixtures. */
// local
/** @param {string} fname @param {readonly unknown[]} body @returns {readonly unknown[]} */
function xavA64W6Framed(fname, body) {
  return xavA64Dump(fname, append(
    [
      [sym("lbl"), fname],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n],
      [sym("sub-i"), 31n, 31n, 32n]
    ],
    append(body, [[sym("mov-rr"), 31n, 29n], [sym("ldp-post"), 29n, 30n, 31n, 2n], [sym("ret")]])
  ));
}

/**
 * Negative W6 fixtures (independent review of the W6 hardening): register-offset index operands, static-address taint
 * laundered through stack/TC words or FP registers, and catch records re-installed while live or built from a stale top.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegW6ReviewCases() {
  return [
    [
      "a64-neg-w6-rv-ldr-rx-frame-index",
      true,
      xavA64W6CloCall("xfn_w6f1", [
        [sym("movz"), 2n, 4n, 0n],
        [sym("movk"), 2n, 4096n, 1n],
        [sym("stur-x"), 2n, 29n, -16n],
        [sym("movz"), 1n, 65520n, 0n],
        [sym("movk"), 1n, 65535n, 1n],
        [sym("movk"), 1n, 65535n, 2n],
        [sym("movk"), 1n, 65535n, 3n],
        [sym("ldr-rx"), 0n, 1n, 29n, 0n]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-rv-ldr-rx-tc-index",
      true,
      xavA64W6CloCall("xfn_w6f2", [
        [sym("movz"), 2n, 4n, 0n],
        [sym("movk"), 2n, 4096n, 1n],
        [sym("str-x"), 2n, 28n, 512n],
        [sym("movz"), 1n, 512n, 0n],
        [sym("ldr-rx"), 0n, 1n, 28n, 0n]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-rv-ldr-rx-static-index",
      true,
      xavA64W6CloCall("xfn_w6f3", [[sym("adr-lbl-add"), 1n, "xstr_7", 2n], [sym("movz"), 2n, 6n, 0n], [sym("ldr-rx"), 0n, 2n, 1n, 0n]]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-rv-str-rx-frame-index",
      true,
      xavA64W6Framed("xfn_w6f4", [[sym("movz"), 1n, 40n, 0n], [sym("str-rx"), 0n, 1n, 29n, 0n]]),
      "forbidden indexed store with frame/stack/TC index x29"
    ],
    [
      "a64-neg-w6-rv-str-rx-tc-index",
      true,
      xavA64Dump("xfn_w6f5", [
        [sym("lbl"), "xfn_w6f5"],
        [sym("movz"), 1n, 504n, 0n],
        [sym("str-rx"), 0n, 1n, 28n, 0n],
        [sym("ret")]
      ]),
      "forbidden indexed store with frame/stack/TC index x28"
    ],
    [
      "a64-neg-w6-rv-str-rx-stack-index",
      true,
      xavA64W6Framed("xfn_w6f6", [[sym("mov-rr"), 2n, 31n], [sym("movz"), 1n, 48n, 0n], [sym("str-rw"), 0n, 1n, 2n, 0n]]),
      "forbidden indexed store with frame/stack/TC index x2"
    ],
    [
      "a64-neg-w6-rv-str-rx-static-index",
      true,
      xavA64Dump("xfn_w6f7", [
        [sym("lbl"), "xfn_w6f7"],
        [sym("adr-lbl"), 1n, "xjtbl_w6"],
        [sym("movz"), 2n, 0n, 0n],
        [sym("str-rx"), 0n, 2n, 1n, 0n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-w6-rv-sa-stack-spill",
      true,
      xavA64W6Framed("xfn_w6f8", [
        [sym("adr-lbl"), 1n, "xjtbl_w6"],
        [sym("stur-x"), 1n, 29n, -16n],
        [sym("ldur-x"), 2n, 29n, -16n],
        [sym("str-x"), 0n, 2n, 0n]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-rv-sa-tc-spill",
      true,
      xavA64Dump("xfn_w6f9", [
        [sym("lbl"), "xfn_w6f9"],
        [sym("adr-lbl"), 1n, "xjtbl_w6"],
        [sym("str-x"), 1n, 28n, 512n],
        [sym("ldr-x"), 2n, 28n, 512n],
        [sym("str-x"), 0n, 2n, 0n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-rv-sa-partial-spill",
      true,
      xavA64W6Framed("xfn_w6f10", [
        [sym("adr-lbl"), 1n, "xjtbl_w6"],
        [sym("stur-x"), 1n, 29n, -16n],
        [sym("stur-w"), 3n, 29n, -16n],
        [sym("ldur-x"), 2n, 29n, -16n],
        [sym("str-x"), 0n, 2n, 0n]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-rv-sa-below-sp",
      true,
      xavA64W6Framed("xfn_w6f11", [
        [sym("stp-pre"), 3n, 4n, 31n, -2n],
        [sym("ldp-post"), 3n, 4n, 31n, 2n],
        [sym("ldur-x"), 2n, 31n, -16n],
        [sym("str-x"), 0n, 2n, 0n]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-rv-sa-fmov",
      true,
      xavA64Dump("xfn_w6f12", [
        [sym("lbl"), "xfn_w6f12"],
        [sym("adr-lbl"), 1n, "xjtbl_w6"],
        [sym("fmov-dx"), 0n, 1n],
        [sym("fmov-xd"), 2n, 0n],
        [sym("str-x"), 0n, 2n, 0n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-rv-sa-scvtf",
      true,
      xavA64Dump("xfn_w6f13", [
        [sym("lbl"), "xfn_w6f13"],
        [sym("adr-lbl"), 1n, "xclo_w6"],
        [sym("scvtf-dx"), 0n, 1n],
        [sym("fadd-d"), 3n, 0n, 4n],
        [sym("fcvtzs-xd"), 2n, 3n],
        [sym("str-x"), 0n, 2n, 0n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-rv-sa-fp-reload",
      true,
      xavA64W6Framed("xfn_w6f14", [
        [sym("adr-lbl"), 1n, "xjtbl_w6"],
        [sym("stur-x"), 1n, 29n, -16n],
        [sym("ldur-d"), 0n, 29n, -16n],
        [sym("fmov-xd"), 2n, 0n],
        [sym("str-x"), 0n, 2n, 0n]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-rv-sa-fp-spill",
      true,
      xavA64W6Framed("xfn_w6f21", [
        [sym("adr-lbl"), 1n, "xjtbl_w6"],
        [sym("fmov-dx"), 0n, 1n],
        [sym("stur-d"), 0n, 29n, -16n],
        [sym("ldur-x"), 2n, 29n, -16n],
        [sym("str-x"), 0n, 2n, 0n]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-rv-sa-neon-lane",
      true,
      xavA64Dump("xfn_w6f22", [
        [sym("lbl"), "xfn_w6f22"],
        [sym("adr-lbl"), 1n, "xjtbl_w6"],
        [sym("v-dup-gpr"), sym("d2"), 0n, 1n],
        [sym("v-umov-d"), 2n, 0n, 1n],
        [sym("str-x"), 0n, 2n, 0n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-w6-rv-sa-spill-static-load",
      true,
      xavA64W6CloCall("xfn_w6f15", [
        [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
        [sym("stur-x"), 1n, 29n, -16n],
        [sym("ldur-x"), 2n, 29n, -16n],
        [sym("ldur-x"), 0n, 2n, 6n]
      ]),
      "unvalidated indirect call blr x16"
    ],
    [
      "a64-neg-w6-rv-reinstall-initial-frame",
      true,
      xavA64W6Framed("xfn_w6f16", [
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("cbz"), 1n, ".Li"],
        [sym("b"), ".Lo"],
        [sym("lbl"), ".Li"],
        [sym("add-i12"), 2n, 28n, 2n],
        [sym("add-i"), 2n, 2n, 512n],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 2n, 16n],
        [sym("adr-lbl"), 0n, ".Lo"],
        [sym("str-x"), 0n, 2n, 24n],
        [sym("str-x"), 2n, 28n, 208n],
        [sym("ldr-x"), 5n, 28n, 208n],
        [sym("add-i12"), 3n, 28n, 2n],
        [sym("add-i"), 3n, 3n, 512n],
        [sym("stp-off"), 5n, 29n, 3n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 3n, 16n],
        [sym("adr-lbl"), 0n, ".Lo"],
        [sym("str-x"), 0n, 3n, 24n],
        [sym("str-x"), 3n, 28n, 208n],
        [sym("lbl"), ".Lo"]
      ]),
      "TC initial catch frame installed while the catch top may be non-null"
    ],
    [
      "a64-neg-w6-rv-reinstall-record",
      true,
      xavA64W6InstallThen("xfn_w6f17", [
        [sym("ldr-x"), 5n, 28n, 208n],
        [sym("stp-off"), 5n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 2n, 16n],
        [sym("adr-lbl"), 0n, ".Lh"],
        [sym("str-x"), 0n, 2n, 24n],
        [sym("str-x"), 2n, 28n, 208n]
      ]),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-w6-rv-record-stale-top",
      true,
      xavA64W6InstallThen("xfn_w6f18", [
        [sym("add-i"), 3n, 1n, 32n],
        [sym("movz"), 12n, 63392n, 0n],
        [sym("add-r"), 11n, 28n, 12n],
        [sym("cmp-r"), 3n, 11n],
        [sym("bcond"), "cs", "rt_err_catch_depth"],
        [sym("stp-off"), 1n, 29n, 3n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 3n, 16n],
        [sym("adr-lbl"), 0n, ".Lh"],
        [sym("str-x"), 0n, 3n, 24n],
        [sym("str-x"), 3n, 28n, 208n]
      ]),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-w6-rv-record-from-link",
      true,
      xavA64W6Framed("xfn_w6f19", [
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("ldr-x"), 4n, 1n, 0n],
        [sym("add-i"), 2n, 4n, 32n],
        [sym("movz"), 12n, 63392n, 0n],
        [sym("add-r"), 11n, 28n, 12n],
        [sym("cmp-r"), 2n, 11n],
        [sym("bcond"), "cs", ".Lo"],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 2n, 16n],
        [sym("adr-lbl"), 0n, ".Lo"],
        [sym("str-x"), 0n, 2n, 24n],
        [sym("str-x"), 2n, 28n, 208n],
        [sym("lbl"), ".Lo"]
      ]),
      "forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-w6-rv-initial-frame-after-call",
      true,
      xavA64W6Framed("xfn_w6f20", [
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("cbz"), 1n, ".Li"],
        [sym("b"), ".Lo"],
        [sym("lbl"), ".Li"],
        [sym("bl"), "rt_b_car"],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("add-i12"), 2n, 28n, 2n],
        [sym("add-i"), 2n, 2n, 512n],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("str-x"), 0n, 2n, 16n],
        [sym("adr-lbl"), 0n, ".Lo"],
        [sym("str-x"), 0n, 2n, 24n],
        [sym("str-x"), 2n, 28n, 208n],
        [sym("lbl"), ".Lo"]
      ]),
      "TC initial catch frame installed while the catch top may be non-null"
    ],
    [
      "a64-neg-w6-rv-unwind-sa-gpr",
      true,
      xavA64W6CatchFn("xfn_w6f21", [
        [sym("adr-lbl"), 19n, "xjtbl_w6"],
        [sym("movz"), 0n, 0n, 0n],
        [sym("mov-rr"), 1n, 31n],
        [sym("bl"), "rt_b_error"]
      ], [[sym("str-x"), 0n, 19n, 0n]]),
      "forbidden store through static code/data label address x19"
    ],
    [
      "a64-neg-w6-rv-unwind-sa-fp",
      true,
      xavA64W6CatchFn("xfn_w6f22", [
        [sym("adr-lbl"), 0n, "xjtbl_w6"],
        [sym("fmov-dx"), 8n, 0n],
        [sym("movz"), 0n, 0n, 0n],
        [sym("mov-rr"), 1n, 31n],
        [sym("bl"), "rt_b_error"]
      ], [[sym("fmov-xd"), 1n, 8n], [sym("str-x"), 0n, 1n, 0n]]),
      "forbidden store through static code/data label address x1"
    ]
  ];
}

/**
 * Positive W6 fixtures: real closure provenance shapes (spill/reload across a call, static closure, csel with nil,
 * TC extra argument, verified rt_tail_guard / rt_alloc_clo / rt_b_funcall uses), d8..d15 save/restore, and the
 * fused multi-value catch-return unwind tail (A8).
 */
// local
/** @returns {readonly unknown[]} */
function xavA64W6PosCases() {
  return [
    [
      "a64-pos-w6-a7-spill-reload",
      true,
      xavA64W6CloCall("xfn_w6p1", [[sym("stur-x"), 0n, 29n, -16n], [sym("bl"), "rt_b_cons"], [sym("ldur-x"), 0n, 29n, -16n]])
    ],
    [
      "a64-pos-w6-a7-static-clo",
      true,
      xavA64W6CloCall("xfn_w6p2", [[sym("adr-lbl-add"), 0n, "xclo_w6p2", 4n]])
    ],
    [
      "a64-pos-w6-a7-csel-nil",
      true,
      xavA64W6CloCall("xfn_w6p3", [[sym("movz"), 16n, 7n, 0n], [sym("csel"), 0n, 0n, 16n, "gt"]])
    ],
    ["a64-pos-w6-a7-tc-extra-arg", true, xavA64W6CloCall("xfn_w6p4", [[sym("ldr-x"), 0n, 28n, 512n]])],
    ["a64-pos-w6-a7-call-result", true, xavA64W6CloCall("xfn_w6p5", [[sym("bl"), "rt_b_car"]])],
    [
      "a64-pos-w6-a7-tail-guard-entry",
      true,
      xavA64W6TailGuard("xfn_w6p6", [[sym("adr-lbl"), 10n, "xfn_w6sib"]])
    ],
    [
      "a64-pos-w6-a7-tail-guard-clo",
      true,
      xavA64W6TailGuard("xfn_w6p7", [
        [sym("and-bm"), 17n, 0n, 0n, 2n],
        [sym("cmp-i"), 17n, 4n],
        [sym("bcond"), "ne", "rt_err_notfn"],
        [sym("mov-rr"), 9n, 0n],
        [sym("ldur-x"), 10n, 9n, 4n]
      ])
    ],
    [
      "a64-pos-w6-a7-alloc-clo",
      true,
      xavA64Dump2("xfn_w6p8", [
        [sym("lbl"), "xfn_w6p8"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl"), 0n, "xfn_w6sib"],
        [sym("movz"), 1n, 1n, 0n],
        [sym("movz"), 2n, 1n, 0n],
        [sym("movz"), 3n, 7n, 0n],
        [sym("bl"), "rt_alloc_clo"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-w6-a7-funcall-argv",
      true,
      xavA64Dump("xfn_w6p9", [
        [sym("lbl"), "xfn_w6p9"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("movz"), 0n, 1n, 0n],
        [sym("sub-i"), 1n, 29n, 16n],
        [sym("bl"), "rt_b_funcall"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-w6-a6-pair-save-restore",
      true,
      xavA64Dump("xfn_w6p10", [
        [sym("lbl"), "xfn_w6p10"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("stp-d-off"), 9n, 8n, 29n, -2n],
        [sym("fmov-dx"), 8n, 0n],
        [sym("fadd-d"), 9n, 8n, 8n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldp-d-off"), 9n, 8n, 29n, -2n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-w6-a6-q-save-restore",
      true,
      xavA64Dump("xfn_w6p11", [
        [sym("lbl"), "xfn_w6p11"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("str-q"), 8n, 31n, 0n],
        [sym("v-add"), sym("s4"), 8n, 0n, 1n],
        [sym("v-dup-elt"), sym("s4"), 8n, 8n, 0n],
        [sym("ldr-q"), 8n, 31n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-w6-rv-literal-spill-across-call",
      true,
      xavA64W6Framed("xfn_w6p15", [
        [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
        [sym("stur-x"), 0n, 29n, -16n],
        [sym("bl"), "rt_b_car"],
        [sym("ldur-x"), 0n, 29n, -16n],
        [sym("movz"), 1n, 7n, 0n],
        [sym("bl"), "rt_b_cons"]
      ])
    ],
    ["a64-pos-w6-rv-ldr-rx-heap", true, xavA64W6CloCall("xfn_w6p16", [[sym("ldr-rx"), 0n, 1n, 2n, 1n]])],
    [
      "a64-pos-w6-rv-static-f64-scvtf",
      true,
      xavA64W6Framed("xfn_w6p18", [
        [sym("adr-lbl-add"), 0n, "xba_df64_1", 5n],
        [sym("tst-bm"), 0n, 0n, 2n],
        [sym("bcond"), "ne", ".Lz"],
        [sym("sbfm"), 0n, 0n, 3n, 63n],
        [sym("scvtf-dx"), 0n, 0n],
        [sym("fmov-dd"), 1n, 0n],
        [sym("lbl"), ".Lz"]
      ])
    ],
    [
      "a64-pos-w6-rv-str-rx-heap",
      true,
      xavA64Dump("xfn_w6p17", [[sym("lbl"), "xfn_w6p17"], [sym("str-rx"), 3n, 1n, 2n, 1n], [sym("ret")]])
    ],
    ["a64-pos-w6-catch-fn-call", true, xavA64W6CatchFn("xfn_w6p13", [[sym("bl"), "rt_b_car"]], null)],
    [
      "a64-pos-w6-catch-fn-throw",
      true,
      xavA64W6CatchFn("xfn_w6p14", [[sym("movz"), 0n, 0n, 0n], [sym("mov-rr"), 1n, 31n], [sym("bl"), "rt_b_error"]], null)
    ],
    [
      "a64-pos-w6-a8-fused-mv-catch-ret",
      true,
      xavA64Dump("xfn_w6p12", [
        [sym("lbl"), "xfn_w6p12"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("ldr-x"), 9n, 28n, 208n],
        [sym("cbz"), 9n, "rt_unwind_return"],
        [sym("movz"), 16n, 2n, 0n],
        [sym("str-x"), 16n, 28n, 216n],
        [sym("ldr-x"), 16n, 9n, 8n],
        [sym("str-x"), 16n, 28n, 224n],
        [sym("ldr-x"), 16n, 9n, 0n],
        [sym("str-x"), 16n, 28n, 208n],
        [sym("ldp-off"), 29n, 16n, 9n, 1n],
        [sym("mov-rr"), 31n, 16n],
        [sym("ldr-x"), 16n, 9n, 24n],
        [sym("br"), 16n]
      ])
    ],
    [
      "a64-pos-w6-catch-enter-paired-5",
      true,
      xavA64Dump("xfn_w6p19", [
        [sym("lbl"), "xfn_w6p19"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 144n],
        [sym("stp-off"), 20n, 19n, 29n, -3n],
        [sym("stp-off"), 22n, 21n, 29n, -5n],
        [sym("stp-off"), 24n, 23n, 29n, -7n],
        [sym("stur-x"), 25n, 29n, -72n],
        [sym("stp-d-off"), 9n, 8n, 29n, -11n],
        [sym("stp-d-off"), 11n, 10n, 29n, -13n],
        [sym("stp-d-off"), 13n, 12n, 29n, -15n],
        [sym("stp-d-off"), 15n, 14n, 29n, -17n],
        [sym("ldr-x"), 1n, 28n, 208n],
        [sym("cbz"), 1n, ".Lz"],
        [sym("add-i"), 2n, 1n, 32n],
        [sym("add-i12"), 0n, 28n, 15n],
        [sym("add-i"), 0n, 0n, 1952n],
        [sym("cmp-r"), 2n, 0n],
        [sym("bcond"), "cs", "rt_err_catch_depth"],
        [sym("b"), ".Lg"],
        [sym("lbl"), ".Lz"],
        [sym("add-i12"), 2n, 28n, 2n],
        [sym("add-i"), 2n, 2n, 512n],
        [sym("lbl"), ".Lg"],
        [sym("stp-off"), 1n, 29n, 2n, 0n],
        [sym("mov-rr"), 0n, 31n],
        [sym("adr-lbl"), 16n, ".Lh"],
        [sym("stp-off"), 0n, 16n, 2n, 2n],
        [sym("str-x"), 2n, 28n, 208n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("bl"), "rt_b_car"],
        [sym("ldr-x"), 16n, 28n, 208n],
        [sym("ldr-x"), 16n, 16n, 0n],
        [sym("str-x"), 16n, 28n, 208n],
        [sym("b"), ".Ld"],
        [sym("lbl"), ".Lh"],
        [sym("ldp-off"), 20n, 19n, 29n, -3n],
        [sym("ldp-off"), 22n, 21n, 29n, -5n],
        [sym("ldp-off"), 24n, 23n, 29n, -7n],
        [sym("ldur-x"), 25n, 29n, -72n],
        [sym("ldp-d-off"), 9n, 8n, 29n, -11n],
        [sym("ldp-d-off"), 11n, 10n, 29n, -13n],
        [sym("ldp-d-off"), 13n, 12n, 29n, -15n],
        [sym("ldp-d-off"), 15n, 14n, 29n, -17n],
        [sym("lbl"), ".Ld"],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-vec-sub-bitwise-ishld",
      true,
      xavA64Dump("xfn_w7p1", [
        [sym("lbl"), "xfn_w7p1"],
        [sym("v-sub"), sym("d2"), 0n, 1n, 2n],
        [sym("v-fsub"), sym("d2"), 3n, 0n, 1n],
        [sym("v-fsub"), sym("s4"), 4n, 2n, 3n],
        [sym("v-and"), sym("b16"), 5n, 0n, 1n],
        [sym("v-eor"), sym("b16"), 6n, 5n, 2n],
        [sym("v-eor"), 7n, 6n, 3n],
        [sym("dmb-ishld")],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-vec-sub-d8-save-restore",
      true,
      xavA64Dump("xfn_w7p2", [
        [sym("lbl"), "xfn_w7p2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("str-q"), 8n, 31n, 0n],
        [sym("v-fsub"), sym("d2"), 8n, 0n, 1n],
        [sym("v-eor"), 8n, 8n, 2n],
        [sym("ldr-q"), 8n, 31n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-cmp-ne-fallthrough-staged-err",
      true,
      xavA64Dump("xfn_a64_ne_ub1", [
        [sym("lbl"), "xfn_a64_ne_ub1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("movz"), 16n, 7n, 0n],
        [sym("stur-x"), 16n, 29n, -16n],
        [sym("cmp-i"), 0n, 1n],
        [sym("bcond"), "ne", ".Lskip"],
        [sym("sub-i"), 1n, 29n, 16n],
        [sym("bl"), "rt_b_error"],
        [sym("lbl"), ".Lskip"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ]
  ];
}

/** Negative AArch64 MIR fixtures for v-sub/v-fsub/v-and/v-eor operand validation, d8..d15 saves, and fsa-m taint. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegVecCases() {
  return [
    [
      "a64-neg-v-fsub-bad-arr",
      null,
      xavA64Dump("xfn_w7n1", [[sym("lbl"), "xfn_w7n1"], [sym("v-fsub"), sym("b16"), 0n, 1n, 2n], [sym("ret")]]),
      "invalid NEON 3-reg"
    ],
    [
      "a64-neg-v-and-bad-arr",
      null,
      xavA64Dump("xfn_w7n2", [[sym("lbl"), "xfn_w7n2"], [sym("v-and"), sym("s4"), 0n, 1n, 2n], [sym("ret")]]),
      "invalid NEON 3-reg"
    ],
    [
      "a64-neg-v-eor-bad-arr",
      null,
      xavA64Dump("xfn_w7n3", [[sym("lbl"), "xfn_w7n3"], [sym("v-eor"), sym("d2"), 0n, 1n, 2n], [sym("ret")]]),
      "invalid NEON v-eor"
    ],
    [
      "a64-neg-v-eor-4arg-bad-reg",
      null,
      xavA64Dump("xfn_w7n4", [[sym("lbl"), "xfn_w7n4"], [sym("v-eor"), 32n, 0n, 1n], [sym("ret")]]),
      "invalid NEON v-eor"
    ],
    [
      "a64-neg-v-sub-bad-reg",
      null,
      xavA64Dump("xfn_w7n5", [[sym("lbl"), "xfn_w7n5"], [sym("v-sub"), sym("d2"), 32n, 0n, 1n], [sym("ret")]]),
      "invalid NEON 3-reg"
    ],
    [
      "a64-neg-v-fsub-d8-clobber",
      null,
      xavA64Dump("xfn_w7n6", [[sym("lbl"), "xfn_w7n6"], [sym("v-fsub"), sym("d2"), 8n, 0n, 1n], [sym("ret")]]),
      "callee-saved"
    ],
    [
      "a64-neg-v-sub-d9-clobber",
      null,
      xavA64Dump("xfn_w7n7", [[sym("lbl"), "xfn_w7n7"], [sym("v-sub"), sym("s4"), 9n, 0n, 1n], [sym("ret")]]),
      "callee-saved"
    ],
    [
      "a64-neg-v-and-d10-clobber",
      null,
      xavA64Dump("xfn_w7n8", [[sym("lbl"), "xfn_w7n8"], [sym("v-and"), sym("b16"), 10n, 0n, 1n], [sym("ret")]]),
      "callee-saved"
    ],
    [
      "a64-neg-v-eor-5arg-d11-clobber",
      null,
      xavA64Dump("xfn_w7n9", [[sym("lbl"), "xfn_w7n9"], [sym("v-eor"), sym("b16"), 11n, 0n, 1n], [sym("ret")]]),
      "callee-saved"
    ],
    [
      "a64-neg-v-eor-4arg-d12-clobber",
      null,
      xavA64Dump("xfn_w7n10", [[sym("lbl"), "xfn_w7n10"], [sym("v-eor"), 12n, 0n, 1n], [sym("ret")]]),
      "callee-saved"
    ],
    [
      "a64-neg-v-eor-4arg-fsa-launder",
      null,
      xavA64Dump("xfn_w7n11", [
        [sym("lbl"), "xfn_w7n11"],
        [sym("adr-lbl"), 0n, "xglb_secret"],
        [sym("fmov-dx"), 0n, 0n],
        [sym("v-eor"), 1n, 0n, 2n],
        [sym("fmov-xd"), 3n, 1n],
        [sym("str-x"), 4n, 3n, 0n],
        [sym("ret")]
      ]),
      "static code/data label"
    ]
  ];
}

/**
 * Positive AArch64 fixtures for R1074: jump-table `mov-rr` copy `ubnd`, GC stack-slot in-place `and-bm` tag-tests,
 * and callee-saved `x19` `k48` discriminant propagation across `bl`.
 */
/** @returns {readonly unknown[]} */
function xavA64PosR1074Cases() {
  const sink = [
    [sym("lbl"), "xfn_r1074s"],
    [sym("movz"), 5n, 7n, 0n],
    [sym("stur-x"), 5n, 0n, -2n],
    [sym("movz"), 0n, 7n, 0n],
    [sym("ret")]
  ];
  const hlp = [[sym("lbl"), "xfn_r1074h"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]];
  return [
    [
      "a64-pos-r1074-jtbl-mov-rr-copy-ubnd",
      null,
      xavA64JtblDump("xfn_r1074jp", [
        [sym("lbl"), "xfn_r1074jp"],
        [sym("sbfm"), 16n, 0n, 3n, 63n],
        [sym("mov-rr"), 17n, 16n],
        [sym("cmp-i"), 16n, 2n],
        [sym("bcond"), "cs", "xjtd_r1074"],
        [sym("adr-lbl"), 16n, "xjtbl_r1074"],
        [sym("ldr-rx"), 16n, 16n, 17n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_r1074"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")],
        [sym("lbl"), "xjtd_r1074"],
        [sym("movz"), 0n, 15n, 0n],
        [sym("ret")]
      ], [["xjtbl_r1074", "xjta_r1074", "xjtd_r1074"]])
    ],
    [
      "a64-pos-r1074-gc-slot-andbm-cbnz",
      null,
      xavA64CspTDump(
        "xfn_r1074gp1",
        2n,
        [
          [sym("lbl"), "xfn_r1074gp1"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("movz"), 16n, 2n, 0n],
          [sym("stp-off"), 19n, 16n, 29n, -2n],
          [sym("stur-x"), 0n, 29n, -24n],
          [sym("ldur-x"), 6n, 29n, -24n],
          [sym("and-bm"), 6n, 6n, 0n, 2n],
          [sym("cbnz"), 6n, ".Lno"],
          [sym("ldur-x"), 0n, 29n, -24n],
          [sym("ubfm"), 2n, 0n, 62n, 61n],
          [sym("stur-x"), 2n, 29n, -24n],
          [sym("bl"), "rt_b_cons"],
          [sym("lbl"), ".Lno"],
          [sym("ldur-x"), 19n, 29n, -16n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r1074-gc-slot-andbm-cmp-bne",
      null,
      xavA64CspTDump(
        "xfn_r1074gp2",
        2n,
        [
          [sym("lbl"), "xfn_r1074gp2"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("movz"), 16n, 2n, 0n],
          [sym("stp-off"), 19n, 16n, 29n, -2n],
          [sym("stur-x"), 0n, 29n, -24n],
          [sym("ldur-x"), 6n, 29n, -24n],
          [sym("and-bm"), 6n, 6n, 0n, 2n],
          [sym("cmp-i"), 6n, 0n],
          [sym("bcond"), "ne", ".Lno"],
          [sym("ldur-x"), 0n, 29n, -24n],
          [sym("ubfm"), 2n, 0n, 62n, 61n],
          [sym("stur-x"), 2n, 29n, -24n],
          [sym("bl"), "rt_b_cons"],
          [sym("lbl"), ".Lno"],
          [sym("ldur-x"), 19n, 29n, -16n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r1074-sa-find-k48-x19-bl",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r1074kp",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r1074kp"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_r1074kg"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_r1074s"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r1074kg",
            1n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r1074kg"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("movz"), 16n, 1n, 0n],
              [sym("stp-off"), 19n, 16n, 29n, -2n],
              [sym("cbz"), 0n, ".Lok"],
              [sym("movz"), 19n, 12104n, 0n],
              [sym("movk"), 19n, 341n, 1n],
              [sym("bl"), "xfn_r1074h"],
              [sym("mov-rr"), 1n, 0n],
              [sym("mov-rr"), 0n, 19n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldur-x"), 19n, 29n, -16n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_r1074h", 0n, 32n, true, hlp],
          ["xfn_r1074s", 0n, 32n, true, sink]
        ]
      ]
    ]
  ];
}

/**
 * Negative AArch64 fixtures for R1074: clobbered/OOB `mov-rr` jump-table copies, clobbered stack-slot/NZCV tag-tests,
 * and caller-saved `x9` or non-GC-safe `x19` `k48` across `bl`.
 */
/** @returns {readonly unknown[]} */
function xavA64NegR1074Cases() {
  const sink = [
    [sym("lbl"), "xfn_r1074sn"],
    [sym("movz"), 5n, 7n, 0n],
    [sym("stur-x"), 5n, 0n, -2n],
    [sym("movz"), 0n, 7n, 0n],
    [sym("ret")]
  ];
  const hlp = [[sym("lbl"), "xfn_r1074hn"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]];
  return [
    [
      "a64-neg-r1074-jtbl-mov-rr-clob",
      null,
      xavA64JtblDump("xfn_r1074jn1", [
        [sym("lbl"), "xfn_r1074jn1"],
        [sym("sbfm"), 16n, 0n, 3n, 63n],
        [sym("mov-rr"), 17n, 16n],
        [sym("add-i"), 17n, 17n, 1n],
        [sym("cmp-i"), 16n, 2n],
        [sym("bcond"), "cs", "xjtd_r1074n1"],
        [sym("adr-lbl"), 16n, "xjtbl_r1074n1"],
        [sym("ldr-rx"), 16n, 16n, 17n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_r1074n1"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")],
        [sym("lbl"), "xjtd_r1074n1"],
        [sym("movz"), 0n, 15n, 0n],
        [sym("ret")]
      ], [["xjtbl_r1074n1", "xjta_r1074n1", "xjtd_r1074n1"]]),
      "not proven in [0, 2)"
    ],
    [
      "a64-neg-r1074-jtbl-mov-rr-oob",
      null,
      xavA64JtblDump("xfn_r1074jn2", [
        [sym("lbl"), "xfn_r1074jn2"],
        [sym("sbfm"), 16n, 0n, 3n, 63n],
        [sym("mov-rr"), 17n, 16n],
        [sym("cmp-i"), 16n, 3n],
        [sym("bcond"), "cs", "xjtd_r1074n2"],
        [sym("adr-lbl"), 16n, "xjtbl_r1074n2"],
        [sym("ldr-rx"), 16n, 16n, 17n, 1n],
        [sym("br"), 16n],
        [sym("lbl"), "xjta_r1074n2"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("ret")],
        [sym("lbl"), "xjtd_r1074n2"],
        [sym("movz"), 0n, 15n, 0n],
        [sym("ret")]
      ], [["xjtbl_r1074n2", "xjta_r1074n2", "xjtd_r1074n2"]]),
      "exceeds table span 2"
    ],
    [
      "a64-neg-r1074-gc-slot-andbm-clob-slot",
      null,
      xavA64CspTDump(
        "xfn_r1074gn1",
        2n,
        [
          [sym("lbl"), "xfn_r1074gn1"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("movz"), 16n, 2n, 0n],
          [sym("stp-off"), 19n, 16n, 29n, -2n],
          [sym("stur-x"), 0n, 29n, -24n],
          [sym("ldur-x"), 6n, 29n, -24n],
          [sym("and-bm"), 6n, 6n, 0n, 2n],
          [sym("stur-x"), 1n, 29n, -24n],
          [sym("cbnz"), 6n, ".Lno"],
          [sym("ldur-x"), 0n, 29n, -24n],
          [sym("ubfm"), 2n, 0n, 62n, 61n],
          [sym("stur-x"), 2n, 29n, -24n],
          [sym("bl"), "rt_b_cons"],
          [sym("lbl"), ".Lno"],
          [sym("ldur-x"), 19n, 29n, -16n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "R1 violation"
    ],
    [
      "a64-neg-r1074-gc-slot-andbm-clob-flags",
      null,
      xavA64CspTDump(
        "xfn_r1074gn2",
        2n,
        [
          [sym("lbl"), "xfn_r1074gn2"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("movz"), 16n, 2n, 0n],
          [sym("stp-off"), 19n, 16n, 29n, -2n],
          [sym("stur-x"), 0n, 29n, -24n],
          [sym("ldur-x"), 6n, 29n, -24n],
          [sym("and-bm"), 6n, 6n, 0n, 2n],
          [sym("cmp-i"), 6n, 0n],
          [sym("cmp-i"), 1n, 0n],
          [sym("bcond"), "ne", ".Lno"],
          [sym("ldur-x"), 0n, 29n, -24n],
          [sym("ubfm"), 2n, 0n, 62n, 61n],
          [sym("stur-x"), 2n, 29n, -24n],
          [sym("bl"), "rt_b_cons"],
          [sym("lbl"), ".Lno"],
          [sym("ldur-x"), 19n, 29n, -16n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "R1 violation"
    ],
    [
      "a64-neg-r1074-sa-find-k48-x9-bl",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r1074kn1",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r1074kn1"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_r1074kg1"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_r1074sn"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r1074kg1",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r1074kg1"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lok"],
              [sym("movz"), 9n, 12104n, 0n],
              [sym("movk"), 9n, 341n, 1n],
              [sym("bl"), "xfn_r1074hn"],
              [sym("mov-rr"), 1n, 0n],
              [sym("mov-rr"), 0n, 9n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_r1074hn", 0n, 32n, true, hlp],
          ["xfn_r1074sn", 0n, 32n, true, sink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
    ],
    [
      "a64-neg-r1074-sa-find-k48-x19-tag1-bl",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r1074kn2",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r1074kn2"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_r1074kg2"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_r1074sn"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r1074kg2",
            1n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r1074kg2"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("movz"), 16n, 1n, 0n],
              [sym("stp-off"), 19n, 16n, 29n, -2n],
              [sym("cbz"), 0n, ".Lok"],
              [sym("movz"), 19n, 12105n, 0n],
              [sym("movk"), 19n, 341n, 1n],
              [sym("bl"), "xfn_r1074hn"],
              [sym("mov-rr"), 1n, 0n],
              [sym("mov-rr"), 0n, 19n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldur-x"), 19n, 29n, -16n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_r1074hn", 0n, 32n, true, hlp],
          ["xfn_r1074sn", 0n, 32n, true, sink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_r1074sn (stores through parameter)"
    ]
  ];
}

