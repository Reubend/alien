// [Alien pure view (ts) | 30 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)

/**
 * Shared inline Cheney copy-or-forward AST form for a moving heap pointer `op` (header `chdr`, tag `tg`) stored
 * into `[dst-base + dst-off]`. When `maj-p` is non-nil, >= 256 KiB LOS-eligible leaves pause inside the `>= 40` arm.
 */
export function xaAirRtW1sGcCopySlot(op: unknown, chdr: unknown, tg: unknown, dstBase: unknown, dstOff: unknown, majP: unknown): unknown {
  return [
    sym("if"),
    [sym("!="), chdr, 6152n],
    [
      sym("if"),
      [sym("!="), [sym("and"), chdr, 1n], 0n],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), dstBase],
        dstOff,
        [sym("or"), [sym("-"), chdr, 1n], tg]
      ],
      [
        sym("let"),
        [[sym("ctot"), sym("i64"), [sym("shr"), chdr, 8n]]],
        [
          sym("if"),
          [sym("u>="), sym("ctot"), 40n],
          cons(
            sym("progn"),
            append(
              (
                al_truthy(majP)
                  ? [
                    [
                      sym("if"),
                      [sym("u>="), sym("ctot"), 262144n],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [sym("and"), [sym("shr"), 2156005508n, [sym("shr"), [sym("and"), chdr, 248n], 3n]], 1n],
                          0n
                        ],
                        [sym("ret"), [sym("ptr->i64"), sym("to_p")], sym("scan")]
                      ]
                    ]
                  ]
                  : null
              ),
              [
                [sym("store"), sym("i64"), sym("to_p"), 0n, chdr],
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
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], op, sym("off")]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("to_p"),
                      [sym("+"), sym("off"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], op, [sym("+"), sym("off"), 16n]]
                    ],
                    [sym("set!"), sym("off"), [sym("-"), sym("off"), 32n]]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("to_p"),
                    8n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], op, 8n]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("to_p"),
                    24n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], op, 24n]
                  ]
                ]
              ]
            )
          ),
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("to_p"), 0n, chdr],
            [
              sym("if"),
              [sym("=="), sym("ctot"), 24n],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("to_p"),
                8n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], op, 8n]
              ],
              [
                sym("if"),
                [sym("=="), sym("ctot"), 32n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("to_p"), 8n, [sym("load"), sym("i64"), op, 8n]],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("to_p"),
                    16n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], op, 16n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("ctot"), 16n],
                  [sym("store"), sym("i64"), sym("to_p"), 8n, [sym("load"), sym("i64"), op, 8n]]
                ]
              ]
            ]
          ]
        ],
        [sym("store"), sym("i64"), op, 0n, [sym("or"), [sym("ptr->i64"), sym("to_p")], 1n]],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), dstBase],
          dstOff,
          [sym("or"), [sym("ptr->i64"), sym("to_p")], tg]
        ],
        [sym("set!"), sym("to_p"), [sym("ptr+"), sym("to_p"), sym("ctot")]]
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
        [sym("vload"), [sym("vec"), sym("i8"), 16n], op, 8n]
      ],
      [sym("store"), sym("i64"), op, 0n, [sym("or"), sym("np"), 1n]],
      [sym("store"), sym("i64"), [sym("i64->ptr"), dstBase], dstOff, [sym("or"), sym("np"), tg]],
      [sym("set!"), sym("to_p"), [sym("ptr+"), sym("to_p"), 24n]]
    ]
  ];
}

/** Single-slot moving-pointer copy helper for zero-spill major Cheney scans (no sbin). */
// local
function xaAirRtW1sGcMajorFastSlot(ovExpr: unknown, dstBase: unknown, dstOff: unknown): unknown {
  return [
    sym("let"),
    [[sym("ov"), sym("i64"), ovExpr]],
    [
      sym("if"),
      [
        sym("or"),
        [sym("u<"), [sym("-"), sym("ov"), sym("os")], sym("tosz")],
        [sym("u<"), [sym("-"), sym("ov"), sym("ns")], sym("tnsz")]
      ],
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
            xaAirRtW1sGcCopySlot(sym("op"), sym("chdr"), sym("tg"), dstBase, dstOff, true)
          ]
        ]
      ]
    ]
  ];
}

/**
 * Pair (hdr == 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies),
 * reloading cdr from L1 after copying car, checking car/cdr aliasing, and keeping `scan` unchanged for LOS pause.
 */
// local
function xaAirRtW1sGcMajorFastPair(): unknown {
  return [
    sym("progn"),
    [
      sym("let"),
      [[sym("ov0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 8n]]],
      [
        sym("if"),
        [
          sym("and"),
          [
            sym("or"),
            [sym("u<"), [sym("-"), sym("ov0"), sym("os")], sym("tosz")],
            [sym("u<"), [sym("-"), sym("ov0"), sym("ns")], sym("tnsz")]
          ],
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
            sym("let"),
            [[sym("ov1p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 16n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u<"), [sym("-"), sym("ov1p"), sym("os")], sym("tosz")],
                [sym("u<"), [sym("-"), sym("ov1p"), sym("ns")], sym("tnsz")]
              ],
              [
                sym("if"),
                [sym("u<"), [sym("-"), [sym("and"), sym("ov1p"), 7n], 1n], 6n],
                [
                  sym("set!"),
                  sym("chdr1"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("ov1p"), -8n]], 0n]
                ]
              ]
            ]
          ],
          xaAirRtW1sGcCopySlot(sym("op0"), sym("chdr0"), sym("tg0"), sym("scan"), 8n, true),
          [
            sym("if"),
            [sym("!="), sym("chdr1"), 0n],
            [
              sym("let*"),
              [
                [sym("ov1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 16n]],
                [sym("tg1"), sym("i64"), [sym("and"), sym("ov1"), 7n]],
                [sym("op1"), sym("ptr"), [sym("i64->ptr"), [sym("and"), sym("ov1"), -8n]]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("ptr->i64"), sym("op1")], [sym("ptr->i64"), sym("op0")]],
                [sym("set!"), sym("chdr1"), [sym("load"), sym("i64"), sym("op1"), 0n]]
              ],
              xaAirRtW1sGcCopySlot(sym("op1"), sym("chdr1"), sym("tg1"), sym("scan"), 16n, true)
            ]
          ]
        ],
        xaAirRtW1sGcMajorFastSlot([sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 16n], sym("scan"), 16n)
      ]
    ],
    [sym("set!"), sym("scan"), [sym("+"), sym("scan"), 24n]]
  ];
}

/**
 * Generic (hdr != 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 1-slot loop with fast paths for strings (16),
 * HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
 */
// local
function xaAirRtW1sGcMajorFastGeneric(): unknown {
  return [
    sym("let"),
    [
      [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
      [sym("sb"), sym("i64"), 0n],
      [sym("se"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 16n],
      [
        sym("progn"),
        [sym("set!"), sym("scan"), [sym("+"), sym("scan"), [sym("shr"), sym("hdr"), 8n]]],
        [sym("continue")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 232n],
      [
        sym("progn"),
        [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 16n]],
        [sym("set!"), sym("se"), [sym("+"), sym("scan"), [sym("shr"), sym("hdr"), 8n]]]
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
            [
              sym("progn"),
              [sym("set!"), sym("scan"), [sym("+"), sym("scan"), [sym("shr"), sym("hdr"), 8n]]],
              [sym("continue")]
            ]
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
                [sym("set!"), sym("se"), [sym("+"), sym("scan"), [sym("shr"), sym("hdr"), 8n]]]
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
    [
      sym("while"),
      [sym("u<"), sym("sb"), sym("se")],
      xaAirRtW1sGcMajorFastSlot([sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n], sym("sb"), 0n),
      [sym("set!"), sym("sb"), [sym("+"), sym("sb"), 8n]]
    ],
    [
      sym("set!"),
      sym("scan"),
      [
        sym("+"),
        sym("scan"),
        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0n], 8n]
      ]
    ]
  ];
}

/** Slot scanner for the sbin major Cheney scanner (zero stack spills): pauses on >= 256 KiB or sbin/LOS hits. */
// local
function xaAirRtW1sGcMajorSbinSlot(ovExpr: unknown, dstBase: unknown, dstOff: unknown): unknown {
  return [
    sym("let"),
    [[sym("ov"), sym("i64"), ovExpr]],
    [
      sym("if"),
      [
        sym("or"),
        [sym("u<"), [sym("-"), sym("ov"), sym("os")], sym("tosz")],
        [sym("u<"), [sym("-"), sym("ov"), sym("ns")], sym("tnsz")]
      ],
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
            xaAirRtW1sGcCopySlot(sym("op"), sym("chdr"), sym("tg"), dstBase, dstOff, true)
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("ov"), 7n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 5n]],
          [
            sym("let"),
            [
              [
                sym("ohdr"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("ov"), -8n]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("ohdr"), 4n], 0n],
                [sym("=="), [sym("and"), sym("ohdr"), 248n], 144n]
              ],
              [sym("ret"), [sym("ptr->i64"), sym("to_p")], sym("scan")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Pair (hdr == 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries). */
export function xaAirRtW1sGcMajorSbinPair(): unknown {
  return [
    sym("progn"),
    xaAirRtW1sGcMajorSbinSlot([sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 8n], sym("scan"), 8n),
    xaAirRtW1sGcMajorSbinSlot([sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 16n], sym("scan"), 16n),
    [sym("set!"), sym("scan"), [sym("+"), sym("scan"), 24n]]
  ];
}

/** Generic (hdr != 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries). */
export function xaAirRtW1sGcMajorSbinGeneric(): unknown {
  return [
    sym("let"),
    [
      [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
      [sym("sb"), sym("i64"), 0n],
      [sym("se"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 16n],
      [
        sym("progn"),
        [sym("set!"), sym("scan"), [sym("+"), sym("scan"), [sym("shr"), sym("hdr"), 8n]]],
        [sym("continue")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 232n],
      [
        sym("progn"),
        [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 16n]],
        [sym("set!"), sym("se"), [sym("+"), sym("scan"), [sym("shr"), sym("hdr"), 8n]]]
      ],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("=="), [sym("and"), [sym("shr"), 577282360n, [sym("shr"), sym("sub"), 3n]], 1n], 0n],
          [
            sym("progn"),
            [sym("set!"), sym("scan"), [sym("+"), sym("scan"), [sym("shr"), sym("hdr"), 8n]]],
            [sym("continue")]
          ]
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
            [sym("=="), sym("sub"), 168n],
            [
              sym("progn"),
              [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 16n]],
              [sym("set!"), sym("se"), [sym("+"), sym("scan"), 24n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 32n],
              [
                sym("progn"),
                [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 32n]],
                [sym("set!"), sym("se"), [sym("+"), sym("scan"), [sym("shr"), sym("hdr"), 8n]]]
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
    [
      sym("while"),
      [sym("u<"), sym("sb"), sym("se")],
      xaAirRtW1sGcMajorSbinSlot([sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n], sym("sb"), 0n),
      [sym("set!"), sym("sb"), [sym("+"), sym("sb"), 8n]]
    ],
    [
      sym("set!"),
      sym("scan"),
      [
        sym("+"),
        sym("scan"),
        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0n], 8n]
      ]
    ]
  ];
}

/**
 * Wraps static pair/generic branches into a call-free leaf major Cheney scanner returning (to_p, pause_obj).
 * Pause-protocol invariant: to-space never overlaps [os, os+osz) or [ns, ns+nsz), and rt_w1s_los_reg(is_maj=1)
 * registers newly promoted LOS objects already marked, so rescanning a paused object is 100% idempotent.
 */
export function xaAirRtW1sGcWrapMajorFast(name: unknown, genBr: unknown, pairBr: unknown): unknown {
  return [
    sym("routine"),
    name,
    [
      [sym("scan_s"), sym("i64")],
      [sym("to_p_in"), sym("i64")],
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
      [
        [sym("scan"), sym("i64"), sym("scan_s")],
        [sym("to_p"), sym("ptr"), [sym("i64->ptr"), sym("to_p_in")]],
        [sym("tnsz"), sym("i64"), [sym("and"), [sym("+"), sym("nsz"), 7n], -8n]],
        [sym("tosz"), sym("i64"), [sym("and"), [sym("+"), sym("osz"), 7n], -8n]]
      ],
      [
        sym("while"),
        [sym("u<"), sym("scan"), [sym("ptr->i64"), sym("to_p")]],
        [
          sym("let"),
          [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0n]]],
          [sym("if"), [sym("!="), sym("hdr"), 6152n], genBr, pairBr]
        ]
      ],
      [sym("ret"), [sym("ptr->i64"), sym("to_p")], 0n]
    ]
  ];
}

/** Builds `rt_w1s_gc_scan_major_fast` (zero-spill 2x-MLP pair + generic scanner) and its `rt_w1s_gc_scan_major_loop` driver. */
// local
function xaAirRtW1sRtW1sGcScanMajorLoopForms(): unknown {
  return [
    xaAirRtW1sGcWrapMajorFast("rt_w1s_gc_scan_major_fast", xaAirRtW1sGcMajorFastGeneric(), xaAirRtW1sGcMajorFastPair()),
    [
      sym("routine"),
      "rt_w1s_gc_scan_major_loop",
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
          [sym("tmp"), sym("ptr"), [sym("alloca"), 8n]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let-mv"),
            [[sym("tp"), sym("i64")], [sym("pause"), sym("i64")]],
            [
              sym("call"),
              "rt_w1s_gc_scan_major_fast",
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
    ]
  ];
}

/** Part 1 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_err_arena_depth",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w1s_arena_depth"]]
    ],
    [
      sym("routine"),
      "rt_w1s_fatal_sb_mem",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 424n]],
        0n,
        1n
      ],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w1s_sb_mem"]]
    ],
    [
      sym("routine"),
      "rt_w1s_rem_try_grow",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
          [sym("cap"), sym("i64"), [sym("tc-load"), sym("remset-cap")]],
          [sym("buf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
          [
            sym("ncap"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("cap"), 0n], 512n, [sym("shl"), sym("cap"), 1n]]
          ],
          [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 3n]],
          [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("nbytes"), 3n, 34n, -1n, 0n]]
        ],
        [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("buf"), 0n], [sym(">"), sym("cnt"), 0n]],
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("m")],
            [sym("i64->ptr"), sym("buf")],
            [sym("shl"), sym("cnt"), 3n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("buf"), 0n], [sym(">"), sym("cap"), 0n]],
          [sym("sys-void"), sym("munmap"), sym("buf"), [sym("shl"), sym("cap"), 3n]]
        ],
        [sym("tc-store"), sym("remset-buf"), sym("m")],
        [sym("tc-store"), sym("remset-cap"), sym("ncap")],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_rem_grow_and_push",
      [[sym("slot_addr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1s_rem_try_grow"], 0n],
        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
      ],
      [
        sym("let"),
        [[sym("cnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]]],
        [
          sym("storex"),
          sym("i64"),
          [sym("i64->ptr"), [sym("tc-load"), sym("remset-buf")]],
          sym("cnt"),
          8n,
          0n,
          sym("slot_addr")
        ],
        [sym("tc-store"), sym("remset-count"), [sym("+"), sym("cnt"), 1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_rem_slot",
      [[sym("slot_addr"), sym("i64")], [sym("vw"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot_addr")], 0n, sym("vw")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("vw"), 7n]]],
        [sym("if"), [sym("u>="), [sym("-"), sym("tg"), 1n], 6n], [sym("ret")]],
        [
          sym("let*"),
          [
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("nsz"), sym("i64"), [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]],
            [sym("adepth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("adepth"), 0n],
            [
              sym("progn"),
              [sym("if"), [sym("u<"), [sym("-"), sym("slot_addr"), sym("ns")], sym("nsz")], [sym("ret")]],
              [
                sym("if"),
                [sym("u>="), [sym("-"), [sym("-"), sym("vw"), sym("tg")], sym("ns")], sym("nsz")],
                [sym("ret")]
              ]
            ],
            [
              sym("let"),
              [[sym("obj"), sym("i64"), [sym("-"), sym("vw"), sym("tg")]]],
              [sym("if"), [sym("u>="), [sym("-"), sym("obj"), sym("ns")], sym("nsz")], [sym("ret")]],
              [
                sym("let*"),
                [
                  [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                  [
                    sym("a0_hp"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63424n]], 0n]
                  ],
                  [sym("cur_hp"), sym("i64"), [sym("hp-get")]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("obj"), sym("a0_hp")], [sym("u<"), sym("obj"), sym("cur_hp")]],
                  [
                    sym("let"),
                    [[sym("abase"), sym("i64"), [sym("tc-load"), sym("arena-base")]]],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("u<"), sym("slot_addr"), sym("abase")],
                        [sym("u>="), sym("slot_addr"), sym("cur_hp")]
                      ],
                      [
                        sym("let*"),
                        [
                          [
                            sym("top_ent"),
                            sym("i64"),
                            [sym("+"), [sym("+"), sym("tc"), 63424n], [sym("shl"), [sym("-"), sym("adepth"), 1n], 5n]]
                          ],
                          [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("top_ent")], 16n]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("top_ent")], 16n, [sym("or"), sym("fl"), 1n]]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("u<"), [sym("-"), sym("slot_addr"), sym("ns")], sym("nsz")], [sym("ret")]]
            ]
          ],
          [
            sym("let"),
            [
              [sym("cnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
              [sym("cap"), sym("i64"), [sym("tc-load"), sym("remset-cap")]],
              [sym("buf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("buf"), 0n],
                [sym(">"), sym("cnt"), 0n],
                [
                  sym("=="),
                  [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("buf")], [sym("-"), sym("cnt"), 1n], 8n, 0n],
                  sym("slot_addr")
                ]
              ],
              [sym("ret")]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("buf"), 0n], [sym(">="), sym("cnt"), sym("cap")]],
              [sym("tailcall"), "rt_w1s_rem_grow_and_push", sym("slot_addr")]
            ],
            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("buf")], sym("cnt"), 8n, 0n, sym("slot_addr")],
            [sym("tc-store"), sym("remset-count"), [sym("+"), sym("cnt"), 1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_arena_enter",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
        [
          sym("if"),
          [sym("!="), sym("depth"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("u>="), sym("depth"), 64n],
              [sym("progn"), [sym("call-void"), "rt_err_arena_depth"], [sym("ret")]]
            ],
            [
              sym("let*"),
              [
                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                [
                  sym("ent"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 63424n], [sym("shl"), sym("depth"), 5n]]]
                ],
                [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                [sym("caller_fp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("fp-get")]], 0n]]
              ],
              [sym("store"), sym("i64"), sym("ent"), 0n, sym("cur_hp")],
              [
                sym("store"),
                sym("i64"),
                sym("ent"),
                8n,
                [
                  sym("or"),
                  [
                    sym("and"),
                    [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                    4294967295n
                  ],
                  [sym("shl"), [sym("tc-load"), sym("remset-count")], 32n]
                ]
              ],
              [sym("store"), sym("i64"), sym("ent"), 16n, [sym("shl"), [sym("tc-load"), sym("catch-top")], 1n]],
              [sym("store"), sym("i64"), sym("ent"), 24n, sym("caller_fp")],
              [sym("tc-store"), sym("arena-base"), sym("cur_hp")],
              [sym("tc-store"), sym("arena-depth"), [sym("+"), sym("depth"), 1n]],
              [
                sym("storex"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                sym("depth"),
                8n,
                0n,
                [sym("tc-load"), sym("arena-epoch")]
              ],
              [sym("tc-store"), sym("arena-epoch"), 0n],
              [sym("ret")]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63424n]]],
            [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
            [sym("caller_fp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("fp-get")]], 0n]]
          ],
          [sym("store"), sym("i64"), sym("ent"), 0n, sym("cur_hp")],
          [
            sym("store"),
            sym("i64"),
            sym("ent"),
            8n,
            [
              sym("or"),
              [
                sym("and"),
                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                4294967295n
              ],
              [sym("shl"), [sym("tc-load"), sym("remset-count")], 32n]
            ]
          ],
          [sym("store"), sym("i64"), sym("ent"), 16n, [sym("shl"), [sym("tc-load"), sym("catch-top")], 1n]],
          [sym("store"), sym("i64"), sym("ent"), 24n, sym("caller_fp")],
          [sym("tc-store"), sym("arena-base"), sym("cur_hp")],
          [sym("tc-store"), sym("arena-depth"), [sym("+"), sym("depth"), 1n]],
          [
            sym("if"),
            [sym("!="), [sym("tc-load"), sym("arena-epoch")], 0n],
            [sym("tc-store"), sym("arena-epoch"), sym("depth")]
          ],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_arena_unwind_to",
      [[sym("fp"), sym("i64")], [sym("cb"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("orig_depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]],
          [sym("depth"), sym("i64"), sym("orig_depth")],
          [sym("arr"), sym("i64"), [sym("+"), [sym("tc-load"), sym("base")], 63424n]],
          [sym("new_abase"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym(">"), sym("depth"), 0n],
          [
            sym("let*"),
            [
              [sym("ent"), sym("i64"), [sym("+"), sym("arr"), [sym("shl"), [sym("-"), sym("depth"), 1n], 5n]]],
              [sym("efp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 24n]]
            ],
            [
              sym("if"),
              [sym("u<"), sym("efp"), sym("fp")],
              [sym("set!"), sym("depth"), [sym("-"), sym("depth"), 1n]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("efp"), sym("fp")],
                  [sym("!="), sym("cb"), 0n],
                  [
                    sym("u>="),
                    [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n], 1n],
                    sym("cb")
                  ]
                ],
                [sym("set!"), sym("depth"), [sym("-"), sym("depth"), 1n]],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("ent")],
                    16n,
                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n], 1n]
                  ],
                  [sym("set!"), sym("new_abase"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 0n]],
                  [sym("break")]
                ]
              ]
            ]
          ]
        ],
        [sym("tc-store"), sym("arena-depth"), sym("depth")],
        [sym("tc-store"), sym("arena-base"), sym("new_abase")],
        [
          sym("if"),
          [sym("and"), [sym("<"), sym("depth"), sym("orig_depth")], [sym(">"), sym("depth"), 0n]],
          [
            sym("tc-store"),
            sym("arena-epoch"),
            [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("arr"), 8768n]], sym("depth"), 8n, 0n]
          ]
        ]
      ]
    ]
  ];
}

/** Part 2 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_arena_unwind_to_depth",
      [[sym("target_depth"), sym("i64")], [sym("mark_dirty"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
        [sym("if"), [sym("u<="), sym("depth"), sym("target_depth")], [sym("ret")]],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424n]],
            [sym("dirty"), sym("i64"), sym("mark_dirty")],
            [sym("k"), sym("i64"), sym("target_depth")]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("depth")],
            [
              sym("let"),
              [
                [
                  sym("fl"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("arr"), [sym("shl"), sym("k"), 5n]]],
                    16n
                  ]
                ]
              ],
              [sym("if"), [sym("!="), [sym("and"), sym("fl"), 3n], 0n], [sym("set!"), sym("dirty"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("tc-store"), sym("arena-depth"), sym("target_depth")],
          [
            sym("if"),
            [sym("=="), sym("target_depth"), 0n],
            [sym("progn"), [sym("tc-store"), sym("arena-base"), 0n], [sym("ret")]]
          ],
          [
            sym("let"),
            [
              [
                sym("ent"),
                sym("i64"),
                [sym("+"), sym("arr"), [sym("shl"), [sym("-"), sym("target_depth"), 1n], 5n]]
              ]
            ],
            [sym("tc-store"), sym("arena-base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 0n]],
            [
              sym("tc-store"),
              sym("arena-epoch"),
              [
                sym("loadx"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                sym("target_depth"),
                8n,
                0n
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("dirty"), 0n],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("ent")],
                16n,
                [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n], 1n]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_sync_arenas",
      [[sym("tc"), sym("i64")], [sym("base_hp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
        [sym("if"), [sym("=="), sym("depth"), 0n], [sym("ret")]],
        [sym("tc-store"), sym("arena-base"), sym("base_hp")],
        [
          sym("let"),
          [[sym("ent"), sym("i64"), [sym("+"), sym("tc"), 63424n]], [sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("depth")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ent")], 0n, sym("base_hp")],
            [sym("set!"), sym("ent"), [sym("+"), sym("ent"), 32n]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_rlim_inf",
      [[sym("res"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("rl"), sym("ptr"), [sym("alloca"), 16n]]],
        [
          sym("if"),
          [sym("!="), [sym("sys"), sym("prlimit64"), 0n, sym("res"), 0n, [sym("ptr->i64"), sym("rl")]], 0n],
          [sym("ret"), 0n]
        ],
        [sym("ret"), [sym("if"), [sym("=="), [sym("load"), sym("i64"), sym("rl"), 0n], -1n], 1n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_thp_hint",
      [[sym("base"), sym("i64")], [sym("sz"), sym("i64")], [sym("skip"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("linux-kernel"),
          [
            sym("let"),
            [[sym("tcb"), sym("i64"), [sym("tc-load"), sym("base")]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u>"), sym("sz"), sym("skip")],
                [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcb"), 122888n]], 0n], 0n],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcb"), 123000n]], 0n], 0n],
                [
                  sym("=="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
                  0n
                ]
              ],
              [
                sym("sys-void"),
                sym("madvise"),
                [sym("+"), sym("base"), sym("skip")],
                [sym("-"), sym("sz"), sym("skip")],
                14n
              ]
            ]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_thp_hint_heap",
      [[sym("base"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1s_thp_hint",
        sym("base"),
        sym("sz"),
        [
          sym("if"),
          [sym("and"), [sym("u>="), sym("sz"), 16777216n], [sym("!="), [sym("tc-load"), sym("non-main")], 0n]],
          0n,
          2097152n
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_map_nursery",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym(">"), sym("sz"), 0n],
          [sym("u<="), sym("sz"), 1073741824n],
          [
            sym("=="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
            0n
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), [sym("call"), "rt_w1s_rlim_inf", 9n], 0n],
            [sym("!="), [sym("call"), "rt_w1s_rlim_inf", 2n], 0n]
          ],
          [
            sym("let*"),
            [
              [sym("rsz"), sym("i64"), [sym("shl"), sym("sz"), 2n]],
              [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("rsz"), 3n, 16418n, -1n, 0n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("m"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_thp_hint", sym("m"), sym("rsz"), 2097152n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n, sym("m")],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_end"]],
                  0n,
                  [sym("+"), sym("m"), sym("rsz")]
                ],
                [sym("ret"), sym("m")]
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), [sym("sys"), sym("mmap"), 0n, sym("sz"), 3n, 34n, -1n, 0n]]
    ],
    [
      sym("routine"),
      "rt_w1s_init_heap",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sbuf"), sym("ptr"), [sym("alloca"), 8n]]],
        [sym("store"), sym("i64"), sym("sbuf"), 0n, -7046029254386353131n],
        [
          sym("let"),
          [[sym("got"), sym("i64"), [sym("sys"), sym("getrandom"), [sym("ptr->i64"), sym("sbuf")], 8n, 0n]]],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]],
            0n,
            [
              sym("if"),
              [sym("=="), sym("got"), 8n],
              [sym("load"), sym("i64"), sym("sbuf"), 0n],
              -7046029254386353131n
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("tab"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 135168n, 3n, 34n, -1n, 0n]]],
        [sym("if"), [sym("<="), sym("tab"), 0n], [sym("ret"), sym("tab")]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n, sym("tab")],
        [
          sym("let"),
          [[sym("nb"), sym("i64"), [sym("call"), "rt_w1s_map_nursery", sym("sz")]]],
          [
            sym("if"),
            [sym(">"), sym("nb"), 0n],
            [sym("call-void"), "rt_w1s_prefault_init", sym("nb"), sym("sz")]
          ],
          [sym("ret"), sym("nb")]
        ]
      ]
    ]
  ];
}

/** Part 3 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 6 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_arena_grow",
      [[sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("let*"),
        [
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [sym("step"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
          [
            sym("rb"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n]
          ],
          [
            sym("re0"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_end"]], 0n]
          ],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [
            sym("re"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym(">"), sym("mcap"), 0n],
                [sym("u>"), [sym("-"), sym("re0"), sym("ns")], sym("mcap")]
              ],
              [sym("+"), sym("ns"), sym("mcap")],
              sym("re0")
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("rb"), 0n],
            [sym("!="), sym("ns"), sym("rb")],
            [sym("!="), [sym("hl-get")], sym("ne")],
            [sym("<="), sym("step"), 0n],
            [sym("u<="), sym("need"), sym("ne")],
            [sym("u>"), sym("need"), sym("re")]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [[sym("nne"), sym("i64"), [sym("+"), sym("ne"), sym("step")]]],
          [
            sym("while"),
            [sym("u<"), sym("nne"), sym("need")],
            [sym("set!"), sym("nne"), [sym("+"), sym("nne"), sym("step")]]
          ],
          [sym("if"), [sym("u>"), sym("nne"), sym("re")], [sym("set!"), sym("nne"), sym("re")]],
          [sym("tc-store"), sym("nursery-end"), sym("nne")],
          [sym("hl-set"), sym("nne")],
          [
            sym("let"),
            [[sym("tcb"), sym("i64"), [sym("tc-load"), sym("base")]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u>="), [sym("-"), sym("nne"), sym("ne")], 4194304n],
                [sym("=="), [sym("tc-load"), sym("sandbox")], 0n],
                [
                  sym("=="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
                  0n
                ],
                [sym("=="), [sym("tc-load"), sym("non-main")], 0n],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcb"), 122888n]], 0n], 0n],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcb"), 123000n]], 0n], 0n],
                [sym("=="), [sym("call"), "rt_w1s_env_flag1", [sym("data"), "rt_d_w1s_env_noprefault"], 18n], 0n]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("hwm"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcb"), 73760n]], 0n]
                  ],
                  [sym("pf_lo0"), sym("i64"), [sym("+"), sym("need"), 262144n]],
                  [
                    sym("pf_lo"),
                    sym("i64"),
                    [sym("if"), [sym("u>"), sym("hwm"), sym("pf_lo0")], sym("hwm"), sym("pf_lo0")]
                  ],
                  [
                    sym("pf_hi"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("u<"), [sym("+"), sym("pf_lo"), 67108864n], sym("nne")],
                      [sym("+"), sym("pf_lo"), 67108864n],
                      sym("nne")
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("u>"), sym("pf_lo0"), sym("need")], [sym("u<"), sym("pf_lo"), sym("pf_hi")]],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcb"), 73760n]], 0n, sym("pf_hi")],
                    [
                      sym("let"),
                      [[sym("_pid"), sym("i64"), [sym("call"), "rt_w1s_helper_spawn", 1n, sym("pf_lo"), sym("pf_hi")]]],
                      [sym("ret"), 1n]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_soft_end",
      [[sym("ns"), sym("i64")], [sym("ne"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [
            sym("rb"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n]
          ],
          [sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
          [
            sym("eff"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u<"), sym("mcap"), sym("nsz")]],
              sym("mcap"),
              sym("nsz")
            ]
          ]
        ],
        [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("ret"), sym("ne")]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("rb"), 0n], [sym("!="), sym("ns"), sym("rb")]],
          [
            sym("ret"),
            [
              sym("if"),
              [
                sym("and"),
                [sym(">"), sym("mcap"), 0n],
                [sym("u>"), [sym("-"), sym("ne"), sym("ns")], sym("mcap")]
              ],
              [sym("+"), sym("ns"), sym("mcap")],
              sym("ne")
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("se"), sym("i64"), [sym("+"), sym("ns"), sym("eff")]]],
          [sym("ret"), [sym("if"), [sym("u<"), sym("se"), sym("ne")], sym("se"), sym("ne")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_shrink",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n], [sym("ret")]],
      [
        sym("let*"),
        [
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [sym("se"), sym("i64"), [sym("call"), "rt_w1s_nursery_soft_end", sym("ns"), sym("ne")]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("u<"), sym("se"), sym("ne")],
            [sym("u<="), [sym("hp-get")], sym("se")],
            [sym("=="), [sym("hl-get")], sym("ne")]
          ],
          [sym("progn"), [sym("tc-store"), sym("nursery-end"), sym("se")], [sym("hl-set"), sym("se")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_unmap",
      [[sym("ns"), sym("i64")], [sym("ne"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("rbp_a"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]]],
          [sym("rep_a"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_end"]]],
          [sym("rb"), sym("i64"), [sym("load-acq"), sym("i64"), sym("rbp_a"), 0n]],
          [sym("re"), sym("i64"), [sym("load-acq"), sym("i64"), sym("rep_a"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("rb"), 0n],
            [sym("=="), sym("ns"), sym("rb")],
            [sym("u>"), sym("re"), sym("rb")]
          ],
          [
            sym("progn"),
            [sym("store-rel"), sym("i64"), sym("rbp_a"), 0n, 0n],
            [sym("store-rel"), sym("i64"), sym("rep_a"), 0n, 0n],
            [sym("sys-void"), sym("munmap"), sym("rb"), [sym("-"), sym("re"), sym("rb")]]
          ],
          [sym("sys-void"), sym("munmap"), sym("ns"), [sym("-"), sym("ne"), sym("ns")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_arena_do_reset",
      [[sym("tc"), sym("i64")], [sym("saved_hp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n], 0n],
        [sym("call-void"), "rt_w1s_fut_weak_sweep", sym("tc"), sym("saved_hp"), [sym("hp-get")], 0n, 0n, 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("mode"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("mode"), 2n],
          [
            sym("progn"),
            [sym("hp-set"), sym("saved_hp")],
            [sym("call-void"), "rt_w1s_nursery_shrink"],
            [sym("ret")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
            [
              sym("sbhp"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), sym("cur_hp"), sym("sbhp")],
            [
              sym("let"),
              [
                [sym("recl"), sym("i64"), [sym("-"), sym("cur_hp"), sym("sbhp")]],
                [
                  sym("mlft"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("u>"), sym("recl"), sym("mlft")],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n, 0n],
                  [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                  [sym("ret")]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]],
                0n,
                [sym("-"), sym("mlft"), sym("recl")]
              ]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("saved_hp")],
          [sym("hp-set"), sym("saved_hp")],
          [
            sym("let*"),
            [
              [
                sym("sb_hl"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n]
              ],
              [
                sym("mlft2"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
              ],
              [
                sym("avail"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("u>="), sym("sb_hl"), sym("saved_hp")],
                  [sym("-"), sym("sb_hl"), sym("saved_hp")],
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u<"), sym("mlft2"), sym("avail")],
              [sym("hl-set"), [sym("+"), sym("saved_hp"), sym("mlft2")]],
              [sym("hl-set"), sym("sb_hl")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_old_try_init",
      [[sym("isz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]]],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("isz"), sym("mcap")]],
          [sym("ret"), 0n]
        ]
      ],
      [
        sym("let"),
        [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("isz"), 3n, 34n, -1n, 0n]]],
        [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
        [sym("call-void"), "rt_w1s_thp_hint", sym("m"), sym("isz"), 2097152n],
        [sym("tc-store"), sym("old-start"), sym("m")],
        [sym("tc-store"), sym("old-bump"), sym("m")],
        [sym("tc-store"), sym("old-end"), [sym("+"), sym("m"), sym("isz")]],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 184n]],
          0n,
          0n
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("semi-size")], 0n],
          [sym("tc-store"), sym("semi-size"), sym("isz")]
        ],
        [sym("ret"), 1n]
      ]
    ]
  ];
}

/** Part 4 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_old_alloc",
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
        sym("let*"),
        [
          [
            sym("sz"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("nbytes"), 0n], 8n, [sym("and"), [sym("+"), sym("nbytes"), 7n], -8n]]
          ],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("sz"), sym("mcap")]],
          [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("os"), 0n],
          [
            sym("let*"),
            [
              [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
              [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("alt_s"), 1n], 0n],
              [sym("call-void"), "rt_w1s_ring_leave", 0n, 0n],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("alt_s"), 0n], [sym("u>"), sym("alt_e"), sym("alt_s")]],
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
              [
                [
                  sym("isz"),
                  sym("i64"),
                  [sym("call"), "rt_w1s_old_init_sz", sym("sz"), [sym("tc-load"), sym("nursery-size")]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1s_old_try_init", sym("isz")], 0n],
                [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
            [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
            [
              sym("soft_oe"),
              sym("i64"),
              [
                sym("call"),
                "rt_w1s_old_soft_oe",
                [sym("tc-load"), sym("base")],
                [sym("tc-load"), sym("old-start")],
                sym("oe"),
                sym("ob"),
                sym("sz")
              ]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), [sym("+"), sym("ob"), sym("sz")], sym("soft_oe")],
            [
              sym("let"),
              [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
                [
                  sym("let"),
                  [
                    [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                    [
                      sym("sbhp"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u>"), sym("cur_hp"), sym("sbhp")],
                    [
                      sym("let"),
                      [
                        [sym("used"), sym("i64"), [sym("-"), sym("cur_hp"), sym("sbhp")]],
                        [
                          sym("mlft"),
                          sym("i64"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("u>"), sym("used"), sym("mlft")],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n, 0n],
                          [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                          [sym("ret"), 0n]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]],
                        0n,
                        [sym("-"), sym("mlft"), sym("used")]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("cur_hp")]
                    ]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("orig_hl"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n]
                      ]
                    ],
                    [sym("if"), [sym("!="), sym("orig_hl"), 0n], [sym("hl-set"), sym("orig_hl")]]
                  ]
                ]
              ],
              [sym("tc-store"), sym("is-major"), sym("sz")],
              [sym("call-void"), "rt_gc_entry"],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
                [
                  sym("let*"),
                  [
                    [sym("nhp"), sym("i64"), [sym("hp-get")]],
                    [sym("nhl"), sym("i64"), [sym("hl-get")]],
                    [
                      sym("mlft2"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                    ],
                    [
                      sym("avail2"),
                      sym("i64"),
                      [sym("if"), [sym("u>="), sym("nhl"), sym("nhp")], [sym("-"), sym("nhl"), sym("nhp")], 0n]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n, sym("nhl")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("nhp")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, sym("nhp")],
                  [
                    sym("if"),
                    [sym("u<"), sym("mlft2"), sym("avail2")],
                    [sym("hl-set"), [sym("+"), sym("nhp"), sym("mlft2")]]
                  ]
                ]
              ],
              [sym("set!"), sym("ob"), [sym("tc-load"), sym("old-bump")]],
              [sym("set!"), sym("oe"), [sym("tc-load"), sym("old-end")]],
              [
                sym("if"),
                [sym("u>"), [sym("+"), sym("ob"), sym("sz")], sym("oe")],
                [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
              ]
            ]
          ],
          [sym("tc-store"), sym("old-bump"), [sym("+"), sym("ob"), sym("sz")]],
          [
            sym("tc-store"),
            sym("gc-bytes-alloc"),
            [sym("+"), [sym("tc-load"), sym("gc-bytes-alloc")], sym("sz")]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1n], 0n],
            [sym("memset"), [sym("i64->ptr"), sym("ob")], [sym("trunc"), sym("i8"), 0n], sym("sz")]
          ],
          [sym("ret"), sym("ob")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_arena_evac_copy",
      [[sym("v"), sym("i64")], [sym("a_s"), sym("i64")], [sym("a_e"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("v"), 7n]]],
        [sym("if"), [sym("u>="), [sym("-"), sym("tg"), 1n], 6n], [sym("ret"), sym("v")]],
        [
          sym("let"),
          [[sym("obj"), sym("i64"), [sym("-"), sym("v"), sym("tg")]]],
          [
            sym("if"),
            [sym("u>="), [sym("-"), sym("obj"), sym("a_s")], [sym("-"), sym("a_e"), sym("a_s")]],
            [sym("ret"), sym("v")]
          ],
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
                [sym("dst"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]]
              ],
              [sym("tc-store"), sym("old-bump"), [sym("+"), sym("dst"), sym("totb")]],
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
                  [sym("u>="), sym("totb"), 56n],
                  [
                    sym("let"),
                    [[sym("end"), sym("i64"), [sym("-"), sym("totb"), 32n]], [sym("off"), sym("i64"), 8n]],
                    [
                      sym("while"),
                      [sym("<"), sym("off"), sym("end")],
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
                      [sym("set!"), sym("off"), [sym("+"), sym("off"), 32n]]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      sym("end"),
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), sym("end")]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      [sym("+"), sym("end"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), [sym("+"), sym("end"), 16n]]
                    ]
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
        ]
      ]
    ]
  ];
}

/** Part 5 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_arena_evac_val",
      [[sym("v_i"), sym("i64")], [sym("a_s"), sym("i64")], [sym("a_e"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("ob0"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
          [
            sym("root_i"),
            sym("i64"),
            [sym("call"), "rt_w1s_arena_evac_copy", sym("v_i"), sym("a_s"), sym("a_e")]
          ],
          [sym("asz"), sym("i64"), [sym("-"), sym("a_e"), sym("a_s")]],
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
          [sym("scan"), sym("i64"), sym("ob0")],
          [sym("to_p"), sym("i64"), [sym("tc-load"), sym("old-bump")]]
        ],
        [
          sym("while"),
          [sym("u<"), sym("scan"), sym("to_p")],
          [
            sym("let*"),
            [
              [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0n]],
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
                [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 8n]],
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
                  [sym("=="), sym("sub"), 232n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 16n]],
                    [sym("set!"), sym("se"), [sym("+"), sym("scan"), sym("totb")]]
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
                      [sym("=="), sym("sub"), 168n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("sb"), [sym("+"), sym("scan"), 16n]],
                        [sym("set!"), sym("se"), [sym("+"), sym("scan"), 24n]]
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
              ]
            ],
            [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]],
            [
              sym("while"),
              [sym("u<"), sym("sb"), sym("se")],
              [
                sym("let*"),
                [
                  [sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n]],
                  [sym("tg"), sym("i64"), [sym("and"), sym("ov"), 7n]]
                ],
                [
                  sym("if"),
                  [sym("u<"), [sym("-"), sym("tg"), 1n], 6n],
                  [
                    sym("let"),
                    [[sym("obj"), sym("i64"), [sym("-"), sym("ov"), sym("tg")]]],
                    [
                      sym("if"),
                      [sym("u<"), [sym("-"), sym("obj"), sym("a_s")], sym("asz")],
                      [
                        sym("let*"),
                        [
                          [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
                          [sym("chdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]]
                        ],
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), sym("chdr"), 1n], 0n],
                          [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("sb")],
                            0n,
                            [sym("or"), [sym("-"), sym("chdr"), 1n], sym("tg")]
                          ],
                          [
                            sym("let"),
                            [
                              [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("to_p")]],
                              [sym("ctot"), sym("i64"), [sym("shr"), sym("chdr"), 8n]]
                            ],
                            [sym("store"), sym("i64"), sym("dp"), 0n, sym("chdr")],
                            [
                              sym("if"),
                              [sym("=="), sym("ctot"), 24n],
                              [
                                sym("vstore"),
                                [sym("vec"), sym("i8"), 16n],
                                sym("dp"),
                                8n,
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), 8n]
                              ],
                              [
                                sym("if"),
                                [sym("u>="), sym("ctot"), 56n],
                                [
                                  sym("let"),
                                  [[sym("end"), sym("i64"), [sym("-"), sym("ctot"), 32n]], [sym("off"), sym("i64"), 8n]],
                                  [
                                    sym("while"),
                                    [sym("<"), sym("off"), sym("end")],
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
                                    [sym("set!"), sym("off"), [sym("+"), sym("off"), 32n]]
                                  ],
                                  [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16n],
                                    sym("dp"),
                                    sym("end"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), sym("end")]
                                  ],
                                  [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16n],
                                    sym("dp"),
                                    [sym("+"), sym("end"), 16n],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("op"), [sym("+"), sym("end"), 16n]]
                                  ]
                                ],
                                [
                                  sym("if"),
                                  [sym("=="), sym("ctot"), 32n],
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
                                    [sym("=="), sym("ctot"), 40n],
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
                                      [sym("=="), sym("ctot"), 48n],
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
                                        [sym("=="), sym("ctot"), 16n],
                                        [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]]
                                      ]
                                    ]
                                  ]
                                ]
                              ]
                            ],
                            [sym("store"), sym("i64"), sym("op"), 0n, [sym("or"), sym("to_p"), 1n]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, [sym("or"), sym("to_p"), sym("tg")]],
                            [sym("set!"), sym("to_p"), [sym("+"), sym("to_p"), sym("ctot")]]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")],
                        [
                          sym("progn"),
                          [
                            sym("if"),
                            [
                              sym("or"),
                              [sym("=="), [sym("tc-load"), sym("remset-buf")], 0n],
                              [sym(">="), [sym("tc-load"), sym("remset-count")], [sym("tc-load"), sym("remset-cap")]]
                            ],
                            [
                              sym("if"),
                              [sym("=="), [sym("call"), "rt_w1s_rem_try_grow"], 0n],
                              [
                                sym("progn"),
                                [
                                  sym("call-void"),
                                  "rt_w1s_arena_evac_abort",
                                  sym("v_i"),
                                  sym("ob0"),
                                  sym("to_p"),
                                  sym("a_s"),
                                  sym("asz")
                                ],
                                [sym("ret"), sym("root_i")]
                              ]
                            ]
                          ],
                          [sym("call-void"), "rt_rem_slot", sym("sb"), sym("ov")]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("sb"), [sym("+"), sym("sb"), 8n]]
            ]
          ]
        ],
        [sym("tc-store"), sym("old-bump"), sym("to_p")],
        [
          sym("let"),
          [[sym("evac_bytes"), sym("i64"), [sym("-"), sym("to_p"), sym("ob0")]]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("let*"),
              [
                [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                [
                  sym("sbhp"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                ],
                [
                  sym("used"),
                  sym("i64"),
                  [sym("if"), [sym("u>"), sym("cur_hp"), sym("sbhp")], [sym("-"), sym("cur_hp"), sym("sbhp")], 0n]
                ],
                [
                  sym("charge"),
                  sym("i64"),
                  [sym("if"), [sym("u>"), sym("evac_bytes"), sym("used")], sym("evac_bytes"), sym("used")]
                ],
                [
                  sym("mlft"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("u>"), sym("charge"), sym("mlft")],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n, 0n],
                  [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                  [sym("ret"), sym("root_i")]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]],
                0n,
                [sym("-"), sym("mlft"), sym("charge")]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("cur_hp")]
            ]
          ]
        ],
        [sym("call-void"), "rt_w1s_arena_do_reset", sym("tc"), sym("a_s")],
        [sym("ret"), sym("root_i")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_evac_slots",
      [[sym("p"), sym("i64")], [sym("hdr"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]],
        [
          sym("if"),
          [sym("=="), sym("sub"), 8n],
          [sym("ret"), [sym("+"), sym("p"), 8n], [sym("+"), sym("p"), 24n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("sub"), 232n], [sym("=="), sym("sub"), 32n]],
          [
            sym("ret"),
            [sym("+"), sym("p"), [sym("if"), [sym("=="), sym("sub"), 32n], 32n, 16n]],
            [sym("+"), sym("p"), [sym("shr"), sym("hdr"), 8n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 104n],
          [
            sym("ret"),
            [sym("+"), sym("p"), 16n],
            [
              sym("+"),
              [sym("+"), sym("p"), 16n],
              [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n], 3n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 168n],
          [sym("ret"), [sym("+"), sym("p"), 16n], [sym("+"), sym("p"), 24n]]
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
          [sym("ret"), [sym("+"), sym("p"), 8n], [sym("+"), sym("p"), 16n]]
        ],
        [sym("ret"), sym("p"), sym("p")]
      ]
    ]
  ];
}

/** Part 6 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_evac_unfwd",
      [[sym("w"), sym("i64")], [sym("a_s"), sym("i64")], [sym("asz"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [sym("if"), [sym("u>="), [sym("-"), sym("tg"), 1n], 6n], [sym("ret")]],
        [
          sym("let"),
          [[sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]]],
          [sym("if"), [sym("u>="), [sym("-"), sym("obj"), sym("a_s")], sym("asz")], [sym("ret")]],
          [
            sym("let"),
            [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
            [sym("if"), [sym("=="), [sym("and"), sym("h"), 1n], 0n], [sym("ret")]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("obj")],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("h"), 1n]], 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("h"), 1n]], 0n, sym("obj")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_arena_evac_abort",
      [
        [sym("v_i"), sym("i64")],
        [sym("ob0"), sym("i64")],
        [sym("to_p"), sym("i64")],
        [sym("a_s"), sym("i64")],
        [sym("asz"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_w1s_evac_unfwd", sym("v_i"), sym("a_s"), sym("asz")],
      [
        sym("let"),
        [[sym("scan"), sym("i64"), sym("ob0")]],
        [
          sym("while"),
          [sym("u<"), sym("scan"), sym("to_p")],
          [
            sym("let"),
            [[sym("o"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0n]]],
            [sym("if"), [sym("u>="), [sym("-"), sym("o"), sym("a_s")], sym("asz")], [sym("break")]],
            [
              sym("let"),
              [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o")], 0n]]],
              [
                sym("let-mv"),
                [[sym("sb"), sym("i64")], [sym("se"), sym("i64")]],
                [sym("call"), "rt_w1s_evac_slots", sym("o"), sym("hdr")],
                [
                  sym("let"),
                  [[sym("sp"), sym("i64"), sym("sb")]],
                  [
                    sym("while"),
                    [sym("u<"), sym("sp"), sym("se")],
                    [
                      sym("call-void"),
                      "rt_w1s_evac_unfwd",
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n],
                      sym("a_s"),
                      sym("asz")
                    ],
                    [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 8n]]
                  ]
                ]
              ],
              [sym("set!"), sym("scan"), [sym("+"), sym("scan"), [sym("shr"), sym("hdr"), 8n]]]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [sym("cnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
          [sym("rbuf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]]
        ],
        [
          sym("while"),
          [
            sym("and"),
            [sym(">"), sym("cnt"), 0n],
            [
              sym("u<"),
              [
                sym("-"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rbuf")], [sym("-"), sym("cnt"), 1n], 8n, 0n],
                sym("ob0")
              ],
              [sym("-"), sym("to_p"), sym("ob0")]
            ]
          ],
          [sym("set!"), sym("cnt"), [sym("-"), sym("cnt"), 1n]]
        ],
        [sym("tc-store"), sym("remset-count"), sym("cnt")]
      ],
      [
        sym("if"),
        [sym("u>"), sym("to_p"), sym("ob0")],
        [
          sym("memset"),
          [sym("i64->ptr"), sym("ob0")],
          [sym("trunc"), sym("i8"), 0n],
          [sym("-"), sym("to_p"), sym("ob0")]
        ]
      ],
      [sym("tc-store"), sym("old-bump"), sym("ob0")],
      [sym("tailcall"), "rt_gc_oom"]
    ],
    [
      sym("routine"),
      "rt_w1s_remset_ptr_obj_p",
      [[sym("from"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("rcnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
          [sym("rbuf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
          [sym("ri"), sym("i64"), sym("from")],
          [sym("wi"), sym("i64"), sym("from")],
          [sym("found"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("rbuf"), 0n], [sym(">="), sym("from"), sym("rcnt")]],
          [sym("ret"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("ri"), sym("rcnt")],
          [
            sym("let"),
            [
              [
                sym("e"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rbuf")], sym("ri"), 8n, 0n]
              ],
              [sym("keep"), sym("i64"), 1n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("e"), 1n], 0n],
              [
                sym("let*"),
                [
                  [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("e"), 1n]], 0n]],
                  [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("hdr"), 1n], 0n],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("sub"), 8n],
                      [sym("=="), sym("sub"), 24n],
                      [sym("=="), sym("sub"), 32n],
                      [sym("=="), sym("sub"), 40n],
                      [sym("=="), sym("sub"), 64n],
                      [sym("=="), sym("sub"), 104n],
                      [sym("=="), sym("sub"), 120n],
                      [sym("=="), sym("sub"), 152n],
                      [sym("=="), sym("sub"), 168n],
                      [sym("=="), sym("sub"), 176n],
                      [sym("=="), sym("sub"), 200n],
                      [sym("=="), sym("sub"), 232n]
                    ],
                    [sym("set!"), sym("found"), 1n],
                    [sym("set!"), sym("keep"), 0n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("keep"), 0n],
              [
                sym("progn"),
                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("rbuf")], sym("wi"), 8n, 0n, sym("e")],
                [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 1n]]
              ]
            ]
          ],
          [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1n]]
        ],
        [sym("tc-store"), sym("remset-count"), sym("wi")],
        [sym("ret"), sym("found")]
      ]
    ],
    [
      sym("routine"),
      "rt_arena_exit_mv",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
        [sym("if"), [sym("=="), sym("depth"), 0n], [sym("ret")]],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("new_depth"), sym("i64"), [sym("-"), sym("depth"), 1n]],
            [sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424n]],
            [
              sym("new_abase"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("new_depth"), 0n],
                0n,
                [
                  sym("load"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("arr"), [sym("shl"), [sym("-"), sym("new_depth"), 1n], 5n]]],
                  0n
                ]
              ]
            ]
          ],
          [sym("tc-store"), sym("arena-depth"), sym("new_depth")],
          [sym("tc-store"), sym("arena-base"), sym("new_abase")],
          [
            sym("if"),
            [sym(">"), sym("new_depth"), 0n],
            [
              sym("let"),
              [
                [
                  sym("outer"),
                  sym("i64"),
                  [sym("+"), sym("arr"), [sym("shl"), [sym("-"), sym("new_depth"), 1n], 5n]]
                ]
              ],
              [
                sym("tc-store"),
                sym("arena-epoch"),
                [
                  sym("loadx"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                  sym("new_depth"),
                  8n,
                  0n
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("outer")],
                16n,
                [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("outer")], 16n], 1n]
              ],
              [sym("ret")]
            ],
            [sym("tailcall"), "rt_w1s_nursery_shrink"]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_arena_reset_ret",
      [[sym("v"), sym("val")], [sym("tc"), sym("i64")], [sym("saved_hp"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_arena_do_reset", sym("tc"), sym("saved_hp")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
          [
            sym("!="),
            [
              sym("and"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n],
              4611686018427387904n
            ],
            0n
          ]
        ],
        [sym("tailcall"), "rt_w1s_arena_shrink_ret", sym("v")]
      ],
      [sym("ret"), sym("v")]
    ]
  ];
}

/** Part 7 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_arena_exit_evac",
      [
        [sym("v"), sym("val")],
        [sym("saved_hp"), sym("i64")],
        [sym("cur_hp"), sym("i64")],
        [sym("new_depth"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424n]],
          [sym("max_need"), sym("i64"), [sym("-"), sym("cur_hp"), sym("saved_hp")]],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("os"), 0n],
          [
            sym("let*"),
            [
              [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
              [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("alt_s"), 1n], 0n],
              [sym("call-void"), "rt_w1s_ring_leave", 0n, 0n],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("alt_s"), 0n], [sym("u>"), sym("alt_e"), sym("alt_s")]],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]],
                  [sym("tc-store"), sym("old-alt-start"), 0n],
                  [sym("tc-store"), sym("old-alt-end"), 0n]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("init_need"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("max_need"), sym("mcap")]],
                    sym("mcap"),
                    sym("max_need")
                  ]
                ],
                [
                  sym("isz"),
                  sym("i64"),
                  [sym("call"), "rt_w1s_old_init_sz", sym("init_need"), [sym("tc-load"), sym("nursery-size")]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1s_old_try_init", sym("isz")], 0n],
                [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), sym("v")]]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("os2"), sym("i64"), [sym("tc-load"), sym("old-start")]],
            [sym("oe2"), sym("i64"), [sym("tc-load"), sym("old-end")]],
            [
              sym("lim_oe"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">"), sym("mcap"), 0n],
                  [sym("u>"), [sym("-"), sym("oe2"), sym("os2")], sym("mcap")]
                ],
                [sym("+"), sym("os2"), sym("mcap")],
                sym("oe2")
              ]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), [sym("+"), [sym("tc-load"), sym("old-bump")], sym("max_need")], sym("lim_oe")],
            [
              sym("let"),
              [[sym("kept"), sym("val"), sym("v")]],
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [
                  sym("let"),
                  [
                    [
                      sym("sbhp"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u>"), sym("cur_hp"), sym("sbhp")],
                    [
                      sym("let"),
                      [
                        [sym("recl"), sym("i64"), [sym("-"), sym("cur_hp"), sym("sbhp")]],
                        [
                          sym("mlft"),
                          sym("i64"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("u>"), sym("recl"), sym("mlft")],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n, 0n],
                          [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                          [sym("ret"), sym("kept")]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]],
                        0n,
                        [sym("-"), sym("mlft"), sym("recl")]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("cur_hp")]
                    ]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("orig_hl"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n]
                      ]
                    ],
                    [sym("if"), [sym("!="), sym("orig_hl"), 0n], [sym("hl-set"), sym("orig_hl")]]
                  ]
                ]
              ],
              [sym("tc-store"), sym("is-major"), 1n],
              [sym("call-void"), "rt_gc_entry"],
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [
                  sym("let*"),
                  [
                    [sym("nhp"), sym("i64"), [sym("hp-get")]],
                    [sym("nhl"), sym("i64"), [sym("hl-get")]],
                    [
                      sym("mlft2"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                    ],
                    [
                      sym("avail2"),
                      sym("i64"),
                      [sym("if"), [sym("u>="), sym("nhl"), sym("nhp")], [sym("-"), sym("nhl"), sym("nhp")], 0n]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n, sym("nhl")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("nhp")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, sym("nhp")],
                  [
                    sym("if"),
                    [sym("u<"), sym("mlft2"), sym("avail2")],
                    [sym("hl-set"), [sym("+"), sym("nhp"), sym("mlft2")]]
                  ]
                ]
              ],
              [sym("ret"), sym("kept")]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("evac_v"),
                sym("i64"),
                [sym("call"), "rt_w1s_arena_evac_val", [sym("val->i64"), sym("v")], sym("saved_hp"), sym("cur_hp")]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("new_depth"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("outer"),
                    sym("i64"),
                    [sym("+"), sym("arr"), [sym("shl"), [sym("-"), sym("new_depth"), 1n], 5n]]
                  ]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("outer")],
                  16n,
                  [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("outer")], 16n], 1n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                  [
                    sym("!="),
                    [
                      sym("and"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n],
                      4611686018427387904n
                    ],
                    0n
                  ]
                ],
                [sym("tailcall"), "rt_w1s_arena_shrink_ret", [sym("i64->val"), sym("evac_v")]]
              ]
            ],
            [sym("ret"), [sym("i64->val"), sym("evac_v")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_arena_exit_remchk",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("new_depth"), sym("i64"), [sym("-"), sym("depth"), 1n]],
          [sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424n]],
          [sym("ent"), sym("i64"), [sym("+"), sym("arr"), [sym("shl"), sym("new_depth"), 5n]]],
          [sym("saved_hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 0n]],
          [sym("saved_ep"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 8n]],
          [sym("cur_hp"), sym("i64"), [sym("hp-get")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_w1s_remset_ptr_obj_p", [sym("shr"), sym("saved_ep"), 32n]], 0n],
          [sym("progn"), [sym("call-void"), "rt_arena_exit_mv"], [sym("ret"), sym("v")]]
        ],
        [
          sym("let"),
          [
            [
              sym("new_abase"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("new_depth"), 0n],
                0n,
                [
                  sym("load"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("arr"), [sym("shl"), [sym("-"), sym("new_depth"), 1n], 5n]]],
                  0n
                ]
              ]
            ]
          ],
          [sym("tc-store"), sym("arena-depth"), sym("new_depth")],
          [sym("tc-store"), sym("arena-base"), sym("new_abase")],
          [
            sym("if"),
            [sym(">"), sym("new_depth"), 0n],
            [
              sym("tc-store"),
              sym("arena-epoch"),
              [
                sym("loadx"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                sym("new_depth"),
                8n,
                0n
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
            [sym("tg"), sym("i64"), [sym("and"), sym("vw"), 7n]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<"), [sym("-"), sym("tg"), 1n], 6n],
              [
                sym("u<"),
                [sym("-"), [sym("-"), sym("vw"), sym("tg")], sym("saved_hp")],
                [sym("-"), sym("cur_hp"), sym("saved_hp")]
              ]
            ],
            [
              sym("tailcall"),
              "rt_w1s_arena_exit_evac",
              sym("v"),
              sym("saved_hp"),
              sym("cur_hp"),
              sym("new_depth")
            ]
          ]
        ],
        [sym("call-void"), "rt_w1s_arena_do_reset", sym("tc"), sym("saved_hp")],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("new_depth"), 0n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
            [
              sym("!="),
              [
                sym("and"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n],
                4611686018427387904n
              ],
              0n
            ]
          ],
          [sym("tailcall"), "rt_w1s_arena_shrink_ret", sym("v")]
        ],
        [sym("ret"), sym("v")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_arena_exit_dirty",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("new_depth"), sym("i64"), [sym("-"), sym("depth"), 1n]],
          [
            sym("ent"),
            sym("i64"),
            [sym("+"), [sym("+"), sym("tc"), 63424n], [sym("shl"), sym("new_depth"), 5n]]
          ]
        ],
        [sym("tc-store"), sym("arena-depth"), sym("new_depth")],
        [
          sym("if"),
          [sym(">"), sym("new_depth"), 0n],
          [
            sym("let"),
            [[sym("outer"), sym("i64"), [sym("-"), sym("ent"), 32n]]],
            [sym("tc-store"), sym("arena-base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("outer")], 0n]],
            [
              sym("tc-store"),
              sym("arena-epoch"),
              [
                sym("loadx"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                sym("new_depth"),
                8n,
                0n
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("outer")],
              16n,
              [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("outer")], 16n], 1n]
            ],
            [sym("ret"), sym("v")]
          ]
        ],
        [sym("tc-store"), sym("arena-base"), 0n],
        [
          sym("if"),
          [
            sym("or"),
            [
              sym("and"),
              [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("u<"),
                [sym("+"), [sym("tc-load"), sym("nursery-start")], [sym("tc-load"), sym("nursery-size")]],
                [sym("tc-load"), sym("nursery-end")]
              ]
            ],
            [
              sym("and"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
              [
                sym("!="),
                [
                  sym("and"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n],
                  4611686018427387904n
                ],
                0n
              ]
            ]
          ],
          [sym("tailcall"), "rt_w1s_arena_shrink_ret", sym("v")]
        ],
        [sym("ret"), sym("v")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_arena_shrink_ret",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_nursery_shrink"],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
            [
              sym("!="),
              [
                sym("and"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n],
                4611686018427387904n
              ],
              0n
            ],
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122904n]], 0n], 0n],
            [
              sym("or"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 0n],
              [sym("=="), [sym("tc-load"), sym("sandbox")], 3n]
            ]
          ],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000n]], 0n, -1n],
            [sym("call-void"), "rt_gc_entry"],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000n]], 0n, 0n]
          ]
        ]
      ],
      [sym("ret"), sym("v")]
    ]
  ];
}

/** Part 8 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_arena_exit",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
        [sym("if"), [sym("!="), sym("depth"), 1n], [sym("tailcall"), "rt_w1s_arena_exit_nest", sym("v")]],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("ent"), sym("i64"), [sym("+"), sym("tc"), 63424n]],
            [sym("flags"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("flags"), 1n], 0n],
            [sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
          ],
          [
            sym("if"),
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 8n], 4294967295n],
              [
                sym("and"),
                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                4294967295n
              ]
            ],
            [sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
          ],
          [
            sym("let"),
            [
              [sym("saved_hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 0n]],
              [sym("cur_hp"), sym("i64"), [sym("hp-get")]]
            ],
            [
              sym("if"),
              [sym("u<="), sym("cur_hp"), sym("saved_hp")],
              [sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
            ],
            [sym("tc-store"), sym("mv-roots"), 0n, [null]],
            [sym("tc-store"), sym("mv-roots"), 1n, [null]],
            [sym("tc-store"), sym("mv-roots"), 2n, [null]],
            [sym("tc-store"), sym("mv-roots"), 3n, [null]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("flags"), 2n], 0n],
              [sym("tailcall"), "rt_w1s_arena_exit_remchk", sym("v")]
            ],
            [
              sym("let"),
              [[sym("z"), sym("i64"), [sym("-"), sym("depth"), 1n]]],
              [sym("tc-store"), sym("arena-depth"), sym("z")],
              [sym("tc-store"), sym("arena-base"), sym("z")]
            ],
            [
              sym("let*"),
              [
                [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
                [sym("tg"), sym("i64"), [sym("and"), sym("vw"), 7n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u<"), [sym("-"), sym("tg"), 1n], 6n],
                  [
                    sym("u<"),
                    [sym("-"), [sym("-"), sym("vw"), sym("tg")], sym("saved_hp")],
                    [sym("-"), sym("cur_hp"), sym("saved_hp")]
                  ]
                ],
                [sym("tailcall"), "rt_w1s_arena_exit_evac", sym("v"), sym("saved_hp"), sym("cur_hp"), 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n], 0n],
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
              ],
              [sym("tailcall"), "rt_w1s_arena_reset_ret", sym("v"), sym("tc"), sym("saved_hp")]
            ],
            [sym("hp-set"), sym("saved_hp")],
            [
              sym("if"),
              [
                sym("or"),
                [
                  sym("u<"),
                  [sym("+"), [sym("tc-load"), sym("nursery-start")], [sym("tc-load"), sym("nursery-size")]],
                  [sym("tc-load"), sym("nursery-end")]
                ],
                [
                  sym("and"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                  [
                    sym("!="),
                    [
                      sym("and"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n],
                      4611686018427387904n
                    ],
                    0n
                  ]
                ]
              ],
              [sym("tailcall"), "rt_w1s_arena_shrink_ret", sym("v")]
            ],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_arena_exit_nest",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
        [sym("if"), [sym("=="), sym("depth"), 0n], [sym("ret"), sym("v")]],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("new_depth"), sym("i64"), [sym("-"), sym("depth"), 1n]],
            [
              sym("ent"),
              sym("i64"),
              [sym("+"), [sym("+"), sym("tc"), 63424n], [sym("shl"), sym("new_depth"), 5n]]
            ],
            [sym("flags"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("flags"), 1n], 0n],
            [sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
          ],
          [
            sym("if"),
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 8n], 4294967295n],
              [
                sym("and"),
                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                4294967295n
              ]
            ],
            [sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
          ],
          [
            sym("let"),
            [
              [sym("saved_hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 0n]],
              [sym("cur_hp"), sym("i64"), [sym("hp-get")]]
            ],
            [
              sym("if"),
              [sym("u<="), sym("cur_hp"), sym("saved_hp")],
              [sym("tailcall"), "rt_w1s_arena_exit_dirty", sym("v")]
            ],
            [sym("tc-store"), sym("mv-roots"), 0n, [null]],
            [sym("tc-store"), sym("mv-roots"), 1n, [null]],
            [sym("tc-store"), sym("mv-roots"), 2n, [null]],
            [sym("tc-store"), sym("mv-roots"), 3n, [null]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("flags"), 2n], 0n],
              [sym("tailcall"), "rt_w1s_arena_exit_remchk", sym("v")]
            ],
            [sym("tc-store"), sym("arena-depth"), sym("new_depth")],
            [
              sym("tc-store"),
              sym("arena-base"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ent"), 32n]], 0n]
            ],
            [
              sym("tc-store"),
              sym("arena-epoch"),
              [
                sym("loadx"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                sym("new_depth"),
                8n,
                0n
              ]
            ],
            [
              sym("let*"),
              [
                [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
                [sym("tg"), sym("i64"), [sym("and"), sym("vw"), 7n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u<"), [sym("-"), sym("tg"), 1n], 6n],
                  [
                    sym("u<"),
                    [sym("-"), [sym("-"), sym("vw"), sym("tg")], sym("saved_hp")],
                    [sym("-"), sym("cur_hp"), sym("saved_hp")]
                  ]
                ],
                [
                  sym("tailcall"),
                  "rt_w1s_arena_exit_evac",
                  sym("v"),
                  sym("saved_hp"),
                  sym("cur_hp"),
                  sym("new_depth")
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n], 0n],
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
              ],
              [sym("tailcall"), "rt_w1s_arena_reset_ret", sym("v"), sym("tc"), sym("saved_hp")]
            ],
            [sym("hp-set"), sym("saved_hp")],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Per-TC hold table: [capacity, length], dense [mapping | mark] words, then 2*capacity buckets.
 * Buckets are dense indices plus one, never addresses or owning references. Capacity is a power of two.
 */
// local
function xaAirRtW1sSbinRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_sbin_bytes",
      [[sym("cap"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("pgmask"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16383n, 4095n]]],
        [
          sym("ret"),
          [
            sym("and"),
            [sym("+"), [sym("+"), 16n, [sym("*"), sym("cap"), 24n]], sym("pgmask")],
            [sym("xor"), sym("pgmask"), -1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_sbin_slot",
      [[sym("tab"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]],
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), 16n]]],
          [sym("buckets"), sym("i64"), [sym("+"), [sym("+"), sym("tab"), 16n], [sym("shl"), sym("cap"), 3n]]],
          [sym("mask"), sym("i64"), [sym("-"), [sym("shl"), sym("cap"), 1n], 1n]],
          [
            sym("i"),
            sym("i64"),
            [
              sym("and"),
              [sym("shr"), [sym("*"), [sym("shr"), sym("m"), 12n], -7046029254386353131n], 32n],
              sym("mask")
            ]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let*"),
            [
              [sym("slot"), sym("i64"), [sym("+"), sym("buckets"), [sym("shl"), sym("i"), 3n]]],
              [sym("entry"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("entry"), 0n],
                [
                  sym("=="),
                  [sym("and"), [sym("loadx"), sym("i64"), sym("ep"), [sym("-"), sym("entry"), 1n], 8n, 0n], -2n],
                  sym("m")
                ]
              ],
              [sym("ret"), sym("slot")]
            ]
          ],
          [sym("set!"), sym("i"), [sym("and"), [sym("+"), sym("i"), 1n], sym("mask")]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_sbin_reindex",
      [[sym("tab"), sym("i64")], [sym("len"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]],
          [sym("ep"), sym("i64"), [sym("+"), sym("tab"), 16n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("memset"),
          [sym("i64->ptr"), [sym("+"), sym("ep"), [sym("shl"), sym("cap"), 3n]]],
          [sym("trunc"), sym("i8"), 0n],
          [sym("shl"), sym("cap"), 4n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("len")],
          [
            sym("let*"),
            [
              [
                sym("m"),
                sym("i64"),
                [sym("and"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("ep")], sym("i"), 8n, 0n], -2n]
              ],
              [sym("slot"), sym("i64"), [sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, [sym("+"), sym("i"), 1n]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_sbin_mark_in",
      [[sym("tab"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [sym("slot"), sym("i64"), [sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]],
          [sym("entry"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("entry"), 0n],
          [
            sym("storex"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tab"), 16n]],
            [sym("-"), sym("entry"), 1n],
            8n,
            0n,
            [sym("or"), sym("m"), 1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_sbin_mark",
      [[sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69648n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("tab"), 0n],
          [sym("call-void"), "rt_w1s_sbin_mark_in", sym("tab"), sym("m")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_sbin_sweep",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret")]],
        [
          sym("let*"),
          [
            [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
            [sym("ep"), sym("i64"), [sym("+"), sym("tab"), 16n]],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
            [
              sym("can_pool"),
              sym("b1"),
              [
                sym("and"),
                [sym("=="), [sym("call"), "rt_w1s_max_heap_cap"], 0n],
                [sym("!="), sym("sb"), 1n],
                [sym("!="), sym("sb"), 2n],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                [sym("u>="), [sym("tc-load"), sym("nursery-size")], 1048576n]
              ]
            ],
            [sym("i"), sym("i64"), 0n],
            [sym("w"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("len")],
            [
              sym("let"),
              [
                [
                  sym("marked"),
                  sym("i64"),
                  [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("ep")], sym("i"), 8n, 0n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("marked"), 1n], 0n],
                [
                  sym("progn"),
                  [
                    sym("storex"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("ep")],
                    sym("w"),
                    8n,
                    0n,
                    [sym("and"), sym("marked"), -2n]
                  ],
                  [sym("set!"), sym("w"), [sym("+"), sym("w"), 1n]]
                ],
                [
                  sym("if"),
                  sym("can_pool"),
                  [
                    sym("if"),
                    [sym("=="), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("marked")], 8n, -1n], 1n],
                    [
                      sym("call-void"),
                      "rt_w1s_slab_pool_put",
                      sym("marked"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("marked")], 0n]
                    ]
                  ],
                  [sym("call-void"), "rt_w1s_los_drop", sym("marked")]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("w"), 0n],
            [
              sym("let"),
              [
                [
                  sym("tbytes"),
                  sym("i64"),
                  [sym("call"), "rt_w1s_sbin_bytes", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n, 0n],
              [
                sym("impl"),
                [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("tab"), sym("tbytes")]],
                [sym("portable"), [sym("sys-void"), sym("munmap"), sym("tab"), sym("tbytes")]]
              ]
            ],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, sym("w")],
              [
                sym("if"),
                [sym("!="), sym("w"), sym("len")],
                [sym("call-void"), "rt_w1s_sbin_reindex", sym("tab"), sym("w")]
              ]
            ]
          ]
        ]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]], 0n, 0n]
    ]
  ];
}

/**
 * Bounded process-wide large-slab reuse pool (Part 1: TTAS lock, exact-size LIFO pop, and full drain).
 * Layout of rt_slab_pool (536 B): [0]=lock, [8]=cnt (0..32), [16]=total_bytes (<= 33816576), [24+16*i]={addr, bytes}.
 */
// local
function xaAirRtW1sSlabPoolPart1(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_slab_pool_lock",
      [[sym("p"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("linux-kernel"),
          [
            sym("while"),
            [sym("!="), [sym("xchg"), sym("i64"), sym("p"), 0n, 1n], 0n],
            [
              sym("let"),
              [[sym("s"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("!="), [sym("load-acq"), sym("i64"), sym("p"), 0n], 0n],
                [
                  sym("if"),
                  [sym("<"), sym("s"), 64n],
                  [sym("progn"), [sym("spin-hint")], [sym("set!"), sym("s"), [sym("+"), sym("s"), 1n]]],
                  [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("set!"), sym("s"), 0n]]
                ]
              ]
            ]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_slab_pool_get",
      [[sym("bytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("linux-kernel"),
          [
            sym("if"),
            [sym("or"), [sym("u<"), sym("bytes"), 262144n], [sym("u>"), sym("bytes"), 16793600n]],
            [sym("ret"), 0n]
          ],
          [
            sym("let"),
            [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_slab_pool"]]]],
            [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), sym("p"), 8n], 0n], [sym("ret"), 0n]],
            [
              sym("if"),
              [sym("!="), [sym("xchg"), sym("i64"), sym("p"), 0n, 1n], 0n],
              [sym("call-void"), "rt_w1s_slab_pool_lock", sym("p")]
            ],
            [
              sym("let*"),
              [
                [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 8n]],
                [sym("i"), sym("i64"), [sym("-"), sym("cnt"), 1n]],
                [sym("found"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym(">="), sym("i"), 0n],
                [
                  sym("let"),
                  [[sym("off"), sym("i64"), [sym("+"), 24n, [sym("shl"), sym("i"), 4n]]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), sym("p"), [sym("+"), sym("off"), 8n]], sym("bytes")],
                    [
                      sym("let"),
                      [[sym("last"), sym("i64"), [sym("-"), sym("cnt"), 1n]]],
                      [sym("set!"), sym("found"), [sym("load"), sym("i64"), sym("p"), sym("off")]],
                      [
                        sym("if"),
                        [sym("!="), sym("i"), sym("last")],
                        [
                          sym("let"),
                          [[sym("loff"), sym("i64"), [sym("+"), 24n, [sym("shl"), sym("last"), 4n]]]],
                          [sym("store"), sym("i64"), sym("p"), sym("off"), [sym("load"), sym("i64"), sym("p"), sym("loff")]],
                          [
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            [sym("+"), sym("off"), 8n],
                            [sym("load"), sym("i64"), sym("p"), [sym("+"), sym("loff"), 8n]]
                          ]
                        ]
                      ],
                      [
                        sym("let"),
                        [[sym("loff2"), sym("i64"), [sym("+"), 24n, [sym("shl"), sym("last"), 4n]]]],
                        [sym("store"), sym("i64"), sym("p"), sym("loff2"), 0n],
                        [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("loff2"), 8n], 0n]
                      ],
                      [sym("store"), sym("i64"), sym("p"), 8n, sym("last")],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("p"),
                        16n,
                        [sym("-"), [sym("load"), sym("i64"), sym("p"), 16n], sym("bytes")]
                      ],
                      [sym("break")]
                    ]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
              ],
              [sym("store-rel"), sym("i64"), sym("p"), 0n, 0n],
              [sym("ret"), sym("found")]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_slab_pool_drain",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("linux-kernel"),
          [
            sym("let"),
            [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_slab_pool"]]]],
            [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), sym("p"), 8n], 0n], [sym("ret")]],
            [
              sym("let"),
              [[sym("ev"), sym("ptr"), [sym("alloca"), 512n]], [sym("ev_n"), sym("i64"), 0n]],
              [
                sym("if"),
                [sym("!="), [sym("xchg"), sym("i64"), sym("p"), 0n, 1n], 0n],
                [sym("call-void"), "rt_w1s_slab_pool_lock", sym("p")]
              ],
              [
                sym("let"),
                [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 8n]], [sym("i"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("cnt")],
                  [
                    sym("let"),
                    [
                      [sym("off"), sym("i64"), [sym("+"), 24n, [sym("shl"), sym("i"), 4n]]],
                      [sym("eoff"), sym("i64"), [sym("shl"), sym("i"), 4n]]
                    ],
                    [sym("store"), sym("i64"), sym("ev"), sym("eoff"), [sym("load"), sym("i64"), sym("p"), sym("off")]],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("ev"),
                      [sym("+"), sym("eoff"), 8n],
                      [sym("load"), sym("i64"), sym("p"), [sym("+"), sym("off"), 8n]]
                    ],
                    [sym("store"), sym("i64"), sym("p"), sym("off"), 0n],
                    [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("off"), 8n], 0n]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("set!"), sym("ev_n"), sym("cnt")],
                [sym("store"), sym("i64"), sym("p"), 8n, 0n],
                [sym("store"), sym("i64"), sym("p"), 16n, 0n]
              ],
              [sym("store-rel"), sym("i64"), sym("p"), 0n, 0n],
              [
                sym("let"),
                [[sym("j"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), sym("ev_n")],
                  [
                    sym("let"),
                    [[sym("eoff"), sym("i64"), [sym("shl"), sym("j"), 4n]]],
                    [
                      sym("sys-void"),
                      sym("munmap"),
                      [sym("load"), sym("i64"), sym("ev"), sym("eoff")],
                      [sym("load"), sym("i64"), sym("ev"), [sym("+"), sym("eoff"), 8n]]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ]
              ]
            ]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ]
  ];
}

/** Bounded process-wide large-slab reuse pool (Part 2: metadata-scrubbing push with FIFO eviction outside the lock). */
// local
function xaAirRtW1sSlabPoolPart2(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_slab_pool_put",
      [[sym("m"), sym("i64")], [sym("bytes"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("linux-kernel"),
          [
            sym("let*"),
            [
              [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("m")]],
              [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 16n]],
              [
                sym("semi"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_semi_size"]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u>="), sym("bytes"), 262144n],
                [sym("u<="), sym("bytes"), 16793600n],
                [sym("or"), [sym("<="), sym("semi"), 0n], [sym("u>="), sym("semi"), 1048576n]],
                [sym("!="), [sym("and"), sym("hdr"), 4n], 0n]
              ],
              [
                sym("progn"),
                [
                  sym("let"),
                  [[sym("old_totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("u>="), sym("old_totb"), 16n],
                      [sym("u<="), sym("old_totb"), [sym("-"), sym("bytes"), 24n]]
                    ],
                    [sym("store"), sym("i64"), sym("mp"), [sym("+"), sym("old_totb"), 16n], 0n]
                  ]
                ],
                [sym("store"), sym("i64"), sym("mp"), 0n, 0n],
                [sym("store"), sym("i64"), sym("mp"), 8n, 0n],
                [sym("store"), sym("i64"), sym("mp"), 16n, 0n],
                [sym("store"), sym("i64"), sym("mp"), 24n, 0n],
                [
                  sym("let"),
                  [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_slab_pool"]]],
                    [sym("ev"), sym("ptr"), [sym("alloca"), 512n]],
                    [sym("ev_n"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("xchg"), sym("i64"), sym("p"), 0n, 1n], 0n],
                    [sym("call-void"), "rt_w1s_slab_pool_lock", sym("p")]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("old_cnt"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 8n]],
                      [sym("cnt"), sym("i64"), sym("old_cnt")],
                      [sym("tot"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 16n]],
                      [sym("drop"), sym("i64"), 0n]
                    ],
                    [
                      sym("while"),
                      [
                        sym("and"),
                        [sym("<"), sym("drop"), sym("cnt")],
                        [
                          sym("or"),
                          [sym(">="), [sym("-"), sym("cnt"), sym("drop")], 32n],
                          [sym("u>"), [sym("+"), sym("tot"), sym("bytes")], 33816576n]
                        ]
                      ],
                      [
                        sym("let*"),
                        [
                          [sym("doff"), sym("i64"), [sym("+"), 24n, [sym("shl"), sym("drop"), 4n]]],
                          [sym("ea"), sym("i64"), [sym("load"), sym("i64"), sym("p"), sym("doff")]],
                          [sym("eb"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("+"), sym("doff"), 8n]]],
                          [sym("eoff"), sym("i64"), [sym("shl"), sym("ev_n"), 4n]]
                        ],
                        [sym("store"), sym("i64"), sym("ev"), sym("eoff"), sym("ea")],
                        [sym("store"), sym("i64"), sym("ev"), [sym("+"), sym("eoff"), 8n], sym("eb")],
                        [sym("set!"), sym("tot"), [sym("-"), sym("tot"), sym("eb")]],
                        [sym("set!"), sym("ev_n"), [sym("+"), sym("ev_n"), 1n]],
                        [sym("set!"), sym("drop"), [sym("+"), sym("drop"), 1n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">"), sym("drop"), 0n],
                      [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("cnt"), sym("drop")]], [sym("k"), sym("i64"), 0n]],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), sym("rem")],
                          [
                            sym("let"),
                            [
                              [sym("src"), sym("i64"), [sym("+"), 24n, [sym("shl"), [sym("+"), sym("k"), sym("drop")], 4n]]],
                              [sym("dst"), sym("i64"), [sym("+"), 24n, [sym("shl"), sym("k"), 4n]]]
                            ],
                            [sym("store"), sym("i64"), sym("p"), sym("dst"), [sym("load"), sym("i64"), sym("p"), sym("src")]],
                            [
                              sym("store"),
                              sym("i64"),
                              sym("p"),
                              [sym("+"), sym("dst"), 8n],
                              [sym("load"), sym("i64"), sym("p"), [sym("+"), sym("src"), 8n]]
                            ]
                          ],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ],
                        [sym("set!"), sym("cnt"), sym("rem")]
                      ]
                    ],
                    [
                      sym("let"),
                      [[sym("woff"), sym("i64"), [sym("+"), 24n, [sym("shl"), sym("cnt"), 4n]]]],
                      [sym("store"), sym("i64"), sym("p"), sym("woff"), sym("m")],
                      [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("woff"), 8n], sym("bytes")]
                    ],
                    [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
                    [
                      sym("if"),
                      [sym(">"), sym("drop"), 0n],
                      [
                        sym("let"),
                        [[sym("z"), sym("i64"), sym("cnt")]],
                        [
                          sym("while"),
                          [sym("<"), sym("z"), sym("old_cnt")],
                          [
                            sym("let"),
                            [[sym("zoff"), sym("i64"), [sym("+"), 24n, [sym("shl"), sym("z"), 4n]]]],
                            [sym("store"), sym("i64"), sym("p"), sym("zoff"), 0n],
                            [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("zoff"), 8n], 0n]
                          ],
                          [sym("set!"), sym("z"), [sym("+"), sym("z"), 1n]]
                        ]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("p"), 8n, sym("cnt")],
                    [sym("store"), sym("i64"), sym("p"), 16n, [sym("+"), sym("tot"), sym("bytes")]]
                  ],
                  [sym("store-rel"), sym("i64"), sym("p"), 0n, 0n],
                  [
                    sym("let"),
                    [[sym("j"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("<"), sym("j"), sym("ev_n")],
                      [
                        sym("let"),
                        [[sym("eoff"), sym("i64"), [sym("shl"), sym("j"), 4n]]],
                        [
                          sym("sys-void"),
                          sym("munmap"),
                          [sym("load"), sym("i64"), sym("ev"), sym("eoff")],
                          [sym("load"), sym("i64"), sym("ev"), [sym("+"), sym("eoff"), 8n]]
                        ]
                      ],
                      [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                    ]
                  ],
                  [sym("ret")]
                ]
              ]
            ]
          ],
          [sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]
        ],
        [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
        [sym("portable"), [sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_slab_leaf_bytes",
      [[sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("u<="), sym("need"), 1064960n], [sym("ret"), 1064960n]],
      [sym("if"), [sym("u<="), sym("need"), 2113536n], [sym("ret"), 2113536n]],
      [sym("if"), [sym("u<="), sym("need"), 4210688n], [sym("ret"), 4210688n]],
      [sym("if"), [sym("u<="), sym("need"), 8404992n], [sym("ret"), 8404992n]],
      [sym("if"), [sym("u<="), sym("need"), 16793600n], [sym("ret"), 16793600n]],
      [sym("tailcall"), "rt_w1s_los_map_bytes", sym("need")]
    ],
    [
      sym("routine"),
      "rt_w1s_worker_slab_alloc",
      [[sym("totb"), sym("i64")], [sym("sub"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("linux-kernel"),
          [
            sym("let"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("tc-load"), sym("non-main")], 2n],
                [sym("u<"), sym("totb"), 1048576n],
                [sym("u>"), sym("totb"), 16777232n],
                [sym("!="), [sym("tc-load"), sym("arena-base")], 0n],
                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                [sym("=="), sym("sb"), 1n],
                [sym("=="), sym("sb"), 2n],
                [sym(">"), [sym("call"), "rt_w1s_max_heap_cap"], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                [sym("u<"), [sym("tc-load"), sym("nursery-size")], 1048576n],
                [
                  sym("u>="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n],
                  16777216n
                ]
              ],
              [sym("ret"), 0n, 0n]
            ],
            [
              sym("let*"),
              [
                [sym("bytes"), sym("i64"), [sym("call"), "rt_w1s_slab_leaf_bytes", [sym("+"), sym("totb"), 24n]]],
                [sym("cached"), sym("i64"), [sym("call"), "rt_w1s_slab_pool_get", sym("bytes")]],
                [sym("fresh"), sym("i64"), [sym("if"), [sym("!="), sym("cached"), 0n], 0n, 1n]],
                [
                  sym("m"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("!="), sym("cached"), 0n],
                    sym("cached"),
                    [sym("sys"), sym("mmap"), 0n, sym("bytes"), 3n, 34n, -1n, 0n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1s_slab_pool_drain"],
                  [sym("set!"), sym("m"), [sym("sys"), sym("mmap"), 0n, sym("bytes"), 3n, 34n, -1n, 0n]]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                [sym("ret"), 0n, 0n]
              ],
              [
                sym("let"),
                [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("m")]]],
                [sym("store"), sym("i64"), sym("mp"), 0n, sym("bytes")],
                [sym("store"), sym("i64"), sym("mp"), 8n, 1n],
                [
                  sym("store"),
                  sym("i64"),
                  sym("mp"),
                  16n,
                  [sym("or"), [sym("shl"), sym("totb"), 8n], [sym("or"), sym("sub"), 4n]]
                ],
                [sym("store"), sym("i64"), sym("mp"), 24n, sym("n")],
                [sym("store"), sym("i64"), sym("mp"), [sym("+"), sym("totb"), 16n], 0n],
                [
                  sym("if"),
                  [sym("=="), [sym("call"), "rt_w1s_los_reg", sym("tc"), sym("m"), sym("totb"), 0n], 0n],
                  [sym("progn"), [sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")], [sym("ret"), 0n, 0n]]
                ],
                [sym("ret"), [sym("+"), sym("m"), 16n], sym("fresh")]
              ]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), 0n, 0n]]
      ]
    ]
  ];
}

/**
 * Non-moving Large-Object Space (LOS) promotion helpers for pointer-free leaves (>= 256 KiB): slabs use the exact
 * xf-leaf layout ([bytes, refcnt, hdr|4, payload..., freeze_memo=0]) tracked in TC+69648 so major GC marks in O(1)
 * without copying, minor GC skips them, actor spawn/send shares them zero-copy, and actor/lib teardown frees them.
 */
// local
function xaAirRtW1sLosRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_los_map_bytes",
      [[sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("mask"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16383n, 4095n]]],
        [sym("ret"), [sym("and"), [sym("+"), sym("need"), sym("mask")], [sym("xor"), sym("mask"), -1n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_los_reg",
      [
        [sym("tc"), sym("i64")],
        [sym("m"), sym("i64")],
        [sym("totb"), sym("i64")],
        [sym("is_maj"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n]
          ],
          [
            sym("cap"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("tab"), 0n],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]
            ]
          ],
          [
            sym("len"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("tab"), 0n],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tab"), 0n], [sym(">="), sym("len"), sym("cap")]],
          [
            sym("let*"),
            [
              [
                sym("ncap"),
                sym("i64"),
                [sym("if"), [sym("=="), sym("cap"), 0n], 128n, [sym("shl"), sym("cap"), 1n]]
              ],
              [sym("tsz"), sym("i64"), [sym("call"), "rt_w1s_sbin_bytes", sym("ncap")]],
              [sym("ntab"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("tsz"), 3n, 34n, -1n, 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("ntab"), 0n], [sym("u>"), sym("ntab"), -4096n]],
              [sym("ret"), 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ntab")], 0n, sym("ncap")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ntab")], 8n, sym("len")],
            [
              sym("if"),
              [sym("!="), sym("tab"), 0n],
              [
                sym("progn"),
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), sym("ntab"), 16n]],
                  [sym("i64->ptr"), [sym("+"), sym("tab"), 16n]],
                  [sym("shl"), sym("len"), 3n]
                ],
                [sym("call-void"), "rt_w1s_sbin_reindex", sym("ntab"), sym("len")],
                [
                  sym("impl"),
                  [
                    sym("apple"),
                    [sym("call-void"), "rt_pal_munmap_raw", sym("tab"), [sym("call"), "rt_w1s_sbin_bytes", sym("cap")]]
                  ],
                  [
                    sym("portable"),
                    [sym("sys-void"), sym("munmap"), sym("tab"), [sym("call"), "rt_w1s_sbin_bytes", sym("cap")]]
                  ]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n, sym("ntab")],
            [sym("set!"), sym("tab"), sym("ntab")]
          ]
        ],
        [
          sym("let"),
          [[sym("slot"), sym("i64"), [sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]]],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n], 0n],
            [sym("ret"), 1n]
          ],
          [
            sym("storex"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tab"), 16n]],
            sym("len"),
            8n,
            0n,
            [sym("if"), [sym("!="), sym("is_maj"), 0n], [sym("or"), sym("m"), 1n], sym("m")]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, [sym("+"), sym("len"), 1n]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, [sym("+"), sym("len"), 1n]],
          [
            sym("if"),
            [sym("=="), sym("is_maj"), 0n],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]],
                0n,
                [
                  sym("+"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n],
                  sym("totb")
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]],
                0n,
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]], 0n], 1n]
              ]
            ]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_los_try_promote",
      [
        [sym("op_i"), sym("i64")],
        [sym("chdr"), sym("i64")],
        [sym("tg"), sym("i64")],
        [sym("is_maj"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("wasm32"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("is_maj"), 0n], [sym(">"), [sym("call"), "rt_w1s_max_heap_cap"], 0n]],
            [sym("ret"), 0n]
          ],
          [
            sym("let*"),
            [
              [sym("sub"), sym("i64"), [sym("and"), sym("chdr"), 248n]],
              [sym("totb"), sym("i64"), [sym("shr"), sym("chdr"), 8n]],
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("chdr"), 7n], 0n],
                [sym("u<"), sym("totb"), 262144n],
                [sym("u>"), sym("totb"), 536870912n],
                [sym("=="), sym("sb"), 1n],
                [sym("=="), sym("sb"), 2n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122904n]], 0n], 0n]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                [sym("or"), [sym("=="), sym("sub"), 56n], [sym("=="), sym("sub"), 136n]]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [
                sym("not"),
                [
                  sym("or"),
                  [sym("and"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("sub"), 16n]],
                  [
                    sym("and"),
                    [sym("=="), sym("tg"), 5n],
                    [
                      sym("or"),
                      [sym("=="), sym("sub"), 56n],
                      [sym("=="), sym("sub"), 88n],
                      [sym("=="), sym("sub"), 136n],
                      [sym("=="), sym("sub"), 184n],
                      [sym("=="), sym("sub"), 248n]
                    ]
                  ]
                ]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("let*"),
              [
                [sym("bytes"), sym("i64"), [sym("call"), "rt_w1s_los_map_bytes", [sym("+"), sym("totb"), 24n]]],
                [sym("cached"), sym("i64"), [sym("call"), "rt_w1s_slab_pool_get", sym("bytes")]],
                [
                  sym("m"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("!="), sym("cached"), 0n],
                    sym("cached"),
                    [sym("sys"), sym("mmap"), 0n, sym("bytes"), 3n, 34n, -1n, 0n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1s_slab_pool_drain"],
                  [sym("set!"), sym("m"), [sym("sys"), sym("mmap"), 0n, sym("bytes"), 3n, 34n, -1n, 0n]]
                ]
              ],
              [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1s_los_reg", sym("tc"), sym("m"), sym("totb"), 1n], 0n],
                [
                  sym("progn"),
                  [
                    sym("impl"),
                    [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
                    [sym("portable"), [sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
                  ],
                  [sym("ret"), 0n]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("m")]],
                  [sym("nobj"), sym("i64"), [sym("+"), sym("m"), 16n]]
                ],
                [sym("store"), sym("i64"), sym("mp"), 0n, sym("bytes")],
                [sym("store"), sym("i64"), sym("mp"), 8n, 1n],
                [sym("store"), sym("i64"), sym("mp"), 16n, [sym("or"), sym("chdr"), 4n]],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), sym("m"), 24n]],
                  [sym("i64->ptr"), [sym("+"), sym("op_i"), 8n]],
                  [sym("-"), sym("totb"), 8n]
                ],
                [sym("store"), sym("i64"), sym("mp"), [sym("+"), sym("totb"), 16n], 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 0n, [sym("or"), sym("nobj"), 1n]],
                [sym("ret"), [sym("or"), sym("nobj"), sym("tg")]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_los_drop",
      [[sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [sym("!="), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, -1n], 1n],
        [sym("ret")]
      ],
      [
        sym("let"),
        [[sym("bytes"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 0n]]],
        [
          sym("impl"),
          [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
          [sym("portable"), [sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_los_release_all_tc",
      [[sym("tc"), sym("i64")], [sym("unmap_tab"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]], 0n, 0n],
      [
        sym("let"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]],
            [sym("ep"), sym("i64"), [sym("+"), sym("tab"), 16n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("len")],
            [
              sym("let"),
              [
                [
                  sym("m"),
                  sym("i64"),
                  [sym("and"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("ep")], sym("i"), 8n, 0n], -2n]
                ]
              ],
              [sym("call-void"), "rt_w1s_los_drop", sym("m")]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, 0n],
          [
            sym("if"),
            [sym("!="), sym("unmap_tab"), 0n],
            [
              sym("let"),
              [[sym("bytes"), sym("i64"), [sym("call"), "rt_w1s_sbin_bytes", sym("cap")]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n, 0n],
              [
                sym("impl"),
                [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("tab"), sym("bytes")]],
                [sym("portable"), [sym("sys-void"), sym("munmap"), sym("tab"), sym("bytes")]]
              ]
            ],
            [sym("if"), [sym("!="), sym("len"), 0n], [sym("call-void"), "rt_w1s_sbin_reindex", sym("tab"), 0n]]
          ]
        ]
      ]
    ]
  ];
}

/**
 * ACR-aware initial old-gen sizing and soft-end cap for rt_old_alloc so pooled 64 KiB..2 MiB ACR actor slabs stay in
 * their bucket instead of mapping 1 MiB up front or filling past 2 MiB and thrashing raw unpooled mmap/munmap pairs.
 */
// local
function xaAirRtW1sOldSizingRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_old_init_sz",
      [[sym("sz"), sym("i64")], [sym("nsz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("pgmask"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16383n, 4095n]],
          [
            sym("need_sz"),
            sym("i64"),
            [sym("and"), [sym("+"), sym("sz"), sym("pgmask")], [sym("xor"), sym("pgmask"), -1n]]
          ],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
          [
            sym("let*"),
            [
              [sym("base0"), sym("i64"), [sym("if"), [sym("u>"), sym("nsz"), 1048576n], sym("nsz"), 1048576n]],
              [
                sym("base_sz"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("base0"), sym("mcap")]],
                  sym("mcap"),
                  sym("base0")
                ]
              ]
            ],
            [
              sym("ret"),
              [sym("if"), [sym("u<"), sym("base_sz"), sym("need_sz")], sym("need_sz"), sym("base_sz")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("ret"), [sym("if"), [sym("u<"), sym("need_sz"), 65536n], 65536n, sym("need_sz")]]
        ],
        [sym("if"), [sym("u>"), sym("need_sz"), 2097152n], [sym("ret"), sym("need_sz")]],
        [
          sym("let*"),
          [
            [sym("want0"), sym("i64"), [sym("+"), [sym("+"), [sym("shl"), sym("sz"), 2n], sym("nsz")], 4096n]],
            [
              sym("want"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u>"), sym("want0"), sym("mcap")]],
                [sym("if"), [sym("u>"), sym("need_sz"), sym("mcap")], sym("need_sz"), sym("mcap")],
                sym("want0")
              ]
            ]
          ],
          [sym("if"), [sym("u<="), sym("want"), 65536n], [sym("ret"), 65536n]],
          [sym("if"), [sym("u<="), sym("want"), 131072n], [sym("ret"), 131072n]],
          [sym("if"), [sym("u<="), sym("want"), 262144n], [sym("ret"), 262144n]],
          [sym("if"), [sym("u<="), sym("want"), 524288n], [sym("ret"), 524288n]],
          [sym("if"), [sym("u<="), sym("want"), 1048576n], [sym("ret"), 1048576n]],
          [sym("ret"), 2097152n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_old_soft_oe",
      [
        [sym("tc"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("oe"), sym("i64")],
        [sym("ob"), sym("i64")],
        [sym("sz"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym(">"), sym("mcap"), 0n],
            [sym("u>"), [sym("-"), sym("oe"), sym("os")], sym("mcap")]
          ],
          [sym("set!"), sym("oe"), [sym("+"), sym("os"), sym("mcap")]]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
          [sym("=="), sym("ob"), sym("os")],
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122904n]], 0n], 0n]
        ],
        [sym("ret"), sym("oe")]
      ],
      [
        sym("let"),
        [[sym("osz"), sym("i64"), [sym("-"), sym("oe"), sym("os")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("osz"), 65536n],
            [sym("u>"), sym("osz"), 2097152n],
            [sym("!="), [sym("and"), sym("osz"), [sym("-"), sym("osz"), 1n]], 0n]
          ],
          [sym("ret"), sym("oe")]
        ],
        [
          sym("let*"),
          [
            [sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
            [sym("semi"), sym("i64"), [sym("tc-load"), sym("semi-size")]],
            [sym("base"), sym("i64"), [sym("if"), [sym("u<"), sym("semi"), 65536n], 65536n, sym("semi")]],
            [sym("r4"), sym("i64"), [sym("shl"), sym("sz"), 2n]],
            [sym("span"), sym("i64"), [sym("if"), [sym("u<"), sym("base"), sym("r4")], sym("r4"), sym("base")]],
            [
              sym("lim1"),
              sym("i64"),
              [sym("+"), [sym("+"), sym("os"), [sym("+"), sym("span"), sym("nsz")]], 4096n]
            ],
            [sym("margin"), sym("i64"), [sym("+"), [sym("+"), sym("nsz"), sym("sz")], 8192n]],
            [
              sym("lim2"),
              sym("i64"),
              [
                sym("if"),
                [sym("u>"), sym("osz"), sym("margin")],
                [sym("+"), sym("os"), [sym("-"), sym("osz"), sym("margin")]],
                sym("oe")
              ]
            ],
            [
              sym("lim"),
              sym("i64"),
              [sym("if"), [sym("u<"), sym("lim1"), sym("lim2")], sym("lim1"), sym("lim2")]
            ]
          ],
          [sym("ret"), [sym("if"), [sym("u<"), sym("lim"), sym("oe")], sym("lim"), sym("oe")]]
        ]
      ]
    ]
  ];
}

/** Drop future blocks during collection without requiring a current TC. */
// local
function xaAirRtW1sGcFutureRelease(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_fut_release_blk",
      [[sym("blk"), sym("i64")], [sym("tab"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("<="), sym("blk"), 2n], [sym("ret")]],
      [
        sym("let"),
        [
          [
            sym("old"),
            sym("i64"),
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 56n]], 0n, -1n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("old"), 1n],
          [
            sym("let"),
            [
              [
                sym("enc"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 40n]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), [sym("and"), sym("enc"), 7n], 0n],
                [sym("!="), sym("enc"), 7n],
                [sym("!="), [sym("and"), sym("enc"), -8n], 0n]
              ],
              [
                sym("let*"),
                [
                  [sym("em"), sym("i64"), [sym("and"), sym("enc"), -8n]],
                  [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("em")], 16n]],
                  [sym("eab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("em")], 8n]],
                  [
                    sym("need_w2p"),
                    sym("b1"),
                    [
                      sym("or"),
                      [
                        sym("and"),
                        [sym("=="), [sym("and"), [sym("shr"), sym("fl"), 62n], 1n], 0n],
                        [sym("!="), [sym("and"), [sym("shr"), sym("fl"), 60n], 1n], 0n]
                      ],
                      [sym("!="), [sym("and"), [sym("shr"), sym("fl"), 61n], 1n], 0n],
                      [sym("!="), [sym("and"), [sym("shr"), sym("fl"), 58n], 1n], 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), sym("need_w2p"), [sym("!="), sym("tab"), 0n]],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("blk")],
                      0n,
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 16n]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 16n, sym("blk")],
                    [sym("ret")]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("eab"), 0n],
                  [
                    sym("impl"),
                    [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("em"), sym("eab")]],
                    [sym("portable"), [sym("sys-void"), sym("munmap"), sym("em"), sym("eab")]]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("bsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]]],
              [
                sym("impl"),
                [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("blk"), sym("bsz")]],
                [sym("portable"), [sym("sys-void"), sym("munmap"), sym("blk"), sym("bsz")]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 9 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart09(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_fut_weak_reg_tc",
      [
        [sym("tc"), sym("i64")],
        [sym("fut_obj"), sym("i64")],
        [sym("blk"), sym("i64")],
        [sym("free_fn"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("tab"), 0n],
          [
            sym("let"),
            [
              [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
              [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]]
            ],
            [
              sym("if"),
              [sym(">="), sym("len"), sym("cap")],
              [
                sym("let*"),
                [
                  [
                    sym("old_bytes"),
                    sym("i64"),
                    [sym("and"), [sym("+"), [sym("+"), 32n, [sym("*"), sym("cap"), 24n]], 4095n], -4096n]
                  ],
                  [sym("new_bytes"), sym("i64"), [sym("shl"), sym("old_bytes"), 1n]],
                  [sym("new_cap"), sym("i64"), [sym("udiv"), [sym("-"), sym("new_bytes"), 32n], 24n]],
                  [sym("ntab"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("new_bytes"), 3n, 34n, -1n, 0n]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("ntab"), 0n], [sym("u>"), sym("ntab"), -4096n]],
                  [sym("ret"), 0n]
                ],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("ntab")],
                  [sym("i64->ptr"), sym("tab")],
                  [sym("+"), 32n, [sym("*"), sym("len"), 24n]]
                ],
                [sym("sys-void"), sym("munmap"), sym("tab"), sym("old_bytes")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ntab")], 0n, sym("new_cap")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n, sym("ntab")],
                [sym("set!"), sym("tab"), sym("ntab")]
              ]
            ]
          ],
          [
            sym("progn"),
            [sym("set!"), sym("tab"), [sym("sys"), sym("mmap"), 0n, 4096n, 3n, 34n, -1n, 0n]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("tab"), 0n], [sym("u>"), sym("tab"), -4096n]],
              [sym("ret"), 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n, 169n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 16n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 24n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n, sym("tab")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("len2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
            [
              sym("ep"),
              sym("ptr"),
              [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tab"), 32n], [sym("*"), sym("len2"), 24n]]]
            ]
          ],
          [sym("store"), sym("i64"), sym("ep"), 0n, sym("fut_obj")],
          [sym("store"), sym("i64"), sym("ep"), 8n, sym("blk")],
          [sym("store"), sym("i64"), sym("ep"), 16n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, [sym("+"), sym("len2"), 1n]],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fut_weak_reg",
      [[sym("fut_obj"), sym("i64")], [sym("blk"), sym("i64")], [sym("free_fn"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1s_fut_weak_reg_tc",
        [sym("tc-load"), sym("base")],
        sym("fut_obj"),
        sym("blk"),
        sym("free_fn")
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fut_weak_unreg",
      [[sym("blk"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
            [sym("ep"), sym("i64"), [sym("+"), sym("tab"), 32n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("len")],
            [
              sym("let"),
              [[sym("off"), sym("i64"), [sym("*"), sym("i"), 24n]]],
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], [sym("+"), sym("off"), 8n]],
                  sym("blk")
                ],
                [
                  sym("let"),
                  [[sym("last"), sym("i64"), [sym("-"), sym("len"), 1n]]],
                  [
                    sym("if"),
                    [sym("!="), sym("i"), sym("last")],
                    [
                      sym("let"),
                      [[sym("loff"), sym("i64"), [sym("*"), sym("last"), 24n]]],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ep")],
                        sym("off"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], sym("loff")]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ep")],
                        [sym("+"), sym("off"), 8n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], [sym("+"), sym("loff"), 8n]]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ep")],
                        [sym("+"), sym("off"), 16n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], [sym("+"), sym("loff"), 16n]]
                      ]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, sym("last")],
                  [sym("ret")]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fut_weak_sweep",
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
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
            [sym("ep"), sym("i64"), [sym("+"), sym("tab"), 32n]],
            [sym("nsz"), sym("i64"), [sym("-"), sym("ne"), sym("ns")]],
            [sym("osz"), sym("i64"), [sym("-"), sym("oe"), sym("os")]],
            [sym("i"), sym("i64"), 0n],
            [sym("w"), sym("i64"), 0n],
            [sym("has_old"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("len")],
            [
              sym("let*"),
              [
                [sym("off"), sym("i64"), [sym("*"), sym("i"), 24n]],
                [sym("fobj"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], sym("off")]],
                [
                  sym("blk"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], [sym("+"), sym("off"), 8n]]
                ],
                [
                  sym("in_n"),
                  sym("b1"),
                  [
                    sym("and"),
                    [sym("!="), sym("ns"), 0n],
                    [sym("u<"), [sym("-"), sym("fobj"), sym("ns")], sym("nsz")]
                  ]
                ],
                [
                  sym("in_o"),
                  sym("b1"),
                  [
                    sym("and"),
                    [sym("!="), sym("is_maj"), 0n],
                    [sym("!="), sym("os"), 0n],
                    [sym("u<"), [sym("-"), sym("fobj"), sym("os")], sym("osz")]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("or"), sym("in_n"), sym("in_o")],
                [
                  sym("let"),
                  [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 0n]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
                    [
                      sym("let"),
                      [
                        [sym("moved"), sym("i64"), [sym("-"), sym("hdr"), 1n]],
                        [sym("woff"), sym("i64"), [sym("*"), sym("w"), 24n]]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], sym("woff"), sym("moved")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], [sym("+"), sym("woff"), 8n], sym("blk")],
                      [sym("set!"), sym("w"), [sym("+"), sym("w"), 1n]]
                    ],
                    [sym("call-void"), "rt_w1s_fut_release_blk", sym("blk"), sym("tab")]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("woff"), sym("i64"), [sym("*"), sym("w"), 24n]]],
                  [
                    sym("if"),
                    [sym("!="), sym("w"), sym("i")],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], sym("woff"), sym("fobj")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], [sym("+"), sym("woff"), 8n], sym("blk")]
                    ]
                  ],
                  [sym("set!"), sym("w"), [sym("+"), sym("w"), 1n]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("os"), 0n],
                      [sym("u<"), [sym("-"), sym("fobj"), sym("os")], sym("osz")]
                    ],
                    [sym("set!"), sym("has_old"), 1n]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, sym("w")],
          [
            sym("if"),
            [sym("!="), sym("is_maj"), 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 24n, [sym("shl"), sym("w"), 32n]],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("os"), 0n], [sym("!="), sym("has_old"), 0n]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("tab")],
                24n,
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 24n], 1n]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fut_drain_final",
      [[sym("tab"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tab")]],
          [sym("bsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
          [sym("blk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 16n]]
        ],
        [
          sym("while"),
          [sym("!="), sym("blk"), 0n],
          [
            sym("store"),
            sym("i64"),
            sym("tp"),
            16n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n]
          ],
          [
            sym("let"),
            [
              [
                sym("m"),
                sym("i64"),
                [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n], -8n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("m"), 0n],
              [
                sym("let*"),
                [
                  [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("m")]],
                  [sym("bytes"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 8n]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("mp"), 16n], 288230376151711744n], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("rp"),
                        sym("i64"),
                        [sym("+"), sym("m"), [sym("+"), 48n, [sym("load"), sym("i64"), sym("mp"), 32n]]]
                      ],
                      [sym("nr"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 40n]],
                      [sym("i"), sym("i64"), 0n]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("i"), sym("nr")],
                      [
                        sym("let*"),
                        [
                          [sym("r"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rp")], sym("i"), 8n, 0n]],
                          [sym("k"), sym("i64"), [sym("and"), sym("r"), 7n]]
                        ],
                        [
                          sym("if"),
                          [sym("or"), [sym("=="), sym("k"), 1n], [sym("=="), sym("k"), 3n]],
                          [sym("call-void"), "rt_w2p_sbin_drop", [sym("-"), sym("r"), sym("k")]],
                          [
                            sym("if"),
                            [sym("=="), sym("k"), 2n],
                            [sym("call-void"), "rt_w1s_fut_release_blk", [sym("-"), sym("r"), 2n], sym("tab")]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                    ]
                  ]
                ],
                [
                  sym("impl"),
                  [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
                  [sym("portable"), [sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
                ]
              ]
            ]
          ],
          [
            sym("impl"),
            [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("blk"), sym("bsz")]],
            [sym("portable"), [sym("sys-void"), sym("munmap"), sym("blk"), sym("bsz")]]
          ],
          [sym("set!"), sym("blk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 16n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fut_weak_release_all",
      [[sym("tc"), sym("i64")], [sym("unmap_tab"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]],
            [sym("ep"), sym("i64"), [sym("+"), sym("tab"), 32n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("len")],
            [
              sym("call-void"),
              "rt_w1s_fut_release_blk",
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], [sym("+"), [sym("*"), sym("i"), 24n], 8n]],
              sym("tab")
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 24n, 0n],
          [
            sym("if"),
            [sym("!="), sym("unmap_tab"), 0n],
            [
              sym("let"),
              [
                [
                  sym("bytes"),
                  sym("i64"),
                  [sym("and"), [sym("+"), [sym("+"), 32n, [sym("*"), sym("cap"), 24n]], 4095n], -4096n]
                ]
              ],
              [sym("call-void"), "rt_w1s_fut_drain_final", sym("tab")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n, 0n],
              [
                sym("impl"),
                [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("tab"), sym("bytes")]],
                [sym("portable"), [sym("sys-void"), sym("munmap"), sym("tab"), sym("bytes")]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 10 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sGcArenaRoutinesPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_fut_weak_unmap_tab",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret")]],
        [
          sym("let*"),
          [
            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]],
            [
              sym("bytes"),
              sym("i64"),
              [sym("and"), [sym("+"), [sym("+"), 32n, [sym("*"), sym("cap"), 24n]], 4095n], -4096n]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n, 0n],
          [sym("sys-void"), sym("munmap"), sym("tab"), sym("bytes")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_gc_copy_2gen",
      [
        [sym("v"), sym("i64")],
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
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("v"), 7n]]],
        [sym("if"), [sym("u>="), [sym("-"), sym("tg"), 1n], 6n], [sym("ret"), sym("v")]],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("v"), sym("tg")]],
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
            sym("if"),
            [
              sym("not"),
              [
                sym("or"),
                [sym("u<"), [sym("-"), sym("obj"), sym("os")], sym("osz")],
                [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")]
              ]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 5n]],
                  [sym("or"), [sym("!="), sym("is_maj"), 0n], [sym("=="), sym("os"), 0n]]
                ],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69648n]], 0n],
                    0n
                  ],
                  [
                    sym("let"),
                    [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("hdr"), 4n], 0n],
                        [sym("=="), [sym("and"), sym("hdr"), 248n], 144n]
                      ],
                      [sym("call-void"), "rt_w1s_sbin_mark", [sym("-"), sym("obj"), 16n]]
                    ]
                  ]
                ]
              ],
              [sym("ret"), sym("v")]
            ]
          ],
          [
            sym("let"),
            [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
              [sym("ret"), [sym("or"), [sym("-"), sym("hdr"), 1n], sym("tg")]]
            ],
            [
              sym("let"),
              [[sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("is_maj"), 0n], [sym("u>="), sym("totb"), 262144n]],
                [
                  sym("let"),
                  [
                    [
                      sym("lv"),
                      sym("i64"),
                      [sym("call"), "rt_w1s_los_try_promote", sym("obj"), sym("hdr"), sym("tg"), 1n]
                    ]
                  ],
                  [sym("if"), [sym("!="), sym("lv"), 0n], [sym("ret"), sym("lv")]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("dst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]],
                  [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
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
                  [sym("=="), sym("totb"), 24n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                    [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("op"), 16n]]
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
                        [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("op"), 16n]],
                        [sym("store"), sym("i64"), sym("dp"), 24n, [sym("load"), sym("i64"), sym("op"), 24n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("totb"), 40n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                          [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("op"), 16n]],
                          [sym("store"), sym("i64"), sym("dp"), 24n, [sym("load"), sym("i64"), sym("op"), 24n]],
                          [sym("store"), sym("i64"), sym("dp"), 32n, [sym("load"), sym("i64"), sym("op"), 32n]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("totb"), 48n],
                          [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                            [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("op"), 16n]],
                            [sym("store"), sym("i64"), sym("dp"), 24n, [sym("load"), sym("i64"), sym("op"), 24n]],
                            [sym("store"), sym("i64"), sym("dp"), 32n, [sym("load"), sym("i64"), sym("op"), 32n]],
                            [sym("store"), sym("i64"), sym("dp"), 40n, [sym("load"), sym("i64"), sym("op"), 40n]]
                          ],
                          [
                            sym("let"),
                            [
                              [sym("sp"), sym("i64"), [sym("+"), sym("obj"), 8n]],
                              [sym("wp"), sym("i64"), [sym("+"), sym("dst"), 8n]],
                              [sym("end_p"), sym("i64"), [sym("+"), sym("dst"), sym("totb")]]
                            ],
                            [
                              sym("while"),
                              [sym("u<="), [sym("+"), sym("wp"), 16n], sym("end_p")],
                              [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("wp")],
                                0n,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]
                              ],
                              [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("wp")],
                                8n,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n]
                              ],
                              [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 16n]],
                              [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 16n]]
                            ],
                            [
                              sym("if"),
                              [sym("u<"), sym("wp"), sym("end_p")],
                              [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("wp")],
                                0n,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]
                              ]
                            ]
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
          ]
        ]
      ]
    ]
  ];
}

/** Part 11 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: static-quoted rt_w1s_gc_scan_range_2gen (>= 128 cells). */
// local
function xaAirRtW1sGcArenaRoutinesPart11(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_gc_scan_range_2gen",
      [
        [sym("s_i"), sym("i64")],
        [sym("e_i"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("ne"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("oe"), sym("i64")],
        [sym("to_slot"), sym("i64")],
        [sym("is_maj"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("cur"), sym("i64"), sym("s_i")],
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
          ],
          [
            sym("sbin_tab"),
            sym("i64"),
            [
              sym("if"),
              [sym("or"), [sym("!="), sym("is_maj"), 0n], [sym("=="), sym("os"), 0n]],
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69648n]], 0n],
              0n
            ]
          ],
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
            sym("let*"),
            [
              [sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
              [sym("tg"), sym("i64"), [sym("and"), sym("ov"), 7n]]
            ],
            [
              sym("if"),
              [sym("u<"), [sym("-"), sym("tg"), 1n], 6n],
              [
                sym("let"),
                [[sym("obj"), sym("i64"), [sym("-"), sym("ov"), sym("tg")]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u<"), [sym("-"), sym("obj"), sym("os")], sym("osz")],
                    [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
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
                          sym("let"),
                          [[sym("ctot"), sym("i64"), [sym("shr"), sym("chdr"), 8n]], [sym("lv"), sym("i64"), 0n]],
                          [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("is_maj"), 0n], [sym("u>="), sym("ctot"), 262144n]],
                            [
                              sym("set!"),
                              sym("lv"),
                              [sym("call"), "rt_w1s_los_try_promote", sym("obj"), sym("chdr"), sym("tg"), 1n]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("!="), sym("lv"), 0n],
                            [
                              sym("progn"),
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("lv")],
                              [
                                sym("if"),
                                [sym("or"), [sym("!="), sym("is_maj"), 0n], [sym("=="), sym("os"), 0n]],
                                [
                                  sym("set!"),
                                  sym("sbin_tab"),
                                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69648n]], 0n]
                                ]
                              ]
                            ],
                            [
                              sym("progn"),
                              [sym("store"), sym("i64"), sym("to_p"), 0n, sym("chdr")],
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
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("sbin_tab"), 0n],
                      [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 5n]]
                    ],
                    [
                      sym("let"),
                      [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("!="), [sym("and"), sym("hdr"), 4n], 0n],
                          [sym("=="), [sym("and"), sym("hdr"), 248n], 144n]
                        ],
                        [sym("call-void"), "rt_w1s_sbin_mark_in", sym("sbin_tab"), [sym("-"), sym("obj"), 16n]]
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

/** Part 12 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: `rt_w1s_gc_scan_major_fast` and its `rt_w1s_gc_scan_major_loop` driver. */
// local
function xaAirRtW1sGcArenaRoutinesPart12(): unknown {
  return xaAirRtW1sRtW1sGcScanMajorLoopForms();
}

/** Assembles the gc-arena-routines Alien-S v2 routine bundle by appending its 12 decomposed parts. */
export function xaAirRtW1sGcArenaRoutines(): unknown {
  return append(
    xaAirRtW1sGcArenaRoutinesPart01(),
    xaAirRtW1sGcArenaRoutinesPart02(),
    xaAirRtW1sGcArenaRoutinesPart03(),
    xaAirRtW1sGcArenaRoutinesPart04(),
    xaAirRtW1sGcArenaRoutinesPart05(),
    xaAirRtW1sGcArenaRoutinesPart06(),
    xaAirRtW1sGcArenaRoutinesPart07(),
    xaAirRtW1sGcArenaRoutinesPart08(),
    xaAirRtW1sSbinRoutines(),
    xaAirRtW1sSlabPoolPart1(),
    xaAirRtW1sSlabPoolPart2(),
    xaAirRtW1sLosRoutines(),
    xaAirRtW1sOldSizingRoutines(),
    append(xaAirRtW1sGcFutureRelease(), xaAirRtW1sMaxHeapRoutines()),
    xaAirRtW1sGcArenaRoutinesPart09(),
    xaAirRtW1sGcArenaRoutinesPart10(),
    xaAirRtW1sGcArenaRoutinesPart11(),
    xaAirRtW1sGcArenaRoutinesPart12(),
    xaAirRtW1sGcArenaRoutinesB()
  );
}

/**
 * Returns the adaptive main-nursery routines: once the init prefix retires (rt_w1s_promote_init_prefix) the main
 * thread allocates in a soft prefix [ns, ns + soft) of its nursery that minor collections grow toward nursery-size
 * when they find enough survivors or stack roots, so a program that allocates little keeps a small resident set.
 */
export function xaAirRtW1sNurseryRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_nursery_soft0",
      [[sym("nsz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]]],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u<"), sym("mcap"), sym("nsz")]],
          [sym("ret"), sym("mcap")]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("u<"), sym("nsz"), 1048576n],
          [sym("!="), [sym("call"), "rt_w1s_compile_run_p"], 0n]
        ],
        [sym("ret"), sym("nsz")]
      ],
      [sym("ret"), 1048576n]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_next_end",
      [[sym("ns"), sym("i64")], [sym("ne"), sym("i64")], [sym("surv"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("rb"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n]
          ],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [sym("nsz0"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
          [
            sym("nsz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u<"), sym("mcap"), sym("nsz0")]],
              sym("mcap"),
              sym("nsz0")
            ]
          ],
          [sym("cur"), sym("i64"), [sym("-"), sym("ne"), sym("ns")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("rb"), 0n],
            [sym("!="), sym("ns"), sym("rb")],
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("u>="), sym("cur"), sym("nsz")]
          ],
          [sym("tailcall"), "rt_w1s_nursery_soft_end", sym("ns"), sym("ne")]
        ],
        [
          sym("let*"),
          [
            [
              sym("top"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0n]
            ],
            [sym("fp"), sym("i64"), [sym("fp-get")]],
            [sym("s0"), sym("i64"), [sym("if"), [sym("u<"), sym("nsz"), 1048576n], sym("nsz"), 1048576n]],
            [
              sym("work"),
              sym("i64"),
              [
                sym("+"),
                sym("surv"),
                [
                  sym("if"),
                  [sym("u>"), sym("top"), sym("fp")],
                  [sym("shr"), [sym("-"), sym("top"), sym("fp")], 3n],
                  0n
                ]
              ]
            ],
            [
              sym("nxt"),
              sym("i64"),
              [
                sym("if"),
                [sym("u>="), [sym("*"), sym("work"), 6n], sym("cur")],
                sym("nsz"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("u>="), [sym("shl"), sym("work"), 4n], sym("cur")],
                    [sym("u>="), [sym("tc-load"), sym("gc-bytes-live")], sym("cur")]
                  ],
                  [sym("shl"), sym("cur"), 1n],
                  sym("cur")
                ]
              ]
            ]
          ],
          [sym("if"), [sym("u>"), sym("nxt"), sym("nsz")], [sym("set!"), sym("nxt"), sym("nsz")]],
          [
            sym("if"),
            [sym("and"), [sym("u<"), sym("cur"), sym("s0")], [sym("u<"), sym("nxt"), sym("nsz")]],
            [
              sym("progn"),
              [
                sym("call-void"),
                "rt_w2s_thp_advise",
                [sym("+"), sym("ns"), sym("cur")],
                [sym("and"), [sym("+"), [sym("+"), sym("ns"), sym("s0")], 2097151n], -2097152n],
                15n
              ],
              [sym("ret"), [sym("+"), sym("ns"), sym("s0")]]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), sym("nxt"), sym("cur")],
            [
              sym("call-void"),
              "rt_w1s_nursery_grow_pf",
              [sym("+"), sym("ns"), sym("cur")],
              [sym("+"), sym("ns"), sym("nxt")]
            ]
          ],
          [sym("ret"), [sym("+"), sym("ns"), sym("nxt")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_lift",
      [[sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [sym("mcap"), sym("i64"), [sym("call"), "rt_w1s_max_heap_cap"]],
          [sym("nsz0"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
          [
            sym("nsz"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("mcap"), 0n], [sym("u<"), sym("mcap"), sym("nsz0")]],
              sym("mcap"),
              sym("nsz0")
            ]
          ],
          [sym("full"), sym("i64"), [sym("+"), sym("ns"), sym("nsz")]],
          [
            sym("rb"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n]
          ],
          [sym("tgt"), sym("i64"), [sym("-"), sym("ne"), sym("ns")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("rb"), 0n],
            [sym("!="), sym("ns"), sym("rb")],
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("!="), [sym("hl-get")], sym("ne")],
            [sym("u>="), sym("ne"), sym("full")],
            [sym("u<="), sym("need"), sym("ne")],
            [sym("u>"), sym("need"), sym("full")],
            [sym("=="), sym("tgt"), 0n]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("while"),
          [sym("u<"), [sym("+"), sym("ns"), sym("tgt")], sym("need")],
          [sym("set!"), sym("tgt"), [sym("shl"), sym("tgt"), 1n]]
        ],
        [sym("if"), [sym("u>"), sym("tgt"), sym("nsz")], [sym("set!"), sym("tgt"), sym("nsz")]],
        [sym("tc-store"), sym("nursery-end"), [sym("+"), sym("ns"), sym("tgt")]],
        [sym("hl-set"), [sym("+"), sym("ns"), sym("tgt")]],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_unsoft",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [sym("full"), sym("i64"), [sym("+"), sym("ns"), [sym("tc-load"), sym("nursery-size")]]],
          [
            sym("rb"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("rb"), 0n],
            [sym("=="), sym("ns"), sym("rb")],
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("=="), [sym("hl-get")], sym("ne")],
            [sym("u<"), sym("ne"), sym("full")]
          ],
          [sym("progn"), [sym("tc-store"), sym("nursery-end"), sym("full")], [sym("hl-set"), sym("full")]]
        ],
        [sym("ret"), [sym("hl-get")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_grow_pf",
      [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tcb"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("hi"), [sym("+"), sym("lo"), 4194304n]],
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcb"), 176n]], 0n], 0n],
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
              0n
            ],
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("!="), [sym("tc-load"), sym("non-main")], 0n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcb"), 123000n]], 0n], 0n]
          ],
          [sym("ret")]
        ]
      ],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_w1s_env_flag1", [sym("data"), "rt_d_w1s_env_noprefault"], 18n], 0n],
        [sym("ret")]
      ],
      [
        sym("let*"),
        [
          [
            sym("end"),
            sym("i64"),
            [
              sym("if"),
              [sym("u<"), [sym("+"), sym("lo"), 67108864n], sym("hi")],
              [sym("+"), sym("lo"), 67108864n],
              sym("hi")
            ]
          ],
          [sym("_pid"), sym("i64"), [sym("call"), "rt_w1s_helper_spawn", 1n, sym("lo"), sym("end")]]
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/** Opt-in hard old-gen heap cap helpers (compile-time `--gc-max-heap` baked constant + `ALIEN_MAX_HEAP=<bytes>` env). */
// local
function xaAirRtW1sMaxHeapRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_baked_max_heap",
      [[sym("probe"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("m"),
            sym("i64"),
            [sym("if"), [sym("=="), sym("probe"), 1n], 744023336510881794n, 744023336510881793n]
          ],
          [sym("raw"), sym("i64"), [sym("and"), sym("m"), 4294967295n]]
        ],
        [sym("if"), [sym("u>"), sym("raw"), 1048576n], [sym("ret"), 0n]],
        [sym("ret"), [sym("shl"), sym("raw"), 12n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_env_max_heap",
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
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 6n]], 77n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 7n]], 65n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 8n]], 88n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 9n]], 95n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 10n]], 72n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 11n]], 69n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 12n]], 65n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 13n]], 80n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), 14n]], 61n]
                ],
                [
                  sym("let"),
                  [[sym("k"), sym("i64"), 15n], [sym("v"), sym("i64"), 0n], [sym("ndig"), sym("i64"), 0n]],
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
                        [sym("u<"), sym("v"), 4294967296n],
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
                          [sym("set!"), sym("v"), [sym("if"), [sym("u>"), sym("nv"), 4294967296n], 4294967296n, sym("nv")]]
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
                        [sym("ret"), [sym("if"), [sym("u>"), sym("v1"), 4294967296n], 4294967296n, sym("v1")]]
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
      "rt_w1s_max_heap_cap",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), 0n]],
        [
          sym("let"),
          [
            [
              sym("cached"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70128n]], 0n]
            ]
          ],
          [sym("if"), [sym("<"), sym("cached"), 0n], [sym("ret"), 0n]],
          [sym("if"), [sym(">"), sym("cached"), 0n], [sym("ret"), sym("cached")]],
          [
            sym("let*"),
            [
              [sym("ev"), sym("i64"), [sym("call"), "rt_w1s_env_max_heap"]],
              [
                sym("cap"),
                sym("i64"),
                [
                  sym("if"),
                  [sym(">="), sym("ev"), 0n],
                  sym("ev"),
                  [sym("call"), "rt_w1s_baked_max_heap", sym("tc")]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 70128n]],
              0n,
              [sym("if"), [sym(">"), sym("cap"), 0n], sym("cap"), -1n]
            ],
            [sym("ret"), sym("cap")]
          ]
        ]
      ]
    ]
  ];
}

