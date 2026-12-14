// [Alien pure view (js) | 43 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Helper for AIR negative MIR cases carrying explicit 6th-element jump-table target metadata. */
// macro
function xavAmirNegJtbl(name, fnLbl, metaNgc, noguard, jtbls, ...insts) {
  return [sym("cons"), name, [sym("list"), [sym("quote"), sym("xa-air-mir-dump")], "neg", null, null, [sym("list"), [sym("list"), fnLbl, metaNgc, 80n, noguard, [sym("list"), ...insts], jtbls]]]];
}

/**
 * Helper for AIR negative MIR cases assembled from instruction segments (lists of instructions, such as
 * xav-amir-catch-enter-seq), concatenated in order into one function like xav-amir-neg.
 */
// macro
function xavAmirNegSegs(name, fnLbl, metaNgc, noguard, ...segs) {
  return [sym("cons"), name, [sym("list"), [sym("quote"), sym("xa-air-mir-dump")], "neg", null, null, [sym("list"), [sym("list"), fnLbl, metaNgc, 80n, noguard, [sym("xav-amir-cat-segs"), [sym("list"), ...segs], null]]]]];
}

/** Concatenate the instruction lists `segs` in order (onto the reversed prefix `acc`). */
/** @param {readonly unknown[]} segs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavAmirCatSegs(segs, acc) {
  if ((segs === null)) {
    return reverse(acc);
  } else {
    return xavAmirCatSegs(tail(segs), xavRevAppend(head(segs), acc));
  }
}

/**
 * The compiled h.catch.enter sequence through rax/rcx/rdx: test gs:[208], take `ctop + 32` on a non-empty chain
 * (depth-checked against gs:[0] + 63392) or gs:[0] + 8704 on an empty one, fill the record with the handler local
 * label `h` and install it; `l1` and `l2` name its two internal local labels.
 */
/** @returns {readonly unknown[]} */
function xavAmirCatchEnterSeq(h, l1, l2) {
  return [
    [70n, 1n, 208n],
    [10n, 1n, 0n],
    [5n, "e", l1],
    [14n, 2n, 1n, 32n],
    [70n, 0n, 0n],
    [11n, 0n, 63392n],
    [22n, 2n, 0n],
    [5n, "ae", "rt_err_catch_depth"],
    [7n, l2],
    [0n, l1],
    [70n, 2n, 0n],
    [11n, 2n, 8704n],
    [0n, l2],
    [3n, 2n, 0n, 1n],
    [3n, 2n, 8n, 5n],
    [3n, 2n, 16n, 4n],
    [15n, 0n, h],
    [3n, 2n, 24n, 0n],
    [71n, 208n, 2n]
  ];
}

/** The compiled h.catch.exit sequence: gs:[208] := the innermost record's prev link. */
/** @returns {readonly unknown[]} */
function xavAmirCatchExitSeq() {
  return [[70n, 11n, 208n], [2n, 11n, 11n, 0n], [71n, 208n, 11n]];
}

/** The compiled multi-value h.catch-ret unwind tail delivering `k` values (xav-amir-catch-ret-tail-p). */
/** @returns {readonly unknown[]} */
function xavAmirCatchRetTailSeq(k) {
  return [
    [4n, 11n, k],
    [71n, 216n, 11n],
    [2n, 10n, 9n, 16n],
    [71n, 224n, 10n],
    [2n, 10n, 9n, 0n],
    [71n, 208n, 10n],
    [2n, 5n, 9n, 8n],
    [2n, 4n, 9n, 16n],
    [2n, 11n, 9n, 24n],
    [1n, 0n, 7n],
    [60n, 11n]
  ];
}

/** The compiled multi-value h.catch-ret arena-unwind block (xav-amir-catch-arena-unwind-p). */
/** @returns {readonly unknown[]} */
function xavAmirCatchArenaSeq() {
  return [
    [18n, 7n],
    [18n, 2n],
    [18n, 1n],
    [18n, 8n],
    [18n, 9n],
    [1n, 10n, 4n],
    [31n, 4n, -16n],
    [18n, 10n],
    [12n, 4n, 8n],
    [2n, 7n, 9n, 8n],
    [1n, 6n, 9n],
    [9n, "rt_arena_unwind_to"],
    [11n, 4n, 8n],
    [19n, 10n],
    [1n, 4n, 10n],
    [19n, 9n],
    [19n, 8n],
    [19n, 1n],
    [19n, 2n],
    [19n, 7n]
  ];
}

/** Negative suite group 01, suite entries 1-13 (section A: AIR-H/AIR-L CFG, SSA dominance and Rule P1 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup01() {
  return [
    cons(
      "air-neg-missing-term",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("v0"), sym("i64")], [sym("l.val.bits"), sym("x")]]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-mid-block-term",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("ret"), sym("x")],
            [sym("="), [sym("v0"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-bad-jump-target",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("jump"), sym("nonexistent_blk")]]
        ]
      ]
    ),
    cons(
      "air-neg-bad-br-target",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), [sym("i"), 1n], [sym("i"), 1n]]],
            [sym("br"), sym("c"), sym("ok_blk"), sym("missing_else")]
          ],
          [sym("block"), sym("ok_blk"), null, [sym("ret"), sym("x")]]
        ]
      ]
    ),
    cons(
      "air-neg-bad-block-arity",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("jump"), sym("join"), sym("x"), sym("x")]
          ],
          [sym("block"), sym("join"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
        ]
      ]
    ),
    cons(
      "air-neg-dup-ssa-def",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("v0"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [sym("="), [sym("v0"), sym("i64")], [sym("l.add"), sym("v0"), [sym("i"), 1n]]],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-undef-ssa-use",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("v0"), sym("i64")], [sym("l.add"), sym("ghost_var"), [sym("i"), 1n]]],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-non-dom-use",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), [sym("i"), 1n], [sym("i"), 1n]]],
            [sym("br"), sym("c"), sym("left"), sym("right")]
          ],
          [
            sym("block"),
            sym("left"),
            null,
            [sym("="), [sym("lv"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [sym("jump"), sym("merge")]
          ],
          [sym("block"), sym("right"), null, [sym("jump"), sym("merge")]],
          [
            sym("block"),
            sym("merge"),
            null,
            [sym("="), [sym("bad"), sym("i64")], [sym("l.add"), sym("lv"), [sym("i"), 1n]]],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-p1-ptr-across-safepoint",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-p1-untagged-alloc",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.alloc"), [sym("i"), 24n], [sym("i"), 0n]]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-p1-ptr-passed-to-call",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_b_print")], sym("p")]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-p1-ptr-tailcall",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("tailcall.rt"), [sym("sym"), sym("rt_b_print")], sym("p")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-p1-lying-callee-attrs",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("g"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("c"), sym("val")], [sym("h.cons"), sym("x"), sym("x")]],
            [sym("ret"), sym("c")]
          ]
        ],
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("="), [sym("r"), sym("val")], [sym("call"), [sym("sym"), sym("g")], sym("x")]],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    )
  ];
}

/** Negative suite group 02, suite entries 14-34 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup02() {
  return [
    xavAmirNeg("air-mir-neg-fallthrough-eof", "xfn_aneg12", 0n, true, [0n, "xfn_aneg12"], [4n, 0n, 8n]),
    xavAmirNeg(
      "air-mir-neg-bad-jmp-target",
      "xfn_aneg13",
      0n,
      true,
      [0n, "xfn_aneg13"],
      [7n, 9999n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-missing-guard",
      "xfn_aneg14",
      0n,
      null,
      [0n, "xfn_aneg14"],
      [4n, 0n, 8n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-stack-merge",
      "xfn_aneg15",
      0n,
      true,
      [0n, "xfn_aneg15"],
      [10n, 7n, 0n],
      [5n, "e", 1n],
      [18n, 0n],
      [0n, 1n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r1-raw-gc-slot",
      "xfn_aneg16",
      2n,
      true,
      [0n, "xfn_aneg16"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [92n, 0n, 7n],
      [93n, 0n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r1-raw-root-reg",
      "xfn_aneg17",
      1n,
      true,
      [0n, "xfn_aneg17"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [18n, 3n],
      [12n, 4n, 64n],
      [140n, "e", 3n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r2-float-in-gc",
      "xfn_aneg18",
      2n,
      true,
      [0n, "xfn_aneg18"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [92n, 0n, 7n],
      [96n, 5n, -24n, 0n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r3-dirty-rbx",
      "xfn_aneg19",
      1n,
      true,
      [0n, "xfn_aneg19"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [18n, 3n],
      [12n, 4n, 64n],
      [4n, 3n, 16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r3-write-retaddr",
      "xfn_aneg20",
      1n,
      true,
      [0n, "xfn_aneg20"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [18n, 3n],
      [12n, 4n, 64n],
      [4n, 0n, 0n],
      [3n, 5n, 8n, 0n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r4-unframed-gc",
      "xfn_aneg21",
      0n,
      true,
      [0n, "xfn_aneg21"],
      [12n, 4n, 8n],
      [9n, "rt_b_cons"],
      [11n, 4n, 8n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r4-nslots-oob",
      "xfn_aneg22",
      40n,
      true,
      [0n, "xfn_aneg22"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 40n],
      [18n, 3n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-launder-shr8-sub8",
      "xfn_aneg23",
      2n,
      true,
      [0n, "xfn_aneg23"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 0n, 7n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-launder-nil-imul",
      "xfn_aneg24",
      2n,
      true,
      [0n, "xfn_aneg24"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 7n],
      [4n, 11n, 2n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-launder-or-fx-nil",
      "xfn_aneg24b",
      2n,
      true,
      [0n, "xfn_aneg24b"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 8n],
      [4n, 1n, 7n],
      [25n, 0n, 1n],
      [4n, 11n, 1n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-launder-lea-fx-disp",
      "xfn_aneg24c",
      2n,
      true,
      [0n, "xfn_aneg24c"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 8n],
      [14n, 0n, 0n, 3n],
      [4n, 11n, 1n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNegJtbl("air-mir-neg-jtbl-clobber-spoof", "xfn_aneg25", 1n, true, [["xjtbl_0", "xjta_0"]], [0n, "xfn_aneg25"], [18n, 5n], [1n, 5n, 4n], [20n, 1n], [18n, 3n], [12n, 4n, 64n], [4n, 0n, 0n], [15n, 11n, "xjtbl_0"], [44n, 11n, 11n, 0n], [4n, 11n, 12345n], [60n, 11n], [0n, "xjta_0"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg(
      "air-mir-neg-fx-guard-self-fallthrough",
      "xfn_aneg26",
      2n,
      true,
      [0n, "xfn_aneg26"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 7n],
      [1n, 11n, 0n],
      [31n, 11n, 7n],
      [28n, 11n, 11n],
      [5n, "ne", 1n],
      [0n, 1n],
      [4n, 11n, 2n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r1-atomic-gc-slot",
      "xfn_aneg27",
      2n,
      true,
      [0n, "xfn_aneg27"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 1n],
      [72n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-hdr-mask-rbp-launder",
      "xfn_aneg28",
      2n,
      true,
      [0n, "xfn_aneg28"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 0n, 5n, -1n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-nongc-call-clobbers-r12b",
      "xfn_aneg29",
      2n,
      true,
      [0n, "xfn_aneg29"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [14n, 10n, 12n, 16n],
      [9n, "rt_b_equal"],
      [1n, 12n, 10n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-nongc-call-clobbers-amask",
      "xfn_aneg30",
      2n,
      true,
      [0n, "xfn_aneg30"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 10n, 12n],
      [9n, "rt_b_equal"],
      [11n, 10n, 1n],
      [3n, 5n, -24n, 10n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/** Negative suite group 03, suite entries 35-53 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup03() {
  return [
    xavAmirNeg(
      "air-mir-neg-call-clobbered-rcx-gc-slot",
      "xfn_aneg31",
      2n,
      true,
      [0n, "xfn_aneg31"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [9n, "rt_b_cons"],
      [3n, 5n, -24n, 1n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-lea-neg-r12-rewind",
      "xfn_aneg32",
      2n,
      true,
      [0n, "xfn_aneg32"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [14n, 10n, 12n, -4096n],
      [14n, 12n, 10n, 8n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r5-8-add-rsp-smash",
      "xfn_aneg33",
      2n,
      true,
      [0n, "xfn_aneg33"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [11n, 4n, 88n],
      [20n, 999999n],
      [12n, 4n, 80n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r5-9-corrupt-gc-ptr",
      "xfn_aneg34",
      2n,
      true,
      [0n, "xfn_aneg34"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 0n],
      [11n, 0n, 1n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r5-9-codeptr-gc",
      "xfn_aneg35",
      2n,
      true,
      [0n, "xfn_aneg35"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [15n, 0n, "xfn_aneg35"],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-rev-h1-epilogue-add-rsp-rbp",
      "xfn_aneg36",
      1n,
      true,
      [0n, "xfn_aneg36"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [18n, 3n],
      [12n, 4n, 64n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [11n, 4n, 8n],
      [18n, 0n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-rev-h1-preframe-pop-rbp",
      "xfn_aneg37",
      0n,
      true,
      [0n, "xfn_aneg37"],
      [18n, 5n],
      [19n, 0n],
      [18n, 0n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-rev-h3-and-ri-tag-forge",
      "xfn_aneg38",
      2n,
      true,
      [0n, "xfn_aneg38"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 7n],
      [31n, 0n, 1n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-rev-h3-not-r-tag-forge",
      "xfn_aneg39",
      2n,
      true,
      [0n, "xfn_aneg39"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 8n],
      [62n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-rev-h3-neg-nil-tag-forge",
      "xfn_aneg40",
      2n,
      true,
      [0n, "xfn_aneg40"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 7n],
      [61n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-rev-h3-lea-sib-nil-forge",
      "xfn_aneg41",
      2n,
      true,
      [0n, "xfn_aneg41"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 7n],
      [148n, 0n, 0n, 0n, 0n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-rev-m2-xstr-code-lbl",
      "xfn_aneg42",
      2n,
      true,
      [0n, "xfn_aneg42"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [0n, "xstr_mir_code"],
      [15n, 0n, "xstr_mir_code"],
      [11n, 0n, 2n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-count-covers-uninit",
      "xfn_aneg43",
      4n,
      true,
      [0n, "xfn_aneg43"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [142n, 5n, -8n, 4n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-count-covers-stale",
      "xfn_aneg44",
      4n,
      true,
      [0n, "xfn_aneg44"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [4n, 0n, 8n],
      [3n, 5n, -40n, 0n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [142n, 5n, -8n, 4n],
      [9n, "rt_b_cons"],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-count-below-roots",
      "xfn_aneg45",
      4n,
      true,
      [0n, "xfn_aneg45"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [142n, 5n, -8n, 2n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-live-slot-uncounted",
      "xfn_aneg46",
      4n,
      true,
      [0n, "xfn_aneg46"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [3n, 5n, -40n, 0n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [2n, 0n, 5n, -40n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-read-never-written",
      "xfn_aneg47",
      4n,
      true,
      [0n, "xfn_aneg47"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [2n, 0n, 5n, -40n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-merge-raw-in-scanned-slot",
      "xfn_aneg48",
      4n,
      true,
      [0n, "xfn_aneg48"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [142n, 5n, -40n, 7n],
      [10n, 7n, 0n],
      [5n, "e", 1n],
      [142n, 5n, -8n, 4n],
      [0n, 1n],
      [4n, 0n, 1n],
      [3n, 5n, -40n, 0n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-staged-outside-window",
      "xfn_aneg49",
      4n,
      true,
      [0n, "xfn_aneg49"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [142n, 5n, -40n, 7n],
      [14n, 6n, 5n, -40n],
      [4n, 7n, 1n],
      [9n, "rt_b_list"],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/** Negative suite group 04, suite entries 54-68 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup04() {
  return [
    xavAmirNeg(
      "air-mir-neg-gcd-count-above-limit",
      "xfn_aneg50",
      60n,
      true,
      [0n, "xfn_aneg50"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 512n],
      [142n, 5n, -8n, 55n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-stale-movss-launder",
      "xfn_aneg51",
      4n,
      true,
      [0n, "xfn_aneg51"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [3n, 5n, -40n, 0n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [92n, 0n, 0n],
      [115n, 5n, -40n, 0n],
      [2n, 0n, 5n, -40n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-unaligned-movsd-stale",
      "xfn_aneg52",
      5n,
      true,
      [0n, "xfn_aneg52"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [3n, 5n, -48n, 0n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [92n, 0n, 0n],
      [96n, 5n, -44n, 0n],
      [2n, 0n, 5n, -48n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-partial-gpr-below-window",
      "xfn_aneg53",
      5n,
      true,
      [0n, "xfn_aneg53"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [4n, 0n, 8n],
      [3n, 5n, -40n, 0n],
      [3n, 5n, -48n, 0n],
      [142n, 5n, -8n, 4n],
      [4n, 1n, 12345n],
      [136n, 5n, -48n, 1n],
      [142n, 5n, -8n, 5n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [4n, 0n, 7n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    cons(
      "air-neg-catch-nonhandler",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("h.catch.enter"), [sym("blk"), sym("hnd")]],
            [sym("h.catch.exit")],
            [sym("ret"), sym("x")]
          ],
          [sym("block"), sym("hnd"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
        ]
      ]
    ),
    cons(
      "air-neg-catch-ptr-param",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("h.catch.enter"), [sym("blk"), sym("hnd")]],
            [sym("h.catch.exit")],
            [sym("ret"), sym("x")]
          ],
          [
            sym("block"),
            sym("hnd"),
            [[sym("p"), sym("ptr")]],
            [sym("attrs"), sym("handler")],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    xavAmirNeg(
      "air-mir-neg-untag-rbp-launder",
      "xfn_aneg55",
      2n,
      true,
      [0n, "xfn_aneg55"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [14n, 11n, 5n, -1n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-untag-raw-launder",
      "xfn_aneg56",
      2n,
      true,
      [0n, "xfn_aneg56"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 11n, 12345n],
      [11n, 11n, -5n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-untag-fx-launder",
      "xfn_aneg57",
      2n,
      true,
      [0n, "xfn_aneg57"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 11n, 16n],
      [11n, 11n, -5n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-untag-rbp-copy",
      "xfn_aneg58",
      2n,
      true,
      [0n, "xfn_aneg58"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 11n, 5n],
      [14n, 11n, 11n, -1n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-untag-r13-copy",
      "xfn_aneg59",
      2n,
      true,
      [0n, "xfn_aneg59"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 11n, 13n],
      [11n, 11n, -5n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-n22-rbp-write-fallthrough",
      "xfn_aneg60",
      3n,
      true,
      [0n, "xfn_aneg60"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [70n, 9n, 208n],
      [10n, 9n, 0n],
      [5n, "e", "rt_unwind_return"],
      [2n, 5n, 9n, 8n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-n22-rbp-write-no-catch-prov",
      "xfn_aneg61",
      3n,
      true,
      [0n, "xfn_aneg61"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [4n, 9n, 0n],
      [4n, 11n, 2n],
      [71n, 216n, 11n],
      [2n, 10n, 9n, 16n],
      [71n, 224n, 10n],
      [2n, 10n, 9n, 0n],
      [71n, 208n, 10n],
      [2n, 5n, 9n, 8n],
      [2n, 4n, 9n, 16n],
      [2n, 11n, 9n, 24n],
      [1n, 0n, 7n],
      [60n, 11n]
    ),
    xavAmirNeg(
      "air-mir-neg-n22-rbp-write-r9-clobbered",
      "xfn_aneg62",
      3n,
      true,
      [0n, "xfn_aneg62"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [70n, 9n, 208n],
      [10n, 9n, 0n],
      [5n, "e", "rt_unwind_return"],
      [4n, 9n, 123n],
      [4n, 11n, 2n],
      [71n, 216n, 11n],
      [2n, 10n, 9n, 16n],
      [71n, 224n, 10n],
      [2n, 10n, 9n, 0n],
      [71n, 208n, 10n],
      [2n, 5n, 9n, 8n],
      [2n, 4n, 9n, 16n],
      [2n, 11n, 9n, 24n],
      [1n, 0n, 7n],
      [60n, 11n]
    ),
    xavAmirNeg(
      "air-mir-neg-n22-rbp-write-bad-merge",
      "xfn_aneg63",
      3n,
      true,
      [0n, "xfn_aneg63"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [10n, 7n, 0n],
      [5n, "e", ".Ln22_bad"],
      [70n, 9n, 208n],
      [10n, 9n, 0n],
      [5n, "e", "rt_unwind_return"],
      [7n, ".Ln22_join"],
      [0n, ".Ln22_bad"],
      [4n, 9n, 0n],
      [0n, ".Ln22_join"],
      [4n, 11n, 2n],
      [71n, 216n, 11n],
      [2n, 10n, 9n, 16n],
      [71n, 224n, 10n],
      [2n, 10n, 9n, 0n],
      [71n, 208n, 10n],
      [2n, 5n, 9n, 8n],
      [2n, 4n, 9n, 16n],
      [2n, 11n, 9n, 24n],
      [1n, 0n, 7n],
      [60n, 11n]
    )
  ];
}

/** Negative suite group 05, suite entries 69-80 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup05() {
  return [
    xavAmirNeg(
      "air-mir-neg-n22-tail-missing-jmp",
      "xfn_aneg64",
      3n,
      true,
      [0n, "xfn_aneg64"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [70n, 9n, 208n],
      [10n, 9n, 0n],
      [5n, "e", "rt_unwind_return"],
      [4n, 11n, 2n],
      [71n, 216n, 11n],
      [2n, 10n, 9n, 16n],
      [71n, 224n, 10n],
      [2n, 10n, 9n, 0n],
      [71n, 208n, 10n],
      [2n, 5n, 9n, 8n],
      [2n, 4n, 9n, 16n],
      [2n, 11n, 9n, 24n],
      [1n, 0n, 7n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-n22-arena-and-rsp-no-prov",
      "xfn_aneg65",
      3n,
      true,
      [0n, "xfn_aneg65"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [4n, 9n, 0n],
      [18n, 7n],
      [18n, 2n],
      [18n, 1n],
      [18n, 8n],
      [18n, 9n],
      [1n, 10n, 4n],
      [31n, 4n, -16n],
      [18n, 10n],
      [12n, 4n, 8n],
      [2n, 7n, 9n, 8n],
      [1n, 6n, 9n],
      [9n, "rt_arena_unwind_to"],
      [11n, 4n, 8n],
      [19n, 10n],
      [1n, 4n, 10n],
      [19n, 9n],
      [19n, 8n],
      [19n, 1n],
      [19n, 2n],
      [19n, 7n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-n22-arena-wrong-callee",
      "xfn_aneg66",
      3n,
      true,
      [0n, "xfn_aneg66"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [70n, 9n, 208n],
      [10n, 9n, 0n],
      [5n, "e", "rt_unwind_return"],
      [18n, 7n],
      [18n, 2n],
      [18n, 1n],
      [18n, 8n],
      [18n, 9n],
      [1n, 10n, 4n],
      [31n, 4n, -16n],
      [18n, 10n],
      [12n, 4n, 8n],
      [2n, 7n, 9n, 8n],
      [1n, 6n, 9n],
      [9n, "rt_b_cons"],
      [11n, 4n, 8n],
      [19n, 10n],
      [1n, 4n, 10n],
      [19n, 9n],
      [19n, 8n],
      [19n, 1n],
      [19n, 2n],
      [19n, 7n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-n22-mv-recv-unguarded-rdx",
      "xfn_aneg67",
      3n,
      true,
      [0n, "xfn_aneg67"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [70n, 1n, 208n],
      [10n, 1n, 0n],
      [5n, "e", ".Lc58"],
      [14n, 2n, 1n, 32n],
      [70n, 0n, 0n],
      [11n, 0n, 63392n],
      [22n, 2n, 0n],
      [5n, "ae", "rt_err_catch_depth"],
      [7n, ".Ld58"],
      [0n, ".Lc58"],
      [70n, 2n, 0n],
      [11n, 2n, 8704n],
      [0n, ".Ld58"],
      [3n, 2n, 0n, 1n],
      [3n, 2n, 8n, 5n],
      [3n, 2n, 16n, 4n],
      [15n, 0n, ".Lh58"],
      [3n, 2n, 24n, 0n],
      [71n, 208n, 2n],
      [9n, "rt_b_cons"],
      [70n, 11n, 208n],
      [2n, 11n, 11n, 0n],
      [71n, 208n, 11n],
      [7n, ".Lend58"],
      [0n, ".Lh58"],
      [1n, 3n, 2n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [0n, ".Lend58"],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-n22-mv-cmov-raw-launder",
      "xfn_aneg68",
      3n,
      true,
      [0n, "xfn_aneg68"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [70n, 1n, 208n],
      [10n, 1n, 0n],
      [5n, "e", ".Lc59"],
      [14n, 2n, 1n, 32n],
      [70n, 0n, 0n],
      [11n, 0n, 63392n],
      [22n, 2n, 0n],
      [5n, "ae", "rt_err_catch_depth"],
      [7n, ".Ld59"],
      [0n, ".Lc59"],
      [70n, 2n, 0n],
      [11n, 2n, 8704n],
      [0n, ".Ld59"],
      [3n, 2n, 0n, 1n],
      [3n, 2n, 8n, 5n],
      [3n, 2n, 16n, 4n],
      [15n, 0n, ".Lh59"],
      [3n, 2n, 24n, 0n],
      [71n, 208n, 2n],
      [9n, "rt_b_cons"],
      [70n, 11n, 208n],
      [2n, 11n, 11n, 0n],
      [71n, 208n, 11n],
      [7n, ".Lend59"],
      [0n, ".Lh59"],
      [70n, 11n, 224n],
      [22n, 11n, 4n],
      [5n, "ne", ".Lend59"],
      [70n, 11n, 216n],
      [4n, 2n, 1n],
      [4n, 0n, 7n],
      [10n, 11n, 1n],
      [76n, "le", 2n, 0n],
      [1n, 3n, 2n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [0n, ".Lend59"],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNegJtbl("air-mir-neg-jtbl-own-arm-raw", "xfn_aneg69", 2n, true, [["xjtbl_3", "xjtd_1", "xjta_2"], ["xjtbl_6", "xjtd_4", "xjta_5"]], [0n, "xfn_aneg69"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 0n, 0n], [15n, 11n, "xjtbl_3"], [44n, 11n, 11n, 0n], [60n, 11n], [0n, "xjtd_1"], [7n, ".Lj69"], [0n, "xjta_2"], [7n, ".Lj69"], [0n, ".Lj69"], [4n, 0n, 13n], [4n, 1n, 0n], [15n, 11n, "xjtbl_6"], [44n, 11n, 11n, 1n], [60n, 11n], [0n, "xjtd_4"], [7n, ".Le69"], [0n, "xjta_5"], [3n, 5n, -24n, 0n], [9n, "rt_b_cons"], [7n, ".Le69"], [0n, ".Le69"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNegJtbl("air-mir-neg-jtbl-alias-raw", "xfn_aneg70", 2n, true, [["xjtbl_4", "xjtd_2", "xjta_3", "xjta_b_1"]], [0n, "xfn_aneg70"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 0n, 0n], [15n, 11n, "xjtbl_4"], [44n, 11n, 11n, 0n], [4n, 0n, 13n], [60n, 11n], [0n, "xjtd_2"], [7n, ".Le70"], [0n, "xjta_3"], [7n, ".Le70"], [0n, "xjta_b_1"], [3n, 5n, -24n, 0n], [9n, "rt_b_cons"], [7n, ".Le70"], [0n, ".Le70"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    cons(
      "air-mir-neg-cond-tail-framed",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          ["xfn_actgt71", 0n, 80n, true, [[0n, "xfn_actgt71"], [4n, 0n, 8n], [21n]]],
          [
            "xfn_aneg71",
            3n,
            80n,
            true,
            [
              [0n, "xfn_aneg71"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 3n],
              [18n, 3n],
              [18n, 14n],
              [18n, 15n],
              [13n, 7n, 7n],
              [5n, "e", "xfn_actgt71"],
              [2n, 15n, 5n, -32n],
              [2n, 14n, 5n, -24n],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ]
    ),
    cons(
      "air-mir-neg-cond-tail-rbp-saved",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          ["xfn_actgt72", 0n, 80n, true, [[0n, "xfn_actgt72"], [4n, 0n, 8n], [21n]]],
          [
            "xfn_aneg72",
            0n,
            80n,
            true,
            [
              [0n, "xfn_aneg72"],
              [18n, 5n],
              [13n, 7n, 7n],
              [5n, "e", "xfn_actgt72"],
              [19n, 5n],
              [4n, 0n, 8n],
              [21n]
            ]
          ]
        ]
      ]
    ),
    cons(
      "air-mir-neg-cond-tail-dirty-rbx",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          ["xfn_actgt73", 0n, 80n, true, [[0n, "xfn_actgt73"], [4n, 0n, 8n], [21n]]],
          [
            "xfn_aneg73",
            1n,
            80n,
            true,
            [
              [0n, "xfn_aneg73"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [12n, 4n, 64n],
              [4n, 3n, 16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [13n, 7n, 7n],
              [5n, "e", "xfn_actgt73"],
              [4n, 0n, 8n],
              [21n]
            ]
          ]
        ]
      ]
    ),
    xavAmirNeg(
      "air-mir-neg-cond-tail-not-entry",
      "xfn_aneg74",
      0n,
      true,
      [0n, "xfn_aneg74"],
      [13n, 7n, 7n],
      [5n, "e", "xfn_nowhere74"],
      [4n, 0n, 8n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-funcall-mv-unclamped-rdx",
      "xfn_aneg75",
      4n,
      true,
      [0n, "xfn_aneg75"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 4n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [20n, 7n],
      [4n, 7n, 1n],
      [14n, 6n, 5n, -40n],
      [9n, "rt_b_funcall"],
      [3n, 5n, -40n, 2n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/** Negative suite group 06, suite entries 81-97 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup06() {
  return [
    xavAmirNeg(
      "air-mir-neg-r203-rbp0-launder",
      "xfn_aneg76",
      2n,
      true,
      [0n, "xfn_aneg76"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 11n, 5n, 0n],
      [14n, 11n, 11n, -1n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-tls16-launder",
      "xfn_aneg77",
      2n,
      true,
      [0n, "xfn_aneg77"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [70n, 11n, 16n],
      [14n, 11n, 11n, -1n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-uninit-launder",
      "xfn_aneg78",
      2n,
      true,
      [0n, "xfn_aneg78"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 11n, 5n, -40n],
      [14n, 11n, 11n, -1n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-hdr-word-launder",
      "xfn_aneg79",
      2n,
      true,
      [0n, "xfn_aneg79"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 0n, 7n, -5n],
      [14n, 11n, 0n, -1n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-retaddr-gc-slot",
      "xfn_aneg80",
      2n,
      true,
      [0n, "xfn_aneg80"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 0n, 5n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-sib-frame-retaddr",
      "xfn_aneg81",
      2n,
      true,
      [0n, "xfn_aneg81"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 1n],
      [44n, 0n, 5n, 1n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-hdr-gc-slot",
      "xfn_aneg82",
      2n,
      true,
      [0n, "xfn_aneg82"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 0n, 7n, -5n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-pop-uninit",
      "xfn_aneg83",
      2n,
      true,
      [0n, "xfn_aneg83"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [19n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-shape-bigint-opcode",
      "xfn_aneg84",
      0n,
      true,
      [0n, "xfn_aneg84"],
      [99999999999999999999999999999999n, 1n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-shape-bigint-meta-ngc",
      "xfn_aneg85",
      99999999999999999999999999999999n,
      true,
      [0n, "xfn_aneg85"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 7n, 8n],
      [4n, 6n, 7n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-jtbl-nometa-unnumbered-arm",
      "xfn_aneg86",
      2n,
      true,
      [0n, "xfn_aneg86"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 13n],
      [15n, 11n, "xjtbl_3"],
      [44n, 11n, 11n, 0n],
      [60n, 11n],
      [0n, "xjta_2"],
      [7n, ".Le86"],
      [0n, "xjta_5"],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [7n, ".Le86"],
      [0n, ".Le86"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-jtbl-nometa-cross-table",
      "xfn_aneg87",
      2n,
      true,
      [0n, "xfn_aneg87"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 13n],
      [15n, 11n, "xjtbl_3"],
      [44n, 11n, 11n, 0n],
      [60n, 11n],
      [0n, "xjta_2"],
      [7n, ".Lj87"],
      [0n, ".Lj87"],
      [4n, 0n, 8n],
      [15n, 11n, "xjtbl_6"],
      [44n, 11n, 11n, 0n],
      [60n, 11n],
      [0n, "xjta_5"],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [7n, ".Le87"],
      [0n, ".Le87"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNegJtbl("air-mir-neg-jtbl-meta-unaccounted-arm", "xfn_aneg88", 2n, true, [["xjtbl_3", "xjta_2"]], [0n, "xfn_aneg88"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 0n, 13n], [15n, 11n, "xjtbl_3"], [44n, 11n, 11n, 0n], [60n, 11n], [0n, "xjta_2"], [7n, ".Le88"], [0n, "xjta_5"], [3n, 5n, -24n, 0n], [9n, "rt_b_cons"], [7n, ".Le88"], [0n, ".Le88"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNegJtbl("air-mir-neg-jtbl-meta-missing-table", "xfn_aneg89", 2n, true, null, [0n, "xfn_aneg89"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 0n, 8n], [15n, 11n, "xjtbl_3"], [44n, 11n, 11n, 0n], [60n, 11n], [0n, "xjta_2"], [7n, ".Le89"], [0n, ".Le89"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNegJtbl("air-mir-neg-jtbl-meta-unreached-table", "xfn_aneg90", 2n, true, [["xjtbl_3", "xjta_2"], ["xjtbl_99", "xjta_5"]], [0n, "xfn_aneg90"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 0n, 13n], [15n, 11n, "xjtbl_3"], [44n, 11n, 11n, 0n], [60n, 11n], [0n, "xjta_2"], [7n, ".Le90"], [0n, "xjta_5"], [3n, 5n, -24n, 0n], [9n, "rt_b_cons"], [7n, ".Le90"], [0n, ".Le90"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNegJtbl("air-mir-neg-jtbl-meta-unknown-target", "xfn_aneg91", 2n, true, [["xjtbl_3", "xjta_2", "xjta_999"]], [0n, "xfn_aneg91"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 0n, 8n], [15n, 11n, "xjtbl_3"], [44n, 11n, 11n, 0n], [60n, 11n], [0n, "xjta_2"], [7n, ".Le91"], [0n, ".Le91"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg(
      "air-mir-neg-imul-mov-imm-param",
      "xfn_aneg92",
      2n,
      true,
      [0n, "xfn_aneg92"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 3n],
      [37n, 7n, 1n],
      [3n, 5n, -24n, 7n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/** Negative suite group 07, suite entries 98-116 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup07() {
  return [
    xavAmirNeg(
      "air-mir-neg-imul-mov-imm-any",
      "xfn_aneg93b",
      2n,
      true,
      [0n, "xfn_aneg93b"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 7n, 6n, 0n],
      [4n, 1n, 3n],
      [37n, 7n, 1n],
      [3n, 5n, -24n, 7n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-imul-mov-imm-bigint-odd",
      "xfn_aneg93",
      2n,
      true,
      [0n, "xfn_aneg93"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 4611686018427387905n],
      [37n, 7n, 1n],
      [3n, 5n, -24n, 7n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-tc-unaligned-233",
      "xfn_aneg94",
      2n,
      true,
      [0n, "xfn_aneg94"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [70n, 0n, 233n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-tc-unaligned-260-launder",
      "xfn_aneg95",
      2n,
      true,
      [0n, "xfn_aneg95"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [70n, 11n, 260n],
      [14n, 11n, 11n, -1n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-unframed-rsp-overlap-launder",
      "xfn_aneg96",
      2n,
      true,
      [0n, "xfn_aneg96"],
      [18n, 0n],
      [2n, 11n, 4n, 1n],
      [14n, 11n, 11n, -1n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [19n, 1n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-unframed-rsp-overlap-direct",
      "xfn_aneg97",
      2n,
      true,
      [0n, "xfn_aneg97"],
      [18n, 0n],
      [2n, 0n, 4n, 1n],
      [19n, 1n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-copy-retaddr",
      "xfn_aneg98",
      2n,
      true,
      [0n, "xfn_aneg98"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [2n, 0n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-lea-retaddr",
      "xfn_aneg99",
      2n,
      true,
      [0n, "xfn_aneg99"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [14n, 0n, 5n, 8n],
      [2n, 0n, 0n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-add-retaddr",
      "xfn_aneg100",
      2n,
      true,
      [0n, "xfn_aneg100"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [11n, 0n, 8n],
      [2n, 0n, 0n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-sub-retaddr",
      "xfn_aneg101",
      2n,
      true,
      [0n, "xfn_aneg101"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [12n, 0n, -8n],
      [2n, 0n, 0n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-unframed-rsp-copy",
      "xfn_aneg102",
      2n,
      true,
      [0n, "xfn_aneg102"],
      [1n, 0n, 4n],
      [2n, 0n, 0n, 0n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-copy-launder",
      "xfn_aneg103",
      2n,
      true,
      [0n, "xfn_aneg103"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 11n, 5n],
      [2n, 11n, 11n, 8n],
      [14n, 11n, 11n, -1n],
      [2n, 0n, 11n, 0n],
      [35n, 0n, 8n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rsp-copy-across-frame",
      "xfn_aneg104",
      2n,
      true,
      [0n, "xfn_aneg104"],
      [1n, 0n, 4n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 0n, 0n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-chain-saved-rbp",
      "xfn_aneg105",
      2n,
      true,
      [0n, "xfn_aneg105"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [1n, 1n, 0n],
      [2n, 0n, 1n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-cmov-copy",
      "xfn_aneg106",
      2n,
      true,
      [0n, "xfn_aneg106"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [13n, 7n, 7n],
      [76n, "e", 0n, 5n],
      [2n, 0n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-add-rr",
      "xfn_aneg107",
      2n,
      true,
      [0n, "xfn_aneg107"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [23n, 0n, 7n],
      [2n, 0n, 0n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-and-raw",
      "xfn_aneg108",
      2n,
      true,
      [0n, "xfn_aneg108"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [31n, 0n, -8n],
      [2n, 0n, 0n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-rbp-lea-sib",
      "xfn_aneg109",
      2n,
      true,
      [0n, "xfn_aneg109"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [148n, 0n, 5n, 7n, 3n, 0n],
      [2n, 0n, 0n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r203-unframed-rsp-unaligned",
      "xfn_aneg110",
      2n,
      true,
      [0n, "xfn_aneg110"],
      [18n, 0n],
      [18n, 0n],
      [2n, 0n, 4n, 1n],
      [19n, 1n],
      [19n, 1n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/** Negative suite group 08, suite entries 117-134 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup08() {
  return [
    xavAmirNeg(
      "air-mir-neg-deep-movsd-reload",
      "xfn_aneg112",
      2n,
      true,
      [0n, "xfn_aneg112"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 512n],
      [4n, 0n, 8n],
      [3n, 5n, -424n, 0n],
      [92n, 0n, 0n],
      [96n, 5n, -424n, 0n],
      [2n, 0n, 5n, -424n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-deep-partial-reload",
      "xfn_aneg113",
      2n,
      true,
      [0n, "xfn_aneg113"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 512n],
      [4n, 0n, 8n],
      [3n, 5n, -424n, 0n],
      [4n, 1n, 12345n],
      [136n, 5n, -424n, 1n],
      [2n, 0n, 5n, -424n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-misaligned-load-launder",
      "xfn_aneg114",
      2n,
      true,
      [0n, "xfn_aneg114"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 12345n],
      [3n, 5n, -56n, 1n],
      [3n, 5n, -64n, 1n],
      [2n, 0n, 5n, -60n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-xchg-dest-launder",
      "xfn_aneg115",
      2n,
      true,
      [0n, "xfn_aneg115"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 12345n],
      [3n, 5n, -56n, 1n],
      [4n, 2n, 8n],
      [73n, 5n, -56n, 2n],
      [3n, 5n, -24n, 2n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-xadd-dest-launder",
      "xfn_aneg116",
      2n,
      true,
      [0n, "xfn_aneg116"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 12345n],
      [3n, 5n, -56n, 1n],
      [4n, 2n, 8n],
      [72n, 5n, -56n, 2n],
      [3n, 5n, -24n, 2n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-cmpxchg-dest-launder",
      "xfn_aneg117",
      2n,
      true,
      [0n, "xfn_aneg117"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 12345n],
      [3n, 5n, -56n, 1n],
      [4n, 0n, 8n],
      [4n, 2n, 16n],
      [74n, 5n, -56n, 2n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-xchg-read-never-written",
      "xfn_aneg118",
      4n,
      true,
      [0n, "xfn_aneg118"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [4n, 1n, 8n],
      [73n, 5n, -40n, 1n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-xchg-read-partial-uninit",
      "xfn_aneg119",
      4n,
      true,
      [0n, "xfn_aneg119"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [4n, 1n, 12345n],
      [136n, 5n, -40n, 1n],
      [4n, 1n, 8n],
      [73n, 5n, -40n, 1n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-count-word-launder",
      "xfn_aneg120",
      2n,
      true,
      [0n, "xfn_aneg120"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 2n, 5n, -8n],
      [3n, 5n, -24n, 2n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-uninit-gc-load-launder",
      "xfn_aneg121",
      3n,
      true,
      [0n, "xfn_aneg121"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 2n, 5n, -32n],
      [4n, 0n, 7n],
      [3n, 5n, -32n, 0n],
      [3n, 5n, -24n, 2n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-uninit-gc-xchg-launder",
      "xfn_aneg122",
      3n,
      true,
      [0n, "xfn_aneg122"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 8n],
      [73n, 5n, -32n, 1n],
      [4n, 0n, 7n],
      [3n, 5n, -32n, 0n],
      [3n, 5n, -24n, 1n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-unframed-saved-rbp-launder",
      "xfn_aneg126",
      2n,
      true,
      [0n, "xfn_aneg126"],
      [18n, 5n],
      [2n, 10n, 4n, 0n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -24n, 10n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-unframed-stack-launder",
      "xfn_aneg127",
      2n,
      true,
      [0n, "xfn_aneg127"],
      [12n, 4n, 16n],
      [4n, 1n, 12345n],
      [3n, 4n, 0n, 1n],
      [2n, 10n, 4n, 0n],
      [11n, 4n, 16n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -24n, 10n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-unframed-push-pop-raw",
      "xfn_aneg128",
      2n,
      true,
      [0n, "xfn_aneg128"],
      [4n, 1n, 12345n],
      [18n, 1n],
      [19n, 2n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -24n, 2n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-pop-uninit",
      "xfn_aneg129",
      4n,
      true,
      [0n, "xfn_aneg129"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 8n],
      [19n, 2n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-gcd-lea-rsp-outside-window",
      "xfn_aneg130",
      4n,
      true,
      [0n, "xfn_aneg130"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 3n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 16n],
      [4n, 0n, 7n],
      [3n, 5n, -40n, 0n],
      [14n, 7n, 4n, 8n],
      [2n, 15n, 5n, -32n],
      [2n, 14n, 5n, -24n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-xgetbv-launder",
      "xfn_aneg131",
      2n,
      true,
      [0n, "xfn_aneg131"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [104n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-cpuid-launder",
      "xfn_aneg132",
      2n,
      true,
      [0n, "xfn_aneg132"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 0n],
      [103n],
      [3n, 5n, -24n, 2n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/** Negative suite group 09, suite entries 135-152 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup09() {
  return [
    xavAmirNeg(
      "air-mir-neg-rdtsc-launder",
      "xfn_aneg133",
      2n,
      true,
      [0n, "xfn_aneg133"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [68n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-pop-rbp-launder",
      "xfn_aneg134",
      2n,
      true,
      [0n, "xfn_aneg134"],
      [18n, 5n],
      [1n, 5n, 4n],
      [1n, 4n, 5n],
      [19n, 5n],
      [1n, 10n, 5n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -24n, 10n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-unframed-caller-arg-launder",
      "xfn_aneg135",
      2n,
      true,
      [0n, "xfn_aneg135"],
      [2n, 10n, 4n, 8n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -24n, 10n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-guard-vk-other-reg",
      "xfn_aneg123",
      2n,
      true,
      [0n, "xfn_aneg123"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 7n],
      [4n, 11n, 3n],
      [37n, 0n, 11n],
      [13n, 1n, 7n],
      [5n, "ne", 9n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-lea-rip-base-overwritten",
      "xfn_aneg124",
      2n,
      true,
      [0n, "xfn_aneg124"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [15n, 1n, "xstr_pos2"],
      [4n, 1n, 328n],
      [14n, 6n, 1n, 2n],
      [3n, 5n, -24n, 6n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-copy-eq-one-pred",
      "xfn_aneg125",
      2n,
      true,
      [0n, "xfn_aneg125"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 2n, 7n],
      [4n, 11n, 3n],
      [37n, 2n, 11n],
      [10n, 6n, 0n],
      [5n, "e", 1n],
      [1n, 0n, 2n],
      [7n, 2n],
      [0n, 1n],
      [1n, 0n, 1n],
      [0n, 2n],
      [13n, 2n, 7n],
      [5n, "ne", 9n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-slot-overwritten-raw",
      "xfn_aneg136",
      2n,
      true,
      [0n, "xfn_aneg136"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 2n, 7n],
      [4n, 11n, 3n],
      [37n, 2n, 11n],
      [13n, 2n, 7n],
      [5n, "ne", 9n],
      [3n, 5n, -56n, 2n],
      [1n, 1n, 7n],
      [4n, 11n, 3n],
      [37n, 1n, 11n],
      [3n, 5n, -56n, 1n],
      [9n, "rt_b_cons"],
      [2n, 0n, 5n, -56n],
      [4n, 11n, 4n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-slot-merge-tagged",
      "xfn_aneg137",
      2n,
      true,
      [0n, "xfn_aneg137"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 2n, 7n],
      [4n, 11n, 3n],
      [37n, 2n, 11n],
      [13n, 2n, 7n],
      [5n, "ne", 9n],
      [10n, 6n, 0n],
      [5n, "e", 1n],
      [3n, 5n, -56n, 2n],
      [7n, 2n],
      [0n, 1n],
      [3n, 5n, -56n, 7n],
      [0n, 2n],
      [2n, 0n, 5n, -56n],
      [4n, 11n, 4n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-guard-slot-other-slot",
      "xfn_aneg138",
      2n,
      true,
      [0n, "xfn_aneg138"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [3n, 5n, -56n, 7n],
      [2n, 1n, 5n, -64n],
      [13n, 1n, 7n],
      [5n, "ne", 9n],
      [2n, 0n, 5n, -56n],
      [4n, 11n, 4n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-flag-polarity",
      "xfn_aneg139",
      2n,
      true,
      [0n, "xfn_aneg139"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [10n, 6n, 0n],
      [5n, "e", 1n],
      [4n, 1n, 5n],
      [7n, 2n],
      [0n, 1n],
      [4n, 8n, 9n],
      [0n, 2n],
      [28n, 2n, 2n],
      [5n, "ne", 9n],
      [4n, 11n, 3n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-flag-witness-killed",
      "xfn_aneg140",
      2n,
      true,
      [0n, "xfn_aneg140"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [10n, 6n, 0n],
      [5n, "e", 1n],
      [4n, 1n, 5n],
      [7n, 2n],
      [0n, 1n],
      [1n, 0n, 6n],
      [0n, 2n],
      [28n, 2n, 2n],
      [5n, "e", 9n],
      [4n, 11n, 3n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-flag-sete-ne",
      "xfn_aneg141",
      2n,
      true,
      [0n, "xfn_aneg141"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "ne", 2n],
      [141n, 2n],
      [10n, 6n, 0n],
      [5n, "e", 1n],
      [4n, 1n, 5n],
      [7n, 2n],
      [0n, 1n],
      [4n, 8n, 9n],
      [0n, 2n],
      [28n, 2n, 2n],
      [5n, "e", 9n],
      [4n, 11n, 3n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-flag-redefined",
      "xfn_aneg142",
      2n,
      true,
      [0n, "xfn_aneg142"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [10n, 6n, 0n],
      [5n, "e", 1n],
      [4n, 1n, 5n],
      [7n, 2n],
      [0n, 1n],
      [4n, 2n, 1n],
      [0n, 2n],
      [28n, 2n, 2n],
      [5n, "e", 9n],
      [4n, 11n, 3n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    cons(
      "air-mir-neg-empty-air-with-mir",
      [
        sym("xa-air-mir-dump"),
        "neg",
        [sym("air-module"), sym("m")],
        null,
        [
          [
            "xfn_aneg143",
            2n,
            80n,
            true,
            [
              [0n, "xfn_aneg143"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 2n],
              [18n, 3n],
              [20n, 7n],
              [12n, 4n, 64n],
              [9n, "rt_b_cons"],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-guard-rbp-copy",
      "xfn_aneg144",
      2n,
      true,
      [0n, "xfn_aneg144"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [13n, 0n, 7n],
      [5n, "ne", 9n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [4n, 0n, 7n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-guard-alloc-copy",
      "xfn_aneg145",
      2n,
      true,
      [0n, "xfn_aneg145"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 12n],
      [13n, 0n, 7n],
      [5n, "ne", 9n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-slot-rbp-copy",
      "xfn_aneg146",
      2n,
      true,
      [0n, "xfn_aneg146"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [13n, 0n, 7n],
      [5n, "ne", 9n],
      [3n, 5n, -56n, 0n],
      [2n, 1n, 5n, -56n],
      [3n, 5n, -24n, 1n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [4n, 0n, 7n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-guard-slot-raw-slot",
      "xfn_aneg147",
      2n,
      true,
      [0n, "xfn_aneg147"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 1n, 7n],
      [4n, 11n, 3n],
      [37n, 1n, 11n],
      [3n, 5n, -56n, 1n],
      [2n, 1n, 5n, -56n],
      [13n, 1n, 7n],
      [5n, "ne", 9n],
      [2n, 0n, 5n, -56n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/** Negative suite group 10, suite entries 153-167 (section B: lowered x86-64 MIR CFG and R1-R4 fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup10() {
  return [
    xavAmirNeg(
      "air-mir-neg-copy-eq-handler-path",
      "xfn_aneg148",
      2n,
      true,
      [0n, "xfn_aneg148"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 4n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [20n, 7n],
      [12n, 4n, 48n],
      [1n, 2n, 7n],
      [4n, 11n, 3n],
      [37n, 2n, 11n],
      [70n, 8n, 208n],
      [10n, 8n, 0n],
      [5n, "e", 9001n],
      [14n, 9n, 8n, 32n],
      [70n, 10n, 0n],
      [11n, 10n, 63392n],
      [22n, 9n, 10n],
      [5n, "ae", "rt_err_catch_depth"],
      [7n, 9002n],
      [0n, 9001n],
      [70n, 9n, 0n],
      [11n, 9n, 8704n],
      [0n, 9002n],
      [3n, 9n, 0n, 8n],
      [3n, 9n, 8n, 5n],
      [3n, 9n, 16n, 4n],
      [15n, 10n, 77n],
      [3n, 9n, 24n, 10n],
      [71n, 208n, 9n],
      [5n, "o", "rt_fx_ovf"],
      [70n, 11n, 208n],
      [2n, 11n, 11n, 0n],
      [71n, 208n, 11n],
      [1n, 0n, 2n],
      [7n, 2n],
      [0n, 77n],
      [4n, 11n, 3n],
      [37n, 0n, 11n],
      [7n, 2n],
      [0n, 2n],
      [13n, 2n, 7n],
      [5n, "ne", 9n],
      [3n, 5n, -40n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [2n, 14n, 5n, -24n],
      [2n, 15n, 5n, -32n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-flag-handler-path",
      "xfn_aneg149",
      2n,
      true,
      [0n, "xfn_aneg149"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 4n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [20n, 7n],
      [12n, 4n, 48n],
      [1n, 0n, 7n],
      [1n, 1n, 0n],
      [31n, 1n, 7n],
      [140n, "e", 2n],
      [141n, 2n],
      [70n, 8n, 208n],
      [10n, 8n, 0n],
      [5n, "e", 9001n],
      [14n, 9n, 8n, 32n],
      [70n, 10n, 0n],
      [11n, 10n, 63392n],
      [22n, 9n, 10n],
      [5n, "ae", "rt_err_catch_depth"],
      [7n, 9002n],
      [0n, 9001n],
      [70n, 9n, 0n],
      [11n, 9n, 8704n],
      [0n, 9002n],
      [3n, 9n, 0n, 8n],
      [3n, 9n, 8n, 5n],
      [3n, 9n, 16n, 4n],
      [15n, 10n, 77n],
      [3n, 9n, 24n, 10n],
      [71n, 208n, 9n],
      [5n, "o", "rt_fx_ovf"],
      [70n, 11n, 208n],
      [2n, 11n, 11n, 0n],
      [71n, 208n, 11n],
      [7n, 2n],
      [0n, 77n],
      [4n, 11n, 3n],
      [37n, 0n, 11n],
      [7n, 2n],
      [0n, 2n],
      [28n, 2n, 2n],
      [5n, "e", 9n],
      [4n, 11n, 3n],
      [37n, 0n, 11n],
      [3n, 5n, -40n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [2n, 14n, 5n, -24n],
      [2n, 15n, 5n, -32n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-slot-stale-at-handler",
      "xfn_aneg150",
      2n,
      true,
      [0n, "xfn_aneg150"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 4n],
      [18n, 3n],
      [18n, 14n],
      [18n, 15n],
      [20n, 7n],
      [12n, 4n, 48n],
      [1n, 2n, 7n],
      [4n, 11n, 3n],
      [37n, 2n, 11n],
      [13n, 2n, 7n],
      [5n, "ne", 9n],
      [3n, 5n, -56n, 2n],
      [70n, 8n, 208n],
      [10n, 8n, 0n],
      [5n, "e", 9001n],
      [14n, 9n, 8n, 32n],
      [70n, 10n, 0n],
      [11n, 10n, 63392n],
      [22n, 9n, 10n],
      [5n, "ae", "rt_err_catch_depth"],
      [7n, 9002n],
      [0n, 9001n],
      [70n, 9n, 0n],
      [11n, 9n, 8704n],
      [0n, 9002n],
      [3n, 9n, 0n, 8n],
      [3n, 9n, 8n, 5n],
      [3n, 9n, 16n, 4n],
      [15n, 10n, 77n],
      [3n, 9n, 24n, 10n],
      [71n, 208n, 9n],
      [3n, 5n, -56n, 7n],
      [9n, "rt_b_cons"],
      [70n, 11n, 208n],
      [2n, 11n, 11n, 0n],
      [71n, 208n, 11n],
      [7n, 9n],
      [0n, 77n],
      [2n, 0n, 5n, -56n],
      [4n, 11n, 4n],
      [37n, 0n, 11n],
      [3n, 5n, -40n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [2n, 14n, 5n, -24n],
      [2n, 15n, 5n, -32n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-guard-rbp-imul-launder",
      "xfn_aneg151",
      2n,
      true,
      [0n, "xfn_aneg151"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [13n, 0n, 7n],
      [5n, "ne", 9n],
      [4n, 11n, 1n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [4n, 0n, 7n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-guard-alloc-imul-launder",
      "xfn_aneg152",
      2n,
      true,
      [0n, "xfn_aneg152"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 12n],
      [13n, 0n, 7n],
      [5n, "ne", 9n],
      [4n, 11n, 1n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-slot-rbp-imul-launder",
      "xfn_aneg153",
      2n,
      true,
      [0n, "xfn_aneg153"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [13n, 0n, 7n],
      [5n, "ne", 9n],
      [4n, 11n, 1n],
      [37n, 0n, 11n],
      [3n, 5n, -56n, 0n],
      [2n, 1n, 5n, -56n],
      [3n, 5n, -24n, 1n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [4n, 0n, 7n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-zero-guard-polarity",
      "xfn_aneg154",
      2n,
      true,
      [0n, "xfn_aneg154"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [10n, 7n, 7n],
      [140n, "e", 0n],
      [141n, 0n],
      [28n, 0n, 0n],
      [5n, "e", 9n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-zero-guard-rbp-copy",
      "xfn_aneg155",
      2n,
      true,
      [0n, "xfn_aneg155"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 5n],
      [28n, 0n, 0n],
      [5n, "ne", 9n],
      [4n, 11n, 1n],
      [37n, 0n, 11n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [4n, 0n, 7n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fixconst-guard-nontag0",
      "xfn_aneg146",
      2n,
      true,
      [0n, "xfn_aneg146"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 7n],
      [10n, 0n, 7n],
      [5n, "ne", 9n],
      [148n, 1n, 0n, 0n, 0n, 0n],
      [3n, 5n, -24n, 1n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fixconst-guard-polarity",
      "xfn_aneg147",
      2n,
      true,
      [0n, "xfn_aneg147"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 7n],
      [10n, 0n, 64n],
      [5n, "e", 9n],
      [148n, 1n, 0n, 0n, 0n, 0n],
      [3n, 5n, -24n, 1n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-zero-guard-copy-clobbered",
      "xfn_aneg148",
      2n,
      true,
      [0n, "xfn_aneg148"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 0n, 7n],
      [4n, 0n, 7n],
      [28n, 7n, 7n],
      [5n, "ne", 9n],
      [148n, 1n, 0n, 7n, 0n, 0n],
      [3n, 5n, -24n, 1n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-guard-untag-ptr",
      "xfn_aneg149",
      2n,
      true,
      [0n, "xfn_aneg149"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 0n, 5n, -24n],
      [14n, 1n, 0n, -1n],
      [13n, 1n, 7n],
      [5n, "ne", 9n],
      [3n, 5n, -24n, 1n],
      [9n, "rt_b_cons"],
      [2n, 1n, 5n, -24n],
      [2n, 2n, 1n, 8n],
      [3n, 5n, -24n, 2n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-fx-guard-untag-imul-launder",
      "xfn_aneg150",
      2n,
      true,
      [0n, "xfn_aneg150"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [2n, 0n, 5n, -24n],
      [14n, 1n, 0n, -1n],
      [13n, 1n, 7n],
      [5n, "ne", 9n],
      [4n, 11n, 1n],
      [37n, 1n, 11n],
      [3n, 5n, -24n, 1n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-rdgsbase-launder",
      "xfn_aneg151",
      2n,
      true,
      [0n, "xfn_aneg151"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 0n, 0n],
      [177n, 0n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-wrgsbase-bad-reg",
      "xfn_aneg152",
      2n,
      true,
      [0n, "xfn_aneg152"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [178n, 99n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/** Negative suite group 11, suite entries 168-182 (section C: AIR type discipline behind Rule P1), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup11() {
  return [
    cons(
      "air-neg-r16-addr-dst-i64",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("i64")], [sym("l.addr"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-addr-dst-val",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("val")], [sym("l.addr"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-unknown-op",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("="), [sym("r"), sym("val")], [sym("h.bogus.alloc"), sym("x"), sym("x")]],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-priv-ptr-launder",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.ptr.to.i64"), sym("p")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("p2"), sym("ptr")], [sym("l.i64.to.ptr"), sym("q")]],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-priv-val-from-bits",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("x2"), sym("val")], [sym("l.val.from.i64"), sym("q")]],
            [sym("ret"), sym("x2")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-edge-ptr-to-i64",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("jump"), sym("nxt"), sym("p")]
          ],
          [
            sym("block"),
            sym("nxt"),
            [[sym("p2"), sym("i64")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-ret-raw-bits",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("ret"), sym("q")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-call-arg-type",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("g"),
          [[sym("y"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("block"), sym("entry"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
        ],
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [sym("="), [sym("r"), sym("val")], [sym("call"), [sym("sym"), sym("g")], sym("q")]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-br-val-cond",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("br"), sym("x"), sym("yes"), sym("no")]],
          [sym("block"), sym("yes"), null, [sym("ret"), sym("x")]],
          [sym("block"), sym("no"), null, [sym("ret"), sym("x")]]
        ]
      ]
    ),
    cons(
      "air-neg-r16-entry-extra-param",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")], [sym("y"), sym("val")]],
            [sym("ret"), sym("y")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-tag-non-ptr",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("q"), [sym("i"), 1n]]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-const-ptr-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("h.const"), [sym("i"), 8n]]],
            [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p"), [sym("i"), 1n]]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r16-op-arity",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("s"), sym("val")], [sym("h.add"), sym("x"), sym("x"), sym("x")]],
            [sym("ret"), sym("s")]
          ]
        ]
      ]
    ),
    cons("air-neg-r16-empty-dump", [sym("xa-air-mir-dump"), "neg", null, null, null]),
    cons(
      "air-neg-r16-unknown-item",
      [
        sym("air-module"),
        sym("m"),
        [sym("junk"), 1n],
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("ret"), sym("x")]]
        ]
      ]
    )
  ];
}

/** Negative suite group 12, suite entries 183-184 (section C: AIR type discipline behind Rule P1), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup12() {
  return [
    xavAmirNeg(
      "air-mir-neg-r16-bigint-imm64",
      "xfn_aneg171",
      0n,
      true,
      [0n, "xfn_aneg171"],
      [4n, 11n, -9223372036854775808n],
      [18n, 3n],
      [4n, 0n, 8n],
      [4n, 0n, 8n],
      [4n, 0n, 8n],
      [4n, 0n, 8n],
      [4n, 0n, 8n],
      [4n, 0n, 8n],
      [4n, 0n, 8n],
      [4n, 0n, 8n],
      [21n]
    ),
    cons(
      "air-neg-r16-ptr-through-memory",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("l.store"), [sym("type"), sym("ptr")], sym("x"), [sym("i"), 8n], sym("p")],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [
              sym("="),
              [sym("p2"), sym("ptr")],
              [sym("l.load"), [sym("type"), sym("ptr")], sym("x"), [sym("i"), 8n]]
            ],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    )
  ];
}

/** Negative suite group 13, suite entries 185-197 (section D: rev-1 R26 and follow-up type-discipline holes), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup13() {
  return [
    cons(
      "air-neg-r26-h1-ptr-via-i64-memory",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("l.store"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8n], sym("p")],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [
              sym("="),
              [sym("p2"), sym("ptr")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8n]]
            ],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h1-load-ptr-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [
              sym("="),
              [sym("p2"), sym("ptr")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8n]]
            ],
            [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p2"), [sym("i"), 1n]]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h1-xchg-ptr",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [
              sym("="),
              [sym("o"), sym("i64")],
              [sym("l.xchg"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8n], sym("p")],
              [sym("ord"), sym("sc")]
            ],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h2-tc-ptr-launder",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("l.tc.store"), [sym("i"), 0n], sym("p")],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("p2"), sym("ptr")], [sym("l.tc.load"), [sym("i"), 0n]]],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h2-tc-public-slot-ptr",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("l.tc.store"), [sym("sym"), sym("mv-count")], sym("p")],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("p2"), sym("ptr")], [sym("l.tc.load"), [sym("sym"), sym("mv-count")]]],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h2-tc-ptr-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p2"), sym("ptr")], [sym("l.tc.load"), [sym("sym"), sym("mv-count")]]],
            [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p2"), [sym("i"), 1n]]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h2-tc-scanned-raw",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("l.tc.store"), [sym("sym"), sym("extra-args")], [sym("i"), 0n], sym("q")],
            [
              sym("="),
              [sym("x2"), sym("val")],
              [sym("l.tc.load"), [sym("sym"), sym("extra-args")], [sym("i"), 0n]]
            ],
            [sym("ret"), sym("x2")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h2-tc-privileged-slot",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("h"), sym("i64")], [sym("l.tc.load"), [sym("sym"), sym("nursery-start")]]],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h3-bitcast-val",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("x2"), sym("val")], [sym("l.bitcast"), sym("q")]],
            [sym("ret"), sym("x2")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h3-raw-int-ptr",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.add"), sym("p"), [sym("i"), 0n]]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("x2"), sym("val")], [sym("l.add"), sym("q"), [sym("i"), 0n]]],
            [sym("ret"), sym("x2")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h3-raw-int-val-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("x2"), sym("val")], [sym("l.add"), sym("q"), [sym("i"), 0n]]],
            [sym("ret"), sym("x2")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h3-select-val",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), sym("q"), sym("q")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("x2"), sym("val")], [sym("l.select"), sym("c"), sym("q"), sym("q")]],
            [sym("ret"), sym("x2")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-m1-tailcall-ret-type",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("g"),
          [[sym("y"), sym("val")]],
          sym("->"),
          [sym("i64")],
          [
            sym("block"),
            sym("entry"),
            [[sym("y"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("y")]],
            [sym("ret"), sym("q")]
          ]
        ],
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("tailcall"), [sym("sym"), sym("g")], sym("x")]
          ]
        ]
      ]
    )
  ];
}

/** Negative suite group 14, suite entries 198-211 (section D: rev-1 R26 and follow-up type-discipline holes), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup14() {
  return [
    cons(
      "air-neg-r26-l1-call-rt-ptr-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("call.rt"), [sym("sym"), sym("rt_b_car")], sym("x")]],
            [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p"), [sym("i"), 1n]]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-l1-call-clo-ptr-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("call.clo"), sym("x"), sym("x")]],
            [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p"), [sym("i"), 1n]]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-nogc-call-rt",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")],
              [sym("attr"), sym("nogc"), true]
            ],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-nogc-tailcall-rt",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [
              sym("tailcall.rt"),
              [sym("sym"), sym("rt_b_cons")],
              sym("x"),
              sym("p"),
              [sym("attr"), sym("nogc"), true]
            ]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-privileged-module",
      [
        sym("air-module"),
        sym("m"),
        [sym("attrs"), sym("privileged")],
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.ptr.to.i64"), sym("p")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("p2"), sym("ptr")], [sym("l.i64.to.ptr"), sym("q")]],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("p2"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-catch-ret-ptr",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("h.catch-ret"), sym("p")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-switch-ptr",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("switch"), sym("p"), [[1n, sym("a")]], [sym("default"), sym("b")]]
          ],
          [sym("block"), sym("a"), null, [sym("ret"), sym("x")]],
          [sym("block"), sym("b"), null, [sym("ret"), sym("x")]]
        ]
      ]
    ),
    cons(
      "air-neg-r26-zext-val-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("x2"), sym("val")], [sym("l.zext"), sym("q")]],
            [sym("ret"), sym("x2")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-fadd-val-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [sym("="), [sym("d"), sym("f64")], [sym("l.bitcast"), sym("q")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("="), [sym("x2"), sym("val")], [sym("l.fadd"), sym("d"), sym("d")]],
            [sym("ret"), sym("x2")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-closure-capture-ptr",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("g"),
          [[sym("y"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("block"), sym("entry"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
        ],
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("g")], sym("p")]],
            [sym("ret"), sym("c")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-closure-raw-sig",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("g"),
          [[sym("y"), sym("val")]],
          sym("->"),
          [sym("i64")],
          [
            sym("block"),
            sym("entry"),
            [[sym("y"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("y")]],
            [sym("ret"), sym("q")]
          ]
        ],
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("g")]]],
            [sym("="), [sym("r"), sym("val")], [sym("call.clo"), sym("c"), sym("x")]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-ptr-result-sig",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("ptr")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("ret"), sym("p")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-call-unknown-fn",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("call"), [sym("sym"), sym("ext_fn")], sym("x")]],
            [sym("="), [sym("v"), sym("val")], [sym("l.tag"), sym("p"), [sym("i"), 1n]]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-tailcall-unknown-fn",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("tailcall"), [sym("sym"), sym("ext_fn")], sym("x")]
          ]
        ]
      ]
    )
  ];
}

/** Negative suite group 15, suite entries 212-221 (section D: rev-1 R26 and follow-up type-discipline holes), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup15() {
  return [
    cons(
      "air-neg-r26-cycles-val-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("v"), sym("val")], [sym("l.cycles")]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-term-as-inst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("v"), sym("val")], [sym("unreachable")]],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-invalid-dst-type",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("pointer")], [sym("call.rt"), [sym("sym"), sym("rt_b_car")], sym("x")]],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-var-results-raw",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("i64")],
          [sym("attrs"), sym("var-results")],
          [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("ret")]]
        ]
      ]
    ),
    cons(
      "air-neg-r26-ret-guard-raw-target",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [
              sym("tailcall.rt"),
              [sym("sym"), sym("rt_raw_word")],
              sym("x"),
              [sym("attr"), sym("ret-guard"), "any"]
            ]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-catch-enter-non-blk",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("h.catch.enter"), sym("x")],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-cas-ptr",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [
              sym("="),
              [sym("o"), sym("i64")],
              [sym("l.cas"), [sym("type"), sym("i64")], sym("x"), [sym("i"), 8n], [sym("i"), 0n], sym("p")],
              [sym("ord"), sym("sc")]
            ],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-store-wb-raw",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("q"), sym("i64")], [sym("l.val.bits"), sym("x")]],
            [sym("l.store.wb"), sym("x"), [sym("i"), 8n], sym("q")],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-h-op-ptr-arg",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("="), [sym("c"), sym("val")], [sym("h.cons"), sym("p"), sym("x")]],
            [sym("ret"), sym("c")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r26-handler-ptr-param",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
            [sym("h.catch.enter"), [sym("blk"), sym("hnd"), sym("p")]],
            [
              sym("="),
              [sym("r"), sym("val")],
              [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
            ],
            [sym("h.catch.exit")],
            [sym("ret"), sym("r")]
          ],
          [
            sym("block"),
            sym("hnd"),
            [[sym("q"), sym("ptr")]],
            [sym("attrs"), sym("handler")],
            [
              sym("="),
              [sym("w"), sym("i64")],
              [sym("l.load"), [sym("type"), sym("i64")], sym("q"), [sym("i"), 0n]]
            ],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    )
  ];
}

/** Negative suite group 16, suite entries 222-237 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup16() {
  return [
    cons(
      "air-neg-r29-h1-dead-priv-op",
      [
        sym("air-module"),
        sym("test"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("i64")]],
          sym("->"),
          [sym("i64")],
          [sym("attrs"), [sym("effects"), 127n]],
          [sym("block"), sym("entry"), [[sym("x"), sym("i64")]], [sym("ret"), sym("x")]],
          [sym("block"), sym("dead"), null, [sym("l.hp.set"), sym("x")], [sym("ret"), sym("x")]]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h1-dead-type-err",
      [
        sym("air-module"),
        sym("test"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("i64")]],
          sym("->"),
          [sym("i64")],
          [sym("block"), sym("entry"), [[sym("x"), sym("i64")]], [sym("ret"), sym("x")]],
          [
            sym("block"),
            sym("dead"),
            null,
            [sym("="), [sym("v"), sym("val")], [sym("l.add"), sym("x"), [sym("i"), 1n]]],
            [sym("ret"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h1-dead-unknown-op",
      [
        sym("air-module"),
        sym("test"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("i64")]],
          sym("->"),
          [sym("i64")],
          [sym("block"), sym("entry"), [[sym("x"), sym("i64")]], [sym("ret"), sym("x")]],
          [
            sym("block"),
            sym("dead"),
            null,
            [sym("="), [sym("y"), sym("i64")], [sym("l.bogus.dead"), sym("x")]],
            [sym("ret"), sym("y")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-clo-new-raw-cap",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("target"),
          [[sym("y"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("block"), sym("entry"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
        ],
        [
          sym("func"),
          sym("f"),
          [[sym("raw"), sym("i64")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("raw"), sym("i64")]],
            [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("target")], sym("raw")]],
            [sym("ret"), sym("c")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-clo-new-unknown-fn",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          null,
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            null,
            [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("nonexistent_rt_fn")]]],
            [sym("ret"), sym("c")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-clo-new-builtin-cap",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("car")], sym("x")]],
            [sym("ret"), sym("c")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-call-clo-raw-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("c"), sym("val")]],
          sym("->"),
          [sym("i64")],
          [
            sym("block"),
            sym("entry"),
            [[sym("c"), sym("val")]],
            [sym("="), [sym("r"), sym("i64")], [sym("call.clo"), sym("c")]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-call-clo-raw-arg",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
            [sym("="), [sym("r"), sym("val")], [sym("call.clo"), sym("c"), sym("x")]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-call-clo-raw-callee",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("c"), sym("i64")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("c"), sym("i64")]],
            [sym("="), [sym("r"), sym("val")], [sym("call.clo"), sym("c")]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-tailcall-clo-raw-ret",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("c"), sym("val")]],
          sym("->"),
          [sym("i64")],
          [sym("block"), sym("entry"), [[sym("c"), sym("val")]], [sym("tailcall.clo"), sym("c")]]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-tailcall-clo-raw-arg",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
            [sym("tailcall.clo"), sym("c"), sym("x")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-mv-call-raw-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("c"), sym("val")]],
          sym("->"),
          [sym("i64")],
          [
            sym("block"),
            sym("entry"),
            [[sym("c"), sym("val")]],
            [sym("="), [sym("r"), sym("i64")], [sym("h.mv.call"), sym("c")]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-mv-call-raw-arg",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("c"), sym("val")], [sym("x"), sym("i64")]],
            [sym("="), [sym("r"), sym("val")], [sym("h.mv.call"), sym("c"), sym("x")]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-h2-arena-exit-raw-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("v"), sym("val")]],
          sym("->"),
          [sym("i64")],
          [
            sym("block"),
            sym("entry"),
            [[sym("v"), sym("val")]],
            [sym("="), [sym("r"), sym("i64")], [sym("h.arena.exit"), sym("v")]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-l1-struct-get-raw-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("i64")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [sym("="), [sym("r"), sym("i64")], [sym("h.struct.get"), sym("x"), [sym("i"), 0n]]],
            [sym("ret"), sym("r")]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-r29-l1-case-raw-scrut",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")], [sym("q"), sym("i64")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")], [sym("q"), sym("i64")]],
            [sym("h.case"), sym("q"), [[1n, [sym("b1")]]], [sym("default"), [sym("b2")]]],
            [sym("ret"), sym("x")]
          ],
          [sym("block"), sym("b1"), null, [sym("ret"), sym("x")]],
          [sym("block"), sym("b2"), null, [sym("ret"), sym("x")]]
        ]
      ]
    )
  ];
}

/** Negative suite group 17, suite entry 238 (section E: rev-1 R29 unreachable-block, closure, arena-exit and struct/case typing findings), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup17() {
  return [
    cons(
      "air-neg-r29-l1-case-raw-dst",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("x"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")]],
            [
              sym("="),
              [sym("r"), sym("i64")],
              [sym("h.case"), sym("x"), [[1n, [sym("b1")]]], [sym("default"), [sym("b2")]]]
            ],
            [sym("ret"), sym("x")]
          ],
          [sym("block"), sym("b1"), null, [sym("ret"), sym("x")]],
          [sym("block"), sym("b2"), null, [sym("ret"), sym("x")]]
        ]
      ]
    )
  ];
}

/** Negative suite group 18, suite entries 239-260 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup18() {
  return [
    xavAmirNeg(
      "air-mir-neg-frame-copy-sib-base",
      "xfn_frame_sib_base",
      0n,
      true,
      [0n, "xfn_frame_sib_base"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 56n],
      [1n, 1n, 5n],
      [45n, 1n, 2n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-copy-sib-index",
      "xfn_frame_sib_index",
      0n,
      true,
      [0n, "xfn_frame_sib_index"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 56n],
      [1n, 2n, 5n],
      [41n, 1n, 2n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-address-spill",
      "xfn_frame_addr_spill",
      0n,
      true,
      [0n, "xfn_frame_addr_spill"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 56n],
      [14n, 1n, 5n, -56n],
      [3n, 5n, -64n, 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-address-push",
      "xfn_frame_addr_push",
      0n,
      true,
      [0n, "xfn_frame_addr_push"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [14n, 1n, 4n, 0n],
      [18n, 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-copy-ambiguous-base",
      "xfn_frame_ambiguous",
      0n,
      true,
      [0n, "xfn_frame_ambiguous"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 56n],
      [28n, 7n, 7n],
      [5n, "e", ".Lalt"],
      [14n, 1n, 5n, -56n],
      [7n, ".Ljoin"],
      [0n, ".Lalt"],
      [14n, 1n, 5n, -64n],
      [0n, ".Ljoin"],
      [3n, 1n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-copy-retaddr",
      "xfn_frame_retaddr_copy",
      0n,
      true,
      [0n, "xfn_frame_retaddr_copy"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [1n, 1n, 5n],
      [3n, 1n, 8n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-copy-saved-cs",
      "xfn_frame_saved_cs_copy",
      0n,
      true,
      [0n, "xfn_frame_saved_cs_copy"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [1n, 1n, 5n],
      [3n, 1n, -16n, 7n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-copy-r2-float",
      "xfn_frame_r2_float_copy",
      0n,
      true,
      [0n, "xfn_frame_r2_float_copy"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [1n, 1n, 5n],
      [96n, 1n, -16n, 0n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-copy-unframed-retaddr",
      "xfn_frame_unframed_retaddr",
      0n,
      true,
      [0n, "xfn_frame_unframed_retaddr"],
      [1n, 1n, 4n],
      [3n, 1n, 0n, 7n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-copy-count-hdr",
      "xfn_frame_count_hdr_copy",
      2n,
      true,
      [0n, "xfn_frame_count_hdr_copy"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 16n],
      [1n, 1n, 5n],
      [142n, 1n, -8n, 9999n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-spill-heap",
      "xfn_frame_spill_heap",
      2n,
      true,
      [0n, "xfn_frame_spill_heap"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 1n, 5n, -16n],
      [3n, 7n, 0n, 1n],
      [2n, 2n, 7n, 0n],
      [4n, 11n, 1n],
      [3n, 2n, 0n, 11n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-spill-gs",
      "xfn_frame_spill_gs",
      2n,
      true,
      [0n, "xfn_frame_spill_gs"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 1n, 5n, -16n],
      [71n, 0n, 1n],
      [70n, 2n, 0n],
      [4n, 11n, 1n],
      [3n, 2n, 0n, 11n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-spill-partial",
      "xfn_frame_spill_partial",
      2n,
      true,
      [0n, "xfn_frame_spill_partial"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [12n, 4n, 16n],
      [14n, 1n, 5n, -16n],
      [136n, 5n, -32n, 1n],
      [35n, 1n, 32n],
      [136n, 5n, -28n, 1n],
      [2n, 2n, 5n, -32n],
      [4n, 11n, 1n],
      [3n, 2n, 0n, 11n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-xmm-cvt",
      "xfn_frame_xmm_cvt",
      2n,
      true,
      [0n, "xfn_frame_xmm_cvt"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 1n, 5n, -16n],
      [92n, 0n, 1n],
      [93n, 2n, 0n],
      [4n, 11n, 1n],
      [3n, 2n, 0n, 11n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-xmm-movq",
      "xfn_frame_xmm_movq",
      2n,
      true,
      [0n, "xfn_frame_xmm_movq"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 1n, 5n, -16n],
      [79n, 0n, 1n],
      [80n, 2n, 0n],
      [4n, 11n, 1n],
      [3n, 2n, 0n, 11n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-xor-sib",
      "xfn_frame_xor_sib",
      0n,
      true,
      [0n, "xfn_frame_xor_sib"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [27n, 1n, 1n],
      [27n, 1n, 5n],
      [45n, 1n, 2n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-xor-gc",
      "xfn_frame_xor_gc",
      2n,
      true,
      [0n, "xfn_frame_xor_gc"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [27n, 1n, 1n],
      [27n, 1n, 5n],
      [4n, 11n, 1n],
      [3n, 1n, -16n, 11n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-or-sib",
      "xfn_frame_or_sib",
      0n,
      true,
      [0n, "xfn_frame_or_sib"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [27n, 1n, 1n],
      [25n, 1n, 5n],
      [45n, 1n, 2n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-imul-gc",
      "xfn_frame_imul_gc",
      2n,
      true,
      [0n, "xfn_frame_imul_gc"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [1n, 1n, 5n],
      [4n, 11n, 1n],
      [37n, 1n, 11n],
      [3n, 1n, -16n, 11n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-shift-sib",
      "xfn_frame_shift_sib",
      0n,
      true,
      [0n, "xfn_frame_shift_sib"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [1n, 1n, 5n],
      [34n, 1n, 0n],
      [45n, 1n, 2n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-halves-sib",
      "xfn_frame_halves_sib",
      0n,
      true,
      [0n, "xfn_frame_halves_sib"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [1n, 2n, 5n],
      [35n, 2n, 32n],
      [34n, 2n, 32n],
      [56n, 1n, 5n],
      [25n, 1n, 2n],
      [45n, 1n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-neg-sib",
      "xfn_frame_neg_sib",
      0n,
      true,
      [0n, "xfn_frame_neg_sib"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [1n, 1n, 5n],
      [61n, 1n],
      [61n, 1n],
      [45n, 1n, 2n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/** Negative suite group 19, suite entries 261-283 (section F: frame-pointer aliasing (P2) and later lowered-MIR fault injections), in original order. */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup19() {
  return [
    xavAmirNeg(
      "air-mir-neg-frame-lea-raw-base",
      "xfn_frame_lea_raw_base",
      0n,
      true,
      [0n, "xfn_frame_lea_raw_base"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [27n, 1n, 1n],
      [27n, 1n, 5n],
      [14n, 2n, 1n, 0n],
      [3n, 2n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-spill-rip",
      "xfn_frame_spill_rip",
      0n,
      true,
      [0n, "xfn_frame_spill_rip"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 1n, 5n, -16n],
      [17n, "xpc_frame_spill", 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-spill-word",
      "xfn_frame_spill_word",
      0n,
      true,
      [0n, "xfn_frame_spill_word"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 1n, 5n, -16n],
      [144n, 7n, 0n, 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-spill-byte",
      "xfn_frame_spill_byte",
      0n,
      true,
      [0n, "xfn_frame_spill_byte"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 1n, 5n, -16n],
      [39n, 7n, 0n, 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-spill-sib-data",
      "xfn_frame_spill_sib_data",
      0n,
      true,
      [0n, "xfn_frame_spill_sib_data"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 1n, 5n, -16n],
      [45n, 7n, 2n, 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-spill-xchg",
      "xfn_frame_spill_xchg",
      0n,
      true,
      [0n, "xfn_frame_spill_xchg"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 1n, 5n, -16n],
      [73n, 7n, 0n, 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-push-rsp",
      "xfn_frame_push_rsp",
      0n,
      true,
      [0n, "xfn_frame_push_rsp"],
      [18n, 4n],
      [19n, 1n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-catch-save-other-base",
      "xfn_frame_catch_other",
      0n,
      true,
      [0n, "xfn_frame_catch_other"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [3n, 7n, 8n, 5n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-catch-save-wrong-off",
      "xfn_frame_catch_wrong_off",
      0n,
      true,
      [0n, "xfn_frame_catch_wrong_off"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [70n, 2n, 0n],
      [11n, 2n, 8704n],
      [3n, 2n, 24n, 5n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-catch-save-copy",
      "xfn_frame_catch_copy",
      0n,
      true,
      [0n, "xfn_frame_catch_copy"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [70n, 2n, 0n],
      [11n, 2n, 8704n],
      [1n, 1n, 5n],
      [3n, 2n, 8n, 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-catch-save-fake-slot",
      "xfn_frame_catch_fake",
      0n,
      true,
      [0n, "xfn_frame_catch_fake"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [70n, 2n, 8n],
      [11n, 2n, 8704n],
      [3n, 2n, 8n, 5n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-mv-marker-wrong-off",
      "xfn_frame_mv_wrong_off",
      0n,
      true,
      [0n, "xfn_frame_mv_wrong_off"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 11n, 5n, 8n],
      [71n, 224n, 11n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-mv-marker-wrong-slot",
      "xfn_frame_mv_wrong_slot",
      0n,
      true,
      [0n, "xfn_frame_mv_wrong_slot"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 11n, 5n, 16n],
      [71n, 216n, 11n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-rep-movs",
      "xfn_frame_rep_movs",
      0n,
      true,
      [0n, "xfn_frame_rep_movs"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [14n, 7n, 5n, -16n],
      [4n, 1n, 2n],
      [55n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-syscall-arg",
      "xfn_frame_syscall_arg",
      0n,
      true,
      [0n, "xfn_frame_syscall_arg"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [4n, 0n, 0n],
      [4n, 7n, 0n],
      [14n, 6n, 5n, -16n],
      [4n, 2n, 8n],
      [53n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-tc-stack-word",
      "xfn_frame_tc_stack_word",
      0n,
      true,
      [0n, "xfn_frame_tc_stack_word"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [70n, 1n, 224n],
      [3n, 1n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-stale-copy",
      "xfn_frame_stale_copy",
      0n,
      true,
      [0n, "xfn_frame_stale_copy"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [1n, 1n, 5n],
      [1n, 4n, 5n],
      [19n, 5n],
      [3n, 1n, 8n, 7n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-pop-rbp-rbx",
      "xfn_frame_pop_rbp_rbx",
      2n,
      true,
      [0n, "xfn_frame_pop_rbp_rbx"],
      [18n, 5n],
      [1n, 5n, 4n],
      [1n, 4n, 5n],
      [19n, 5n],
      [1n, 10n, 5n],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 3n, 10n],
      [9n, "rt_b_cons"],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-guard-rbx",
      "xfn_frame_guard_rbx",
      2n,
      true,
      [0n, "xfn_frame_guard_rbx"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 3n, 5n],
      [13n, 3n, 7n],
      [5n, "ne", 9n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-guard-imul-rbx",
      "xfn_frame_guard_imul_rbx",
      2n,
      true,
      [0n, "xfn_frame_guard_imul_rbx"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 3n, 5n],
      [13n, 3n, 7n],
      [5n, "ne", 9n],
      [4n, 11n, 1n],
      [37n, 3n, 11n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-zero-guard-rbx",
      "xfn_frame_zero_guard_rbx",
      2n,
      true,
      [0n, "xfn_frame_zero_guard_rbx"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 3n, 5n],
      [28n, 3n, 3n],
      [5n, "ne", 9n],
      [4n, 11n, 1n],
      [37n, 3n, 11n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-catch-chain-forged",
      "xfn_frame_chain_forged",
      0n,
      true,
      [0n, "xfn_frame_chain_forged"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [71n, 208n, 7n],
      [70n, 1n, 208n],
      [14n, 2n, 1n, 32n],
      [3n, 2n, 8n, 5n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-frame-catch-chain-imm",
      "xfn_frame_chain_imm",
      0n,
      true,
      [0n, "xfn_frame_chain_imm"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [20n, 7n],
      [20n, 7n],
      [150n, 208n, 64n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/**
 * Negative MIR tests 966..977 (W8-7): a static closure record (`xclo_*`, 40 bytes, no captured slot) never reaches a
 * closure body that reads its captured values from r10: not through its own code word, a closure dispatcher or another
 * function, not as the environment of a direct, rt_tail_guard or back-edge transfer (spilled to the frame or merged by
 * cmov included), and a same-unit static record names a function the dump defines (xav-sclo-err).
 */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup46() {
  return [
    cons(
      "air-mir-neg-w87-sclo-codeword-call",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_1",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_1"],
              [15n, 7n, "xclo_lam_t_8701"],
              [11n, 7n, 4n],
              [14n, 11n, 7n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [1n, 10n, 7n],
              [2n, 11n, 10n, 4n],
              [60n, 11n],
              [0n, ".Lw87x"],
              [21n]
            ]
          ],
          ["xfn_lam_8701", 0n, 80n, true, [[0n, "xfn_lam_8701"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    cons(
      "air-mir-neg-w87-sclo-callclo",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_2",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_2"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [15n, 7n, "xclo_lam_f3_8702"],
              [11n, 7n, 4n],
              [4n, 6n, 0n],
              [4n, 2n, 0n],
              [9n, "rt_call_clo"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          ["xfn_lam_8702", 0n, 80n, true, [[0n, "xfn_lam_8702"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    cons(
      "air-mir-neg-w87-sclo-pass-value",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_3",
            0n,
            80n,
            true,
            [[0n, "xfn_w87c_3"], [15n, 7n, "xclo_lam_t_8703"], [11n, 7n, 4n], [7n, "xfn_w87c_3b"]]
          ],
          [
            "xfn_w87c_3b",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_3b"],
              [14n, 11n, 7n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [1n, 10n, 7n],
              [2n, 11n, 10n, 4n],
              [60n, 11n],
              [0n, ".Lw87x"],
              [21n]
            ]
          ],
          ["xfn_lam_8703", 0n, 80n, true, [[0n, "xfn_lam_8703"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    cons(
      "air-mir-neg-w87-sclo-direct-env",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_4",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_4"],
              [15n, 10n, "xclo_w87c_4"],
              [11n, 10n, 4n],
              [14n, 11n, 10n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [7n, "xfn_lam_8704"],
              [0n, ".Lw87x"],
              [21n]
            ]
          ],
          ["xfn_lam_8704", 0n, 80n, true, [[0n, "xfn_lam_8704"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    cons(
      "air-mir-neg-w87-sclo-back-edge",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_5",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_5"],
              [14n, 11n, 7n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [1n, 10n, 7n],
              [2n, 11n, 10n, 4n],
              [60n, 11n],
              [0n, ".Lw87x"],
              [21n]
            ]
          ],
          [
            "xfn_lam_8705",
            0n,
            80n,
            true,
            [
              [0n, "xfn_lam_8705"],
              [2n, 0n, 10n, 36n],
              [10n, 0n, 0n],
              [5n, "e", ".Lw87q"],
              [15n, 10n, "xclo_w87c_5"],
              [11n, 10n, 4n],
              [14n, 11n, 10n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87q"],
              [7n, "xfn_lam_8705"],
              [0n, ".Lw87q"],
              [21n]
            ]
          ]
        ]
      ]
    ),
    cons(
      "air-mir-neg-w87-sclo-tailguard-entry",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_6",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_6"],
              [15n, 10n, "xclo_w87c_6"],
              [11n, 10n, 4n],
              [14n, 11n, 10n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [15n, 11n, "xfn_lam_8706"],
              [4n, 0n, 1n],
              [7n, "rt_tail_guard"],
              [0n, ".Lw87x"],
              [21n]
            ]
          ],
          ["xfn_lam_8706", 0n, 80n, true, [[0n, "xfn_lam_8706"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    cons(
      "air-mir-neg-w87-sclo-spill-env",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_7",
            1n,
            80n,
            true,
            [
              [0n, "xfn_w87c_7"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [12n, 4n, 8n],
              [15n, 7n, "xclo_w87c_7"],
              [11n, 7n, 4n],
              [3n, 5n, -16n, 7n],
              [2n, 10n, 5n, -16n],
              [14n, 11n, 10n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [9n, "xfn_lam_8707"],
              [0n, ".Lw87x"],
              [142n, 5n, -16n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          ["xfn_lam_8707", 0n, 80n, true, [[0n, "xfn_lam_8707"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    cons(
      "air-mir-neg-w87-sclo-cmov-env",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_8",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_8"],
              [15n, 6n, "xclo_w87c_8"],
              [11n, 6n, 4n],
              [10n, 1n, 0n],
              [76n, "e", 7n, 6n],
              [14n, 11n, 7n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [1n, 10n, 7n],
              [7n, "xfn_lam_8708"],
              [0n, ".Lw87x"],
              [21n]
            ]
          ],
          ["xfn_lam_8708", 0n, 80n, true, [[0n, "xfn_lam_8708"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    xavAmirNeg(
      "air-mir-neg-w87-sclo-undefined",
      "xfn_w87c_9",
      0n,
      true,
      [0n, "xfn_w87c_9"],
      [15n, 7n, "xclo_lam_t_8709"],
      [11n, 7n, 4n],
      [14n, 11n, 7n, -4n],
      [13n, 11n, 7n],
      [5n, "ne", ".Lw87x"],
      [1n, 10n, 7n],
      [2n, 11n, 10n, 4n],
      [60n, 11n],
      [0n, ".Lw87x"],
      [21n]
    ),
    cons(
      "air-mir-neg-w87-sclo-toplevel-reader",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_10",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_10"],
              [15n, 7n, "xclo_w87c_10r"],
              [11n, 7n, 4n],
              [14n, 11n, 7n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [1n, 10n, 7n],
              [2n, 11n, 10n, 4n],
              [60n, 11n],
              [0n, ".Lw87x"],
              [21n]
            ]
          ],
          ["xfn_w87c_10r", 0n, 80n, true, [[0n, "xfn_w87c_10r"], [2n, 0n, 10n, 36n], [21n]]],
          [
            "xfn_w87c_10p",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_10p"],
              [14n, 11n, 7n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87y"],
              [1n, 10n, 7n],
              [7n, "xfn_w87c_10r"],
              [0n, ".Lw87y"],
              [21n]
            ]
          ]
        ]
      ]
    ),
    cons(
      "air-mir-neg-w87-sclo-objpfx-lambda",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_11",
            0n,
            80n,
            true,
            [[0n, "xfn_w87c_11"], [15n, 7n, "o5a1_xclo_lam_f2_8711"], [11n, 7n, 4n], [7n, "xfn_w87c_3b"]]
          ],
          [
            "xfn_w87c_3b",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_3b"],
              [14n, 11n, 7n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [1n, 10n, 7n],
              [2n, 11n, 10n, 4n],
              [60n, 11n],
              [0n, ".Lw87x"],
              [21n]
            ]
          ]
        ]
      ]
    ),
    cons(
      "air-mir-neg-w87-sclo-forwarding-reader",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_w87c_12",
            0n,
            80n,
            true,
            [
              [0n, "xfn_w87c_12"],
              [15n, 7n, "xclo_lam_t_8712"],
              [11n, 7n, 4n],
              [14n, 11n, 7n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw87x"],
              [1n, 10n, 7n],
              [2n, 11n, 10n, 4n],
              [60n, 11n],
              [0n, ".Lw87x"],
              [21n]
            ]
          ],
          ["xfn_lam_8712", 0n, 80n, true, [[0n, "xfn_lam_8712"], [7n, "xfn_lam_8713"]]],
          ["xfn_lam_8713", 0n, 80n, true, [[0n, "xfn_lam_8713"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    )
  ];
}

/**
 * Negative MIR tests 986..997 (R85 / R85b / R85c / R85d): cross-unit exported entries (`xfn:*`), XAO top-level entries
 * (`xfn_xa_top_*`), and bare whole-program top-level functions (`xfn_*` outside `xfn_lam_*`) may never read r10 on
 * entry even when grounded locally; mid-function `xfn_*`/`xfn:*` label definitions are forbidden; Tier A `lea-rip`
 * refuses undefined non-exported code labels; and every `<pfx>xclo_lam_*` static closure record is unit-private.
 */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup47() {
  return [
    cons(
      "air-mir-neg-r85-ext-xfn-colon-reader",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          ["xfn:r85g1", 0n, 80n, true, [[0n, "xfn:r85g1"], [15n, 11n, "xfn:r85e1"], [21n]]],
          ["xfn:r85e1", 0n, 80n, true, [[0n, "xfn:r85e1"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    cons(
      "air-mir-neg-r85-ext-xfn-colon-fwd",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          ["xfn:r85g2", 0n, 80n, true, [[0n, "xfn:r85g2"], [15n, 11n, "xfn:r85e2"], [21n]]],
          ["xfn:r85e2", 0n, 80n, true, [[0n, "xfn:r85e2"], [7n, "xfn_lam_8502"]]],
          ["xfn_lam_8502", 0n, 80n, true, [[0n, "xfn_lam_8502"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    xavAmirNeg(
      "air-mir-neg-r85b-lrip-bare-xfn",
      "xfn_r85b1",
      0n,
      true,
      [0n, "xfn_r85b1"],
      [4n, 10n, 42n],
      [15n, 11n, "xfn_evil"],
      [60n, 11n]
    ),
    xavAmirNeg(
      "air-mir-neg-r85b-lrip-lam",
      "xfn_r85b2",
      0n,
      true,
      [0n, "xfn_r85b2"],
      [4n, 10n, 42n],
      [15n, 11n, "xfn_lam_77"],
      [60n, 11n]
    ),
    xavAmirNeg(
      "air-mir-neg-r85b-lrip-pfxlam",
      "xfn_r85b3",
      0n,
      true,
      [0n, "xfn_r85b3"],
      [4n, 10n, 42n],
      [15n, 11n, "o5a1_xfn_lam_77"],
      [60n, 11n]
    ),
    xavAmirNeg(
      "air-mir-neg-r85b-lrip-dash-pfx",
      "xfn_r85b4",
      0n,
      true,
      [0n, "xfn_r85b4"],
      [4n, 10n, 42n],
      [15n, 11n, "o-5_xfn:evil"],
      [60n, 11n]
    ),
    xavAmirNeg(
      "air-mir-neg-r85b-sclo-pfxlam-noncanon",
      "xfn_r85b5",
      0n,
      true,
      [0n, "xfn_r85b5"],
      [15n, 0n, "o5a1_xclo_lam_foo"],
      [11n, 0n, 4n],
      [21n]
    ),
    cons(
      "air-mir-neg-r85c-mid-xfn-colon-lbl",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn:r85cg",
            0n,
            80n,
            true,
            [
              [0n, "xfn:r85cg"],
              [14n, 11n, 7n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lr85x"],
              [1n, 10n, 7n],
              [0n, "xfn:mid"],
              [2n, 0n, 10n, 36n],
              [0n, ".Lr85x"],
              [21n]
            ]
          ]
        ]
      ]
    ),
    xavAmirNeg(
      "air-mir-neg-r85c-mid-xfn-pfx-lbl",
      "xfn_r85c2",
      0n,
      true,
      [0n, "xfn_r85c2"],
      [0n, "o5a1_xfn_mid"],
      [21n]
    ),
    cons(
      "air-mir-neg-r85c-xaotop-reader",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          ["xfn_r85c3", 0n, 80n, true, [[0n, "xfn_r85c3"], [15n, 11n, "xfn_xa_top_o9c3_"], [21n]]],
          ["xfn_xa_top_o9c3_", 0n, 80n, true, [[0n, "xfn_xa_top_o9c3_"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    cons(
      "air-mir-neg-r85d-wp-top-reader",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          ["xfn_r85d1", 0n, 80n, true, [[0n, "xfn_r85d1"], [15n, 11n, "xfn_r85d1e"], [21n]]],
          ["xfn_r85d1e", 0n, 80n, true, [[0n, "xfn_r85d1e"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    ),
    cons(
      "air-mir-neg-r85d-wp-top-fwd",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          ["xfn_r85d2", 0n, 80n, true, [[0n, "xfn_r85d2"], [15n, 11n, "xfn_r85d2e"], [21n]]],
          ["xfn_r85d2e", 0n, 80n, true, [[0n, "xfn_r85d2e"], [7n, "xfn_lam_85d2"]]],
          ["xfn_lam_85d2", 0n, 80n, true, [[0n, "xfn_lam_85d2"], [2n, 0n, 10n, 36n], [21n]]]
        ]
      ]
    )
  ];
}

/**
 * W9-3 negative case `name`: a framed function `fname` that allocates a heap closure for `code` with `nenv` captured
 * slots (rt_alloc_clo), guards it, makes it the environment r10 (rdi no longer the code address) and then runs
 * `tail` (the transfer under test, from instruction 15), plus the extra function entries `more`.
 */
// local
/** @param {string} name @param {string} fname @param {string} code @param {bigint} nenv @param {readonly unknown[]} tail_2 @param {readonly unknown[]} more @returns {readonly unknown[]} */
function xavW93Heap(name, fname, code, nenv, tail_2, more) {
  return cons(
    name,
    [
      sym("xa-air-mir-dump"),
      "neg",
      null,
      null,
      cons(
        [
          fname,
          0n,
          80n,
          true,
          append(
            [
              [0n, fname],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [15n, 7n, code],
              [4n, 6n, 8n],
              [4n, 2n, nenv],
              [4n, 1n, 7n],
              [9n, "rt_alloc_clo"],
              [14n, 11n, 0n, -4n],
              [13n, 11n, 7n],
              [5n, "ne", ".Lw93x"],
              [1n, 10n, 0n],
              [4n, 7n, 8n]
            ],
            append(tail_2, [[0n, ".Lw93x"], [1n, 4n, 5n], [19n, 5n], [21n]])
          )
        ],
        more
      )
    ]
  );
}

/** W9-3 fixture: the unframed function entry `fname` whose body is `insts` after its entry label. */
// local
/** @param {string} fname @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavW93Fn(fname, insts) {
  return [fname, 0n, 80n, true, cons([0n, fname], insts)];
}

/**
 * W9-3 closure body `fname` that copies its environment r10 into rsi (as compiled lambdas do), loads its first
 * captured slot as a closure, calls it after an arity-`k` guard and dereferences the call result: rsi is an argument
 * of that call (and the result may be the environment) only when `k` is at least 2 (xav-amir-clo-arity-mask).
 */
// local
/** @param {string} fname @param {bigint} k @returns {readonly unknown[]} */
function xavW93CloReader(fname, k) {
  return xavW93Fn(fname, [
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 8n],
    [1n, 6n, 10n],
    [2n, 0n, 10n, 36n],
    [14n, 11n, 0n, -4n],
    [13n, 11n, 7n],
    [5n, "ne", ".Lw93q"],
    [2n, 11n, 0n, 12n],
    [10n, 11n, k],
    [5n, "ne", ".Lw93q"],
    [1n, 10n, 0n],
    [1n, 7n, 0n],
    [2n, 11n, 0n, 4n],
    [59n, 11n],
    [2n, 1n, 0n, 7n],
    [0n, ".Lw93q"],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ]);
}

/**
 * Negative suite group 48 (W9-3): a closure body that reads r10 on entry is entered only through the code word of its
 * own closure (or by itself with its unmodified entry r10): another function's guarded heap closure, a static record
 * laundered through a call return or the heap, and a jump back with another closure are refused.
 */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup48() {
  return [
    xavW93Heap("air-mir-neg-w93-heap-other-direct-jmp", "xfn_w93c_1", "xfn_lam_9301o", 0n, [[1n, 4n, 5n], [19n, 5n], [7n, "xfn_lam_9301"]], [
      xavW93Fn("xfn_lam_9301o", [[4n, 0n, 7n], [21n]]),
      xavW93Fn("xfn_lam_9301", [[2n, 0n, 10n, 36n], [21n]])
    ]),
    xavW93Heap("air-mir-neg-w93-heap-other-direct-call", "xfn_w93c_2", "xfn_lam_9302o", 0n, [[9n, "xfn_lam_9302"]], [
      xavW93Fn("xfn_lam_9302o", [[4n, 0n, 7n], [21n]]),
      xavW93Fn("xfn_lam_9302", [[2n, 0n, 10n, 36n], [21n]])
    ]),
    xavW93Heap("air-mir-neg-w93-heap-other-tailguard-entry", "xfn_w93c_3", "xfn_lam_9303o", 0n, [[1n, 4n, 5n], [19n, 5n], [15n, 11n, "xfn_lam_9303"], [4n, 0n, 1n], [7n, "rt_tail_guard"]], [
      xavW93Fn("xfn_lam_9303o", [[4n, 0n, 7n], [21n]]),
      xavW93Fn("xfn_lam_9303", [[2n, 0n, 10n, 36n], [21n]])
    ]),
    xavW93Heap("air-mir-neg-w93-heap-other-callr-entry", "xfn_w93c_4", "xfn_lam_9304o", 0n, [[15n, 11n, "xfn_lam_9304"], [59n, 11n]], [
      xavW93Fn("xfn_lam_9304o", [[4n, 0n, 7n], [21n]]),
      xavW93Fn("xfn_lam_9304", [[2n, 0n, 10n, 36n], [21n]])
    ]),
    xavW93Heap("air-mir-neg-w93-heap-other-jcc", "xfn_w93c_5", "xfn_lam_9305o", 0n, [[1n, 4n, 5n], [19n, 5n], [10n, 7n, 0n], [5n, "e", "xfn_lam_9305"], [21n]], [
      xavW93Fn("xfn_lam_9305o", [[4n, 0n, 7n], [21n]]),
      xavW93Fn("xfn_lam_9305", [[2n, 0n, 10n, 36n], [21n]])
    ]),
    cons(
      "air-mir-neg-w93-param-direct-jmp",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_w93c_6", [
            [14n, 11n, 7n, -4n],
            [13n, 11n, 7n],
            [5n, "ne", ".Lw93x"],
            [1n, 10n, 7n],
            [7n, "xfn_lam_9306"],
            [0n, ".Lw93x"],
            [21n]
          ]),
          xavW93Fn("xfn_lam_9306", [[2n, 0n, 10n, 36n], [21n]])
        ]
      ]
    ),
    cons(
      "air-mir-neg-w93-launder-call-return",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_w93c_7", [
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [9n, "xfn_w93c_7r"],
            [14n, 11n, 0n, -4n],
            [13n, 11n, 7n],
            [5n, "ne", ".Lw93x"],
            [1n, 10n, 0n],
            [9n, "xfn_lam_9307"],
            [0n, ".Lw93x"],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]),
          xavW93Fn("xfn_w93c_7r", [[15n, 0n, "xclo_w93c_7r"], [11n, 0n, 4n], [21n]]),
          xavW93Fn("xfn_lam_9307", [[2n, 0n, 10n, 36n], [21n]])
        ]
      ]
    ),
    cons(
      "air-mir-neg-w93-launder-heap-store",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_w93c_8", [
            [15n, 0n, "xclo_w93c_8"],
            [11n, 0n, 4n],
            [3n, 7n, 7n, 0n],
            [2n, 1n, 7n, 7n],
            [14n, 11n, 1n, -4n],
            [13n, 11n, 7n],
            [5n, "ne", ".Lw93x"],
            [1n, 10n, 1n],
            [7n, "xfn_lam_9308"],
            [0n, ".Lw93x"],
            [21n]
          ]),
          xavW93Fn("xfn_lam_9308", [[2n, 0n, 10n, 36n], [21n]])
        ]
      ]
    ),
    cons(
      "air-mir-neg-w93-back-edge-other-closure",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_lam_9309", [
            [2n, 0n, 10n, 36n],
            [14n, 11n, 6n, -4n],
            [13n, 11n, 7n],
            [5n, "ne", ".Lw93q"],
            [1n, 10n, 6n],
            [7n, "xfn_lam_9309"],
            [0n, ".Lw93q"],
            [21n]
          ])
        ]
      ]
    ),
    cons(
      "air-mir-neg-w93-self-call-other-closure",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_lam_9310", [
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [2n, 0n, 10n, 36n],
            [14n, 11n, 6n, -4n],
            [13n, 11n, 7n],
            [5n, "ne", ".Lw93q"],
            [1n, 10n, 6n],
            [9n, "xfn_lam_9310"],
            [0n, ".Lw93q"],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ])
        ]
      ]
    ),
    cons(
      "air-mir-neg-w93-self-tailguard-other-closure",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_lam_9311", [
            [2n, 0n, 10n, 36n],
            [14n, 11n, 6n, -4n],
            [13n, 11n, 7n],
            [5n, "ne", ".Lw93q"],
            [1n, 10n, 6n],
            [15n, 11n, "xfn_lam_9311"],
            [4n, 0n, 1n],
            [7n, "rt_tail_guard"],
            [0n, ".Lw93q"],
            [21n]
          ])
        ]
      ]
    ),
    xavW93Heap("air-mir-neg-w93-alloc-short", "xfn_w93c_12", "xfn_lam_9312", 1n, [[2n, 11n, 10n, 4n], [59n, 11n]], [xavW93Fn("xfn_lam_9312", [[2n, 0n, 10n, 44n], [21n]])]),
    xavW93Heap("air-mir-neg-w93-alloc-zero", "xfn_w93c_13", "xfn_lam_9313", 0n, [[2n, 11n, 10n, 4n], [59n, 11n]], [xavW93Fn("xfn_lam_9313", [[2n, 0n, 10n, 36n], [21n]])]),
    cons(
      "air-mir-neg-w93-alloc-nonconst-nenv",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_w93c_14", [
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [15n, 7n, "xfn_lam_9314"],
            [1n, 2n, 6n],
            [4n, 6n, 8n],
            [4n, 1n, 7n],
            [9n, "rt_alloc_clo"],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]),
          xavW93Fn("xfn_lam_9314", [[2n, 0n, 10n, 36n], [21n]])
        ]
      ]
    ),
    xavW93Heap("air-mir-neg-w93-alloc-indexed-env", "xfn_w93c_15", "xfn_lam_9315", 8n, [[2n, 11n, 10n, 4n], [59n, 11n]], [xavW93Fn("xfn_lam_9315", [[4n, 1n, 0n], [44n, 0n, 10n, 1n], [21n]])]),
    xavW93Heap("air-mir-neg-w93-alloc-env-escape", "xfn_w93c_16", "xfn_lam_9316", 8n, [[2n, 11n, 10n, 4n], [59n, 11n]], [xavW93Fn("xfn_lam_9316", [[3n, 7n, 7n, 10n], [2n, 0n, 10n, 36n], [21n]])]),
    xavW93Heap("air-mir-neg-w93-alloc-env-launder-call", "xfn_w93c_17", "xfn_lam_9317", 8n, [[2n, 11n, 10n, 4n], [59n, 11n]], [
      xavW93Fn("xfn_lam_9317", [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 8n],
        [1n, 7n, 10n],
        [9n, "xfn_w93c_17i"],
        [2n, 0n, 0n, 44n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      xavW93Fn("xfn_w93c_17i", [[1n, 0n, 7n], [21n]])
    ]),
    xavW93Heap("air-mir-neg-w93-alloc-derived-offset", "xfn_w93c_18", "xfn_lam_9318", 1n, [[2n, 11n, 10n, 4n], [59n, 11n]], [xavW93Fn("xfn_lam_9318", [[14n, 0n, 10n, 8n], [2n, 1n, 0n, 36n], [21n]])]),
    xavW93Heap("air-mir-neg-w93-alloc-copy-read", "xfn_w93c_19", "xfn_lam_9319", 2n, [[2n, 11n, 10n, 4n], [59n, 11n]], [xavW93Fn("xfn_lam_9319", [[1n, 1n, 10n], [2n, 0n, 1n, 52n], [21n]])]),
    xavW93Heap("air-mir-neg-w93-alloc-loop-pointer", "xfn_w93c_20", "xfn_lam_9320", 8n, [[2n, 11n, 10n, 4n], [59n, 11n]], [
      xavW93Fn("xfn_lam_9320", [
        [14n, 0n, 10n, 36n],
        [0n, ".Lw93l"],
        [2n, 1n, 0n, 0n],
        [11n, 0n, 8n],
        [10n, 1n, 7n],
        [5n, "ne", ".Lw93l"],
        [21n]
      ])
    ]),
    xavW93Heap("air-mir-neg-w93-alloc-undefined", "xfn_w93c_21", "xfn_lam_9321", 8n, [[2n, 11n, 10n, 4n], [59n, 11n]], null),
    cons(
      "air-mir-neg-w93-alloc-tail-short",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_w93c_22", [[15n, 7n, "xfn_lam_9322"], [4n, 6n, 8n], [4n, 2n, 0n], [4n, 1n, 7n], [7n, "rt_alloc_clo"]]),
          xavW93Fn("xfn_lam_9322", [[2n, 0n, 10n, 36n], [21n]])
        ]
      ]
    ),
    xavW93Heap("air-mir-neg-w93-alloc-env-closure-arg", "xfn_w93c_23", "xfn_lam_9323", 8n, [[2n, 11n, 10n, 4n], [59n, 11n]], [xavW93CloReader("xfn_lam_9323", 2n)]),
    xavW93Heap("air-mir-neg-w93-alloc-env-self-store", "xfn_w93c_24", "xfn_lam_9324", 1n, [[2n, 11n, 10n, 4n], [59n, 11n]], [xavW93Fn("xfn_lam_9324", [[3n, 10n, 36n, 10n], [2n, 1n, 10n, 36n], [2n, 0n, 1n, 44n], [21n]])]),
    xavW93Heap("air-mir-neg-w93-alloc-env-copy-self-store", "xfn_w93c_25", "xfn_lam_9325", 1n, [[2n, 11n, 10n, 4n], [59n, 11n]], [xavW93Fn("xfn_lam_9325", [[1n, 0n, 10n], [3n, 0n, 36n, 0n], [2n, 1n, 10n, 36n], [2n, 0n, 1n, 44n], [21n]])]),
    cons(
      "air-mir-neg-w93-alloc-arity-short",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_w93c_26", [
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [15n, 7n, "xfn_lam_9326"],
            [4n, 6n, 1n],
            [4n, 2n, 0n],
            [4n, 1n, 7n],
            [9n, "rt_alloc_clo"],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]),
          xavW93Fn("xfn_lam_9326", [[1n, 0n, 6n], [21n]])
        ]
      ]
    ),
    cons(
      "air-mir-neg-w93-alloc-arity-nonconst",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          xavW93Fn("xfn_w93c_27", [
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [15n, 7n, "xfn_lam_9327"],
            [1n, 6n, 2n],
            [4n, 2n, 0n],
            [4n, 1n, 7n],
            [9n, "rt_alloc_clo"],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]),
          xavW93Fn("xfn_lam_9327", [[1n, 0n, 7n], [21n]])
        ]
      ]
    ),
    xavW93Heap("air-mir-neg-w93-head-only-reader-callr-entry", "xfn_w93c_28", "xfn_lam_9328o", 0n, [[15n, 11n, "xfn_lam_9328"], [59n, 11n]], [
      xavW93Fn("xfn_lam_9328o", [[4n, 0n, 7n], [21n]]),
      xavW93Fn("xfn_lam_9328", [[2n, 0n, 10n, 4n], [21n]])
    ])
  ];
}

/**
 * Negative suite group 49 (R86), cases 1014..1020: a fixnum guard right after spilling the tested register,
 * `(3 5 off tr) (13 tr 7) (5|6 ..)`, proves only that spill slot (xav-fx-guard-slot) and only on the ZF=1 edge; a
 * spilled nil (`'nfx`) left unproven reloads as a pointer, so `sub 8` forges a raw word, and a raw spill stays raw.
 * A zero-extended setcc, `(140 cc r) (141 r) (5|6 ..)`, proves r = 0 only on the edge where cc is false
 * (xav-zero-guard-shape).
 */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup49() {
  return [
    xavAmirNeg(
      "air-mir-neg-r86-fx-guard-spill-other-reg",
      "xfn_r86n1",
      2n,
      true,
      [0n, "xfn_r86n1"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 7n],
      [1n, 2n, 7n],
      [3n, 5n, -56n, 1n],
      [13n, 2n, 7n],
      [5n, "ne", 9n],
      [2n, 0n, 5n, -56n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r86-fx-guard-spill-other-slot",
      "xfn_r86n2",
      2n,
      true,
      [0n, "xfn_r86n2"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 7n],
      [3n, 5n, -64n, 1n],
      [1n, 2n, 7n],
      [3n, 5n, -56n, 2n],
      [13n, 2n, 7n],
      [5n, "ne", 9n],
      [2n, 0n, 5n, -64n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r86-fx-guard-spill-raw-slot",
      "xfn_r86n3",
      2n,
      true,
      [0n, "xfn_r86n3"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [1n, 1n, 7n],
      [4n, 11n, 3n],
      [37n, 1n, 11n],
      [3n, 5n, -56n, 1n],
      [13n, 1n, 7n],
      [5n, "ne", 9n],
      [2n, 0n, 5n, -56n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r86-fx-guard-spill-polarity",
      "xfn_r86n4",
      2n,
      true,
      [0n, "xfn_r86n4"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [4n, 1n, 7n],
      [3n, 5n, -56n, 1n],
      [13n, 1n, 7n],
      [5n, "ne", 1n],
      [7n, 9n],
      [0n, 1n],
      [2n, 0n, 5n, -56n],
      [12n, 0n, 8n],
      [3n, 5n, -24n, 0n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r86-setcc-zero-polarity",
      "xfn_r86n5",
      2n,
      true,
      [0n, "xfn_r86n5"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [10n, 7n, 7n],
      [140n, "e", 6n],
      [141n, 6n],
      [5n, "e", 1n],
      [7n, 9n],
      [0n, 1n],
      [3n, 5n, -24n, 6n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r86-setcc-zero-other-reg",
      "xfn_r86n6",
      2n,
      true,
      [0n, "xfn_r86n6"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [10n, 7n, 7n],
      [140n, "e", 6n],
      [141n, 2n],
      [5n, "e", 9n],
      [3n, 5n, -24n, 6n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r86-setcc-zero-no-movzx",
      "xfn_r86n7",
      2n,
      true,
      [0n, "xfn_r86n7"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 2n],
      [18n, 3n],
      [20n, 7n],
      [12n, 4n, 64n],
      [10n, 7n, 7n],
      [140n, "e", 6n],
      [5n, "e", 9n],
      [3n, 5n, -24n, 6n],
      [9n, "rt_b_cons"],
      [0n, 9n],
      [2n, 3n, 5n, -16n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/**
 * Group 50 of fault-injected MIR negative tests: the SIB vector moves 210 (load) / 211 (store) keep the shape, index,
 * scale and kind rules of the scalar SIB forms, never move a frame, thread-context, code-label or jump-table word into
 * an XMM register, and never store through a frame or thread-context base or index.
 */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup50() {
  return [
    xavAmirNeg(
      "air-mir-neg-sibvec-rsp-index",
      "xfn_sibvec_1021",
      0n,
      true,
      [0n, "xfn_sibvec_1021"],
      [1n, 0n, 7n],
      [210n, 0n, 7n, 4n, 0n, 0n, 0n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-sibvec-st-rsp-index",
      "xfn_sibvec_1022",
      0n,
      true,
      [0n, "xfn_sibvec_1022"],
      [1n, 0n, 7n],
      [211n, 7n, 4n, 0n, 0n, 0n, 1n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-sibvec-kind",
      "xfn_sibvec_1023",
      0n,
      true,
      [0n, "xfn_sibvec_1023"],
      [1n, 0n, 7n],
      [210n, 0n, 7n, 6n, 0n, 0n, 4n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-sibvec-scale",
      "xfn_sibvec_1024",
      0n,
      true,
      [0n, "xfn_sibvec_1024"],
      [1n, 0n, 7n],
      [211n, 7n, 6n, 0n, 0n, 4n, 0n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-sibvec-arity",
      "xfn_sibvec_1025",
      0n,
      true,
      [0n, "xfn_sibvec_1025"],
      [1n, 0n, 7n],
      [210n, 0n, 7n, 6n, 0n, 0n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-sibvec-float-kind",
      "xfn_sibvec_1026",
      0n,
      true,
      [0n, "xfn_sibvec_1026"],
      [1n, 0n, 7n],
      [211n, 7n, 6n, 0n, 0n, 0n, 1.5],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-sibvec-handler-xmm",
      "xfn_sibvec_1027",
      0n,
      true,
      [0n, "xfn_sibvec_1027"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [70n, 1n, 208n],
      [10n, 1n, 0n],
      [5n, "e", 9n],
      [14n, 2n, 1n, 32n],
      [70n, 0n, 0n],
      [11n, 0n, 63392n],
      [22n, 2n, 0n],
      [5n, "ae", "rt_err_catch_depth"],
      [7n, 11n],
      [0n, 9n],
      [70n, 2n, 0n],
      [11n, 2n, 8704n],
      [0n, 11n],
      [3n, 2n, 0n, 1n],
      [3n, 2n, 8n, 5n],
      [3n, 2n, 16n, 4n],
      [15n, 0n, 12n],
      [3n, 2n, 24n, 0n],
      [71n, 208n, 2n],
      [70n, 1n, 208n],
      [4n, 6n, 0n],
      [210n, 15n, 1n, 6n, 24n, 0n, 0n],
      [80n, 11n, 15n],
      [4n, 2n, 7n],
      [4n, 1n, 7n],
      [1n, 0n, 5n],
      [59n, 11n],
      [70n, 11n, 208n],
      [2n, 11n, 11n, 0n],
      [71n, 208n, 11n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n],
      [0n, 12n],
      [4n, 6n, 7n],
      [3n, 0n, 8n, 6n],
      [9n, "rt_type_err"]
    ),
    xavAmirNeg(
      "air-mir-neg-sibvec-frame-xmm",
      "xfn_sibvec_1028",
      0n,
      true,
      [0n, "xfn_sibvec_1028"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [70n, 1n, 208n],
      [10n, 1n, 0n],
      [5n, "e", 9n],
      [14n, 2n, 1n, 32n],
      [70n, 0n, 0n],
      [11n, 0n, 63392n],
      [22n, 2n, 0n],
      [5n, "ae", "rt_err_catch_depth"],
      [7n, 11n],
      [0n, 9n],
      [70n, 2n, 0n],
      [11n, 2n, 8704n],
      [0n, 11n],
      [3n, 2n, 0n, 1n],
      [3n, 2n, 8n, 5n],
      [3n, 2n, 16n, 4n],
      [15n, 0n, 12n],
      [3n, 2n, 24n, 0n],
      [71n, 208n, 2n],
      [70n, 1n, 208n],
      [4n, 6n, 0n],
      [210n, 15n, 1n, 6n, 8n, 0n, 1n],
      [80n, 10n, 15n],
      [3n, 10n, 8n, 6n],
      [70n, 11n, 208n],
      [2n, 11n, 11n, 0n],
      [71n, 208n, 11n],
      [4n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n],
      [0n, 12n],
      [9n, "rt_type_err"]
    ),
    xavAmirNegJtbl("air-mir-neg-sibvec-jtbl-xmm", "xfn_sibvec_1029", 0n, true, [["xjtbl_1029", "xjta_1029"]], [0n, "xfn_sibvec_1029"], [18n, 5n], [1n, 5n, 4n], [20n, 0n], [4n, 1n, 0n], [15n, 10n, "xjtbl_1029"], [210n, 0n, 10n, 1n, 0n, 0n, 0n], [80n, 11n, 0n], [4n, 10n, 7n], [1n, 0n, 5n], [59n, 11n], [4n, 1n, 0n], [10n, 1n, 1n], [5n, "ae", "rt_type_err"], [15n, 10n, "xjtbl_1029"], [44n, 11n, 10n, 1n], [60n, 11n], [0n, "xjta_1029"], [4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg(
      "air-mir-neg-sibvec-frame-base-store",
      "xfn_sibvec_1030",
      0n,
      true,
      [0n, "xfn_sibvec_1030"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 56n],
      [1n, 1n, 5n],
      [211n, 1n, 2n, 7n, 0n, 0n, 0n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-sibvec-frame-index-store",
      "xfn_sibvec_1031",
      0n,
      true,
      [0n, "xfn_sibvec_1031"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 56n],
      [1n, 2n, 5n],
      [211n, 1n, 2n, 7n, 16n, 0n, 1n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-sibvec-tc-store",
      "xfn_sibvec_1032",
      0n,
      true,
      [0n, "xfn_sibvec_1032"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [70n, 2n, 0n],
      [4n, 1n, 0n],
      [211n, 2n, 1n, 7n, 0n, 3n, 3n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    )
  ];
}

/**
 * Group 51 of fault-injected MIR negative tests: closure stack-slot spill/reload guards (`st-p`, pre-spill must-equality,
 * and guarded-register spill) never accept forged, aliased, partial-path, post-call, modified-reg, or unscanned slots.
 */
// local
/** @returns {readonly unknown[]} */
function xavAirNegGroup51() {
  return [
    xavAmirNeg(
      "air-mir-neg-r142-spill-and-guard-forged",
      "xfn_r142_1",
      1n,
      true,
      [0n, "xfn_r142_1"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [11n, 7n, 8n],
      [3n, 5n, -16n, 7n],
      [31n, 7n, 7n],
      [10n, 7n, 4n],
      [5n, "ne", ".Lr142x"],
      [2n, 10n, 5n, -16n],
      [2n, 11n, 10n, 4n],
      [59n, 11n],
      [0n, ".Lr142x"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r142-spill-and-guard-overwrite",
      "xfn_r142_2",
      1n,
      true,
      [0n, "xfn_r142_2"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [3n, 5n, -16n, 7n],
      [31n, 7n, 7n],
      [10n, 7n, 4n],
      [5n, "ne", ".Lr142x"],
      [11n, 6n, 8n],
      [3n, 5n, -16n, 6n],
      [2n, 10n, 5n, -16n],
      [2n, 11n, 10n, 4n],
      [59n, 11n],
      [0n, ".Lr142x"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r142-prespill-alias-clobber",
      "xfn_r142_3",
      1n,
      true,
      [0n, "xfn_r142_3"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [3n, 5n, -16n, 7n],
      [14n, 0n, 5n, -16n],
      [3n, 0n, 0n, 6n],
      [4n, 0n, 7n],
      [14n, 11n, 7n, -4n],
      [13n, 11n, 7n],
      [5n, "ne", ".Lr142x"],
      [1n, 7n, 6n],
      [2n, 10n, 5n, -16n],
      [2n, 11n, 10n, 4n],
      [59n, 11n],
      [0n, ".Lr142x"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r142-prespill-one-branch",
      "xfn_r142_4",
      1n,
      true,
      [0n, "xfn_r142_4"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [20n, 7n],
      [10n, 6n, 0n],
      [5n, "e", ".Lr142j"],
      [3n, 5n, -16n, 7n],
      [0n, ".Lr142j"],
      [14n, 11n, 7n, -4n],
      [13n, 11n, 7n],
      [5n, "ne", ".Lr142x"],
      [1n, 7n, 6n],
      [2n, 10n, 5n, -16n],
      [2n, 11n, 10n, 4n],
      [59n, 11n],
      [0n, ".Lr142x"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r142-prespill-after-call",
      "xfn_r142_5",
      1n,
      true,
      [0n, "xfn_r142_5"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [3n, 5n, -16n, 7n],
      [9n, "rt_b_car"],
      [1n, 7n, 0n],
      [14n, 11n, 7n, -4n],
      [13n, 11n, 7n],
      [5n, "ne", ".Lr142x"],
      [2n, 10n, 5n, -16n],
      [2n, 11n, 10n, 4n],
      [59n, 11n],
      [0n, ".Lr142x"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r142-prespill-reg-modified",
      "xfn_r142_6",
      1n,
      true,
      [0n, "xfn_r142_6"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [3n, 5n, -16n, 7n],
      [1n, 7n, 6n],
      [14n, 11n, 7n, -4n],
      [13n, 11n, 7n],
      [5n, "ne", ".Lr142x"],
      [2n, 10n, 5n, -16n],
      [2n, 11n, 10n, 4n],
      [59n, 11n],
      [0n, ".Lr142x"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r142-guard-spill-unscanned-gc",
      "xfn_r142_7",
      1n,
      true,
      [0n, "xfn_r142_7"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [20n, 7n],
      [12n, 4n, 16n],
      [14n, 11n, 7n, -4n],
      [13n, 11n, 7n],
      [5n, "ne", ".Lr142x"],
      [3n, 5n, -24n, 7n],
      [9n, "rt_b_cons"],
      [2n, 10n, 5n, -24n],
      [2n, 11n, 10n, 4n],
      [59n, 11n],
      [0n, ".Lr142x"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-d4a-in8-raw-root",
      "xfn_d4a_1",
      1n,
      true,
      [0n, "xfn_d4a_1"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [142n, 5n, -16n, 7n],
      [4n, 0n, 8n],
      [227n],
      [3n, 5n, -16n, 0n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-d4a-rdmsr-raw-root",
      "xfn_d4a_2",
      1n,
      true,
      [0n, "xfn_d4a_2"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [142n, 5n, -16n, 7n],
      [4n, 2n, 8n],
      [233n],
      [3n, 5n, -16n, 2n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-d4a-rdrand-raw-root",
      "xfn_d4a_3",
      1n,
      true,
      [0n, "xfn_d4a_3"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [142n, 5n, -16n, 7n],
      [4n, 0n, 8n],
      [235n, 0n],
      [3n, 5n, -16n, 0n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-div32-raw-root",
      "xfn_div32_1",
      1n,
      true,
      [0n, "xfn_div32_1"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [142n, 5n, -16n, 7n],
      [4n, 0n, 8n],
      [163n, 2n, 2n],
      [238n, 11n],
      [3n, 5n, -16n, 0n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-avx2-vinserti128-imm2",
      "xfn_avx2_1",
      0n,
      true,
      [0n, "xfn_avx2_1"],
      [257n, 0n, 1n, 2n, 2n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-avx2-vextracti128-imm2",
      "xfn_avx2_2",
      0n,
      true,
      [0n, "xfn_avx2_2"],
      [258n, 0n, 1n, 2n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-avx2-vpsrlq-imm256",
      "xfn_avx2_3",
      0n,
      true,
      [0n, "xfn_avx2_3"],
      [253n, 0n, 1n, 256n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-avx2-vmovq-frame-escape",
      "xfn_avx2_4",
      0n,
      true,
      [0n, "xfn_avx2_4"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [259n, 0n, 5n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-avx2-vmovq-raw-root",
      "xfn_avx2_5",
      1n,
      true,
      [0n, "xfn_avx2_5"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 8n],
      [142n, 5n, -16n, 7n],
      [4n, 0n, 8n],
      [260n, 0n, 1n],
      [3n, 5n, -16n, 0n],
      [9n, "rt_b_cons"],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-avx2-op264-oob",
      "xfn_avx2_6",
      0n,
      true,
      [0n, "xfn_avx2_6"],
      [273n, 0n, 1n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-roundsd-imm256",
      "xfn_rnd_imm",
      0n,
      true,
      [0n, "xfn_rnd_imm"],
      [262n, 0n, 1n, 256n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-vprolq-imm256",
      "xfn_vprol_imm",
      0n,
      true,
      [0n, "xfn_vprol_imm"],
      [265n, 0n, 1n, 256n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r16-op261-r12",
      "xfn_r16_op261",
      0n,
      true,
      [0n, "xfn_r16_op261"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 0n],
      [12n, 4n, 16n],
      [261n, 12n, 5n, -16n],
      [4n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-wr-slow-r10-fp",
      "xfn_wr_slow_fp",
      0n,
      true,
      [0n, "xfn_wr_slow_fp"],
      [1n, 10n, 5n],
      [9n, "rt_x64_wr_slow"],
      [4n, 0n, 7n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-wr-slow-r10-raw-ret",
      "xfn_wr_slow_raw",
      0n,
      true,
      [0n, "xfn_wr_slow_raw"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 16n],
      [1n, 10n, 7n],
      [9n, "rt_x64_wr_slow"],
      [3n, 5n, -24n, 10n],
      [4n, 7n, 16n],
      [9n, "rt_alloc"],
      [4n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-wr-slow-r11-dead",
      "xfn_wr_slow_r11",
      0n,
      true,
      [0n, "xfn_wr_slow_r11"],
      [18n, 5n],
      [1n, 5n, 4n],
      [20n, 1n],
      [12n, 4n, 16n],
      [1n, 11n, 7n],
      [1n, 10n, 7n],
      [9n, "rt_x64_wr_slow"],
      [3n, 5n, -24n, 11n],
      [4n, 7n, 16n],
      [9n, "rt_alloc"],
      [4n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-wr-slow-r10-uninit",
      "xfn_wr_slow_u",
      0n,
      true,
      [0n, "xfn_wr_slow_u"],
      [9n, "rt_x64_wr_slow"],
      [4n, 0n, 7n],
      [21n]
    ),
    cons(
      "air-neg-vpack-bad-ty",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("a"), sym("f64")], [sym("b"), sym("f64")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("a"), sym("f64")], [sym("b"), sym("f64")]],
            [
              sym("="),
              [sym("v"), [sym("v"), sym("i64"), 2n]],
              [sym("v.pack"), [sym("type"), [sym("v"), sym("i64"), 2n]], sym("a"), sym("b")]
            ],
            [sym("ret"), [sym("i"), 7n]]
          ]
        ]
      ]
    ),
    cons(
      "air-neg-vpackh-scalar",
      [
        sym("air-module"),
        sym("m"),
        [
          sym("func"),
          sym("f"),
          [[sym("a"), sym("f64")], [sym("b"), sym("f64")]],
          sym("->"),
          [sym("val")],
          [
            sym("block"),
            sym("entry"),
            [[sym("a"), sym("f64")], [sym("b"), sym("f64")]],
            [
              sym("="),
              [sym("v"), [sym("v"), sym("f64"), 2n]],
              [sym("v.packh"), [sym("type"), [sym("v"), sym("f64"), 2n]], sym("a"), sym("b")]
            ],
            [sym("ret"), [sym("i"), 7n]]
          ]
        ]
      ]
    ),
    xavAmirNeg(
      "air-mir-neg-r17-bt-je",
      "xfn_r17_bt1",
      0n,
      true,
      [0n, "xfn_r17_bt1"],
      [263n, 7n, 6n],
      [5n, "e", ".Lb"],
      [4n, 0n, 7n],
      [21n],
      [0n, ".Lb"],
      [4n, 0n, 15n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r17-bt-jne",
      "xfn_r17_bt2",
      0n,
      true,
      [0n, "xfn_r17_bt2"],
      [263n, 7n, 6n],
      [5n, "ne", ".Lb"],
      [4n, 0n, 7n],
      [21n],
      [0n, ".Lb"],
      [4n, 0n, 15n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r17-bt-jl",
      "xfn_r17_bt3",
      0n,
      true,
      [0n, "xfn_r17_bt3"],
      [263n, 7n, 6n],
      [5n, "l", ".Lb"],
      [4n, 0n, 7n],
      [21n],
      [0n, ".Lb"],
      [4n, 0n, 15n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r17-bt-cmove",
      "xfn_r17_bt4",
      0n,
      true,
      [0n, "xfn_r17_bt4"],
      [263n, 7n, 6n],
      [76n, "e", 0n, 7n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r17-bt-self-undef",
      "xfn_r17_bt5",
      0n,
      true,
      [0n, "xfn_r17_bt5"],
      [263n, 10n, 10n],
      [5n, "b", ".Lb"],
      [4n, 0n, 7n],
      [21n],
      [0n, ".Lb"],
      [4n, 0n, 15n],
      [21n]
    ),
    xavAmirNeg(
      "air-mir-neg-r17-bt-merge",
      "xfn_r17_bt6",
      0n,
      true,
      [0n, "xfn_r17_bt6"],
      [263n, 7n, 6n],
      [5n, "b", ".La"],
      [0n, ".La"],
      [5n, "e", ".Lx"],
      [4n, 0n, 7n],
      [21n],
      [0n, ".Lx"],
      [4n, 0n, 15n],
      [21n]
    )
  ];
}

/**
 * A two-function AArch64 MIR dump of the function entries of single-function dumps `d1` and `d2` (xav-a64-dump,
 * xav-a64-w6-catch-fn), verified in that order.
 */
// local
/** @param {readonly unknown[]} d1 @param {readonly unknown[]} d2 @returns {readonly unknown[]} */
function xavA64R159bDump2(d1, d2) {
  return [sym("xa-air-a64-mir-dump"), "a64-test", null, null, [head(nth(4n, d1)), head(nth(4n, d2))]];
}

/**
 * A thrower `tn` that runs `pre`, then delivers nil to rt_unwind_return, and a catcher `kn` (xav-a64-w6-catch-fn) that
 * calls it and runs `hnd` in its handler: whatever the thrower leaves in a caller-saved register reaches the handler.
 */
// local
/** @param {string} tn @param {readonly unknown[]} pre @param {string} kn @param {readonly unknown[]} hnd @returns {readonly unknown[]} */
function xavA64R159bThrow(tn, pre, kn, hnd) {
  return xavA64R159bDump2(xavA64Dump(
    tn,
    append(
      [[sym("lbl"), tn], [sym("stp-pre"), 29n, 30n, 31n, -2n], [sym("mov-rr"), 29n, 31n]],
      append(pre, [[sym("movz"), 0n, 7n, 0n], [sym("b"), "rt_unwind_return"]])
    )
  ), xavA64W6CatchFn(kn, [[sym("bl"), tn]], hnd));
}

/** A framed function that calls rt_b_car and then runs `body` before its epilogue. */
// local
/** @param {string} fname @param {readonly unknown[]} body @returns {readonly unknown[]} */
function xavA64R159bCallFn(fname, body) {
  return xavA64Dump(
    fname,
    append(
      [
        [sym("lbl"), fname],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n],
        [sym("bl"), "rt_b_car"]
      ],
      append(body, [[sym("mov-rr"), 31n, 29n], [sym("ldp-post"), 29n, 30n, 31n, 2n], [sym("ret")]])
    )
  );
}

/**
 * Negatives (R159b) on dead scratch: every x1..x25 is an unknown-offset pointer at a handler (rt_arena_unwind_to leaves
 * x28 + 61440 in x17, a thrower may leave x28 or its catcher's x29 in x8 and x11..x17), and x16/x17 are after a call (a
 * runtime routine may leave a TC pointer there). A dead x8 or x11..x17 may only be spilled whole to an own stack word,
 * whose reloads (whole, partial, pair or FP/SIMD) and copies stay dead.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR159bCases() {
  const un = "store through unknown-offset frame/TC pointer x";
  const es = "forbidden store escaping TC/frame/stack pointer to memory";
  return [
    [
      "a64-neg-r159b-x17-arena-tc",
      true,
      xavA64W6CatchFn(
        "xfn_r159b01",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("sub-i12"), 17n, 17n, 15n],
          [sym("movz"), 0n, 0n, 0n],
          [sym("str-x"), 0n, 17n, 320n],
          [sym("str-x"), 0n, 17n, 496n]
        ]
      ),
      ("xfn_r159b01@38: " + un + "17")
    ],
    [
      "a64-neg-r159b-twofn-tc-x8",
      true,
      xavA64R159bThrow("xfn_r159bt08", [[sym("mov-rr"), 8n, 28n]], "xfn_r159bk08", [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 8n, 496n]]),
      ("xfn_r159bk08@37: " + un + "8")
    ],
    [
      "a64-neg-r159b-twofn-tc-x11",
      true,
      xavA64R159bThrow("xfn_r159bt11", [[sym("mov-rr"), 11n, 28n]], "xfn_r159bk11", [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 11n, 320n]]),
      ("xfn_r159bk11@37: " + un + "11")
    ],
    [
      "a64-neg-r159b-twofn-tc-x12",
      true,
      xavA64R159bThrow("xfn_r159bt12", [[sym("mov-rr"), 12n, 28n]], "xfn_r159bk12", [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 12n, 496n]]),
      ("xfn_r159bk12@37: " + un + "12")
    ],
    [
      "a64-neg-r159b-twofn-tc-x13",
      true,
      xavA64R159bThrow("xfn_r159bt13", [[sym("mov-rr"), 13n, 28n]], "xfn_r159bk13", [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 13n, 496n]]),
      ("xfn_r159bk13@37: " + un + "13")
    ],
    [
      "a64-neg-r159b-twofn-tc-x14",
      true,
      xavA64R159bThrow("xfn_r159bt14", [[sym("mov-rr"), 14n, 28n]], "xfn_r159bk14", [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 14n, 496n]]),
      ("xfn_r159bk14@37: " + un + "14")
    ],
    [
      "a64-neg-r159b-twofn-tc-x15",
      true,
      xavA64R159bThrow("xfn_r159bt15", [[sym("mov-rr"), 15n, 28n]], "xfn_r159bk15", [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 15n, 496n]]),
      ("xfn_r159bk15@37: " + un + "15")
    ],
    [
      "a64-neg-r159b-twofn-tc-x17",
      true,
      xavA64R159bThrow("xfn_r159bt17", [[sym("mov-rr"), 17n, 28n]], "xfn_r159bk17", [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 17n, 496n]]),
      ("xfn_r159bk17@37: " + un + "17")
    ],
    [
      "a64-neg-r159b-twofn-fp-x11",
      true,
      xavA64R159bThrow("xfn_r159bt20", [[sym("ldr-x"), 11n, 29n, 0n]], "xfn_r159bk20", [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 11n, 8n]]),
      ("xfn_r159bk20@37: " + un + "11")
    ],
    [
      "a64-neg-r159b-spill-reload-use",
      true,
      xavA64W6CatchFn(
        "xfn_r159b02",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("stur-x"), 17n, 29n, -144n],
          [sym("ldur-x"), 17n, 29n, -144n],
          [sym("sub-i12"), 17n, 17n, 15n],
          [sym("movz"), 0n, 0n, 0n],
          [sym("str-x"), 0n, 17n, 320n]
        ]
      ),
      ("xfn_r159b02@40: " + un + "17")
    ],
    [
      "a64-neg-r159b-spill-partial-overwrite",
      true,
      xavA64W6CatchFn(
        "xfn_r159b03",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("stur-x"), 17n, 29n, -144n],
          [sym("movz"), 0n, 0n, 0n],
          [sym("stur-w"), 0n, 29n, -144n],
          [sym("ldur-x"), 17n, 29n, -144n],
          [sym("str-x"), 0n, 17n, 0n]
        ]
      ),
      ("xfn_r159b03@40: " + un + "17")
    ],
    [
      "a64-neg-r159b-spill-merge-reload",
      true,
      xavA64W6CatchFn(
        "xfn_r159b17",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("stur-x"), 17n, 29n, -144n],
          [sym("cbz"), 0n, ".Lm"],
          [sym("movz"), 1n, 0n, 0n],
          [sym("lbl"), ".Lm"],
          [sym("ldur-x"), 17n, 29n, -144n],
          [sym("movz"), 0n, 0n, 0n],
          [sym("str-x"), 0n, 17n, 320n]
        ]
      ),
      ("xfn_r159b17@42: " + un + "17")
    ],
    [
      "a64-neg-r159b-dead-overwritten-link",
      true,
      xavA64W6CatchFn(
        "xfn_r159b18",
        [[sym("bl"), "rt_b_car"]],
        [[sym("ldr-x"), 11n, 29n, 0n], [sym("stur-x"), 11n, 29n, -144n]]
      ),
      ("xfn_r159b18@37: " + es)
    ],
    [
      "a64-neg-r159b-spill-fp-reload",
      true,
      xavA64W6CatchFn(
        "xfn_r159b04",
        [[sym("bl"), "rt_b_car"]],
        [[sym("stur-x"), 17n, 29n, -144n], [sym("ldur-d"), 0n, 29n, -144n]]
      ),
      "xfn_r159b04@37: saved frame link escapes into an FP/SIMD register"
    ],
    [
      "a64-neg-r159b-spill-reload-other",
      true,
      xavA64W6CatchFn(
        "xfn_r159b05",
        [[sym("bl"), "rt_b_car"]],
        [[sym("stur-x"), 11n, 29n, -144n], [sym("ldur-x"), 12n, 29n, -144n], [sym("str-x"), 0n, 12n, 0n]]
      ),
      ("xfn_r159b05@38: " + un + "12")
    ],
    [
      "a64-neg-r159b-dead-heap-store",
      true,
      xavA64W6CatchFn("xfn_r159b06", [[sym("bl"), "rt_b_car"]], [[sym("str-x"), 11n, 0n, 0n]]),
      ("xfn_r159b06@36: " + es)
    ],
    [
      "a64-neg-r159b-dead-copy-callee-saved",
      true,
      xavA64W6CatchFn(
        "xfn_r159b07",
        [[sym("bl"), "rt_b_car"]],
        [[sym("mov-rr"), 20n, 11n], [sym("stur-x"), 20n, 29n, -144n]]
      ),
      ("xfn_r159b07@37: " + es)
    ],
    [
      "a64-neg-r159b-dead-merge-tc",
      true,
      xavA64W6CatchFn(
        "xfn_r159b08",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("cbz"), 0n, ".Lm"],
          [sym("mov-rr"), 11n, 28n],
          [sym("lbl"), ".Lm"],
          [sym("stur-x"), 11n, 29n, -144n]
        ]
      ),
      ("xfn_r159b08@39: " + es)
    ],
    [
      "a64-neg-r159b-postcall-x17-tc",
      true,
      xavA64Dump(
        "xfn_r159b09",
        [
          [sym("lbl"), "xfn_r159b09"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("bl"), "rt_b_car"],
          [sym("sub-i12"), 17n, 17n, 15n],
          [sym("movz"), 0n, 0n, 0n],
          [sym("str-x"), 0n, 17n, 320n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      ("xfn_r159b09@6: " + un + "17")
    ],
    [
      "a64-neg-r159b-postcall-x16-tc",
      true,
      xavA64Dump(
        "xfn_r159b10",
        [
          [sym("lbl"), "xfn_r159b10"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("bl"), "rt_b_car"],
          [sym("movz"), 0n, 0n, 0n],
          [sym("str-x"), 0n, 16n, 496n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      ("xfn_r159b10@5: " + un + "16")
    ],
    [
      "a64-neg-r159b-postcall-x17-escape",
      true,
      xavA64R159bCallFn("xfn_r159b11", [[sym("str-x"), 17n, 0n, 0n]]),
      ("xfn_r159b11@5: " + es)
    ],
    [
      "a64-neg-r159b-postcall-pair-spill",
      true,
      xavA64R159bCallFn("xfn_r159b12", [[sym("stp-off"), 16n, 17n, 31n, 0n]]),
      ("xfn_r159b12@5: " + es)
    ]
  ];
}

/**
 * Negatives (R159b) on the receive and deliveries: a handler that tears down its frame and sets up another at a new x29
 * revives no lane (the entry marker names the handler's own frame), and an exact tag-4 constant (a closure no
 * allocation made) may not be delivered to a handler in x0 (rt_unwind_return by branch, conditional branch or call) or
 * in a multi-value lane of an inline catch unwind tail.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR159bCasesB() {
  const fc = "is a forged closure (an exact tag-4 constant)";
  return [
    [
      "a64-neg-r159b-recv-frame-reset",
      true,
      xavA64W6CatchFn(
        "xfn_r159b13",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("ldp-off"), 17n, 16n, 28n, 27n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("cmp-r"), 16n, 29n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 1n, 0n, 0n],
          [sym("bl"), "rt_err_catch_depth"],
          [sym("brk"), 0n]
        ]
      ),
      "xfn_r159b13@46: forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-r159b-twofn-throw-forged-clo-x0",
      true,
      xavA64R159bDump2(xavA64W6CatchFn(
        "xfn_r159bk21",
        [[sym("bl"), "xfn_r159bt21"]],
        [[sym("movz"), 1n, 0n, 0n], [sym("bl"), "rt_call_clo"]]
      ), xavA64Dump(
        "xfn_r159bt21",
        [
          [sym("lbl"), "xfn_r159bt21"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 4n, 0n],
          [sym("movk"), 0n, 4096n, 1n],
          [sym("b"), "rt_unwind_return"]
        ]
      )),
      ("xfn_r159bt21@5: catch-return value x0 " + fc)
    ],
    [
      "a64-neg-r159b-tail-forged-clo-x1",
      true,
      xavA64Dump(
        "xfn_r159b14",
        [
          [sym("lbl"), "xfn_r159b14"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 1n, 0n],
          [sym("movz"), 1n, 4n, 0n],
          [sym("movk"), 1n, 4096n, 1n],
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
        ]
      ),
      "xfn_r159b14@14: catch unwind tail delivers a forged closure (an exact tag-4 constant) in x1"
    ],
    [
      "a64-neg-r159b-deliver-cbz-forged-clo",
      true,
      xavA64Dump(
        "xfn_r159b15",
        [
          [sym("lbl"), "xfn_r159b15"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 4n, 0n],
          [sym("movk"), 0n, 4096n, 1n],
          [sym("cbz"), 4n, "rt_unwind_return"],
          [sym("movz"), 0n, 0n, 0n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      ("xfn_r159b15@5: catch-return value x0 " + fc)
    ],
    [
      "a64-neg-r159b-deliver-bl-forged-clo",
      true,
      xavA64Dump(
        "xfn_r159b16",
        [
          [sym("lbl"), "xfn_r159b16"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 4n, 0n],
          [sym("movk"), 0n, 4096n, 1n],
          [sym("bl"), "rt_unwind_return"],
          [sym("brk"), 0n]
        ]
      ),
      ("xfn_r159b16@5: catch-return value x0 " + fc)
    ]
  ];
}

/**
 * Positives (R159b): the compiled call staging that saves and restores a dead x11 around a TC extra-argument store after
 * a handler joins (through x29 and through a computed stack pointer), the save and restore of a dead x16 around a
 * large-offset frame store after a call, and a copy of a dead scratch register spilled and reloaded.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64R159bPosCases() {
  return [
    [
      "a64-pos-r159b-staging-save-x11",
      true,
      xavA64W6CatchFn(
        "xfn_r159bp1",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("stur-x"), 11n, 29n, -144n],
          [sym("ldur-x"), 11n, 29n, -16n],
          [sym("str-x"), 11n, 28n, 512n],
          [sym("ldur-x"), 11n, 29n, -144n]
        ]
      )
    ],
    [
      "a64-pos-r159b-staging-save-x11-sp",
      true,
      xavA64W6CatchFn(
        "xfn_r159bp2",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("sub-i"), 17n, 29n, 144n],
          [sym("str-x"), 11n, 17n, 0n],
          [sym("str-x"), 0n, 28n, 512n],
          [sym("sub-i"), 11n, 29n, 144n],
          [sym("ldr-x"), 11n, 11n, 0n]
        ]
      )
    ],
    [
      "a64-pos-r159b-large-off-save-x16",
      true,
      xavA64R159bCallFn("xfn_r159bp3", [
        [sym("stur-x"), 0n, 29n, -8n],
        [sym("ldur-x"), 17n, 29n, -8n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("str-x"), 16n, 31n, 0n],
        [sym("sub-i"), 16n, 29n, 24n],
        [sym("str-x"), 17n, 16n, 0n],
        [sym("ldr-x"), 16n, 31n, 0n],
        [sym("add-i"), 31n, 31n, 16n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("str-x"), 16n, 31n, 0n],
        [sym("sub-i"), 16n, 29n, 32n],
        [sym("str-x"), 17n, 16n, 0n],
        [sym("ldr-x"), 16n, 31n, 0n],
        [sym("add-i"), 31n, 31n, 16n]
      ])
    ],
    [
      "a64-pos-r159b-dead-copy-spill",
      true,
      xavA64W6CatchFn(
        "xfn_r159bp4",
        [[sym("bl"), "rt_b_car"]],
        [[sym("mov-rr"), 12n, 11n], [sym("stur-x"), 12n, 29n, -144n], [sym("ldur-x"), 12n, 29n, -144n]]
      )
    ]
  ];
}

/** A framed function with 32 bytes of locals that runs `body` before its epilogue (no call). */
// local
/** @param {string} fname @param {readonly unknown[]} body @returns {readonly unknown[]} */
function xavA64R159cFn(fname, body) {
  return xavA64Dump(
    fname,
    append(
      [
        [sym("lbl"), fname],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("sub-i"), 31n, 31n, 32n]
      ],
      append(body, [[sym("mov-rr"), 31n, 29n], [sym("ldp-post"), 29n, 30n, 31n, 2n], [sym("ret")]])
    )
  );
}

/**
 * Negatives (R159c) on sp bounces: a dead scratch spill (stack-word bit 4) or a static label address spill (bit 2)
 * keeps its mark when sp rises over it and falls back (add-i / add-i12 / add-ext / ldp-post / mov sp, x29 / a call /
 * the unwinder), so the reload is still an unknown-offset pointer, a refused FP/SIMD reload or a static address, and a
 * stale reload below sp never regains the dead-spill permission.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR159cCases() {
  const uw = "read of unwritten stack bytes";
  const bnc = [[sym("add-i"), 31n, 31n, 16n], [sym("sub-i"), 31n, 31n, 16n]];
  const esc = [
    [sym("sub-i12"), 17n, 17n, 15n],
    [sym("movz"), 0n, 0n, 0n],
    [sym("str-x"), 0n, 17n, 320n],
    [sym("str-x"), 0n, 17n, 496n]
  ];
  return [
    [
      "a64-neg-r159c-postcall-x17-bounce",
      null,
      xavA64R159bCallFn("xfn_r159c01", append([[sym("str-x"), 17n, 31n, 0n]], append(bnc, cons([sym("ldr-x"), 17n, 31n, 0n], esc)))),
      ("xfn_r159c01@8: " + uw)
    ],
    [
      "a64-neg-r159c-handler-x17-bounce",
      null,
      xavA64W6CatchFn(
        "xfn_r159c02",
        [[sym("bl"), "rt_b_car"]],
        append([[sym("str-x"), 17n, 31n, 0n]], append(bnc, cons([sym("ldr-x"), 17n, 31n, 0n], esc)))
      ),
      ("xfn_r159c02@39: " + uw)
    ],
    [
      "a64-neg-r159c-twofn-fp-x11-bounce",
      null,
      xavA64R159bThrow("xfn_r159ct03", [[sym("ldr-x"), 11n, 29n, 0n]], "xfn_r159bk03", append(
        [[sym("str-x"), 11n, 31n, 0n]],
        append(bnc, [[sym("ldr-x"), 11n, 31n, 0n], [sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 11n, 8n]])
      )),
      ("xfn_r159bk03@39: " + uw)
    ],
    [
      "a64-neg-r159c-bounce-fp-reload",
      null,
      xavA64R159bCallFn("xfn_r159c04", append(
        [[sym("str-x"), 17n, 31n, 0n]],
        append(
          bnc,
          [
            [sym("ldr-d"), 0n, 31n, 0n],
            [sym("fmov-xd"), 1n, 0n],
            [sym("sub-i12"), 1n, 1n, 15n],
            [sym("movz"), 0n, 0n, 0n],
            [sym("str-x"), 0n, 1n, 320n]
          ]
        )
      )),
      ("xfn_r159c04@8: " + uw)
    ],
    [
      "a64-neg-r159c-label-spill-bounce",
      null,
      xavA64R159cFn("xfn_r159c05", append(
        [[sym("adr-lbl"), 1n, "xfn_r159c05"], [sym("str-x"), 1n, 31n, 0n]],
        append(bnc, [[sym("ldr-x"), 1n, 31n, 0n], [sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 1n, 0n]])
      )),
      ("xfn_r159c05@8: " + uw)
    ],
    [
      "a64-neg-r159c-ldp-post-bounce",
      null,
      xavA64R159bCallFn("xfn_r159c06", append(
        [
          [sym("str-x"), 17n, 31n, 0n],
          [sym("ldp-post"), 1n, 2n, 31n, 2n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("ldr-x"), 17n, 31n, 0n]
        ],
        esc
      )),
      ("xfn_r159c06@6: " + uw)
    ],
    [
      "a64-neg-r159c-mov-sp-fp-bounce",
      null,
      xavA64R159bCallFn("xfn_r159c07", append(
        [
          [sym("str-x"), 17n, 31n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("ldr-x"), 17n, 31n, 0n]
        ],
        esc
      )),
      ("xfn_r159c07@8: " + uw)
    ],
    [
      "a64-neg-r159c-bounce-return-x0",
      null,
      xavA64R159bCallFn("xfn_r159c08", append([[sym("str-x"), 17n, 31n, 0n]], append(bnc, [[sym("ldr-x"), 0n, 31n, 0n]]))),
      ("xfn_r159c08@8: " + uw)
    ],
    [
      "a64-neg-r159c-add-i12-bounce",
      null,
      xavA64Dump(
        "xfn_r159c09",
        append(
          [
            [sym("lbl"), "xfn_r159c09"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("sub-i12"), 31n, 31n, 1n],
            [sym("bl"), "rt_b_car"],
            [sym("str-x"), 17n, 31n, 0n],
            [sym("add-i12"), 31n, 31n, 1n],
            [sym("sub-i12"), 31n, 31n, 1n],
            [sym("ldr-x"), 17n, 31n, 0n]
          ],
          append(esc, [[sym("mov-rr"), 31n, 29n], [sym("ldp-post"), 29n, 30n, 31n, 2n], [sym("ret")]])
        )
      ),
      ("xfn_r159c09@8: " + uw)
    ],
    [
      "a64-neg-r159c-add-ext-bounce",
      null,
      xavA64R159bCallFn("xfn_r159c10", append(
        [
          [sym("str-x"), 17n, 31n, 0n],
          [sym("movz"), 9n, 16n, 0n],
          [sym("add-ext"), 31n, 31n, 9n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("ldr-x"), 17n, 31n, 0n]
        ],
        esc
      )),
      ("xfn_r159c10@9: " + uw)
    ],
    [
      "a64-neg-r159c-below-sp-reload-respill",
      null,
      xavA64R159bCallFn("xfn_r159c11", [
        [sym("str-x"), 17n, 31n, 0n],
        [sym("add-i"), 31n, 31n, 16n],
        [sym("ldur-x"), 17n, 31n, -16n],
        [sym("str-x"), 17n, 31n, 0n]
      ]),
      "xfn_r159c11@8: forbidden store escaping TC/frame/stack pointer to memory"
    ],
    [
      "a64-neg-r159c-call-between-bounce",
      null,
      xavA64R159bCallFn("xfn_r159c12", append(
        [
          [sym("str-x"), 17n, 31n, 0n],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("bl"), "rt_b_car"],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("ldr-x"), 17n, 31n, 0n]
        ],
        esc
      )),
      ("xfn_r159c12@9: " + uw)
    ],
    [
      "a64-neg-r159c-label-pair-bounce",
      null,
      xavA64R159cFn("xfn_r159c13", append(
        [[sym("adr-lbl"), 1n, "xfn_r159c13"], [sym("stp-off"), 1n, 1n, 31n, 0n]],
        append(
          bnc,
          [[sym("ldp-off"), 2n, 3n, 31n, 0n], [sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 3n, 0n]]
        )
      )),
      ("xfn_r159c13@8: " + uw)
    ],
    [
      "a64-neg-r159c-unwind-releases-label",
      null,
      xavA64W6CatchFn(
        "xfn_r159c14",
        [
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("adr-lbl"), 3n, "xfn_r159c14"],
          [sym("str-x"), 3n, 31n, 0n],
          [sym("bl"), "rt_b_car"],
          [sym("add-i"), 31n, 31n, 16n]
        ],
        [
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("ldr-x"), 3n, 31n, 0n],
          [sym("movz"), 0n, 0n, 0n],
          [sym("str-x"), 0n, 3n, 0n],
          [sym("add-i"), 31n, 31n, 16n]
        ]
      ),
      ("xfn_r159c14@41: " + uw)
    ],
    [
      "a64-neg-r159c-released-word-not-eligible",
      null,
      xavA64R159cFn("xfn_r159c18", append(
        [[sym("str-x"), 0n, 31n, 0n]],
        append(bnc, [[sym("ldr-x"), 0n, 31n, 0n], [sym("movz"), 1n, 0n, 0n], [sym("bl"), "rt_call_clo"]])
      )),
      ("xfn_r159c18@7: " + uw)
    ]
  ];
}

/**
 * Negatives (R159c) on forged closure constants: `movn` and a `movk` at halfword 3 or on a `movn` word keep an exact
 * 48-bit sign-extended constant, so a tag-4 word built without ALU ops is no deliverable caught value.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR159cCasesB() {
  const fc = "catch-return value x0 is a forged closure (an exact tag-4 constant)";
  return [
    [
      "a64-neg-r159c-forged-movk-hw3",
      null,
      xavA64Dump(
        "xfn_r159c15",
        [
          [sym("lbl"), "xfn_r159c15"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 4n, 0n],
          [sym("movk"), 0n, 4096n, 1n],
          [sym("movk"), 0n, 0n, 3n],
          [sym("b"), "rt_unwind_return"]
        ]
      ),
      ("xfn_r159c15@6: " + fc)
    ],
    [
      "a64-neg-r159c-forged-movn",
      null,
      xavA64Dump(
        "xfn_r159c16",
        [
          [sym("lbl"), "xfn_r159c16"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movn"), 0n, 3n, 0n],
          [sym("b"), "rt_unwind_return"]
        ]
      ),
      ("xfn_r159c16@4: " + fc)
    ],
    [
      "a64-neg-r159c-forged-movn-movk",
      null,
      xavA64Dump(
        "xfn_r159c17",
        [
          [sym("lbl"), "xfn_r159c17"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movn"), 0n, 0n, 0n],
          [sym("movk"), 0n, 65532n, 0n],
          [sym("b"), "rt_unwind_return"]
        ]
      ),
      ("xfn_r159c17@5: " + fc)
    ],
    [
      "a64-neg-r159c-movn-movk-sp-sign",
      null,
      xavA64R159cFn("xfn_r159c19", [[sym("movn"), 9n, 0n, 0n], [sym("movk"), 9n, 65520n, 0n], [sym("sub-ext"), 31n, 31n, 9n]]),
      "xfn_r159c19@6: unaligned or out-of-range sp ext adjustment"
    ]
  ];
}

/**
 * Positives (R159c): exact non-tag-4 `movn` / halfword-3 constants are deliverable, and a dead x16 save slot that sp
 * released and re-exposed is clean again once rewritten whole.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64R159cPosCases() {
  return [
    [
      "a64-pos-r159c-deliver-movn",
      true,
      xavA64Dump(
        "xfn_r159cp1",
        [
          [sym("lbl"), "xfn_r159cp1"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movn"), 0n, 0n, 0n],
          [sym("b"), "rt_unwind_return"]
        ]
      )
    ],
    [
      "a64-pos-r159c-deliver-movk-hw3",
      true,
      xavA64Dump(
        "xfn_r159cp2",
        [
          [sym("lbl"), "xfn_r159cp2"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 8n, 0n],
          [sym("movk"), 0n, 0n, 3n],
          [sym("b"), "rt_unwind_return"]
        ]
      )
    ],
    [
      "a64-pos-r159c-released-dead-slot-rewritten",
      true,
      xavA64R159bCallFn("xfn_r159cp3", [
        [sym("stur-x"), 0n, 29n, -8n],
        [sym("ldur-x"), 17n, 29n, -8n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("str-x"), 16n, 31n, 0n],
        [sym("sub-i"), 16n, 29n, 24n],
        [sym("str-x"), 17n, 16n, 0n],
        [sym("ldr-x"), 16n, 31n, 0n],
        [sym("add-i"), 31n, 31n, 16n],
        [sym("sub-i"), 31n, 31n, 16n],
        [sym("movz"), 1n, 5n, 0n],
        [sym("str-x"), 1n, 31n, 0n],
        [sym("ldr-x"), 2n, 31n, 0n],
        [sym("str-x"), 2n, 28n, 512n],
        [sym("add-i"), 31n, 31n, 16n]
      ])
    ]
  ];
}

