// [Alien pure view (ts) | 56 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)

/** Single-slot nursery copy helper for `rt_w1s_gc_scan_minor_loop` (zero spills). */
// local
function xaAirRtW1sGcMinorSlotLocal(ovExpr: unknown, dstBase: unknown, dstOff: unknown): unknown {
  return [
    sym("let"),
    [[sym("ov"), sym("i64"), ovExpr]],
    [
      sym("if"),
      [
        sym("and"),
        [sym("u<"), [sym("-"), sym("ov"), sym("ns")], sym("tagged_span")],
        [sym("u<"), [sym("-"), [sym("and"), sym("ov"), 7n], 1n], 6n]
      ],
      [
        sym("let*"),
        [
          [sym("tg"), sym("i64"), [sym("and"), sym("ov"), 7n]],
          [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("and"), sym("ov"), -8n]]],
          [sym("chdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]]
        ],
        xaAirRtW1sGcCopySlot(sym("op"), sym("chdr"), sym("tg"), dstBase, dstOff, null)
      ]
    ]
  ];
}

/** Pair (hdr == 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies). */
// local
function xaAirRtW1sRtW1sGcScanMinorLoopPairScan(): unknown {
  return [
    sym("let"),
    [
      [sym("ps"), sym("i64"), sym("scan")],
      [sym("ov0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 8n]],
      [sym("ov1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 16n]]
    ],
    [sym("set!"), sym("scan"), [sym("+"), sym("scan"), 24n]],
    [
      sym("if"),
      [
        sym("and"),
        [sym("u<"), [sym("-"), sym("ov0"), sym("ns")], sym("tagged_span")],
        [sym("u<"), [sym("-"), [sym("and"), sym("ov0"), 7n], 1n], 6n]
      ],
      [
        sym("let*"),
        [
          [sym("tg0"), sym("i64"), [sym("and"), sym("ov0"), 7n]],
          [sym("op0"), sym("ptr"), [sym("i64->ptr"), [sym("and"), sym("ov0"), -8n]]],
          [sym("chdr0"), sym("i64"), [sym("load"), sym("i64"), sym("op0"), 0n]],
          [sym("chdr1"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("u<"), [sym("-"), sym("ov1"), sym("ns")], sym("tagged_span")],
            [sym("u<"), [sym("-"), [sym("and"), sym("ov1"), 7n], 1n], 6n]
          ],
          [
            sym("set!"),
            sym("chdr1"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("ov1"), -8n]], 0n]
          ]
        ],
        xaAirRtW1sGcCopySlot(sym("op0"), sym("chdr0"), sym("tg0"), sym("ps"), 8n, null),
        [
          sym("if"),
          [sym("!="), sym("chdr1"), 0n],
          [
            sym("let"),
            [
              [sym("tg1"), sym("i64"), [sym("and"), sym("ov1"), 7n]],
              [sym("op1"), sym("ptr"), [sym("i64->ptr"), [sym("and"), sym("ov1"), -8n]]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("ptr->i64"), sym("op1")], [sym("ptr->i64"), sym("op0")]],
              [sym("set!"), sym("chdr1"), [sym("load"), sym("i64"), sym("op1"), 0n]]
            ],
            xaAirRtW1sGcCopySlot(sym("op1"), sym("chdr1"), sym("tg1"), sym("ps"), 16n, null)
          ]
        ]
      ],
      xaAirRtW1sGcMinorSlotLocal(sym("ov1"), sym("ps"), 16n)
    ]
  ];
}

/**
 * Generic (hdr != 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 1-slot loop with fast paths for strings (16),
 * HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
 */
// local
function xaAirRtW1sRtW1sGcScanMinorLoopGenericScan(): unknown {
  return [
    sym("let"),
    [
      [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
      [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
      [sym("sb"), sym("i64"), 0n],
      [sym("se"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 16n],
      [sym("progn"), [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]], [sym("continue")]]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 232n],
      [
        sym("progn"),
        [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 16n]],
        [sym("set!"), sym("se"), [sym("+"), sym("scan"), sym("totb")]]
      ],
      [
        sym("if"),
        [sym("=="), sym("sub"), 168n],
        [
          sym("progn"),
          [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 16n]],
          [sym("set!"), sym("se"), [sym("+"), sym("scan"), 24n]]
        ],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("=="), [sym("and"), [sym("shr"), 577282360n, [sym("shr"), sym("sub"), 3n]], 1n], 0n],
            [sym("progn"), [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]], [sym("continue")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 104n],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 8n]]],
              [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 16n]],
              [sym("set!"), sym("se"), [sym("+"), [sym("+"), sym("scan"), 16n], [sym("shl"), sym("n"), 3n]]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 32n],
              [
                sym("progn"),
                [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 32n]],
                [sym("set!"), sym("se"), [sym("+"), sym("scan"), sym("totb")]]
              ],
              [
                sym("progn"),
                [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 8n]],
                [sym("set!"), sym("se"), [sym("+"), sym("scan"), 16n]]
              ]
            ]
          ]
        ]
      ]
    ],
    [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]],
    [
      sym("while"),
      [sym("u<"), sym("sb"), sym("se")],
      xaAirRtW1sGcMinorSlotLocal([sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n], sym("sb"), 0n),
      [sym("set!"), sym("sb"), [sym("+"), sym("sb"), 8n]]
    ]
  ];
}

/** Builds compact single-body minor-GC remset scanner `rt_w1s_gc_scan_remset_minor`, pausing on bit-0 entries. */
// local
function xaAirRtW1sGcScanRemsetMinorForm(): unknown {
  return [
    sym("routine"),
    "rt_w1s_gc_scan_remset_minor",
    [
      [sym("rbuf"), sym("i64")],
      [sym("ri_in"), sym("i64")],
      [sym("rcnt"), sym("i64")],
      [sym("ns"), sym("i64")],
      [sym("nsz"), sym("i64")],
      [sym("to_slot"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("ri"), sym("i64"), sym("ri_in")],
        [sym("tagged_span"), sym("i64"), [sym("and"), [sym("+"), sym("nsz"), 7n], -8n]],
        [
          sym("to_p"),
          sym("ptr"),
          [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]]
        ]
      ],
      [
        sym("while"),
        [sym("<"), sym("ri"), sym("rcnt")],
        [
          sym("let"),
          [
            [
              sym("slot_addr"),
              sym("i64"),
              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rbuf")], sym("ri"), 8n, 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("slot_addr"), 1n], 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n, [sym("ptr->i64"), sym("to_p")]],
              [sym("ret"), sym("ri")]
            ]
          ],
          xaAirRtW1sGcMinorSlotLocal([sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot_addr")], 0n], sym("slot_addr"), 0n),
          [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1n]]
        ]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n, [sym("ptr->i64"), sym("to_p")]],
      [sym("ret"), sym("ri")]
    ]
  ];
}

/** Rebuilds the call-free leaf `rt_w1s_gc_scan_minor_loop` routine from zero-spill pair and generic branches. */
// local
function xaAirRtW1sRtW1sGcScanMinorLoopForm(): unknown {
  return [
    sym("routine"),
    "rt_w1s_gc_scan_minor_loop",
    [
      [sym("scan_s"), sym("i64")],
      [sym("to_p_in"), sym("i64")],
      [sym("ns"), sym("i64")],
      [sym("nsz"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("scan"), sym("i64"), sym("scan_s")],
        [sym("to_p"), sym("ptr"), [sym("i64->ptr"), sym("to_p_in")]],
        [sym("tagged_span"), sym("i64"), [sym("and"), [sym("+"), sym("nsz"), 7n], -8n]]
      ],
      [
        sym("while"),
        [sym("u<"), sym("scan"), [sym("ptr->i64"), sym("to_p")]],
        [
          sym("let"),
          [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0n]]],
          [
            sym("if"),
            [sym("!="), sym("hdr"), 6152n],
            xaAirRtW1sRtW1sGcScanMinorLoopGenericScan(),
            xaAirRtW1sRtW1sGcScanMinorLoopPairScan()
          ]
        ]
      ],
      [sym("ret"), [sym("ptr->i64"), sym("to_p")]]
    ]
  ];
}

/** Piece 1 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form. */
// local
function xaAirRtW1sRtGcRunPiece1(): unknown {
  return [[sym("attrs"), sym("noguard")]];
}

/** Piece 2 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form-for; constructs the top-level `(let* ...)` with same-shard sub-helpers for the Path A/B/C bodies so each `def-` stays <= 140 LOC. */
// local
function xaAirRtW1sRtGcRunPiece2(acrPoolP: unknown): unknown {
  return [
    cons(
      sym("let*"),
      cons(
        append(
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
            [sym("sz0"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
            [
              sym("nsz"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("sz0"), 0n],
                [sym("if"), [sym("u>"), sym("ne"), sym("ns")], [sym("-"), sym("ne"), sym("ns")], 65536n],
                sym("sz0")
              ]
            ],
            [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
            [
              sym("used_n"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>="), sym("cur_hp"), sym("ns")]],
                [sym("-"), sym("cur_hp"), sym("ns")],
                0n
              ]
            ],
            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
            [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
            [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
            [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
            [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
            [sym("maj_req"), sym("i64"), [sym("tc-load"), sym("is-major")]]
          ],
          (
            al_truthy(acrPoolP)
              ? [
                [
                  sym("want_sz"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000n]], 0n],
                    0n
                  ]
                ]
              ]
              : null
          )
        ),
        append(
          xaAirRtW1sRtGcRunPreambleStmts(acrPoolP),
          [
            xaAirRtW1sRtGcRunPathAForm(),
            xaAirRtW1sRtGcRunPathBForm(acrPoolP),
            xaAirRtW1sRtGcRunPathCForm(acrPoolP)
          ]
        )
      )
    )
  ];
}

/** Initial old-gen lazy creation statement for `rt_gc_run`; when acr-pool-p is truthy, draws from rt_acr_old_alloc and clears TC+184. */
// local
function xaAirRtW1sRtGcRunInitOldStmt(acrPoolP: unknown): unknown {
  if (al_truthy(acrPoolP)) {
    return [
      sym("if"),
      [
        sym("and"),
        [sym("=="), sym("os"), 0n],
        [sym("!="), sym("ns"), 0n],
        [sym("=="), sym("maj_req"), 0n]
      ],
      [
        sym("let*"),
        [
          [
            sym("init0"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("u>="), sym("nsz"), 1048576n]],
              [sym("shl"), sym("nsz"), 1n],
              [sym("if"), [sym("u<"), sym("nsz"), 65536n], 65536n, sym("nsz")]
            ]
          ],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [
            sym("init_osz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("init0"), sym("mcap")]],
              sym("mcap"),
              sym("init0")
            ]
          ],
          [sym("m"), sym("i64"), [sym("call"), "rt_acr_old_alloc", sym("init_osz")]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
          [
            sym("progn"),
            [sym("tc-store"), sym("is-major"), 0n],
            [sym("call-void"), "rt_gc_oom"],
            [sym("ret")]
          ]
        ],
        [sym("tc-store"), sym("old-start"), sym("m")],
        [sym("tc-store"), sym("old-bump"), sym("m")],
        [sym("tc-store"), sym("old-end"), [sym("+"), sym("m"), sym("init_osz")]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 184n]], 0n, 0n],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("semi-size")], 0n],
          [sym("tc-store"), sym("semi-size"), sym("init_osz")]
        ],
        [sym("set!"), sym("os"), sym("m")],
        [sym("set!"), sym("ob"), sym("m")],
        [sym("set!"), sym("oe"), [sym("+"), sym("m"), sym("init_osz")]]
      ]
    ];
  } else {
    return [
      sym("if"),
      [
        sym("and"),
        [sym("=="), sym("os"), 0n],
        [sym("!="), sym("ns"), 0n],
        [sym("=="), sym("maj_req"), 0n]
      ],
      [
        sym("let*"),
        [
          [
            sym("init0"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("u>="), sym("nsz"), 1048576n]],
              [sym("shl"), sym("nsz"), 1n],
              [sym("if"), [sym("u<"), sym("nsz"), 65536n], 65536n, sym("nsz")]
            ]
          ],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [
            sym("init_osz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("init0"), sym("mcap")]],
              sym("mcap"),
              sym("init0")
            ]
          ],
          [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("init_osz"), 3n, 34n, -1n, 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
          [
            sym("progn"),
            [sym("tc-store"), sym("is-major"), 0n],
            [sym("call-void"), "rt_gc_oom"],
            [sym("ret")]
          ]
        ],
        [sym("tc-store"), sym("old-start"), sym("m")],
        [sym("tc-store"), sym("old-bump"), sym("m")],
        [sym("tc-store"), sym("old-end"), [sym("+"), sym("m"), sym("init_osz")]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("semi-size")], 0n],
          [sym("tc-store"), sym("semi-size"), sym("init_osz")]
        ],
        [sym("set!"), sym("os"), sym("m")],
        [sym("set!"), sym("ob"), sym("m")],
        [sym("set!"), sym("oe"), [sym("+"), sym("m"), sym("init_osz")]]
      ]
    ];
  }
}

/**
 * Pooled transient arena-nursery borrow expression for `rt_acr_gc_run`: when `rt_acr_nursery_grow` cannot grow
 * inside `with-arena` because `acr_nur_budget` is full, borrow a warm power-of-2 slab (64 KiB..256 KiB) from
 * `rt_acr_old_alloc`, track it in `acr_nur_grown`, and mark `TC+122992` bit 62 so `rt_arena_exit` returns it.
 */
// local
function xaAirRtW1sAcrBorrowArenaForm(reqExpr: unknown): unknown {
  return [sym("if"), [sym("and"), [sym(">"), [sym("tc-load"), sym("arena-depth")], 0n], [sym("!="), reqExpr, 0n], [sym("u<="), reqExpr, 131072n], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122904n]], 0n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0n], 0n], [sym("or"), [sym("=="), [sym("tc-load"), sym("sandbox")], 0n], [sym("=="), [sym("tc-load"), sym("sandbox")], 3n]]], [sym("let*"), [[sym("pol"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_max"]], 0n]], [sym("cap"), sym("i64"), [sym("if"), [sym("<"), sym("pol"), 0n], [sym("-"), 0n, sym("pol")], sym("pol")]], [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n]], [sym("stk"), sym("i64"), [sym("if"), [sym("=="), sym("act"), 0n], 0n, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n]]], [sym("target"), sym("i64"), [sym("if"), [sym("u<="), reqExpr, 49152n], 65536n, [sym("if"), [sym("u<="), reqExpr, 98304n], 131072n, 262144n]]]], [sym("if"), [sym("and"), [sym("!="), sym("stk"), 0n], [sym("u>"), sym("target"), sym("nsz")], [sym("u<="), sym("target"), sym("cap")]], [sym("let"), [[sym("mem"), sym("i64"), [sym("call"), "rt_acr_old_alloc", sym("target")]]], [sym("if"), [sym("and"), [sym(">"), sym("mem"), 0n], [sym("u<="), sym("mem"), -4096n]], [sym("let*"), [[sym("cns"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48n]], 3456n]], [sym("held"), sym("i64"), [sym("if"), [sym("=="), sym("ns"), sym("cns")], 0n, sym("nsz")]]], [sym("if"), [sym("!="), sym("held"), 0n], [sym("if"), [sym("and"), [sym("u>="), sym("nsz"), 65536n], [sym("u<="), sym("nsz"), 2097152n], [sym("=="), [sym("and"), sym("nsz"), [sym("-"), sym("nsz"), 1n]], 0n]], [sym("call-void"), "rt_acr_old_free", sym("ns"), sym("nsz"), sym("nsz")], [sym("sys-void"), sym("munmap"), sym("ns"), sym("nsz")]]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]], 0n, [sym("-"), sym("target"), sym("held")]], [sym("tc-store"), sym("nursery-start"), sym("mem")], [sym("tc-store"), sym("nursery-end"), [sym("+"), sym("mem"), sym("target")]], [sym("tc-store"), sym("nursery-size"), sym("target")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n, [sym("or"), sym("cap"), 4611686018427387904n]], [sym("set!"), sym("ns"), sym("mem")], [sym("set!"), sym("ne"), [sym("+"), sym("mem"), sym("target")]]]]]]]];
}

/**
 * Pooled transient arena-nursery return expression for `rt_acr_gc_run`: restores the in-slot slab nursery `cns`,
 * decrements `acr_nur_grown`, resets `TC+122992`, and returns the emptied slab to `rt_acr_old_free`.
 */
// local
function xaAirRtW1sAcrReturnArenaForm(): unknown {
  return [
    sym("if"),
    [
      sym("and"),
      [sym("=="), sym("want_sz"), -1n],
      [sym("!="), sym("ns"), 0n],
      [sym("=="), sym("alt_s"), 0n],
      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122904n]], 0n], 0n],
      [
        sym("!="),
        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0n],
        0n
      ]
    ],
    [
      sym("let*"),
      [
        [
          sym("act"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n]
        ],
        [
          sym("stk"),
          sym("i64"),
          [
            sym("if"),
            [sym("=="), sym("act"), 0n],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n]
          ]
        ],
        [
          sym("base_nsz"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0n]
        ]
      ],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("stk"), 0n], [sym("u>"), sym("nsz"), sym("base_nsz")]],
        [
          sym("let"),
          [
            [
              sym("cns"),
              sym("i64"),
              [
                sym("+"),
                [sym("+"), sym("stk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48n]],
                3456n
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("ns"), sym("cns")],
            [
              sym("let"),
              [
                [sym("old_ns"), sym("i64"), sym("ns")],
                [sym("old_nsz"), sym("i64"), sym("nsz")],
                [
                  sym("pol"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_max"]], 0n]
                ]
              ],
              [
                sym("xadd"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]],
                0n,
                [sym("-"), 0n, sym("old_nsz")]
              ],
              [sym("tc-store"), sym("nursery-start"), sym("cns")],
              [sym("tc-store"), sym("nursery-end"), [sym("+"), sym("cns"), sym("base_nsz")]],
              [sym("tc-store"), sym("nursery-size"), sym("base_nsz")],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]],
                0n,
                [sym("if"), [sym("<"), sym("pol"), 0n], [sym("-"), 0n, sym("pol")], sym("pol")]
              ],
              [sym("set!"), sym("ns"), sym("cns")],
              [sym("set!"), sym("ne"), [sym("+"), sym("cns"), sym("base_nsz")]],
              [sym("set!"), sym("nsz"), sym("base_nsz")],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u>="), sym("old_nsz"), 65536n],
                  [sym("u<="), sym("old_nsz"), 2097152n],
                  [sym("=="), [sym("and"), sym("old_nsz"), [sym("-"), sym("old_nsz"), 1n]], 0n]
                ],
                [sym("call-void"), "rt_acr_old_free", sym("old_ns"), sym("old_nsz"), sym("old_nsz")],
                [sym("sys-void"), sym("munmap"), sym("old_ns"), sym("old_nsz")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Preamble statements of `rt_gc_run` body: consume the pending major-GC request, clear any ACR medium-alloc hint
 * (growing an empty nursery in O(1) without allocating old-gen, or borrowing/returning a pooled transient arena
 * nursery under budget pressure), drop a stale ring spare, re-check escalation triggers, bump gc-bytes-alloc, and
 * lazily initialize the 2-gen old-gen on the first GC.
 */
// local
function xaAirRtW1sRtGcRunPreambleStmts(acrPoolP: unknown): unknown {
  return append(
    (
      al_truthy(acrPoolP)
        ? [[sym("if"), [sym("!="), sym("want_sz"), 0n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000n]], 0n, 0n], [sym("if"), [sym("=="), sym("want_sz"), -1n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n], 1048575n]], [sym("if"), [sym("and"), [sym("=="), sym("maj_req"), 0n], [sym("=="), sym("used_n"), 0n], [sym("=="), [sym("tc-load"), sym("remset-count")], 0n]], [sym("progn"), xaAirRtW1sAcrReturnArenaForm(), [sym("hp-set"), sym("ns")], [sym("hl-set"), sym("ne")], [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")], [sym("ret")]]]]], [sym("if"), [sym("and"), [sym(">"), sym("want_sz"), 0n], [sym("!="), sym("ns"), 0n], [sym("=="), sym("maj_req"), 0n], [sym("=="), sym("used_n"), 0n], [sym("=="), [sym("tc-load"), sym("remset-count")], 0n], [sym("=="), sym("alt_s"), 0n], [sym("u>="), sym("nsz"), 16384n], [sym("u>="), sym("want_sz"), [sym("shr"), sym("nsz"), 1n]], [sym("u<="), sym("want_sz"), 131072n]], [sym("let*"), [[sym("gw"), sym("i64"), [sym("if"), [sym("and"), [sym(">"), [sym("tc-load"), sym("arena-depth")], 0n], [sym("u>="), sym("want_sz"), 16384n]], [sym("if"), [sym("u<="), sym("want_sz"), 49152n], 24576n, [sym("if"), [sym("u<="), sym("want_sz"), 98304n], 49152n, sym("want_sz")]], sym("want_sz")]], [sym("tgt"), sym("i64"), [sym("if"), [sym("u<="), sym("want_sz"), 49152n], 65536n, [sym("if"), [sym("u<="), sym("want_sz"), 98304n], 131072n, 262144n]]], [sym("storm"), sym("i64"), [sym("if"), [sym("and"), [sym(">"), [sym("tc-load"), sym("arena-depth")], 0n], [sym(">"), [sym("*"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n], sym("tgt")], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_budget"]], 0n]]], 1n, 0n]], [sym("next"), sym("i64"), [sym("if"), [sym("!="), sym("storm"), 0n], 0n, [sym("call"), "rt_acr_nursery_grow", sym("ns"), sym("nsz"), sym("gw"), 0n]]]], [sym("if"), [sym("!="), sym("next"), 0n], [sym("let"), [[sym("nne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]], [sym("tc-store"), sym("gc-minor-cnt"), [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], 1n]], [sym("hp-set"), sym("next")], [sym("hl-set"), sym("nne")], [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("next")], [sym("ret")]], [sym("progn"), xaAirRtW1sAcrBorrowArenaForm(sym("want_sz")), [sym("if"), [sym("!="), sym("ns"), [sym("tc-load"), sym("nursery-start")]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n, sym("nsz")], [sym("if"), [sym("u>"), [sym("tc-load"), sym("nursery-size")], sym("nsz")], [sym("progn"), [sym("tc-store"), sym("gc-minor-cnt"), [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], 1n]], [sym("hp-set"), sym("ns")], [sym("hl-set"), sym("ne")], [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n, sym("nsz")]]], [sym("ret")]]]]]]]]
        : null
    ),
    [
      [sym("tc-store"), sym("is-major"), 0n],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), [sym("and"), sym("alt_s"), 1n], 0n],
          [sym("or"), [sym("=="), sym("os"), 0n], [sym("=="), [sym("call"), "rt_w1s_ring_ok", sym("ns")], 0n]]
        ],
        [
          sym("progn"),
          [sym("call-void"), "rt_w1s_ring_leave", sym("os"), sym("oe")],
          [sym("set!"), sym("alt_s"), 0n],
          [sym("set!"), sym("alt_e"), 0n]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("maj_req"), 0n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n], 0n],
            [
              sym("let*"),
              [
                [
                  sym("sb_bytes"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n]
                ],
                [
                  sym("sb_cnt"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]], 0n]
                ],
                [
                  sym("old_live"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("ob"), sym("os")]],
                    [sym("-"), sym("ob"), sym("os")],
                    0n
                  ]
                ],
                [sym("half_old"), sym("i64"), [sym("shr"), sym("old_live"), 1n]],
                [sym("t0"), sym("i64"), [sym("if"), [sym("u>"), sym("nsz"), 16777216n], sym("nsz"), 16777216n]],
                [
                  sym("sb_thresh"),
                  sym("i64"),
                  [sym("if"), [sym("u>"), sym("half_old"), sym("t0")], sym("half_old"), sym("t0")]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("u>="), sym("sb_bytes"), sym("sb_thresh")], [sym("u>="), sym("sb_cnt"), 128n]],
                [sym("set!"), sym("maj_req"), 1n]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("ftab"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("maj_req"), 0n], [sym("!="), sym("ftab"), 0n]],
              [
                sym("let"),
                [
                  [sym("flen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ftab")], 8n]],
                  [sym("fhd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ftab")], 24n]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [
                      sym("and"),
                      [sym(">="), sym("flen"), 64n],
                      [sym(">="), sym("flen"), [sym("shl"), [sym("shr"), sym("fhd"), 32n], 1n]]
                    ],
                    [sym(">="), [sym("and"), sym("fhd"), 4294967295n], 64n]
                  ],
                  [sym("set!"), sym("maj_req"), 1n]
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("tc-store"),
        sym("gc-bytes-alloc"),
        [sym("+"), [sym("tc-load"), sym("gc-bytes-alloc")], sym("used_n")]
      ]
    ],
    [xaAirRtW1sRtGcRunInitOldStmt(acrPoolP)]
  );
}

/** Path A of `rt_gc_run`: empty-nursery fallback when both `os == 0` and `ns == 0`; maps a fresh nursery (recycling an eligible `alt` region) and publishes it as the new to-space. */
// local
function xaAirRtW1sRtGcRunPathAForm(): unknown {
  return [
    sym("if"),
    [sym("and"), [sym("=="), sym("os"), 0n], [sym("=="), sym("ns"), 0n]],
    [
      sym("let"),
      [[sym("to_s"), sym("i64"), sym("alt_s")], [sym("to_e"), sym("i64"), sym("alt_e")]],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), sym("to_s"), 0n],
          [sym("u<"), [sym("-"), sym("to_e"), sym("to_s")], sym("nsz")]
        ],
        [
          sym("progn"),
          [sym("tc-store"), sym("old-alt-start"), 0n],
          [sym("tc-store"), sym("old-alt-end"), 0n],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("to_s"), 0n], [sym("u>"), sym("to_e"), sym("to_s")]],
            [sym("sys-void"), sym("munmap"), sym("to_s"), [sym("-"), sym("to_e"), sym("to_s")]]
          ],
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("nsz"), 3n, 34n, -1n, 0n]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
              [
                sym("progn"),
                [sym("tc-store"), sym("is-major"), 0n],
                [sym("call-void"), "rt_gc_oom"],
                [sym("ret")]
              ]
            ],
            [sym("set!"), sym("to_s"), sym("m")],
            [sym("set!"), sym("to_e"), [sym("+"), sym("m"), sym("nsz")]]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("to_slot"), sym("i64"), [sym("+"), sym("tc"), 56n]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n, sym("to_s")],
        [
          sym("let"),
          [[sym("new_hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]]],
          [sym("tc-store"), sym("nursery-start"), sym("to_s")],
          [sym("tc-store"), sym("nursery-end"), sym("to_e")],
          [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("to_e"), sym("to_s")]],
          [sym("tc-store"), sym("old-alt-start"), sym("ns")],
          [sym("tc-store"), sym("old-alt-end"), sym("ne")],
          [sym("tc-store"), sym("old-bump"), 0n],
          [sym("tc-store"), sym("remset-count"), 0n],
          [sym("tc-store"), sym("gc-minor-cnt"), [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], 1n]],
          [sym("tc-store"), sym("gc-bytes-live"), [sym("-"), sym("new_hp"), sym("to_s")]],
          [sym("hp-set"), sym("new_hp")],
          [sym("hl-set"), sym("to_e")],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n, sym("to_e")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("new_hp")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, sym("new_hp")]
            ]
          ],
          [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("new_hp")],
          [sym("ret")]
        ]
      ]
    ]
  ];
}

/** Path B of `rt_gc_run`: 2-Gen minor GC (when no major request and nursery survivors fit in old-gen); promotes nursery live set into old-gen then publishes the new bump. */
// local
function xaAirRtW1sRtGcRunPathBForm(acrPoolP: unknown): unknown {
  return [sym("if"), [sym("and"), [sym("=="), sym("maj_req"), 0n], [sym("!="), sym("ns"), 0n], [sym("!="), sym("os"), 0n]], [sym("let*"), [[sym("b_oe"), sym("i64"), (
    al_truthy(acrPoolP)
      ? [sym("call"), "rt_acr_old_soft_end", sym("tc"), sym("os"), sym("oe"), sym("nsz")]
      : sym("oe")
  )], [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]], [sym("lim_oe"), sym("i64"), [sym("if"), [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), [sym("-"), sym("b_oe"), sym("os")], sym("mcap")]], [sym("+"), sym("os"), sym("mcap")], sym("b_oe")]]], [sym("if"), [sym("u<="), [sym("+"), sym("ob"), sym("used_n")], sym("lim_oe")], [sym("let"), [[sym("to_slot"), sym("i64"), [sym("+"), sym("tc"), 56n]], [sym("scan_s"), sym("i64"), sym("ob")], [sym("nsz_cur"), sym("i64"), [sym("if"), [sym("u>"), sym("ne"), sym("ns")], [sym("-"), sym("ne"), sym("ns")], 0n]]], [sym("if"), [sym("=="), sym("ob"), sym("os")], [sym("call-void"), "rt_w1s_thp_hint_heap", sym("os"), [sym("-"), sym("oe"), sym("os")]]], [sym("call-void"), "rt_w1s_gc_scan_all_roots_minor", sym("tc"), sym("ns"), sym("nsz_cur"), sym("to_slot")], [sym("let"), [[sym("new_ob"), sym("i64"), [sym("call"), "rt_w1s_gc_scan_minor_loop", sym("scan_s"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n], sym("ns"), sym("nsz_cur")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n, sym("new_ob")], [sym("call-void"), "rt_w1s_gc_sweep_syms_2gen", sym("tc"), sym("ns"), sym("ne"), 0n, 0n, 0n], [sym("call-void"), "rt_w1s_fut_weak_sweep", sym("tc"), sym("ns"), sym("ne"), sym("os"), sym("oe"), 0n], [sym("tc-store"), sym("remset-count"), 0n], [sym("tc-store"), sym("gc-minor-cnt"), [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], 1n]], [sym("tc-store"), sym("gc-bytes-live"), [sym("-"), sym("new_ob"), sym("os")]], [sym("if"), [sym("and"), [sym("!="), sym("alt_s"), 0n], [sym("=="), [sym("and"), sym("alt_s"), 1n], 0n], [sym("!="), sym("alt_s"), sym("os")], [sym("u>"), sym("alt_e"), sym("alt_s")]], [sym("progn"), [sym("if"), [sym("u>"), [sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")], [sym("progn"), [sym("call-void"), "rt_w1s_nursery_unmap", sym("ns"), sym("ne")], [sym("set!"), sym("ns"), sym("alt_s")], [sym("set!"), sym("ne"), sym("alt_e")], [sym("tc-store"), sym("nursery-start"), sym("alt_s")], [sym("tc-store"), sym("nursery-end"), sym("alt_e")], [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("alt_e"), sym("alt_s")]]], [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]], [sym("tc-store"), sym("old-alt-start"), 0n], [sym("tc-store"), sym("old-alt-end"), 0n]]], ...(
    al_truthy(acrPoolP)
      ? [xaAirRtW1sAcrGrowYoung([sym("-"), sym("new_ob"), sym("scan_s")])]
      : null
  ), [sym("set!"), sym("ne"), [sym("call"), "rt_w1s_nursery_next_end", sym("ns"), sym("ne"), [sym("-"), sym("new_ob"), sym("scan_s")]]], [sym("tc-store"), sym("nursery-end"), sym("ne")], [sym("hp-set"), sym("ns")], [sym("hl-set"), sym("ne")], [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n, sym("ne")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("ns")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, sym("ns")]]], [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")], [sym("ret")]]]]]];
}

/**
 * Move an emptied ACR nursery only after all roots and weak objects have been processed; surv-expr names the bytes
 * the collection promoted (a minor one's, 0 after a major one), rt_acr_nursery_grow's evidence of surviving data.
 */
// local
function xaAirRtW1sAcrGrowYoung(survExpr: unknown): unknown {
  return [sym("if"), [sym("=="), sym("want_sz"), -1n], xaAirRtW1sAcrReturnArenaForm(), [sym("let*"), [[sym("req_w"), sym("i64"), [sym("if"), [sym(">"), sym("want_sz"), 0n], sym("want_sz"), sym("maj_req")]], [sym("want"), sym("i64"), [sym("if"), [sym("and"), [sym("u>="), sym("req_w"), [sym("shr"), sym("nsz"), 1n]], [sym("u<="), sym("req_w"), 131072n]], sym("req_w"), 0n]], [sym("gw"), sym("i64"), [sym("if"), [sym("and"), [sym(">"), [sym("tc-load"), sym("arena-depth")], 0n], [sym("u>="), sym("want"), 16384n]], [sym("if"), [sym("u<="), sym("want"), 49152n], 24576n, [sym("if"), [sym("u<="), sym("want"), 98304n], 49152n, sym("want")]], sym("want")]], [sym("tgt"), sym("i64"), [sym("if"), [sym("u<="), sym("want"), 49152n], 65536n, [sym("if"), [sym("u<="), sym("want"), 98304n], 131072n, 262144n]]], [sym("storm"), sym("i64"), [sym("if"), [sym("and"), [sym(">"), [sym("tc-load"), sym("arena-depth")], 0n], [sym("!="), sym("want"), 0n], [sym(">"), [sym("*"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0n], sym("tgt")], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_budget"]], 0n]]], 1n, 0n]]], [sym("if"), [sym("and"), [sym("=="), sym("alt_s"), 0n], [sym("u>="), sym("nsz"), 16384n], [sym("or"), [sym("u>="), sym("used_n"), [sym("shr"), sym("nsz"), 1n]], [sym("!="), sym("want"), 0n]]], [sym("let"), [[sym("next"), sym("i64"), [sym("if"), [sym("!="), sym("storm"), 0n], 0n, [sym("call"), "rt_acr_nursery_grow", sym("ns"), sym("nsz"), sym("gw"), survExpr]]]], [sym("if"), [sym("!="), sym("next"), 0n], [sym("progn"), [sym("set!"), sym("ns"), sym("next")], [sym("set!"), sym("ne"), [sym("tc-load"), sym("nursery-end")]]], [sym("if"), [sym(">"), sym("want_sz"), 0n], [sym("progn"), xaAirRtW1sAcrBorrowArenaForm(sym("want_sz")), [sym("if"), [sym("=="), [sym("tc-load"), sym("nursery-size")], sym("nsz")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n, sym("nsz")]]]]]]]]];
}

/** Path C to-space allocation statement: stock calls sys mmap verbatim; ACR rounds <= 2 MiB to a power-of-2 bucket (also clamping any non-power-of-2 doubling overshoot when need <= 2 MiB) and draws from rt_acr_old_alloc. */
// local
function xaAirRtW1sRtGcRunPathCAlloc(acrPoolP: unknown): unknown {
  if (al_truthy(acrPoolP)) {
    return [
      sym("if"),
      [sym("=="), sym("new_old"), 0n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("and"), [sym("u<="), sym("need"), 2097152n], [sym("u>"), sym("new_sz"), 2097152n]],
          [sym("set!"), sym("new_sz"), 2097152n]
        ],
        [
          sym("if"),
          [sym("u<="), sym("new_sz"), 65536n],
          [sym("set!"), sym("new_sz"), 65536n],
          [
            sym("if"),
            [sym("u<="), sym("new_sz"), 131072n],
            [sym("set!"), sym("new_sz"), 131072n],
            [
              sym("if"),
              [sym("u<="), sym("new_sz"), 262144n],
              [sym("set!"), sym("new_sz"), 262144n],
              [
                sym("if"),
                [sym("u<="), sym("new_sz"), 524288n],
                [sym("set!"), sym("new_sz"), 524288n],
                [
                  sym("if"),
                  [sym("u<="), sym("new_sz"), 1048576n],
                  [sym("set!"), sym("new_sz"), 1048576n],
                  [sym("if"), [sym("u<="), sym("new_sz"), 2097152n], [sym("set!"), sym("new_sz"), 2097152n]]
                ]
              ]
            ]
          ]
        ],
        [sym("set!"), sym("new_old"), [sym("call"), "rt_acr_old_alloc", sym("new_sz")]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("new_old"), 0n], [sym("u>"), sym("new_old"), -4096n]],
          [
            sym("let"),
            [
              [
                sym("min_sz"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), [sym("arch-id")], 1n],
                  [sym("and"), [sym("+"), sym("need0"), 16383n], -16384n],
                  [sym("and"), [sym("+"), sym("need0"), 4095n], -4096n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u<"), sym("min_sz"), sym("new_sz")],
              [
                sym("progn"),
                [sym("set!"), sym("new_sz"), sym("min_sz")],
                [sym("set!"), sym("new_old"), [sym("sys"), sym("mmap"), 0n, sym("new_sz"), 3n, 34n, -1n, 0n]]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("new_old"), 0n], [sym("u>"), sym("new_old"), -4096n]],
          [
            sym("progn"),
            [sym("tc-store"), sym("is-major"), 0n],
            [sym("call-void"), "rt_gc_oom"],
            [sym("ret")]
          ]
        ]
      ]
    ];
  } else {
    return [
      sym("if"),
      [sym("=="), sym("new_old"), 0n],
      [
        sym("progn"),
        [sym("set!"), sym("new_old"), [sym("sys"), sym("mmap"), 0n, sym("new_sz"), 3n, 34n, -1n, 0n]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("new_old"), 0n], [sym("u>"), sym("new_old"), -4096n]],
          [
            sym("let"),
            [
              [
                sym("min_sz"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), [sym("arch-id")], 1n],
                  [sym("and"), [sym("+"), sym("need0"), 16383n], -16384n],
                  [sym("and"), [sym("+"), sym("need0"), 4095n], -4096n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u<"), sym("min_sz"), sym("new_sz")],
              [
                sym("progn"),
                [sym("set!"), sym("new_sz"), sym("min_sz")],
                [sym("set!"), sym("new_old"), [sym("sys"), sym("mmap"), 0n, sym("new_sz"), 3n, 34n, -1n, 0n]]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("new_old"), 0n], [sym("u>"), sym("new_old"), -4096n]],
          [
            sym("progn"),
            [sym("tc-store"), sym("is-major"), 0n],
            [sym("call-void"), "rt_gc_oom"],
            [sym("ret")]
          ]
        ]
      ]
    ];
  }
}

/** Path C of `rt_gc_run`: 2-gen major GC head (sizing, ring-region bookkeeping, to-space allocation); delegates the actual root-scan/copy/finalize sequence to `xa-air-rt-w1s-rt-gc-run-path-c-inner`. */
// local
function xaAirRtW1sRtGcRunPathCForm(acrPoolP: unknown): unknown {
  return cons(
    sym("let*"),
    cons(
      [
        [
          sym("old_used"),
          sym("i64"),
          [sym("if"), [sym("u>="), sym("ob"), sym("os")], [sym("-"), sym("ob"), sym("os")], 0n]
        ],
        [sym("extra_need"), sym("i64"), [sym("if"), [sym(">"), sym("maj_req"), 1n], sym("maj_req"), 0n]],
        [
          sym("need0"),
          sym("i64"),
          [sym("+"), [sym("+"), [sym("+"), sym("old_used"), sym("used_n")], sym("extra_need")], 4096n]
        ],
        [sym("room"), sym("i64"), [sym("call"), "rt_w1s_req_room", sym("extra_need")]],
        [
          sym("need"),
          sym("i64"),
          [sym("if"), [sym("u>"), sym("room"), sym("need0")], sym("room"), sym("need0")]
        ],
        [sym("semi0"), sym("i64"), [sym("tc-load"), sym("semi-size")]],
        [
          sym("new_sz0"),
          sym("i64"),
          [
            sym("if"),
            [sym("u<"), [sym("+"), sym("semi0"), sym("nsz")], 65536n],
            65536n,
            [sym("+"), sym("semi0"), sym("nsz")]
          ]
        ],
        [
          sym("new_sz"),
          sym("i64"),
          [sym("if"), [sym("u>"), sym("new_sz0"), 4294967296n], 4294967296n, sym("new_sz0")]
        ],
        [sym("ring_keep"), sym("i64"), [sym("and"), sym("alt_s"), 1n]],
        [sym("ring_use"), sym("i64"), 0n],
        [sym("ring_sz"), sym("i64"), 0n],
        [sym("new_old"), sym("i64"), 0n]
      ],
      append(
        (
          al_truthy(acrPoolP)
            ? [
              [
                sym("if"),
                [sym("u<="), sym("new_sz"), 65536n],
                [sym("set!"), sym("new_sz"), 65536n],
                [
                  sym("if"),
                  [sym("u<="), sym("new_sz"), 131072n],
                  [sym("set!"), sym("new_sz"), 131072n],
                  [
                    sym("if"),
                    [sym("u<="), sym("new_sz"), 262144n],
                    [sym("set!"), sym("new_sz"), 262144n],
                    [
                      sym("if"),
                      [sym("u<="), sym("new_sz"), 524288n],
                      [sym("set!"), sym("new_sz"), 524288n],
                      [
                        sym("if"),
                        [sym("u<="), sym("new_sz"), 1048576n],
                        [sym("set!"), sym("new_sz"), 1048576n],
                        [sym("if"), [sym("u<="), sym("new_sz"), 2097152n], [sym("set!"), sym("new_sz"), 2097152n]]
                      ]
                    ]
                  ]
                ]
              ]
            ]
            : null
        ),
        [
          [
            sym("while"),
            [sym("u<"), sym("new_sz"), sym("need")],
            [
              sym("if"),
              [sym("u>="), sym("new_sz"), 4294967296n],
              [
                sym("if"),
                [sym("u>"), sym("need"), 8589934592n],
                [
                  sym("progn"),
                  [sym("tc-store"), sym("is-major"), 0n],
                  [sym("call-void"), "rt_gc_oom"],
                  [sym("ret")]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("ns_need"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("=="), [sym("arch-id")], 1n],
                        [sym("and"), [sym("+"), sym("need"), 16383n], -16384n],
                        [sym("and"), [sym("+"), sym("need"), 4095n], -4096n]
                      ]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("new_sz"),
                    [sym("if"), [sym("u>"), sym("ns_need"), 8589934592n], 8589934592n, sym("ns_need")]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("dbl"), sym("i64"), [sym("shl"), sym("new_sz"), 1n]]],
                [
                  sym("set!"),
                  sym("new_sz"),
                  [sym("if"), [sym("u>"), sym("dbl"), 4294967296n], 4294967296n, sym("dbl")]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("ring_keep"), 0n],
            [
              sym("let"),
              [[sym("cur_rsz"), sym("i64"), [sym("-"), sym("alt_e"), [sym("and"), sym("alt_s"), -2n]]]],
              [
                sym("if"),
                [sym("u<="), sym("new_sz"), sym("cur_rsz")],
                [
                  sym("progn"),
                  [sym("set!"), sym("new_old"), [sym("and"), sym("alt_s"), -2n]],
                  [sym("set!"), sym("ring_use"), 1n],
                  [sym("set!"), sym("ring_sz"), sym("cur_rsz")]
                ],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1s_ring_leave", sym("os"), sym("oe")],
                  [sym("set!"), sym("ring_keep"), 0n],
                  [sym("set!"), sym("alt_s"), 0n],
                  [sym("set!"), sym("alt_e"), 0n]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("new_old"), 0n],
              [sym("=="), sym("alt_s"), 0n],
              [sym("!="), [sym("call"), "rt_w1s_ring_ok", sym("ns")], 0n]
            ],
            [
              sym("let"),
              [[sym("rcap"), sym("i64"), [sym("call"), "rt_w1s_ring_cap"]]],
              [
                sym("if"),
                [sym("and"), [sym(">"), sym("rcap"), 0n], [sym("u<="), sym("new_sz"), sym("rcap")]],
                [
                  sym("let"),
                  [[sym("rm"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("rcap"), 3n, 16418n, -1n, 0n]]],
                  [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("rm"), 0n], [sym("u<="), sym("rm"), -4096n]],
                    [
                      sym("progn"),
                      [sym("set!"), sym("new_old"), sym("rm")],
                      [sym("set!"), sym("ring_use"), 1n],
                      [sym("set!"), sym("ring_sz"), sym("rcap")]
                    ]
                  ]
                ]
              ]
            ]
          ],
          xaAirRtW1sRtGcRunPathCAlloc(acrPoolP),
          [sym("call-void"), "rt_w1s_thp_hint_heap", sym("new_old"), sym("new_sz")],
          [sym("progn"), xaAirRtW1sRtGcRunPathCInner(acrPoolP)]
        ]
      )
    )
  );
}

/** Path C old-space release statement: stock unmaps os directly; ACR checks the VMA-split flag at TC+184 and recycles unsplit slabs via rt_acr_old_free. */
// local
function xaAirRtW1sRtGcRunPathCFreeOs(acrPoolP: unknown): unknown {
  if (al_truthy(acrPoolP)) {
    return [
      sym("if"),
      [sym("=="), sym("ring_keep"), 0n],
      [
        sym("let"),
        [
          [
            sym("os_split"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 184n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("os_split"), 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 184n]], 0n, 0n]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
          [
            sym("if"),
            [sym("!="), sym("os_split"), 0n],
            [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]],
            [
              sym("call-void"),
              "rt_acr_old_free",
              sym("os"),
              [sym("-"), sym("oe"), sym("os")],
              [
                sym("if"),
                [sym("u>="), sym("ob"), sym("os")],
                [sym("-"), sym("ob"), sym("os")],
                [sym("-"), sym("oe"), sym("os")]
              ]
            ]
          ]
        ]
      ]
    ];
  } else {
    return [
      sym("if"),
      [
        sym("and"),
        [sym("!="), sym("os"), 0n],
        [sym("u>"), sym("oe"), sym("os")],
        [sym("=="), sym("ring_keep"), 0n]
      ],
      [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]]
    ];
  }
}

/** Path C plain to-space trim statement: stock trims all plain old-gens; ACR leaves pooled <= 2 MiB power-of-2 slabs untrimmed so they recycle intact (rt_acr_old_soft_end then bounds what minor collections promote into one). */
// local
function xaAirRtW1sRtGcRunPathCTrim(acrPoolP: unknown): unknown {
  if (al_truthy(acrPoolP)) {
    return [
      sym("if"),
      [
        sym("or"),
        [sym("u>"), sym("new_sz"), 2097152n],
        [sym("u<"), sym("new_sz"), 65536n],
        [sym("!="), [sym("and"), sym("new_sz"), [sym("-"), sym("new_sz"), 1n]], 0n]
      ],
      [
        sym("call-void"),
        "rt_w1s_old_trim",
        sym("new_old"),
        sym("new_sz"),
        [sym("-"), sym("final_to"), sym("new_old")],
        sym("extra_need"),
        sym("ysz")
      ]
    ];
  } else {
    return [
      sym("call-void"),
      "rt_w1s_old_trim",
      sym("new_old"),
      sym("new_sz"),
      [sym("-"), sym("final_to"), sym("new_old")],
      sym("extra_need"),
      sym("ysz")
    ];
  }
}

/** Path C inner body of `rt_gc_run`: scans roots, drives the major copy loop, sweeps syms/weaks/sbin, retunes old-gen, and either plain-trims or ring-rolls the to-space. */
// local
function xaAirRtW1sRtGcRunPathCInner(acrPoolP: unknown): unknown {
  return [sym("let*"), [[sym("tmp_slot"), sym("ptr"), [sym("alloca"), 8n]], [sym("to_slot"), sym("i64"), [sym("ptr->i64"), sym("tmp_slot")]], [sym("nsz_cur"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("ne"), sym("ns")]], [sym("-"), sym("ne"), sym("ns")], 0n]], [sym("osz_cur"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]], [sym("-"), sym("oe"), sym("os")], 0n]]], [sym("store"), sym("i64"), sym("tmp_slot"), 0n, sym("new_old")], [sym("call-void"), "rt_w1s_gc_scan_all_roots", sym("tc"), sym("ns"), sym("ne"), sym("os"), sym("oe"), sym("to_slot"), 1n, 0n], [sym("let*"), [[sym("to_p0"), sym("i64"), (
    al_truthy(acrPoolP)
      ? [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]
      : [sym("load"), sym("i64"), sym("tmp_slot"), 0n]
  )], [sym("final_to"), sym("i64"), [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n], 0n], [sym("call"), "rt_w1s_gc_scan_major_loop", sym("new_old"), sym("to_p0"), sym("ns"), sym("nsz_cur"), sym("os"), sym("osz_cur")], [sym("call"), "rt_w1s_gc_scan_major_loop_sbin", sym("new_old"), sym("to_p0"), sym("ns"), sym("nsz_cur"), sym("os"), sym("osz_cur")]]]], [sym("call-void"), "rt_w1s_gc_sweep_syms_2gen", sym("tc"), sym("ns"), sym("ne"), sym("os"), sym("oe"), 1n], [sym("call-void"), "rt_w1s_fut_weak_sweep", sym("tc"), sym("ns"), sym("ne"), sym("os"), sym("oe"), 1n], [sym("call-void"), "rt_w1s_sbin_sweep", sym("tc")], xaAirRtW1sRtGcRunPathCFreeOs(acrPoolP), [sym("tc-store"), sym("old-start"), sym("new_old")], [sym("tc-store"), sym("old-end"), [sym("+"), sym("new_old"), sym("new_sz")]], [sym("tc-store"), sym("old-bump"), sym("final_to")], [sym("let*"), [[sym("live_o"), sym("i64"), [sym("-"), sym("final_to"), sym("new_old")]], [sym("s_need"), sym("i64"), [sym("shl"), sym("live_o"), 1n]], [sym("s_cur0"), sym("i64"), [sym("if"), [sym("u<"), sym("nsz"), 65536n], 65536n, sym("nsz")]], [sym("s_cur"), sym("i64"), [sym("if"), [sym("u>"), sym("s_cur0"), 2147483648n], 2147483648n, sym("s_cur0")]]], [sym("while"), [sym("and"), [sym("u<="), sym("s_cur"), sym("s_need")], [sym("u<"), sym("s_cur"), 2147483648n]], [sym("let"), [[sym("sd"), sym("i64"), [sym("shl"), sym("s_cur"), 1n]]], [sym("set!"), sym("s_cur"), [sym("if"), [sym("u>"), sym("sd"), 2147483648n], 2147483648n, sym("sd")]]]], [sym("tc-store"), sym("semi-size"), sym("s_cur")], [sym("tc-store"), sym("gc-bytes-live"), sym("live_o")]], [sym("tc-store"), sym("remset-count"), 0n], [sym("tc-store"), sym("gc-major-cnt"), [sym("+"), [sym("tc-load"), sym("gc-major-cnt")], 1n]], [sym("if"), [sym("and"), [sym("!="), sym("alt_s"), 0n], [sym("=="), sym("ring_keep"), 0n], [sym("!="), sym("alt_s"), sym("os")], [sym("u>"), sym("alt_e"), sym("alt_s")]], [sym("if"), [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), [sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")]], [sym("progn"), [sym("call-void"), "rt_w1s_nursery_unmap", sym("ns"), sym("ne")], [sym("set!"), sym("ns"), sym("alt_s")], [sym("set!"), sym("ne"), sym("alt_e")], [sym("tc-store"), sym("nursery-start"), sym("alt_s")], [sym("tc-store"), sym("nursery-end"), sym("alt_e")], [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("alt_e"), sym("alt_s")]]], [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]]], [sym("tc-store"), sym("old-alt-start"), 0n], [sym("tc-store"), sym("old-alt-end"), 0n], ...(
    al_truthy(acrPoolP)
      ? [
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
          [
            sym("let"),
            [
              [
                sym("pol"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_max"]], 0n]
              ],
              [
                sym("bfl"),
                sym("i64"),
                [
                  sym("and"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n],
                  4611686018427387904n
                ]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]],
              0n,
              [
                sym("or"),
                [sym("if"), [sym("<"), sym("pol"), 0n], [sym("-"), 0n, sym("pol")], sym("pol")],
                sym("bfl")
              ]
            ]
          ]
        ],
        xaAirRtW1sAcrGrowYoung(0n)
      ]
      : null
  ), [sym("if"), [sym("!="), sym("ns"), 0n], [sym("progn"), [sym("set!"), sym("ne"), [sym("call"), "rt_w1s_nursery_soft_end", sym("ns"), sym("ne")]], [sym("tc-store"), sym("nursery-end"), sym("ne")], [sym("hp-set"), sym("ns")], [sym("hl-set"), sym("ne")], [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n, sym("ne")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("ns")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, sym("ns")]]], [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")]]], [sym("let"), [[sym("ysz"), sym("i64"), [sym("if"), [sym("!="), sym("ns"), 0n], [sym("-"), sym("ne"), sym("ns")], 0n]]], [sym("if"), [sym("=="), sym("ring_use"), 0n], xaAirRtW1sRtGcRunPathCTrim(acrPoolP), [sym("progn"), [sym("tc-store"), sym("old-end"), [sym("+"), sym("new_old"), [sym("call"), "rt_w1s_old_keep", sym("new_sz"), [sym("-"), sym("final_to"), sym("new_old")], sym("extra_need"), sym("ysz")]]], [sym("if"), [sym("!="), sym("ring_keep"), 0n], [sym("progn"), [sym("tc-store"), sym("old-alt-start"), [sym("or"), sym("os"), 1n]], [sym("tc-store"), sym("old-alt-end"), [sym("+"), sym("os"), sym("ring_sz")]]], [sym("let"), [[sym("rm2"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("ring_sz"), 3n, 16418n, -1n, 0n]]], [sym("if"), [sym("and"), [sym(">"), sym("rm2"), 0n], [sym("u<="), sym("rm2"), -4096n]], [sym("progn"), [sym("tc-store"), sym("old-alt-start"), [sym("or"), sym("rm2"), 1n]], [sym("tc-store"), sym("old-alt-end"), [sym("+"), sym("rm2"), sym("ring_sz")]]], [sym("let*"), [[sym("oe0"), sym("i64"), [sym("tc-load"), sym("old-end")]], [sym("te"), sym("i64"), [sym("+"), sym("new_old"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], [sym("and"), [sym("+"), [sym("-"), sym("oe0"), sym("new_old")], 16383n], -16384n], [sym("and"), [sym("+"), [sym("-"), sym("oe0"), sym("new_old")], 4095n], -4096n]]]]], [sym("if"), [sym("u<"), sym("te"), [sym("+"), sym("new_old"), sym("ring_sz")]], [sym("sys-void"), sym("munmap"), sym("te"), [sym("-"), [sym("+"), sym("new_old"), sym("ring_sz")], sym("te")]]]]]]]]], [sym("let"), [[sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]]], [sym("if"), [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), [sym("+"), [sym("-"), sym("final_to"), sym("new_old")], sym("extra_need")], sym("mcap")]], [sym("call-void"), "rt_gc_oom"]]]]]];
}

/** Build either stock `rt_gc_run` (acr-pool-p = nil, exact original form) or ACR's pooled `rt_acr_gc_run` (acr-pool-p = t). */
export function xaAirRtW1sRtGcRunFormFor(acrPoolP: unknown): unknown {
  return append(
    [sym("routine"), (al_truthy(acrPoolP) ? "rt_acr_gc_run" : "rt_gc_run"), null, sym("->"), null],
    xaAirRtW1sRtGcRunPiece1(),
    xaAirRtW1sRtGcRunPiece2(acrPoolP)
  );
}

/** Rebuilds the oversized stock `rt_gc_run` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original. */
// local
function xaAirRtW1sRtGcRunForm(): unknown {
  return xaAirRtW1sRtGcRunFormFor(null);
}

/** Piece 1 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form. */
// local
function xaAirRtW1sRtW1sParseLispCorePiece1(): unknown {
  return [
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("src")], 7n], 2n],
      [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
    ]
  ];
}

/** Piece 2 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form; constructs the top-level `(let ...)` with same-shard sub-helpers for the dispatch/while/close/atom branches so each `def-` stays <= 140 LOC. */
// local
function xaAirRtW1sRtW1sParseLispCorePiece2(): unknown {
  return [
    [
      sym("let"),
      [
        [
          sym("slen"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("src")], 2n]], 8n]
        ],
        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
        [sym("is_sb"), sym("b1"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]]
      ],
      [
        sym("if"),
        sym("is_sb"),
        [
          sym("let"),
          [
            [
              sym("slim"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]],
            [sym("call-void"), "rt_sb_stack_err"]
          ],
          [
            sym("let"),
            [
              [
                sym("f"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n],
                  [sym("+"), sym("slen"), 1n]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n, sym("f")],
            [sym("if"), [sym("<"), sym("f"), 0n], [sym("call-void"), "rt_sandbox_fuel_err"]]
          ]
        ]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69752n]], 0n], 0n],
          [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n]
        ],
        [sym("call-void"), "rt_w1s_pl_cache_syms", sym("tc")]
      ],
      xaAirRtW1sRtW1sParseLispCoreMainForm()
    ]
  ];
}

/** Inner `(let* ...)` body of `rt_w1s_parse_lisp_core`: binds every scanner state variable, skips a shebang on line 0, drives the main scanner `while`, and tail-returns the reversed accumulator. */
// local
function xaAirRtW1sRtW1sParseLispCoreMainForm(): unknown {
  return [
    sym("let*"),
    [
      [
        sym("has_cache"),
        sym("b1"),
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69752n]], 0n], 0n]
      ],
      [
        sym("sym_q"),
        sym("val"),
        [
          sym("if"),
          sym("has_cache"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69752n]], 0n],
          [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_quote"]]
        ]
      ],
      [
        sym("sym_qq"),
        sym("val"),
        [
          sym("if"),
          sym("has_cache"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69760n]], 0n],
          [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_qq"]]
        ]
      ],
      [
        sym("sym_unq"),
        sym("val"),
        [
          sym("if"),
          sym("has_cache"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69768n]], 0n],
          [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_unq"]]
        ]
      ],
      [
        sym("sym_unqs"),
        sym("val"),
        [
          sym("if"),
          sym("has_cache"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69776n]], 0n],
          [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_unqs"]]
        ]
      ],
      [
        sym("sym_dot"),
        sym("val"),
        [
          sym("if"),
          sym("has_cache"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69784n]], 0n],
          [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_dot"]]
        ]
      ],
      [
        sym("sym_veclit"),
        sym("val"),
        [
          sym("if"),
          sym("has_cache"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69792n]], 0n],
          [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_veclit"]]
        ]
      ],
      [sym("delim_p"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1s_pl_delim"]]],
      [sym("kbuf_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
      [sym("kstk_ovf"), sym("val"), [null]],
      [sym("depth"), sym("i64"), 0n],
      [sym("cur_k"), sym("i64"), 0n],
      [sym("stk"), sym("val"), [null]],
      [sym("cur_items"), sym("val"), [null]],
      [sym("qstk"), sym("val"), [null]],
      [sym("cur_q"), sym("val"), [null]],
      [sym("idx"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym(">="), sym("slen"), 2n],
      [
        sym("let"),
        [[sym("sb_p"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("src")], 2n], 16n]]],
        [
          sym("if"),
          [
            sym("and"),
            [
              sym("=="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sb_p")], 0n]],
              35n
            ],
            [
              sym("=="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sb_p")], 1n]],
              33n
            ]
          ],
          [
            sym("progn"),
            [sym("set!"), sym("idx"), 2n],
            [
              sym("while"),
              [sym("<"), sym("idx"), sym("slen")],
              [
                sym("let"),
                [
                  [
                    sym("ch"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sb_p")], sym("idx")]]
                  ]
                ],
                [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]],
                [sym("if"), [sym("=="), sym("ch"), 10n], [sym("break")]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("while"),
      [sym("<"), sym("idx"), sym("slen")],
      [sym("if"), sym("is_sb"), [sym("call-void"), "rt_w1s_sb_tick"]],
      xaAirRtW1sRtW1sParseLispCoreScanBody()
    ],
    [
      sym("if"),
      [sym("or"), [sym("!="), sym("depth"), 0n], [sym("!="), [sym("val->i64"), sym("cur_q")], 7n]],
      [
        sym("progn"),
        [sym("call-void"), "rt_w1s_pl_err", [sym("data"), "rt_d_w1s_pl_uncl"]],
        [sym("ret"), [null]]
      ]
    ],
    [sym("tailcall"), "rt_fbip_reverse", sym("cur_items")]
  ];
}

/** One scan iteration of `rt_w1s_parse_lisp_core`: skips whitespace, dispatches line comment, prefix quote, open list/vec, then delegates the close-paren / string / atom parse/attach-item work to further same-shard sub-helpers. */
// local
function xaAirRtW1sRtW1sParseLispCoreScanBody(): unknown {
  return [
    sym("let"),
    [[sym("base_p"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("src")], 2n], 16n]]],
    [
      sym("while"),
      [sym("<"), sym("idx"), sym("slen")],
      [
        sym("let"),
        [
          [
            sym("wc"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("idx")]]
          ]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("delim_p")], sym("wc")]],
            2n
          ],
          [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]],
          [sym("break")]
        ]
      ]
    ],
    [sym("if"), [sym(">="), sym("idx"), sym("slen")], [sym("break")]],
    [
      sym("let"),
      [
        [
          sym("c"),
          sym("i64"),
          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("idx")]]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("c"), 59n],
        [
          sym("let"),
          [
            [
              sym("nl"),
              sym("i64"),
              [
                sym("sar"),
                [
                  sym("val->i64"),
                  [
                    sym("call"),
                    "rt_w1d_find_byte_short",
                    [sym("i64->ptr"), sym("base_p")],
                    [sym("+"), sym("idx"), 1n],
                    sym("slen"),
                    10n
                  ]
                ],
                3n
              ]
            ]
          ],
          [
            sym("set!"),
            sym("idx"),
            [sym("if"), [sym("<"), sym("nl"), 0n], sym("slen"), [sym("+"), sym("nl"), 1n]]
          ],
          [sym("continue")]
        ]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("c"), 39n], [sym("=="), sym("c"), 96n], [sym("=="), sym("c"), 44n]],
        [
          sym("let"),
          [
            [
              sym("qsym"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), sym("c"), 39n],
                sym("sym_q"),
                [sym("if"), [sym("=="), sym("c"), 96n], sym("sym_qq"), sym("sym_unq")]
              ]
            ]
          ],
          [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("c"), 44n],
              [sym("<"), sym("idx"), sym("slen")],
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("idx")]],
                64n
              ]
            ],
            [
              sym("progn"),
              [sym("set!"), sym("qsym"), sym("sym_unqs")],
              [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
            ]
          ],
          [sym("set!"), sym("cur_q"), [sym("call"), "rt_b_cons", sym("qsym"), sym("cur_q")]],
          [sym("continue")]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("is_vec_open"),
            sym("b1"),
            [
              sym("and"),
              [sym("=="), sym("c"), 35n],
              [sym("<"), [sym("+"), sym("idx"), 1n], sym("slen")],
              [
                sym("=="),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], [sym("+"), sym("idx"), 1n]]
                ],
                40n
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("c"), 40n], sym("is_vec_open")],
          [
            sym("progn"),
            [sym("set!"), sym("idx"), [sym("+"), sym("idx"), [sym("if"), sym("is_vec_open"), 2n, 1n]]],
            [sym("set!"), sym("stk"), [sym("call"), "rt_b_cons", sym("cur_items"), sym("stk")]],
            [sym("set!"), sym("cur_items"), [null]],
            [
              sym("if"),
              [sym("<"), sym("depth"), 512n],
              [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("kbuf_i")], sym("depth"), 8n, 0n, sym("cur_k")],
              [
                sym("set!"),
                sym("kstk_ovf"),
                [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("cur_k"), 3n]], sym("kstk_ovf")]
              ]
            ],
            [sym("set!"), sym("depth"), [sym("+"), sym("depth"), 1n]],
            [sym("set!"), sym("cur_k"), [sym("if"), sym("is_vec_open"), 2n, 1n]],
            [sym("set!"), sym("qstk"), [sym("call"), "rt_b_cons", sym("cur_q"), sym("qstk")]],
            [sym("set!"), sym("cur_q"), [null]],
            [sym("continue")]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [sym("item"), sym("val"), [null]],
          [sym("is_dot"), sym("i64"), 0n],
          [sym("have_item"), sym("i64"), 0n]
        ],
        [sym("if"), [sym("=="), sym("c"), 41n], xaAirRtW1sRtW1sParseLispCoreCloseParenBody()],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("have_item"), 0n],
            [sym("or"), [sym("=="), sym("c"), 34n], [sym("=="), sym("c"), 124n]]
          ],
          xaAirRtW1sRtW1sParseLispCoreStringBody()
        ],
        [sym("if"), [sym("=="), sym("have_item"), 0n], xaAirRtW1sRtW1sParseLispCoreAtomBody()],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur_q")], 7n],
          [
            sym("let"),
            [[sym("qc"), sym("val"), sym("cur_q")]],
            [sym("set!"), sym("is_dot"), 0n],
            [
              sym("while"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("qc")], 7n], 1n],
              [
                sym("let"),
                [
                  [sym("qhead"), sym("val"), [sym("call"), "rt_b_car", sym("qc")]],
                  [sym("wrap"), sym("val"), [sym("call"), "rt_b_cons", sym("item"), [null]]]
                ],
                [sym("set!"), sym("item"), [sym("call"), "rt_b_cons", sym("qhead"), sym("wrap")]],
                [sym("set!"), sym("qc"), [sym("call"), "rt_b_cdr", sym("qc")]]
              ]
            ],
            [sym("set!"), sym("cur_q"), [null]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("b8"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("cur_k"), 4n], 0n], 8n, 0n]],
            [
              sym("b4"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("is_dot"), 0n], [sym("!="), [sym("and"), sym("cur_k"), 64n], 0n]],
                4n,
                0n
              ]
            ]
          ],
          [sym("set!"), sym("cur_k"), [sym("or"), [sym("and"), sym("cur_k"), 67n], sym("b8"), sym("b4"), 64n]]
        ],
        [sym("set!"), sym("cur_items"), [sym("call"), "rt_b_cons", sym("item"), sym("cur_items")]]
      ]
    ]
  ];
}

/** Close-paren (`)`) handler body of the parse-lisp scanner: pops one list frame, validates dangling quote state, reverses the accumulated items, and materialises vectors / dotted / proper lists before marking have_item. */
// local
function xaAirRtW1sRtW1sParseLispCoreCloseParenBody(): unknown {
  return [
    sym("progn"),
    [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]],
    [
      sym("if"),
      [sym("=="), sym("depth"), 0n],
      [
        sym("progn"),
        [
          sym("call-void"),
          "rt_w1s_pl_err_suffix",
          sym("src"),
          sym("idx"),
          sym("slen"),
          [sym("data"), "rt_d_w1s_pl_unexp"]
        ],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("if"),
      [sym("!="), [sym("val->i64"), sym("cur_q")], 7n],
      [
        sym("progn"),
        [
          sym("call-void"),
          "rt_w1s_pl_err_suffix",
          sym("src"),
          sym("idx"),
          sym("slen"),
          [sym("data"), "rt_d_w1s_pl_dang"]
        ],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("fl"), sym("i64"), sym("cur_k")],
        [sym("fkind"), sym("i64"), [sym("and"), sym("fl"), 3n]],
        [sym("dot_penult"), sym("b1"), [sym("!="), [sym("and"), sym("fl"), 8n], 0n]],
        [sym("ritems"), sym("val"), sym("cur_items")]
      ],
      [
        sym("let"),
        [[sym("stk_p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("stk")], 1n]]]],
        [sym("set!"), sym("cur_items"), [sym("load"), sym("val"), sym("stk_p"), 8n]],
        [sym("set!"), sym("stk"), [sym("load"), sym("val"), sym("stk_p"), 16n]]
      ],
      [sym("set!"), sym("depth"), [sym("-"), sym("depth"), 1n]],
      [
        sym("if"),
        [sym("<"), sym("depth"), 512n],
        [
          sym("set!"),
          sym("cur_k"),
          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kbuf_i")], sym("depth"), 8n, 0n]
        ],
        [
          sym("let"),
          [[sym("kp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("kstk_ovf")], 1n]]]],
          [
            sym("set!"),
            sym("cur_k"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("kp"), 8n]], 3n]
          ],
          [sym("set!"), sym("kstk_ovf"), [sym("load"), sym("val"), sym("kp"), 16n]]
        ]
      ],
      [
        sym("let"),
        [[sym("qstk_p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("qstk")], 1n]]]],
        [sym("set!"), sym("cur_q"), [sym("load"), sym("val"), sym("qstk_p"), 8n]],
        [sym("set!"), sym("qstk"), [sym("load"), sym("val"), sym("qstk_p"), 16n]]
      ],
      [
        sym("if"),
        [sym("=="), sym("fkind"), 2n],
        [
          sym("progn"),
          [
            sym("if"),
            sym("dot_penult"),
            [
              sym("progn"),
              [
                sym("call-void"),
                "rt_w1s_pl_err_suffix",
                sym("src"),
                sym("idx"),
                sym("slen"),
                [sym("data"), "rt_d_w1s_pl_vdot"]
              ],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("as_val"), 0n],
            [
              sym("let"),
              [[sym("rev"), sym("val"), [sym("call"), "rt_fbip_reverse", sym("ritems")]]],
              [sym("set!"), sym("item"), [sym("call"), "rt_b_cons", sym("sym_veclit"), sym("rev")]]
            ],
            [
              sym("let"),
              [[sym("vcnt"), sym("i64"), 0n], [sym("vc"), sym("val"), sym("ritems")]],
              [
                sym("while"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("vc")], 7n], 1n],
                [sym("set!"), sym("vcnt"), [sym("+"), sym("vcnt"), 1n]],
                [
                  sym("set!"),
                  sym("vc"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("vc")], 1n]], 16n]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("vcnt"), 8n]]],
                  [sym("vp"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                  [sym("vi"), sym("i64"), [sym("-"), sym("vcnt"), 1n]],
                  [sym("vr"), sym("val"), sym("ritems")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("vp")],
                  0n,
                  [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vp")], 8n, sym("vcnt")],
                [
                  sym("while"),
                  [sym(">="), sym("vi"), 0n],
                  [
                    sym("storex"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("+"), sym("vp"), 16n]],
                    sym("vi"),
                    8n,
                    0n,
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("vr")], 1n]], 8n]
                  ],
                  [
                    sym("set!"),
                    sym("vr"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("vr")], 1n]], 16n]
                  ],
                  [sym("set!"), sym("vi"), [sym("-"), sym("vi"), 1n]]
                ],
                [sym("set!"), sym("item"), [sym("i64->val"), [sym("or"), sym("vp"), 5n]]]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            sym("dot_penult"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("ritems")], 7n], 1n],
            [sym("=="), [sym("and"), [sym("val->i64"), [sym("call"), "rt_b_cdr", sym("ritems")]], 7n], 1n],
            [sym("=="), [sym("and"), [sym("val->i64"), [sym("call"), "rt_b_cddr", sym("ritems")]], 7n], 1n],
            [
              sym("=="),
              [sym("val->i64"), [sym("call"), "rt_b_cadr", sym("ritems")]],
              [sym("val->i64"), sym("sym_dot")]
            ]
          ],
          [
            sym("let"),
            [
              [sym("acc"), sym("val"), [sym("call"), "rt_b_car", sym("ritems")]],
              [sym("rc"), sym("val"), [sym("call"), "rt_b_cddr", sym("ritems")]]
            ],
            [
              sym("while"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("rc")], 7n], 1n],
              [
                sym("set!"),
                sym("acc"),
                [sym("call"), "rt_b_cons", [sym("call"), "rt_b_car", sym("rc")], sym("acc")]
              ],
              [sym("set!"), sym("rc"), [sym("call"), "rt_b_cdr", sym("rc")]]
            ],
            [sym("set!"), sym("item"), sym("acc")]
          ],
          [sym("set!"), sym("item"), [sym("call"), "rt_fbip_reverse", sym("ritems")]]
        ]
      ],
      [sym("set!"), sym("have_item"), 1n]
    ]
  ];
}

/** String / `|symbol|` handler body of the parse-lisp scanner: scans the terminator (escape aware), interns the token (zero-alloc short-bar fast path) or decodes a copy / unescape, and marks have_item. */
// local
function xaAirRtW1sRtW1sParseLispCoreStringBody(): unknown {
  return [
    sym("let"),
    [
      [sym("term"), sym("i64"), sym("c")],
      [sym("has_esc"), sym("i64"), 0n],
      [sym("beg"), sym("i64"), [sym("+"), sym("idx"), 1n]],
      [sym("j"), sym("i64"), [sym("+"), sym("idx"), 1n]]
    ],
    [
      sym("while"),
      [sym("<"), sym("j"), sym("slen")],
      [
        sym("let"),
        [
          [
            sym("ch"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("j")]]
          ]
        ],
        [sym("if"), [sym("=="), sym("ch"), sym("term")], [sym("break")]],
        [
          sym("if"),
          [sym("=="), sym("ch"), 92n],
          [sym("progn"), [sym("set!"), sym("has_esc"), 1n], [sym("set!"), sym("j"), [sym("+"), sym("j"), 2n]]],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ]
      ]
    ],
    [
      sym("if"),
      [sym(">="), sym("j"), sym("slen")],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("=="), sym("term"), 34n],
          [sym("call-void"), "rt_w1s_pl_err", [sym("data"), "rt_d_w1s_pl_ustr"]],
          [sym("call-void"), "rt_w1s_pl_err", [sym("data"), "rt_d_w1s_pl_ubar"]]
        ],
        [sym("ret"), [null]]
      ]
    ],
    [sym("set!"), sym("idx"), [sym("+"), sym("j"), 1n]],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), sym("term"), 124n],
        [sym("=="), sym("has_esc"), 0n],
        [sym("<="), [sym("-"), sym("j"), sym("beg")], 512n]
      ],
      [
        sym("set!"),
        sym("item"),
        [
          sym("call"),
          "rt_intern_buf_ptr",
          [sym("+"), sym("base_p"), sym("beg")],
          [sym("-"), sym("j"), sym("beg")]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("sv"),
            sym("val"),
            [
              sym("if"),
              [sym("=="), sym("has_esc"), 0n],
              [
                sym("call"),
                "rt_b_substring",
                sym("src"),
                [sym("fix-word"), [sym("shl"), sym("beg"), 3n]],
                [sym("fix-word"), [sym("shl"), sym("j"), 3n]]
              ],
              [sym("call"), "rt_w1s_pl_unesc", sym("src"), sym("beg"), sym("j")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("term"), 34n],
          [sym("set!"), sym("item"), sym("sv")],
          [sym("set!"), sym("item"), [sym("call"), "rt_b_string_to_symbol", sym("sv")]]
        ]
      ]
    ],
    [sym("set!"), sym("have_item"), 1n]
  ];
}

/** Atom handler body of the parse-lisp scanner: scans the token to the next delimiter and classifies it as `t` / `nil` / `.` / integer / BigInt / f64 / symbol before marking have_item. */
// local
function xaAirRtW1sRtW1sParseLispCoreAtomBody(): unknown {
  return [
    sym("let"),
    [[sym("beg"), sym("i64"), sym("idx")], [sym("j"), sym("i64"), [sym("+"), sym("idx"), 1n]]],
    [
      sym("while"),
      [sym("<"), sym("j"), sym("slen")],
      [
        sym("let"),
        [
          [
            sym("ch"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("j")]]
          ]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("delim_p")], sym("ch")]],
            0n
          ],
          [sym("break")]
        ],
        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
      ]
    ],
    [sym("set!"), sym("idx"), sym("j")],
    [
      sym("let*"),
      [
        [sym("alen"), sym("i64"), [sym("-"), sym("j"), sym("beg")]],
        [sym("ap"), sym("i64"), [sym("+"), sym("base_p"), sym("beg")]],
        [sym("c0"), sym("i64"), sym("c")]
      ],
      [
        sym("if"),
        [sym("and"), [sym("=="), sym("alen"), 1n], [sym("=="), [sym("or"), sym("c0"), 32n], 116n]],
        [sym("progn"), [sym("set!"), sym("item"), [sym("true")]], [sym("set!"), sym("have_item"), 1n]]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), sym("have_item"), 0n],
          [sym("=="), sym("alen"), 3n],
          [sym("=="), [sym("or"), sym("c0"), 32n], 110n],
          [
            sym("=="),
            [
              sym("or"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ap")], 1n]],
              32n
            ],
            105n
          ],
          [
            sym("=="),
            [
              sym("or"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ap")], 2n]],
              32n
            ],
            108n
          ]
        ],
        [sym("progn"), [sym("set!"), sym("item"), [null]], [sym("set!"), sym("have_item"), 1n]]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), sym("have_item"), 0n],
          [sym("=="), sym("alen"), 1n],
          [sym("=="), sym("c0"), 46n]
        ],
        [
          sym("progn"),
          [sym("set!"), sym("item"), sym("sym_dot")],
          [sym("set!"), sym("is_dot"), 1n],
          [sym("set!"), sym("have_item"), 1n]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("have_item"), 0n],
        [
          sym("let"),
          [[sym("ni"), sym("i64"), 0n], [sym("neg"), sym("i64"), 0n], [sym("is_int"), sym("i64"), 1n]],
          [
            sym("if"),
            [sym("=="), sym("c0"), 45n],
            [
              sym("if"),
              [sym("<="), sym("alen"), 1n],
              [sym("set!"), sym("is_int"), 0n],
              [sym("progn"), [sym("set!"), sym("neg"), 1n], [sym("set!"), sym("ni"), 1n]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("is_int"), 0n],
            [
              sym("let"),
              [[sym("acc"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("ni"), sym("alen")],
                [
                  sym("let"),
                  [
                    [
                      sym("d"),
                      sym("i64"),
                      [
                        sym("-"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ap")], sym("ni")]],
                        48n
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]],
                    [sym("progn"), [sym("set!"), sym("is_int"), 0n], [sym("break")]]
                  ],
                  [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10n], sym("d")]],
                  [sym("set!"), sym("ni"), [sym("+"), sym("ni"), 1n]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("is_int"), 0n],
                [
                  sym("if"),
                  [sym("<="), sym("alen"), 18n],
                  [
                    sym("progn"),
                    [sym("if"), [sym("!="), sym("neg"), 0n], [sym("set!"), sym("acc"), [sym("-"), 0n, sym("acc")]]],
                    [sym("set!"), sym("item"), [sym("fix-word"), [sym("shl"), sym("acc"), 3n]]],
                    [sym("set!"), sym("have_item"), 1n]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("sub"),
                        sym("val"),
                        [
                          sym("call"),
                          "rt_b_substring",
                          sym("src"),
                          [sym("fix-word"), [sym("shl"), sym("beg"), 3n]],
                          [sym("fix-word"), [sym("shl"), sym("j"), 3n]]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("item"), [sym("call"), "rt_b_string_to_number", sym("sub")]],
                    [sym("set!"), sym("have_item"), 1n]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("have_item"), 0n],
              [
                sym("or"),
                [sym("u<="), [sym("-"), sym("c0"), 48n], 9n],
                [sym("=="), sym("c0"), 45n],
                [sym("=="), sym("c0"), 43n],
                [sym("=="), sym("c0"), 46n]
              ],
              [sym("!="), [sym("call"), "rt_w1s_pl_is_fl", sym("ap"), sym("alen")], 0n]
            ],
            [
              sym("let"),
              [
                [
                  sym("sub"),
                  sym("val"),
                  [
                    sym("call"),
                    "rt_b_substring",
                    sym("src"),
                    [sym("fix-word"), [sym("shl"), sym("beg"), 3n]],
                    [sym("fix-word"), [sym("shl"), sym("j"), 3n]]
                  ]
                ]
              ],
              [sym("set!"), sym("item"), [sym("call-rt"), "rt_b_f64", sym("sub")]],
              [sym("set!"), sym("have_item"), 1n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("have_item"), 0n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("<="), sym("alen"), 512n],
                [sym("set!"), sym("item"), [sym("call"), "rt_intern_buf_ptr", sym("ap"), sym("alen")]],
                [
                  sym("let"),
                  [
                    [
                      sym("sub"),
                      sym("val"),
                      [
                        sym("call"),
                        "rt_b_substring",
                        sym("src"),
                        [sym("fix-word"), [sym("shl"), sym("beg"), 3n]],
                        [sym("fix-word"), [sym("shl"), sym("j"), 3n]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("item"), [sym("call"), "rt_b_string_to_symbol", sym("sub")]]
                ]
              ],
              [sym("set!"), sym("have_item"), 1n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Rebuilds the oversized `rt_w1s_parse_lisp_core` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original. */
// local
function xaAirRtW1sRtW1sParseLispCoreForm(): unknown {
  return append(
    [
      sym("routine"),
      "rt_w1s_parse_lisp_core",
      [[sym("src"), sym("val")], [sym("as_val"), sym("i64")]],
      sym("->"),
      [sym("val")]
    ],
    xaAirRtW1sRtW1sParseLispCorePiece1(),
    xaAirRtW1sRtW1sParseLispCorePiece2()
  );
}

/** Part 1 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: call-free sbin major scanner + static-quoted driver and rt_w1s_gc_scan_obj_2gen. */
// local
function xaAirRtW1sGcArenaRoutinesBPart01(): unknown {
  return cons(
    xaAirRtW1sGcWrapMajorFast(
      "rt_w1s_gc_scan_major_sbin_fast",
      xaAirRtW1sGcMajorSbinGeneric(),
      xaAirRtW1sGcMajorSbinPair()
    ),
    [
      [
        sym("routine"),
        "rt_w1s_gc_scan_major_loop_sbin",
        [
          [sym("scan_s"), sym("i64")],
          [sym("to_p_in"), sym("i64")],
          [sym("ns"), sym("i64")],
          [sym("nsz"), sym("i64")],
          [sym("os"), sym("i64")],
          [sym("osz"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [
            [sym("scan"), sym("i64"), sym("scan_s")],
            [sym("to_p"), sym("i64"), sym("to_p_in")],
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("scan_i"), sym("i64"), 0n],
            [sym("tmp"), sym("ptr"), [sym("alloca"), 8n]]
          ],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let"),
              [
                [
                  sym("tab"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("tab"), 0n],
                [
                  sym("tailcall"),
                  "rt_w1s_gc_scan_major_loop",
                  sym("scan"),
                  sym("to_p"),
                  sym("ns"),
                  sym("nsz"),
                  sym("os"),
                  sym("osz")
                ]
              ],
              [
                sym("let"),
                [
                  [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
                  [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), 16n]]]
                ],
                [
                  sym("while"),
                  [
                    sym("and"),
                    [sym("<"), sym("scan_i"), sym("len")],
                    [sym("!="), [sym("and"), [sym("loadx"), sym("i64"), sym("ep"), sym("scan_i"), 8n, 0n], 1n], 0n]
                  ],
                  [sym("set!"), sym("scan_i"), [sym("+"), sym("scan_i"), 1n]]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("scan_i"), sym("len")],
                  [
                    sym("tailcall"),
                    "rt_w1s_gc_scan_major_loop",
                    sym("scan"),
                    sym("to_p"),
                    sym("ns"),
                    sym("nsz"),
                    sym("os"),
                    sym("osz")
                  ]
                ]
              ]
            ],
            [
              sym("let-mv"),
              [[sym("tp"), sym("i64")], [sym("pause"), sym("i64")]],
              [
                sym("call"),
                "rt_w1s_gc_scan_major_sbin_fast",
                sym("scan"),
                sym("to_p"),
                sym("ns"),
                sym("nsz"),
                sym("os"),
                sym("osz")
              ],
              [sym("if"), [sym("=="), sym("pause"), 0n], [sym("ret"), sym("tp")]],
              [sym("store"), sym("i64"), sym("tmp"), 0n, sym("tp")],
              [
                sym("set!"),
                sym("scan"),
                [
                  sym("call"),
                  "rt_w1s_gc_scan_obj_2gen",
                  sym("pause"),
                  sym("ns"),
                  [sym("+"), sym("ns"), sym("nsz")],
                  sym("os"),
                  [sym("+"), sym("os"), sym("osz")],
                  [sym("ptr->i64"), sym("tmp")],
                  1n
                ]
              ],
              [sym("set!"), sym("to_p"), [sym("load"), sym("i64"), sym("tmp"), 0n]]
            ]
          ],
          [sym("ret"), sym("to_p")]
        ]
      ],
      [
        sym("routine"),
        "rt_w1s_gc_scan_obj_2gen",
        [
          [sym("p"), sym("i64")],
          [sym("ns"), sym("i64")],
          [sym("ne"), sym("i64")],
          [sym("os"), sym("i64")],
          [sym("oe"), sym("i64")],
          [sym("to_slot"), sym("i64")],
          [sym("is_maj"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let*"),
          [
            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]],
            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 8n],
            [
              sym("progn"),
              [
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                [sym("+"), sym("p"), 8n],
                [sym("+"), sym("p"), 24n],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
              ],
              [sym("ret"), [sym("+"), sym("p"), 24n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 24n],
                [sym("=="), sym("sub"), 40n],
                [sym("=="), sym("sub"), 64n],
                [sym("=="), sym("sub"), 120n],
                [sym("=="), sym("sub"), 152n],
                [sym("=="), sym("sub"), 176n],
                [sym("=="), sym("sub"), 200n]
              ],
              [
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                [sym("+"), sym("p"), 8n],
                [sym("+"), sym("p"), 16n],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
              ],
              [
                sym("if"),
                [sym("=="), sym("sub"), 32n],
                [
                  sym("call-void"),
                  "rt_w1s_gc_scan_range_2gen",
                  [sym("+"), sym("p"), 32n],
                  [sym("+"), sym("p"), sym("totb")],
                  sym("ns"),
                  sym("ne"),
                  sym("os"),
                  sym("oe"),
                  sym("to_slot"),
                  sym("is_maj")
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 104n],
                  [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("p"), 8n]], 0n]]],
                    [
                      sym("call-void"),
                      "rt_w1s_gc_scan_range_2gen",
                      [sym("+"), sym("p"), 16n],
                      [sym("+"), sym("p"), [sym("+"), 16n, [sym("*"), sym("n"), 8n]]],
                      sym("ns"),
                      sym("ne"),
                      sym("os"),
                      sym("oe"),
                      sym("to_slot"),
                      sym("is_maj")
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 168n],
                    [
                      sym("call-void"),
                      "rt_w1s_gc_scan_range_2gen",
                      [sym("+"), sym("p"), 16n],
                      [sym("+"), sym("p"), 24n],
                      sym("ns"),
                      sym("ne"),
                      sym("os"),
                      sym("oe"),
                      sym("to_slot"),
                      sym("is_maj")
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("sub"), 232n],
                      [
                        sym("call-void"),
                        "rt_w1s_gc_scan_range_2gen",
                        [sym("+"), sym("p"), 16n],
                        [sym("+"), sym("p"), sym("totb")],
                        sym("ns"),
                        sym("ne"),
                        sym("os"),
                        sym("oe"),
                        sym("to_slot"),
                        sym("is_maj")
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), [sym("+"), sym("p"), sym("totb")]]
        ]
      ]
    ]
  );
}

/** Part 2a of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted rt_w1s_gc_copy_nursery and rt_w1s_gc_scan_range_minor (>= 128 cells). */
// local
function xaAirRtW1sGcArenaRoutinesBPart02a(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_gc_copy_nursery",
      [[sym("obj"), sym("i64")], [sym("tg"), sym("i64")], [sym("to_slot"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
          [sym("ret"), [sym("or"), [sym("-"), sym("hdr"), 1n], sym("tg")]]
        ],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
            [sym("dst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]],
            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("to_slot")],
            0n,
            [sym("+"), sym("dst"), sym("totb")]
          ],
          [sym("store"), sym("i64"), sym("dp"), 0n, sym("hdr")],
          [
            sym("if"),
            [sym("u>="), sym("totb"), 56n],
            [
              sym("let"),
              [[sym("off"), sym("i64"), [sym("-"), sym("totb"), 32n]]],
              [
                sym("while"),
                [sym(">"), sym("off"), 8n],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("dp"),
                  sym("off"),
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), sym("off")]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("dp"),
                  [sym("+"), sym("off"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), [sym("+"), sym("off"), 16n]]
                ],
                [sym("set!"), sym("off"), [sym("-"), sym("off"), 32n]]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("dp"),
                8n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("dp"),
                24n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("totb"), 24n],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("dp"),
                8n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
              ],
              [
                sym("if"),
                [sym("=="), sym("totb"), 32n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    16n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 16n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("totb"), 40n],
                  [
                    sym("progn"),
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      8n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      24n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("totb"), 48n],
                    [
                      sym("progn"),
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dp"),
                        8n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dp"),
                        24n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                      ],
                      [sym("store"), sym("i64"), sym("dp"), 40n, [sym("load"), sym("i64"), sym("op"), 40n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("totb"), 16n],
                      [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("store"), sym("i64"), sym("op"), 0n, [sym("or"), sym("dst"), 1n]],
          [sym("ret"), [sym("or"), sym("dst"), sym("tg")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_gc_scan_range_minor",
      [
        [sym("s_i"), sym("i64")],
        [sym("e_i"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("nsz"), sym("i64")],
        [sym("to_slot"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("cur"), sym("i64"), sym("s_i")],
          [sym("tagged_span"), sym("i64"), [sym("and"), [sym("+"), sym("nsz"), 7n], -8n]],
          [
            sym("to_p"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]]
          ]
        ],
        [
          sym("while"),
          [sym("u<"), sym("cur"), sym("e_i")],
          [
            sym("let"),
            [[sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
            [
              sym("if"),
              [sym("u<"), [sym("-"), sym("ov"), sym("ns")], sym("tagged_span")],
              [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("ov"), 7n]]],
                [
                  sym("if"),
                  [sym("u<"), [sym("-"), sym("tg"), 1n], 6n],
                  [
                    sym("let*"),
                    [
                      [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("and"), sym("ov"), -8n]]],
                      [sym("chdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("chdr"), 6152n],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("chdr"), 1n], 0n],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("cur")],
                          0n,
                          [sym("or"), [sym("-"), sym("chdr"), 1n], sym("tg")]
                        ],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), sym("to_p"), 0n, sym("chdr")],
                          [
                            sym("let"),
                            [[sym("ctot"), sym("i64"), [sym("shr"), sym("chdr"), 8n]]],
                            [
                              sym("if"),
                              [sym("u>="), sym("ctot"), 56n],
                              [
                                sym("let"),
                                [[sym("off"), sym("i64"), [sym("-"), sym("ctot"), 32n]]],
                                [
                                  sym("while"),
                                  [sym(">"), sym("off"), 8n],
                                  [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16n],
                                    sym("to_p"),
                                    sym("off"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), sym("off")]
                                  ],
                                  [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16n],
                                    sym("to_p"),
                                    [sym("+"), sym("off"), 16n],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), [sym("+"), sym("off"), 16n]]
                                  ],
                                  [sym("set!"), sym("off"), [sym("-"), sym("off"), 32n]]
                                ],
                                [
                                  sym("vstore"),
                                  [sym("vec"), sym("i8"), 16n],
                                  sym("to_p"),
                                  8n,
                                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                                ],
                                [
                                  sym("vstore"),
                                  [sym("vec"), sym("i8"), 16n],
                                  sym("to_p"),
                                  24n,
                                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("=="), sym("ctot"), 24n],
                                [
                                  sym("vstore"),
                                  [sym("vec"), sym("i8"), 16n],
                                  sym("to_p"),
                                  8n,
                                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                                ],
                                [
                                  sym("if"),
                                  [sym("=="), sym("ctot"), 32n],
                                  [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("to_p"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                                    [
                                      sym("vstore"),
                                      [sym("vec"), sym("i8"), 16n],
                                      sym("to_p"),
                                      16n,
                                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 16n]
                                    ]
                                  ],
                                  [
                                    sym("if"),
                                    [sym("=="), sym("ctot"), 40n],
                                    [
                                      sym("progn"),
                                      [
                                        sym("vstore"),
                                        [sym("vec"), sym("i8"), 16n],
                                        sym("to_p"),
                                        8n,
                                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                                      ],
                                      [
                                        sym("vstore"),
                                        [sym("vec"), sym("i8"), 16n],
                                        sym("to_p"),
                                        24n,
                                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                                      ]
                                    ],
                                    [
                                      sym("if"),
                                      [sym("=="), sym("ctot"), 48n],
                                      [
                                        sym("progn"),
                                        [
                                          sym("vstore"),
                                          [sym("vec"), sym("i8"), 16n],
                                          sym("to_p"),
                                          8n,
                                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                                        ],
                                        [
                                          sym("vstore"),
                                          [sym("vec"), sym("i8"), 16n],
                                          sym("to_p"),
                                          24n,
                                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                                        ],
                                        [sym("store"), sym("i64"), sym("to_p"), 40n, [sym("load"), sym("i64"), sym("op"), 40n]]
                                      ],
                                      [
                                        sym("if"),
                                        [sym("=="), sym("ctot"), 16n],
                                        [sym("store"), sym("i64"), sym("to_p"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]]
                                      ]
                                    ]
                                  ]
                                ]
                              ]
                            ],
                            [sym("store"), sym("i64"), sym("op"), 0n, [sym("or"), [sym("ptr->i64"), sym("to_p")], 1n]],
                            [
                              sym("store"),
                              sym("i64"),
                              [sym("i64->ptr"), sym("cur")],
                              0n,
                              [sym("or"), [sym("ptr->i64"), sym("to_p")], sym("tg")]
                            ],
                            [sym("set!"), sym("to_p"), [sym("ptr+"), sym("to_p"), sym("ctot")]]
                          ]
                        ]
                      ],
                      [
                        sym("let"),
                        [[sym("np"), sym("i64"), [sym("ptr->i64"), sym("to_p")]]],
                        [sym("store"), sym("i64"), sym("to_p"), 0n, 6152n],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("to_p"),
                          8n,
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                        ],
                        [sym("store"), sym("i64"), sym("op"), 0n, [sym("or"), sym("np"), 1n]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, [sym("or"), sym("np"), sym("tg")]],
                        [sym("set!"), sym("to_p"), [sym("ptr+"), sym("to_p"), 24n]]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 8n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n, [sym("ptr->i64"), sym("to_p")]]
      ]
    ]
  ];
}

/** Part 2b of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted leaf frame-chain and remset minor scanners (>= 128 cells). */
// local
function xaAirRtW1sGcArenaRoutinesBPart02b(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_gc_scan_frames_minor",
      [
        [sym("start_fp"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("nsz"), sym("i64")],
        [sym("to_slot"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("cur_fp"), sym("i64"), sym("start_fp")],
          [sym("tagged_span"), sym("i64"), [sym("and"), [sym("+"), sym("nsz"), 7n], -8n]],
          [
            sym("to_p"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]]
          ]
        ],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("cur_fp"), 0n], [sym("=="), [sym("and"), sym("cur_fp"), 7n], 0n]],
          [
            sym("let"),
            [
              [
                sym("nslots"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur_fp"), 8n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("nslots"), 0n], [sym("<"), sym("nslots"), 65536n]],
              [
                sym("let"),
                [
                  [sym("cur"), sym("i64"), [sym("-"), sym("cur_fp"), [sym("shl"), [sym("+"), sym("nslots"), 1n], 3n]]],
                  [sym("e_i"), sym("i64"), [sym("-"), sym("cur_fp"), 8n]]
                ],
                [
                  sym("while"),
                  [sym("u<"), sym("cur"), sym("e_i")],
                  [
                    sym("let"),
                    [[sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                    [
                      sym("if"),
                      [sym("u<"), [sym("-"), sym("ov"), sym("ns")], sym("tagged_span")],
                      [
                        sym("let"),
                        [[sym("tg"), sym("i64"), [sym("and"), sym("ov"), 7n]]],
                        [
                          sym("if"),
                          [sym("u<"), [sym("-"), sym("tg"), 1n], 6n],
                          [
                            sym("let*"),
                            [
                              [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("and"), sym("ov"), -8n]]],
                              [sym("chdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]]
                            ],
                            [
                              sym("if"),
                              [sym("!="), sym("chdr"), 6152n],
                              [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("chdr"), 1n], 0n],
                                [
                                  sym("store"),
                                  sym("i64"),
                                  [sym("i64->ptr"), sym("cur")],
                                  0n,
                                  [sym("or"), [sym("-"), sym("chdr"), 1n], sym("tg")]
                                ],
                                [
                                  sym("progn"),
                                  [sym("store"), sym("i64"), sym("to_p"), 0n, sym("chdr")],
                                  [
                                    sym("let"),
                                    [[sym("ctot"), sym("i64"), [sym("shr"), sym("chdr"), 8n]]],
                                    [
                                      sym("if"),
                                      [sym("u>="), sym("ctot"), 56n],
                                      [
                                        sym("let"),
                                        [[sym("off"), sym("i64"), [sym("-"), sym("ctot"), 32n]]],
                                        [
                                          sym("while"),
                                          [sym(">"), sym("off"), 8n],
                                          [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16n],
                                            sym("to_p"),
                                            sym("off"),
                                            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), sym("off")]
                                          ],
                                          [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16n],
                                            sym("to_p"),
                                            [sym("+"), sym("off"), 16n],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), [sym("+"), sym("off"), 16n]]
                                          ],
                                          [sym("set!"), sym("off"), [sym("-"), sym("off"), 32n]]
                                        ],
                                        [
                                          sym("vstore"),
                                          [sym("vec"), sym("i8"), 16n],
                                          sym("to_p"),
                                          8n,
                                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                                        ],
                                        [
                                          sym("vstore"),
                                          [sym("vec"), sym("i8"), 16n],
                                          sym("to_p"),
                                          24n,
                                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                                        ]
                                      ],
                                      [
                                        sym("if"),
                                        [sym("=="), sym("ctot"), 24n],
                                        [
                                          sym("vstore"),
                                          [sym("vec"), sym("i8"), 16n],
                                          sym("to_p"),
                                          8n,
                                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                                        ],
                                        [
                                          sym("if"),
                                          [sym("=="), sym("ctot"), 32n],
                                          [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), sym("to_p"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                                            [
                                              sym("vstore"),
                                              [sym("vec"), sym("i8"), 16n],
                                              sym("to_p"),
                                              16n,
                                              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 16n]
                                            ]
                                          ],
                                          [
                                            sym("if"),
                                            [sym("=="), sym("ctot"), 40n],
                                            [
                                              sym("progn"),
                                              [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16n],
                                                sym("to_p"),
                                                8n,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                                              ],
                                              [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16n],
                                                sym("to_p"),
                                                24n,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                                              ]
                                            ],
                                            [
                                              sym("if"),
                                              [sym("=="), sym("ctot"), 48n],
                                              [
                                                sym("progn"),
                                                [
                                                  sym("vstore"),
                                                  [sym("vec"), sym("i8"), 16n],
                                                  sym("to_p"),
                                                  8n,
                                                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                                                ],
                                                [
                                                  sym("vstore"),
                                                  [sym("vec"), sym("i8"), 16n],
                                                  sym("to_p"),
                                                  24n,
                                                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                                                ],
                                                [sym("store"), sym("i64"), sym("to_p"), 40n, [sym("load"), sym("i64"), sym("op"), 40n]]
                                              ],
                                              [
                                                sym("if"),
                                                [sym("=="), sym("ctot"), 16n],
                                                [sym("store"), sym("i64"), sym("to_p"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]]
                                              ]
                                            ]
                                          ]
                                        ]
                                      ]
                                    ],
                                    [sym("store"), sym("i64"), sym("op"), 0n, [sym("or"), [sym("ptr->i64"), sym("to_p")], 1n]],
                                    [
                                      sym("store"),
                                      sym("i64"),
                                      [sym("i64->ptr"), sym("cur")],
                                      0n,
                                      [sym("or"), [sym("ptr->i64"), sym("to_p")], sym("tg")]
                                    ],
                                    [sym("set!"), sym("to_p"), [sym("ptr+"), sym("to_p"), sym("ctot")]]
                                  ]
                                ]
                              ],
                              [
                                sym("let"),
                                [[sym("np"), sym("i64"), [sym("ptr->i64"), sym("to_p")]]],
                                [sym("store"), sym("i64"), sym("to_p"), 0n, 6152n],
                                [
                                  sym("vstore"),
                                  [sym("vec"), sym("i8"), 16n],
                                  sym("to_p"),
                                  8n,
                                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                                ],
                                [sym("store"), sym("i64"), sym("op"), 0n, [sym("or"), sym("np"), 1n]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, [sym("or"), sym("np"), sym("tg")]],
                                [sym("set!"), sym("to_p"), [sym("ptr+"), sym("to_p"), 24n]]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 8n]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur_fp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_fp")], 0n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n, [sym("ptr->i64"), sym("to_p")]]
      ]
    ]
  ];
}

/** Part 2 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 4 leaf minor-GC root/remset/copy scanners. */
// local
function xaAirRtW1sGcArenaRoutinesBPart02(): unknown {
  return append(
    xaAirRtW1sGcArenaRoutinesBPart02a(),
    append(xaAirRtW1sGcArenaRoutinesBPart02b(), [xaAirRtW1sGcScanRemsetMinorForm()])
  );
}

/** Part 3 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_w1s_gc_scan_minor_loop` factored via xa-air-rt-w1s-rt-w1s-gc-scan-minor-loop-form. */
// local
function xaAirRtW1sGcArenaRoutinesBPart03(): unknown {
  return [xaAirRtW1sRtW1sGcScanMinorLoopForm()];
}

/** Part 4 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_gc_scan_obj_minor",
      [
        [sym("p"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("nsz"), sym("i64")],
        [sym("to_slot"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 0n]],
          [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
          [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 8n],
          [
            sym("let*"),
            [
              [sym("ov0"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]],
              [sym("tg0"), sym("i64"), [sym("and"), sym("ov0"), 7n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("tg0"), 0n], [sym("!="), sym("ov0"), 7n]],
              [
                sym("let"),
                [[sym("obj0"), sym("i64"), [sym("-"), sym("ov0"), sym("tg0")]]],
                [
                  sym("if"),
                  [sym("u<"), [sym("-"), sym("obj0"), sym("ns")], sym("nsz")],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("pp"),
                    8n,
                    [sym("call"), "rt_w1s_gc_copy_nursery", sym("obj0"), sym("tg0"), sym("to_slot")]
                  ]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("ov1"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16n]],
                [sym("tg1"), sym("i64"), [sym("and"), sym("ov1"), 7n]]
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("tg1"), 0n], [sym("!="), sym("ov1"), 7n]],
                [
                  sym("let"),
                  [[sym("obj1"), sym("i64"), [sym("-"), sym("ov1"), sym("tg1")]]],
                  [
                    sym("if"),
                    [sym("u<"), [sym("-"), sym("obj1"), sym("ns")], sym("nsz")],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("pp"),
                      16n,
                      [sym("call"), "rt_w1s_gc_copy_nursery", sym("obj1"), sym("tg1"), sym("to_slot")]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), [sym("+"), sym("p"), 24n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("sub"), 24n],
              [sym("=="), sym("sub"), 40n],
              [sym("=="), sym("sub"), 64n],
              [sym("=="), sym("sub"), 120n],
              [sym("=="), sym("sub"), 152n],
              [sym("=="), sym("sub"), 176n],
              [sym("=="), sym("sub"), 200n]
            ],
            [
              sym("let*"),
              [
                [sym("ov"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]],
                [sym("tg"), sym("i64"), [sym("and"), sym("ov"), 7n]]
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("tg"), 0n], [sym("!="), sym("ov"), 7n]],
                [
                  sym("let"),
                  [[sym("obj"), sym("i64"), [sym("-"), sym("ov"), sym("tg")]]],
                  [
                    sym("if"),
                    [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("pp"),
                      8n,
                      [sym("call"), "rt_w1s_gc_copy_nursery", sym("obj"), sym("tg"), sym("to_slot")]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 32n],
              [
                sym("call-void"),
                "rt_w1s_gc_scan_range_minor",
                [sym("+"), sym("p"), 32n],
                [sym("+"), sym("p"), sym("totb")],
                sym("ns"),
                sym("nsz"),
                sym("to_slot")
              ],
              [
                sym("if"),
                [sym("=="), sym("sub"), 104n],
                [
                  sym("let"),
                  [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]]],
                  [
                    sym("call-void"),
                    "rt_w1s_gc_scan_range_minor",
                    [sym("+"), sym("p"), 16n],
                    [sym("+"), sym("p"), [sym("+"), 16n, [sym("*"), sym("n"), 8n]]],
                    sym("ns"),
                    sym("nsz"),
                    sym("to_slot")
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 168n],
                  [
                    sym("let*"),
                    [
                      [sym("ov"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16n]],
                      [sym("tg"), sym("i64"), [sym("and"), sym("ov"), 7n]]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("tg"), 0n], [sym("!="), sym("ov"), 7n]],
                      [
                        sym("let"),
                        [[sym("obj"), sym("i64"), [sym("-"), sym("ov"), sym("tg")]]],
                        [
                          sym("if"),
                          [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                          [
                            sym("store"),
                            sym("i64"),
                            sym("pp"),
                            16n,
                            [sym("call"), "rt_w1s_gc_copy_nursery", sym("obj"), sym("tg"), sym("to_slot")]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 232n],
                    [
                      sym("call-void"),
                      "rt_w1s_gc_scan_range_minor",
                      [sym("+"), sym("p"), 16n],
                      [sym("+"), sym("p"), sym("totb")],
                      sym("ns"),
                      sym("nsz"),
                      sym("to_slot")
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), [sym("+"), sym("p"), sym("totb")]]
      ]
    ]
  ];
}

/** Part 5 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_gc_scan_all_roots_minor",
      [
        [sym("tc"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("nsz"), sym("i64")],
        [sym("to_slot"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("call-void"),
        "rt_w1s_gc_scan_frames_minor",
        [sym("fp-get")],
        sym("ns"),
        sym("nsz"),
        sym("to_slot")
      ],
      [
        sym("let"),
        [[sym("seg"), sym("i64"), [sym("tc-load"), sym("ffi-saved-fp")]]],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("seg"), 0n], [sym("=="), [sym("and"), sym("seg"), 7n], 0n]],
          [
            sym("call-void"),
            "rt_w1s_gc_scan_frames_minor",
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 8n],
            sym("ns"),
            sym("nsz"),
            sym("to_slot")
          ],
          [sym("set!"), sym("seg"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 0n]]
        ]
      ],
      [
        sym("call-void"),
        "rt_w1s_gc_scan_range_minor",
        [sym("+"), sym("tc"), 232n],
        [sym("+"), sym("tc"), 264n],
        sym("ns"),
        sym("nsz"),
        sym("to_slot")
      ],
      [
        sym("call-void"),
        "rt_w1s_gc_scan_range_minor",
        [sym("+"), sym("tc"), 65480n],
        [sym("+"), sym("tc"), 65488n],
        sym("ns"),
        sym("nsz"),
        sym("to_slot")
      ],
      [
        sym("call-void"),
        "rt_w1s_gc_scan_range_minor",
        [sym("+"), sym("tc"), 69744n],
        [sym("+"), sym("tc"), 69800n],
        sym("ns"),
        sym("nsz"),
        sym("to_slot")
      ],
      [
        sym("let"),
        [
          [
            sym("jrs"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n]
          ],
          [
            sym("jre"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n]
          ],
          [
            sym("jrs2"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n]
          ],
          [
            sym("jre2"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("jrs"), 0n], [sym("u<"), sym("jrs"), sym("jre")]],
          [
            sym("call-void"),
            "rt_w1s_gc_scan_range_minor",
            sym("jrs"),
            sym("jre"),
            sym("ns"),
            sym("nsz"),
            sym("to_slot")
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("jrs2"), 0n], [sym("u<"), sym("jrs2"), sym("jre2")]],
          [
            sym("call-void"),
            "rt_w1s_gc_scan_range_minor",
            sym("jrs2"),
            sym("jre2"),
            sym("ns"),
            sym("nsz"),
            sym("to_slot")
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("jnode"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
            ]
          ],
          [
            sym("while"),
            [sym("!="), sym("jnode"), 0n],
            [
              sym("let"),
              [
                [
                  sym("cs"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jnode"), 33554408n]], 0n]
                ],
                [
                  sym("ce"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jnode"), 33554416n]], 0n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u<"), sym("cs"), sym("ce")],
                  [sym("!="), sym("cs"), sym("jrs")],
                  [sym("!="), sym("cs"), sym("jrs2")]
                ],
                [
                  sym("call-void"),
                  "rt_w1s_gc_scan_range_minor",
                  sym("cs"),
                  sym("ce"),
                  sym("ns"),
                  sym("nsz"),
                  sym("to_slot")
                ]
              ]
            ],
            [
              sym("set!"),
              sym("jnode"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jnode"), 33554424n]], 0n]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("eargc"), sym("i64"), [sym("tc-load"), sym("extra-argc")]]],
        [
          sym("if"),
          [sym(">"), sym("eargc"), 0n],
          [
            sym("call-void"),
            "rt_w1s_gc_scan_range_minor",
            [sym("+"), sym("tc"), 512n],
            [sym("+"), sym("tc"), [sym("+"), 512n, [sym("*"), sym("eargc"), 8n]]],
            sym("ns"),
            sym("nsz"),
            sym("to_slot")
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("non-main")], 0n],
        [
          sym("progn"),
          [
            sym("let"),
            [
              [sym("sr_s"), sym("i64"), [sym("sym-addr"), "rt_static_roots_start"]],
              [sym("sr_e"), sym("i64"), [sym("sym-addr"), "rt_static_roots_end"]],
              [sym("mg_s"), sym("i64"), [sym("sym-addr"), "xa_mut_globals_start"]],
              [sym("mg_e"), sym("i64"), [sym("sym-addr"), "xa_mut_globals_end"]]
            ],
            [
              sym("if"),
              [sym("u<"), sym("sr_s"), sym("sr_e")],
              [
                sym("call-void"),
                "rt_w1s_gc_scan_range_minor",
                sym("sr_s"),
                sym("sr_e"),
                sym("ns"),
                sym("nsz"),
                sym("to_slot")
              ]
            ],
            [
              sym("if"),
              [sym("u<"), sym("mg_s"), sym("mg_e")],
              [
                sym("call-void"),
                "rt_w1s_gc_scan_range_minor",
                sym("mg_s"),
                sym("mg_e"),
                sym("ns"),
                sym("nsz"),
                sym("to_slot")
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n],
              0n
            ],
            [
              sym("let"),
              [
                [sym("cg_s"), sym("i64"), [sym("sym-addr"), "xa_const_globals_start"]],
                [sym("cg_e"), sym("i64"), [sym("sym-addr"), "xa_const_globals_end"]]
              ],
              [
                sym("if"),
                [sym("u<"), sym("cg_s"), sym("cg_e")],
                [
                  sym("call-void"),
                  "rt_w1s_gc_scan_range_minor",
                  sym("cg_s"),
                  sym("cg_e"),
                  sym("ns"),
                  sym("nsz"),
                  sym("to_slot")
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("hmask"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("hmask"), 0n],
          [
            sym("let"),
            [[sym("hi"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("hi"), 62n],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("shr"), sym("hmask"), sym("hi")], 1n], 0n],
                [
                  sym("let"),
                  [[sym("hslot"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("hi"), 4n]]]],
                  [
                    sym("call-void"),
                    "rt_w1s_gc_scan_range_minor",
                    sym("hslot"),
                    [sym("+"), sym("hslot"), 8n],
                    sym("ns"),
                    sym("nsz"),
                    sym("to_slot")
                  ]
                ]
              ],
              [sym("set!"), sym("hi"), [sym("+"), sym("hi"), 1n]]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [sym("rcnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
          [sym("rbuf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
          [sym("ri"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("rbuf"), 0n], [sym(">"), sym("rcnt"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("ri"), sym("rcnt")],
            [
              sym("set!"),
              sym("ri"),
              [
                sym("call"),
                "rt_w1s_gc_scan_remset_minor",
                sym("rbuf"),
                sym("ri"),
                sym("rcnt"),
                sym("ns"),
                sym("nsz"),
                sym("to_slot")
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("ri"), sym("rcnt")],
              [
                sym("let"),
                [
                  [
                    sym("wob"),
                    sym("i64"),
                    [sym("-"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rbuf")], sym("ri"), 8n, 0n], 1n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wob")], 0n], 1n], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("_wnx"),
                        sym("i64"),
                        [sym("call"), "rt_w1s_gc_scan_obj_minor", sym("wob"), sym("ns"), sym("nsz"), sym("to_slot")]
                      ]
                    ],
                    [sym("set!"), sym("_wnx"), 0n]
                  ]
                ],
                [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1n]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 6 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_gc_sweep_syms_2gen",
      [
        [sym("tc"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("ne"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("oe"), sym("i64")],
        [sym("is_maj"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("weak-sym-head")], 0n],
        [
          sym("if"),
          [
            sym("or"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
              0n
            ],
            [
              sym("=="),
              [
                sym("and"),
                [sym("tc-load"), sym("weak-sym-dirty")],
                [sym("select"), [sym("!="), sym("is_maj"), 0n], 3n, 1n]
              ],
              0n
            ]
          ],
          [sym("ret")]
        ]
      ],
      [
        sym("tailcall"),
        "rt_w1s_gc_sweep_syms_slow",
        sym("tc"),
        sym("ns"),
        sym("ne"),
        sym("os"),
        sym("oe"),
        sym("is_maj")
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_gc_sweep_syms_slow",
      [
        [sym("tc"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("ne"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("oe"), sym("i64")],
        [sym("is_maj"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("prev_addr"), sym("i64"), [sym("+"), sym("tc"), 104n]],
          [sym("cur"), sym("i64"), [sym("tc-load"), sym("weak-sym-head")]],
          [
            sym("nsz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("ne"), sym("ns")]],
              [sym("-"), sym("ne"), sym("ns")],
              0n
            ]
          ],
          [
            sym("osz"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("is_maj"), 0n],
                [sym("!="), sym("os"), 0n],
                [sym("u>"), sym("oe"), sym("os")]
              ],
              [sym("-"), sym("oe"), sym("os")],
              0n
            ]
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("let"),
            [
              [
                sym("nxt"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 24n]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u<"), [sym("-"), sym("cur"), sym("ns")], sym("nsz")],
                [sym("u<"), [sym("-"), sym("cur"), sym("os")], sym("osz")]
              ],
              [
                sym("let"),
                [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
                  [
                    sym("let"),
                    [[sym("moved"), sym("i64"), [sym("-"), sym("hdr"), 1n]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev_addr")], 0n, sym("moved")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("moved"), 24n]], 0n, sym("nxt")],
                    [sym("set!"), sym("prev_addr"), [sym("+"), sym("moved"), 24n]]
                  ],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev_addr")], 0n, sym("nxt")],
                    [
                      sym("let"),
                      [[sym("wsp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_weak_swept"]]]],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("wsp"),
                        0n,
                        [sym("+"), [sym("load"), sym("i64"), sym("wsp"), 0n], 1n]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("prev_addr"), [sym("+"), sym("cur"), 24n]]
            ],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
            0n
          ],
          [
            sym("let"),
            [[sym("dirty"), sym("i64"), [sym("tc-load"), sym("weak-sym-dirty")]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("dirty"), 1n], 0n],
                [sym("and"), [sym("!="), sym("is_maj"), 0n], [sym("!="), [sym("and"), sym("dirty"), 2n], 0n]]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("bkts"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
                  ],
                  [
                    sym("bend"),
                    sym("i64"),
                    [sym("if"), [sym("!="), sym("is_maj"), 0n], [sym("+"), sym("bkts"), 131072n], sym("bkts")]
                  ],
                  [sym("bp"), sym("i64"), sym("bkts")],
                  [
                    sym("any_surv"),
                    sym("i64"),
                    [sym("call"), "rt_w2p_sym_sweep_table", sym("ns"), sym("nsz"), sym("os"), sym("osz"), sym("is_maj")]
                  ]
                ],
                [
                  sym("while"),
                  [sym("u<"), sym("bp"), sym("bend")],
                  [
                    sym("let"),
                    [[sym("scur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n]]],
                    [
                      sym("if"),
                      [sym("!="), sym("scur"), 0n],
                      [
                        sym("let"),
                        [[sym("pa"), sym("i64"), sym("bp")]],
                        [
                          sym("while"),
                          [sym("!="), sym("scur"), 0n],
                          [
                            sym("let"),
                            [
                              [
                                sym("snxt"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("scur"), 24n]], 0n]
                              ]
                            ],
                            [
                              sym("if"),
                              [
                                sym("or"),
                                [sym("u<"), [sym("-"), sym("scur"), sym("ns")], sym("nsz")],
                                [sym("u<"), [sym("-"), sym("scur"), sym("os")], sym("osz")]
                              ],
                              [
                                sym("let"),
                                [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scur")], 0n]]],
                                [
                                  sym("if"),
                                  [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
                                  [
                                    sym("let"),
                                    [[sym("moved"), sym("i64"), [sym("-"), sym("hdr"), 1n]]],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0n, sym("moved")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("moved"), 24n]], 0n, sym("snxt")],
                                    [sym("set!"), sym("pa"), [sym("+"), sym("moved"), 24n]],
                                    [sym("set!"), sym("any_surv"), 1n]
                                  ],
                                  [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0n, sym("snxt")],
                                    [
                                      sym("let"),
                                      [[sym("wsp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_weak_swept"]]]],
                                      [
                                        sym("store"),
                                        sym("i64"),
                                        sym("wsp"),
                                        0n,
                                        [sym("+"), [sym("load"), sym("i64"), sym("wsp"), 0n], 1n]
                                      ]
                                    ]
                                  ]
                                ]
                              ],
                              [sym("set!"), sym("pa"), [sym("+"), sym("scur"), 24n]]
                            ],
                            [sym("set!"), sym("scur"), sym("snxt")]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("bp"), [sym("+"), sym("bp"), 8n]]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("is_maj"), 0n],
                  [sym("tc-store"), sym("weak-sym-dirty"), [sym("if"), [sym("!="), sym("any_surv"), 0n], 2n, 0n]],
                  [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("old-start")], 0n],
                    [sym("tc-store"), sym("weak-sym-dirty"), [sym("if"), [sym("!="), sym("any_surv"), 0n], 1n, 0n]],
                    [
                      sym("tc-store"),
                      sym("weak-sym-dirty"),
                      [
                        sym("if"),
                        [sym("or"), [sym("!="), sym("any_surv"), 0n], [sym("!="), [sym("and"), sym("dirty"), 2n], 0n]],
                        2n,
                        0n
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_gc_scan_obj",
      [
        [sym("p"), sym("i64")],
        [sym("from_s"), sym("i64")],
        [sym("from_e"), sym("i64")],
        [sym("to_ptr_slot"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1s_gc_scan_obj_2gen",
        sym("p"),
        sym("from_s"),
        sym("from_e"),
        0n,
        0n,
        sym("to_ptr_slot"),
        0n
      ]
    ]
  ];
}

/** Part 7 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_gc_scan_all_roots",
      [
        [sym("tc"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("ne"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("oe"), sym("i64")],
        [sym("to_slot"), sym("i64")],
        [sym("is_maj"), sym("i64")],
        [sym("scan_rem"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cur_fp"), sym("i64"), [sym("fp-get")]]],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("cur_fp"), 0n], [sym("=="), [sym("and"), sym("cur_fp"), 7n], 0n]],
          [
            sym("let"),
            [
              [
                sym("nslots"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur_fp"), 8n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("nslots"), 0n], [sym("<"), sym("nslots"), 65536n]],
              [
                sym("let"),
                [
                  [sym("s_beg"), sym("i64"), [sym("-"), sym("cur_fp"), [sym("*"), [sym("+"), sym("nslots"), 1n], 8n]]],
                  [sym("s_end"), sym("i64"), [sym("-"), sym("cur_fp"), 8n]]
                ],
                [
                  sym("call-void"),
                  "rt_w1s_gc_scan_range_2gen",
                  sym("s_beg"),
                  sym("s_end"),
                  sym("ns"),
                  sym("ne"),
                  sym("os"),
                  sym("oe"),
                  sym("to_slot"),
                  sym("is_maj")
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur_fp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_fp")], 0n]]
        ]
      ],
      [
        sym("let"),
        [[sym("seg"), sym("i64"), [sym("tc-load"), sym("ffi-saved-fp")]]],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("seg"), 0n], [sym("=="), [sym("and"), sym("seg"), 7n], 0n]],
          [
            sym("let"),
            [[sym("sfp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 8n]]],
            [
              sym("while"),
              [sym("and"), [sym("!="), sym("sfp"), 0n], [sym("=="), [sym("and"), sym("sfp"), 7n], 0n]],
              [
                sym("let"),
                [
                  [
                    sym("nslots"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sfp"), 8n]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym(">"), sym("nslots"), 0n], [sym("<"), sym("nslots"), 65536n]],
                  [
                    sym("let"),
                    [
                      [sym("s_beg"), sym("i64"), [sym("-"), sym("sfp"), [sym("*"), [sym("+"), sym("nslots"), 1n], 8n]]],
                      [sym("s_end"), sym("i64"), [sym("-"), sym("sfp"), 8n]]
                    ],
                    [
                      sym("call-void"),
                      "rt_w1s_gc_scan_range_2gen",
                      sym("s_beg"),
                      sym("s_end"),
                      sym("ns"),
                      sym("ne"),
                      sym("os"),
                      sym("oe"),
                      sym("to_slot"),
                      sym("is_maj")
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("sfp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sfp")], 0n]]
            ]
          ],
          [sym("set!"), sym("seg"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 0n]]
        ]
      ],
      [
        sym("call-void"),
        "rt_w1s_gc_scan_range_2gen",
        [sym("+"), sym("tc"), 232n],
        [sym("+"), sym("tc"), 264n],
        sym("ns"),
        sym("ne"),
        sym("os"),
        sym("oe"),
        sym("to_slot"),
        sym("is_maj")
      ],
      [
        sym("call-void"),
        "rt_w1s_gc_scan_range_2gen",
        [sym("+"), sym("tc"), 65480n],
        [sym("+"), sym("tc"), 65488n],
        sym("ns"),
        sym("ne"),
        sym("os"),
        sym("oe"),
        sym("to_slot"),
        sym("is_maj")
      ],
      [
        sym("call-void"),
        "rt_w1s_gc_scan_range_2gen",
        [sym("+"), sym("tc"), 69744n],
        [sym("+"), sym("tc"), 69800n],
        sym("ns"),
        sym("ne"),
        sym("os"),
        sym("oe"),
        sym("to_slot"),
        sym("is_maj")
      ],
      [
        sym("let"),
        [
          [
            sym("jrs"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n]
          ],
          [
            sym("jre"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n]
          ],
          [
            sym("jrs2"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n]
          ],
          [
            sym("jre2"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("jrs"), 0n], [sym("u<"), sym("jrs"), sym("jre")]],
          [
            sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            sym("jrs"),
            sym("jre"),
            sym("ns"),
            sym("ne"),
            sym("os"),
            sym("oe"),
            sym("to_slot"),
            sym("is_maj")
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("jrs2"), 0n], [sym("u<"), sym("jrs2"), sym("jre2")]],
          [
            sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            sym("jrs2"),
            sym("jre2"),
            sym("ns"),
            sym("ne"),
            sym("os"),
            sym("oe"),
            sym("to_slot"),
            sym("is_maj")
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("jnode"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
            ]
          ],
          [
            sym("while"),
            [sym("!="), sym("jnode"), 0n],
            [
              sym("let"),
              [
                [
                  sym("cs"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jnode"), 33554408n]], 0n]
                ],
                [
                  sym("ce"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jnode"), 33554416n]], 0n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u<"), sym("cs"), sym("ce")],
                  [sym("!="), sym("cs"), sym("jrs")],
                  [sym("!="), sym("cs"), sym("jrs2")]
                ],
                [
                  sym("call-void"),
                  "rt_w1s_gc_scan_range_2gen",
                  sym("cs"),
                  sym("ce"),
                  sym("ns"),
                  sym("ne"),
                  sym("os"),
                  sym("oe"),
                  sym("to_slot"),
                  sym("is_maj")
                ]
              ]
            ],
            [
              sym("set!"),
              sym("jnode"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jnode"), 33554424n]], 0n]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("eargc"), sym("i64"), [sym("tc-load"), sym("extra-argc")]]],
        [
          sym("if"),
          [sym(">"), sym("eargc"), 0n],
          [
            sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            [sym("+"), sym("tc"), 512n],
            [sym("+"), sym("tc"), [sym("+"), 512n, [sym("*"), sym("eargc"), 8n]]],
            sym("ns"),
            sym("ne"),
            sym("os"),
            sym("oe"),
            sym("to_slot"),
            sym("is_maj")
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("non-main")], 0n],
        [
          sym("progn"),
          [
            sym("let"),
            [
              [sym("sr_s"), sym("i64"), [sym("sym-addr"), "rt_static_roots_start"]],
              [sym("sr_e"), sym("i64"), [sym("sym-addr"), "rt_static_roots_end"]],
              [sym("mg_s"), sym("i64"), [sym("sym-addr"), "xa_mut_globals_start"]],
              [sym("mg_e"), sym("i64"), [sym("sym-addr"), "xa_mut_globals_end"]]
            ],
            [
              sym("if"),
              [sym("u<"), sym("sr_s"), sym("sr_e")],
              [
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                sym("sr_s"),
                sym("sr_e"),
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
              ]
            ],
            [
              sym("if"),
              [sym("u<"), sym("mg_s"), sym("mg_e")],
              [
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                sym("mg_s"),
                sym("mg_e"),
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n],
              0n
            ],
            [
              sym("let"),
              [
                [sym("cg_s"), sym("i64"), [sym("sym-addr"), "xa_const_globals_start"]],
                [sym("cg_e"), sym("i64"), [sym("sym-addr"), "xa_const_globals_end"]]
              ],
              [
                sym("if"),
                [sym("u<"), sym("cg_s"), sym("cg_e")],
                [
                  sym("call-void"),
                  "rt_w1s_gc_scan_range_2gen",
                  sym("cg_s"),
                  sym("cg_e"),
                  sym("ns"),
                  sym("ne"),
                  sym("os"),
                  sym("oe"),
                  sym("to_slot"),
                  sym("is_maj")
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("scan_rem"), 0n],
        [
          sym("let"),
          [
            [sym("rcnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
            [sym("rbuf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
            [sym("ri"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("rbuf"), 0n], [sym(">"), sym("rcnt"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("ri"), sym("rcnt")],
              [
                sym("let"),
                [
                  [
                    sym("slot_addr"),
                    sym("i64"),
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rbuf")], sym("ri"), 8n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("slot_addr"), 1n], 0n],
                  [
                    sym("let"),
                    [[sym("wob"), sym("i64"), [sym("-"), sym("slot_addr"), 1n]]],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), sym("is_maj"), 0n],
                        [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wob")], 0n], 1n], 0n]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("_wnx"),
                            sym("i64"),
                            [
                              sym("call"),
                              "rt_w1s_gc_scan_obj_2gen",
                              sym("wob"),
                              sym("ns"),
                              sym("ne"),
                              sym("os"),
                              sym("oe"),
                              sym("to_slot"),
                              sym("is_maj")
                            ]
                          ]
                        ],
                        [sym("set!"), sym("_wnx"), 0n]
                      ]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot_addr")], 0n]]],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), [sym("and"), sym("ov"), 7n], 0n], [sym("!="), sym("ov"), 7n]],
                      [
                        sym("let"),
                        [
                          [
                            sym("nv"),
                            sym("i64"),
                            [
                              sym("call"),
                              "rt_w1s_gc_copy_2gen",
                              sym("ov"),
                              sym("ns"),
                              sym("ne"),
                              sym("os"),
                              sym("oe"),
                              sym("to_slot"),
                              sym("is_maj")
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("nv"), sym("ov")],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot_addr")], 0n, sym("nv")]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1n]]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("hmask"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("hmask"), 0n],
          [
            sym("let"),
            [[sym("hi"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("hi"), 62n],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("shr"), sym("hmask"), sym("hi")], 1n], 0n],
                [
                  sym("let"),
                  [[sym("hslot"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("hi"), 4n]]]],
                  [
                    sym("call-void"),
                    "rt_w1s_gc_scan_range_2gen",
                    sym("hslot"),
                    [sym("+"), sym("hslot"), 8n],
                    sym("ns"),
                    sym("ne"),
                    sym("os"),
                    sym("oe"),
                    sym("to_slot"),
                    sym("is_maj")
                  ]
                ]
              ],
              [sym("set!"), sym("hi"), [sym("+"), sym("hi"), 1n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 8 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_gc_run` factored via xa-air-rt-w1s-rt-gc-run-form. */
// local
function xaAirRtW1sGcArenaRoutinesBPart08(): unknown {
  return [xaAirRtW1sRtGcRunForm()];
}

/** Part 9 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart09(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_req_room",
      [[sym("req"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("req"), 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [[sym("r4"), sym("i64"), [sym("shl"), sym("req"), 2n]]],
        [
          sym("if"),
          [
            sym("=="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 320n]], 0n],
            2n
          ],
          [
            sym("let"),
            [
              [
                sym("cap"),
                sym("i64"),
                [
                  sym("+"),
                  sym("req"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 336n]], 0n]
                ]
              ]
            ],
            [sym("ret"), [sym("if"), [sym("u<"), sym("cap"), sym("r4")], sym("cap"), sym("r4")]]
          ]
        ],
        [sym("ret"), sym("r4")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_old_keep",
      [
        [sym("new_sz"), sym("i64")],
        [sym("live_o"), sym("i64")],
        [sym("req"), sym("i64")],
        [sym("young"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [
            sym("req_eff"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym(">"), sym("mcap"), 0n],
                [sym("u>"), [sym("+"), sym("live_o"), sym("req")], sym("mcap")]
              ],
              0n,
              sym("req")
            ]
          ],
          [sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
          [
            sym("yz"),
            sym("i64"),
            [sym("if"), [sym("u>"), sym("young"), sym("nsz")], sym("young"), sym("nsz")]
          ],
          [
            sym("live_k"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              sym("live_o"),
              [sym("shl"), sym("live_o"), 1n]
            ]
          ],
          [
            sym("k0"),
            sym("i64"),
            [sym("+"), [sym("+"), sym("live_k"), [sym("call"), "rt_w1s_req_room", sym("req_eff")]], 4096n]
          ],
          [sym("semi"), sym("i64"), [sym("tc-load"), sym("semi-size")]],
          [
            sym("k1"),
            sym("i64"),
            [sym("+"), [sym("if"), [sym("u>"), sym("semi"), sym("k0")], sym("semi"), sym("k0")], sym("yz")]
          ],
          [
            sym("keep0"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), [sym("arch-id")], 1n],
              [sym("and"), [sym("+"), sym("k1"), 16383n], -16384n],
              [sym("and"), [sym("+"), sym("k1"), 4095n], -4096n]
            ]
          ],
          [sym("min_raw"), sym("i64"), [sym("+"), sym("live_o"), sym("req_eff")]],
          [
            sym("min_k"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), [sym("arch-id")], 1n],
              [sym("and"), [sym("+"), sym("min_raw"), 16383n], -16384n],
              [sym("and"), [sym("+"), sym("min_raw"), 4095n], -4096n]
            ]
          ],
          [
            sym("cap_raw"),
            sym("i64"),
            [
              sym("if"),
              [sym("u>"), 4294967296n, [sym("+"), sym("yz"), 16384n]],
              [sym("-"), 4294967296n, [sym("+"), sym("yz"), 16384n]],
              4294967296n
            ]
          ],
          [
            sym("cap0"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), [sym("arch-id")], 1n],
              [sym("and"), sym("cap_raw"), -16384n],
              [sym("and"), sym("cap_raw"), -4096n]
            ]
          ],
          [
            sym("cap1"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u<"), sym("mcap"), sym("cap0")]],
              sym("mcap"),
              sym("cap0")
            ]
          ],
          [
            sym("cap"),
            sym("i64"),
            [sym("if"), [sym("u>"), sym("min_k"), sym("cap1")], sym("min_k"), sym("cap1")]
          ],
          [
            sym("keep1"),
            sym("i64"),
            [sym("if"), [sym("u<"), sym("keep0"), sym("cap")], sym("keep0"), sym("cap")]
          ],
          [
            sym("keep"),
            sym("i64"),
            [sym("if"), [sym("u<"), sym("keep1"), sym("min_k")], sym("min_k"), sym("keep1")]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("u<"), sym("keep"), sym("new_sz")], sym("keep"), sym("new_sz")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_old_trim",
      [
        [sym("new_old"), sym("i64")],
        [sym("new_sz"), sym("i64")],
        [sym("live_o"), sym("i64")],
        [sym("req"), sym("i64")],
        [sym("young"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("keep"),
            sym("i64"),
            [sym("call"), "rt_w1s_old_keep", sym("new_sz"), sym("live_o"), sym("req"), sym("young")]
          ]
        ],
        [
          sym("if"),
          [sym("u<"), sym("keep"), sym("new_sz")],
          [
            sym("progn"),
            [
              sym("sys-void"),
              sym("munmap"),
              [sym("+"), sym("new_old"), sym("keep")],
              [sym("-"), sym("new_sz"), sym("keep")]
            ],
            [sym("tc-store"), sym("old-end"), [sym("+"), sym("new_old"), sym("keep")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_ring_ok",
      [[sym("ns"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("ns"), 0n], [sym("!="), [sym("tc-load"), sym("non-main")], 0n]],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("rb"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n]
          ]
        ],
        [
          sym("ret"),
          [sym("if"), [sym("and"), [sym("!="), sym("rb"), 0n], [sym("=="), sym("rb"), sym("ns")]], 1n, 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_pfree_large_alloc",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("sz"), 65536n],
            [sym("u<"), sym("nsz"), 4194304n],
            [sym("u>"), sym("sz"), [sym("shl"), sym("nsz"), 1n]],
            [sym("!="), [sym("tc-load"), sym("sandbox")], 0n],
            [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
            [sym("!="), [sym("tc-load"), sym("gc-major-cnt")], 0n],
            [sym("!="), [sym("tc-load"), sym("old-alt-start")], 0n],
            [sym("=="), [sym("call"), "rt_w1s_ring_ok", [sym("tc-load"), sym("nursery-start")]], 0n]
          ],
          [sym("tailcall"), "rt_alloc", sym("sz")]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("old-start")], 0n],
          [
            sym("let"),
            [
              [
                sym("isz"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("u<="), sym("nsz"), 12582912n],
                  [sym("+"), [sym("shl"), sym("nsz"), 2n], sym("nsz")],
                  67108864n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("call"), "rt_w1s_old_try_init", sym("isz")], 0n],
              [sym("tailcall"), "rt_alloc", sym("sz")]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
            [sym("next"), sym("i64"), [sym("+"), sym("ob"), sym("sz")]],
            [
              sym("budget"),
              sym("i64"),
              [sym("if"), [sym("u<="), sym("nsz"), 12582912n], [sym("shl"), sym("nsz"), 2n], 50331648n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), [sym("-"), sym("next"), [sym("tc-load"), sym("old-start")]], sym("budget")],
              [sym("u>"), sym("next"), [sym("tc-load"), sym("old-end")]]
            ],
            [sym("tailcall"), "rt_alloc", sym("sz")]
          ],
          [sym("tc-store"), sym("old-bump"), sym("next")],
          [
            sym("tc-store"),
            sym("gc-bytes-alloc"),
            [sym("+"), [sym("tc-load"), sym("gc-bytes-alloc")], sym("sz")]
          ],
          [sym("ret"), sym("ob")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_ring_leave",
      [[sym("os"), sym("i64")], [sym("oe"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("rs"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
          [sym("sb"), sym("i64"), [sym("and"), sym("rs"), -2n]],
          [sym("rr"), sym("i64"), [sym("-"), [sym("tc-load"), sym("old-alt-end")], sym("sb")]]
        ],
        [sym("if"), [sym("=="), [sym("and"), sym("rs"), 1n], 0n], [sym("ret")]],
        [sym("tc-store"), sym("old-alt-start"), 0n],
        [sym("tc-store"), sym("old-alt-end"), 0n],
        [sym("sys-void"), sym("munmap"), sym("sb"), sym("rr")],
        [
          sym("if"),
          [sym("!="), sym("os"), 0n],
          [
            sym("let"),
            [
              [
                sym("te"),
                sym("i64"),
                [
                  sym("+"),
                  sym("os"),
                  [
                    sym("if"),
                    [sym("=="), [sym("arch-id")], 1n],
                    [sym("and"), [sym("+"), [sym("-"), sym("oe"), sym("os")], 16383n], -16384n],
                    [sym("and"), [sym("+"), [sym("-"), sym("oe"), sym("os")], 4095n], -4096n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u<"), sym("te"), [sym("+"), sym("os"), sym("rr")]],
              [sym("sys-void"), sym("munmap"), sym("te"), [sym("-"), [sym("+"), sym("os"), sym("rr")], sym("te")]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_gc_grow_for",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cur_s"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("cur_e"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
          [
            sym("live"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("cur_s"), 0n], [sym("u>="), sym("cur_hp"), sym("cur_s")]],
              [sym("-"), sym("cur_hp"), sym("cur_s")],
              0n
            ]
          ],
          [sym("need"), sym("i64"), [sym("+"), sym("live"), sym("nbytes")]],
          [
            sym("cur_sz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("cur_s"), 0n], [sym("u>"), sym("cur_e"), sym("cur_s")]],
              [sym("-"), sym("cur_e"), sym("cur_s")],
              65536n
            ]
          ],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [sym("new_sz"), sym("i64"), [sym("if"), [sym("u<"), sym("cur_sz"), 65536n], 65536n, sym("cur_sz")]]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("need"), sym("mcap")]],
          [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
        ],
        [
          sym("while"),
          [sym("u<"), sym("new_sz"), sym("need")],
          [
            sym("if"),
            [sym("u>="), sym("new_sz"), 2147483648n],
            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
          ],
          [sym("set!"), sym("new_sz"), [sym("shl"), sym("new_sz"), 1n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("new_sz"), sym("mcap")]],
          [sym("set!"), sym("new_sz"), sym("mcap")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1n], 0n],
          [
            sym("call-void"),
            "rt_w1s_ring_leave",
            [sym("tc-load"), sym("old-start")],
            [sym("tc-load"), sym("old-end")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
            [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("alt_s"), 0n],
              [sym("u>"), sym("alt_e"), sym("alt_s")],
              [sym("!="), sym("alt_s"), sym("os")]
            ],
            [
              sym("progn"),
              [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]],
              [sym("tc-store"), sym("old-alt-start"), 0n],
              [sym("tc-store"), sym("old-alt-end"), 0n]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("new_sz"), 3n, 34n, -1n, 0n]]],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("cur_s"), 0n],
            [
              sym("progn"),
              [sym("tc-store"), sym("nursery-start"), sym("m")],
              [sym("tc-store"), sym("nursery-end"), [sym("+"), sym("m"), sym("new_sz")]],
              [sym("tc-store"), sym("nursery-size"), sym("new_sz")],
              [sym("hp-set"), sym("m")],
              [sym("hl-set"), [sym("+"), sym("m"), sym("new_sz")]],
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [
                  sym("let"),
                  [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]],
                    0n,
                    [sym("+"), sym("m"), sym("new_sz")]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("m")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, sym("m")]
                ]
              ]
            ],
            [
              sym("progn"),
              [sym("tc-store"), sym("old-alt-start"), sym("m")],
              [sym("tc-store"), sym("old-alt-end"), [sym("+"), sym("m"), sym("new_sz")]],
              [sym("call-void"), "rt_gc_entry"]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 10 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_perm_alloc",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), sym("nbytes"), 536870912n],
        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
      ],
      [
        sym("let"),
        [
          [
            sym("sz"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("nbytes"), 0n], 8n, [sym("and"), [sym("+"), sym("nbytes"), 7n], -8n]]
          ],
          [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_lock"]]],
          [sym("lkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432n]]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let-mv"),
            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
            [sym("cas"), sym("i64"), sym("lp"), 0n, 0n, 1n],
            [sym("if"), sym("ok"), [sym("break")]]
          ],
          [sym("spin-hint")]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("lkp"),
          0n,
          [sym("or"), [sym("load"), sym("i64"), sym("lkp"), 0n], 1n]
        ],
        [
          sym("let*"),
          [
            [sym("pp_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_ptr"]]],
            [sym("pe_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_end"]]],
            [sym("p"), sym("i64"), [sym("load"), sym("i64"), sym("pp_addr"), 0n]],
            [sym("pend"), sym("i64"), [sym("load"), sym("i64"), sym("pe_addr"), 0n]]
          ],
          [
            sym("if"),
            [sym("u>"), [sym("+"), sym("p"), sym("sz")], sym("pend")],
            [
              sym("let*"),
              [
                [sym("need"), sym("i64"), [sym("+"), sym("sz"), 16n]],
                [
                  sym("chunk"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("u<"), sym("need"), 8388608n],
                    8388608n,
                    [sym("and"), [sym("+"), sym("need"), 4095n], -4096n]
                  ]
                ],
                [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("chunk"), 3n, 34n, -1n, 0n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    sym("lkp"),
                    0n,
                    [sym("and"), [sym("load"), sym("i64"), sym("lkp"), 0n], -2n]
                  ],
                  [sym("store-rel"), sym("i64"), sym("lp"), 0n, 0n],
                  [sym("call-void"), "rt_gc_oom"],
                  [sym("ret"), 0n]
                ]
              ],
              [
                sym("impl"),
                [
                  sym("static"),
                  [sym("set!"), sym("p"), sym("m")],
                  [sym("set!"), sym("pend"), [sym("+"), sym("m"), sym("chunk")]],
                  [sym("store"), sym("i64"), sym("pe_addr"), 0n, sym("pend")]
                ],
                [
                  sym("portable"),
                  [
                    sym("let"),
                    [[sym("hp_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_chunk_head"]]]],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("m")],
                      0n,
                      [sym("load"), sym("i64"), sym("hp_addr"), 0n]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, sym("chunk")],
                    [sym("store"), sym("i64"), sym("hp_addr"), 0n, sym("m")]
                  ],
                  [sym("set!"), sym("p"), [sym("+"), sym("m"), 16n]],
                  [sym("set!"), sym("pend"), [sym("+"), sym("m"), sym("chunk")]],
                  [sym("store"), sym("i64"), sym("pe_addr"), 0n, sym("pend")]
                ]
              ]
            ]
          ],
          [sym("store"), sym("i64"), sym("pp_addr"), 0n, [sym("+"), sym("p"), sym("sz")]],
          [
            sym("store"),
            sym("i64"),
            sym("lkp"),
            0n,
            [sym("and"), [sym("load"), sym("i64"), sym("lkp"), 0n], -2n]
          ],
          [sym("store-rel"), sym("i64"), sym("lp"), 0n, 0n],
          [sym("ret"), sym("p")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_perm_alloc_grow_try_nolock",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("u>"), sym("nbytes"), 536870912n], [sym("ret"), 0n, 1n]],
      [
        sym("let*"),
        [
          [
            sym("sz"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("nbytes"), 0n], 8n, [sym("and"), [sym("+"), sym("nbytes"), 7n], -8n]]
          ],
          [sym("need"), sym("i64"), [sym("+"), sym("sz"), 16n]],
          [
            sym("chunk"),
            sym("i64"),
            [
              sym("if"),
              [sym("u<"), sym("need"), 8388608n],
              8388608n,
              [sym("and"), [sym("+"), sym("need"), 4095n], -4096n]
            ]
          ],
          [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("chunk"), 3n, 34n, -1n, 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
          [sym("ret"), 0n, 2n]
        ],
        [
          sym("impl"),
          [
            sym("static"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_end"]],
              0n,
              [sym("+"), sym("m"), sym("chunk")]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_ptr"]],
              0n,
              [sym("+"), sym("m"), sym("sz")]
            ],
            [sym("ret"), sym("m"), 0n]
          ],
          [
            sym("portable"),
            [
              sym("let"),
              [[sym("hp_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_chunk_head"]]]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("m")],
                0n,
                [sym("load"), sym("i64"), sym("hp_addr"), 0n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, sym("chunk")],
              [sym("store"), sym("i64"), sym("hp_addr"), 0n, sym("m")]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_end"]],
              0n,
              [sym("+"), sym("m"), sym("chunk")]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_ptr"]],
              0n,
              [sym("+"), [sym("+"), sym("m"), 16n], sym("sz")]
            ],
            [sym("ret"), [sym("+"), sym("m"), 16n], 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_perm_alloc_grow_nolock",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("p"), sym("i64")], [sym("err"), sym("i64")]],
        [sym("call"), "rt_w1s_perm_alloc_grow_try_nolock", sym("nbytes")],
        [sym("if"), [sym("=="), sym("err"), 0n], [sym("ret"), sym("p")]],
        [
          sym("let"),
          [[sym("lkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432n]]]],
          [
            sym("store"),
            sym("i64"),
            sym("lkp"),
            0n,
            [sym("and"), [sym("load"), sym("i64"), sym("lkp"), 0n], -2n]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_lock"]], 0n, 0n],
          [
            sym("if"),
            [sym("=="), sym("err"), 1n],
            [sym("call-void"), "rt_prim_oob"],
            [sym("call-void"), "rt_gc_oom"]
          ],
          [sym("ret"), 0n]
        ]
      ]
    ]
  ];
}

/** Part 11 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart11(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_freeze_xf_leaf",
      [[sym("v"), sym("i64")], [sym("obj"), sym("i64")], [sym("hdr"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("sz"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
          [sym("saved"), sym("i64"), [sym("+"), sym("obj"), sym("sz")]],
          [sym("existing"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("saved")], 0n]]
        ],
        [sym("if"), [sym("!="), sym("existing"), 0n], [sym("ret"), sym("existing"), 0n]],
        [
          sym("let-mv"),
          [[sym("dst"), sym("i64")], [sym("err"), sym("i64")]],
          [sym("call"), "rt_w1s_perm_alloc_grow_try_nolock", sym("sz")],
          [sym("if"), [sym("!="), sym("err"), 0n], [sym("ret"), sym("v"), sym("err")]],
          [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("obj")], sym("sz")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dst")], 0n, [sym("and"), sym("hdr"), -5n]],
          [
            sym("let"),
            [[sym("out"), sym("i64"), [sym("or"), sym("dst"), [sym("and"), sym("v"), 7n]]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("saved")], 0n, sym("out")],
            [sym("ret"), sym("out"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_freeze_copy_nolock",
      [
        [sym("v"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("nsz"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("osz"), sym("i64")]
      ],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("v"), 7n]]],
        [sym("if"), [sym("u>="), [sym("-"), sym("tg"), 1n], 6n], [sym("ret"), sym("v"), 0n]],
        [
          sym("let"),
          [[sym("obj"), sym("i64"), [sym("-"), sym("v"), sym("tg")]]],
          [
            sym("if"),
            [
              sym("not"),
              [
                sym("or"),
                [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                [sym("u<"), [sym("-"), sym("obj"), sym("os")], sym("osz")]
              ]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 5n]],
                [
                  sym("let"),
                  [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hdr"), 4n], 0n],
                    [sym("tailcall"), "rt_w1s_freeze_xf_leaf", sym("v"), sym("obj"), sym("hdr")]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("hdr"), 248n], 144n],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("obj"), 16n]], 8n, 1n]
                  ]
                ]
              ],
              [sym("ret"), sym("v"), 0n]
            ]
          ],
          [
            sym("let"),
            [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
              [sym("ret"), [sym("or"), [sym("-"), sym("hdr"), 1n], sym("tg")], 0n]
            ],
            [
              sym("let*"),
              [
                [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
                [
                  sym("sz"),
                  sym("i64"),
                  [sym("if"), [sym("<="), sym("totb"), 0n], 8n, [sym("and"), [sym("+"), sym("totb"), 7n], -8n]]
                ],
                [sym("pp_i"), sym("i64"), [sym("sym-addr"), "rt_perm_ptr"]],
                [sym("pe_i"), sym("i64"), [sym("sym-addr"), "rt_perm_end"]],
                [sym("p0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp_i")], 0n]],
                [sym("pend"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pe_i")], 0n]],
                [sym("dst"), sym("i64"), 0n]
              ],
              [sym("if"), [sym("=="), sym("sub"), 96n], [sym("ret"), sym("v"), 1n]],
              [
                sym("if"),
                [sym("u<="), sym("sz"), [sym("-"), sym("pend"), sym("p0")]],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pp_i")], 0n, [sym("+"), sym("p0"), sym("sz")]],
                  [sym("set!"), sym("dst"), sym("p0")]
                ],
                [
                  sym("let-mv"),
                  [[sym("gdst"), sym("i64")], [sym("gerr"), sym("i64")]],
                  [sym("call"), "rt_w1s_perm_alloc_grow_try_nolock", sym("sz")],
                  [sym("if"), [sym("!="), sym("gerr"), 0n], [sym("ret"), sym("v"), sym("gerr")]],
                  [sym("set!"), sym("dst"), sym("gdst")]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                  [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]]
                ],
                [sym("store"), sym("i64"), sym("dp"), 0n, sym("hdr")],
                [
                  sym("if"),
                  [sym("=="), sym("totb"), 24n],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    8n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("totb"), 16n],
                    [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                    [
                      sym("if"),
                      [sym("=="), sym("totb"), 32n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("dp"),
                          16n,
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 16n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("totb"), 40n],
                        [
                          sym("progn"),
                          [
                            sym("vstore"),
                            [sym("vec"), sym("i8"), 16n],
                            sym("dp"),
                            8n,
                            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                          ],
                          [
                            sym("vstore"),
                            [sym("vec"), sym("i8"), 16n],
                            sym("dp"),
                            24n,
                            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("totb"), 48n],
                          [
                            sym("progn"),
                            [
                              sym("vstore"),
                              [sym("vec"), sym("i8"), 16n],
                              sym("dp"),
                              8n,
                              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                            ],
                            [
                              sym("vstore"),
                              [sym("vec"), sym("i8"), 16n],
                              sym("dp"),
                              24n,
                              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 24n]
                            ],
                            [sym("store"), sym("i64"), sym("dp"), 40n, [sym("load"), sym("i64"), sym("op"), 40n]]
                          ],
                          [
                            sym("if"),
                            [sym("u>="), sym("totb"), 56n],
                            [
                              sym("let"),
                              [[sym("off"), sym("i64"), [sym("-"), sym("totb"), 16n]]],
                              [
                                sym("while"),
                                [sym(">="), sym("off"), 8n],
                                [
                                  sym("vstore"),
                                  [sym("vec"), sym("i8"), 16n],
                                  sym("dp"),
                                  sym("off"),
                                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), sym("off")]
                                ],
                                [sym("set!"), sym("off"), [sym("-"), sym("off"), 16n]]
                              ],
                              [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16n],
                                sym("dp"),
                                8n,
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("store"), sym("i64"), sym("op"), 0n, [sym("or"), sym("dst"), 1n]]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("shr"), 577282362n, [sym("shr"), sym("sub"), 3n]], 1n], 0n],
                [sym("ret"), [sym("or"), sym("dst"), sym("tg")], sym("dst")]
              ],
              [sym("ret"), [sym("or"), sym("dst"), sym("tg")], 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_freeze_wl_grow",
      [
        [sym("wl_ptr"), sym("i64")],
        [sym("wl_cap"), sym("i64")],
        [sym("wl_len"), sym("i64")],
        [sym("wl_is_mmap"), sym("i64")]
      ],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("u>="), sym("wl_cap"), 67108864n], [sym("ret"), 0n, 0n]],
      [
        sym("let*"),
        [
          [
            sym("ncap"),
            sym("i64"),
            [sym("if"), [sym("=="), sym("wl_is_mmap"), 0n], 1024n, [sym("shl"), sym("wl_cap"), 1n]]
          ],
          [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 3n]],
          [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("nbytes"), 3n, 34n, -1n, 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
          [sym("ret"), 0n, 0n]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), sym("m")],
          [sym("i64->ptr"), sym("wl_ptr")],
          [sym("shl"), sym("wl_len"), 3n]
        ],
        [
          sym("if"),
          [sym("!="), sym("wl_is_mmap"), 0n],
          [sym("sys-void"), sym("munmap"), sym("wl_ptr"), [sym("shl"), sym("wl_cap"), 3n]]
        ],
        [sym("ret"), sym("m"), sym("ncap")]
      ]
    ]
  ];
}

/** Part 12 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart12(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_freeze_val_nolock",
      [
        [sym("v"), sym("i64")],
        [sym("depth"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("nsz"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("osz"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("root_v"), sym("i64")], [sym("root_st"), sym("i64")]],
        [sym("call"), "rt_w1s_freeze_copy_nolock", sym("v"), sym("ns"), sym("nsz"), sym("os"), sym("osz")],
        [sym("if"), [sym("=="), sym("root_st"), 0n], [sym("ret"), sym("root_v")]],
        [
          sym("if"),
          [sym("u<="), sym("root_st"), 2n],
          [
            sym("let"),
            [[sym("lkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432n]]]],
            [
              sym("store"),
              sym("i64"),
              sym("lkp"),
              0n,
              [sym("and"), [sym("load"), sym("i64"), sym("lkp"), 0n], -2n]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_lock"]], 0n, 0n],
            [
              sym("if"),
              [sym("=="), sym("root_st"), 1n],
              [sym("call-void"), "rt_prim_oob"],
              [sym("call-void"), "rt_gc_oom"]
            ],
            [sym("ret"), sym("v")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("wl_ptr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024n]]],
            [sym("wl_cap"), sym("i64"), 128n],
            [sym("wl_len"), sym("i64"), 0n],
            [sym("wl_mmap"), sym("i64"), 0n],
            [sym("cur"), sym("i64"), sym("root_st")],
            [sym("err"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let*"),
              [
                [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
                [sym("sb"), sym("i64"), 0n],
                [sym("se"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("=="), sym("sub"), 8n],
                [
                  sym("progn"),
                  [sym("set!"), sym("sb"), [sym("+"), sym("cur"), 8n]],
                  [sym("set!"), sym("se"), [sym("+"), sym("cur"), 24n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 232n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("sb"), [sym("+"), sym("cur"), 16n]],
                    [sym("set!"), sym("se"), [sym("+"), sym("cur"), sym("totb")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 104n],
                    [
                      sym("let"),
                      [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]],
                      [sym("set!"), sym("sb"), [sym("+"), sym("cur"), 16n]],
                      [sym("set!"), sym("se"), [sym("+"), [sym("+"), sym("cur"), 16n], [sym("shl"), sym("n"), 3n]]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("sub"), 32n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("sb"), [sym("+"), sym("cur"), 32n]],
                        [sym("set!"), sym("se"), [sym("+"), sym("cur"), sym("totb")]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("sub"), 168n],
                        [
                          sym("progn"),
                          [sym("set!"), sym("sb"), [sym("+"), sym("cur"), 16n]],
                          [sym("set!"), sym("se"), [sym("+"), sym("cur"), 24n]]
                        ],
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), [sym("shr"), 38306088n, [sym("shr"), sym("sub"), 3n]], 1n], 0n],
                          [
                            sym("progn"),
                            [sym("set!"), sym("sb"), [sym("+"), sym("cur"), 8n]],
                            [sym("set!"), sym("se"), [sym("+"), sym("cur"), 16n]]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("next_cur"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("u<"), sym("sb"), sym("se")],
                  [
                    sym("let*"),
                    [
                      [sym("ev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n]],
                      [sym("etg"), sym("i64"), [sym("and"), sym("ev"), 7n]]
                    ],
                    [
                      sym("if"),
                      [sym("u<"), [sym("-"), sym("etg"), 1n], 6n],
                      [
                        sym("let-mv"),
                        [[sym("fev"), sym("i64")], [sym("est"), sym("i64")]],
                        [sym("call"), "rt_w1s_freeze_copy_nolock", sym("ev"), sym("ns"), sym("nsz"), sym("os"), sym("osz")],
                        [
                          sym("if"),
                          [sym("and"), [sym("!="), sym("est"), 0n], [sym("u<="), sym("est"), 2n]],
                          [sym("progn"), [sym("set!"), sym("err"), sym("est")], [sym("break")]]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("fev"), sym("ev")],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, sym("fev")]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("est"), 0n],
                          [
                            sym("if"),
                            [sym("=="), sym("next_cur"), 0n],
                            [sym("set!"), sym("next_cur"), sym("est")],
                            [
                              sym("progn"),
                              [
                                sym("if"),
                                [sym(">="), sym("wl_len"), sym("wl_cap")],
                                [
                                  sym("let-mv"),
                                  [[sym("np"), sym("i64")], [sym("nc"), sym("i64")]],
                                  [sym("call"), "rt_w1s_freeze_wl_grow", sym("wl_ptr"), sym("wl_cap"), sym("wl_len"), sym("wl_mmap")],
                                  [
                                    sym("if"),
                                    [sym("=="), sym("np"), 0n],
                                    [sym("progn"), [sym("set!"), sym("err"), 2n], [sym("break")]]
                                  ],
                                  [sym("set!"), sym("wl_ptr"), sym("np")],
                                  [sym("set!"), sym("wl_cap"), sym("nc")],
                                  [sym("set!"), sym("wl_mmap"), 1n]
                                ]
                              ],
                              [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("wl_ptr")], sym("wl_len"), 8n, 0n, sym("est")],
                              [sym("set!"), sym("wl_len"), [sym("+"), sym("wl_len"), 1n]]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("sb"), [sym("+"), sym("sb"), 8n]]
                ],
                [sym("if"), [sym("!="), sym("err"), 0n], [sym("break")]],
                [
                  sym("if"),
                  [sym("!="), sym("next_cur"), 0n],
                  [sym("set!"), sym("cur"), sym("next_cur")],
                  [
                    sym("if"),
                    [sym(">"), sym("wl_len"), 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("wl_len"), [sym("-"), sym("wl_len"), 1n]],
                      [
                        sym("set!"),
                        sym("cur"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("wl_ptr")], sym("wl_len"), 8n, 0n]
                      ]
                    ],
                    [sym("break")]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("wl_mmap"), 0n],
            [sym("sys-void"), sym("munmap"), sym("wl_ptr"), [sym("shl"), sym("wl_cap"), 3n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("err"), 0n],
            [
              sym("let"),
              [[sym("lkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432n]]]],
              [
                sym("store"),
                sym("i64"),
                sym("lkp"),
                0n,
                [sym("and"), [sym("load"), sym("i64"), sym("lkp"), 0n], -2n]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_lock"]], 0n, 0n],
              [
                sym("if"),
                [sym("=="), sym("err"), 1n],
                [sym("call-void"), "rt_prim_oob"],
                [sym("call-void"), "rt_gc_oom"]
              ]
            ]
          ],
          [sym("ret"), sym("root_v")]
        ]
      ]
    ]
  ];
}

/** Part 13 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart13(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_freeze_val",
      [[sym("v"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("v"), 7n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("v"), 7n]],
          [sym("ret"), sym("v")]
        ],
        [
          sym("impl"),
          [sym("wasm32"), [sym("progn")]],
          [sym("portable"), [sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("v")]]
        ],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("v"), sym("tg")]],
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
            [
              sym("nsz"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("ne"), sym("ns")]],
                [sym("-"), sym("ne"), sym("ns")],
                0n
              ]
            ],
            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
            [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
            [
              sym("osz"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
                [sym("-"), sym("oe"), sym("os")],
                0n
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("not"),
              [
                sym("or"),
                [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                [sym("u<"), [sym("-"), sym("obj"), sym("os")], sym("osz")]
              ]
            ],
            [
              sym("let"),
              [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
              [
                sym("if"),
                [
                  sym("not"),
                  [
                    sym("and"),
                    [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 5n]],
                    [sym("!="), [sym("and"), sym("hdr"), 4n], 0n]
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("tg"), 2n], [sym("=="), [sym("and"), sym("hdr"), 248n], 144n]],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("obj"), 16n]], 8n, 1n]
                  ],
                  [sym("ret"), sym("v")]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
              [sym("ret"), [sym("or"), [sym("-"), sym("hdr"), 1n], sym("tg")]]
            ]
          ],
          [
            sym("let"),
            [
              [sym("lp_i"), sym("i64"), [sym("sym-addr"), "rt_perm_lock"]],
              [sym("lkp_i"), sym("i64"), [sym("+"), [sym("tc-load"), sym("base")], 432n]]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let-mv"),
                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("lp_i")], 0n, 0n, 1n],
                [sym("if"), sym("ok"), [sym("break")]]
              ],
              [sym("spin-hint")]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("lkp_i")],
              0n,
              [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lkp_i")], 0n], 1n]
            ],
            [
              sym("let"),
              [
                [
                  sym("res"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1s_freeze_val_nolock",
                    sym("v"),
                    0n,
                    sym("ns"),
                    sym("nsz"),
                    sym("os"),
                    sym("osz")
                  ]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("lkp_i")],
                0n,
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lkp_i")], 0n], -2n]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lp_i")], 0n, 0n],
              [sym("ret"), sym("res")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fwd_range",
      [[sym("s"), sym("i64")], [sym("e"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [
            sym("nsz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("ne"), sym("ns")]],
              [sym("-"), sym("ne"), sym("ns")],
              0n
            ]
          ],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
          [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
          [
            sym("osz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
              [sym("-"), sym("oe"), sym("os")],
              0n
            ]
          ],
          [sym("cur"), sym("i64"), sym("s")]
        ],
        [
          sym("while"),
          [sym("u<"), sym("cur"), sym("e")],
          [
            sym("let*"),
            [
              [sym("v"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
              [sym("tg"), sym("i64"), [sym("and"), sym("v"), 7n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("tg"), 0n], [sym("!="), sym("v"), 7n]],
              [
                sym("let"),
                [[sym("obj"), sym("i64"), [sym("-"), sym("v"), sym("tg")]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                    [sym("u<"), [sym("-"), sym("obj"), sym("os")], sym("osz")]
                  ],
                  [
                    sym("let"),
                    [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("cur")],
                        0n,
                        [sym("or"), [sym("-"), sym("hdr"), 1n], sym("tg")]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 8n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fwd_all_roots",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("cur_fp"), sym("i64"), [sym("fp-get")]]
        ],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("cur_fp"), 0n], [sym("=="), [sym("and"), sym("cur_fp"), 7n], 0n]],
          [
            sym("let"),
            [
              [
                sym("nslots"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur_fp"), 8n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("nslots"), 0n], [sym("<"), sym("nslots"), 65536n]],
              [
                sym("call-void"),
                "rt_w1s_fwd_range",
                [sym("-"), sym("cur_fp"), [sym("*"), [sym("+"), sym("nslots"), 1n], 8n]],
                [sym("-"), sym("cur_fp"), 8n]
              ]
            ]
          ],
          [sym("set!"), sym("cur_fp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_fp")], 0n]]
        ],
        [
          sym("let"),
          [[sym("seg"), sym("i64"), [sym("tc-load"), sym("ffi-saved-fp")]]],
          [
            sym("while"),
            [sym("and"), [sym("!="), sym("seg"), 0n], [sym("=="), [sym("and"), sym("seg"), 7n], 0n]],
            [
              sym("let"),
              [[sym("sfp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 8n]]],
              [
                sym("while"),
                [sym("and"), [sym("!="), sym("sfp"), 0n], [sym("=="), [sym("and"), sym("sfp"), 7n], 0n]],
                [
                  sym("let"),
                  [
                    [
                      sym("nslots"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sfp"), 8n]], 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("nslots"), 0n], [sym("<"), sym("nslots"), 65536n]],
                    [
                      sym("call-void"),
                      "rt_w1s_fwd_range",
                      [sym("-"), sym("sfp"), [sym("*"), [sym("+"), sym("nslots"), 1n], 8n]],
                      [sym("-"), sym("sfp"), 8n]
                    ]
                  ]
                ],
                [sym("set!"), sym("sfp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sfp")], 0n]]
              ]
            ],
            [sym("set!"), sym("seg"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 0n]]
          ]
        ],
        [sym("call-void"), "rt_w1s_fwd_range", [sym("+"), sym("tc"), 232n], [sym("+"), sym("tc"), 264n]],
        [sym("call-void"), "rt_w1s_fwd_range", [sym("+"), sym("tc"), 65480n], [sym("+"), sym("tc"), 65488n]],
        [sym("call-void"), "rt_w1s_fwd_range", [sym("+"), sym("tc"), 69744n], [sym("+"), sym("tc"), 69800n]],
        [
          sym("let"),
          [
            [
              sym("jrs"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n]
            ],
            [
              sym("jre"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n]
            ],
            [
              sym("jrs2"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n]
            ],
            [
              sym("jre2"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("jrs"), 0n], [sym("u<"), sym("jrs"), sym("jre")]],
            [sym("call-void"), "rt_w1s_fwd_range", sym("jrs"), sym("jre")]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("jrs2"), 0n], [sym("u<"), sym("jrs2"), sym("jre2")]],
            [sym("call-void"), "rt_w1s_fwd_range", sym("jrs2"), sym("jre2")]
          ],
          [
            sym("let"),
            [
              [
                sym("jnode"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
              ]
            ],
            [
              sym("while"),
              [sym("!="), sym("jnode"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("cs"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jnode"), 33554408n]], 0n]
                  ],
                  [
                    sym("ce"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jnode"), 33554416n]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("u<"), sym("cs"), sym("ce")],
                    [sym("!="), sym("cs"), sym("jrs")],
                    [sym("!="), sym("cs"), sym("jrs2")]
                  ],
                  [sym("call-void"), "rt_w1s_fwd_range", sym("cs"), sym("ce")]
                ]
              ],
              [
                sym("set!"),
                sym("jnode"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jnode"), 33554424n]], 0n]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("eargc"), sym("i64"), [sym("tc-load"), sym("extra-argc")]]],
          [
            sym("if"),
            [sym(">"), sym("eargc"), 0n],
            [
              sym("call-void"),
              "rt_w1s_fwd_range",
              [sym("+"), sym("tc"), 512n],
              [sym("+"), sym("tc"), [sym("+"), 512n, [sym("*"), sym("eargc"), 8n]]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("non-main")], 0n],
          [
            sym("let"),
            [
              [sym("sr_s"), sym("i64"), [sym("sym-addr"), "rt_static_roots_start"]],
              [sym("sr_e"), sym("i64"), [sym("sym-addr"), "rt_static_roots_end"]],
              [sym("mg_s"), sym("i64"), [sym("sym-addr"), "xa_mut_globals_start"]],
              [sym("mg_e"), sym("i64"), [sym("sym-addr"), "xa_mut_globals_end"]]
            ],
            [
              sym("if"),
              [sym("u<"), sym("sr_s"), sym("sr_e")],
              [sym("call-void"), "rt_w1s_fwd_range", sym("sr_s"), sym("sr_e")]
            ],
            [
              sym("if"),
              [sym("u<"), sym("mg_s"), sym("mg_e")],
              [sym("call-void"), "rt_w1s_fwd_range", sym("mg_s"), sym("mg_e")]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("hmask"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("hmask"), 0n],
            [
              sym("let"),
              [[sym("hi"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("hi"), 62n],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), [sym("shr"), sym("hmask"), sym("hi")], 1n], 0n],
                  [
                    sym("let"),
                    [[sym("hslot"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("hi"), 4n]]]],
                    [sym("call-void"), "rt_w1s_fwd_range", sym("hslot"), [sym("+"), sym("hslot"), 8n]]
                  ]
                ],
                [sym("set!"), sym("hi"), [sym("+"), sym("hi"), 1n]]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("rcnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
            [sym("rbuf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
            [sym("ri"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("rbuf"), 0n], [sym(">"), sym("rcnt"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("ri"), sym("rcnt")],
              [
                sym("let"),
                [
                  [
                    sym("slot_addr"),
                    sym("i64"),
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rbuf")], sym("ri"), 8n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("slot_addr"), 1n], 0n],
                  [sym("call-void"), "rt_w1s_fwd_obj", [sym("-"), sym("slot_addr"), 1n]],
                  [sym("call-void"), "rt_w1s_fwd_range", sym("slot_addr"), [sym("+"), sym("slot_addr"), 8n]]
                ]
              ],
              [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 14 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart14(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_fwd_obj",
      [[sym("p"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]],
          [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
          [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]
        ],
        [sym("if"), [sym("!="), [sym("and"), sym("hdr"), 1n], 0n], [sym("ret")]],
        [
          sym("if"),
          [sym("=="), sym("sub"), 8n],
          [sym("call-void"), "rt_w1s_fwd_range", [sym("+"), sym("p"), 8n], [sym("+"), sym("p"), 24n]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("shr"), 38306088n, [sym("shr"), sym("sub"), 3n]], 1n], 0n],
            [sym("call-void"), "rt_w1s_fwd_range", [sym("+"), sym("p"), 8n], [sym("+"), sym("p"), 16n]],
            [
              sym("if"),
              [sym("=="), sym("sub"), 32n],
              [sym("call-void"), "rt_w1s_fwd_range", [sym("+"), sym("p"), 32n], [sym("+"), sym("p"), sym("totb")]],
              [
                sym("if"),
                [sym("=="), sym("sub"), 104n],
                [
                  sym("call-void"),
                  "rt_w1s_fwd_range",
                  [sym("+"), sym("p"), 16n],
                  [
                    sym("+"),
                    sym("p"),
                    [sym("+"), 16n, [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n], 3n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 168n],
                  [sym("call-void"), "rt_w1s_fwd_range", [sym("+"), sym("p"), 16n], [sym("+"), sym("p"), 24n]],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 232n],
                    [sym("call-void"), "rt_w1s_fwd_range", [sym("+"), sym("p"), 16n], [sym("+"), sym("p"), sym("totb")]]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_promote_init_prefix",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
          [
            sym("rb"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n]
          ],
          [
            sym("re"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_end"]], 0n]
          ],
          [sym("cur"), sym("i64"), [sym("hp-get")]],
          [
            sym("nb"),
            sym("i64"),
            [
              sym("+"),
              sym("ns"),
              [
                sym("if"),
                [sym("u<"), sym("cur"), sym("ns")],
                0n,
                [
                  sym("if"),
                  [sym("=="), [sym("arch-id")], 1n],
                  [sym("and"), [sym("+"), [sym("-"), sym("cur"), sym("ns")], 16383n], -16384n],
                  [sym("and"), [sym("+"), [sym("-"), sym("cur"), sym("ns")], 4095n], -4096n]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("rb"), 0n],
            [sym("!="), sym("ns"), sym("rb")],
            [sym("<"), sym("nsz"), 65536n],
            [sym("!="), [sym("tc-load"), sym("nursery-end")], [sym("+"), sym("ns"), sym("nsz")]],
            [sym("!="), [sym("hl-get")], [sym("+"), sym("ns"), sym("nsz")]],
            [sym("u<"), sym("cur"), sym("ns")],
            [sym("u>"), [sym("+"), sym("nb"), sym("nsz")], sym("re")],
            [sym("u<"), [sym("+"), sym("nb"), sym("nsz")], sym("nb")]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("tc-load"), sym("old-start")], 0n],
            [sym("!="), [sym("tc-load"), sym("remset-count")], 0n],
            [sym("!="), [sym("tc-load"), sym("gc-minor-cnt")], 0n],
            [sym("!="), [sym("tc-load"), sym("gc-major-cnt")], 0n],
            [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("!="), [sym("tc-load"), sym("non-main")], 0n],
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
              0n
            ]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("tc-store"),
          sym("gc-bytes-alloc"),
          [sym("+"), [sym("tc-load"), sym("gc-bytes-alloc")], [sym("-"), sym("cur"), sym("ns")]]
        ],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]],
          0n,
          sym("nb")
        ],
        [sym("tc-store"), sym("nursery-start"), sym("nb")],
        [
          sym("tc-store"),
          sym("nursery-end"),
          [sym("call"), "rt_w2s_nursery_soft_init", sym("ns"), sym("nb"), sym("nsz")]
        ],
        [sym("hp-set"), sym("nb")],
        [sym("hl-set"), [sym("tc-load"), sym("nursery-end")]],
        [sym("call-void"), "rt_w2p_sym_young_clear"],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_freeze_soft_init",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n],
          0n
        ],
        [sym("ret")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_w1s_promote_init_prefix"], 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n, 1n]
      ],
      [sym("ret")]
    ]
  ];
}

/** Part 15 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart15(): unknown {
  return [
    [
      sym("routine"),
      "rt_freeze_const_globals",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n],
          0n
        ],
        [sym("ret")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_w1s_promote_init_prefix"], 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n, 1n],
          [sym("call-void"), "rt_w1s_prefault_nursery"],
          [sym("ret")]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [
            sym("nsz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("ne"), sym("ns")]],
              [sym("-"), sym("ne"), sym("ns")],
              0n
            ]
          ],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
          [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
          [
            sym("osz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
              [sym("-"), sym("oe"), sym("os")],
              0n
            ]
          ],
          [sym("cur"), sym("i64"), [sym("sym-addr"), "xa_const_globals_start"]],
          [sym("end"), sym("i64"), [sym("sym-addr"), "xa_const_globals_end"]],
          [sym("sr_cur"), sym("i64"), [sym("sym-addr"), "rt_static_roots_start"]],
          [sym("sr_end"), sym("i64"), [sym("sym-addr"), "rt_static_roots_end"]],
          [sym("tv_addr"), sym("i64"), [sym("sym-addr"), "rt_val_t"]],
          [sym("tv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tv_addr")], 0n]],
          [sym("has_tv"), sym("b1"), [sym("and"), [sym("!="), sym("tv"), 0n], [sym("!="), sym("tv"), 7n]]],
          [
            sym("bkts0"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("cur"), sym("end")],
            [sym("u<"), sym("sr_cur"), sym("sr_end")],
            sym("has_tv"),
            [sym("!="), sym("bkts0"), 0n]
          ],
          [
            sym("let"),
            [
              [sym("lp_i"), sym("i64"), [sym("sym-addr"), "rt_perm_lock"]],
              [sym("lkp_i"), sym("i64"), [sym("+"), sym("tc"), 432n]]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let-mv"),
                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("lp_i")], 0n, 0n, 1n],
                [sym("if"), sym("ok"), [sym("break")]]
              ],
              [sym("spin-hint")]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("lkp_i")],
              0n,
              [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lkp_i")], 0n], 1n]
            ],
            [
              sym("while"),
              [sym("u<"), sym("cur"), sym("end")],
              [
                sym("let*"),
                [
                  [sym("v"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                  [sym("tg"), sym("i64"), [sym("and"), sym("v"), 7n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("tg"), 0n], [sym("!="), sym("v"), 7n]],
                  [
                    sym("let"),
                    [
                      [
                        sym("fv"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_w1s_freeze_val_nolock",
                          sym("v"),
                          0n,
                          sym("ns"),
                          sym("nsz"),
                          sym("os"),
                          sym("osz")
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("fv"), sym("v")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("fv")]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 8n]]
            ],
            [
              sym("while"),
              [sym("u<"), sym("sr_cur"), sym("sr_end")],
              [
                sym("let*"),
                [
                  [sym("sv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sr_cur")], 0n]],
                  [sym("stg"), sym("i64"), [sym("and"), sym("sv"), 7n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("stg"), 0n], [sym("!="), sym("sv"), 7n]],
                  [
                    sym("let"),
                    [
                      [
                        sym("fsv"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_w1s_freeze_val_nolock",
                          sym("sv"),
                          0n,
                          sym("ns"),
                          sym("nsz"),
                          sym("os"),
                          sym("osz")
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("fsv"), sym("sv")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sr_cur")], 0n, sym("fsv")]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("sr_cur"), [sym("+"), sym("sr_cur"), 8n]]
            ],
            [
              sym("if"),
              sym("has_tv"),
              [
                sym("let"),
                [
                  [
                    sym("ftv"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_w1s_freeze_val_nolock",
                      sym("tv"),
                      0n,
                      sym("ns"),
                      sym("nsz"),
                      sym("os"),
                      sym("osz")
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("ftv"), sym("tv")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tv_addr")], 0n, sym("ftv")]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("bkts0"), 0n],
              [
                sym("let"),
                [
                  [sym("bend0"), sym("i64"), [sym("+"), sym("bkts0"), 131072n]],
                  [sym("bp0"), sym("i64"), sym("bkts0")]
                ],
                [
                  sym("while"),
                  [sym("u<"), sym("bp0"), sym("bend0")],
                  [
                    sym("let"),
                    [[sym("sc0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp0")], 0n]]],
                    [
                      sym("if"),
                      [sym("!="), sym("sc0"), 0n],
                      [
                        sym("let"),
                        [[sym("pa0"), sym("i64"), sym("bp0")]],
                        [
                          sym("while"),
                          [sym("!="), sym("sc0"), 0n],
                          [
                            sym("let"),
                            [
                              [
                                sym("snxt0"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc0"), 24n]], 0n]
                              ]
                            ],
                            [
                              sym("if"),
                              [
                                sym("or"),
                                [sym("u<"), [sym("-"), sym("sc0"), sym("ns")], sym("nsz")],
                                [sym("u<"), [sym("-"), sym("sc0"), sym("os")], sym("osz")]
                              ],
                              [
                                sym("let*"),
                                [
                                  [
                                    sym("fv0"),
                                    sym("i64"),
                                    [
                                      sym("call"),
                                      "rt_w1s_freeze_val_nolock",
                                      [sym("or"), sym("sc0"), 5n],
                                      0n,
                                      sym("ns"),
                                      sym("nsz"),
                                      sym("os"),
                                      sym("osz")
                                    ]
                                  ],
                                  [sym("mv0"), sym("i64"), [sym("and"), sym("fv0"), -8n]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa0")], 0n, sym("mv0")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("mv0"), 24n]], 0n, sym("snxt0")],
                                [sym("set!"), sym("pa0"), [sym("+"), sym("mv0"), 24n]]
                              ],
                              [sym("set!"), sym("pa0"), [sym("+"), sym("sc0"), 24n]]
                            ],
                            [sym("set!"), sym("sc0"), sym("snxt0")]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("bp0"), [sym("+"), sym("bp0"), 8n]]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("lkp_i")],
              0n,
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lkp_i")], 0n], -2n]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lp_i")], 0n, 0n]
          ]
        ],
        [sym("call-void"), "rt_w1s_fwd_all_roots"],
        [
          sym("let"),
          [
            [sym("has_heap_sym"), sym("i64"), 0n],
            [sym("prev_addr"), sym("i64"), [sym("+"), sym("tc"), 104n]],
            [sym("sym_cur"), sym("i64"), [sym("tc-load"), sym("weak-sym-head")]]
          ],
          [
            sym("while"),
            [sym("!="), sym("sym_cur"), 0n],
            [
              sym("let"),
              [
                [
                  sym("nxt"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sym_cur"), 24n]], 0n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u<"), [sym("-"), sym("sym_cur"), sym("ns")], sym("nsz")],
                  [sym("u<"), [sym("-"), sym("sym_cur"), sym("os")], sym("osz")]
                ],
                [
                  sym("let"),
                  [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sym_cur")], 0n]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
                    [
                      sym("let"),
                      [[sym("moved"), sym("i64"), [sym("-"), sym("hdr"), 1n]]],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev_addr")], 0n, sym("moved")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("moved"), 24n]], 0n, sym("nxt")],
                      [sym("set!"), sym("prev_addr"), [sym("+"), sym("moved"), 24n]]
                    ],
                    [
                      sym("progn"),
                      [sym("set!"), sym("has_heap_sym"), 1n],
                      [sym("set!"), sym("prev_addr"), [sym("+"), sym("sym_cur"), 24n]]
                    ]
                  ]
                ],
                [sym("set!"), sym("prev_addr"), [sym("+"), sym("sym_cur"), 24n]]
              ],
              [sym("set!"), sym("sym_cur"), sym("nxt")]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
              0n
            ],
            [
              sym("let*"),
              [
                [
                  sym("bkts"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
                ],
                [sym("bend"), sym("i64"), [sym("+"), sym("bkts"), 131072n]],
                [sym("bp"), sym("i64"), sym("bkts")]
              ],
              [
                sym("while"),
                [sym("u<"), sym("bp"), sym("bend")],
                [
                  sym("let"),
                  [[sym("sc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n]]],
                  [
                    sym("if"),
                    [sym("!="), sym("sc"), 0n],
                    [
                      sym("let"),
                      [[sym("pa"), sym("i64"), sym("bp")]],
                      [
                        sym("while"),
                        [sym("!="), sym("sc"), 0n],
                        [
                          sym("let"),
                          [
                            [
                              sym("snxt"),
                              sym("i64"),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 24n]], 0n]
                            ]
                          ],
                          [
                            sym("if"),
                            [
                              sym("or"),
                              [sym("u<"), [sym("-"), sym("sc"), sym("ns")], sym("nsz")],
                              [sym("u<"), [sym("-"), sym("sc"), sym("os")], sym("osz")]
                            ],
                            [
                              sym("let"),
                              [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 0n]]],
                              [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
                                [
                                  sym("let"),
                                  [[sym("moved"), sym("i64"), [sym("-"), sym("hdr"), 1n]]],
                                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0n, sym("moved")],
                                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("moved"), 24n]], 0n, sym("snxt")],
                                  [sym("set!"), sym("pa"), [sym("+"), sym("moved"), 24n]]
                                ],
                                [
                                  sym("progn"),
                                  [sym("set!"), sym("has_heap_sym"), 1n],
                                  [sym("set!"), sym("pa"), [sym("+"), sym("sc"), 24n]]
                                ]
                              ]
                            ],
                            [sym("set!"), sym("pa"), [sym("+"), sym("sc"), 24n]]
                          ],
                          [sym("set!"), sym("sc"), sym("snxt")]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("bp"), [sym("+"), sym("bp"), 8n]]
              ],
              [sym("if"), [sym("=="), sym("has_heap_sym"), 0n], [sym("call-void"), "rt_w2p_sym_young_clear"]]
            ]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n, 1n]
      ]
    ]
  ];
}

/** Part 16 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines. */
// local
function xaAirRtW1sGcArenaRoutinesBPart16(): unknown {
  return [
    [
      sym("routine"),
      "rt_sigaction_ign_pipe",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sa"), sym("ptr"), [sym("alloca"), 32n]]],
        [sym("memset"), sym("sa"), 0n, 32n],
        [sym("store"), sym("i64"), sym("sa"), 0n, 1n],
        [sym("sys-void"), sym("rt_sigaction"), 13n, [sym("ptr->i64"), sym("sa")], 0n, 8n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_sig_dfl_child",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("sa"), sym("ptr"), [sym("alloca"), 32n]]],
            [sym("memset"), sym("sa"), 0n, 32n],
            [sym("sys-void"), sym("rt_sigaction"), 13n, [sym("ptr->i64"), sym("sa")], 0n, 8n],
            [sym("sys-void"), sym("rt_sigaction"), 25n, [sym("ptr->i64"), sym("sa")], 0n, 8n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_init_main_stk",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("lim"), sym("i64"), [sym("call"), "rt_pal_stack_limit"]]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_main_stk_limit"]],
              0n,
              sym("lim")
            ],
            [sym("tc-store"), sym("stack-limit"), sym("lim")],
            [sym("ret")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("rlim"), sym("ptr"), [sym("alloca"), 16n]],
              [sym("rc"), sym("i64"), [sym("sys"), sym("getrlimit"), 3n, [sym("ptr->i64"), sym("rlim")]]]
            ],
            [sym("if"), [sym("!="), sym("rc"), 0n], [sym("ret")]],
            [
              sym("let*"),
              [
                [sym("slim0"), sym("i64"), [sym("load"), sym("i64"), sym("rlim"), 0n]],
                [
                  sym("slim"),
                  sym("i64"),
                  [sym("if"), [sym("u>"), sym("slim0"), 1073741824n], 1073741824n, sym("slim0")]
                ],
                [
                  sym("envp"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
                ]
              ],
              [
                sym("while"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("envp")], 0n], 0n],
                [sym("set!"), sym("envp"), [sym("+"), sym("envp"), 8n]]
              ],
              [sym("set!"), sym("envp"), [sym("+"), sym("envp"), 8n]],
              [
                sym("let"),
                [[sym("execfn"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [
                    sym("let"),
                    [
                      [sym("atype"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("envp")], 0n]],
                      [sym("aval"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("envp")], 8n]]
                    ],
                    [sym("set!"), sym("envp"), [sym("+"), sym("envp"), 16n]],
                    [
                      sym("if"),
                      [sym("=="), sym("atype"), 31n],
                      [sym("progn"), [sym("set!"), sym("execfn"), sym("aval")], [sym("break")]]
                    ],
                    [sym("if"), [sym("=="), sym("atype"), 0n], [sym("break")]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("top"), sym("i64"), 0n]],
                  [
                    sym("if"),
                    [sym("!="), sym("execfn"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("let"),
                        [[sym("p"), sym("i64"), sym("execfn")]],
                        [
                          sym("while"),
                          [
                            sym("!="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]],
                            0n
                          ],
                          [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]
                        ],
                        [sym("set!"), sym("top"), [sym("+"), sym("p"), 1n]]
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("top"),
                      [
                        sym("+"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0n],
                        [sym("+"), [sym("shr"), sym("slim"), 2n], 16384n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("top"), [sym("and"), [sym("+"), sym("top"), 4103n], -4096n]],
                  [
                    sym("let*"),
                    [
                      [sym("bot"), sym("i64"), [sym("-"), sym("top"), sym("slim")]],
                      [
                        sym("rsv"),
                        sym("i64"),
                        [sym("if"), [sym("u<"), sym("slim"), 1048576n], [sym("shr"), sym("slim"), 2n], 262144n]
                      ],
                      [sym("lim"), sym("i64"), [sym("+"), sym("bot"), sym("rsv")]],
                      [
                        sym("argv0"),
                        sym("i64"),
                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0n], 8n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("u<"), sym("lim"), sym("argv0")],
                      [
                        sym("progn"),
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("sym-addr"), "rt_main_stk_limit"]],
                          0n,
                          sym("lim")
                        ],
                        [sym("tc-store"), sym("stack-limit"), sym("lim")]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_cli_args",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("ret"),
        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_user_cli_list"]], 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_argv",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("let*"),
        [
          [
            sym("argc"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argc"]], 0n]
          ],
          [
            sym("argv_base"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0n]
          ],
          [sym("i"), sym("i64"), [sym("-"), sym("argc"), 1n]],
          [sym("acc"), sym("val"), [null]]
        ],
        [
          sym("while"),
          [sym(">="), sym("i"), 0n],
          [
            sym("let*"),
            [
              [
                sym("cstr"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("argv_base")], sym("i"), 8n, 0n]
              ],
              [sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("cstr")]]
            ],
            [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("s"), sym("acc")]],
            [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_time_ns",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("tot"), sym("i64"), [sym("call"), "rt_pal_clock_ns"]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">="), sym("tot"), 0n],
                [sym("=="), [sym("sar"), [sym("shl"), sym("tot"), 3n], 3n], sym("tot")]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("tot"), 3n]]]
            ],
            [sym("ret"), [sym("call-rt"), "rt_u64_to_val", sym("tot")]]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
              [sym("rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 1n, [sym("ptr->i64"), sym("ts")]]],
              [sym("sec"), sym("i64"), [sym("load"), sym("i64"), sym("ts"), 0n]],
              [sym("nsec"), sym("i64"), [sym("load"), sym("i64"), sym("ts"), 8n]],
              [sym("tot"), sym("i64"), [sym("+"), [sym("*"), sym("sec"), 1000000000n], sym("nsec")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">="), sym("tot"), 0n],
                [sym("=="), [sym("sar"), [sym("shl"), sym("tot"), 3n], 3n], sym("tot")]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("tot"), 3n]]]
            ],
            [sym("ret"), [sym("call-rt"), "rt_u64_to_val", sym("tot")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_wall_seconds",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("let"),
        [[sym("ts"), sym("ptr"), [sym("alloca"), 16n]]],
        [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
        [sym("store"), sym("i64"), sym("ts"), 8n, 0n],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 0n, [sym("ptr->i64"), sym("ts")]]]],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("fix-word"), -8n]]],
          [
            sym("let"),
            [[sym("sec"), sym("i64"), [sym("load"), sym("i64"), sym("ts"), 0n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">="), sym("sec"), 0n],
                [sym("=="), [sym("sar"), [sym("shl"), sym("sec"), 3n], 3n], sym("sec")]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("sec"), 3n]]]
            ],
            [sym("ret"), [sym("fix-word"), -8n]]
          ]
        ]
      ]
    ]
  ];
}

/** Part 17 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: bounded old-gen VA ring cap helpers. */
// local
function xaAirRtW1sGcArenaRoutinesBPart17(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_env_old_va_cap",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("envp"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
          ],
          [sym("idx"), sym("i64"), 0n]
        ],
        [sym("if"), [sym("=="), sym("envp"), 0n], [sym("ret"), -1n]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [
                sym("ent"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("envp")], sym("idx"), 8n, 0n]
              ]
            ],
            [sym("if"), [sym("=="), sym("ent"), 0n], [sym("ret"), -1n]],
            [
              sym("let"),
              [[sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("ent")]]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 0n]], 65n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 1n]], 76n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 2n]], 73n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 3n]], 69n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 4n]], 78n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 5n]], 95n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 6n]], 79n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 7n]], 76n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 8n]], 68n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 9n]], 95n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 10n]], 86n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 11n]], 65n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 12n]], 95n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 13n]], 67n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 14n]], 65n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 15n]], 80n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 16n]], 61n]
                ],
                [
                  sym("let"),
                  [[sym("k"), sym("i64"), 17n], [sym("v"), sym("i64"), 0n], [sym("ndig"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [sym("=="), 1n, 1n],
                    [
                      sym("let"),
                      [[sym("ch"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), sym("k")]]]],
                      [sym("if"), [sym("=="), sym("ch"), 0n], [sym("break")]],
                      [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("ch"), 48n], [sym(">"), sym("ch"), 57n]],
                        [sym("progn"), [sym("set!"), sym("ndig"), 0n], [sym("break")]]
                      ],
                      [sym("set!"), sym("ndig"), [sym("+"), sym("ndig"), 1n]],
                      [
                        sym("if"),
                        [sym("u<"), sym("v"), 1073741824n],
                        [
                          sym("let"),
                          [
                            [
                              sym("nv"),
                              sym("i64"),
                              [
                                sym("+"),
                                [sym("+"), [sym("shl"), sym("v"), 3n], [sym("shl"), sym("v"), 1n]],
                                [sym("-"), sym("ch"), 48n]
                              ]
                            ]
                          ],
                          [sym("set!"), sym("v"), [sym("if"), [sym("u>"), sym("nv"), 1073741824n], 1073741824n, sym("nv")]]
                        ]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("ndig"), 0n],
                    [
                      sym("if"),
                      [sym("=="), sym("v"), 0n],
                      [sym("ret"), 0n],
                      [
                        sym("let*"),
                        [
                          [sym("v0"), sym("i64"), [sym("if"), [sym("u<"), sym("v"), 65536n], 65536n, sym("v")]],
                          [
                            sym("v1"),
                            sym("i64"),
                            [
                              sym("if"),
                              [sym("=="), [sym("arch-id")], 1n],
                              [sym("and"), [sym("+"), sym("v0"), 16383n], -16384n],
                              [sym("and"), [sym("+"), sym("v0"), 4095n], -4096n]
                            ]
                          ]
                        ],
                        [sym("ret"), [sym("if"), [sym("u>"), sym("v1"), 1073741824n], 1073741824n, sym("v1")]]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
          ]
        ],
        [sym("ret"), -1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_ring_cap",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym(">"), [sym("call"), "rt_w1s_max_heap_cap"], 0n], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [sym("rl"), sym("ptr"), [sym("alloca"), 16n]],
          [
            sym("as_inf"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), [sym("sys"), sym("prlimit64"), 0n, 9n, 0n, [sym("ptr->i64"), sym("rl")]], 0n],
              [sym("if"), [sym("=="), [sym("load"), sym("i64"), sym("rl"), 0n], -1n], 1n, 0n],
              0n
            ]
          ],
          [
            sym("da_inf"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("as_inf"), 0n],
                [sym("=="), [sym("sys"), sym("prlimit64"), 0n, 2n, 0n, [sym("ptr->i64"), sym("rl")]], 0n]
              ],
              [sym("if"), [sym("=="), [sym("load"), sym("i64"), sym("rl"), 0n], -1n], 1n, 0n],
              0n
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("da_inf"), 0n], [sym("ret"), 0n]]
      ],
      [
        sym("let"),
        [[sym("ev"), sym("i64"), [sym("call"), "rt_w1s_env_old_va_cap"]]],
        [sym("if"), [sym(">="), sym("ev"), 0n], [sym("ret"), sym("ev")]]
      ],
      [
        sym("let"),
        [
          [
            sym("semi"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_semi_size"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("semi"), 0n], [sym("u>="), sym("semi"), 33554432n]],
          [sym("ret"), 1073741824n]
        ],
        [
          sym("let*"),
          [
            [sym("scaled"), sym("i64"), [sym("shl"), sym("semi"), 4n]],
            [sym("c0"), sym("i64"), [sym("if"), [sym("u<"), sym("scaled"), 4194304n], 4194304n, sym("scaled")]],
            [
              sym("c1"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), [sym("arch-id")], 1n],
                [sym("and"), [sym("+"), sym("c0"), 16383n], -16384n],
                [sym("and"), [sym("+"), sym("c0"), 4095n], -4096n]
              ]
            ]
          ],
          [sym("ret"), [sym("if"), [sym("u>"), sym("c1"), 1073741824n], 1073741824n, sym("c1")]]
        ]
      ]
    ]
  ];
}

/** Assembles the gc-arena-routines-b Alien-S v2 routine bundle by appending its 17 decomposed parts. */
export function xaAirRtW1sGcArenaRoutinesB(): unknown {
  return append(
    xaAirRtW1sGcArenaRoutinesBPart01(),
    xaAirRtW1sGcArenaRoutinesBPart02(),
    xaAirRtW1sGcArenaRoutinesBPart03(),
    xaAirRtW1sGcArenaRoutinesBPart04(),
    xaAirRtW1sGcArenaRoutinesBPart05(),
    xaAirRtW1sGcArenaRoutinesBPart06(),
    xaAirRtW1sGcArenaRoutinesBPart07(),
    xaAirRtW1sGcArenaRoutinesBPart08(),
    xaAirRtW1sGcArenaRoutinesBPart09(),
    xaAirRtW1sGcArenaRoutinesBPart10(),
    xaAirRtW1sGcArenaRoutinesBPart11(),
    xaAirRtW1sGcArenaRoutinesBPart12(),
    xaAirRtW1sGcArenaRoutinesBPart13(),
    xaAirRtW1sGcArenaRoutinesBPart14(),
    xaAirRtW1sGcArenaRoutinesBPart15(),
    xaAirRtW1sGcArenaRoutinesBPart16(),
    xaAirRtW1sGcArenaRoutinesBPart17()
  );
}

/** Part 1 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 5 routines. */
// local
function xaAirRtW1sLispIoRoutinesPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_str_join_rev",
      [[sym("rchunks"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("rchunks")], 7n],
        [sym("ret"), [sym("data"), "rt_d_empty"]]
      ],
      [
        sym("let"),
        [
          [sym("tot"), sym("i64"), 0n],
          [sym("cnt"), sym("i64"), 0n],
          [sym("cur"), sym("val"), sym("rchunks")]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("let"),
            [
              [
                sym("s"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
              ]
            ],
            [
              sym("set!"),
              sym("tot"),
              [
                sym("+"),
                sym("tot"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 2n]], 8n]
              ]
            ],
            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
            [
              sym("set!"),
              sym("cur"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("cnt"), 1n],
          [
            sym("ret"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rchunks")], 1n]], 8n]
          ]
        ],
        [sym("if"), [sym("<="), sym("tot"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("let"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot")]],
            [sym("wp"), sym("i64"), sym("tot")],
            [sym("c2"), sym("val"), sym("rchunks")]
          ],
          [
            sym("while"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("c2")], 7n], 1n],
            [
              sym("let*"),
              [
                [
                  sym("s"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 8n]
                ],
                [sym("so"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
                [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]]
              ],
              [sym("set!"), sym("wp"), [sym("-"), sym("wp"), sym("slen")]],
              [
                sym("if"),
                [sym(">"), sym("slen"), 0n],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n, sym("wp")]],
                  [sym("i64->ptr"), [sym("+"), sym("so"), 16n]],
                  sym("slen")
                ]
              ],
              [
                sym("set!"),
                sym("c2"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 16n]
              ]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_pl_unesc",
      [[sym("src"), sym("val")], [sym("beg"), sym("i64")], [sym("end_i"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("raw_len"), sym("i64"), [sym("-"), sym("end_i"), sym("beg")]],
          [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("raw_len")]],
          [sym("si"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("src")], 2n], 16n]],
          [sym("di"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
          [sym("i"), sym("i64"), sym("beg")],
          [sym("wp"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("end_i")],
          [
            sym("let"),
            [
              [
                sym("c"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("si")], sym("i")]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("c"), 92n], [sym("<"), sym("i"), sym("end_i")]],
              [
                sym("let"),
                [
                  [
                    sym("ec"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("si")], sym("i")]]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                [
                  sym("if"),
                  [sym("=="), sym("ec"), 110n],
                  [sym("set!"), sym("c"), 10n],
                  [
                    sym("if"),
                    [sym("=="), sym("ec"), 116n],
                    [sym("set!"), sym("c"), 9n],
                    [
                      sym("if"),
                      [sym("=="), sym("ec"), 114n],
                      [sym("set!"), sym("c"), 13n],
                      [sym("set!"), sym("c"), sym("ec")]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("di")],
              sym("wp"),
              [sym("trunc"), sym("i8"), sym("c")]
            ],
            [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1n]]
          ]
        ],
        [
          sym("let"),
          [[sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("oo")], 8n, sym("wp")],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
            sym("wp"),
            [sym("trunc"), sym("i8"), 0n]
          ]
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_pl_is_fl",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("n"), 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [
          [sym("i"), sym("i64"), 0n],
          [
            sym("c0"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], 0n]]
          ],
          [sym("has_dot_exp"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("c0"), 45n], [sym("=="), sym("c0"), 43n]],
          [sym("set!"), sym("i"), 1n]
        ],
        [
          sym("let"),
          [[sym("d0"), sym("i64"), sym("i")]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let"),
              [
                [
                  sym("d"),
                  sym("i64"),
                  [
                    sym("-"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]],
                    48n
                  ]
                ]
              ],
              [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("if"), [sym("=="), sym("i"), sym("d0")], [sym("ret"), 0n]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("<"), sym("i"), sym("n")],
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]],
                46n
              ]
            ],
            [
              sym("progn"),
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
              [
                sym("let"),
                [[sym("d1"), sym("i64"), sym("i")]],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("n")],
                  [
                    sym("let"),
                    [
                      [
                        sym("d"),
                        sym("i64"),
                        [
                          sym("-"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]],
                          48n
                        ]
                      ]
                    ],
                    [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ],
                [sym("if"), [sym("=="), sym("i"), sym("d1")], [sym("ret"), 0n]],
                [sym("set!"), sym("has_dot_exp"), 1n]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("<"), sym("i"), sym("n")],
              [
                sym("=="),
                [
                  sym("or"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]],
                  32n
                ],
                101n
              ]
            ],
            [
              sym("progn"),
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
              [sym("if"), [sym(">="), sym("i"), sym("n")], [sym("ret"), 0n]],
              [
                sym("let"),
                [
                  [
                    sym("ec"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("ec"), 45n], [sym("=="), sym("ec"), 43n]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ],
              [
                sym("let"),
                [[sym("d2"), sym("i64"), sym("i")]],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("n")],
                  [
                    sym("let"),
                    [
                      [
                        sym("d"),
                        sym("i64"),
                        [
                          sym("-"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]],
                          48n
                        ]
                      ]
                    ],
                    [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ],
                [sym("if"), [sym("=="), sym("i"), sym("d2")], [sym("ret"), 0n]],
                [sym("set!"), sym("has_dot_exp"), 1n]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("i"), sym("n")], [sym("!="), sym("has_dot_exp"), 0n]],
            [sym("ret"), 1n],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_pl_cache_syms",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [
        sym("let*"),
        [
          [sym("s0"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_quote"]]],
          [sym("s1"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_qq"]]],
          [sym("s2"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_unq"]]],
          [sym("s3"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_unqs"]]],
          [sym("s4"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_dot"]]],
          [sym("s5"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_veclit"]]]
        ],
        [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69752n]], 0n, sym("s0")],
        [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69760n]], 0n, sym("s1")],
        [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69768n]], 0n, sym("s2")],
        [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69776n]], 0n, sym("s3")],
        [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69784n]], 0n, sym("s4")],
        [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69792n]], 0n, sym("s5")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_pl_err",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let"),
        [[sym("av"), sym("ptr"), [sym("alloca"), 8n]]],
        [sym("store"), sym("val"), sym("av"), 0n, sym("msg")],
        [sym("call-void"), "rt_b_error", 1n, sym("av")],
        [sym("ret")]
      ]
    ]
  ];
}

/** Part 2 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sLispIoRoutinesPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_pl_err_suffix",
      [
        [sym("src"), sym("val")],
        [sym("idx_in"), sym("i64")],
        [sym("slen"), sym("i64")],
        [sym("msg"), sym("val")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let"),
        [
          [sym("idx"), sym("i64"), sym("idx_in")],
          [sym("delim_p"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1s_pl_delim"]]],
          [sym("is_sb"), sym("b1"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("idx"), sym("slen")],
          [sym("if"), sym("is_sb"), [sym("call-void"), "rt_w1s_sb_tick"]],
          [
            sym("let*"),
            [
              [sym("base_p"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("src")], 2n], 16n]],
              [
                sym("c"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("idx")]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("c"), 59n],
              [
                sym("let"),
                [
                  [
                    sym("nl"),
                    sym("i64"),
                    [
                      sym("sar"),
                      [
                        sym("val->i64"),
                        [
                          sym("call"),
                          "rt_w1d_find_byte_short",
                          [sym("i64->ptr"), sym("base_p")],
                          [sym("+"), sym("idx"), 1n],
                          sym("slen"),
                          10n
                        ]
                      ],
                      3n
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("idx"),
                  [sym("if"), [sym("<"), sym("nl"), 0n], sym("slen"), [sym("+"), sym("nl"), 1n]]
                ],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("c"), 34n], [sym("=="), sym("c"), 124n]],
              [
                sym("let"),
                [[sym("term"), sym("i64"), sym("c")], [sym("j"), sym("i64"), [sym("+"), sym("idx"), 1n]]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), sym("slen")],
                  [
                    sym("let"),
                    [
                      [
                        sym("ch"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("j")]]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("ch"), sym("term")], [sym("break")]],
                    [
                      sym("if"),
                      [sym("=="), sym("ch"), 92n],
                      [sym("set!"), sym("j"), [sym("+"), sym("j"), 2n]],
                      [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("j"), sym("slen")],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("=="), sym("term"), 34n],
                      [sym("call-void"), "rt_w1s_pl_err", [sym("data"), "rt_d_w1s_pl_ustr"]],
                      [sym("call-void"), "rt_w1s_pl_err", [sym("data"), "rt_d_w1s_pl_ubar"]]
                    ],
                    [sym("ret")]
                  ]
                ],
                [sym("set!"), sym("idx"), [sym("+"), sym("j"), 1n]],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("c"), 44n],
                [sym("<"), [sym("+"), sym("idx"), 1n], sym("slen")],
                [
                  sym("=="),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], [sym("+"), sym("idx"), 1n]]
                  ],
                  64n
                ]
              ],
              [sym("progn"), [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 2n]], [sym("continue")]]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("delim_p")], sym("c")]],
                0n
              ],
              [sym("progn"), [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]], [sym("continue")]]
            ],
            [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]],
            [
              sym("while"),
              [sym("<"), sym("idx"), sym("slen")],
              [
                sym("let"),
                [
                  [
                    sym("ch"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("idx")]]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("delim_p")], sym("ch")]],
                    0n
                  ],
                  [sym("break")]
                ],
                [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_w1s_pl_err", sym("msg")],
        [sym("ret")]
      ]
    ]
  ];
}

/** Part 3 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: oversized `rt_w1s_parse_lisp_core` factored via xa-air-rt-w1s-rt-w1s-parse-lisp-core-form. */
// local
function xaAirRtW1sLispIoRoutinesPart03(): unknown {
  return [xaAirRtW1sRtW1sParseLispCoreForm()];
}

/** Part 4 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 8 routines. */
// local
function xaAirRtW1sLispIoRoutinesPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_parse_lisp",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), [sym("entry"), "rt_parse_lisp_val"]],
      [sym("tailcall"), "rt_w1s_parse_lisp_core", sym("s"), 1n]
    ],
    [
      sym("routine"),
      "rt_parse_lisp",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1s_parse_lisp_core", sym("s"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_spaces",
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("if"), [sym("<="), sym("n"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
      [
        sym("let"),
        [[sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("n")]]],
        [
          sym("memset"),
          [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n]],
          32n,
          sym("n")
        ],
        [sym("ret"), sym("s")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_list_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), [sym("val->i64"), sym("v")]], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
          [
            sym("set!"),
            sym("cur"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
          ]
        ],
        [sym("ret"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_proper_list_p",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("while"),
          [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
          [
            sym("set!"),
            sym("cur"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("cur"), 7n], 1n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_cli_args_list",
      [[sym("forms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("if"), [sym("=="), [sym("val->i64"), sym("forms")], 7n], [sym("ret"), [null]]],
      [
        sym("let"),
        [
          [sym("args"), sym("val"), [sym("call"), "rt_b_car", sym("forms")]],
          [sym("rest"), sym("val"), [sym("call"), "rt_b_cdr", sym("forms")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("val->i64"), sym("rest")], 7n],
            [sym("=="), [sym("call"), "rt_w1s_proper_list_p", sym("args")], 0n]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_cli_args"]],
            [sym("ret"), [null]]
          ]
        ],
        [sym("ret"), sym("args")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fmt_prog_push_rev",
      [
        [sym("items"), sym("val")],
        [sym("ind"), sym("i64")],
        [sym("sep"), sym("val")],
        [sym("stk"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("r"), sym("val"), [sym("call"), "rt_b_reverse", sym("items")]],
          [sym("acc"), sym("val"), sym("stk")]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("r")], 7n], 1n],
          [
            sym("let*"),
            [
              [sym("itm"), sym("val"), [sym("call"), "rt_b_car", sym("r")]],
              [
                sym("job_val"),
                sym("val"),
                [sym("call"), "rt_b_cons", sym("itm"), [sym("fix-word"), [sym("shl"), sym("ind"), 3n]]]
              ],
              [sym("job"), sym("val"), [sym("call"), "rt_b_cons", [sym("i64->val"), 8n], sym("job_val")]],
              [sym("sep_val"), sym("val"), [sym("call"), "rt_b_cons", sym("sep"), [sym("i64->val"), 0n]]],
              [sym("sep_job"), sym("val"), [sym("call"), "rt_b_cons", [sym("i64->val"), 0n], sym("sep_val")]]
            ],
            [
              sym("set!"),
              sym("acc"),
              [sym("call"), "rt_b_cons", sym("sep_job"), [sym("call"), "rt_b_cons", sym("job"), sym("acc")]]
            ],
            [sym("set!"), sym("r"), [sym("call"), "rt_b_cdr", sym("r")]]
          ]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fmt_flat_list",
      [[sym("xs"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("acc"), sym("val"), [null]], [sym("cur"), sym("val"), sym("xs")]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("let*"),
            [
              [sym("el"), sym("val"), [sym("call"), "rt_b_car", sym("cur")]],
              [sym("s"), sym("val"), [sym("call-rt"), "rt_b_format_sexp", sym("el")]],
              [sym("nxt"), sym("val"), [sym("call"), "rt_b_cdr", sym("cur")]]
            ],
            [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("s"), sym("acc")]],
            [
              sym("if"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("nxt")], 7n], 1n],
              [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_sp"], sym("acc")]]
            ],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ],
        [sym("tailcall"), "rt_w1s_str_join_rev", sym("acc")]
      ]
    ]
  ];
}

/** Part 5 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sLispIoRoutinesPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_fmt_one_form",
      [[sym("form"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("k_defun"),
            sym("val"),
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_defun_k"]]
          ],
          [sym("k_let"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_let_k"]]],
          [sym("k_if"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_if_k"]]],
          [
            sym("k_list"),
            sym("val"),
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_list_k"]]
          ],
          [
            sym("k_catch"),
            sym("val"),
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_catch_k"]]
          ],
          [
            sym("k_while"),
            sym("val"),
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_while_k"]]
          ],
          [
            sym("k_progn"),
            sym("val"),
            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_progn_k"]]
          ],
          [sym("k_and"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_and_k"]]],
          [sym("k_or"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w1s_or_k"]]],
          [sym("init_pair"), sym("val"), [sym("call"), "rt_b_cons", sym("form"), [sym("i64->val"), 0n]]],
          [sym("init_job"), sym("val"), [sym("call"), "rt_b_cons", [sym("i64->val"), 8n], sym("init_pair")]],
          [sym("stk"), sym("val"), [sym("call"), "rt_b_cons", sym("init_job"), [null]]],
          [sym("out"), sym("val"), [null]]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("stk")], 7n], 1n],
          [sym("call-void"), "rt_w1s_sb_tick"],
          [
            sym("let*"),
            [
              [sym("top"), sym("val"), [sym("call"), "rt_b_car", sym("stk")]],
              [sym("rem"), sym("val"), [sym("call"), "rt_b_cdr", sym("stk")]],
              [sym("tag"), sym("i64"), [sym("sar"), [sym("val->i64"), [sym("call"), "rt_b_car", sym("top")]], 3n]],
              [sym("payload"), sym("val"), [sym("call"), "rt_b_cdr", sym("top")]],
              [sym("v"), sym("val"), [sym("call"), "rt_b_car", sym("payload")]],
              [
                sym("ind"),
                sym("i64"),
                [sym("sar"), [sym("val->i64"), [sym("call"), "rt_b_cdr", sym("payload")]], 3n]
              ]
            ],
            [sym("set!"), sym("stk"), sym("rem")],
            [
              sym("if"),
              [sym("=="), sym("tag"), 0n],
              [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("v"), sym("out")]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7n], 1n],
                  [sym("=="), [sym("call"), "rt_w1s_proper_list_p", sym("v")], 0n]
                ],
                [
                  sym("set!"),
                  sym("out"),
                  [sym("call"), "rt_b_cons", [sym("call-rt"), "rt_b_format_sexp", sym("v")], sym("out")]
                ],
                [
                  sym("let*"),
                  [
                    [sym("hd"), sym("val"), [sym("call"), "rt_b_car", sym("v")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_w1s_list_len", sym("v")]],
                    [sym("handled"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), [sym("val->i64"), sym("hd")], [sym("val->i64"), sym("k_defun")]],
                      [sym(">="), sym("n"), 4n]
                    ],
                    [
                      sym("let*"),
                      [
                        [sym("nm"), sym("val"), [sym("call-rt"), "rt_b_format_sexp", [sym("call"), "rt_b_cadr", sym("v")]]],
                        [sym("ps"), sym("val"), [sym("call"), "rt_b_cadr", [sym("call"), "rt_b_cdr", sym("v")]]],
                        [sym("body"), sym("val"), [sym("call"), "rt_b_cddr", [sym("call"), "rt_b_cdr", sym("v")]]],
                        [
                          sym("pstr"),
                          sym("val"),
                          [
                            sym("if"),
                            [sym("=="), [sym("val->i64"), sym("ps")], 7n],
                            [sym("data"), "rt_d_w1s_fp_empty_p"],
                            [sym("call-rt"), "rt_b_format_sexp", sym("ps")]
                          ]
                        ],
                        [
                          sym("hdr"),
                          sym("val"),
                          [
                            sym("call"),
                            "rt_str_append2",
                            [sym("call"), "rt_str_append2", [sym("data"), "rt_d_lparen"], [sym("data"), "rt_d_w1s_fp_defun_p"]],
                            [
                              sym("call"),
                              "rt_str_append2",
                              sym("nm"),
                              [sym("call"), "rt_str_append2", [sym("data"), "rt_d_sp"], sym("pstr")]
                            ]
                          ]
                        ],
                        [sym("bflat"), sym("val"), [sym("call"), "rt_w1s_fmt_flat_list", sym("body")]],
                        [
                          sym("flat"),
                          sym("val"),
                          [
                            sym("call"),
                            "rt_str_append2",
                            sym("hdr"),
                            [
                              sym("call"),
                              "rt_str_append2",
                              [sym("data"), "rt_d_sp"],
                              [sym("call"), "rt_str_append2", sym("bflat"), [sym("data"), "rt_d_rparen"]]
                            ]
                          ]
                        ],
                        [
                          sym("flen"),
                          sym("i64"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("flat")], 2n]], 8n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("flen"), sym("ind")], 88n],
                        [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("flat"), sym("out")]],
                        [
                          sym("let*"),
                          [
                            [sym("nind"), sym("i64"), [sym("+"), sym("ind"), 2n]],
                            [
                              sym("pad"),
                              sym("val"),
                              [
                                sym("call"),
                                "rt_str_append2",
                                [sym("data"), "rt_d_nl"],
                                [sym("call"), "rt_w1s_spaces", sym("nind")]
                              ]
                            ],
                            [
                              sym("rp_job"),
                              sym("val"),
                              [
                                sym("call"),
                                "rt_b_cons",
                                [sym("i64->val"), 0n],
                                [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], [sym("i64->val"), 0n]]
                              ]
                            ]
                          ],
                          [
                            sym("set!"),
                            sym("stk"),
                            [
                              sym("call"),
                              "rt_w1s_fmt_prog_push_rev",
                              sym("body"),
                              sym("nind"),
                              sym("pad"),
                              [sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]
                            ]
                          ],
                          [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("hdr"), sym("out")]]
                        ]
                      ],
                      [sym("set!"), sym("handled"), 1n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("handled"), 0n],
                    [
                      sym("let*"),
                      [
                        [sym("flat"), sym("val"), [sym("call-rt"), "rt_b_format_sexp", sym("v")]],
                        [
                          sym("flen"),
                          sym("i64"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("flat")], 2n]], 8n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("flen"), sym("ind")], 88n],
                        [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("flat"), sym("out")]],
                        [
                          sym("let"),
                          [
                            [
                              sym("rp_job"),
                              sym("val"),
                              [
                                sym("call"),
                                "rt_b_cons",
                                [sym("i64->val"), 0n],
                                [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], [sym("i64->val"), 0n]]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("=="), [sym("val->i64"), sym("hd")], [sym("val->i64"), sym("k_let")]],
                              [sym(">="), sym("n"), 3n],
                              [sym("=="), [sym("and"), [sym("val->i64"), [sym("call"), "rt_b_cadr", sym("v")]], 7n], 1n]
                            ],
                            [
                              sym("let*"),
                              [
                                [sym("bnds"), sym("val"), [sym("call"), "rt_b_cadr", sym("v")]],
                                [sym("body"), sym("val"), [sym("call"), "rt_b_cddr", sym("v")]],
                                [sym("bindind"), sym("i64"), [sym("+"), sym("ind"), 6n]],
                                [sym("bodyind"), sym("i64"), [sym("+"), sym("ind"), 2n]],
                                [
                                  sym("bpad"),
                                  sym("val"),
                                  [
                                    sym("call"),
                                    "rt_str_append2",
                                    [sym("data"), "rt_d_nl"],
                                    [sym("call"), "rt_w1s_spaces", sym("bindind")]
                                  ]
                                ],
                                [
                                  sym("pad"),
                                  sym("val"),
                                  [
                                    sym("call"),
                                    "rt_str_append2",
                                    [sym("data"), "rt_d_nl"],
                                    [sym("call"), "rt_w1s_spaces", sym("bodyind")]
                                  ]
                                ],
                                [sym("s1"), sym("val"), [sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]],
                                [
                                  sym("s2"),
                                  sym("val"),
                                  [sym("call"), "rt_w1s_fmt_prog_push_rev", sym("body"), sym("bodyind"), sym("pad"), sym("s1")]
                                ],
                                [sym("s3"), sym("val"), [sym("call"), "rt_b_cons", sym("rp_job"), sym("s2")]],
                                [
                                  sym("s4"),
                                  sym("val"),
                                  [
                                    sym("call"),
                                    "rt_w1s_fmt_prog_push_rev",
                                    [sym("call"), "rt_b_cdr", sym("bnds")],
                                    sym("bindind"),
                                    sym("bpad"),
                                    sym("s3")
                                  ]
                                ],
                                [
                                  sym("b0"),
                                  sym("val"),
                                  [
                                    sym("call"),
                                    "rt_b_cons",
                                    [sym("call"), "rt_b_car", sym("bnds")],
                                    [sym("fix-word"), [sym("shl"), sym("bindind"), 3n]]
                                  ]
                                ],
                                [sym("b0_job"), sym("val"), [sym("call"), "rt_b_cons", [sym("i64->val"), 8n], sym("b0")]]
                              ],
                              [sym("set!"), sym("stk"), [sym("call"), "rt_b_cons", sym("b0_job"), sym("s4")]],
                              [
                                sym("set!"),
                                sym("out"),
                                [
                                  sym("call"),
                                  "rt_b_cons",
                                  [sym("call"), "rt_str_append2", [sym("data"), "rt_d_lparen"], [sym("data"), "rt_d_w1s_fp_let_p"]],
                                  sym("out")
                                ]
                              ],
                              [sym("set!"), sym("handled"), 1n]
                            ]
                          ],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("=="), sym("handled"), 0n],
                              [sym("=="), [sym("val->i64"), sym("hd")], [sym("val->i64"), sym("k_if")]],
                              [sym("or"), [sym("=="), sym("n"), 3n], [sym("=="), sym("n"), 4n]]
                            ],
                            [
                              sym("let*"),
                              [
                                [sym("tst"), sym("val"), [sym("call"), "rt_b_cadr", sym("v")]],
                                [sym("thn"), sym("val"), [sym("call"), "rt_b_cadr", [sym("call"), "rt_b_cdr", sym("v")]]],
                                [sym("r3"), sym("val"), [sym("call"), "rt_b_cddr", [sym("call"), "rt_b_cdr", sym("v")]]],
                                [
                                  sym("pad"),
                                  sym("val"),
                                  [
                                    sym("call"),
                                    "rt_str_append2",
                                    [sym("data"), "rt_d_nl"],
                                    [sym("call"), "rt_w1s_spaces", [sym("+"), sym("ind"), 2n]]
                                  ]
                                ],
                                [sym("s1"), sym("val"), [sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]],
                                [sym("s2"), sym("val"), sym("s1")]
                              ],
                              [
                                sym("if"),
                                [sym("=="), [sym("and"), [sym("val->i64"), sym("r3")], 7n], 1n],
                                [
                                  sym("let*"),
                                  [
                                    [
                                      sym("alt_job"),
                                      sym("val"),
                                      [
                                        sym("call"),
                                        "rt_b_cons",
                                        [sym("i64->val"), 8n],
                                        [
                                          sym("call"),
                                          "rt_b_cons",
                                          [sym("call"), "rt_b_car", sym("r3")],
                                          [sym("fix-word"), [sym("shl"), [sym("+"), sym("ind"), 2n], 3n]]
                                        ]
                                      ]
                                    ],
                                    [
                                      sym("pad_job"),
                                      sym("val"),
                                      [
                                        sym("call"),
                                        "rt_b_cons",
                                        [sym("i64->val"), 0n],
                                        [sym("call"), "rt_b_cons", sym("pad"), [sym("i64->val"), 0n]]
                                      ]
                                    ]
                                  ],
                                  [
                                    sym("set!"),
                                    sym("s2"),
                                    [sym("call"), "rt_b_cons", sym("pad_job"), [sym("call"), "rt_b_cons", sym("alt_job"), sym("s1")]]
                                  ]
                                ]
                              ],
                              [
                                sym("let*"),
                                [
                                  [
                                    sym("thn_job"),
                                    sym("val"),
                                    [
                                      sym("call"),
                                      "rt_b_cons",
                                      [sym("i64->val"), 8n],
                                      [
                                        sym("call"),
                                        "rt_b_cons",
                                        sym("thn"),
                                        [sym("fix-word"), [sym("shl"), [sym("+"), sym("ind"), 2n], 3n]]
                                      ]
                                    ]
                                  ],
                                  [
                                    sym("pad_job"),
                                    sym("val"),
                                    [
                                      sym("call"),
                                      "rt_b_cons",
                                      [sym("i64->val"), 0n],
                                      [sym("call"), "rt_b_cons", sym("pad"), [sym("i64->val"), 0n]]
                                    ]
                                  ],
                                  [
                                    sym("tst_job"),
                                    sym("val"),
                                    [
                                      sym("call"),
                                      "rt_b_cons",
                                      [sym("i64->val"), 8n],
                                      [
                                        sym("call"),
                                        "rt_b_cons",
                                        sym("tst"),
                                        [sym("fix-word"), [sym("shl"), [sym("+"), sym("ind"), 4n], 3n]]
                                      ]
                                    ]
                                  ]
                                ],
                                [
                                  sym("set!"),
                                  sym("stk"),
                                  [
                                    sym("call"),
                                    "rt_b_cons",
                                    sym("tst_job"),
                                    [sym("call"), "rt_b_cons", sym("pad_job"), [sym("call"), "rt_b_cons", sym("thn_job"), sym("s2")]]
                                  ]
                                ],
                                [
                                  sym("set!"),
                                  sym("out"),
                                  [
                                    sym("call"),
                                    "rt_b_cons",
                                    [sym("call"), "rt_str_append2", [sym("data"), "rt_d_lparen"], [sym("data"), "rt_d_w1s_fp_if_p"]],
                                    sym("out")
                                  ]
                                ],
                                [sym("set!"), sym("handled"), 1n]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("=="), sym("handled"), 0n],
                              [sym("=="), [sym("val->i64"), sym("hd")], [sym("val->i64"), sym("k_while")]],
                              [sym(">="), sym("n"), 3n]
                            ],
                            [
                              sym("let*"),
                              [
                                [sym("wcond"), sym("val"), [sym("call"), "rt_b_cadr", sym("v")]],
                                [sym("body"), sym("val"), [sym("call"), "rt_b_cddr", sym("v")]],
                                [sym("nind"), sym("i64"), [sym("+"), sym("ind"), 2n]],
                                [
                                  sym("pad"),
                                  sym("val"),
                                  [
                                    sym("call"),
                                    "rt_str_append2",
                                    [sym("data"), "rt_d_nl"],
                                    [sym("call"), "rt_w1s_spaces", sym("nind")]
                                  ]
                                ],
                                [sym("s1"), sym("val"), [sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]],
                                [
                                  sym("s2"),
                                  sym("val"),
                                  [sym("call"), "rt_w1s_fmt_prog_push_rev", sym("body"), sym("nind"), sym("pad"), sym("s1")]
                                ],
                                [
                                  sym("cjob"),
                                  sym("val"),
                                  [
                                    sym("call"),
                                    "rt_b_cons",
                                    [sym("i64->val"), 8n],
                                    [
                                      sym("call"),
                                      "rt_b_cons",
                                      sym("wcond"),
                                      [sym("fix-word"), [sym("shl"), [sym("+"), sym("ind"), 7n], 3n]]
                                    ]
                                  ]
                                ]
                              ],
                              [sym("set!"), sym("stk"), [sym("call"), "rt_b_cons", sym("cjob"), sym("s2")]],
                              [
                                sym("set!"),
                                sym("out"),
                                [
                                  sym("call"),
                                  "rt_b_cons",
                                  [sym("call"), "rt_str_append2", [sym("data"), "rt_d_lparen"], [sym("data"), "rt_d_w1s_fp_while_p"]],
                                  sym("out")
                                ]
                              ],
                              [sym("set!"), sym("handled"), 1n]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("handled"), 0n],
                            [
                              sym("let"),
                              [[sym("is_blk"), sym("i64"), 0n]],
                              [
                                sym("if"),
                                [
                                  sym("or"),
                                  [
                                    sym("and"),
                                    [sym("=="), [sym("val->i64"), sym("hd")], [sym("val->i64"), sym("k_list")]],
                                    [sym(">="), sym("n"), 4n]
                                  ],
                                  [
                                    sym("and"),
                                    [sym("=="), [sym("val->i64"), sym("hd")], [sym("val->i64"), sym("k_catch")]],
                                    [sym(">="), sym("n"), 2n]
                                  ],
                                  [
                                    sym("and"),
                                    [sym("=="), [sym("val->i64"), sym("hd")], [sym("val->i64"), sym("k_progn")]],
                                    [sym(">="), sym("n"), 2n]
                                  ],
                                  [
                                    sym("and"),
                                    [sym("=="), [sym("val->i64"), sym("hd")], [sym("val->i64"), sym("k_and")]],
                                    [sym(">="), sym("n"), 3n]
                                  ],
                                  [
                                    sym("and"),
                                    [sym("=="), [sym("val->i64"), sym("hd")], [sym("val->i64"), sym("k_or")]],
                                    [sym(">="), sym("n"), 3n]
                                  ]
                                ],
                                [sym("set!"), sym("is_blk"), 1n]
                              ],
                              [
                                sym("if"),
                                [sym("!="), sym("is_blk"), 0n],
                                [
                                  sym("let*"),
                                  [
                                    [sym("nind"), sym("i64"), [sym("+"), sym("ind"), 2n]],
                                    [
                                      sym("pad"),
                                      sym("val"),
                                      [
                                        sym("call"),
                                        "rt_str_append2",
                                        [sym("data"), "rt_d_nl"],
                                        [sym("call"), "rt_w1s_spaces", sym("nind")]
                                      ]
                                    ],
                                    [sym("s1"), sym("val"), [sym("call"), "rt_b_cons", sym("rp_job"), sym("stk")]],
                                    [sym("bname"), sym("val"), [sym("call"), "rt_b_symbol_to_string", sym("hd")]]
                                  ],
                                  [
                                    sym("set!"),
                                    sym("stk"),
                                    [
                                      sym("call"),
                                      "rt_w1s_fmt_prog_push_rev",
                                      [sym("call"), "rt_b_cdr", sym("v")],
                                      sym("nind"),
                                      sym("pad"),
                                      sym("s1")
                                    ]
                                  ],
                                  [
                                    sym("set!"),
                                    sym("out"),
                                    [
                                      sym("call"),
                                      "rt_b_cons",
                                      [sym("call"), "rt_str_append2", [sym("data"), "rt_d_lparen"], sym("bname")],
                                      sym("out")
                                    ]
                                  ]
                                ],
                                [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("flat"), sym("out")]]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1s_str_join_rev", sym("out")]
      ]
    ]
  ];
}

/** Part 6 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sLispIoRoutinesPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_format_program",
      [[sym("forms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("let"),
          [[sym("slim"), sym("i64"), [sym("tc-load"), sym("stack-limit")]]],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]],
            [sym("call-void"), "rt_sb_stack_err"]
          ]
        ]
      ],
      [sym("call-void"), "rt_w1s_sb_tick"],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("forms")], 7n],
        [sym("ret"), [sym("data"), "rt_d_empty"]]
      ],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("forms")], [sym("acc"), sym("val"), [null]]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [sym("call-void"), "rt_w1s_sb_tick"],
          [
            sym("let*"),
            [
              [sym("f"), sym("val"), [sym("call"), "rt_b_car", sym("cur")]],
              [sym("nxt"), sym("val"), [sym("call"), "rt_b_cdr", sym("cur")]],
              [sym("fstr"), sym("val"), [sym("call"), "rt_w1s_fmt_one_form", sym("f")]]
            ],
            [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("fstr"), sym("acc")]],
            [
              sym("if"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("nxt")], 7n], 1n],
              [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_w1s_fp_nl2"], sym("acc")]]
            ],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
        ],
        [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_w1s_fp_nl"], sym("acc")]],
        [sym("tailcall"), "rt_w1s_str_join_rev", sym("acc")]
      ]
    ]
  ];
}

/** Assembles the lisp-io-routines Alien-S v2 routine bundle by appending its 6 decomposed parts. */
export function xaAirRtW1sLispIoRoutines(): unknown {
  return append(
    xaAirRtW1sLispIoRoutinesPart01(),
    xaAirRtW1sLispIoRoutinesPart02(),
    xaAirRtW1sLispIoRoutinesPart03(),
    xaAirRtW1sLispIoRoutinesPart04(),
    xaAirRtW1sLispIoRoutinesPart05(),
    xaAirRtW1sLispIoRoutinesPart06()
  );
}

