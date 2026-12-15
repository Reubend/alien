// [Alien pure view (js) | 36 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)

/**
 * Negative security regressions attacking NHR r12/r13 dominance, fake mid-stream headers, trap/unwind calls while
 * r12/r13 borrowed, offset-0 saves, indirect rsp-aliased slot overwrites, and symbol shadowing.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrCases() {
  return [
    [
      "s1-neg-nhr-unordered-write-after-pop",
      true,
      xavPolDump("xfn_s1n23", 0n, [[0n, "xfn_s1n23"], [18n, 12n], [19n, 12n], [4n, 12n, 42n], [21n]]),
      "unauthorized write to nursery pointer r12"
    ],
    [
      "s1-neg-nhr-dead-block-live-read-r12",
      true,
      xavPolDump(
        "xfn_s1n24",
        0n,
        [[0n, "xfn_s1n24"], [1n, 0n, 12n], [21n], [0n, 90n], [18n, 12n], [19n, 12n], [21n]]
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r12"
    ],
    [
      "s1-neg-nhr-pre-init-read-r12",
      true,
      xavPolDump("xfn_s1n25", 0n, [[0n, "xfn_s1n25"], [18n, 12n], [1n, 0n, 12n], [19n, 12n], [21n]]),
      "R4 violation: read of unsaved/uninitialized heap reg r12"
    ],
    [
      "s1-neg-nhr-setcc-leak-upper-r13",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n25b",
            0n,
            112n,
            null,
            [
              [0n, "xfn_s1n25b"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [28n, 7n, 7n],
              [140n, "e", 13n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r13"
    ],
    [
      "s1-neg-nhr-setcc-cross-label-zext",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n25c",
            0n,
            112n,
            null,
            [
              [0n, "xfn_s1n25c"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [28n, 7n, 7n],
              [5n, "e", 90n],
              [140n, "e", 13n],
              [0n, 90n],
              [141n, 13n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r13"
    ],
    [
      "s1-neg-nhr-branch-skipped-restore",
      true,
      xavPolDump(
        "xfn_s1n26",
        0n,
        [
          [0n, "xfn_s1n26"],
          [18n, 12n],
          [4n, 12n, 1n],
          [28n, 7n, 7n],
          [5n, "e", 80n],
          [19n, 12n],
          [21n],
          [0n, 80n],
          [21n]
        ]
      ),
      "R3 violation: ret with non-zero rsp=-8"
    ],
    [
      "s1-neg-nhr-push-rax-pop-r12",
      true,
      xavPolDump(
        "xfn_s1n27",
        0n,
        [[0n, "xfn_s1n27"], [18n, 0n], [19n, 12n], [18n, 12n], [19n, 12n], [21n]]
      ),
      "unauthorized write to nursery pointer r12"
    ],
    [
      "s1-neg-nhr-midstream-fake-header",
      true,
      xavPolDump(
        "xfn_s1n28",
        0n,
        [
          [0n, "xfn_s1n28"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 16n],
          [20n, 1515870755n],
          [3n, 5n, -16n, 12n],
          [4n, 12n, 1n],
          [2n, 12n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "unauthorized write to nursery pointer r12"
    ],
    [
      "s1-neg-soffs-framed-offset0-save",
      true,
      xavPolDump(
        "xfn_s1n29",
        0n,
        [
          [0n, "xfn_s1n29"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [3n, 5n, 0n, 3n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "R3/R4 write overlaps protected frame header/retaddr"
    ],
    [
      "s1-neg-soffs-unframed-offset0-save",
      true,
      xavPolDump("xfn_s1n30", 0n, [[0n, "xfn_s1n30"], [3n, 4n, 0n, 3n], [21n]]),
      "unframed write overlaps saved rbp/caller frame"
    ],
    [
      "s1-neg-compact-r12-calls-unwind-sibling",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n31",
            0n,
            80n,
            true,
            [[0n, "xfn_s1n31"], [18n, 12n], [4n, 12n, 9n], [9n, "xfn_s1n31_uw"], [19n, 12n], [21n]]
          ],
          ["xfn_s1n31_uw", 0n, 80n, true, [[0n, "xfn_s1n31_uw"], [4n, 7n, 7n], [7n, "rt_unwind_return"]]]
        ]
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-framed-nhr-calls-b-error-sibling",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n32",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n32"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 12n, 9n],
              [9n, "xfn_s1n32_err"],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1n32_err",
            0n,
            80n,
            true,
            [[0n, "xfn_s1n32_err"], [4n, 7n, 0n], [4n, 6n, 0n], [7n, "rt_b_error"]]
          ]
        ]
      ),
      "xfn_s1n32@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
    ],
    [
      "s1-neg-compact-r12-tierA-calls-prim-oob",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_s1n33",
            0n,
            80n,
            true,
            [[0n, "xfn_s1n33"], [18n, 12n], [4n, 12n, 9n], [9n, "xfn_s1n33_oob"], [19n, 12n], [21n]]
          ],
          [
            "xfn_s1n33_oob",
            0n,
            80n,
            true,
            [[0n, "xfn_s1n33_oob"], [12n, 4n, 8n], [9n, "rt_prim_oob"], [11n, 4n, 8n], [21n]]
          ]
        ]
      ),
      "R4 violation: trap-reaching call xfn_s1n33_oob while r12/r13 compact-saved"
    ],
    [
      "s1-neg-compact-r12-direct-unwind-return",
      true,
      xavPolDump(
        "xfn_s1n34",
        0n,
        [
          [0n, "xfn_s1n34"],
          [18n, 12n],
          [4n, 12n, 9n],
          [4n, 7n, 7n],
          [9n, "rt_unwind_return"],
          [19n, 12n],
          [21n]
        ]
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-compact-merge-r12-vs-rax",
      true,
      xavPolDump(
        "xfn_s1n35",
        0n,
        [
          [0n, "xfn_s1n35"],
          [28n, 7n, 7n],
          [5n, "e", 80n],
          [18n, 12n],
          [7n, 81n],
          [0n, 80n],
          [18n, 0n],
          [0n, 81n],
          [19n, 0n],
          [21n],
          [0n, 90n],
          [19n, 12n],
          [21n]
        ]
      ),
      "MIR saved-root slot offsets mismatch at merge"
    ],
    [
      "s1-neg-compact-lea-rsp-overwrite-r12",
      true,
      xavPolDump(
        "xfn_s1n36",
        0n,
        [[0n, "xfn_s1n36"], [18n, 12n], [14n, 0n, 4n, 0n], [3n, 0n, 0n, 1n], [19n, 12n], [21n]]
      ),
      "R3/R4 write overwrites saved callee-saved register slot"
    ],
    [
      "s1-neg-nhr-shadow-rt-symbol",
      true,
      xavPolDump("rt_alloc", 0n, [[0n, "rt_alloc"], [4n, 0n, 1n], [21n]]),
      "forbidden rt_* label definition in user/std IR: rt_alloc"
    ],
    [
      "s1-neg-nhr-jtbl-skipped-restore",
      true,
      xavPolJtblDump(
        "xfn_s1n38",
        0n,
        [
          [0n, "xfn_s1n38"],
          [18n, 12n],
          [4n, 12n, 1n],
          [31n, 7n, 1n],
          [15n, 11n, "xjtbl_s1n38"],
          [44n, 11n, 11n, 7n],
          [60n, 11n],
          [0n, "xjta_s1n38"],
          [19n, 12n],
          [21n],
          [0n, "xjtd_s1n38"],
          [21n]
        ],
        [["xjtbl_s1n38", "xjta_s1n38", "xjtd_s1n38"]]
      ),
      "R3 violation: ret with non-zero rsp=-8"
    ]
  ];
}

/**
 * S1 no-heap-regs read guard across CFG joins: an arm that skips the write or reloads the save slot reaches the
 * join holding the caller's heap register, so the read after the join must stay rejected (key 39 merges by OR).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrJoinCases() {
  return [
    [
      "s1-neg-nhr-join-skips-write-r13",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n25d",
            0n,
            112n,
            null,
            [
              [0n, "xfn_s1n25d"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [28n, 7n, 7n],
              [5n, "e", 91n],
              [7n, 92n],
              [0n, 91n],
              [4n, 13n, 2n],
              [7n, 92n],
              [0n, 92n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r13"
    ],
    [
      "s1-neg-nhr-join-restored-r13",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n25e",
            0n,
            112n,
            null,
            [
              [0n, "xfn_s1n25e"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [28n, 7n, 7n],
              [4n, 13n, 2n],
              [5n, "e", 91n],
              [2n, 13n, 5n, -24n],
              [7n, 92n],
              [0n, 91n],
              [7n, 92n],
              [0n, 92n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r13"
    ],
    [
      "s1-neg-nhr-join-skips-write-r12",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n25f",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n25f"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [28n, 7n, 7n],
              [5n, "e", 91n],
              [7n, 92n],
              [0n, 91n],
              [4n, 12n, 2n],
              [7n, 92n],
              [0n, 92n],
              [1n, 0n, 12n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r12"
    ],
    [
      "s1-neg-nhr-join-restored-r12",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n25g",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n25g"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [28n, 7n, 7n],
              [4n, 12n, 2n],
              [5n, "e", 91n],
              [2n, 12n, 5n, -16n],
              [7n, 92n],
              [0n, 91n],
              [7n, 92n],
              [0n, 92n],
              [1n, 0n, 12n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r12"
    ]
  ];
}

/**
 * Framed unguarded 0x5A5A5A23 no-heap-regs fixture: saves r12 at [rbp-16] and r13 at [rbp-24] (rsp=-40, `body`
 * starts at index 7), runs `body`, then restores both registers and returns.
 */
// local
/** @param {string} fname @param {readonly unknown[]} body @returns {readonly unknown[]} */
function xavPolNhrFrDump(fname, body) {
  return xavPolDump(
    fname,
    0n,
    append(
      [
        [0n, fname],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1515870755n],
        [12n, 4n, 24n],
        [3n, 5n, -16n, 12n],
        [3n, 5n, -24n, 13n]
      ],
      append(body, [[2n, 12n, 5n, -16n], [2n, 13n, 5n, -24n], [1n, 4n, 5n], [19n, 5n], [21n]])
    )
  );
}

/**
 * S1 no-heap-regs save-slot reads: a live r12/r13 save slot holds the caller's heap register, so every load that may
 * read it other than the exact `(2 12|13 5 <slot>)` restore is refused, whatever its base, width or register file,
 * and so is the two-function leak of the caller's r13 into a GC-root register.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrSlotCases() {
  const slot = "R4 violation: read of saved heap-register slot in no-heap-regs function";
  return [
    [
      "s1-neg-nhr-slot-rsp-alias-join-r13",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n49",
            0n,
            112n,
            null,
            [
              [0n, "xfn_s1n49"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [28n, 7n, 7n],
              [4n, 13n, 2n],
              [5n, "e", 91n],
              [2n, 13n, 4n, 8n],
              [7n, 92n],
              [0n, 91n],
              [7n, 92n],
              [0n, 92n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      ("xfn_s1n49@13: " + slot)
    ],
    [
      "s1-neg-nhr-slot-fp-copy-reload",
      true,
      xavPolNhrFrDump("xfn_s1n50", [[1n, 9n, 5n], [2n, 13n, 9n, -24n], [1n, 0n, 13n]]),
      ("xfn_s1n50@8: " + slot)
    ],
    [
      "s1-neg-nhr-slot-lea-reload",
      true,
      xavPolNhrFrDump("xfn_s1n51", [[14n, 9n, 5n, -24n], [2n, 13n, 9n, 0n], [1n, 0n, 13n]]),
      ("xfn_s1n51@8: " + slot)
    ],
    [
      "s1-neg-nhr-slot-partial-mov32",
      true,
      xavPolNhrFrDump("xfn_s1n52", [[135n, 13n, 5n, -24n], [1n, 0n, 13n]]),
      ("xfn_s1n52@7: " + slot)
    ],
    [
      "s1-neg-nhr-slot-partial-movzx8",
      true,
      xavPolNhrFrDump("xfn_s1n53", [[38n, 13n, 5n, -24n], [1n, 0n, 13n]]),
      ("xfn_s1n53@7: " + slot)
    ],
    [
      "s1-neg-nhr-slot-partial-movsx16",
      true,
      xavPolNhrFrDump("xfn_s1n54", [[143n, 13n, 5n, -24n], [1n, 0n, 13n]]),
      ("xfn_s1n54@7: " + slot)
    ],
    [
      "s1-neg-nhr-slot-direct-read-rax",
      true,
      xavPolNhrFrDump("xfn_s1n55", [[2n, 0n, 5n, -24n]]),
      ("xfn_s1n55@7: " + slot)
    ],
    [
      "s1-neg-nhr-slot-xmm-roundtrip",
      true,
      xavPolNhrFrDump("xfn_s1n56", [[95n, 0n, 5n, -24n], [80n, 13n, 0n], [1n, 0n, 13n]]),
      ("xfn_s1n56@7: " + slot)
    ],
    [
      "s1-neg-nhr-slot-unknown-offset-fp",
      true,
      xavPolNhrFrDump("xfn_s1n57", [[1n, 9n, 5n], [23n, 9n, 7n], [2n, 13n, 9n, -24n], [1n, 0n, 13n]]),
      "xfn_s1n57@9: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-slot-framed-sib",
      true,
      xavPolNhrFrDump("xfn_s1n58", [[4n, 9n, -3n], [44n, 13n, 5n, 9n], [1n, 0n, 13n]]),
      "xfn_s1n58@8: R4 violation: SIB load through a frame register in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-slot-compact-sib",
      true,
      xavPolDump(
        "xfn_s1n59",
        0n,
        [[0n, "xfn_s1n59"], [18n, 12n], [4n, 9n, 0n], [44n, 0n, 4n, 9n], [19n, 12n], [21n]]
      ),
      "xfn_s1n59@3: R4 violation: SIB load through a frame register in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-slot-two-fn-gc-root",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n60",
            2n,
            80n,
            true,
            [
              [0n, "xfn_s1n60"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 2n],
              [18n, 3n],
              [20n, 7n],
              [12n, 4n, 64n],
              [9n, "xfn_s1n60_leak"],
              [1n, 3n, 0n],
              [4n, 7n, 7n],
              [4n, 6n, 7n],
              [9n, "rt_b_cons"],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1n60_leak",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n60_leak"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [2n, 13n, 4n, 8n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      ("xfn_s1n60_leak@7: " + slot)
    ]
  ];
}

/**
 * More S1 no-heap-regs save-slot and caller-frame reads: a slot reloaded into the other heap register, a slot read
 * after its restore, wide and misaligned overlaps, the caller's rbp in a compact frame, a SIB frame index, and callees
 * reading a borrowing caller's slots above their return address at known and unknown offsets or via their saved rbp.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrSlot2Cases() {
  const slot = "R4 violation: read of saved heap-register slot in no-heap-regs function";
  const caller = "R4 violation: no-heap-regs function reads its caller's frame";
  return [
    [
      "s1-neg-nhr-slot-cross-reg-reload",
      true,
      xavPolNhrFrDump("xfn_s1n61", [[2n, 12n, 5n, -24n], [1n, 0n, 12n]]),
      ("xfn_s1n61@7: " + slot)
    ],
    [
      "s1-neg-nhr-slot-read-after-restore",
      true,
      xavPolNhrFrDump("xfn_s1n62", [[4n, 12n, 1n], [2n, 12n, 5n, -16n], [2n, 0n, 5n, -16n]]),
      ("xfn_s1n62@9: " + slot)
    ],
    [
      "s1-neg-nhr-slot-ymm-wide",
      true,
      xavPolNhrFrDump("xfn_s1n63", [[106n, 0n, 5n, -24n]]),
      ("xfn_s1n63@7: " + slot)
    ],
    [
      "s1-neg-nhr-slot-misaligned",
      true,
      xavPolNhrFrDump("xfn_s1n64", [[2n, 0n, 5n, -20n]]),
      ("xfn_s1n64@7: " + slot)
    ],
    [
      "s1-neg-nhr-slot-compact-caller-rbp",
      true,
      xavPolDump("xfn_s1n65", 0n, [[0n, "xfn_s1n65"], [18n, 12n], [2n, 0n, 5n, -16n], [19n, 12n], [21n]]),
      "xfn_s1n65@2: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-slot-sib-frame-index",
      true,
      xavPolNhrFrDump("xfn_s1n66", [[14n, 9n, 5n, -24n], [4n, 10n, 0n], [187n, 0n, 10n, 9n]]),
      "xfn_s1n66@9: R4 violation: SIB load through a frame register in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-callee-reads-caller-slot",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n67",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n67"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 12n, 1n],
              [4n, 13n, 2n],
              [9n, "xfn_s1n67_leaf"],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          ["xfn_s1n67_leaf", 0n, 80n, true, [[0n, "xfn_s1n67_leaf"], [2n, 0n, 4n, 24n], [21n]]]
        ]
      ),
      ("xfn_s1n67_leaf@1: " + caller)
    ],
    [
      "s1-neg-nhr-framed-callee-reads-caller-slot",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n68",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n68"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 12n, 1n],
              [4n, 13n, 2n],
              [9n, "xfn_s1n68_g"],
              [1n, 13n, 0n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1n68_g",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n68_g"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [2n, 0n, 5n, 32n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      ("xfn_s1n68_g@7: " + caller)
    ],
    [
      "s1-neg-nhr-leaf-reads-first-caller-word",
      true,
      xavPolDump("xfn_s1n69", 0n, [[0n, "xfn_s1n69"], [2n, 0n, 4n, 8n], [21n]]),
      ("xfn_s1n69@1: " + caller)
    ],
    [
      "s1-neg-nhr-callee-unknown-offset-caller-slot",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n70",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n70"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 12n, 1n],
              [4n, 13n, 2n],
              [4n, 7n, 24n],
              [9n, "xfn_s1n70_leaf"],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1n70_leaf",
            0n,
            80n,
            true,
            [[0n, "xfn_s1n70_leaf"], [1n, 9n, 4n], [23n, 9n, 7n], [2n, 0n, 9n, 0n], [21n]]
          ]
        ]
      ),
      "xfn_s1n70_leaf@3: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-callee-sib-caller-slot",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n71",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n71"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 12n, 1n],
              [4n, 13n, 2n],
              [9n, "xfn_s1n71_leaf"],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          ["xfn_s1n71_leaf", 0n, 80n, true, [[0n, "xfn_s1n71_leaf"], [4n, 9n, 3n], [44n, 0n, 4n, 9n], [21n]]]
        ]
      ),
      "xfn_s1n71_leaf@2: R4 violation: SIB load through a frame register in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-callee-saved-rbp-caller-slot",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n73",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n73"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 12n, 1n],
              [4n, 13n, 2n],
              [9n, "xfn_s1n73_g"],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1n73_g",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n73_g"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [2n, 9n, 5n, 0n],
              [2n, 0n, 9n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "xfn_s1n73_g@4: R4 violation: no-heap-regs function reads its saved rbp"
    ],
    [
      "s1-neg-nhr-saved-rbp-rsp-alias",
      true,
      xavPolDump(
        "xfn_s1n74",
        0n,
        [
          [0n, "xfn_s1n74"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [2n, 9n, 4n, 8n],
          [2n, 0n, 9n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_s1n74@4: R4 violation: no-heap-regs function reads its saved rbp"
    ],
    [
      "s1-neg-acr-actor-two-hop-gc-fn",
      true,
      xavPolDump(
        "xfn_s1n72",
        0n,
        [
          [0n, "xfn_s1n72"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [70n, 1n, 122888n],
          [2n, 2n, 1n, 32n],
          [3n, 2n, 208n, 7n],
          [4n, 7n, 7n],
          [4n, 6n, 7n],
          [9n, "rt_b_cons"],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_s1n72@6: store through frame-derived address of unknown offset"
    ]
  ];
}

/**
 * Positive twins of S1-N49..S1-N74: with r12/r13 saved, a no-heap-regs function still spills and reloads its own
 * frame word through rbp, rsp and an rbp copy (GPR and XMM), loads through argument pointers (qword, movsd, SIB) and
 * borrows r12 again after its exact restore, and a leaf may still load its return address word or its own pushes.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosS1NhrSlotCases() {
  return [
    [
      "s1-pos-nhr-own-spill-reload-while-saved",
      true,
      xavPolNhrFrDump("xfn_s1p8", [
        [4n, 13n, 2n],
        [3n, 5n, -32n, 13n],
        [2n, 0n, 5n, -32n],
        [2n, 1n, 4n, 0n],
        [1n, 9n, 5n],
        [2n, 2n, 9n, -32n],
        [95n, 0n, 4n, 0n]
      ])
    ],
    [
      "s1-pos-nhr-arg-loads-while-saved",
      true,
      xavPolNhrFrDump("xfn_s1p9", [[2n, 0n, 7n, 8n], [95n, 1n, 7n, 16n], [44n, 2n, 7n, 6n]])
    ],
    [
      "s1-pos-nhr-reborrow-after-restore",
      true,
      xavPolNhrFrDump("xfn_s1p10", [[4n, 12n, 1n], [2n, 12n, 5n, -16n], [4n, 12n, 3n], [1n, 0n, 12n]])
    ],
    [
      "s1-pos-nhr-leaf-reads-own-return-address",
      true,
      xavPolDump(
        "xfn_s1p11",
        0n,
        [[0n, "xfn_s1p11"], [2n, 1n, 4n, 0n], [4n, 1n, 0n], [4n, 0n, 8n], [21n]]
      )
    ],
    [
      "s1-pos-nhr-compact-reads-own-push-slot",
      true,
      xavPolDump(
        "xfn_s1p12",
        0n,
        [[0n, "xfn_s1p12"], [18n, 3n], [2n, 1n, 4n, 0n], [4n, 0n, 8n], [19n, 3n], [21n]]
      )
    ]
  ];
}

/**
 * Framed unguarded 0x5A5A5A23 no-heap-regs fixture that saves and restores r12 at [rbp-16] and r13 at [rbp-24], then
 * tears its frame down (`mov rsp, rbp` at index 9, rsp=-8) and runs `tail`.
 */
// local
/** @param {string} fname @param {readonly unknown[]} tail_2 @returns {readonly unknown[]} */
function xavPolNhrTdDump(fname, tail_2) {
  return xavPolDump(
    fname,
    0n,
    append(
      [
        [0n, fname],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1515870755n],
        [12n, 4n, 24n],
        [3n, 5n, -16n, 12n],
        [3n, 5n, -24n, 13n],
        [2n, 12n, 5n, -16n],
        [2n, 13n, 5n, -24n],
        [1n, 4n, 5n]
      ],
      tail_2
    )
  );
}

/**
 * Framed no-heap-regs fixture shaped like xa-be-x64-emit-v-extract-mem: xmm15 saved at [rsp], zeroed and staged at
 * [rbp-48] (`mid` starts at index 9; the bytes [rbp-32, rbp-24) above the vector were never written), then `mid`, the
 * xmm15 restore, `add rsp, 16` (which rewrites the flags) and the epilogue.
 */
// local
/** @param {string} fname @param {readonly unknown[]} mid @returns {readonly unknown[]} */
function xavPolNhrLaneDump(fname, mid) {
  return xavPolDump(
    fname,
    0n,
    append(
      [
        [0n, fname],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 40n],
        [12n, 4n, 16n],
        [98n, 4n, 0n, 15n],
        [168n, 15n, 15n],
        [98n, 5n, -48n, 15n]
      ],
      append(mid, [[97n, 15n, 4n, 0n], [11n, 4n, 16n], [1n, 0n, 11n], [1n, 4n, 5n], [19n, 5n], [21n]])
    )
  );
}

/**
 * S1 no-heap-regs dead stack bytes (R170 HIGH-1): pop, add rsp and `mov rsp, rbp` free stack bytes that still hold a
 * caller's r12, r13 or rbp, so a function may load only bytes it wrote since it last allocated them, whatever reads them
 * (GPR, XMM, lock xadd / xchg / cmpxchg or pop) and on every path; here `push r13; pop r13; sub rsp, 8` re-exposes one.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrDeadCases() {
  const u = "R4 violation: read of stack bytes this frame has not written since allocating them";
  return [
    [
      "s1-neg-nhr-dead-slot-mov",
      true,
      xavPolDump(
        "xfn_s1n75",
        0n,
        [[0n, "xfn_s1n75"], [18n, 13n], [19n, 13n], [12n, 4n, 8n], [2n, 0n, 4n, 0n], [11n, 4n, 8n], [21n]]
      ),
      ("xfn_s1n75@4: " + u)
    ],
    [
      "s1-neg-nhr-dead-slot-pop",
      true,
      xavPolDump(
        "xfn_s1n76",
        0n,
        [[0n, "xfn_s1n76"], [18n, 13n], [19n, 13n], [12n, 4n, 8n], [19n, 0n], [21n]]
      ),
      ("xfn_s1n76@4: " + u)
    ],
    [
      "s1-neg-nhr-dead-slot-xmm",
      true,
      xavPolDump(
        "xfn_s1n77",
        0n,
        [
          [0n, "xfn_s1n77"],
          [18n, 12n],
          [19n, 12n],
          [12n, 4n, 8n],
          [95n, 0n, 4n, 0n],
          [80n, 0n, 0n],
          [11n, 4n, 8n],
          [21n]
        ]
      ),
      ("xfn_s1n77@4: " + u)
    ],
    [
      "s1-neg-nhr-dead-slot-xadd",
      true,
      xavPolDump(
        "xfn_s1n78",
        0n,
        [
          [0n, "xfn_s1n78"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 8n],
          [4n, 0n, 0n],
          [72n, 4n, 0n, 0n],
          [11n, 4n, 8n],
          [21n]
        ]
      ),
      ("xfn_s1n78@5: " + u)
    ],
    [
      "s1-neg-nhr-dead-slot-xchg",
      true,
      xavPolDump(
        "xfn_s1n79",
        0n,
        [
          [0n, "xfn_s1n79"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 8n],
          [4n, 0n, 0n],
          [73n, 4n, 0n, 0n],
          [11n, 4n, 8n],
          [21n]
        ]
      ),
      ("xfn_s1n79@5: " + u)
    ],
    [
      "s1-neg-nhr-dead-slot-cmpxchg",
      true,
      xavPolDump(
        "xfn_s1n80",
        0n,
        [
          [0n, "xfn_s1n80"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 8n],
          [4n, 0n, 0n],
          [74n, 4n, 0n, 0n],
          [11n, 4n, 8n],
          [21n]
        ]
      ),
      ("xfn_s1n80@5: " + u)
    ],
    [
      "s1-neg-nhr-dead-slot-byte-store",
      true,
      xavPolDump(
        "xfn_s1n81",
        0n,
        [
          [0n, "xfn_s1n81"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 8n],
          [4n, 0n, 0n],
          [39n, 4n, 0n, 0n],
          [2n, 0n, 4n, 0n],
          [11n, 4n, 8n],
          [21n]
        ]
      ),
      ("xfn_s1n81@6: " + u)
    ],
    [
      "s1-neg-nhr-dead-slot-one-arm",
      true,
      xavPolDump(
        "xfn_s1n82",
        0n,
        [
          [0n, "xfn_s1n82"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 8n],
          [28n, 7n, 7n],
          [5n, "e", 91n],
          [7n, 92n],
          [0n, 91n],
          [142n, 4n, 0n, 8n],
          [0n, 92n],
          [2n, 1n, 4n, 0n],
          [11n, 4n, 8n],
          [21n]
        ]
      ),
      ("xfn_s1n82@10: " + u)
    ],
    [
      "s1-neg-nhr-dead-slot-crossed-arms",
      true,
      xavPolDump(
        "xfn_s1n98",
        0n,
        [
          [0n, "xfn_s1n98"],
          [12n, 4n, 16n],
          [28n, 7n, 7n],
          [5n, "e", 91n],
          [142n, 4n, 0n, 8n],
          [7n, 92n],
          [0n, 91n],
          [142n, 4n, 8n, 8n],
          [0n, 92n],
          [2n, 1n, 4n, 8n],
          [11n, 4n, 16n],
          [21n]
        ]
      ),
      ("xfn_s1n98@9: " + u)
    ],
    [
      "s1-neg-nhr-dead-slot-two-fn-gc-root",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n83",
            2n,
            80n,
            true,
            [
              [0n, "xfn_s1n83"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 2n],
              [18n, 3n],
              [20n, 7n],
              [12n, 4n, 64n],
              [9n, "xfn_s1n83_leak"],
              [1n, 3n, 0n],
              [4n, 7n, 7n],
              [4n, 6n, 7n],
              [9n, "rt_b_cons"],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1n83_leak",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n83_leak"],
              [18n, 13n],
              [19n, 13n],
              [12n, 4n, 8n],
              [2n, 0n, 4n, 0n],
              [11n, 4n, 8n],
              [21n]
            ]
          ]
        ]
      ),
      ("xfn_s1n83_leak@4: " + u)
    ]
  ];
}

/**
 * More S1 dead stack bytes: a framed no-heap-regs frame torn down and re-allocated by sub rsp or by a fresh frame, the
 * caller's rbp reloaded after `push rbp; pop rbp` (alone, by pop, and in a three-function GC-root chain), a dead
 * callee's frame read below the caller's rsp, and near misses of the x64 lane idiom (xav-amir-us-shift-out-p).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrDead2Cases() {
  const u = "R4 violation: read of stack bytes this frame has not written since allocating them";
  const rbpLeak = [[18n, 5n], [19n, 5n], [12n, 4n, 8n], [2n, 9n, 4n, 0n], [2n, 0n, 9n, -16n], [11n, 4n, 8n], [21n]];
  return [
    [
      "s1-neg-nhr-teardown-sub-rsp",
      true,
      xavPolNhrTdDump("xfn_s1n84", [[12n, 4n, 24n], [2n, 0n, 4n, 0n], [11n, 4n, 24n], [19n, 5n], [21n]]),
      ("xfn_s1n84@11: " + u)
    ],
    [
      "s1-neg-nhr-teardown-pop-rbp-sub-rsp",
      true,
      xavPolNhrTdDump("xfn_s1n85", [[19n, 5n], [12n, 4n, 32n], [2n, 0n, 4n, 0n], [11n, 4n, 32n], [21n]]),
      ("xfn_s1n85@12: " + u)
    ],
    [
      "s1-neg-nhr-teardown-reframe",
      true,
      xavPolNhrTdDump("xfn_s1n86", [
        [19n, 5n],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 24n],
        [2n, 0n, 5n, -24n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      ("xfn_s1n86@15: " + u)
    ],
    [
      "s1-neg-nhr-dead-saved-rbp",
      true,
      xavPolDump("xfn_s1n87", 0n, cons([0n, "xfn_s1n87"], rbpLeak)),
      ("xfn_s1n87@4: " + u)
    ],
    [
      "s1-neg-nhr-dead-saved-rbp-pop",
      true,
      xavPolDump(
        "xfn_s1n88",
        0n,
        [[0n, "xfn_s1n88"], [18n, 5n], [19n, 5n], [12n, 4n, 8n], [19n, 9n], [2n, 0n, 9n, -16n], [21n]]
      ),
      ("xfn_s1n88@4: " + u)
    ],
    [
      "s1-neg-nhr-dead-saved-rbp-three-fn",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n89",
            2n,
            80n,
            true,
            [
              [0n, "xfn_s1n89"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 2n],
              [18n, 3n],
              [20n, 7n],
              [12n, 4n, 64n],
              [9n, "xfn_s1n89_mid"],
              [1n, 3n, 0n],
              [4n, 7n, 7n],
              [4n, 6n, 7n],
              [9n, "rt_b_cons"],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1n89_mid",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n89_mid"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 12n, 1n],
              [4n, 13n, 2n],
              [9n, "xfn_s1n89_leaf"],
              [1n, 13n, 0n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          ["xfn_s1n89_leaf", 0n, 80n, true, cons([0n, "xfn_s1n89_leaf"], rbpLeak)]
        ]
      ),
      ("xfn_s1n89_leaf@4: " + u)
    ],
    [
      "s1-neg-nhr-dead-callee-frame",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n90",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n90"],
              [12n, 4n, 8n],
              [9n, "xfn_s1n90_g"],
              [12n, 4n, 16n],
              [2n, 0n, 4n, 0n],
              [11n, 4n, 24n],
              [21n]
            ]
          ],
          ["xfn_s1n90_g", 0n, 80n, true, [[0n, "xfn_s1n90_g"], [18n, 13n], [19n, 13n], [21n]]]
        ]
      ),
      ("xfn_s1n90@4: " + u)
    ],
    [
      "s1-neg-nhr-dead-callee-frame-pop",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n91",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n91"],
              [12n, 4n, 8n],
              [9n, "xfn_s1n91_g"],
              [12n, 4n, 16n],
              [19n, 0n],
              [11n, 4n, 16n],
              [21n]
            ]
          ],
          ["xfn_s1n91_g", 0n, 80n, true, [[0n, "xfn_s1n91_g"], [18n, 13n], [19n, 13n], [21n]]]
        ]
      ),
      ("xfn_s1n91@4: " + u)
    ],
    [
      "s1-neg-nhr-lane-no-shift",
      true,
      xavPolNhrLaneDump("xfn_s1n92", [[2n, 11n, 5n, -36n]]),
      ("xfn_s1n92@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-short-shift",
      true,
      xavPolNhrLaneDump("xfn_s1n93", [[2n, 11n, 5n, -36n], [34n, 11n, 24n], [36n, 11n, 24n]]),
      ("xfn_s1n93@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-setc-cf",
      true,
      xavPolNhrLaneDump("xfn_s1n94", [[2n, 11n, 5n, -36n], [34n, 11n, 32n], [140n, "b", 0n]]),
      ("xfn_s1n94@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-other-reg",
      true,
      xavPolNhrLaneDump("xfn_s1n95", [[2n, 11n, 5n, -36n], [34n, 9n, 32n], [36n, 9n, 32n]]),
      ("xfn_s1n95@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-low-bytes",
      true,
      xavPolNhrLaneDump("xfn_s1n96", [[142n, 5n, -24n, 0n], [2n, 11n, 5n, -28n], [34n, 11n, 32n], [36n, 11n, 32n]]),
      ("xfn_s1n96@10: " + u)
    ],
    [
      "s1-neg-nhr-lane-label-between",
      true,
      xavPolNhrLaneDump("xfn_s1n97", [[2n, 11n, 5n, -36n], [0n, 99n], [34n, 11n, 32n], [36n, 11n, 32n]]),
      ("xfn_s1n97@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-sar-first",
      true,
      xavPolNhrLaneDump("xfn_s1n99", [[2n, 11n, 5n, -36n], [36n, 11n, 32n], [36n, 11n, 32n]]),
      ("xfn_s1n99@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-xmm-load",
      true,
      xavPolNhrLaneDump("xfn_s1n100", [[95n, 11n, 5n, -36n], [34n, 11n, 32n], [36n, 11n, 32n]]),
      ("xfn_s1n100@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-label-after-shl",
      true,
      xavPolNhrLaneDump("xfn_s1n101", [[2n, 11n, 5n, -36n], [34n, 11n, 32n], [0n, 98n], [36n, 11n, 32n]]),
      ("xfn_s1n101@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-jo-after-sar",
      true,
      xavPolNhrLaneDump("xfn_s1n102", [[2n, 11n, 5n, -36n], [34n, 11n, 32n], [36n, 11n, 32n], [5n, "o", 99n], [0n, 99n]]),
      ("xfn_s1n102@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-cmov-after-shl",
      true,
      xavPolNhrLaneDump("xfn_s1n103", [[2n, 11n, 5n, -36n], [34n, 11n, 32n], [76n, "o", 0n, 11n], [36n, 11n, 32n]]),
      ("xfn_s1n103@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-jcc-before-cmp",
      true,
      xavPolNhrLaneDump("xfn_s1n104", [[2n, 11n, 5n, -36n], [34n, 11n, 32n], [5n, "o", 99n], [10n, 11n, 0n], [0n, 99n], [36n, 11n, 32n]]),
      ("xfn_s1n104@9: " + u)
    ],
    [
      "s1-neg-nhr-lane-adc-before-cmp",
      true,
      xavPolNhrLaneDump("xfn_s1n105", [[2n, 11n, 5n, -36n], [34n, 11n, 32n], [29n, 0n, 0n], [10n, 11n, 0n], [36n, 11n, 32n]]),
      ("xfn_s1n105@9: " + u)
    ]
  ];
}

/**
 * Positive twins of S1-N75..S1-N97: a no-heap-regs function may read stack bytes it rewrote since allocating them (a
 * qword imm, both arms of a join, two dwords, the byte it stored, a 16-byte XMM store) or its own push, and the x64
 * v.extract-mem lane idiom may load past the staged vector when its shl discards every unwritten byte and the flags
 * are rewritten before anything reads them.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosS1NhrDeadCases() {
  return [
    [
      "s1-pos-nhr-dead-slot-rewritten",
      true,
      xavPolDump(
        "xfn_s1p13",
        0n,
        [
          [0n, "xfn_s1p13"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 8n],
          [142n, 4n, 0n, 8n],
          [2n, 1n, 4n, 0n],
          [4n, 0n, 8n],
          [11n, 4n, 8n],
          [21n]
        ]
      )
    ],
    [
      "s1-pos-nhr-dead-slot-both-arms",
      true,
      xavPolDump(
        "xfn_s1p14",
        0n,
        [
          [0n, "xfn_s1p14"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 8n],
          [28n, 7n, 7n],
          [5n, "e", 91n],
          [142n, 4n, 0n, 8n],
          [7n, 92n],
          [0n, 91n],
          [142n, 4n, 0n, 16n],
          [0n, 92n],
          [2n, 1n, 4n, 0n],
          [4n, 0n, 8n],
          [11n, 4n, 8n],
          [21n]
        ]
      )
    ],
    [
      "s1-pos-nhr-dead-slot-two-dwords",
      true,
      xavPolDump(
        "xfn_s1p15",
        0n,
        [
          [0n, "xfn_s1p15"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 8n],
          [4n, 0n, 0n],
          [136n, 4n, 0n, 0n],
          [136n, 4n, 4n, 0n],
          [2n, 1n, 4n, 0n],
          [11n, 4n, 8n],
          [21n]
        ]
      )
    ],
    [
      "s1-pos-nhr-dead-slot-byte-roundtrip",
      true,
      xavPolDump(
        "xfn_s1p16",
        0n,
        [
          [0n, "xfn_s1p16"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 8n],
          [4n, 0n, 0n],
          [39n, 4n, 0n, 0n],
          [38n, 1n, 4n, 0n],
          [11n, 4n, 8n],
          [21n]
        ]
      )
    ],
    [
      "s1-pos-nhr-dead-slot-xmm-store",
      true,
      xavPolDump(
        "xfn_s1p17",
        0n,
        [
          [0n, "xfn_s1p17"],
          [18n, 13n],
          [19n, 13n],
          [12n, 4n, 16n],
          [98n, 4n, 0n, 0n],
          [2n, 1n, 4n, 8n],
          [4n, 0n, 8n],
          [11n, 4n, 16n],
          [21n]
        ]
      )
    ],
    [
      "s1-pos-nhr-teardown-rewritten",
      true,
      xavPolNhrTdDump("xfn_s1p18", [[12n, 4n, 8n], [3n, 4n, 0n, 7n], [2n, 1n, 4n, 0n], [4n, 0n, 8n], [11n, 4n, 8n], [19n, 5n], [21n]])
    ],
    [
      "s1-pos-nhr-dead-slot-push-pop",
      true,
      xavPolDump(
        "xfn_s1p19",
        0n,
        [
          [0n, "xfn_s1p19"],
          [18n, 13n],
          [19n, 13n],
          [18n, 7n],
          [19n, 1n],
          [12n, 4n, 8n],
          [11n, 4n, 8n],
          [18n, 7n],
          [19n, 1n],
          [4n, 0n, 8n],
          [21n]
        ]
      )
    ],
    [
      "s1-pos-nhr-lane-i32",
      true,
      xavPolNhrLaneDump("xfn_s1p20", [[2n, 11n, 5n, -36n], [34n, 11n, 32n], [36n, 11n, 32n]])
    ],
    [
      "s1-pos-nhr-lane-i16",
      true,
      xavPolNhrLaneDump("xfn_s1p21", [[2n, 11n, 5n, -34n], [34n, 11n, 48n], [36n, 11n, 48n]])
    ],
    [
      "s1-pos-nhr-lane-u8",
      true,
      xavPolNhrLaneDump("xfn_s1p22", [[2n, 11n, 5n, -33n], [34n, 11n, 56n], [35n, 11n, 56n]])
    ],
    [
      "s1-pos-nhr-lane-cmp-rewrites-flags",
      true,
      xavPolNhrLaneDump("xfn_s1p23", [[2n, 11n, 5n, -36n], [34n, 11n, 32n], [1n, 9n, 11n], [10n, 9n, 0n], [36n, 11n, 32n]])
    ]
  ];
}

/**
 * Neon-Rev R189 scope seals: a framed `0x5A5A5A__` push-i binds r12/r13 to its frame only in a mir-nhr function (a
 * header elsewhere, or an invalid sentinel, is refused, never a slot count), and EVERY function may load only stack
 * bytes it wrote since allocating them, never through a SIB or unknown-offset frame address nor above its return
 * address, so no caller harvests a mir-nhr callee's dead r12/r13 save and no callee reads its caller's dead bytes.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrScopeCases() {
  const u = "R4 violation: read of stack bytes this frame has not written since allocating them";
  const h = "R4 violation: no-heap-regs frame header push-i ";
  const o = " outside no-heap-regs function";
  return [
    [
      "s1-neg-nhr-hdr-pre-prologue",
      true,
      xavPolDump(
        "xfn_s1n106",
        0n,
        [
          [0n, "xfn_s1n106"],
          [4n, 0n, 0n],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870722n],
          [12n, 4n, 16n],
          [3n, 5n, -16n, 13n],
          [2n, 0n, 5n, -16n],
          [2n, 1n, 5n, 0n],
          [2n, 2n, 5n, 16n],
          [1n, 6n, 13n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_s1n106@7: R4 violation: read of saved heap-register slot in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-hdr-push-pop-prefix",
      true,
      xavPolDump(
        "xfn_s1n119",
        0n,
        [
          [0n, "xfn_s1n119"],
          [18n, 3n],
          [19n, 3n],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870722n],
          [12n, 4n, 16n],
          [3n, 5n, -16n, 13n],
          [2n, 0n, 5n, -16n],
          [2n, 1n, 5n, 0n],
          [2n, 2n, 5n, 16n],
          [1n, 6n, 13n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_s1n119@8: R4 violation: read of saved heap-register slot in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-hdr-rsp-prefix",
      true,
      xavPolDump(
        "xfn_s1n120",
        0n,
        [
          [0n, "xfn_s1n120"],
          [12n, 4n, 8n],
          [11n, 4n, 8n],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870722n],
          [12n, 4n, 16n],
          [3n, 5n, -16n, 13n],
          [2n, 0n, 5n, -16n],
          [2n, 1n, 5n, 0n],
          [2n, 2n, 5n, 16n],
          [1n, 6n, 13n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_s1n120@8: R4 violation: read of saved heap-register slot in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-hdr-cold-bridge",
      true,
      xavPolDump(
        "xfn_s1n121",
        0n,
        [
          [0n, "xfn_s1n121"],
          [28n, 7n, 7n],
          [5n, "ne", 92n],
          [4n, 0n, 7n],
          [21n],
          [0n, 92n],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870722n],
          [12n, 4n, 16n],
          [3n, 5n, -16n, 13n],
          [2n, 0n, 5n, -16n],
          [2n, 1n, 5n, 0n],
          [2n, 2n, 5n, 16n],
          [1n, 6n, 13n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_s1n121@11: R4 violation: read of saved heap-register slot in no-heap-regs function"
    ],
    [
      "s1-neg-nhr-hdr-gc-reframe",
      true,
      xavPolDump(
        "xfn_s1n107",
        0n,
        [
          [0n, "xfn_s1n107"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870722n],
          [12n, 4n, 16n],
          [3n, 5n, -16n, 13n],
          [1n, 4n, 5n],
          [19n, 5n],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [12n, 4n, 16n],
          [2n, 0n, 5n, -16n],
          [13n, 0n, 7n],
          [5n, "ne", 1n],
          [3n, 5n, -16n, 0n],
          [4n, 7n, 0n],
          [4n, 6n, 0n],
          [9n, "rt_b_cons"],
          [2n, 0n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 1n],
          [4n, 0n, 0n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      ("xfn_s1n107@3: " + h + "1515870722" + o)
    ],
    [
      "s1-neg-nhr-hdr-gc-function",
      true,
      xavPolDump(
        "xfn_s1n108",
        1n,
        [
          [0n, "xfn_s1n108"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870755n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      ("xfn_s1n108@3: " + h + "1515870755" + o)
    ],
    [
      "s1-neg-nhr-hdr-invalid-sentinel",
      true,
      xavPolDump(
        "xfn_s1n109",
        0n,
        [[0n, "xfn_s1n109"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870754n], [1n, 4n, 5n], [19n, 5n], [21n]]
      ),
      "xfn_s1n109@3: R4 violation: malformed no-heap-regs frame header push-i 1515870754"
    ],
    [
      "s1-neg-prologue-count-gc-skips",
      true,
      xavPolDump(
        "xfn_s1n118",
        1n,
        [
          [0n, "xfn_s1n118"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 65536n],
          [12n, 4n, 8n],
          [4n, 7n, 0n],
          [4n, 6n, 0n],
          [9n, "rt_b_cons"],
          [3n, 5n, -16n, 0n],
          [4n, 7n, 0n],
          [4n, 6n, 0n],
          [9n, "rt_b_cons"],
          [2n, 0n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_s1n118@3: prologue push-i 65536 is no GC slot count (the GC scans only counts below 65536)"
    ],
    [
      "s1-neg-dead-callee-r12-gc-caller",
      true,
      xavPolFnsDump(
        [
          ["xfn_s1n110_g", 0n, 80n, true, [[0n, "xfn_s1n110_g"], [18n, 12n], [19n, 12n], [21n]]],
          [
            "xfn_s1n110",
            1n,
            80n,
            true,
            [
              [0n, "xfn_s1n110"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [12n, 4n, 16n],
              [4n, 0n, 0n],
              [3n, 5n, -16n, 0n],
              [9n, "xfn_s1n110_g"],
              [12n, 4n, 16n],
              [2n, 0n, 4n, 0n],
              [4n, 1n, 3735928559n],
              [3n, 0n, 0n, 1n],
              [4n, 7n, 0n],
              [4n, 6n, 0n],
              [9n, "rt_b_cons"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      ("xfn_s1n110@9: " + u)
    ],
    [
      "s1-neg-dead-callee-r13-reframe-root",
      true,
      xavPolFnsDump(
        [
          ["xfn_s1n111_g", 0n, 80n, true, [[0n, "xfn_s1n111_g"], [18n, 13n], [19n, 13n], [21n]]],
          [
            "xfn_s1n111",
            1n,
            80n,
            true,
            [
              [0n, "xfn_s1n111"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [12n, 4n, 16n],
              [4n, 0n, 0n],
              [3n, 5n, -16n, 0n],
              [9n, "xfn_s1n111_g"],
              [1n, 4n, 5n],
              [19n, 5n],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 5n],
              [12n, 4n, 48n],
              [2n, 0n, 5n, -40n],
              [13n, 0n, 7n],
              [5n, "ne", 1n],
              [4n, 1n, 0n],
              [3n, 5n, -16n, 0n],
              [3n, 5n, -24n, 1n],
              [3n, 5n, -32n, 1n],
              [3n, 5n, -40n, 1n],
              [3n, 5n, -48n, 1n],
              [4n, 7n, 0n],
              [4n, 6n, 0n],
              [9n, "rt_b_cons"],
              [2n, 0n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n],
              [0n, 1n],
              [4n, 0n, 0n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      ("xfn_s1n111@14: " + u)
    ],
    [
      "s1-neg-dead-callee-r13-unframed",
      true,
      xavPolFnsDump(
        [
          ["xfn_s1n112_g", 0n, 80n, true, [[0n, "xfn_s1n112_g"], [18n, 13n], [19n, 13n], [21n]]],
          [
            "xfn_s1n112",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n112"],
              [12n, 4n, 8n],
              [9n, "xfn_s1n112_g"],
              [12n, 4n, 16n],
              [2n, 0n, 4n, 0n],
              [11n, 4n, 24n],
              [21n],
              [20n, 1n]
            ]
          ]
        ]
      ),
      ("xfn_s1n112@4: " + u)
    ],
    [
      "s1-neg-dead-callee-sib-rsp",
      true,
      xavPolFnsDump(
        [
          ["xfn_s1n113_g", 0n, 80n, true, [[0n, "xfn_s1n113_g"], [18n, 13n], [19n, 13n], [21n]]],
          [
            "xfn_s1n113",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n113"],
              [12n, 4n, 8n],
              [9n, "xfn_s1n113_g"],
              [12n, 4n, 16n],
              [4n, 1n, 0n],
              [187n, 0n, 4n, 1n],
              [4n, 0n, 0n],
              [11n, 4n, 24n],
              [21n],
              [20n, 1n]
            ]
          ]
        ]
      ),
      "xfn_s1n113@5: R4 violation: SIB load through a frame register"
    ],
    [
      "s1-neg-dead-callee-unknown-offset",
      true,
      xavPolFnsDump(
        [
          ["xfn_s1n114_g", 0n, 80n, true, [[0n, "xfn_s1n114_g"], [18n, 12n], [19n, 12n], [21n]]],
          [
            "xfn_s1n114",
            1n,
            80n,
            true,
            [
              [0n, "xfn_s1n114"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [12n, 4n, 16n],
              [4n, 0n, 0n],
              [3n, 5n, -16n, 0n],
              [9n, "xfn_s1n114_g"],
              [12n, 4n, 16n],
              [4n, 1n, 0n],
              [14n, 9n, 4n, 0n],
              [23n, 9n, 1n],
              [2n, 0n, 9n, 0n],
              [4n, 7n, 0n],
              [4n, 6n, 0n],
              [9n, "rt_b_cons"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "xfn_s1n114@12: R4 violation: load through a frame address of unknown offset"
    ],
    [
      "s1-neg-dead-callee-read-by-next-callee",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1n115",
            1n,
            80n,
            true,
            [
              [0n, "xfn_s1n115"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [12n, 4n, 8n],
              [4n, 0n, 0n],
              [3n, 5n, -16n, 0n],
              [9n, "xfn_s1n115_g"],
              [12n, 4n, 16n],
              [9n, "xfn_s1n115_c"],
              [11n, 4n, 16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          ["xfn_s1n115_g", 0n, 80n, true, [[0n, "xfn_s1n115_g"], [18n, 13n], [19n, 13n], [21n]]],
          [
            "xfn_s1n115_c",
            1n,
            80n,
            true,
            [
              [0n, "xfn_s1n115_c"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [12n, 4n, 8n],
              [4n, 0n, 0n],
              [3n, 5n, -16n, 0n],
              [2n, 0n, 5n, 16n],
              [4n, 0n, 0n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "xfn_s1n115_c@7: R4 violation: load from the caller's frame above the return address"
    ],
    [
      "s1-neg-nhr-hdr-dead-code-no-authority",
      true,
      xavPolDump(
        "xfn_s1n116",
        0n,
        [
          [0n, "xfn_s1n116"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 8n],
          [4n, 12n, 1n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 90n],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870755n],
          [21n]
        ]
      ),
      "xfn_s1n116@5: unauthorized write to nursery pointer r12"
    ],
    [
      "s1-neg-unframed-load-through-rbp",
      true,
      xavPolDump(
        "xfn_s1n117",
        0n,
        [[0n, "xfn_s1n117"], [2n, 0n, 5n, 16n], [4n, 0n, 0n], [21n], [20n, 1n]]
      ),
      "xfn_s1n117@1: R4 violation: load through a frame address of unknown offset"
    ]
  ];
}

/**
 * No-heap-regs frame (header 0x5A5A5A56: r12 slot [rbp-40], r13 slot [rbp-48]) staging a 16-byte vector at [rbp-64],
 * running `mid`, then restoring both slots: the x64 v.extract-mem lane load `(2 11 5 -52)` reads lane 3 and the low
 * dword of the live r13 slot.
 */
// local
/** @param {string} fname @param {readonly unknown[]} mid @returns {readonly unknown[]} */
function xavPolNhrLaneSlotDump(fname, mid) {
  return xavPolDump(
    fname,
    0n,
    append(
      append(
        [
          [0n, fname],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870806n],
          [12n, 4n, 56n],
          [3n, 5n, -40n, 12n],
          [3n, 5n, -48n, 13n],
          [98n, 5n, -64n, 15n]
        ],
        mid
      ),
      [[2n, 12n, 5n, -40n], [2n, 13n, 5n, -48n], [4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]]
    )
  );
}

/**
 * Lane over-reads into a live r12/r13 save slot: admitted only when the next `shl` discards every slot byte and no
 * flag reader sees the bit it shifts out (xav-amir-nhr-slot-lane-err), as for unwritten bytes.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrLaneSlotCases() {
  const m = "@8: R4 violation: read of saved heap-register slot in no-heap-regs function";
  return [
    [
      "s1-neg-nhr-lane-slot-no-shift",
      true,
      xavPolNhrLaneSlotDump("xfn_s1n122", [[2n, 11n, 5n, -52n], [4n, 11n, 0n]]),
      ("xfn_s1n122" + m)
    ],
    [
      "s1-neg-nhr-lane-slot-short-shift",
      true,
      xavPolNhrLaneSlotDump("xfn_s1n123", [[2n, 11n, 5n, -52n], [34n, 11n, 16n], [36n, 11n, 16n], [4n, 0n, 0n], [23n, 0n, 11n]]),
      ("xfn_s1n123" + m)
    ],
    [
      "s1-neg-nhr-lane-slot-cf-read",
      true,
      xavPolNhrLaneSlotDump("xfn_s1n124", [
        [2n, 11n, 5n, -52n],
        [34n, 11n, 32n],
        [5n, "b", 99n],
        [36n, 11n, 32n],
        [4n, 0n, 0n],
        [23n, 0n, 11n],
        [0n, 99n]
      ]),
      ("xfn_s1n124" + m)
    ]
  ];
}

/**
 * Positive twins: a GC-capable function reads its return address word and its own spill, and a borrowing caller calls
 * mir-nhr callees whose header prologue sits after a hoisted early exit or on a cold path (xav-amir-nhr-pro-hdr).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosS1NhrScopeCases() {
  return [
    [
      "s1-pos-gc-reads-return-address",
      true,
      xavPolDump(
        "xfn_s1p24",
        1n,
        [
          [0n, "xfn_s1p24"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [12n, 4n, 8n],
          [4n, 0n, 0n],
          [3n, 5n, -16n, 0n],
          [2n, 1n, 5n, 8n],
          [4n, 1n, 0n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "s1-pos-gc-reads-own-spill",
      true,
      xavPolDump(
        "xfn_s1p25",
        1n,
        [
          [0n, "xfn_s1p25"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [12n, 4n, 16n],
          [4n, 0n, 0n],
          [3n, 5n, -16n, 0n],
          [4n, 1n, 5n],
          [3n, 5n, -24n, 1n],
          [2n, 2n, 5n, -24n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "s1-pos-nhr-hdr-after-early-exit",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1p26",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1p26"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870752n],
              [12n, 4n, 8n],
              [3n, 5n, -16n, 12n],
              [4n, 12n, 5n],
              [9n, "xfn_s1p26_g"],
              [2n, 12n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1p26_g",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1p26_g"],
              [28n, 7n, 7n],
              [5n, "e", 91n],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870752n],
              [12n, 4n, 8n],
              [3n, 5n, -16n, 12n],
              [4n, 12n, 1n],
              [1n, 0n, 12n],
              [2n, 12n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n],
              [0n, 91n],
              [4n, 0n, 7n],
              [21n]
            ]
          ]
        ]
      )
    ],
    [
      "s1-pos-nhr-lane-slot-shifted-out",
      true,
      xavPolNhrLaneSlotDump("xfn_s1p28", [[2n, 11n, 5n, -52n], [34n, 11n, 32n], [36n, 11n, 32n], [4n, 0n, 0n], [23n, 0n, 11n]])
    ],
    [
      "s1-pos-nhr-hdr-on-cold-path",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_s1p27",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1p27"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870752n],
              [12n, 4n, 8n],
              [3n, 5n, -16n, 12n],
              [4n, 12n, 5n],
              [9n, "xfn_s1p27_g"],
              [2n, 12n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1p27_g",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1p27_g"],
              [28n, 7n, 7n],
              [5n, "ne", 92n],
              [4n, 0n, 7n],
              [21n],
              [0n, 92n],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870752n],
              [12n, 4n, 8n],
              [3n, 5n, -16n, 12n],
              [4n, 12n, 3n],
              [1n, 0n, 12n],
              [2n, 12n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      )
    ]
  ];
}

/** Every case of `cases` twice, its strict flag ignored: in Tier A, and as `<name>-strict` in Tier B (--strict-unpriv). */
// local
/** @param {readonly unknown[]} cases @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavPolBothTiers(cases, acc) {
  if ((cases === null)) {
    return reverse(acc);
  } else {
    const c = head(cases);
    return xavPolBothTiers(tail(cases), cons(
      [(nth(0n, c) + "-strict"), true, nth(2n, c), nth(3n, c)],
      cons([nth(0n, c), null, nth(2n, c), nth(3n, c)], acc)
    ));
  }
}

/**
 * Body of function `fname` whose balanced `sub rsp; ...; add rsp` prefix (the shape of nhr-pos-shrink-prefix-moves-rsp)
 * plants a `0x5A5A5A23` header and forged r12/r13 words at [entry-16..entry-32), the frame's `[rbp-8]`, `[rbp-16]` and
 * `[rbp-24]` once `push rbp; mov rbp, rsp` runs, followed by `tail`.
 */
// local
/** @param {string} fname @param {readonly unknown[]} tail_2 @returns {readonly unknown[]} */
function xavPolFphdrPlantInsts(fname, tail_2) {
  return append(
    [
      [0n, fname],
      [12n, 4n, 32n],
      [4n, 0n, 3735928559n],
      [3n, 4n, 0n, 0n],
      [3n, 4n, 8n, 0n],
      [4n, 0n, 1515870755n],
      [3n, 4n, 16n, 0n],
      [11n, 4n, 32n],
      [18n, 5n],
      [1n, 5n, 4n]
    ],
    tail_2
  );
}

/**
 * Neon-Rev R225 CRIT-1 seals: rt_restore_heap_regs reloads r12/r13 as the `[rbp-8]` word of every frame on the rbp
 * chain names, so no trap may be reached while rbp names this frame but `[rbp-8]` holds a word earlier code left
 * there: after `mov rbp, rsp` until the prologue push-i writes it (Way A plants the word before `push rbp`, Way B
 * between `push rbp` and `mov rbp, rsp`) only a call of a trap, whose return address overwrites the word, may run,
 * and after `mov rsp, rbp` frees it nothing may until `pop rbp` (xav-amir-fp-hdr-err).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrFphdrCases() {
  const v = " R4 violation: call/trap ";
  const bh = " before the prologue push-i writes the frame header [rbp-8]";
  const ah = " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names";
  return xavPolBothTiers([
    [
      "s1-neg-fphdr-way-a-jmp-trap",
      null,
      xavPolDump("xfn_s1n125", 0n, xavPolFphdrPlantInsts("xfn_s1n125", [[7n, "rt_err_type"]])),
      ("xfn_s1n125@10:" + v + "rt_err_type" + bh)
    ],
    [
      "s1-neg-fphdr-way-a-jcc-trap-gc",
      null,
      xavPolDump(
        "xfn_s1n126",
        1n,
        xavPolFphdrPlantInsts("xfn_s1n126", [
          [10n, 7n, 0n],
          [5n, "ne", "rt_err_type"],
          [20n, 1n],
          [12n, 4n, 8n],
          [4n, 0n, 7n],
          [3n, 5n, -16n, 0n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ])
      ),
      ("xfn_s1n126@11:" + v + "rt_err_type" + bh)
    ],
    [
      "s1-neg-fphdr-way-a-call-trapping-callee",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_s1n128",
            0n,
            80n,
            true,
            xavPolFphdrPlantInsts("xfn_s1n128", [[9n, "xfn_s1n128_t"], [20n, 0n], [4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]])
          ],
          ["xfn_s1n128_t", 0n, 80n, true, [[0n, "xfn_s1n128_t"], [7n, "rt_err_type"]]]
        ]
      ),
      ("xfn_s1n128@10:" + v + "xfn_s1n128_t" + bh)
    ],
    [
      "s1-neg-fphdr-way-b-jmp-trap",
      null,
      xavPolDump(
        "xfn_s1n129",
        0n,
        [
          [0n, "xfn_s1n129"],
          [18n, 5n],
          [20n, 1515870755n],
          [4n, 0n, 3735928559n],
          [18n, 0n],
          [18n, 0n],
          [11n, 4n, 24n],
          [1n, 5n, 4n],
          [7n, "rt_err_type"]
        ]
      ),
      ("xfn_s1n129@8:" + v + "rt_err_type" + bh)
    ],
    [
      "s1-neg-r387-compact-post-push-sguard",
      null,
      xavPolDump(
        "xfn_r387n1",
        0n,
        [
          [0n, "xfn_r387n1"],
          [18n, 12n],
          [70n, 11n, 504n],
          [22n, 4n, 11n],
          [5n, "be", "rt_sb_stack_err"],
          [4n, 12n, 9n],
          [1n, 0n, 12n],
          [19n, 12n],
          [21n]
        ]
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-r387-compact-backedge-entry-sguard",
      null,
      xavPolDump(
        "xfn_r387n2",
        0n,
        [
          [0n, "xfn_r387n2"],
          [70n, 11n, 504n],
          [22n, 4n, 11n],
          [5n, "be", "rt_sb_stack_err"],
          [18n, 12n],
          [4n, 12n, 9n],
          [10n, 7n, 0n],
          [5n, "ne", "xfn_r387n2"],
          [1n, 0n, 12n],
          [19n, 12n],
          [21n]
        ]
      ),
      "MIR stack depth mismatch at merge"
    ],
    [
      "s1-neg-r387-compact-calls-entry-sguard-callee",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_r387n3",
            0n,
            80n,
            true,
            [[0n, "xfn_r387n3"], [18n, 12n], [4n, 12n, 9n], [9n, "xfn_r387n3_c"], [19n, 12n], [21n]]
          ],
          [
            "xfn_r387n3_c",
            0n,
            80n,
            true,
            [
              [0n, "xfn_r387n3_c"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 12n],
              [4n, 12n, 9n],
              [1n, 0n, 12n],
              [19n, 12n],
              [21n]
            ]
          ]
        ]
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-r387-compact-selfrec-entry-sguard",
      null,
      xavPolDump(
        "xfn_r387n4",
        0n,
        [
          [0n, "xfn_r387n4"],
          [70n, 11n, 504n],
          [22n, 4n, 11n],
          [5n, "be", "rt_sb_stack_err"],
          [18n, 12n],
          [4n, 12n, 9n],
          [9n, "xfn_r387n4"],
          [1n, 0n, 12n],
          [19n, 12n],
          [21n]
        ]
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-fphdr-way-b-jcc-trap-gc",
      null,
      xavPolDump(
        "xfn_s1n130",
        1n,
        [
          [0n, "xfn_s1n130"],
          [18n, 5n],
          [20n, 1515870755n],
          [4n, 0n, 3735928559n],
          [18n, 0n],
          [18n, 0n],
          [11n, 4n, 24n],
          [1n, 5n, 4n],
          [10n, 7n, 0n],
          [5n, "ne", "rt_err_type"],
          [20n, 1n],
          [12n, 4n, 8n],
          [4n, 0n, 7n],
          [3n, 5n, -16n, 0n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      ("xfn_s1n130@9:" + v + "rt_err_type" + bh)
    ],
    [
      "s1-neg-fphdr-epilogue-jmp-trap",
      null,
      xavPolDump(
        "xfn_s1n132",
        0n,
        [
          [0n, "xfn_s1n132"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [1n, 4n, 5n],
          [20n, 1515870755n],
          [4n, 0n, 3735928559n],
          [18n, 0n],
          [18n, 0n],
          [7n, "rt_err_type"]
        ]
      ),
      ("xfn_s1n132@9:" + v + "rt_err_type" + ah)
    ],
    [
      "s1-neg-fphdr-epilogue-call-trap-gc",
      null,
      xavPolDump(
        "xfn_s1n133",
        1n,
        [
          [0n, "xfn_s1n133"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [12n, 4n, 8n],
          [4n, 0n, 7n],
          [3n, 5n, -16n, 0n],
          [1n, 4n, 5n],
          [20n, 1515870755n],
          [4n, 0n, 3735928559n],
          [18n, 0n],
          [18n, 0n],
          [9n, "rt_err_type"]
        ]
      ),
      ("xfn_s1n133@12:" + v + "rt_err_type" + ah)
    ],
    [
      "s1-neg-fphdr-epilogue-sub-store-jcc",
      null,
      xavPolDump(
        "xfn_s1n134",
        0n,
        [
          [0n, "xfn_s1n134"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [1n, 4n, 5n],
          [12n, 4n, 24n],
          [4n, 0n, 1515870755n],
          [3n, 4n, 16n, 0n],
          [4n, 0n, 3735928559n],
          [3n, 4n, 8n, 0n],
          [3n, 4n, 0n, 0n],
          [10n, 7n, 0n],
          [5n, "ne", "rt_err_type"],
          [11n, 4n, 24n],
          [19n, 5n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      ("xfn_s1n134@12:" + v + "rt_err_type" + ah)
    ],
    [
      "s1-neg-fphdr-epilogue-reframe-trap",
      null,
      xavPolDump(
        "xfn_s1n135",
        0n,
        [
          [0n, "xfn_s1n135"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [1n, 4n, 5n],
          [20n, 1515870755n],
          [4n, 0n, 3735928559n],
          [18n, 0n],
          [18n, 0n],
          [11n, 4n, 24n],
          [1n, 5n, 4n],
          [7n, "rt_err_type"]
        ]
      ),
      ("xfn_s1n135@11:" + v + "rt_err_type" + bh)
    ],
    [
      "s1-neg-fphdr-epilogue-join-trap",
      null,
      xavPolDump(
        "xfn_s1n136",
        0n,
        [
          [0n, "xfn_s1n136"],
          [18n, 5n],
          [13n, 7n, 7n],
          [5n, "ne", 96n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [0n, 96n],
          [13n, 6n, 7n],
          [5n, "ne", "rt_err_type"],
          [19n, 5n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      ("xfn_s1n136@10:" + v + "rt_err_type" + ah)
    ]
  ], null);
}

/**
 * Neon-Rev R225 HIGH-1 seals: a flag-only cmp/test (op 10, 13, 22, 28) of r12 or r13 in a mir-nhr function steps
 * through xav-amir-nhr-read-err instead of the xav-amir-exec-blk fast path (xav-amir-nhr-flag-read-p).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1NhrCmpCases() {
  const r12 = " R4 violation: read of unsaved/uninitialized heap reg r12";
  const r13 = " R4 violation: read of unsaved/uninitialized heap reg r13";
  return xavPolBothTiers([
    [
      "s1-neg-nhr-cmp-test-r13-oracle",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_s1n137",
            2n,
            80n,
            true,
            [
              [0n, "xfn_s1n137"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 2n],
              [12n, 4n, 24n],
              [4n, 0n, 7n],
              [3n, 5n, -16n, 0n],
              [3n, 5n, -24n, 0n],
              [9n, "xfn_s1n137_leak"],
              [3n, 5n, -16n, 0n],
              [4n, 7n, 7n],
              [4n, 6n, 7n],
              [9n, "rt_b_cons"],
              [2n, 0n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_s1n137_leak",
            0n,
            80n,
            true,
            [
              [0n, "xfn_s1n137_leak"],
              [4n, 9n, 0n],
              [4n, 10n, 1n],
              [0n, 9500n],
              [28n, 13n, 10n],
              [5n, "e", 9501n],
              [25n, 9n, 10n],
              [0n, 9501n],
              [23n, 10n, 10n],
              [5n, "ne", 9500n],
              [1n, 0n, 9n],
              [13n, 0n, 7n],
              [5n, "ne", "rt_err_type"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870722n],
              [12n, 4n, 8n],
              [3n, 5n, -16n, 13n],
              [4n, 13n, 0n],
              [2n, 13n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      ("xfn_s1n137_leak@4:" + r13)
    ],
    [
      "s1-neg-nhr-cmp-r12-before-save-setcc",
      null,
      xavPolDump(
        "xfn_s1n138",
        0n,
        [
          [0n, "xfn_s1n138"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870752n],
          [12n, 4n, 8n],
          [22n, 6n, 12n],
          [140n, "l", 0n],
          [141n, 0n],
          [3n, 5n, -16n, 12n],
          [4n, 12n, 1n],
          [2n, 12n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      ("xfn_s1n138@5:" + r12)
    ],
    [
      "s1-neg-nhr-cmp-imm-r12-prefix",
      null,
      xavPolDump(
        "xfn_s1n139",
        0n,
        [
          [0n, "xfn_s1n139"],
          [10n, 12n, 0n],
          [5n, "ge", 9400n],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870752n],
          [12n, 4n, 8n],
          [3n, 5n, -16n, 12n],
          [4n, 12n, 1n],
          [2n, 12n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 9400n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      ("xfn_s1n139@1:" + r12)
    ],
    [
      "s1-neg-nhr-test-imm-r13-saved-unwritten",
      null,
      xavPolDump(
        "xfn_s1n140",
        0n,
        [
          [0n, "xfn_s1n140"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870722n],
          [12n, 4n, 8n],
          [3n, 5n, -16n, 13n],
          [13n, 13n, 1n],
          [5n, "e", 9401n],
          [4n, 13n, 1n],
          [0n, 9401n],
          [2n, 13n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      ("xfn_s1n140@6:" + r13)
    ],
    [
      "s1-neg-nhr-cmp-r13-rsi-prefix",
      null,
      xavPolDump(
        "xfn_s1n141",
        0n,
        [
          [0n, "xfn_s1n141"],
          [22n, 13n, 6n],
          [5n, "ge", 9400n],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870722n],
          [12n, 4n, 8n],
          [3n, 5n, -16n, 13n],
          [4n, 13n, 1n],
          [2n, 13n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 9400n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      ("xfn_s1n141@1:" + r13)
    ]
  ], xavPolNegL1L2Cases());
}

/** Build an unprivileged AIR-bound x86-64 MIR dump with one function `fname` and instruction list `insts`. */
// local
/** @param {string} fname @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavPolAirBoundDump(fname, insts) {
  return [
    sym("xa-air-mir-dump-v2"),
    "l2-neg",
    null,
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [sym("block"), sym("b0"), [[sym("a"), sym("val")]], [sym("ret"), sym("a")]]
      ]
    ],
    [[fname, 0n, 16n, true, insts, null, [sym("ev"), 1n]]]
  ];
}

/** L1-Opus (x86-64 r12 nursery headroom) and L2-Opus (D4a privileged ops in unprivileged AIR-bound MIR in default mode). */
// local
/** @returns {readonly unknown[]} */
function xavPolNegL1L2Cases() {
  return append(
    xavPolBothTiers([
      [
        "l1-neg-x64-r12-del-limit-check",
        null,
        xavPolDump(
          "xfn_l1n1",
          0n,
          [
            [0n, "xfn_l1n1"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [1n, 0n, 12n],
            [11n, 12n, 16n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ),
        "xfn_l1n1@6: unauthorized write to nursery pointer r12"
      ],
      [
        "l1-neg-x64-r12-over-bump",
        null,
        xavPolDump(
          "xfn_l1n2",
          0n,
          [
            [0n, "xfn_l1n2"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [14n, 11n, 12n, 16n],
            [22n, 11n, 13n],
            [5n, "a", 9510n],
            [1n, 0n, 12n],
            [11n, 12n, 24n],
            [0n, 9510n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ),
        "xfn_l1n2@9: unauthorized write to nursery pointer r12"
      ],
      [
        "l1-neg-x64-r12-under-rt-alloc",
        null,
        xavPolDump(
          "xfn_l1n3",
          0n,
          [
            [0n, "xfn_l1n3"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [14n, 11n, 12n, 48n],
            [22n, 11n, 13n],
            [5n, "a", 9520n],
            [1n, 0n, 12n],
            [11n, 12n, 16n],
            [0n, 9521n],
            [1n, 0n, 12n],
            [11n, 12n, 32n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n],
            [0n, 9520n],
            [4n, 7n, 24n],
            [9n, "rt_alloc"],
            [14n, 12n, 0n, 16n],
            [7n, 9521n]
          ]
        ),
        "xfn_l1n3@12: unauthorized write to nursery pointer r12"
      ],
      [
        "l1-neg-x64-r12-under-rt-alloc-rewind",
        null,
        xavPolDump(
          "xfn_l1n4",
          0n,
          [
            [0n, "xfn_l1n4"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [4n, 7n, 16n],
            [9n, "rt_alloc"],
            [14n, 12n, 0n, 24n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ),
        "xfn_l1n4@7: unauthorized write to nursery pointer r12"
      ],
      [
        "l1-neg-x64-r12-mov-unchecked",
        null,
        xavPolDump(
          "xfn_l1n5",
          0n,
          [
            [0n, "xfn_l1n5"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [14n, 11n, 12n, 16n],
            [1n, 0n, 12n],
            [1n, 12n, 11n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ),
        "xfn_l1n5@7: unauthorized write to nursery pointer r12"
      ],
      [
        "l1-neg-x64-r12-large-rt-alloc-g2",
        null,
        xavPolDump(
          "xfn_l1n6",
          0n,
          [
            [0n, "xfn_l1n6"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [4n, 7n, 1048576n],
            [9n, "rt_alloc"],
            [14n, 12n, 0n, 8n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ),
        "xfn_l1n6@7: unauthorized write to nursery pointer r12"
      ],
      [
        "l1-neg-x64-r12-large-rt-alloc-g3",
        null,
        xavPolDump(
          "xfn_l1n7",
          0n,
          [
            [0n, "xfn_l1n7"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [4n, 7n, 1048576n],
            [9n, "rt_alloc"],
            [14n, 12n, 0n, 8n],
            [11n, 12n, 1048568n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ),
        "xfn_l1n7@7: unauthorized write to nursery pointer r12"
      ]
    ], null),
    append(
      [
        [
          "l2-neg-x64-unpriv-air-in",
          null,
          xavPolAirBoundDump("xfn_l2n1", [[0n, "xfn_l2n1"], [227n], [4n, 0n, 7n], [21n]]),
          "xfn_l2n1@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 227"
        ],
        [
          "l2-neg-x64-unpriv-air-wrmsr",
          null,
          xavPolAirBoundDump("xfn_l2n2", [[0n, "xfn_l2n2"], [234n], [4n, 0n, 7n], [21n]]),
          "xfn_l2n2@1: forbidden privileged ISA op in unprivileged AIR-bound MIR: 234"
        ],
        [
          "l2-neg-x64-unpriv-air-hlt-dead",
          null,
          xavPolAirBoundDump("xfn_l2n3", [[0n, "xfn_l2n3"], [4n, 0n, 7n], [21n], [237n]]),
          "xfn_l2n3@3: forbidden privileged ISA op in unprivileged AIR-bound MIR: 237"
        ],
        [
          "t2-neg-x64-raw-mv-tail-rt",
          null,
          [
            sym("xa-air-mir-dump-v2"),
            "m4b",
            null,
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
                [sym("block"), sym("entry"), null, [sym("ret"), sym("x"), sym("y")]]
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
                  null,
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
                0n,
                0n,
                0n,
                [[0n, "xfn_f_bad_mv"], [7n, "rt_add2"]],
                null,
                [
                  sym("ev"),
                  1n,
                  [sym("air-fn"), "f_bad_mv"],
                  [
                    sym("tier2-v1"),
                    [
                      sym("sig"),
                      [sym("params"), sym("val"), sym("val")],
                      [sym("rets"), sym("val"), sym("val")],
                      [sym("raw-mv")]
                    ],
                    [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                    0n,
                    0n,
                    [sym("entry-copy"), 0n, 0n],
                    [sym("calls")]
                  ]
                ]
              ],
              [
                "xfn_caller",
                0n,
                0n,
                0n,
                [
                  [0n, "xfn_caller"],
                  [18n, 5n],
                  [1n, 5n, 4n],
                  [20n, 0n],
                  [12n, 4n, 8n],
                  [9n, "xfn_f_bad_mv"],
                  [1n, 0n, 2n],
                  [1n, 4n, 5n],
                  [19n, 5n],
                  [21n]
                ],
                null,
                [
                  sym("ev"),
                  1n,
                  [sym("air-fn"), "caller"],
                  [
                    sym("tier2-v1"),
                    [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                    [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                    0n,
                    0n,
                    [sym("entry-copy"), 0n, 0n],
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
          null,
          [
            sym("xa-air-mir-dump-v2"),
            "m4b",
            null,
            [
              sym("air-module"),
              "m",
              [
                sym("func"),
                "f_sv",
                [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("block"), sym("entry"), null, [sym("ret"), sym("x")]]
              ],
              [
                sym("func"),
                "f_bad_mv",
                [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                sym("->"),
                [sym("val"), sym("val")],
                [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                [sym("block"), sym("entry"), null, [sym("ret"), sym("x"), sym("y")]]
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
                  null,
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
                0n,
                0n,
                0n,
                [
                  [0n, "xfn_f_sv"],
                  [18n, 5n],
                  [1n, 5n, 4n],
                  [20n, 0n],
                  [12n, 4n, 8n],
                  [9n, "rt_add2"],
                  [1n, 4n, 5n],
                  [19n, 5n],
                  [21n]
                ],
                null,
                [
                  sym("ev"),
                  1n,
                  [sym("air-fn"), "f_sv"],
                  [
                    sym("tier2-v1"),
                    [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                    [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                    0n,
                    0n,
                    [sym("entry-copy"), 0n, 0n],
                    [sym("calls")]
                  ]
                ]
              ],
              [
                "xfn_f_bad_mv",
                0n,
                0n,
                0n,
                [[0n, "xfn_f_bad_mv"], [8n, "xfn_f_sv"]],
                null,
                [
                  sym("ev"),
                  1n,
                  [sym("air-fn"), "f_bad_mv"],
                  [
                    sym("tier2-v1"),
                    [
                      sym("sig"),
                      [sym("params"), sym("val"), sym("val")],
                      [sym("rets"), sym("val"), sym("val")],
                      [sym("raw-mv")]
                    ],
                    [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                    0n,
                    0n,
                    [sym("entry-copy"), 0n, 0n],
                    [sym("calls")]
                  ]
                ]
              ],
              [
                "xfn_caller",
                0n,
                0n,
                0n,
                [
                  [0n, "xfn_caller"],
                  [18n, 5n],
                  [1n, 5n, 4n],
                  [20n, 0n],
                  [12n, 4n, 8n],
                  [9n, "xfn_f_bad_mv"],
                  [1n, 0n, 2n],
                  [1n, 4n, 5n],
                  [19n, 5n],
                  [21n]
                ],
                null,
                [
                  sym("ev"),
                  1n,
                  [sym("air-fn"), "caller"],
                  [
                    sym("tier2-v1"),
                    [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                    [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                    0n,
                    0n,
                    [sym("entry-copy"), 0n, 0n],
                    [sym("calls")]
                  ]
                ]
              ]
            ]
          ],
          "xfn_caller@9: call-clobbered register passed in rax to <return>"
        ]
      ],
      xavPolNegT2RmvCases()
    )
  );
}

/** Tier-2 x86-64 raw-mv indirect tail-jump (T05) and copied gs:[0] TC mv-count/mv-roots write negatives. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegT2RmvCases() {
  return append(
    [
      [
        "t2-neg-x64-raw-mv-tail-op60",
        null,
        [
          sym("xa-air-mir-dump-v2"),
          "m4b",
          null,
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
              [sym("block"), sym("entry"), null, [sym("ret"), sym("x"), sym("y")]]
            ],
            [
              sym("func"),
              "sv",
              [[sym("a"), sym("val")]],
              sym("->"),
              [sym("val")],
              [sym("block"), sym("entry"), null, [sym("ret"), sym("a")]]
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
                null,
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
              0n,
              0n,
              0n,
              [[0n, "xfn_f_bad_mv"], [4n, 10n, 7n], [15n, 11n, "xfn_sv"], [60n, 11n]],
              null,
              [
                sym("ev"),
                1n,
                [sym("air-fn"), "f_bad_mv"],
                [
                  sym("tier2-v1"),
                  [
                    sym("sig"),
                    [sym("params"), sym("val"), sym("val")],
                    [sym("rets"), sym("val"), sym("val")],
                    [sym("raw-mv")]
                  ],
                  [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                  0n,
                  0n,
                  [sym("entry-copy"), 0n, 0n],
                  [sym("calls")]
                ]
              ]
            ],
            [
              "xfn_sv",
              0n,
              0n,
              0n,
              [[0n, "xfn_sv"], [1n, 0n, 7n], [21n]],
              null,
              [
                sym("ev"),
                1n,
                [sym("air-fn"), "sv"],
                [
                  sym("tier2-v1"),
                  [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                  [sym("layout"), [0n, sym("val"), sym("gpr"), 0n]],
                  0n,
                  0n,
                  [sym("entry-copy"), 0n, 0n],
                  [sym("calls")]
                ]
              ]
            ],
            [
              "xfn_caller",
              0n,
              0n,
              0n,
              [
                [0n, "xfn_caller"],
                [18n, 5n],
                [1n, 5n, 4n],
                [20n, 0n],
                [12n, 4n, 8n],
                [9n, "xfn_f_bad_mv"],
                [1n, 0n, 2n],
                [1n, 4n, 5n],
                [19n, 5n],
                [21n]
              ],
              null,
              [
                sym("ev"),
                1n,
                [sym("air-fn"), "caller"],
                [
                  sym("tier2-v1"),
                  [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                  [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                  0n,
                  0n,
                  [sym("entry-copy"), 0n, 0n],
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
        null,
        [
          sym("xa-air-mir-dump-v2"),
          "m4b",
          null,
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
              0n,
              16n,
              true,
              [
                [0n, "xfn_mv"],
                [18n, 5n],
                [1n, 5n, 4n],
                [20n, 0n],
                [12n, 4n, 16n],
                [70n, 1n, 0n],
                [3n, 1n, 216n, 0n],
                [4n, 0n, 7n],
                [1n, 4n, 5n],
                [19n, 5n],
                [21n]
              ],
              null,
              [
                sym("ev"),
                1n,
                [
                  sym("tier2-v1"),
                  [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val"), sym("val")], [sym("raw-mv")]],
                  [sym("layout"), [0n, sym("val"), sym("gpr"), 0n]],
                  0n,
                  0n,
                  [sym("entry-copy"), 0n, 0n],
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
        null,
        [
          sym("xa-air-mir-dump-v2"),
          "m4b",
          null,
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
              0n,
              16n,
              true,
              [
                [0n, "xfn_mv"],
                [18n, 5n],
                [1n, 5n, 4n],
                [20n, 0n],
                [12n, 4n, 16n],
                [70n, 1n, 0n],
                [3n, 1n, 240n, 0n],
                [4n, 0n, 7n],
                [1n, 4n, 5n],
                [19n, 5n],
                [21n]
              ],
              null,
              [
                sym("ev"),
                1n,
                [
                  sym("tier2-v1"),
                  [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val"), sym("val")], [sym("raw-mv")]],
                  [sym("layout"), [0n, sym("val"), sym("gpr"), 0n]],
                  0n,
                  0n,
                  [sym("entry-copy"), 0n, 0n],
                  [sym("calls")]
                ]
              ]
            ]
          ]
        ],
        "xfn_mv@6: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
      ]
    ],
    append(
      xavPolNegBsxFpxCases(),
      append(
        xavPolNegT2WrsZgrdCases(),
        append(
          xavT2NegR1074LoopPhiCases(),
          append(xavPolNegBsxNzPrespillCases(), append(xavPolNegFxFlagSlotCases(), xavPolNegFxretAdrCases()))
        )
      )
    )
  );
}

/** Negative controls for raw-mv `rt_x64_wr_slow`/`$f64` clobber seeding and `xav-zero-guard-shape` flag/cc bounds. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegT2WrsZgrdCases() {
  return [
    [
      "t2-neg-x64-raw-mv-wr-slow-clobbers-r11",
      null,
      [
        sym("xa-air-mir-dump-v2"),
        "m4b",
        null,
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
            [sym("block"), sym("entry"), null, [sym("ret"), sym("x"), sym("y")]]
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
              null,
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
            0n,
            0n,
            0n,
            [
              [0n, "xfn_f_wrs_bad"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [4n, 11n, 0n],
              [1n, 10n, 7n],
              [9n, "rt_x64_wr_slow"],
              [1n, 0n, 7n],
              [1n, 2n, 11n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "f_wrs_bad"],
              [
                sym("tier2-v1"),
                [
                  sym("sig"),
                  [sym("params"), sym("val"), sym("val")],
                  [sym("rets"), sym("val"), sym("val")],
                  [sym("raw-mv")]
                ],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ],
          [
            "xfn_caller",
            0n,
            0n,
            0n,
            [
              [0n, "xfn_caller"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_f_wrs_bad"],
              [1n, 0n, 2n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "caller"],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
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
      null,
      [
        sym("xa-air-mir-dump-v2"),
        "m4b",
        null,
        [
          sym("air-module"),
          "m",
          [
            sym("func"),
            "f_dbl$f64",
            [[sym("x"), sym("f64")]],
            sym("->"),
            [sym("f64")],
            [sym("block"), sym("entry"), null, [sym("ret"), sym("x")]]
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
              null,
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
            [sym("block"), sym("entry"), null, [sym("ret"), sym("x"), sym("y")]]
          ]
        ],
        [
          [
            "xfn_f_dbl$f64",
            0n,
            0n,
            0n,
            [[0n, "xfn_f_dbl$f64"], [168n, 0n, 0n], [21n]],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "f_dbl$f64"],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params"), sym("f64")], [sym("rets"), sym("f64")], sym("legacy")],
                [sym("layout"), [0n, sym("f64"), sym("fp"), sym("xmm0")]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ],
          [
            "xfn_caller",
            0n,
            0n,
            0n,
            [
              [0n, "xfn_caller"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_f_rmv_f64"],
              [1n, 0n, 2n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "caller"],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ],
          [
            "xfn_f_rmv_f64",
            0n,
            0n,
            0n,
            [
              [0n, "xfn_f_rmv_f64"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_f_dbl$f64"],
              [4n, 2n, 0n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "f_rmv_f64"],
              [
                sym("tier2-v1"),
                [
                  sym("sig"),
                  [sym("params"), sym("val"), sym("val")],
                  [sym("rets"), sym("val"), sym("val")],
                  [sym("raw-mv")]
                ],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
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
      null,
      xavPolDump(
        "xfn_zgn1",
        1n,
        [
          [0n, "xfn_zgn1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [4n, 2n, 1n],
          [4n, 1n, 3n],
          [26n, 2n, 1n],
          [91n, 0n, 1n],
          [5n, "e", 9610n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 9610n],
          [3n, 5n, -16n, 2n],
          [4n, 7n, 16n],
          [9n, "rt_alloc"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_zgn1@17: R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "zgrd-neg-setg-movzx-jge-wrong-cc",
      null,
      xavPolDump(
        "xfn_zgn2",
        1n,
        [
          [0n, "xfn_zgn2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [1n, 1n, 7n],
          [28n, 1n, 1n],
          [140n, "g", 1n],
          [141n, 1n],
          [5n, "ge", 9611n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 9611n],
          [3n, 5n, -16n, 1n],
          [4n, 7n, 16n],
          [9n, "rt_alloc"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_zgn2@17: R1 violation: raw/uninit value live in GC-root slot"
    ]
  ];
}

/** Negative regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegBsxFpxCases() {
  const cal = ["xfn_bsxc_h", 0n, 0n, true, [[0n, "xfn_bsxc_h"], [4n, 0n, 7n], [21n]]];
  return [
    [
      "bsx-neg-clob-bsr-cmovne-rsi",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bsxc_n1",
            0n,
            0n,
            true,
            [
              [0n, "xfn_bsxc_n1"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_bsxc_h"],
              [4n, 7n, 24n],
              [4n, 11n, 127n],
              [139n, 6n, 7n],
              [76n, "ne", 6n, 11n],
              [34n, 6n, 3n],
              [1n, 7n, 0n],
              [9n, "rt_b_vec_ref"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      ),
      "xfn_bsxc_n1@12: call-clobbered register passed in rsi to rt_b_vec_ref"
    ],
    [
      "bsx-neg-clob-bsr-dead-src",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bsxc_n2",
            0n,
            0n,
            true,
            [
              [0n, "xfn_bsxc_n2"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_bsxc_h"],
              [4n, 11n, 127n],
              [139n, 6n, 2n],
              [76n, "e", 6n, 11n],
              [34n, 6n, 3n],
              [1n, 7n, 0n],
              [9n, "rt_b_vec_ref"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      ),
      "xfn_bsxc_n2@11: call-clobbered register passed in rsi to rt_b_vec_ref"
    ],
    [
      "bsx-neg-clob-bsr-dead-cmov-src",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bsxc_n3",
            0n,
            0n,
            true,
            [
              [0n, "xfn_bsxc_n3"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_bsxc_h"],
              [4n, 7n, 24n],
              [139n, 6n, 7n],
              [76n, "e", 6n, 1n],
              [34n, 6n, 3n],
              [1n, 7n, 0n],
              [9n, "rt_b_vec_ref"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      ),
      "xfn_bsxc_n3@11: call-clobbered register passed in rsi to rt_b_vec_ref"
    ],
    [
      "bsx-neg-clob-bsr-self-src",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bsxc_n4",
            0n,
            0n,
            true,
            [
              [0n, "xfn_bsxc_n4"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_bsxc_h"],
              [4n, 11n, 127n],
              [139n, 6n, 6n],
              [76n, "e", 6n, 11n],
              [34n, 6n, 3n],
              [1n, 7n, 0n],
              [9n, "rt_b_vec_ref"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      ),
      "xfn_bsxc_n4@11: call-clobbered register passed in rsi to rt_b_vec_ref"
    ],
    [
      "fpx-neg-unguarded-f16c",
      null,
      xavPolDump("xfn_fpx_n1", 0n, [[0n, "xfn_fpx_n1"], [225n, 0n, 0n], [4n, 0n, 7n], [21n]]),
      "xfn_fpx_n1@1: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-unguarded-fma3",
      null,
      xavPolDump("xfn_fpx_n2", 0n, [[0n, "xfn_fpx_n2"], [215n, 0n, 1n, 2n], [4n, 0n, 7n], [21n]]),
      "xfn_fpx_n2@1: numeric SIMD opcode 215 requires proven rt_has_avx2_fma guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-wrong-flag-fma-for-f16c",
      null,
      xavPolDump(
        "xfn_fpx_n3",
        0n,
        [
          [0n, "xfn_fpx_n3"],
          [16n, 1n, "rt_has_avx2_fma"],
          [28n, 1n, 1n],
          [5n, "e", 9201n],
          [225n, 0n, 0n],
          [0n, 9201n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      "xfn_fpx_n3@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-wrong-flag-f16c-for-fma",
      null,
      xavPolDump(
        "xfn_fpx_n4",
        0n,
        [
          [0n, "xfn_fpx_n4"],
          [16n, 1n, "rt_has_f16c"],
          [28n, 1n, 1n],
          [5n, "e", 9202n],
          [215n, 0n, 1n, 2n],
          [0n, 9202n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      "xfn_fpx_n4@4: numeric SIMD opcode 215 requires proven rt_has_avx2_fma guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-inverted-branch-f16c",
      null,
      xavPolDump(
        "xfn_fpx_n5",
        0n,
        [
          [0n, "xfn_fpx_n5"],
          [16n, 1n, "rt_has_f16c"],
          [28n, 1n, 1n],
          [5n, "ne", 9203n],
          [225n, 0n, 0n],
          [0n, 9203n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      "xfn_fpx_n5@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-clobbered-flags-f16c",
      null,
      xavPolDump(
        "xfn_fpx_n6",
        0n,
        [
          [0n, "xfn_fpx_n6"],
          [16n, 1n, "rt_has_f16c"],
          [28n, 1n, 1n],
          [11n, 2n, 1n],
          [5n, "e", 9204n],
          [225n, 0n, 0n],
          [0n, 9204n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      "xfn_fpx_n6@5: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-join-bypass-f16c",
      null,
      xavPolDump(
        "xfn_fpx_n7",
        0n,
        [
          [0n, "xfn_fpx_n7"],
          [28n, 7n, 7n],
          [5n, "e", 9205n],
          [16n, 1n, "rt_has_f16c"],
          [28n, 1n, 1n],
          [5n, "e", 9206n],
          [0n, 9205n],
          [225n, 0n, 0n],
          [0n, 9206n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      "xfn_fpx_n7@7: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-unreachable-f16c",
      null,
      xavPolDump(
        "xfn_fpx_n8",
        0n,
        [[0n, "xfn_fpx_n8"], [4n, 0n, 7n], [21n], [0n, 9207n], [225n, 0n, 0n], [4n, 0n, 7n], [21n]]
      ),
      "xfn_fpx_n8@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-unguarded-sse41",
      null,
      xavPolDump("xfn_fpx_n9", 0n, [[0n, "xfn_fpx_n9"], [262n, 0n, 1n, 9n], [4n, 0n, 7n], [21n]]),
      "xfn_fpx_n9@1: numeric SIMD opcode 262 requires proven rt_has_sse41 guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-wrong-flag-f16c-for-sse41",
      null,
      xavPolDump(
        "xfn_fpx_n10",
        0n,
        [
          [0n, "xfn_fpx_n10"],
          [16n, 1n, "rt_has_f16c"],
          [28n, 1n, 1n],
          [5n, "e", 9208n],
          [262n, 0n, 1n, 9n],
          [0n, 9208n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      "xfn_fpx_n10@4: numeric SIMD opcode 262 requires proven rt_has_sse41 guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-wrong-flag-sse41-for-f16c",
      null,
      xavPolDump(
        "xfn_fpx_n11",
        0n,
        [
          [0n, "xfn_fpx_n11"],
          [16n, 1n, "rt_has_sse41"],
          [28n, 1n, 1n],
          [5n, "e", 9209n],
          [225n, 0n, 0n],
          [0n, 9209n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      "xfn_fpx_n11@4: numeric SIMD opcode 225 requires proven rt_has_f16c guard or byte-grounded CPU feature evidence"
    ],
    [
      "wrslow-neg-raw-r10-gc-slot",
      true,
      xavPolDump(
        "xfn_wrs_n1",
        1n,
        [
          [0n, "xfn_wrs_n1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [12n, 4n, 8n],
          [4n, 10n, 4096n],
          [9n, "rt_x64_wr_slow"],
          [3n, 5n, -16n, 10n],
          [4n, 7n, 7n],
          [4n, 6n, 7n],
          [9n, "rt_b_cons"],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_wrs_n1@10: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
    ],
    [
      "wrslow-neg-dead-r11-deref",
      true,
      xavPolDump(
        "xfn_wrs_n2",
        0n,
        [
          [0n, "xfn_wrs_n2"],
          [4n, 10n, 4096n],
          [9n, "rt_x64_wr_slow"],
          [2n, 0n, 11n, 0n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      "xfn_wrs_n2@3: memory access through call-clobbered register r11"
    ],
    [
      "wrslow-neg-tc-ptr-in-r10",
      true,
      xavPolDump(
        "xfn_wrs_n3",
        0n,
        [[0n, "xfn_wrs_n3"], [70n, 10n, 0n], [9n, "rt_x64_wr_slow"], [4n, 0n, 7n], [21n]]
      ),
      "xfn_wrs_n3@2: thread-context pointer passed in r10 to rt_x64_wr_slow"
    ],
    [
      "wrslow-neg-frame-ptr-in-r10",
      true,
      xavPolDump(
        "xfn_wrs_n4",
        0n,
        [[0n, "xfn_wrs_n4"], [1n, 10n, 4n], [9n, "rt_x64_wr_slow"], [4n, 0n, 7n], [21n]]
      ),
      "xfn_wrs_n4@2: frame pointer passed in r10 to rt_x64_wr_slow"
    ],
    [
      "wrslow-neg-forbid-lea-rip",
      true,
      xavPolDump("xfn_wrs_n5", 0n, [[0n, "xfn_wrs_n5"], [15n, 0n, "rt_x64_wr_slow"], [4n, 0n, 7n], [21n]]),
      "xfn_wrs_n5@1: forbidden lea-rip of trap/unwind/non-local label: rt_x64_wr_slow"
    ],
    [
      "wrslow-neg-forbid-jmp",
      true,
      xavPolDump(
        "xfn_wrs_n6",
        0n,
        [[0n, "xfn_wrs_n6"], [4n, 0n, 7n], [4n, 10n, 4096n], [7n, "rt_x64_wr_slow"]]
      ),
      "xfn_wrs_n6@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
    ],
    [
      "wrslow-neg-forbid-jmp-short",
      true,
      xavPolDump(
        "xfn_wrs_n7",
        0n,
        [[0n, "xfn_wrs_n7"], [4n, 0n, 7n], [4n, 10n, 4096n], [8n, "rt_x64_wr_slow"]]
      ),
      "xfn_wrs_n7@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
    ],
    [
      "wrslow-neg-forbid-jcc",
      true,
      xavPolDump(
        "xfn_wrs_n8",
        0n,
        [[0n, "xfn_wrs_n8"], [28n, 7n, 7n], [5n, "e", "rt_x64_wr_slow"], [4n, 0n, 7n], [21n]]
      ),
      "xfn_wrs_n8@2: forbidden conditional branch to call-only runtime leaf: rt_x64_wr_slow"
    ],
    [
      "wrslow-neg-forbid-quad-lbl",
      true,
      xavPolDump("xfn_wrs_n9", 0n, [[0n, "xfn_wrs_n9"], [4n, 0n, 7n], [21n], [47n, "rt_x64_wr_slow"]]),
      "xfn_wrs_n9@3: quad-label data word names a non-entry code label or forbidden runtime label: rt_x64_wr_slow"
    ],
    [
      "wrslow-neg-tail-tc-escape",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_wrs_tc_cal",
            1n,
            80n,
            true,
            [
              [0n, "xfn_wrs_tc_cal"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [12n, 4n, 8n],
              [4n, 0n, 7n],
              [3n, 5n, -16n, 0n],
              [9n, "xfn_wrs_tc_lau"],
              [4n, 1n, 0n],
              [3n, 0n, 320n, 1n],
              [1n, 4n, 5n],
              [19n, 5n],
              [4n, 0n, 7n],
              [21n]
            ]
          ],
          [
            "xfn_wrs_tc_lau",
            0n,
            80n,
            true,
            [[0n, "xfn_wrs_tc_lau"], [70n, 0n, 0n], [4n, 10n, 4096n], [7n, "rt_x64_wr_slow"]]
          ]
        ]
      ),
      "xfn_wrs_tc_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
    ],
    [
      "wrslow-neg-tail-fp-launder",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_wrs_fp_cal",
            1n,
            80n,
            true,
            [
              [0n, "xfn_wrs_fp_cal"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [12n, 4n, 8n],
              [9n, "xfn_wrs_fp_lau"],
              [4n, 1n, 7n],
              [3n, 0n, -64n, 1n],
              [1n, 4n, 5n],
              [19n, 5n],
              [4n, 0n, 7n],
              [21n]
            ]
          ],
          [
            "xfn_wrs_fp_lau",
            0n,
            80n,
            true,
            [[0n, "xfn_wrs_fp_lau"], [1n, 0n, 4n], [4n, 10n, 4096n], [7n, "rt_x64_wr_slow"]]
          ]
        ]
      ),
      "xfn_wrs_fp_lau@3: forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"
    ],
    [
      "fpx-neg-unguarded-avx512-vpmullq",
      null,
      xavPolDump("xfn_fpx_n12", 0n, [[0n, "xfn_fpx_n12"], [264n, 0n, 1n, 2n], [4n, 0n, 7n], [21n]]),
      "xfn_fpx_n12@1: numeric SIMD opcode 264 requires proven rt_has_avx512vl_dq guard or byte-grounded CPU feature evidence"
    ],
    [
      "fpx-neg-wrong-flag-avx2-for-avx512-vprolq",
      null,
      xavPolDump(
        "xfn_fpx_n13",
        0n,
        [
          [0n, "xfn_fpx_n13"],
          [16n, 1n, "rt_has_avx2_fma"],
          [28n, 1n, 1n],
          [5n, "e", 9210n],
          [265n, 0n, 1n, 31n],
          [0n, 9210n],
          [4n, 0n, 7n],
          [21n]
        ]
      ),
      "xfn_fpx_n13@4: numeric SIMD opcode 265 requires proven rt_has_avx512vl_dq guard or byte-grounded CPU feature evidence"
    ]
  ];
}

/** Positive regressions for bsf/bsr+cmove call-clobber hygiene and MIR-level FMA3/F16C (215/216/225/226) guards. */
// local
/** @returns {readonly unknown[]} */
function xavPolPosBsxFpxCases() {
  const cal = ["xfn_bsxc_hp", 0n, 0n, true, [[0n, "xfn_bsxc_hp"], [4n, 0n, 7n], [21n]]];
  return [
    [
      "bsx-pos-clob-bsr-cmove-rsi-vec-ref",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bsxc_p1",
            0n,
            0n,
            true,
            [
              [0n, "xfn_bsxc_p1"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_bsxc_hp"],
              [4n, 7n, 24n],
              [4n, 11n, 127n],
              [139n, 6n, 7n],
              [76n, "e", 6n, 11n],
              [34n, 6n, 3n],
              [1n, 7n, 0n],
              [9n, "rt_b_vec_ref"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      )
    ],
    [
      "bsx-pos-clob-bsf-cmove-rsi-vec-ref",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bsxc_p2",
            0n,
            0n,
            true,
            [
              [0n, "xfn_bsxc_p2"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_bsxc_hp"],
              [4n, 7n, 24n],
              [4n, 11n, 127n],
              [78n, 6n, 7n],
              [76n, "e", 6n, 11n],
              [34n, 6n, 3n],
              [1n, 7n, 0n],
              [9n, "rt_b_vec_ref"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      )
    ],
    [
      "fpx-pos-f16c-widen-guarded-je",
      null,
      xavPolDump(
        "xfn_fpx_p1",
        0n,
        [
          [0n, "xfn_fpx_p1"],
          [16n, 1n, "rt_has_f16c"],
          [28n, 1n, 1n],
          [5n, "e", 9101n],
          [225n, 0n, 0n],
          [0n, 9101n],
          [4n, 0n, 7n],
          [21n]
        ]
      )
    ],
    [
      "fpx-pos-f16c-narrow-guarded-je",
      null,
      xavPolDump(
        "xfn_fpx_p2",
        0n,
        [
          [0n, "xfn_fpx_p2"],
          [16n, 1n, "rt_has_f16c"],
          [28n, 1n, 1n],
          [5n, "e", 9102n],
          [226n, 0n, 0n, 0n],
          [0n, 9102n],
          [4n, 0n, 7n],
          [21n]
        ]
      )
    ],
    [
      "fpx-pos-fma3-guarded-cmp0-jne",
      null,
      xavPolDump(
        "xfn_fpx_p3",
        0n,
        [
          [0n, "xfn_fpx_p3"],
          [16n, 1n, "rt_has_avx2_fma"],
          [10n, 1n, 0n],
          [5n, "ne", 9103n],
          [7n, 9104n],
          [0n, 9103n],
          [215n, 0n, 1n, 2n],
          [0n, 9104n],
          [4n, 0n, 7n],
          [21n]
        ]
      )
    ],
    [
      "fpx-pos-sse41-roundsd-guarded-je",
      null,
      xavPolDump(
        "xfn_fpx_p4",
        0n,
        [
          [0n, "xfn_fpx_p4"],
          [16n, 1n, "rt_has_sse41"],
          [28n, 1n, 1n],
          [5n, "e", 9105n],
          [262n, 0n, 1n, 9n],
          [0n, 9105n],
          [4n, 0n, 7n],
          [21n]
        ]
      )
    ],
    [
      "wrslow-pos-frameless-preserves-rax",
      true,
      xavPolDump(
        "xfn_wrs_p1",
        0n,
        [
          [0n, "xfn_wrs_p1"],
          [1n, 0n, 7n],
          [4n, 10n, 4096n],
          [9n, "rt_x64_wr_slow"],
          [28n, 10n, 10n],
          [5n, "e", 9210n],
          [0n, 9210n],
          [21n]
        ]
      )
    ],
    [
      "wrslow-pos-framed-preserves-gc-tagged",
      true,
      xavPolDump(
        "xfn_wrs_p2",
        1n,
        [
          [0n, "xfn_wrs_p2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [12n, 4n, 8n],
          [4n, 0n, 7n],
          [4n, 10n, 4096n],
          [9n, "rt_x64_wr_slow"],
          [3n, 5n, -16n, 0n],
          [4n, 7n, 7n],
          [4n, 6n, 7n],
          [9n, "rt_b_cons"],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "fpx-pos-avx512-vpmullq-vprolq-guarded-je",
      null,
      xavPolDump(
        "xfn_fpx_p5",
        0n,
        [
          [0n, "xfn_fpx_p5"],
          [16n, 1n, "rt_has_avx512vl_dq"],
          [28n, 1n, 1n],
          [5n, "e", 9106n],
          [264n, 0n, 1n, 2n],
          [265n, 0n, 0n, 31n],
          [0n, 9106n],
          [4n, 0n, 7n],
          [21n]
        ]
      )
    ],
    [
      "avx2-pos-cmp-movemask-268-272",
      true,
      xavPolDump(
        "xfn_avxc_p1",
        0n,
        [
          [0n, "xfn_avxc_p1"],
          [113n, 4n, 4n, 4n],
          [113n, 8n, 8n, 8n],
          [113n, 10n, 10n, 10n],
          [113n, 12n, 12n, 12n],
          [268n, 15n, 8n, 12n],
          [269n, 0n, 15n, 8n],
          [270n, 10n, 4n, 10n, 0n],
          [270n, 10n, 4n, 10n, 1n],
          [270n, 15n, 8n, 0n, 31n],
          [271n, 11n, 10n],
          [272n, 11n, 10n],
          [105n],
          [4n, 0n, 7n],
          [21n]
        ]
      )
    ]
  ];
}

/**
 * Positive twins: a mir-nhr function compares its saved, fully written r12 in every cmp/test form, a GC function's
 * nursery compares keep the fast path, a trap while rbp still names the caller's frame (after `push rbp`) or after the
 * second prologue's push-i, a prologue path joining an epilogue path at `pop rbp`, and the compiler's trap frame
 * `push rbp; mov rbp, rsp; call trap`, whose return address fills `[rbp-8]` (over a planted word too), still verify.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosS1NhrFphdrCases() {
  return append(
    [
      [
        "s1-pos-fphdr-leaf-trap-frame",
        true,
        xavPolDump(
          "xfn_s1p34",
          0n,
          [
            [0n, "xfn_s1p34"],
            [13n, 7n, 7n],
            [5n, "ne", 97n],
            [1n, 0n, 7n],
            [21n],
            [0n, 97n],
            [18n, 5n],
            [1n, 5n, 4n],
            [9n, "rt_err_not_num"],
            [75n]
          ]
        )
      ],
      [
        "s1-pos-fphdr-trap-call-overwrites-planted-word",
        true,
        xavPolDump("xfn_s1p35", 0n, xavPolFphdrPlantInsts("xfn_s1p35", [[9n, "rt_err_type"], [75n]]))
      ],
      [
        "s1-pos-nhr-cmp-saved-written-r12",
        true,
        xavPolDump(
          "xfn_s1p29",
          0n,
          [
            [0n, "xfn_s1p29"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1515870752n],
            [12n, 4n, 8n],
            [3n, 5n, -16n, 12n],
            [1n, 12n, 7n],
            [22n, 12n, 6n],
            [28n, 12n, 12n],
            [10n, 12n, 5n],
            [13n, 12n, 1n],
            [5n, "e", 93n],
            [4n, 0n, 7n],
            [0n, 93n],
            [2n, 12n, 5n, -16n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        )
      ],
      [
        "s1-pos-gc-nursery-cmp-r12-r13",
        true,
        xavPolDump(
          "xfn_s1p30",
          1n,
          [
            [0n, "xfn_s1p30"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1n],
            [12n, 4n, 8n],
            [4n, 0n, 7n],
            [3n, 5n, -16n, 0n],
            [22n, 12n, 13n],
            [28n, 13n, 13n],
            [10n, 13n, 0n],
            [13n, 12n, 7n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        )
      ],
      [
        "s1-pos-fphdr-trap-after-push-rbp",
        true,
        xavPolDump(
          "xfn_s1p31",
          0n,
          [
            [0n, "xfn_s1p31"],
            [18n, 5n],
            [13n, 7n, 7n],
            [5n, "ne", "rt_err_type"],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        )
      ],
      [
        "s1-pos-fphdr-trap-after-reframe-push-i",
        true,
        xavPolDump(
          "xfn_s1p32",
          0n,
          [
            [0n, "xfn_s1p32"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [1n, 4n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [13n, 7n, 7n],
            [5n, "ne", "rt_err_type"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        )
      ],
      [
        "s1-pos-fphdr-epilogue-join-pop-rbp",
        true,
        xavPolDump(
          "xfn_s1p33",
          0n,
          [
            [0n, "xfn_s1p33"],
            [18n, 5n],
            [13n, 7n, 7n],
            [5n, "ne", 96n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [0n, 96n],
            [19n, 5n],
            [4n, 0n, 7n],
            [21n]
          ]
        )
      ],
      [
        "l1-pos-x64-r12-batch-headroom",
        true,
        xavPolDump(
          "xfn_l1p1",
          0n,
          [
            [0n, "xfn_l1p1"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [14n, 11n, 12n, 48n],
            [22n, 11n, 13n],
            [5n, "a", 9530n],
            [1n, 0n, 12n],
            [11n, 12n, 16n],
            [0n, 9531n],
            [1n, 0n, 12n],
            [11n, 12n, 32n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n],
            [0n, 9530n],
            [4n, 7n, 48n],
            [9n, "rt_alloc"],
            [14n, 12n, 0n, 16n],
            [7n, 9531n]
          ]
        )
      ],
      [
        "s1-pos-r387-compact-entry-sguard",
        null,
        xavPolDump(
          "xfn_r387p1",
          0n,
          [
            [0n, "xfn_r387p1"],
            [70n, 11n, 504n],
            [22n, 4n, 11n],
            [5n, "be", "rt_sb_stack_err"],
            [18n, 14n],
            [18n, 15n],
            [18n, 12n],
            [18n, 13n],
            [4n, 12n, 16n],
            [4n, 13n, 8n],
            [1n, 0n, 12n],
            [19n, 13n],
            [19n, 12n],
            [19n, 15n],
            [19n, 14n],
            [21n]
          ]
        )
      ],
      [
        "s1-pos-r387-framed-calls-compact-entry-sguard",
        null,
        xavPolFnsDump(
          [
            [
              "xfn_r387p2_top",
              0n,
              80n,
              true,
              [
                [0n, "xfn_r387p2_top"],
                [18n, 5n],
                [1n, 5n, 4n],
                [20n, 1515870755n],
                [12n, 4n, 24n],
                [3n, 5n, -16n, 12n],
                [3n, 5n, -24n, 13n],
                [4n, 12n, 16n],
                [9n, "xfn_r387p2_leaf"],
                [2n, 12n, 5n, -16n],
                [2n, 13n, 5n, -24n],
                [1n, 4n, 5n],
                [19n, 5n],
                [21n]
              ]
            ],
            [
              "xfn_r387p2_leaf",
              0n,
              80n,
              true,
              [
                [0n, "xfn_r387p2_leaf"],
                [70n, 11n, 504n],
                [22n, 4n, 11n],
                [5n, "be", "rt_sb_stack_err"],
                [18n, 12n],
                [4n, 12n, 16n],
                [1n, 0n, 12n],
                [19n, 12n],
                [21n]
              ]
            ]
          ]
        )
      ]
    ],
    append(
      xavPolPosBsxFpxCases(),
      append(
        xavPolPosT2WrsZgrdCases(),
        append(
          xavT2PosR1074LoopPhiCases(),
          append(xavPolPosBsxNzPrespillCases(), append(xavPolPosFxFlagSlotCases(), xavPolPosFxretAdrCases()))
        )
      )
    )
  );
}

/**
 * Positive regressions for raw-mv `rt_x64_wr_slow`/`rax-only`/`cca-set`/`setcc+movzx` seeding, `rt_x64_wr_slow`
 * `aux.fx` preservation, and `xav-zero-guard-shape` (`and-rr` + pure XMM `pxor` + full x86-64 `setcc` cc-negation).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosT2WrsZgrdCases() {
  return [
    [
      "t2-pos-x64-raw-mv-wr-slow-gc-slot",
      null,
      [
        sym("xa-air-mir-dump-v2"),
        "m4b",
        null,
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
            [sym("block"), sym("entry"), null, [sym("ret"), sym("x"), sym("y"), sym("x")]]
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
              null,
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
            0n,
            0n,
            0n,
            [
              [0n, "xfn_f_wrs_mv"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [1n, 0n, 7n],
              [1n, 10n, 7n],
              [9n, "rt_x64_wr_slow"],
              [28n, 10n, 10n],
              [140n, "e", 1n],
              [141n, 1n],
              [34n, 1n, 3n],
              [1n, 2n, 6n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "f_wrs_mv"],
              [
                sym("tier2-v1"),
                [
                  sym("sig"),
                  [sym("params"), sym("val"), sym("val")],
                  [sym("rets"), sym("val"), sym("val"), sym("val")],
                  [sym("raw-mv")]
                ],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ],
          [
            "xfn_caller",
            3n,
            48n,
            0n,
            [
              [0n, "xfn_caller"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 3n],
              [20n, 7n],
              [20n, 7n],
              [20n, 7n],
              [9n, "xfn_f_wrs_mv"],
              [3n, 5n, -16n, 0n],
              [3n, 5n, -24n, 2n],
              [3n, 5n, -32n, 1n],
              [4n, 7n, 16n],
              [9n, "rt_alloc"],
              [2n, 0n, 5n, -32n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "caller"],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      "t2-pos-x64-raw-mv-rax-only-and-cca",
      null,
      [
        sym("xa-air-mir-dump-v2"),
        "m4b",
        null,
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
            [sym("block"), sym("entry"), null, [sym("ret"), sym("x"), sym("y")]]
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
              null,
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
            0n,
            0n,
            0n,
            [
              [0n, "xfn_f_rt_mv"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [1n, 8n, 6n],
              [9n, "rt_b_vec_len"],
              [9n, "rt_cmp"],
              [1n, 2n, 8n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "f_rt_mv"],
              [
                sym("tier2-v1"),
                [
                  sym("sig"),
                  [sym("params"), sym("val"), sym("val")],
                  [sym("rets"), sym("val"), sym("val")],
                  [sym("raw-mv")]
                ],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ],
          [
            "xfn_caller",
            1n,
            32n,
            0n,
            [
              [0n, "xfn_caller"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [20n, 7n],
              [9n, "xfn_f_rt_mv"],
              [3n, 5n, -16n, 2n],
              [4n, 7n, 16n],
              [9n, "rt_alloc"],
              [2n, 0n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "caller"],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      "wrs-pos-preserves-aux-fx",
      null,
      xavPolDump(
        "xfn_wrsp1",
        1n,
        [
          [0n, "xfn_wrsp1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [4n, 8n, 16n],
          [1n, 10n, 7n],
          [9n, "rt_x64_wr_slow"],
          [4n, 1n, 3n],
          [37n, 8n, 1n],
          [3n, 5n, -16n, 8n],
          [4n, 7n, 16n],
          [9n, "rt_alloc"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "zgrd-pos-and-rr-pxor-je",
      null,
      xavPolDump(
        "xfn_zgp1",
        1n,
        [
          [0n, "xfn_zgp1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [4n, 2n, 1n],
          [4n, 1n, 3n],
          [26n, 2n, 1n],
          [168n, 2n, 2n],
          [5n, "e", 9601n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 9601n],
          [3n, 5n, -16n, 2n],
          [4n, 7n, 16n],
          [9n, "rt_alloc"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "zgrd-pos-setg-movzx-jle",
      null,
      xavPolDump(
        "xfn_zgp2",
        1n,
        [
          [0n, "xfn_zgp2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [1n, 1n, 7n],
          [28n, 1n, 1n],
          [140n, "g", 1n],
          [141n, 1n],
          [5n, "le", 9602n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 9602n],
          [3n, 5n, -16n, 1n],
          [4n, 7n, 16n],
          [9n, "rt_alloc"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "fx-pos-and7-gap-intervening-op",
      null,
      xavPolDump(
        "xfn_zgp3",
        2n,
        [
          [0n, "xfn_zgp3"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 2n],
          [18n, 3n],
          [20n, 7n],
          [12n, 4n, 32n],
          [2n, 6n, 7n, 0n],
          [1n, 0n, 6n],
          [31n, 0n, 7n],
          [4n, 1n, 8n],
          [28n, 0n, 0n],
          [5n, "ne", 9603n],
          [14n, 2n, 6n, -8n],
          [3n, 5n, -24n, 2n],
          [4n, 7n, 7n],
          [4n, 6n, 7n],
          [9n, "rt_b_cons"],
          [0n, 9603n],
          [4n, 0n, 7n],
          [2n, 3n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ]
  ];
}

/**
 * Positive regressions for pre-spill closure-guard alias preservation across GS/ALU/running-GC ops, NHR `bsf+cmove`
 * full-def on `r13`, must-nonzero `bsf`/`bsr` guards (`sar`/`xor` + `je`), and zero-polarity tag-7 fixnum implications.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosBsxNzPrespillCases() {
  const cal = ["xfn_bnzp_h", 0n, 0n, true, [[0n, "xfn_bnzp_h"], [4n, 0n, 7n], [21n]]];
  return [
    [
      "clo-pos-prespill-gs-imul-gcd",
      null,
      xavPolDump(
        "xfn_bnp1",
        2n,
        [
          [0n, "xfn_bnp1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [12n, 4n, 16n],
          [3n, 5n, -16n, 7n],
          [150n, 200n, 0n],
          [37n, 11n, 6n],
          [142n, 5n, -8n, 1n],
          [142n, 5n, -24n, 7n],
          [14n, 11n, 7n, -4n],
          [13n, 11n, 7n],
          [5n, "ne", 9701n],
          [1n, 7n, 6n],
          [2n, 10n, 5n, -16n],
          [2n, 11n, 10n, 4n],
          [59n, 11n],
          [0n, 9701n],
          [142n, 5n, -16n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "nhr-pos-r13-bsf-cmove",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_bnp2",
            0n,
            112n,
            null,
            [
              [0n, "xfn_bnp2"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 11n, 64n],
              [78n, 13n, 7n],
              [76n, "e", 13n, 11n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      )
    ],
    [
      "bsx-pos-nz-sar-je-bsf",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bnp3",
            0n,
            0n,
            true,
            [
              [0n, "xfn_bnp3"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_bnzp_h"],
              [36n, 0n, 3n],
              [5n, "e", 9703n],
              [78n, 11n, 0n],
              [34n, 11n, 3n],
              [1n, 6n, 11n],
              [4n, 7n, 7n],
              [9n, "rt_b_vec_ref"],
              [0n, 9703n],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      )
    ],
    [
      "bsx-pos-nz-xor-je-crossblk-bsr",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bnp4",
            1n,
            0n,
            true,
            [
              [0n, "xfn_bnp4"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [9n, "xfn_bnzp_h"],
              [27n, 0n, 3n],
              [5n, "e", 9704n],
              [10n, 3n, 0n],
              [5n, "e", 9704n],
              [139n, 11n, 0n],
              [33n, 11n, 63n],
              [34n, 11n, 3n],
              [1n, 6n, 11n],
              [1n, 7n, 3n],
              [9n, "rt_b_vec_ref"],
              [0n, 9704n],
              [4n, 0n, 7n],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      )
    ],
    [
      "impl-pos-tag7-zero-polarity-and-zmask-union",
      null,
      xavPolDump(
        "xfn_bnp5",
        2n,
        [
          [0n, "xfn_bnp5"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 2n],
          [20n, 7n],
          [20n, 7n],
          [1n, 10n, 7n],
          [31n, 10n, 7n],
          [5n, "e", 9705n],
          [10n, 10n, 6n],
          [5n, "ne", 9706n],
          [0n, 9705n],
          [28n, 10n, 10n],
          [5n, "ne", 9706n],
          [24n, 10n, 7n],
          [3n, 5n, -16n, 10n],
          [4n, 8n, 3n],
          [37n, 8n, 7n],
          [3n, 5n, -24n, 8n],
          [4n, 7n, 16n],
          [9n, "rt_alloc"],
          [0n, 9706n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ]
  ];
}

/** Negative regressions for `op 142` pre-spill overwrites, NHR `bsf` leaks, invalid nonzero guards, and tag-7 polarity/clobbers. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegBsxNzPrespillCases() {
  const cal = ["xfn_bnzn_h", 0n, 0n, true, [[0n, "xfn_bnzn_h"], [4n, 0n, 7n], [21n]]];
  return [
    [
      "clo-neg-prespill-imm142-overwrite",
      null,
      xavPolDump(
        "xfn_bnn1",
        1n,
        [
          [0n, "xfn_bnn1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [3n, 5n, -16n, 7n],
          [142n, 5n, -16n, 7n],
          [14n, 11n, 7n, -4n],
          [13n, 11n, 7n],
          [5n, "ne", 9711n],
          [1n, 7n, 6n],
          [2n, 10n, 5n, -16n],
          [2n, 11n, 10n, 4n],
          [59n, 11n],
          [0n, 9711n],
          [142n, 5n, -16n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_bnn1@13: unverified call-r target r11"
    ],
    [
      "clo-neg-prespill-imm142-misaligned",
      null,
      xavPolDump(
        "xfn_bnn2",
        1n,
        [
          [0n, "xfn_bnn2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [12n, 4n, 16n],
          [3n, 5n, -16n, 7n],
          [142n, 5n, -28n, 0n],
          [14n, 11n, 7n, -4n],
          [13n, 11n, 7n],
          [5n, "ne", 9712n],
          [1n, 7n, 6n],
          [2n, 10n, 5n, -16n],
          [2n, 11n, 10n, 4n],
          [59n, 11n],
          [0n, 9712n],
          [142n, 5n, -16n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_bnn2@14: unverified call-r target r11"
    ],
    [
      "nhr-neg-r13-bsf-lone-read",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_bnn3",
            0n,
            112n,
            null,
            [
              [0n, "xfn_bnn3"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [78n, 13n, 7n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "xfn_bnn3@11: R4 violation: read of unsaved/uninitialized heap reg r13"
    ],
    [
      "nhr-neg-r13-bsf-cmovne",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_bnn4",
            0n,
            112n,
            null,
            [
              [0n, "xfn_bnn4"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 11n, 64n],
              [78n, 13n, 7n],
              [76n, "ne", 13n, 11n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "xfn_bnn4@12: R4 violation: read of unsaved/uninitialized heap reg r13"
    ],
    [
      "nhr-neg-r13-bsf-self-src",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_bnn5",
            0n,
            112n,
            null,
            [
              [0n, "xfn_bnn5"],
              [70n, 11n, 504n],
              [22n, 4n, 11n],
              [5n, "be", "rt_sb_stack_err"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1515870755n],
              [12n, 4n, 24n],
              [3n, 5n, -16n, 12n],
              [3n, 5n, -24n, 13n],
              [4n, 11n, 64n],
              [78n, 13n, 13n],
              [76n, "e", 13n, 11n],
              [1n, 0n, 13n],
              [2n, 12n, 5n, -16n],
              [2n, 13n, 5n, -24n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "xfn_bnn5@11: R4 violation: read of unsaved/uninitialized heap reg r13"
    ],
    [
      "bsx-neg-nz-sar0-je-bsf",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bnn6",
            0n,
            0n,
            true,
            [
              [0n, "xfn_bnn6"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_bnzn_h"],
              [36n, 0n, 0n],
              [5n, "e", 9716n],
              [78n, 11n, 0n],
              [34n, 11n, 3n],
              [1n, 6n, 11n],
              [4n, 7n, 7n],
              [9n, "rt_b_vec_ref"],
              [0n, 9716n],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      ),
      "xfn_bnn6@12: call-clobbered register passed in rsi to rt_b_vec_ref"
    ],
    [
      "bsx-neg-nz-cmp-nonzero-je-bsf",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bnn7",
            0n,
            0n,
            true,
            [
              [0n, "xfn_bnn7"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [9n, "xfn_bnzn_h"],
              [10n, 0n, 8n],
              [5n, "e", 9717n],
              [78n, 11n, 0n],
              [34n, 11n, 3n],
              [1n, 6n, 11n],
              [4n, 7n, 7n],
              [9n, "rt_b_vec_ref"],
              [0n, 9717n],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      ),
      "xfn_bnn7@12: call-clobbered register passed in rsi to rt_b_vec_ref"
    ],
    [
      "bsx-neg-nz-join-drops-bsf",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bnn8",
            1n,
            0n,
            true,
            [
              [0n, "xfn_bnn8"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [9n, "xfn_bnzn_h"],
              [10n, 3n, 0n],
              [5n, "e", 9718n],
              [28n, 0n, 0n],
              [5n, "e", 9719n],
              [0n, 9718n],
              [78n, 11n, 0n],
              [34n, 11n, 3n],
              [1n, 6n, 11n],
              [1n, 7n, 3n],
              [9n, "rt_b_vec_ref"],
              [0n, 9719n],
              [4n, 0n, 7n],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      ),
      "xfn_bnn8@15: call-clobbered register passed in rsi to rt_b_vec_ref"
    ],
    [
      "bsx-neg-nz-clobbered-between-bsf",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_bnn9",
            1n,
            0n,
            true,
            [
              [0n, "xfn_bnn9"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [9n, "xfn_bnzn_h"],
              [27n, 0n, 3n],
              [5n, "e", 9720n],
              [1n, 0n, 3n],
              [78n, 11n, 0n],
              [34n, 11n, 3n],
              [1n, 6n, 11n],
              [1n, 7n, 3n],
              [9n, "rt_b_vec_ref"],
              [0n, 9720n],
              [4n, 0n, 7n],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          cal
        ]
      ),
      "xfn_bnn9@13: call-clobbered register passed in rsi to rt_b_vec_ref"
    ],
    [
      "impl-neg-tag7-wrong-branch-jne",
      null,
      xavPolDump(
        "xfn_bnn10",
        1n,
        [
          [0n, "xfn_bnn10"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [1n, 10n, 7n],
          [31n, 10n, 7n],
          [5n, "e", 9720n],
          [10n, 10n, 6n],
          [5n, "ne", 9722n],
          [0n, 9720n],
          [28n, 10n, 10n],
          [5n, "ne", 9721n],
          [0n, 9722n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 9721n],
          [4n, 8n, 3n],
          [37n, 8n, 7n],
          [3n, 5n, -16n, 8n],
          [4n, 7n, 16n],
          [9n, "rt_alloc"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_bnn10@23: R1 violation: raw/uninit value live in GC-root slot at call rt_alloc"
    ],
    [
      "impl-neg-tag7-witness-clobbered",
      null,
      xavPolDump(
        "xfn_bnn11",
        1n,
        [
          [0n, "xfn_bnn11"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [1n, 10n, 7n],
          [31n, 10n, 7n],
          [5n, "e", 9723n],
          [10n, 10n, 6n],
          [5n, "ne", 9724n],
          [0n, 9723n],
          [1n, 7n, 6n],
          [28n, 10n, 10n],
          [5n, "ne", 9724n],
          [4n, 8n, 3n],
          [37n, 8n, 7n],
          [3n, 5n, -16n, 8n],
          [4n, 7n, 16n],
          [9n, "rt_alloc"],
          [0n, 9724n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_bnn11@18: R1 violation: raw/uninit value live in GC-root slot at call rt_alloc"
    ],
    [
      "avx2-neg-vcmppd-imm32",
      true,
      xavPolDump("xfn_avxc_n1", 0n, [[0n, "xfn_avxc_n1"], [270n, 0n, 1n, 2n, 32n], [4n, 0n, 7n], [21n]]),
      "xfn_avxc_n1@1: invalid vcmppd operand in op 270"
    ],
    [
      "avx2-neg-vcmppd-arity4",
      true,
      xavPolDump("xfn_avxc_n2", 0n, [[0n, "xfn_avxc_n2"], [270n, 0n, 1n, 2n], [4n, 0n, 7n], [21n]]),
      "xfn_avxc_n2@1: invalid vcmppd operand in op 270"
    ],
    [
      "avx2-neg-vpcmpgtb-badreg",
      true,
      xavPolDump("xfn_avxc_n3", 0n, [[0n, "xfn_avxc_n3"], [268n, 16n, 1n, 2n], [4n, 0n, 7n], [21n]]),
      "xfn_avxc_n3@1: invalid VEX yyy operand in op 268"
    ],
    [
      "avx2-neg-vmovmskpd-raw-root",
      true,
      xavPolDump(
        "xfn_avxc_n4",
        1n,
        [
          [0n, "xfn_avxc_n4"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [12n, 4n, 8n],
          [142n, 5n, -16n, 7n],
          [113n, 1n, 1n, 1n],
          [272n, 0n, 1n],
          [3n, 5n, -16n, 0n],
          [9n, "rt_b_cons"],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_avxc_n4@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
    ],
    [
      "avx2-neg-vmovmskps-r203-retaddr",
      true,
      xavPolDump(
        "xfn_avxc_n5",
        2n,
        [
          [0n, "xfn_avxc_n5"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 2n],
          [18n, 3n],
          [20n, 7n],
          [12n, 4n, 16n],
          [2n, 0n, 5n, 8n],
          [79n, 0n, 0n],
          [271n, 1n, 0n],
          [34n, 1n, 3n],
          [1n, 3n, 1n],
          [9n, "rt_b_cons"],
          [2n, 3n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_avxc_n5@12: R1 violation: raw unboxed value in callee-saved GC root reg"
    ]
  ];
}

/**
 * Build an x86-64 Tier-2 `-v2` dump for loop-carried unique-call `(phi call:C#0 param:grad)` + per-phi heap-clean
 * epoch `pc:*`: `mode` is `'ok` (clean loop), `'no-upd` (backedge omits `mov rdi, rax`), `'hwrite` (heap store before
 * `l.load`), or `'two-calls` (two distinct call sites to callee in the loop).
 */
// local
/** @param {string} mode @returns {readonly unknown[]} */
function xavT2R1074LoopPhiDump(mode) {
  const f15 = [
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
  ];
  const cparams = cons(sym("val"), append(f15, [sym("f64")]));
  const cabi = [[sym("raw-f64-v2")], cons(sym("params"), cparams), [sym("rets"), sym("val")]];
  const clayout = [
    [0n, sym("val"), sym("gpr"), 0n],
    [1n, sym("f64"), sym("fp"), sym("xmm0")],
    [2n, sym("f64"), sym("fp"), sym("xmm1")],
    [3n, sym("f64"), sym("fp"), sym("xmm2")],
    [4n, sym("f64"), sym("fp"), sym("xmm3")],
    [5n, sym("f64"), sym("fp"), sym("xmm4")],
    [6n, sym("f64"), sym("fp"), sym("xmm5")],
    [7n, sym("f64"), sym("fp"), sym("xmm6")],
    [8n, sym("f64"), sym("fp"), sym("xmm7")],
    [9n, sym("f64"), sym("fp"), sym("xmm8")],
    [10n, sym("f64"), sym("fp"), sym("xmm9")],
    [11n, sym("f64"), sym("fp"), sym("xmm10")],
    [12n, sym("f64"), sym("fp"), sym("xmm11")],
    [13n, sym("f64"), sym("fp"), sym("xmm12")],
    [14n, sym("f64"), sym("fp"), sym("xmm13")],
    [15n, sym("f64"), sym("fp"), sym("xmm14")],
    [16n, sym("f64"), sym("tier2"), 0n]
  ];
  const airCal = [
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
    [sym("block"), sym("entry"), null, [sym("ret"), sym("g")]]
  ];
  const airLoop = (al_eq(mode, sym("hwrite")) ? [
    sym("block"),
    sym("body"),
    [[sym("bp"), sym("val")]],
    [sym("l.store"), [sym("type"), sym("f64")], sym("bp"), [sym("i"), 59n], sym("x")],
    [
      sym("="),
      [sym("lv"), sym("f64")],
      [sym("l.load"), [sym("type"), sym("f64")], sym("bp"), [sym("i"), 59n]]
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
  ] : (al_eq(mode, sym("two-calls")) ? [
    sym("block"),
    sym("body"),
    [[sym("bp"), sym("val")]],
    [
      sym("="),
      [sym("lv"), sym("f64")],
      [sym("l.load"), [sym("type"), sym("f64")], sym("bp"), [sym("i"), 59n]]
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
  ] : [
    sym("block"),
    sym("body"),
    [[sym("bp"), sym("val")]],
    [
      sym("="),
      [sym("lv"), sym("f64")],
      [sym("l.load"), [sym("type"), sym("f64")], sym("bp"), [sym("i"), 59n]]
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
  ]));
  const mirCal = [
    "xfn_f_lp",
    0n,
    16n,
    0n,
    [
      [0n, "xfn_f_lp"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 8n],
      [95n, 0n, 5n, 16n],
      [1n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ],
    null,
    [
      sym("ev"),
      1n,
      [sym("air-fn"), "f_lp"],
      [
        sym("tier2-v1"),
        [sym("sig"), cons(sym("params"), cparams), [sym("rets"), sym("val")], [sym("raw-f64-v2")]],
        cons(sym("layout"), clayout),
        1n,
        0n,
        [sym("entry-copy"), 5n, 6n, [0n, "s0", 5n, 0n]],
        [sym("calls")]
      ]
    ]
  ];
  const mirBody = (al_eq(mode, sym("no-upd")) ? [
    [0n, "xfn_lp_drv"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 1n],
    [18n, 3n],
    [12n, 4n, 16n],
    [1n, 3n, 7n],
    [0n, 9801n],
    [95n, 1n, 7n, 59n],
    [96n, 4n, 0n, 1n],
    [9n, "xfn_f_lp"],
    [1n, 7n, 3n],
    [7n, 9801n]
  ] : (al_eq(mode, sym("hwrite")) ? [
    [0n, "xfn_lp_drv"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 24n],
    [0n, 9801n],
    [96n, 7n, 59n, 0n],
    [95n, 1n, 7n, 59n],
    [96n, 4n, 0n, 1n],
    [9n, "xfn_f_lp"],
    [1n, 7n, 0n],
    [7n, 9801n]
  ] : (al_eq(mode, sym("two-calls")) ? [
    [0n, "xfn_lp_drv"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 24n],
    [0n, 9801n],
    [95n, 1n, 7n, 59n],
    [96n, 4n, 0n, 1n],
    [9n, "xfn_f_lp"],
    [1n, 7n, 0n],
    [96n, 4n, 0n, 1n],
    [9n, "xfn_f_lp"],
    [1n, 7n, 0n],
    [7n, 9801n]
  ] : [
    [0n, "xfn_lp_drv"],
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 24n],
    [0n, 9801n],
    [95n, 1n, 7n, 59n],
    [96n, 4n, 0n, 1n],
    [9n, "xfn_f_lp"],
    [1n, 7n, 0n],
    [7n, 9801n]
  ])));
  const t2Calls = (al_eq(mode, sym("no-upd")) ? [[10n, "xfn_f_lp", 1n, [0n, "lv", 9n]]] : (al_eq(mode, sym("hwrite")) ? [[9n, "xfn_f_lp", 1n, [0n, "lv", 8n]]] : (al_eq(mode, sym("two-calls")) ? [[8n, "xfn_f_lp", 1n, [0n, "lv", 7n]], [11n, "xfn_f_lp", 1n, [0n, "lv", 10n]]] : [[8n, "xfn_f_lp", 1n, [0n, "lv", 7n]]])));
  return [
    sym("xa-air-mir-dump-v2"),
    "m4b",
    null,
    [
      sym("air-module"),
      "m",
      airCal,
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
        airLoop
      ]
    ],
    [
      mirCal,
      [
        "xfn_lp_drv",
        (al_eq(mode, sym("no-upd")) ? 1n : 0n),
        32n,
        0n,
        mirBody,
        null,
        [
          sym("ev"),
          1n,
          [sym("air-fn"), "lp_drv"],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("f64")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("f64"), sym("fp"), sym("xmm0")]],
            0n,
            16n,
            [sym("entry-copy"), 0n, 0n],
            cons(sym("calls"), t2Calls)
          ]
        ]
      ]
    ]
  ];
}

/** Positive x86-64 Tier-2 loop-carried unique-call `(phi ...)` + `pc:*` fixture (R1074). */
// local
/** @returns {readonly unknown[]} */
function xavT2PosR1074LoopPhiCases() {
  return [["t2-pos-r1074-loop-phi-uniq-call", null, xavT2R1074LoopPhiDump(sym("ok"))]];
}

/**
 * Negative x86-64 Tier-2 loop-carried `(phi ...)` fixtures (R1074): missing backedge update, heap write before load,
 * and two calls to the same callee in one loop.
 */
// local
/** @returns {readonly unknown[]} */
function xavT2NegR1074LoopPhiCases() {
  return [
    [
      "t2-neg-r1074-loop-phi-missing-backedge",
      null,
      xavT2R1074LoopPhiDump(sym("no-upd")),
      "Tier-2 out slot 0 stores token 'inst:8', expected '(load (phi call:f_lp#0 param:grad) 59)' for 'lv'"
    ],
    [
      "t2-neg-r1074-loop-phi-heap-write-before-load",
      null,
      xavT2R1074LoopPhiDump(sym("hwrite")),
      "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
    ],
    [
      "t2-neg-r1074-loop-phi-two-calls-in-loop",
      null,
      xavT2R1074LoopPhiDump(sym("two-calls")),
      "Tier-2 out slot 0 has unmodeled AIR value 'lv'"
    ]
  ];
}

/**
 * Positive regression for `xav-fx-flag-slot-edge`: `mov rax, [rbp-56]; test al, 7; sete al; movzx rax, al;
 * [nil-init other slots]; test rax, rax; je fail` refines `[rbp-56]` (initially `'nfx`) as a proven fixnum on fallthrough.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosFxFlagSlotCases() {
  return [
    [
      "fx-flag-slot-pos-intervening-nil-store",
      null,
      xavPolDump(
        "xfn_ffsp1",
        2n,
        [
          [0n, "xfn_ffsp1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 2n],
          [18n, 3n],
          [20n, 7n],
          [12n, 4n, 64n],
          [142n, 5n, -56n, 7n],
          [2n, 0n, 5n, -56n],
          [13n, 0n, 7n],
          [140n, "e", 0n],
          [141n, 0n],
          [142n, 5n, -48n, 7n],
          [28n, 0n, 0n],
          [5n, "e", 9730n],
          [2n, 1n, 5n, -56n],
          [14n, 2n, 1n, 8n],
          [3n, 5n, -24n, 2n],
          [9n, "rt_b_cons"],
          [0n, 9730n],
          [4n, 0n, 7n],
          [2n, 3n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ]
  ];
}

/**
 * Adversarial negative regressions for `xav-fx-flag-slot-edge`: intervening overwrite of the tested slot,
 * wrong `setne`+`je` polarity, and clobber of the materialized flag register must all reject with R1 violation.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegFxFlagSlotCases() {
  return [
    [
      "fx-flag-slot-neg-intervening-overwrite",
      null,
      xavPolDump(
        "xfn_ffsn1",
        2n,
        [
          [0n, "xfn_ffsn1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 2n],
          [18n, 3n],
          [20n, 7n],
          [12n, 4n, 64n],
          [4n, 6n, 7n],
          [3n, 5n, -56n, 7n],
          [2n, 0n, 5n, -56n],
          [13n, 0n, 7n],
          [140n, "e", 0n],
          [141n, 0n],
          [3n, 5n, -56n, 6n],
          [28n, 0n, 0n],
          [5n, "e", 9731n],
          [2n, 1n, 5n, -56n],
          [14n, 2n, 1n, 8n],
          [3n, 5n, -24n, 2n],
          [9n, "rt_b_cons"],
          [0n, 9731n],
          [4n, 0n, 7n],
          [2n, 3n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "R1 violation"
    ],
    [
      "fx-flag-slot-neg-wrong-polarity",
      null,
      xavPolDump(
        "xfn_ffsn2",
        2n,
        [
          [0n, "xfn_ffsn2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 2n],
          [18n, 3n],
          [20n, 7n],
          [12n, 4n, 64n],
          [142n, 5n, -56n, 7n],
          [2n, 0n, 5n, -56n],
          [13n, 0n, 7n],
          [140n, "ne", 0n],
          [141n, 0n],
          [142n, 5n, -48n, 7n],
          [28n, 0n, 0n],
          [5n, "e", 9732n],
          [2n, 1n, 5n, -56n],
          [14n, 2n, 1n, 8n],
          [3n, 5n, -24n, 2n],
          [9n, "rt_b_cons"],
          [0n, 9732n],
          [4n, 0n, 7n],
          [2n, 3n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "R1 violation"
    ],
    [
      "fx-flag-slot-neg-flag-clobbered",
      null,
      xavPolDump(
        "xfn_ffsn3",
        2n,
        [
          [0n, "xfn_ffsn3"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 2n],
          [18n, 3n],
          [20n, 7n],
          [12n, 4n, 64n],
          [142n, 5n, -56n, 7n],
          [2n, 0n, 5n, -56n],
          [13n, 0n, 7n],
          [140n, "e", 0n],
          [141n, 0n],
          [4n, 0n, 1n],
          [28n, 0n, 0n],
          [5n, "e", 9733n],
          [2n, 1n, 5n, -56n],
          [14n, 2n, 1n, 8n],
          [3n, 5n, -24n, 2n],
          [9n, "rt_b_cons"],
          [0n, 9733n],
          [4n, 0n, 7n],
          [2n, 3n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "R1 violation"
    ]
  ];
}

/**
 * Positive controls for `xav-fxret-step-noncall` (`op 56/57/61/27` fixnum preservation) and R2-03 SIMD lane extraction
 * (`movdqu` + unaligned high-lane `mov` + `shl 32; sar 32` clearing `cd.adr` on clean raw SIMD spill slots).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosFxretAdrCases() {
  return [
    [
      "fxret-pos-op56-src-fixnum-and-neg-shl",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_fxrp1_cal",
            0n,
            32n,
            true,
            [[0n, "xfn_fxrp1_cal"], [4n, 7n, 16n], [56n, 0n, 7n], [61n, 0n], [57n, 0n], [21n]]
          ],
          [
            "xfn_fxrp1_drv",
            1n,
            80n,
            true,
            [
              [0n, "xfn_fxrp1_drv"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [12n, 4n, 64n],
              [9n, "xfn_fxrp1_cal"],
              [4n, 11n, 1n],
              [26n, 0n, 11n],
              [1n, 3n, 0n],
              [4n, 7n, 0n],
              [4n, 6n, 0n],
              [9n, "rt_b_cons"],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      )
    ],
    [
      "r203-pos-simd-lane-shl-clears-adr",
      null,
      xavPolDump(
        "xfn_simdl1",
        0n,
        [
          [0n, "xfn_simdl1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 40n],
          [168n, 0n, 0n],
          [98n, 5n, -40n, 0n],
          [2n, 11n, 5n, -28n],
          [34n, 11n, 32n],
          [36n, 11n, 32n],
          [28n, 11n, 11n],
          [34n, 11n, 3n],
          [1n, 0n, 11n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ]
  ];
}

/**
 * Adversarial negative regressions sealing `xav-fxret` soundness bypasses (`jne`/`je` self-fallthrough spoof,
 * inverted `op 56` `mov-rr32` operand) and interprocedural R2-03 address-provenance leaks across `ret` and `call`.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegFxretAdrCases() {
  return [
    [
      "fxret-neg-self-fallthrough-jne-spoof",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_fxrn1_cal",
            0n,
            32n,
            true,
            [[0n, "xfn_fxrn1_cal"], [1n, 0n, 7n], [13n, 0n, 7n], [5n, "ne", 1n], [0n, 1n], [21n]]
          ],
          [
            "xfn_fxrn1_drv",
            1n,
            80n,
            true,
            [
              [0n, "xfn_fxrn1_drv"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [12n, 4n, 64n],
              [4n, 7n, 7n],
              [9n, "xfn_fxrn1_cal"],
              [4n, 11n, 1n],
              [26n, 0n, 11n],
              [1n, 3n, 0n],
              [4n, 7n, 0n],
              [4n, 6n, 0n],
              [9n, "rt_b_cons"],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg"
    ],
    [
      "fxret-neg-self-fallthrough-je-spoof",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_fxrn2_cal",
            0n,
            32n,
            true,
            [[0n, "xfn_fxrn2_cal"], [1n, 0n, 7n], [13n, 0n, 7n], [5n, "e", 1n], [0n, 1n], [21n]]
          ],
          [
            "xfn_fxrn2_drv",
            1n,
            80n,
            true,
            [
              [0n, "xfn_fxrn2_drv"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [12n, 4n, 64n],
              [4n, 7n, 7n],
              [9n, "xfn_fxrn2_cal"],
              [4n, 11n, 1n],
              [26n, 0n, 11n],
              [1n, 3n, 0n],
              [4n, 7n, 0n],
              [4n, 6n, 0n],
              [9n, "rt_b_cons"],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg"
    ],
    [
      "fxret-neg-op56-movrr32-nonfix-src",
      null,
      xavPolFnsDump(
        [
          ["xfn_fxrn3_cal", 0n, 32n, true, [[0n, "xfn_fxrn3_cal"], [4n, 0n, 0n], [56n, 0n, 7n], [21n]]],
          [
            "xfn_fxrn3_drv",
            1n,
            80n,
            true,
            [
              [0n, "xfn_fxrn3_drv"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [12n, 4n, 64n],
              [4n, 7n, 7n],
              [9n, "xfn_fxrn3_cal"],
              [4n, 11n, 1n],
              [26n, 0n, 11n],
              [1n, 3n, 0n],
              [4n, 7n, 0n],
              [4n, 6n, 0n],
              [9n, "rt_b_cons"],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg"
    ],
    [
      "r203-neg-ret-leaks-r12-alloc-ptr",
      null,
      xavPolDump("xfn_adrn1", 0n, [[0n, "xfn_adrn1"], [1n, 0n, 12n], [21n]]),
      "xfn_adrn1@2: address-derived or raw allocation pointer in rax passed to <return>"
    ],
    [
      "r203-neg-ret-leaks-masked-retaddr",
      null,
      xavPolDump(
        "xfn_adrn2",
        0n,
        [
          [0n, "xfn_adrn2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [2n, 0n, 5n, 8n],
          [31n, 0n, -8n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "xfn_adrn2@8: address-derived or raw allocation pointer in rax passed to <return>"
    ],
    [
      "r203-neg-ret-leaks-untag-hdr-ptr",
      null,
      xavPolDump("xfn_adrn3", 0n, [[0n, "xfn_adrn3"], [14n, 0n, 7n, -5n], [21n]]),
      "xfn_adrn3@2: address-derived or raw allocation pointer in rax passed to <return>"
    ],
    [
      "r203-neg-call-passes-r12-to-user-fn",
      null,
      xavPolFnsDump(
        [
          [
            "xfn_adrn4_sink",
            1n,
            80n,
            true,
            [
              [0n, "xfn_adrn4_sink"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [12n, 4n, 64n],
              [1n, 3n, 7n],
              [4n, 7n, 0n],
              [4n, 6n, 0n],
              [9n, "rt_b_cons"],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_adrn4_drv",
            0n,
            80n,
            true,
            [
              [0n, "xfn_adrn4_drv"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [1n, 7n, 12n],
              [9n, "xfn_adrn4_sink"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ),
      "xfn_adrn4_drv@6: address-derived or raw allocation pointer in rdi passed to xfn_adrn4_sink"
    ]
  ];
}

