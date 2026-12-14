// [Alien pure view (ts) | 122 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Compact Wasm32 no-op Linux/multicore GC hook overrides, tight MCU old-gen sizing, and 2-gen weak-symbol sweeper.
 * Preserves the portable 2-generation GC so peak linear memory, large-live-heap churn, and `alien_wasm_gc_stress` match.
 */
// local
function xaBeWasmDietGcHooks(usesSyms: unknown, rtSet: unknown, compactP: unknown): unknown {
  const h0 = [
    (
      al_truthy(usesSyms)
        ? [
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
            sym("let"),
            [[sym("dirty"), sym("i64"), [sym("tc-load"), sym("weak-sym-dirty")]]],
            [
              sym("if"),
              [sym("=="), sym("is_maj"), 0n],
              [sym("if"), [sym("=="), [sym("and"), sym("dirty"), 1n], 0n], [sym("ret")]],
              [sym("if"), [sym("=="), [sym("and"), sym("dirty"), 3n], 0n], [sym("ret")]]
            ],
            [
              sym("let"),
              [
                [
                  sym("bkts"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
                ]
              ],
              [sym("if"), [sym("=="), sym("bkts"), 0n], [sym("ret")]],
              [
                sym("let*"),
                [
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
                  [sym("bp"), sym("i64"), sym("bkts")],
                  [sym("bend"), sym("i64"), [sym("+"), sym("bkts"), 131072n]],
                  [sym("any_surv"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("u<"), sym("bp"), sym("bend")],
                  [
                    sym("let"),
                    [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n]]],
                    [
                      sym("if"),
                      [sym("!="), sym("cur"), 0n],
                      [
                        sym("let"),
                        [[sym("pa"), sym("i64"), sym("bp")]],
                        [
                          sym("while"),
                          [sym("!="), sym("cur"), 0n],
                          [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]],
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
                                    [[sym("mv"), sym("i64"), [sym("-"), sym("hdr"), 1n]]],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0n, sym("mv")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mv")], 24n, sym("nxt")],
                                    [sym("set!"), sym("pa"), [sym("+"), sym("mv"), 24n]],
                                    [sym("set!"), sym("any_surv"), 1n]
                                  ],
                                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0n, sym("nxt")]
                                ]
                              ],
                              [sym("set!"), sym("pa"), [sym("+"), sym("cur"), 24n]]
                            ],
                            [sym("set!"), sym("cur"), sym("nxt")]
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
        : [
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
          [sym("ret")]
        ]
    ),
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
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1s_sbin_sweep",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1s_slab_pool_op",
      [[sym("op"), sym("i64")], [sym("a"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_slab_drop_tc",
      [[sym("tc"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1s_worker_slab_alloc",
      [[sym("totb"), sym("i64")], [sym("sub"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_sbin_mark",
      [[sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1s_sbin_mark_in",
      [[sym("tab"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1s_ring_ok",
      [[sym("ns"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_pfree_large_alloc",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_alloc", sym("sz")]
    ],
    [
      sym("routine"),
      "rt_w1s_ring_leave",
      [[sym("os"), sym("i64")], [sym("oe"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1s_ring_cap",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_thp_hint",
      [[sym("base"), sym("i64")], [sym("sz"), sym("i64")], [sym("skip"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1s_thp_hint_heap",
      [[sym("base"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1s_env_old_va_cap",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -1n]
    ],
    [
      sym("routine"),
      "rt_w1s_max_heap_cap_tc",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_max_heap_cap",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_soft0",
      [[sym("nsz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), sym("nsz")]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_soft_end",
      [[sym("ns"), sym("i64")], [sym("ne"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), sym("ne")]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_next_end",
      [[sym("ns"), sym("i64")], [sym("ne"), sym("i64")], [sym("surv"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), sym("ne")]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_lift",
      [[sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_unsoft",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), [sym("hl-get")]]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_grow_pf",
      [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1s_nursery_unmap",
      [[sym("ns"), sym("i64")], [sym("ne"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("ne"), sym("ns")]],
        [sym("sys-void"), sym("munmap"), sym("ns"), [sym("-"), sym("ne"), sym("ns")]]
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
      [sym("ret"), sym("oe")]
    ],
    (
      al_truthy(compactP)
        ? [
          sym("routine"),
          "rt_w1s_old_init_sz",
          [[sym("sz"), sym("i64")], [sym("nsz"), sym("i64")]],
          sym("->"),
          [sym("i64")],
          [sym("attrs"), sym("noguard")],
          [
            sym("let*"),
            [
              [sym("need_sz"), sym("i64"), [sym("and"), [sym("+"), sym("sz"), 4095n], -4096n]],
              [sym("b0"), sym("i64"), [sym("shl"), sym("nsz"), 1n]],
              [sym("base_sz"), sym("i64"), [sym("if"), [sym("u>"), sym("b0"), 131072n], sym("b0"), 131072n]]
            ],
            [
              sym("ret"),
              [sym("if"), [sym("u<"), sym("base_sz"), sym("need_sz")], sym("need_sz"), sym("base_sz")]
            ]
          ]
        ]
        : [
          sym("routine"),
          "rt_w1s_old_init_sz",
          [[sym("sz"), sym("i64")], [sym("nsz"), sym("i64")]],
          sym("->"),
          [sym("i64")],
          [sym("attrs"), sym("noguard")],
          [
            sym("let*"),
            [
              [sym("need_sz"), sym("i64"), [sym("and"), [sym("+"), sym("sz"), 4095n], -4096n]],
              [sym("base_sz"), sym("i64"), [sym("if"), [sym("u>"), sym("nsz"), 1048576n], sym("nsz"), 1048576n]]
            ],
            [
              sym("ret"),
              [sym("if"), [sym("u<"), sym("base_sz"), sym("need_sz")], sym("need_sz"), sym("base_sz")]
            ]
          ]
        ]
    ),
    (
      al_truthy(compactP)
        ? [
          sym("routine"),
          "rt_w1s_req_room",
          [[sym("req"), sym("i64")]],
          sym("->"),
          [sym("i64")],
          [sym("attrs"), sym("noguard")],
          [sym("ret"), sym("req")]
        ]
        : [
          sym("routine"),
          "rt_w1s_req_room",
          [[sym("req"), sym("i64")]],
          sym("->"),
          [sym("i64")],
          [sym("attrs"), sym("noguard")],
          [sym("ret"), [sym("shl"), sym("req"), 2n]]
        ]
    ),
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
          [sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
          [
            sym("yz"),
            sym("i64"),
            [sym("if"), [sym("u>"), sym("young"), sym("nsz")], sym("young"), sym("nsz")]
          ],
          [
            sym("k0"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("shl"), sym("live_o"), 1n], [sym("call"), "rt_w1s_req_room", sym("req")]],
              4096n
            ]
          ],
          [sym("semi"), sym("i64"), [sym("tc-load"), sym("semi-size")]],
          [
            sym("k1"),
            sym("i64"),
            [sym("+"), [sym("if"), [sym("u>"), sym("semi"), sym("k0")], sym("semi"), sym("k0")], sym("yz")]
          ],
          [sym("keep0"), sym("i64"), [sym("and"), [sym("+"), sym("k1"), 4095n], -4096n]],
          [
            sym("min_k"),
            sym("i64"),
            [sym("and"), [sym("+"), [sym("+"), sym("live_o"), sym("req")], 4095n], -4096n]
          ],
          [
            sym("keep"),
            sym("i64"),
            [sym("if"), [sym("u<"), sym("keep0"), sym("min_k")], sym("min_k"), sym("keep0")]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("u<"), sym("keep"), sym("new_sz")], sym("keep"), sym("new_sz")]]
      ]
    ]
  ];
  if ((!((rtSet.get("rt_w1s_gc_scan_major_loop") ?? null) === null))) {
    return cons(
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
          sym("tailcall"),
          "rt_w1s_gc_scan_major_loop",
          sym("scan_s"),
          sym("to_p_in"),
          sym("ns"),
          sym("nsz"),
          sym("os"),
          sym("osz")
        ]
      ],
      h0
    );
  } else {
    return h0;
  }
}

/** Compact single-threaded Wasm32 symbol interner core routines (hash, hit probe, arena-safe old-gen alloc, `rt_intern_buf*`). */
// local
function xaBeWasmDietSymCore(): unknown {
  return [
    [
      sym("routine"),
      "rt_wasm_sym_hash",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("h"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
          ],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let*"),
            [
              [
                sym("c0"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]]
              ],
              [
                sym("c"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("c0"), 65n], [sym("<="), sym("c0"), 90n]],
                  [sym("+"), sym("c0"), 32n],
                  sym("c0")
                ]
              ]
            ],
            [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("c")], 1099511628211n]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), [sym("xor"), sym("h"), [sym("shr"), sym("h"), 33n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_intern_hit",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("h"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("bkts"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
          ],
          [
            sym("cur"),
            sym("i64"),
            [
              sym("load"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("bkts"), [sym("shl"), [sym("and"), sym("h"), 16383n], 3n]]],
              0n
            ]
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n], sym("h")],
            [
              sym("let*"),
              [
                [
                  sym("nm"),
                  sym("i64"),
                  [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n], 2n]
                ],
                [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nm")], 8n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("nlen"), sym("n")],
                [
                  sym("let"),
                  [[sym("k"), sym("i64"), 0n], [sym("eqp"), sym("i64"), 1n]],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), sym("n")],
                    [
                      sym("let*"),
                      [
                        [
                          sym("c0"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("k")]]
                        ],
                        [
                          sym("c"),
                          sym("i64"),
                          [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("c0"), 65n], [sym("<="), sym("c0"), 90n]],
                            [sym("+"), sym("c0"), 32n],
                            sym("c0")
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          sym("c"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("nm"), 16n]], sym("k")]
                          ]
                        ],
                        [sym("progn"), [sym("set!"), sym("eqp"), 0n], [sym("break")]]
                      ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("eqp"), 0n],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 3n]]]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
        ],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_intern_str_wasm",
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
        [sym("tailcall"), "rt_str_alloc", sym("n")]
      ],
      [
        sym("let*"),
        [
          [sym("sz"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), sym("n"), 16n], 7n], -8n]],
          [sym("p"), sym("i64"), [sym("call"), "rt_old_alloc", sym("sz")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("sz"), 8n], 16n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 2n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_intern_link_wasm",
      [[sym("nm"), sym("val")], [sym("h"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("in_ar"),
            sym("i64"),
            [sym("if"), [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n], 1n, 0n]
          ],
          [
            sym("p"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("in_ar"), 0n],
              [sym("call"), "rt_old_alloc", 32n],
              [sym("call"), "rt_alloc", 32n]
            ]
          ],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [
            sym("slot_a"),
            sym("i64"),
            [
              sym("+"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n],
              [sym("shl"), [sym("and"), sym("h"), 16383n], 3n]
            ]
          ],
          [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, 8216n],
        [sym("store"), sym("val"), sym("pp"), 8n, sym("nm")],
        [sym("store"), sym("i64"), sym("pp"), 16n, sym("h")],
        [sym("store"), sym("i64"), sym("pp"), 24n, sym("head")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n, sym("p")],
        [
          sym("tc-store"),
          sym("weak-sym-dirty"),
          [
            sym("or"),
            [sym("tc-load"), sym("weak-sym-dirty")],
            [sym("if"), [sym("!="), sym("in_ar"), 0n], 2n, 1n]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 3n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_intern_buf_ptr",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("h"), sym("i64"), [sym("call"), "rt_wasm_sym_hash", sym("buf"), sym("n")]],
          [sym("hit"), sym("val"), [sym("call"), "rt_wasm_intern_hit", sym("buf"), sym("n"), sym("h")]]
        ],
        [sym("if"), [sym("!="), [sym("val->i64"), sym("hit")], 7n], [sym("ret"), sym("hit")]],
        [
          sym("if"),
          [sym("=="), sym("n"), 0n],
          [
            sym("tailcall"),
            "rt_intern_link_wasm",
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]], 0n],
            sym("h")
          ]
        ],
        [
          sym("if"),
          [sym("<="), sym("n"), 512n],
          [
            sym("let"),
            [[sym("tmp"), sym("ptr"), [sym("alloca"), 512n]], [sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("n")],
              [
                sym("let*"),
                [
                  [
                    sym("c0"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]]
                  ],
                  [
                    sym("c"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("and"), [sym(">="), sym("c0"), 65n], [sym("<="), sym("c0"), 90n]],
                      [sym("+"), sym("c0"), 32n],
                      sym("c0")
                    ]
                  ]
                ],
                [sym("store"), sym("i8"), sym("tmp"), sym("i"), [sym("trunc"), sym("i8"), sym("c")]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ],
            [
              sym("let"),
              [[sym("nm"), sym("val"), [sym("call"), "rt_intern_str_wasm", sym("n")]]],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nm")], 2n], 16n]],
                sym("tmp"),
                sym("n")
              ],
              [sym("tailcall"), "rt_intern_link_wasm", sym("nm"), sym("h")]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("nm"), sym("val"), [sym("call"), "rt_intern_str_wasm", sym("n")]], [sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [
                  sym("c0"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("i")]]
                ],
                [
                  sym("c"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("c0"), 65n], [sym("<="), sym("c0"), 90n]],
                    [sym("+"), sym("c0"), 32n],
                    sym("c0")
                  ]
                ]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nm")], 2n], 16n]],
                sym("i"),
                [sym("trunc"), sym("i8"), sym("c")]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("tailcall"), "rt_intern_link_wasm", sym("nm"), sym("h")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_intern_buf",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_intern_buf_ptr", sym("buf"), sym("n")]
    ]
  ];
}

/** Compact single-threaded Wasm32 symbol string/range entrypoints and startup blob initializers. */
// local
function xaBeWasmDietSymRoutines(hasCstrNum: unknown): unknown {
  const tail_2 = [
    [
      sym("routine"),
      "rt_b_string_to_symbol",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("<="), sym("slen"), 512n],
            [sym("tailcall"), "rt_intern_buf_ptr", [sym("+"), [sym("-"), sym("ws"), 2n], 16n], sym("slen")]
          ],
          [
            sym("let*"),
            [
              [
                sym("h"),
                sym("i64"),
                [sym("call"), "rt_wasm_sym_hash", [sym("+"), [sym("-"), sym("ws"), 2n], 16n], sym("slen")]
              ],
              [
                sym("hit"),
                sym("val"),
                [
                  sym("call"),
                  "rt_wasm_intern_hit",
                  [sym("+"), [sym("-"), sym("ws"), 2n], 16n],
                  sym("slen"),
                  sym("h")
                ]
              ]
            ],
            [sym("if"), [sym("!="), [sym("val->i64"), sym("hit")], 7n], [sym("ret"), sym("hit")]],
            [
              sym("let"),
              [
                [sym("nm"), sym("val"), [sym("call"), "rt_intern_str_wasm", sym("slen")]],
                [sym("i"), sym("i64"), 0n]
              ],
              [
                sym("let"),
                [
                  [sym("src"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n]],
                  [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nm")], 2n], 16n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("slen")],
                  [
                    sym("let*"),
                    [
                      [
                        sym("c0"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("src")], sym("i")]]
                      ],
                      [
                        sym("c"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("and"), [sym(">="), sym("c0"), 65n], [sym("<="), sym("c0"), 90n]],
                          [sym("+"), sym("c0"), 32n],
                          sym("c0")
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("dst")],
                      sym("i"),
                      [sym("trunc"), sym("i8"), sym("c")]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ]
              ],
              [sym("tailcall"), "rt_intern_link_wasm", sym("nm"), sym("h")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_str_range_to_sym",
      [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
          [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wj"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
            [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3n]],
            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
            [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7n]],
            [sym("bstr"), sym("val"), sym("s")],
            [sym("off"), sym("i64"), 0n],
            [sym("slen"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("ts"), 2n],
            [
              sym("set!"),
              sym("slen"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("ts"), 5n],
                [
                  sym("=="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 0n], 248n],
                  200n
                ]
              ],
              [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]]]],
                [sym("set!"), sym("bstr"), [sym("load"), sym("val"), sym("sp"), 8n]],
                [sym("set!"), sym("off"), [sym("load"), sym("i64"), sym("sp"), 16n]],
                [sym("set!"), sym("slen"), [sym("load"), sym("i64"), sym("sp"), 24n]]
              ],
              [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("si"), 0n],
              [sym(">"), sym("si"), sym("sj")],
              [sym(">"), sym("sj"), sym("slen")]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
            [
              sym("if"),
              [sym("<="), sym("rlen"), 512n],
              [
                sym("tailcall"),
                "rt_intern_buf_ptr",
                [
                  sym("+"),
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], [sym("+"), 16n, sym("off")]],
                  sym("si")
                ],
                sym("rlen")
              ]
            ],
            [
              sym("let"),
              [[sym("tmp"), sym("val"), [sym("call"), "rt_str_alloc", sym("rlen")]]],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("tmp")], 2n], 16n]],
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], [sym("+"), 16n, sym("off")]],
                    sym("si")
                  ]
                ],
                sym("rlen")
              ],
              [sym("tailcall"), "rt_b_string_to_symbol", sym("tmp")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_init_syms_wasm",
      [[sym("slots"), sym("i64")], [sym("cnt"), sym("i64")], [sym("blob"), sym("i64")]],
      sym("->"),
      null,
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n], [sym("p"), sym("i64"), sym("blob")]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let*"),
            [
              [
                sym("n"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 0n]]
              ],
              [sym("sv"), sym("val"), [sym("call"), "rt_intern_buf_ptr", [sym("+"), sym("p"), 4n], sym("n")]]
            ],
            [
              sym("store"),
              sym("val"),
              [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3n]]],
              0n,
              sym("sv")
            ],
            [sym("set!"), sym("p"), [sym("+"), [sym("+"), sym("p"), 4n], sym("n")]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ]
    ]
  ];
  return xaAppendFast(
    xaBeWasmDietSymCore(),
    (
      al_truthy(hasCstrNum)
        ? cons(
          [
            sym("routine"),
            "rt_init_bigs_wasm",
            [[sym("slots"), sym("i64")], [sym("cnt"), sym("i64")], [sym("blob"), sym("i64")]],
            sym("->"),
            null,
            [
              sym("let"),
              [[sym("i"), sym("i64"), 0n], [sym("p"), sym("i64"), sym("blob")]],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                  sym("let*"),
                  [
                    [
                      sym("n"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 0n]]
                    ],
                    [sym("bv"), sym("val"), [sym("call"), "rt_cstr_to_num", [sym("+"), sym("p"), 4n], sym("n")]]
                  ],
                  [
                    sym("store"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3n]]],
                    0n,
                    sym("bv")
                  ],
                  [sym("set!"), sym("p"), [sym("+"), [sym("+"), sym("p"), 4n], sym("n")]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ]
            ]
          ],
          tail_2
        )
        : tail_2
    )
  );
}

/**
 * Compact Wasm32 `rt_init_main_tc` routine: skips `rt_sym_buckets`/`rt_intern_buf` when `uses-syms` is nil,
 * skips unused nursery mmap when `uses-heap` is nil, and skips high-TC (>4 KiB) FFI slots in 1-page MCU mode.
 */
// local
function xaBeWasmDietInitTcRoutine(usesSyms: unknown, usesHeap: unknown, mcuP: unknown): unknown {
  return xaAppendFast(
    [
      sym("routine"),
      "rt_init_main_tc",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("i64")], [sym("nursery_bytes"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      (
        al_truthy(usesHeap)
          ? [
            sym("let"),
            [[sym("nur"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", sym("nursery_bytes")]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("nur"), 0n], [sym("u>"), sym("nur"), -4096n]],
              [sym("call-void"), "rt_pal_exit", 1n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_semi_size"]],
              0n,
              sym("nursery_bytes")
            ],
            [
              sym("let"),
              [[sym("end"), sym("i64"), [sym("+"), sym("nur"), sym("nursery_bytes")]]],
              [sym("tc-store"), sym("nursery-start"), sym("nur")],
              [sym("tc-store"), sym("nursery-end"), sym("end")],
              [sym("tc-store"), sym("nursery-size"), sym("nursery_bytes")],
              [sym("tc-store"), sym("semi-size"), sym("nursery_bytes")],
              [sym("tc-store"), sym("ffi-saved-hp"), sym("nur")],
              [sym("tc-store"), sym("ffi-saved-hl"), sym("end")],
              [sym("hp-set"), sym("nur")],
              [sym("hl-set"), sym("end")]
            ]
          ]
          : [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "rt_semi_size"]],
            0n,
            sym("nursery_bytes")
          ]
      ),
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]],
        0n,
        -7046029254386353131n
      ],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]],
        0n,
        [sym("+"), [sym("sym-addr"), "rt_str_empty"], 2n]
      ],
      (
        al_truthy(usesSyms)
          ? [
            sym("progn"),
            [
              sym("let"),
              [[sym("tab"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 135168n]]],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("tab"), 0n], [sym("u>"), sym("tab"), -4096n]],
                [sym("call-void"), "rt_pal_exit", 1n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n, sym("tab")]
            ],
            [
              sym("let"),
              [
                [
                  sym("tv"),
                  sym("val"),
                  [sym("call"), "rt_intern_buf_ptr", [sym("+"), [sym("sym-addr"), "rt_wasm_static_str_t"], 16n], 1n]
                ]
              ],
              [sym("store"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n, sym("tv")]
            ]
          ]
          : [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_wasm_static_sym_t"]],
              8n,
              [sym("+"), [sym("sym-addr"), "rt_wasm_static_str_t"], 2n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]],
              0n,
              [sym("+"), [sym("sym-addr"), "rt_wasm_static_sym_t"], 3n]
            ]
          ]
      )
    ],
    (
      al_truthy(mcuP)
        ? null
        : [
          [sym("tc-store"), sym("ffi-saved-hp"), [sym("hp-get")]],
          [sym("tc-store"), sym("ffi-saved-hl"), [sym("hl-get")]],
          [sym("tc-store"), sym("ffi-tramp-prev"), 1n]
        ]
    )
  );
}

/**
 * Compact `rt_b_number_to_string` (dropping the 2.4 KiB `rt_d_w1n_i100_strs` table and pruning `rt_w1n_fmt_big` when
 * `has-big` is false), plus a compact loop `rt_w1n_fmt_u64` under `--wasm-compact` (dropping ~4.4 KiB of unrolled helpers).
 */
// local
function xaBeWasmDietFmtNumRoutines(hasBig: unknown, compactP: unknown): unknown {
  const n2s = [
    sym("routine"),
    "rt_b_number_to_string",
    [[sym("n"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("w"), sym("i64"), [sym("val->i64"), sym("n")]]],
      [
        sym("if"),
        [sym("=="), [sym("and"), sym("w"), 7n], 0n],
        [
          sym("let"),
          [
            [sym("mask"), sym("i64"), [sym("sar"), sym("w"), 63n]],
            [sym("x"), sym("i64"), [sym("sar"), sym("w"), 3n]]
          ],
          [
            sym("tailcall"),
            "rt_w1n_fmt_u64",
            [sym("-"), [sym("xor"), sym("x"), sym("mask")], sym("mask")],
            [sym("and"), sym("mask"), 1n]
          ]
        ]
      ],
      (
        al_truthy(hasBig)
          ? [
            sym("if"),
            [sym("=="), [sym("and"), sym("w"), 7n], 6n],
            [sym("tailcall"), "rt_w1n_fmt_big", sym("n")]
          ]
          : [sym("set!"), sym("w"), sym("w")]
      ),
      [sym("call-void"), "rt_err_not_num"],
      [sym("ret"), [null]]
    ]
  ];
  if ((!al_truthy(compactP))) {
    return [n2s];
  } else {
    return [
      n2s,
      [
        sym("routine"),
        "rt_w1n_fmt_u64",
        [[sym("u"), sym("i64")], [sym("neg"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [
            [sym("tmp"), sym("i64"), sym("u")],
            [sym("nd"), sym("i64"), [sym("if"), [sym("!="), sym("neg"), 0n], 2n, 1n]]
          ],
          [
            sym("while"),
            [sym("u>="), sym("tmp"), 10n],
            [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1n]],
            [sym("set!"), sym("tmp"), [sym("udiv"), sym("tmp"), 10n]]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("nd")]],
              [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
              [sym("rem"), sym("i64"), sym("u")],
              [sym("idx"), sym("i64"), [sym("-"), sym("nd"), 1n]]
            ],
            [
              sym("while"),
              [sym("u>="), sym("rem"), 10n],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                sym("idx"),
                [sym("trunc"), sym("i8"), [sym("+"), [sym("urem"), sym("rem"), 10n], 48n]]
              ],
              [sym("set!"), sym("rem"), [sym("udiv"), sym("rem"), 10n]],
              [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1n]]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
              sym("idx"),
              [sym("trunc"), sym("i8"), [sym("+"), sym("rem"), 48n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("neg"), 0n],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                0n,
                [sym("trunc"), sym("i8"), 45n]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ];
  }
}

/** Compact Wasm32 `rt_crc32c_sw` building its 4x256 slice-by-4 Castagnoli table lazily in BSS (0 B in `.data`, full speed). */
// local
function xaBeWasmDietCrc32cRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_crc32c_sw",
      [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tab"), sym("i64"), [sym("sym-addr"), "rt_wasm_crc32c_tab"]]],
        [
          sym("if"),
          [
            sym("=="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_wasm_crc32c_init"]], 0n],
            0n
          ],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), 256n],
              [
                sym("let"),
                [[sym("c"), sym("i64"), sym("i")], [sym("k"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), 8n],
                  [
                    sym("set!"),
                    sym("c"),
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("c"), 1n], 0n],
                      [sym("xor"), [sym("shr"), sym("c"), 1n], 2197175160n],
                      [sym("shr"), sym("c"), 1n]
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [
                  sym("store"),
                  sym("i32"),
                  [sym("i64->ptr"), sym("tab")],
                  [sym("shl"), sym("i"), 2n],
                  [sym("trunc"), sym("i32"), sym("c")]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("set!"), sym("i"), 0n],
            [
              sym("while"),
              [sym("<"), sym("i"), 256n],
              [
                sym("let*"),
                [
                  [
                    sym("c0"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i32"), [sym("i64->ptr"), sym("tab")], [sym("shl"), sym("i"), 2n]]
                    ]
                  ],
                  [
                    sym("c1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("shr"), sym("c0"), 8n],
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("load"),
                          sym("i32"),
                          [sym("i64->ptr"), sym("tab")],
                          [sym("shl"), [sym("and"), sym("c0"), 255n], 2n]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("c2"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("shr"), sym("c1"), 8n],
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("load"),
                          sym("i32"),
                          [sym("i64->ptr"), sym("tab")],
                          [sym("shl"), [sym("and"), sym("c1"), 255n], 2n]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("c3"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("shr"), sym("c2"), 8n],
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("load"),
                          sym("i32"),
                          [sym("i64->ptr"), sym("tab")],
                          [sym("shl"), [sym("and"), sym("c2"), 255n], 2n]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("store"),
                  sym("i32"),
                  [sym("i64->ptr"), [sym("+"), sym("tab"), 1024n]],
                  [sym("shl"), sym("i"), 2n],
                  [sym("trunc"), sym("i32"), sym("c1")]
                ],
                [
                  sym("store"),
                  sym("i32"),
                  [sym("i64->ptr"), [sym("+"), sym("tab"), 2048n]],
                  [sym("shl"), sym("i"), 2n],
                  [sym("trunc"), sym("i32"), sym("c2")]
                ],
                [
                  sym("store"),
                  sym("i32"),
                  [sym("i64->ptr"), [sym("+"), sym("tab"), 3072n]],
                  [sym("shl"), sym("i"), 2n],
                  [sym("trunc"), sym("i32"), sym("c3")]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_wasm_crc32c_init"]], 0n, 1n]
          ]
        ],
        [
          sym("let"),
          [
            [sym("crc"), sym("i64"), [sym("xor"), [sym("and"), sym("seed"), 4294967295n], 4294967295n]],
            [sym("pos"), sym("i64"), 0n],
            [sym("lim4"), sym("i64"), [sym("-"), sym("len"), 3n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("pos"), sym("lim4")],
            [
              sym("let*"),
              [
                [
                  sym("w"),
                  sym("i64"),
                  [
                    sym("xor"),
                    sym("crc"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("base")], sym("pos")]]
                  ]
                ],
                [
                  sym("t3"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [sym("i64->ptr"), [sym("+"), sym("tab"), 3072n]],
                      [sym("shl"), [sym("and"), sym("w"), 255n], 2n]
                    ]
                  ]
                ],
                [
                  sym("t2"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [sym("i64->ptr"), [sym("+"), sym("tab"), 2048n]],
                      [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 8n], 255n], 2n]
                    ]
                  ]
                ],
                [
                  sym("t1"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [sym("i64->ptr"), [sym("+"), sym("tab"), 1024n]],
                      [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 16n], 255n], 2n]
                    ]
                  ]
                ],
                [
                  sym("t0"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("tab")],
                      [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 24n], 255n], 2n]
                    ]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("crc"),
                [sym("xor"), [sym("xor"), sym("t3"), sym("t2")], [sym("xor"), sym("t1"), sym("t0")]]
              ],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 4n]]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("pos"), sym("len")],
            [
              sym("let"),
              [
                [
                  sym("b"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base")], sym("pos")]]
                ]
              ],
              [
                sym("set!"),
                sym("crc"),
                [
                  sym("xor"),
                  [sym("shr"), sym("crc"), 8n],
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("tab")],
                      [sym("shl"), [sym("and"), [sym("xor"), sym("crc"), sym("b")], 255n], 2n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
            ]
          ],
          [sym("ret"), [sym("xor"), [sym("and"), sym("crc"), 4294967295n], 4294967295n]]
        ]
      ]
    ]
  ];
}

/**
 * Compact Wasm32 `rt_b_error` formatting multi-argument user errors without native actor/JIT sandbox hooks,
 * plus `rt_wasm_error_str` and compact outlined guard helpers.
 */
// local
function xaBeWasmDietErrorRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_wasm_error_str",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_restore_heap_regs"],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_err_pfx"]],
      [sym("call-void"), "rt_write_cstr", 2n, sym("msg")],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]],
      [sym("sys-void"), sym("exit_group"), 1n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_wasm_chk_tag2",
      [[sym("v"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7n], 2n],
        [sym("call-void"), "rt_err_type"]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_wasm_chk_pair",
      [[sym("v"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7n], 1n],
        [sym("call-void"), "rt_err_pair"]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_wasm_chk_sub",
      [[sym("v"), sym("val")], [sym("sub"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              sym("sub")
            ]
          ],
          [sym("call-void"), "rt_err_type"]
        ]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_wasm_vref0",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]]],
        [
          sym("if"),
          [sym("=="), [sym("and"), [sym("load"), sym("i64"), sym("p"), 0n], 248n], 104n],
          [sym("ret"), [sym("load"), sym("val"), sym("p"), 16n]],
          [sym("ret"), [sym("load"), sym("val"), sym("p"), 8n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_vref1",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_b_vec_ref", sym("v"), [sym("i64->val"), 8n]]
    ],
    [
      sym("routine"),
      "rt_wasm_match_adt2",
      [
        [sym("v"), sym("val")],
        [sym("vlen"), sym("val")],
        [sym("t0"), sym("i64")],
        [sym("t1"), sym("i64")],
        [sym("ma"), sym("val")],
        [sym("mf"), sym("val")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lf"), sym("i64"), [sym("val->i64"), sym("vlen")]]],
        [sym("if"), [sym("<"), sym("lf"), 8n], [sym("call-void"), "rt_wasm_error_str", sym("mf")]],
        [
          sym("let"),
          [[sym("tg"), sym("i64"), [sym("val->i64"), [sym("call"), "rt_wasm_vref0", sym("v")]]]],
          [
            sym("if"),
            [sym("=="), sym("tg"), sym("t0")],
            [
              sym("progn"),
              [sym("if"), [sym("!="), sym("lf"), 16n], [sym("call-void"), "rt_wasm_error_str", sym("ma")]],
              [sym("ret"), 1n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("tg"), sym("t1")],
            [
              sym("progn"),
              [sym("if"), [sym("!="), sym("lf"), 16n], [sym("call-void"), "rt_wasm_error_str", sym("ma")]],
              [sym("ret"), 0n]
            ]
          ],
          [sym("call-void"), "rt_wasm_error_str", sym("mf")],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_chk_i64",
      [[sym("v"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7n], 0n],
        [sym("call-void"), "rt_err_i64_val", sym("v")]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_wasm_chk_int",
      [[sym("v"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7n], 0n],
        [sym("call-void"), "rt_err_not_num"]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_wasm_chk_tag_msg",
      [[sym("v"), sym("val")], [sym("tg"), sym("i64")], [sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7n], sym("tg")],
        [sym("call-void"), "rt_wasm_error_str", sym("msg")]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_wasm_chk_struct",
      [[sym("v"), sym("val")], [sym("len_fx"), sym("i64")], [sym("sym"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("and"), sym("w"), 7n], 5n],
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              104n
            ],
            [
              sym("=="),
              [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n], 3n],
              sym("len_fx")
            ],
            [
              sym("=="),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 16n]],
              [sym("val->i64"), sym("sym")]
            ]
          ],
          [sym("ret")]
        ],
        [sym("call-void"), "rt_wasm_error_str", [sym("data"), "rt_d_msg_type"]],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_chk_adt",
      [[sym("v"), sym("val")], [sym("lo_w"), sym("i64")], [sym("hi_w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("and"), sym("w"), 7n], 5n],
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              104n
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("lfx"),
                sym("i64"),
                [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n], 3n]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("lfx"), 8n],
              [
                sym("let"),
                [
                  [
                    sym("t0"),
                    sym("i64"),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 16n]]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), [sym("and"), sym("t0"), 7n], 0n],
                    [sym(">="), sym("t0"), sym("lo_w")],
                    [sym("<"), sym("t0"), sym("hi_w")]
                  ],
                  [sym("ret"), sym("lfx")]
                ]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_wasm_error_str", [sym("data"), "rt_d_msg_type"]],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_wasm_f64_from_num",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 0n],
          [sym("tailcall"), "rt_f64_box", [sym("i64->f64"), [sym("sar"), sym("w"), 3n]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("!="),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
                216n
              ],
              [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
            ],
            [sym("ret"), sym("x")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 6n],
          [
            sym("let"),
            [[sym("f"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("x")]]],
            [sym("tailcall"), "rt_f64_box", sym("f")]
          ]
        ],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_error",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let"),
        [[sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]], [sym("i"), sym("i64"), 0n]],
        [sym("call-void"), "rt_restore_heap_regs"],
        [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_err_pfx"]],
        [
          sym("if"),
          [sym("<="), sym("argc"), 0n],
          [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_msg_error"]]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("if"),
            [sym(">"), sym("i"), 0n],
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_sp"]]
          ],
          [
            sym("let*"),
            [
              [sym("a"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i"), 8n, 0n]],
              [
                sym("s"),
                sym("val"),
                [
                  sym("if"),
                  [sym("=="), [sym("and"), [sym("val->i64"), sym("a")], 7n], 2n],
                  sym("a"),
                  [sym("call"), "rt_b_format_sexp", sym("a")]
                ]
              ]
            ],
            [sym("call-void"), "rt_write_cstr", 2n, sym("s")]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]],
        [sym("sys-void"), sym("exit_group"), 1n],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_err_vsz",
      [[sym("mx"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_restore_heap_regs"],
      [
        sym("if"),
        [
          sym("not"),
          [
            sym("or"),
            [sym("=="), sym("mx"), 33554432n],
            [sym("=="), sym("mx"), 134217724n],
            [sym("=="), sym("mx"), 268435456n]
          ]
        ],
        [sym("tailcall"), "rt_prim_oob"]
      ],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_err_pfx"]],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_ef_vsz1"]],
      [
        sym("let"),
        [
          [sym("buf"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("idx"), sym("i64"), 16n],
          [sym("u"), sym("i64"), sym("mx")]
        ],
        [
          sym("while"),
          [sym("!="), sym("u"), 0n],
          [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1n]],
          [
            sym("store"),
            sym("i8"),
            sym("buf"),
            sym("idx"),
            [sym("trunc"), sym("i8"), [sym("+"), [sym("urem"), sym("u"), 10n], 48n]]
          ],
          [sym("set!"), sym("u"), [sym("udiv"), sym("u"), 10n]]
        ],
        [
          sym("call-void"),
          "rt_write_all",
          2n,
          [sym("+"), [sym("ptr->i64"), sym("buf")], sym("idx")],
          [sym("-"), 16n, sym("idx")]
        ]
      ],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_ef_vsz2"]],
      [sym("sys-void"), sym("exit_group"), 1n],
      [sym("ret")]
    ]
  ];
}

/** Build one subtype branch for `rt_err_i64_msg` when `caps` has `k`, else a no-op. */
// local
function xaBeWasmI64SubArms(spec: unknown, caps: unknown, acc: unknown): unknown {
  if ((spec === null)) {
    return reverse(cons([sym("ret"), [sym("data"), "rt_d_msg_i64ty_obj"]], acc));
  } else {
    const e = head(spec);
    return xaBeWasmI64SubArms(tail(spec), caps, (
      al_truthy((caps.get(nth(0n, e)) ?? null))
        ? cons([sym("if"), [sym("=="), sym("sub"), nth(1n, e)], [sym("ret"), [sym("data"), nth(2n, e)]]], acc)
        : acc
    ));
  }
}

/** Subtype-pruned `rt_err_i64_msg` omitting unconstructible subtype error strings from closed-world `.data`. */
// local
function xaBeWasmDietErrI64Routine(caps: unknown): unknown {
  const stArm = (
    (al_truthy((caps.get("has-f64s") ?? null)) || al_truthy((caps.get("has-i64s") ?? null)))
      ? [
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
          [sym("ret"), [sym("data"), "rt_d_msg_i64ty_struct"]]
        ]
      ]
      : null
  );
  const subs = xaBeWasmI64SubArms([
    ["has-vec", 104n, "rt_d_msg_i64ty_vec"],
    ["has-f32v", 88n, "rt_d_msg_i64ty_f32v"],
    ["has-i64v", 136n, "rt_d_msg_i64ty_i64v"],
    ["has-map", 168n, "rt_d_msg_i64ty_map"],
    ["has-i32v", 184n, "rt_d_msg_i64ty_i32v"],
    ["has-slice", 200n, "rt_d_msg_i64ty_slice"],
    ["has-f64", 216n, "rt_d_msg_i64ty_f64"],
    ["has-u8v", 248n, "rt_d_msg_i64ty_u8v"],
    ["has-f64v", 56n, "rt_d_msg_i64ty_f64v"],
    ["has-pid", 72n, "rt_d_msg_i64ty_pid"]
  ], caps, stArm);
  return [
    sym("routine"),
    "rt_err_i64_msg",
    [[sym("w"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
      (
        al_truthy((caps.get("has-big") ?? null))
          ? [sym("if"), [sym("=="), sym("tg"), 6n], [sym("ret"), [sym("data"), "rt_d_msg_i64ovf"]]]
          : [sym("set!"), sym("tg"), sym("tg")]
      ),
      [sym("if"), [sym("=="), sym("tg"), 0n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_int"]]],
      [sym("if"), [sym("=="), sym("tg"), 1n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_pair"]]],
      [sym("if"), [sym("=="), sym("tg"), 2n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_str"]]],
      (
        al_truthy((caps.get("uses-syms") ?? null))
          ? [sym("if"), [sym("=="), sym("tg"), 3n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_sym"]]]
          : [sym("set!"), sym("tg"), sym("tg")]
      ),
      [sym("if"), [sym("=="), sym("tg"), 4n], [sym("ret"), [sym("data"), "rt_d_msg_i64ty_fn"]]],
      [
        sym("if"),
        [sym("=="), sym("tg"), 5n],
        [
          sym("if"),
          [sym("u<"), sym("w"), 4096n],
          [sym("ret"), [sym("data"), "rt_d_msg_i64ty_obj"]],
          cons(
            sym("let"),
            cons(
              [
                [
                  sym("sub"),
                  sym("i64"),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
                ]
              ],
              subs
            )
          )
        ]
      ],
      [sym("ret"), [sym("data"), "rt_d_msg_i64ty_nil"]]
    ]
  ];
}

/** Compact Wasm32 `rt_w1d_has_nan` (returns 0 when no float subtypes exist; DAG/cycle-safe compact scan otherwise). */
// local
function xaBeWasmDietHasNanRoutines(hasFlt: unknown): unknown {
  if ((!al_truthy(hasFlt))) {
    return [
      [
        sym("routine"),
        "rt_w1d_has_nan",
        [[sym("root_w"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_w1d_eq_self_fast",
        [[sym("w"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 1n]
      ]
    ];
  } else {
    return [
      [
        sym("routine"),
        "rt_wasm_nan_vis",
        [[sym("w"), sym("i64")], [sym("st"), sym("ptr")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let*"),
          [
            [sym("vp"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
            [sym("vc"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8n]],
            [sym("vl"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16n]]
          ],
          [
            sym("if"),
            [sym(">="), [sym("+"), sym("vl"), sym("vl")], sym("vc")],
            [
              sym("let*"),
              [
                [sym("nc"), sym("i64"), [sym("if"), [sym("=="), sym("vc"), 64n], 512n, [sym("shl"), sym("vc"), 1n]]],
                [
                  sym("nv"),
                  sym("i64"),
                  [sym("sys"), sym("mmap"), 0n, [sym("shl"), sym("nc"), 3n], 3n, 34n, -1n, 0n]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("nv"), 0n], [sym("u>"), sym("nv"), -4096n]],
                [sym("ret"), -1n]
              ],
              [
                sym("let"),
                [[sym("j"), sym("i64"), 0n], [sym("nm"), sym("i64"), [sym("-"), sym("nc"), 1n]]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), sym("vc")],
                  [
                    sym("let"),
                    [[sym("k"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vp")], sym("j"), 8n, 0n]]],
                    [
                      sym("if"),
                      [sym("!="), sym("k"), 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("sl"),
                            sym("i64"),
                            [sym("and"), [sym("*"), [sym("shr"), sym("k"), 3n], -7046029254386353131n], sym("nm")]
                          ]
                        ],
                        [
                          sym("while"),
                          [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("sl"), 8n, 0n], 0n],
                          [sym("set!"), sym("sl"), [sym("and"), [sym("+"), sym("sl"), 1n], sym("nm")]]
                        ],
                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("sl"), 8n, 0n, sym("k")]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("vc"), 64n],
                [sym("sys-void"), sym("munmap"), sym("vp"), [sym("shl"), sym("vc"), 3n]]
              ],
              [sym("set!"), sym("vp"), sym("nv")],
              [sym("set!"), sym("vc"), sym("nc")],
              [sym("store"), sym("i64"), sym("st"), 0n, sym("vp")],
              [sym("store"), sym("i64"), sym("st"), 8n, sym("vc")]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("msk"), sym("i64"), [sym("-"), sym("vc"), 1n]],
              [
                sym("sl"),
                sym("i64"),
                [sym("and"), [sym("*"), [sym("shr"), sym("w"), 3n], -7046029254386353131n], sym("msk")]
              ]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vp")], sym("sl"), 8n, 0n]]],
                [sym("if"), [sym("=="), sym("e"), sym("w")], [sym("ret"), 1n]],
                [
                  sym("if"),
                  [sym("=="), sym("e"), 0n],
                  [
                    sym("progn"),
                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("vp")], sym("sl"), 8n, 0n, sym("w")],
                    [sym("store"), sym("i64"), sym("st"), 16n, [sym("+"), sym("vl"), 1n]],
                    [sym("ret"), 0n]
                  ]
                ],
                [sym("set!"), sym("sl"), [sym("and"), [sym("+"), sym("sl"), 1n], sym("msk")]]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_wasm_nan_push",
        [[sym("w"), sym("i64")], [sym("st"), sym("ptr")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
          [sym("if"), [sym("and"), [sym("!="), sym("tg"), 1n], [sym("!="), sym("tg"), 5n]], [sym("ret"), 0n]],
          [
            sym("let"),
            [
              [sym("sp"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24n]],
              [sym("sc"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32n]],
              [sym("sl"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 40n]]
            ],
            [
              sym("if"),
              [sym(">="), sym("sl"), sym("sc")],
              [
                sym("let*"),
                [
                  [sym("nc"), sym("i64"), [sym("if"), [sym("=="), sym("sc"), 64n], 512n, [sym("shl"), sym("sc"), 1n]]],
                  [
                    sym("ns"),
                    sym("i64"),
                    [sym("sys"), sym("mmap"), 0n, [sym("shl"), sym("nc"), 3n], 3n, 34n, -1n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("ns"), 0n], [sym("u>"), sym("ns"), -4096n]],
                  [sym("ret"), 1n]
                ],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("ns")],
                  [sym("i64->ptr"), sym("sp")],
                  [sym("shl"), sym("sl"), 3n]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("sc"), 64n],
                  [sym("sys-void"), sym("munmap"), sym("sp"), [sym("shl"), sym("sc"), 3n]]
                ],
                [sym("set!"), sym("sp"), sym("ns")],
                [sym("set!"), sym("sc"), sym("nc")],
                [sym("store"), sym("i64"), sym("st"), 24n, sym("sp")],
                [sym("store"), sym("i64"), sym("st"), 32n, sym("sc")]
              ]
            ],
            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("sp")], sym("sl"), 8n, 0n, sym("w")],
            [sym("store"), sym("i64"), sym("st"), 40n, [sym("+"), sym("sl"), 1n]],
            [sym("ret"), 0n]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_has_nan",
        [[sym("root_w"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [[sym("tg0"), sym("i64"), [sym("and"), sym("root_w"), 7n]]],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("tg0"), 1n], [sym("!="), sym("tg0"), 5n]],
            [sym("ret"), 0n]
          ],
          [
            sym("let*"),
            [
              [sym("vbuf"), sym("ptr"), [sym("alloca"), 512n]],
              [sym("sbuf"), sym("ptr"), [sym("alloca"), 512n]],
              [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
              [sym("res"), sym("i64"), 0n]
            ],
            [sym("memset"), sym("vbuf"), [sym("trunc"), sym("i8"), 0n], 512n],
            [sym("store"), sym("i64"), sym("st"), 0n, [sym("ptr->i64"), sym("vbuf")]],
            [sym("store"), sym("i64"), sym("st"), 8n, 64n],
            [sym("store"), sym("i64"), sym("st"), 16n, 0n],
            [sym("store"), sym("i64"), sym("st"), 24n, [sym("ptr->i64"), sym("sbuf")]],
            [sym("store"), sym("i64"), sym("st"), 32n, 64n],
            [sym("store"), sym("i64"), sym("st"), 40n, 1n],
            [sym("store"), sym("i64"), sym("sbuf"), 0n, sym("root_w")],
            [
              sym("while"),
              [sym(">"), [sym("load"), sym("i64"), sym("st"), 40n], 0n],
              [
                sym("let*"),
                [
                  [sym("sl"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("st"), 40n], 1n]],
                  [
                    sym("cur"),
                    sym("i64"),
                    [
                      sym("loadx"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("load"), sym("i64"), sym("st"), 24n]],
                      sym("sl"),
                      8n,
                      0n
                    ]
                  ],
                  [sym("tg"), sym("i64"), [sym("and"), sym("cur"), 7n]]
                ],
                [sym("store"), sym("i64"), sym("st"), 40n, sym("sl")],
                [
                  sym("if"),
                  [sym("=="), sym("tg"), 1n],
                  [
                    sym("let"),
                    [[sym("vr"), sym("i64"), [sym("call"), "rt_wasm_nan_vis", sym("cur"), sym("st")]]],
                    [
                      sym("if"),
                      [sym("<"), sym("vr"), 0n],
                      [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("vr"), 0n],
                      [
                        sym("let"),
                        [[sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]]]],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [
                              sym("!="),
                              [sym("call"), "rt_wasm_nan_push", [sym("load"), sym("i64"), sym("pp"), 16n], sym("st")],
                              0n
                            ],
                            [
                              sym("!="),
                              [sym("call"), "rt_wasm_nan_push", [sym("load"), sym("i64"), sym("pp"), 8n], sym("st")],
                              0n
                            ]
                          ],
                          [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tg"), 5n],
                    [
                      sym("let*"),
                      [
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 5n]]],
                        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]],
                        [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("sub"), 216n],
                        [
                          sym("let"),
                          [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8n]]],
                          [
                            sym("if"),
                            [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                            [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("=="), sym("sub"), 56n],
                            [sym("=="), sym("sub"), 88n],
                            [sym("=="), sym("sub"), 120n]
                          ],
                          [
                            sym("let"),
                            [[sym("vr"), sym("i64"), [sym("call"), "rt_wasm_nan_vis", sym("cur"), sym("st")]]],
                            [
                              sym("if"),
                              [sym("<"), sym("vr"), 0n],
                              [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]
                            ],
                            [
                              sym("if"),
                              [sym("=="), sym("vr"), 0n],
                              [
                                sym("let"),
                                [
                                  [
                                    sym("n"),
                                    sym("i64"),
                                    [
                                      sym("if"),
                                      [sym("=="), sym("sub"), 120n],
                                      [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n],
                                      [sym("load"), sym("i64"), sym("op"), 8n]
                                    ]
                                  ],
                                  [sym("k"), sym("i64"), 0n]
                                ],
                                [
                                  sym("if"),
                                  [
                                    sym("and"),
                                    [sym("=="), sym("sub"), 120n],
                                    [
                                      sym("!="),
                                      [sym("call"), "rt_wasm_nan_push", [sym("load"), sym("i64"), sym("op"), 8n], sym("st")],
                                      0n
                                    ]
                                  ],
                                  [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]
                                ],
                                [
                                  sym("while"),
                                  [sym("<"), sym("k"), sym("n")],
                                  [
                                    sym("let"),
                                    [
                                      [
                                        sym("fv"),
                                        sym("f64"),
                                        [
                                          sym("if"),
                                          [sym("=="), sym("sub"), 88n],
                                          [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("op"), sym("k"), 4n, 16n]],
                                          [sym("loadx"), sym("f64"), sym("op"), sym("k"), 8n, 16n]
                                        ]
                                      ]
                                    ],
                                    [
                                      sym("if"),
                                      [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                                      [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
                                    ]
                                  ],
                                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                                ],
                                [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("sub"), 168n],
                            [
                              sym("let"),
                              [[sym("rh"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]]],
                              [
                                sym("if"),
                                [sym("and"), [sym(">"), [sym("load"), sym("i64"), sym("op"), 8n], 0n], [sym("!="), sym("rh"), 7n]],
                                [
                                  sym("if"),
                                  [sym("!="), [sym("call"), "rt_wasm_nan_push", sym("rh"), sym("st")], 0n],
                                  [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]
                                ]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("or"), [sym("=="), sym("sub"), 104n], [sym("=="), sym("sub"), 232n]],
                              [
                                sym("let"),
                                [[sym("vr"), sym("i64"), [sym("call"), "rt_wasm_nan_vis", sym("cur"), sym("st")]]],
                                [
                                  sym("if"),
                                  [sym("<"), sym("vr"), 0n],
                                  [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]
                                ],
                                [
                                  sym("if"),
                                  [sym("=="), sym("vr"), 0n],
                                  [
                                    sym("let"),
                                    [
                                      [
                                        sym("n"),
                                        sym("i64"),
                                        [
                                          sym("if"),
                                          [sym("=="), sym("sub"), 104n],
                                          [sym("load"), sym("i64"), sym("op"), 8n],
                                          [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]
                                        ]
                                      ],
                                      [sym("k"), sym("i64"), 0n]
                                    ],
                                    [
                                      sym("while"),
                                      [sym("<"), sym("k"), sym("n")],
                                      [
                                        sym("if"),
                                        [
                                          sym("!="),
                                          [
                                            sym("call"),
                                            "rt_wasm_nan_push",
                                            [sym("loadx"), sym("i64"), sym("op"), sym("k"), 8n, 16n],
                                            sym("st")
                                          ],
                                          0n
                                        ],
                                        [sym("progn"), [sym("set!"), sym("res"), 4n], [sym("break")]]
                                      ],
                                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                                    ],
                                    [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]]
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
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), sym("st"), 8n], 64n],
              [
                sym("sys-void"),
                sym("munmap"),
                [sym("load"), sym("i64"), sym("st"), 0n],
                [sym("shl"), [sym("load"), sym("i64"), sym("st"), 8n], 3n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), sym("st"), 32n], 64n],
              [
                sym("sys-void"),
                sym("munmap"),
                [sym("load"), sym("i64"), sym("st"), 24n],
                [sym("shl"), [sym("load"), sym("i64"), sym("st"), 32n], 3n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("res"), 4n],
              [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_eq_self_fast",
        [[sym("w"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
          [sym("if"), [sym("and"), [sym("!="), sym("tg"), 1n], [sym("!="), sym("tg"), 5n]], [sym("ret"), 1n]],
          [sym("ret"), [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan", sym("w")], 0n], 1n, 0n]]
        ]
      ]
    ];
  }
}

/** Prepend `form` to `acc` when `cond-p` holds and runtime routine `rnm` exists in `rt-set`. */
// local
function xaBeWasmDietArm(condP: unknown, rtSet: unknown, rnm: unknown, form: unknown, acc: unknown): unknown {
  if ((al_truthy(condP) && (!((rtSet.get(rnm) ?? null) === null)))) {
    return cons(form, acc);
  } else {
    return acc;
  }
}

/** Build a subtype-guarded `rt_w1d_fmt_tag_len` arm when `cap-k` is set in `caps`, else a no-op. */
// local
function xaBeWasmDietFmtTagArm(caps: unknown, capK: unknown, subId: unknown, pfxLbl: unknown, off: unknown): unknown {
  if (al_truthy((caps.get(capK) ?? null))) {
    return [
      sym("if"),
      [sym("=="), sym("sub"), subId],
      [
        sym("tailcall"),
        "rt_w1d_fmt_tag_len",
        [sym("data"), pfxLbl],
        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], off]
      ]
    ];
  } else {
    return [sym("set!"), sym("sub"), sym("sub")];
  }
}

/** Subtype-pruned `rt_b_put` omitting unreachable typed-vector / map arms proven unconstructible in `caps`. */
// local
function xaBeWasmDietPutRoutine(caps: unknown, rtSet: unknown): unknown {
  const a0 = xaBeWasmDietArm((caps.get("has-u8v") ?? null), rtSet, "rt_b_u8_vec_set", [
    sym("if"),
    [sym("=="), sym("sub"), 248n],
    [sym("tailcall"), "rt_b_u8_vec_set", sym("col"), sym("k"), sym("v")]
  ], null);
  const a1 = xaBeWasmDietArm((caps.get("has-i32v") ?? null), rtSet, "rt_b_i32_vec_set", [
    sym("if"),
    [sym("=="), sym("sub"), 184n],
    [sym("tailcall"), "rt_b_i32_vec_set", sym("col"), sym("k"), sym("v")]
  ], a0);
  const a2 = xaBeWasmDietArm((caps.get("has-f32v") ?? null), rtSet, "rt_b_f32_vec_set", [
    sym("if"),
    [sym("=="), sym("sub"), 88n],
    [sym("tailcall"), "rt_b_f32_vec_set", sym("col"), sym("k"), sym("v")]
  ], a1);
  const a3 = xaBeWasmDietArm((caps.get("has-f64v") ?? null), rtSet, "rt_b_f64_vec_set", [
    sym("if"),
    [sym("=="), sym("sub"), 56n],
    [sym("tailcall"), "rt_b_f64_vec_set", sym("col"), sym("k"), sym("v")]
  ], a2);
  const a4 = xaBeWasmDietArm((caps.get("has-i64v") ?? null), rtSet, "rt_b_i64_vec_set", [
    sym("if"),
    [sym("=="), sym("sub"), 136n],
    [sym("tailcall"), "rt_b_i64_vec_set", sym("col"), sym("k"), sym("v")]
  ], a3);
  const a5 = xaBeWasmDietArm(al_or(
    (caps.get("has-vec") ?? null),
    () => al_or((caps.get("has-f64s") ?? null), () => (caps.get("has-i64s") ?? null))
  ), rtSet, "rt_b_vec_set", [
    sym("if"),
    [
      sym("or"),
      [sym("=="), sym("sub"), 104n],
      [sym("=="), sym("sub"), 120n],
      [sym("=="), sym("sub"), 152n]
    ],
    [sym("tailcall"), "rt_b_vec_set", sym("col"), sym("k"), sym("v")]
  ], a4);
  const a6 = xaBeWasmDietArm((caps.get("has-map") ?? null), rtSet, "rt_w1d_map_put_unchecked", [
    sym("if"),
    [sym("=="), sym("sub"), 168n],
    [sym("tailcall"), "rt_w1d_map_put_unchecked", sym("col"), sym("k"), sym("v")]
  ], a5);
  return [
    sym("routine"),
    "rt_b_put",
    [[sym("col"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("w"), sym("i64"), [sym("val->i64"), sym("col")]],
        [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
      ],
      (
        (a6 === null)
          ? [sym("set!"), sym("tg"), sym("tg")]
          : [
            sym("if"),
            [sym("=="), sym("tg"), 5n],
            cons(
              sym("let"),
              cons(
                [
                  [
                    sym("sub"),
                    sym("i64"),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
                  ]
                ],
                a6
              )
            )
          ]
      ),
      [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_put"], sym("w")]
    ]
  ];
}

/** Subtype-pruned `rt_b_at` omitting unreachable typed-vector / slice / raw-struct arms proven unconstructible in `caps`. */
// local
function xaBeWasmDietAtRoutine(caps: unknown, rtSet: unknown): unknown {
  const a0 = xaBeWasmDietArm((caps.get("has-u8v") ?? null), rtSet, "rt_b_u8_vec_ref", [
    sym("if"),
    [sym("=="), sym("sub"), 248n],
    [sym("tailcall"), "rt_b_u8_vec_ref", sym("col"), sym("idx")]
  ], null);
  const a1 = xaBeWasmDietArm((caps.get("has-i32v") ?? null), rtSet, "rt_b_i32_vec_ref", [
    sym("if"),
    [sym("=="), sym("sub"), 184n],
    [sym("tailcall"), "rt_b_i32_vec_ref", sym("col"), sym("idx")]
  ], a0);
  const a2 = xaBeWasmDietArm((caps.get("has-f32v") ?? null), rtSet, "rt_b_f32_vec_ref", [
    sym("if"),
    [sym("=="), sym("sub"), 88n],
    [sym("tailcall"), "rt_b_f32_vec_ref", sym("col"), sym("idx")]
  ], a1);
  const a3 = xaBeWasmDietArm((caps.get("has-f64v") ?? null), rtSet, "rt_b_f64_vec_ref", [
    sym("if"),
    [sym("=="), sym("sub"), 56n],
    [sym("tailcall"), "rt_b_f64_vec_ref", sym("col"), sym("idx")]
  ], a2);
  const a4 = xaBeWasmDietArm((caps.get("has-i64v") ?? null), rtSet, "rt_b_i64_vec_ref", [
    sym("if"),
    [sym("=="), sym("sub"), 136n],
    [sym("tailcall"), "rt_b_i64_vec_ref", sym("col"), sym("idx")]
  ], a3);
  const a5 = xaBeWasmDietArm((caps.get("has-slice") ?? null), rtSet, "rt_b_slice_ref", [
    sym("if"),
    [sym("=="), sym("sub"), 200n],
    [sym("tailcall"), "rt_b_slice_ref", sym("col"), sym("idx")]
  ], a4);
  const a6 = xaBeWasmDietArm((caps.get("has-i64s") ?? null), rtSet, "rt_w1d_raws_at", [
    sym("if"),
    [sym("=="), sym("sub"), 152n],
    [sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 1n]
  ], a5);
  const a7 = xaBeWasmDietArm((caps.get("has-f64s") ?? null), rtSet, "rt_w1d_raws_at", [
    sym("if"),
    [sym("=="), sym("sub"), 120n],
    [sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 0n]
  ], a6);
  const a8 = xaBeWasmDietArm((caps.get("has-vec") ?? null), rtSet, "rt_b_vec_ref", [
    sym("if"),
    [sym("=="), sym("sub"), 104n],
    [sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]
  ], a7);
  return [
    sym("routine"),
    "rt_b_at",
    [[sym("col"), sym("val")], [sym("idx"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("w"), sym("i64"), [sym("val->i64"), sym("col")]],
        [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
      ],
      [
        sym("if"),
        [sym("=="), sym("tg"), 2n],
        [sym("tailcall"), "rt_b_char_code_at", sym("col"), sym("idx")]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("tg"), 1n], [sym("=="), sym("w"), 7n]],
        [sym("tailcall"), "rt_b_nth", sym("idx"), sym("col")]
      ],
      (
        (a8 === null)
          ? [sym("set!"), sym("tg"), sym("tg")]
          : [
            sym("if"),
            [sym("=="), sym("tg"), 5n],
            cons(
              sym("let"),
              cons(
                [
                  [
                    sym("sub"),
                    sym("i64"),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
                  ]
                ],
                a8
              )
            )
          ]
      ),
      [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_at"], sym("w")]
    ]
  ];
}

/** Subtype-pruned `rt_b_str` omitting `rt_b_f64_to_str` and `rt_b_slice_to_string` when unconstructible. */
// local
function xaBeWasmDietStrRoutine(caps: unknown, rtSet: unknown): unknown {
  const a0 = xaBeWasmDietArm((caps.get("has-f64") ?? null), rtSet, "rt_b_f64_to_str", [sym("if"), [sym("=="), sym("sub"), 216n], [sym("tailcall"), "rt_b_f64_to_str", sym("x")]], null);
  const a1 = xaBeWasmDietArm((caps.get("has-slice") ?? null), rtSet, "rt_b_slice_to_string", [sym("if"), [sym("=="), sym("sub"), 200n], [sym("tailcall"), "rt_b_slice_to_string", sym("x")]], a0);
  return [
    sym("routine"),
    "rt_b_str",
    [[sym("x"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
        [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
      ],
      [sym("if"), [sym("=="), sym("tg"), 2n], [sym("ret"), sym("x")]],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("tg"), 6n]],
        [sym("tailcall"), "rt_b_number_to_string", sym("x")]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("tg"), 3n], [sym("=="), sym("w"), 7n]],
        [sym("tailcall"), "rt_b_symbol_to_string", sym("x")]
      ],
      (
        (a1 === null)
          ? [sym("set!"), sym("tg"), sym("tg")]
          : [
            sym("if"),
            [sym("=="), sym("tg"), 5n],
            cons(
              sym("let"),
              cons(
                [
                  [
                    sym("sub"),
                    sym("i64"),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
                  ]
                ],
                a1
              )
            )
          ]
      ),
      [sym("tailcall"), "rt_b_format_sexp", sym("x")]
    ]
  ];
}

/** Subtype-pruned `rt_w1d_fmt_inner` omitting unreachable float, symbol, slice, typed-vec, map, pid, and vec arms. */
// local
function xaBeWasmDietFmtInnerRoutine(caps: unknown, rtSet: unknown): unknown {
  const noop = [sym("set!"), sym("sub"), sym("sub")];
  const f64Arm = (
    (al_truthy((caps.get("has-f64") ?? null)) &&
      (!((rtSet.get("rt_b_f64_to_str") ?? null) === null)))
      ? [
        sym("if"),
        [sym("=="), sym("sub"), 216n],
        [sym("ret"), [sym("call-rt"), "rt_b_f64_to_str", sym("x")]]
      ]
      : noop
  );
  const symArm = (
    al_truthy((caps.get("uses-syms") ?? null))
      ? [sym("if"), [sym("=="), sym("tg"), 3n], [sym("tailcall"), "rt_w1d_fmt_sym", sym("x")]]
      : [sym("set!"), sym("tg"), sym("tg")]
  );
  const slcArm = (
    al_truthy((caps.get("has-slice") ?? null))
      ? [sym("if"), [sym("=="), sym("sub"), 200n], [sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 1n]]
      : noop
  );
  const mapArm = xaBeWasmDietFmtTagArm(caps, "has-map", 168n, "rt_d_fmt_map_pfx", 8n);
  const i64vArm = xaBeWasmDietFmtTagArm(caps, "has-i64v", 136n, "rt_d_fmt_i64v_pfx", 8n);
  const f64vArm = xaBeWasmDietFmtTagArm(caps, "has-f64v", 56n, "rt_d_fmt_f64v_pfx", 8n);
  const f32vArm = xaBeWasmDietFmtTagArm(caps, "has-f32v", 88n, "rt_d_fmt_f32v_pfx", 8n);
  const i32vArm = xaBeWasmDietFmtTagArm(caps, "has-i32v", 184n, "rt_d_fmt_i32v_pfx", 8n);
  const u8vArm = xaBeWasmDietFmtTagArm(caps, "has-u8v", 248n, "rt_d_fmt_u8v_pfx", 8n);
  const pidArm = (
    al_truthy((caps.get("has-pid") ?? null))
      ? [
        sym("if"),
        [sym("=="), sym("sub"), 72n],
        [
          sym("let*"),
          [
            [sym("pv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]],
            [sym("ns"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", [sym("shr"), sym("pv"), 32n]]],
            [sym("ls"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", [sym("and"), sym("pv"), 4294967295n]]],
            [
              sym("s1"),
              sym("val"),
              [sym("call"), "rt_str_append2", [sym("data"), "rt_d_fmt_pid_pfx"], sym("ns")]
            ],
            [sym("s2"), sym("val"), [sym("call"), "rt_str_append2", sym("s1"), [sym("data"), "rt_d_fmt_dotch"]]],
            [sym("s3"), sym("val"), [sym("call"), "rt_str_append2", sym("s2"), sym("ls")]]
          ],
          [sym("tailcall"), "rt_str_append2", sym("s3"), [sym("data"), "rt_d_fmt_gt"]]
        ]
      ]
      : noop
  );
  const ebArm = xaBeWasmDietFmtTagArm(caps, "has-ext-bytes", 64n, "rt_d_fmt_eb_pfx", 24n);
  const mbArm = (
    al_truthy((caps.get("has-mut-bytes") ?? null))
      ? [sym("if"), [sym("=="), sym("sub"), 96n], [sym("ret"), [sym("data"), "rt_d_fmt_mb"]]]
      : noop
  );
  const vecArm = (
    al_truthy((caps.get("has-vec") ?? null))
      ? [
        sym("if"),
        [sym("=="), sym("sub"), 104n],
        [
          sym("let"),
          [
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]],
            [sym("rchunks"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_vec_open"], [null]]],
            [sym("tot"), sym("i64"), 2n],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("if"),
              [sym(">"), sym("i"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_sp"], sym("rchunks")]],
                [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1n]]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("el"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 5n]],
                    sym("i"),
                    8n,
                    16n
                  ]
                ],
                [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("el")]]
              ],
              [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
              [
                sym("set!"),
                sym("tot"),
                [
                  sym("+"),
                  sym("tot"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("es")], 2n]], 8n]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("set!"),
            sym("rchunks"),
            [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], sym("rchunks")]
          ],
          [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), [sym("+"), sym("tot"), 1n]]
        ]
      ]
      : noop
  );
  const rawsArm = (
    ((al_truthy((caps.get("has-f64s") ?? null)) || al_truthy((caps.get("has-i64s") ?? null))) &&
      (!((rtSet.get("rt_w1d_i64_to_val") ?? null) === null)))
      ? [
        sym("if"),
        [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
        [
          sym("let"),
          [
            [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n], 3n]],
            [sym("rchunks"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_vec_open"], [null]]],
            [sym("tot"), sym("i64"), 2n],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("if"),
              [sym(">"), sym("i"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_sp"], sym("rchunks")]],
                [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("oc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("x")], 5n]],
                [
                  sym("el"),
                  sym("val"),
                  [
                    sym("if"),
                    [sym("=="), sym("i"), 0n],
                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("oc")], 8n],
                    (
                      (al_truthy((caps.get("has-f64s") ?? null)) && (!((rtSet.get("rt_f64_box") ?? null) === null)))
                        ? [
                          sym("if"),
                          [sym("=="), sym("sub"), 120n],
                          [
                            sym("call"),
                            "rt_f64_box",
                            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8n, 8n]
                          ],
                          [
                            sym("call"),
                            "rt_w1d_i64_to_val",
                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8n, 8n]
                          ]
                        ]
                        : [
                          sym("call"),
                          "rt_w1d_i64_to_val",
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8n, 8n]
                        ]
                    )
                  ]
                ],
                [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("el")]]
              ],
              [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
              [
                sym("set!"),
                sym("tot"),
                [
                  sym("+"),
                  sym("tot"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("es")], 2n]], 8n]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("set!"),
            sym("rchunks"),
            [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], sym("rchunks")]
          ],
          [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), [sym("+"), sym("tot"), 1n]]
        ]
      ]
      : noop
  );
  return [
    sym("routine"),
    "rt_w1d_fmt_inner",
    [[sym("x"), sym("val")]],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
        [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
      ],
      [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [sym("data"), "rt_d_nil"]]],
      [
        sym("if"),
        [sym("=="), sym("w"), [sym("val->i64"), [sym("true")]]],
        [sym("ret"), [sym("data"), "rt_d_t"]]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("tg"), 6n]],
        [sym("tailcall"), "rt_b_number_to_string", sym("x")]
      ],
      [sym("if"), [sym("=="), sym("tg"), 2n], [sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 0n]],
      symArm,
      [sym("if"), [sym("=="), sym("tg"), 4n], [sym("ret"), [sym("data"), "rt_d_clo_str"]]],
      [sym("if"), [sym("=="), sym("tg"), 1n], [sym("tailcall"), "rt_w1d_fmt_list", sym("x")]],
      [
        sym("if"),
        [sym("=="), sym("tg"), 5n],
        [
          sym("let*"),
          [
            [sym("op_i"), sym("i64"), [sym("-"), sym("w"), 5n]],
            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 0n]],
            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
          ],
          f64Arm,
          slcArm,
          mapArm,
          i64vArm,
          f64vArm,
          f32vArm,
          i32vArm,
          u8vArm,
          [sym("if"), [sym("=="), sym("sub"), 176n], [sym("ret"), [sym("data"), "rt_d_fmt_fut"]]],
          ebArm,
          mbArm,
          pidArm,
          vecArm,
          rawsArm
        ]
      ],
      [sym("ret"), [sym("data"), "rt_d_obj_str"]]
    ]
  ];
}

/** Build one zero-float stub routine `(a val) (b val) -> val` raising `rt_err_not_num`. */
// local
function xaBeWasmDietNoF64One(nm: unknown): unknown {
  return [
    sym("routine"),
    nm,
    [[sym("a"), sym("val")], [sym("b"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [sym("call-void"), "rt_err_not_num"],
    [sym("ret"), [null]]
  ];
}

/** Zero-float stubs for `rt_b_f64_{add,sub,mul,div}` when `has-f64` is provably false. */
// local
function xaBeWasmDietNoF64Arith(rtSet: unknown): unknown {
  const r0 = (
    (!((rtSet.get("rt_b_f64_div") ?? null) === null))
      ? [xaBeWasmDietNoF64One("rt_b_f64_div")]
      : null
  );
  const r1 = (
    (!((rtSet.get("rt_b_f64_mul") ?? null) === null))
      ? cons(xaBeWasmDietNoF64One("rt_b_f64_mul"), r0)
      : r0
  );
  const r2 = (
    (!((rtSet.get("rt_b_f64_sub") ?? null) === null))
      ? cons(xaBeWasmDietNoF64One("rt_b_f64_sub"), r1)
      : r1
  );
  if ((!((rtSet.get("rt_b_f64_add") ?? null) === null))) {
    return cons(xaBeWasmDietNoF64One("rt_b_f64_add"), r2);
  } else {
    return r2;
  }
}

/**
 * Compact HAMT map entrypoints delegating to the generic `rt_w1d_map_put_slow` / `rt_w1d_map_find_slow` routines,
 * dropping ~16 KiB of duplicated 2-level unrolled native-x64 HAMT specializations while keeping exact semantics.
 */
// local
function xaBeWasmDietHamtRoutines(rtSet: unknown): unknown {
  const hasErr = al_bool((!((rtSet.get("rt_w1d_err_not_map_val") ?? null) === null)));
  const p0 = (
    (al_truthy(hasErr) && (!((rtSet.get("rt_w1d_map_put_slow") ?? null) === null)))
      ? [
        [
          sym("routine"),
          "rt_w1d_map_put_unchecked",
          [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("noguard")],
          [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
        ],
        [
          sym("routine"),
          "rt_b_map_put",
          [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("noguard")],
          [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("w"), 7n], 5n],
                [
                  sym("!="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
                  168n
                ]
              ],
              [sym("tailcall"), "rt_w1d_err_not_map_val"]
            ],
            [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
          ]
        ],
        [
          sym("routine"),
          "rt_fbip_map_put",
          [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("noguard")],
          [sym("tailcall"), "rt_b_map_put", sym("m"), sym("k"), sym("v")]
        ]
      ]
      : null
  );
  const g0 = (
    (al_truthy(hasErr) && (!((rtSet.get("rt_w1d_map_find_slow") ?? null) === null)))
      ? [
        [
          sym("routine"),
          "rt_b_map_get_raw",
          [[sym("m"), sym("val")], [sym("k"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("noguard")],
          [
            sym("let"),
            [
              [
                sym("r"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]
              ]
            ],
            [sym("if"), [sym("=="), [sym("val->i64"), sym("r")], 7n], [sym("ret"), [null]]],
            [sym("tailcall"), "rt_w1d_map_find_slow", sym("r"), sym("k"), 1n]
          ]
        ],
        [
          sym("routine"),
          "rt_b_map_has_raw",
          [[sym("m"), sym("val")], [sym("k"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("noguard")],
          [
            sym("let"),
            [
              [
                sym("r"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]
              ]
            ],
            [sym("if"), [sym("=="), [sym("val->i64"), sym("r")], 7n], [sym("ret"), [null]]],
            [sym("tailcall"), "rt_w1d_map_find_slow", sym("r"), sym("k"), 2n]
          ]
        ],
        [
          sym("routine"),
          "rt_b_map_get",
          [[sym("m"), sym("val")], [sym("k"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("noguard")],
          [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("w"), 7n], 5n],
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 248n], 168n]
              ],
              [sym("tailcall"), "rt_w1d_err_not_map_val"]
            ],
            [sym("tailcall"), "rt_b_map_get_raw", sym("m"), sym("k")]
          ]
        ],
        [
          sym("routine"),
          "rt_b_map_has",
          [[sym("m"), sym("val")], [sym("k"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("noguard")],
          [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("w"), 7n], 5n],
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 248n], 168n]
              ],
              [sym("tailcall"), "rt_w1d_err_not_map_val"]
            ],
            [sym("tailcall"), "rt_b_map_has_raw", sym("m"), sym("k")]
          ]
        ]
      ]
      : null
  );
  return xaAppendFast(p0, g0);
}

/** Build one typed-vector comparison arm for `rt_w1d_key_cmp_atom` (gated on `cap-k` in `caps`). */
// local
function xaBeWasmDietCmpVecArm(caps: unknown, capK: unknown, rank: unknown, step: unknown): unknown {
  if ((!(al_truthy((caps.get(capK) ?? null))))) {
    return [sym("set!"), sym("ra"), sym("ra")];
  } else {
    return [
      sym("if"),
      [sym("=="), sym("ra"), rank],
      [
        sym("let*"),
        [
          [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]]],
          [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]]],
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("oa"), 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), sym("ob"), 8n]]
        ],
        [sym("if"), [sym("<"), sym("la"), sym("lb")], [sym("ret"), -1n]],
        [sym("if"), [sym(">"), sym("la"), sym("lb")], [sym("ret"), 1n]],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("la")],
            step,
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ];
  }
}

/**
 * Subtype-pruned `rt_w1d_key_cmp_atom` omitting unconstructible vector/slice/float/symbol arms and avoiding `rt_b_str`
 * on rank-10 atoms when `has-pid` is false (`#<fn>` < `#<future>` < `#<obj>` matches `rt_b_str` order exactly).
 */
// local
function xaBeWasmDietKeyCmpAtomRoutine(caps: unknown): unknown {
  const noop = [sym("set!"), sym("ra"), sym("ra")];
  return [
    sym("routine"),
    "rt_w1d_key_cmp_atom",
    [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("ra"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("if"), [sym("=="), sym("ra"), 0n], [sym("tailcall"), "rt_w1d_cmp_num", sym("a"), sym("b")]],
    (
      al_truthy((caps.get("has-f64") ?? null))
        ? [
          sym("if"),
          [sym("=="), sym("ra"), 1n],
          [
            sym("tailcall"),
            "rt_w1d_cmp_f64",
            [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]], 8n],
            [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]], 8n]
          ]
        ]
        : noop
    ),
    [sym("if"), [sym("=="), sym("ra"), 2n], [sym("tailcall"), "rt_w1d_cmp_str", sym("a"), sym("b")]],
    (
      al_truthy((caps.get("uses-syms") ?? null))
        ? [
          sym("if"),
          [sym("=="), sym("ra"), 3n],
          [
            sym("let"),
            [
              [sym("sa"), sym("val"), [sym("call"), "rt_b_symbol_to_string", sym("a")]],
              [sym("sb"), sym("val"), [sym("call"), "rt_b_symbol_to_string", sym("b")]]
            ],
            [sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
          ]
        ]
        : noop
    ),
    [sym("if"), [sym("=="), sym("ra"), 4n], [sym("ret"), 0n]],
    (
      al_truthy((caps.get("has-slice") ?? null))
        ? [
          sym("if"),
          [sym("=="), sym("ra"), 8n],
          [
            sym("let*"),
            [
              [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]]],
              [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]]],
              [sym("sa"), sym("val"), [sym("load"), sym("val"), sym("oa"), 8n]],
              [sym("sb"), sym("val"), [sym("load"), sym("val"), sym("ob"), 8n]]
            ],
            [
              sym("tailcall"),
              "rt_w1d_cmp_bytes",
              [
                sym("+"),
                [sym("-"), [sym("val->i64"), sym("sa")], 2n],
                [sym("+"), 16n, [sym("load"), sym("i64"), sym("oa"), 16n]]
              ],
              [sym("load"), sym("i64"), sym("oa"), 24n],
              [
                sym("+"),
                [sym("-"), [sym("val->i64"), sym("sb")], 2n],
                [sym("+"), 16n, [sym("load"), sym("i64"), sym("ob"), 16n]]
              ],
              [sym("load"), sym("i64"), sym("ob"), 24n]
            ]
          ]
        ]
        : noop
    ),
    xaBeWasmDietCmpVecArm(caps, "has-i64v", 9n, [
      sym("let"),
      [
        [sym("va"), sym("i64"), [sym("loadx"), sym("i64"), sym("oa"), sym("i"), 8n, 16n]],
        [sym("vb"), sym("i64"), [sym("loadx"), sym("i64"), sym("ob"), sym("i"), 8n, 16n]]
      ],
      [sym("if"), [sym("<"), sym("va"), sym("vb")], [sym("ret"), -1n]],
      [sym("if"), [sym(">"), sym("va"), sym("vb")], [sym("ret"), 1n]]
    ]),
    xaBeWasmDietCmpVecArm(caps, "has-f64v", 11n, [
      sym("let"),
      [
        [
          sym("cf"),
          sym("i64"),
          [
            sym("call"),
            "rt_w1d_cmp_f64",
            [sym("loadx"), sym("f64"), sym("oa"), sym("i"), 8n, 16n],
            [sym("loadx"), sym("f64"), sym("ob"), sym("i"), 8n, 16n]
          ]
        ]
      ],
      [sym("if"), [sym("!="), sym("cf"), 0n], [sym("ret"), sym("cf")]]
    ]),
    xaBeWasmDietCmpVecArm(caps, "has-f32v", 12n, [
      sym("let"),
      [
        [
          sym("cf"),
          sym("i64"),
          [
            sym("call"),
            "rt_w1d_cmp_f64",
            [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("oa"), sym("i"), 4n, 16n]],
            [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("ob"), sym("i"), 4n, 16n]]
          ]
        ]
      ],
      [sym("if"), [sym("!="), sym("cf"), 0n], [sym("ret"), sym("cf")]]
    ]),
    xaBeWasmDietCmpVecArm(caps, "has-i32v", 13n, [
      sym("let"),
      [
        [
          sym("va"),
          sym("i64"),
          [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("oa"), sym("i"), 4n, 16n]]
        ],
        [
          sym("vb"),
          sym("i64"),
          [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ob"), sym("i"), 4n, 16n]]
        ]
      ],
      [sym("if"), [sym("<"), sym("va"), sym("vb")], [sym("ret"), -1n]],
      [sym("if"), [sym(">"), sym("va"), sym("vb")], [sym("ret"), 1n]]
    ]),
    xaBeWasmDietCmpVecArm(caps, "has-u8v", 14n, [
      sym("let"),
      [
        [
          sym("va"),
          sym("i64"),
          [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("oa"), sym("i"), 1n, 16n]]
        ],
        [
          sym("vb"),
          sym("i64"),
          [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("ob"), sym("i"), 1n, 16n]]
        ]
      ],
      [sym("if"), [sym("<"), sym("va"), sym("vb")], [sym("ret"), -1n]],
      [sym("if"), [sym(">"), sym("va"), sym("vb")], [sym("ret"), 1n]]
    ]),
    (
      al_truthy((caps.get("has-pid") ?? null))
        ? [
          sym("let*"),
          [
            [sym("sa"), sym("val"), [sym("call"), "rt_b_str", sym("a")]],
            [sym("sb"), sym("val"), [sym("call"), "rt_b_str", sym("b")]]
          ],
          [sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
        ]
        : [
          sym("let*"),
          [
            [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
            [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
            [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7n]],
            [sym("tb"), sym("i64"), [sym("and"), sym("wb"), 7n]],
            [
              sym("ka"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("ta"), 4n],
                0n,
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("ta"), 5n],
                    [
                      sym("=="),
                      [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 0n], 248n],
                      176n
                    ]
                  ],
                  1n,
                  2n
                ]
              ]
            ],
            [
              sym("kb"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("tb"), 4n],
                0n,
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("tb"), 5n],
                    [
                      sym("=="),
                      [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 0n], 248n],
                      176n
                    ]
                  ],
                  1n,
                  2n
                ]
              ]
            ]
          ],
          [
            sym("ret"),
            [
              sym("if"),
              [sym("<"), sym("ka"), sym("kb")],
              -1n,
              [sym("if"), [sym(">"), sym("ka"), sym("kb")], 1n, 0n]
            ]
          ]
        ]
    )
  ];
}

/**
 * Compact Wasm32 f32 dot/sum kernels without software FMA, preserving exact 16-acc tiled reduction parity for m >= 8.
 * Exact IEEE-754 parity: f32->f64(a)*f32->f64(b) has at most 48 significand bits (exact in f64), so fadd(fmul) == fma.
 */
// local
function xaBeWasmDietF32DotRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f32_red_chunk",
      [
        [sym("a"), sym("val")],
        [sym("b"), sym("val")],
        [sym("start"), sym("i64")],
        [sym("m"), sym("i64")],
        [sym("has_avx"), sym("i64")],
        [sym("dot"), sym("i64")]
      ],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("pa"),
            sym("ptr"),
            [
              sym("i64->ptr"),
              [
                sym("+"),
                [sym("+"), [sym("-"), [sym("val->i64"), sym("a")], 5n], 16n],
                [sym("shl"), sym("start"), 2n]
              ]
            ]
          ],
          [
            sym("pb"),
            sym("ptr"),
            [
              sym("i64->ptr"),
              [
                sym("+"),
                [sym("+"), [sym("-"), [sym("val->i64"), sym("b")], 5n], 16n],
                [sym("shl"), sym("start"), 2n]
              ]
            ]
          ],
          [sym("k"), sym("i64"), 0n],
          [sym("acc"), sym("f64"), [sym("f"), 0.0]]
        ],
        [
          sym("if"),
          [sym(">="), sym("m"), 8n],
          [
            sym("let"),
            [
              [sym("ys"), sym("ptr"), [sym("alloca"), 128n]],
              [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16n]],
              [sym("j"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), 16n],
              [sym("storex"), sym("i64"), sym("ys"), sym("j"), 8n, 0n, 0n],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("lim16")],
              [sym("set!"), sym("j"), 0n],
              [
                sym("if"),
                [sym("!="), sym("dot"), 0n],
                [
                  sym("while"),
                  [sym("<"), sym("j"), 16n],
                  [
                    sym("storex"),
                    sym("f64"),
                    sym("ys"),
                    sym("j"),
                    8n,
                    0n,
                    [
                      sym("fadd"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pa"), sym("j"), 4n, 0n]],
                        [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pb"), sym("j"), 4n, 0n]]
                      ],
                      [sym("loadx"), sym("f64"), sym("ys"), sym("j"), 8n, 0n]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("j"), 16n],
                  [
                    sym("storex"),
                    sym("f64"),
                    sym("ys"),
                    sym("j"),
                    8n,
                    0n,
                    [
                      sym("fadd"),
                      [sym("loadx"), sym("f64"), sym("ys"), sym("j"), 8n, 0n],
                      [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pa"), sym("j"), 4n, 0n]]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ]
              ],
              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
              [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64n]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("y0"),
                  sym("f64"),
                  [
                    sym("fadd"),
                    [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 0n], [sym("load"), sym("f64"), sym("ys"), 32n]],
                    [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 64n], [sym("load"), sym("f64"), sym("ys"), 96n]]
                  ]
                ],
                [
                  sym("y1"),
                  sym("f64"),
                  [
                    sym("fadd"),
                    [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 8n], [sym("load"), sym("f64"), sym("ys"), 40n]],
                    [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 72n], [sym("load"), sym("f64"), sym("ys"), 104n]]
                  ]
                ],
                [
                  sym("y2"),
                  sym("f64"),
                  [
                    sym("fadd"),
                    [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 16n], [sym("load"), sym("f64"), sym("ys"), 48n]],
                    [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 80n], [sym("load"), sym("f64"), sym("ys"), 112n]]
                  ]
                ],
                [
                  sym("y3"),
                  sym("f64"),
                  [
                    sym("fadd"),
                    [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 24n], [sym("load"), sym("f64"), sym("ys"), 56n]],
                    [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 88n], [sym("load"), sym("f64"), sym("ys"), 120n]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("dot"), 0n],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("k"), 4n], sym("m")],
                  [
                    sym("set!"),
                    sym("y0"),
                    [
                      sym("fadd"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]]
                      ],
                      sym("y0")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y1"),
                    [
                      sym("fadd"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 4n]],
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 4n]]
                      ],
                      sym("y1")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y2"),
                    [
                      sym("fadd"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 8n]],
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 8n]]
                      ],
                      sym("y2")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y3"),
                    [
                      sym("fadd"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 12n]],
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 12n]]
                      ],
                      sym("y3")
                    ]
                  ],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16n]],
                  [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 16n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 4n]]
                ],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("k"), 4n], sym("m")],
                  [
                    sym("set!"),
                    sym("y0"),
                    [sym("fadd"), sym("y0"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]]]
                  ],
                  [
                    sym("set!"),
                    sym("y1"),
                    [sym("fadd"), sym("y1"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 4n]]]
                  ],
                  [
                    sym("set!"),
                    sym("y2"),
                    [sym("fadd"), sym("y2"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 8n]]]
                  ],
                  [
                    sym("set!"),
                    sym("y3"),
                    [sym("fadd"), sym("y3"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 12n]]]
                  ],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 4n]]
                ]
              ],
              [
                sym("set!"),
                sym("acc"),
                [
                  sym("fadd"),
                  [sym("fadd"), [sym("fadd"), [sym("fadd"), sym("acc"), sym("y0")], sym("y1")], sym("y2")],
                  sym("y3")
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("dot"), 0n],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("m")],
            [
              sym("set!"),
              sym("acc"),
              [
                sym("fadd"),
                sym("acc"),
                [
                  sym("fmul"),
                  [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                  [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]]
                ]
              ]
            ],
            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4n]],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("m")],
            [
              sym("set!"),
              sym("acc"),
              [sym("fadd"), sym("acc"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]]]
            ],
            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_dot32_sc",
      [[sym("qp"), sym("i64")], [sym("rp"), sym("i64")], [sym("dim"), sym("i64")]],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("acc"), sym("ptr"), [sym("alloca"), 128n]],
          [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
          [sym("pr"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
          [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16n]],
          [sym("j"), sym("i64"), 0n],
          [sym("k"), sym("i64"), 0n],
          [sym("d"), sym("f64"), [sym("f"), 0.0]]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), 16n],
          [sym("storex"), sym("f64"), sym("acc"), sym("j"), 8n, 0n, [sym("f"), 0.0]],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("lim16")],
          [sym("set!"), sym("j"), 0n],
          [
            sym("while"),
            [sym("<"), sym("j"), 16n],
            [
              sym("storex"),
              sym("f64"),
              sym("acc"),
              sym("j"),
              8n,
              0n,
              [
                sym("f32->f64"),
                [
                  sym("f64->f32"),
                  [
                    sym("fadd"),
                    [
                      sym("fmul"),
                      [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4n, 0n]],
                      [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4n, 0n]]
                    ],
                    [sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8n, 0n]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
          ],
          [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64n]],
          [sym("set!"), sym("pr"), [sym("ptr+"), sym("pr"), 64n]],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
        ],
        [
          sym("if"),
          [sym("<="), [sym("+"), sym("k"), 8n], sym("dim")],
          [
            sym("progn"),
            [sym("set!"), sym("j"), 0n],
            [
              sym("while"),
              [sym("<"), sym("j"), 8n],
              [
                sym("storex"),
                sym("f64"),
                sym("acc"),
                sym("j"),
                8n,
                0n,
                [
                  sym("f32->f64"),
                  [
                    sym("f64->f32"),
                    [
                      sym("fadd"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4n, 0n]],
                        [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4n, 0n]]
                      ],
                      [sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8n, 0n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 32n]],
            [sym("set!"), sym("pr"), [sym("ptr+"), sym("pr"), 32n]],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
          ]
        ],
        [sym("set!"), sym("j"), 0n],
        [
          sym("while"),
          [sym("<"), sym("j"), 8n],
          [
            sym("storex"),
            sym("f64"),
            sym("acc"),
            sym("j"),
            8n,
            0n,
            [
              sym("f32->f64"),
              [
                sym("f64->f32"),
                [
                  sym("fadd"),
                  [sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8n, 0n],
                  [sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8n, 64n]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [
          sym("set!"),
          sym("d"),
          [
            sym("fadd"),
            [
              sym("fadd"),
              [sym("fadd"), [sym("load"), sym("f64"), sym("acc"), 0n], [sym("load"), sym("f64"), sym("acc"), 32n]],
              [
                sym("fadd"),
                [sym("load"), sym("f64"), sym("acc"), 16n],
                [sym("load"), sym("f64"), sym("acc"), 48n]
              ]
            ],
            [
              sym("fadd"),
              [sym("fadd"), [sym("load"), sym("f64"), sym("acc"), 8n], [sym("load"), sym("f64"), sym("acc"), 40n]],
              [
                sym("fadd"),
                [sym("load"), sym("f64"), sym("acc"), 24n],
                [sym("load"), sym("f64"), sym("acc"), 56n]
              ]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("dim")],
          [
            sym("set!"),
            sym("d"),
            [
              sym("fadd"),
              sym("d"),
              [
                sym("fmul"),
                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pq"), 0n]],
                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pr"), 0n]]
              ]
            ]
          ],
          [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 4n]],
          [sym("set!"), sym("pr"), [sym("ptr+"), sym("pr"), 4n]],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ],
        [sym("ret"), sym("d")]
      ]
    ]
  ];
}

/** Compact multi-block Wasm32 SHA-256 compressor (4x-unrolled rotr32 fused schedule, single exit wbuf wipe). */
// local
function xaBeWasmDietCompactSha256Routine(): unknown {
  const stvars = [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")];
  const r0_3 = xaAirRtW1dShaRoundsLoop(0n, 4n, null, stvars, null);
  const r_sched4 = xaAirRtW1dShaRoundsLoop(0n, 4n, true, stvars, null);
  const swap4 = [
    sym("let"),
    [
      [sym("ta"), sym("i64"), sym("a")],
      [sym("tb"), sym("i64"), sym("b")],
      [sym("tc"), sym("i64"), sym("c")],
      [sym("td"), sym("i64"), sym("d")]
    ],
    [sym("set!"), sym("a"), sym("e")],
    [sym("set!"), sym("b"), sym("f")],
    [sym("set!"), sym("c"), sym("g")],
    [sym("set!"), sym("d"), sym("h")],
    [sym("set!"), sym("e"), sym("ta")],
    [sym("set!"), sym("f"), sym("tb")],
    [sym("set!"), sym("g"), sym("tc")],
    [sym("set!"), sym("h"), sym("td")]
  ];
  return [
    [
      sym("routine"),
      "rt_w1d_sha256_blocks_scalar",
      [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")], [sym("nblks"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("<="), sym("nblks"), 0n], [sym("ret")]],
      [
        sym("let"),
        [
          [sym("wbuf"), sym("ptr"), [sym("alloca"), 256n]],
          [sym("kbase"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_k64"]]]],
          [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
          [sym("nrem"), sym("i64"), sym("nblks")],
          [sym("h0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 0n]]],
          [sym("h1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 4n]]],
          [sym("h2"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 8n]]],
          [sym("h3"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 12n]]],
          [sym("h4"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 16n]]],
          [sym("h5"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 20n]]],
          [sym("h6"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 24n]]],
          [sym("h7"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 28n]]]
        ],
        [
          sym("while"),
          [sym(">"), sym("nrem"), 0n],
          [
            sym("let"),
            [
              [sym("kptr"), sym("ptr"), sym("kbase")],
              [sym("wp"), sym("ptr"), sym("wbuf")],
              [sym("a"), sym("i64"), sym("h0")],
              [sym("b"), sym("i64"), sym("h1")],
              [sym("c"), sym("i64"), sym("h2")],
              [sym("d"), sym("i64"), sym("h3")],
              [sym("e"), sym("i64"), sym("h4")],
              [sym("f"), sym("i64"), sym("h5")],
              [sym("g"), sym("i64"), sym("h6")],
              [sym("h"), sym("i64"), sym("h7")],
              [sym("rem"), sym("i64"), 4n]
            ],
            [
              sym("progn"),
              [
                sym("while"),
                [sym(">"), sym("rem"), 0n],
                [
                  sym("progn"),
                  cons(
                    sym("let"),
                    cons(
                      [
                        [sym("q01"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), 0n]]],
                        [sym("q23"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), 8n]]]
                      ],
                      r0_3
                    )
                  ),
                  swap4,
                  [sym("set!"), sym("bp"), [sym("ptr+"), sym("bp"), 16n]],
                  [sym("set!"), sym("wp"), [sym("ptr+"), sym("wp"), 16n]],
                  [sym("set!"), sym("kptr"), [sym("ptr+"), sym("kptr"), 32n]],
                  [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1n]]
                ]
              ],
              [sym("set!"), sym("rem"), 12n],
              [
                sym("while"),
                [sym(">"), sym("rem"), 0n],
                cons(
                  sym("progn"),
                  append(
                    r_sched4,
                    [
                      swap4,
                      [sym("set!"), sym("wp"), [sym("ptr+"), sym("wp"), 16n]],
                      [sym("set!"), sym("kptr"), [sym("ptr+"), sym("kptr"), 32n]],
                      [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1n]]
                    ]
                  )
                )
              ],
              [sym("set!"), sym("h0"), [sym("+"), sym("h0"), sym("a")]],
              [sym("set!"), sym("h1"), [sym("+"), sym("h1"), sym("b")]],
              [sym("set!"), sym("h2"), [sym("+"), sym("h2"), sym("c")]],
              [sym("set!"), sym("h3"), [sym("+"), sym("h3"), sym("d")]],
              [sym("set!"), sym("h4"), [sym("+"), sym("h4"), sym("e")]],
              [sym("set!"), sym("h5"), [sym("+"), sym("h5"), sym("f")]],
              [sym("set!"), sym("h6"), [sym("+"), sym("h6"), sym("g")]],
              [sym("set!"), sym("h7"), [sym("+"), sym("h7"), sym("h")]],
              [sym("set!"), sym("nrem"), [sym("-"), sym("nrem"), 1n]]
            ]
          ]
        ],
        [sym("store"), sym("i32"), sym("st"), 0n, [sym("trunc"), sym("i32"), sym("h0")]],
        [sym("store"), sym("i32"), sym("st"), 4n, [sym("trunc"), sym("i32"), sym("h1")]],
        [sym("store"), sym("i32"), sym("st"), 8n, [sym("trunc"), sym("i32"), sym("h2")]],
        [sym("store"), sym("i32"), sym("st"), 12n, [sym("trunc"), sym("i32"), sym("h3")]],
        [sym("store"), sym("i32"), sym("st"), 16n, [sym("trunc"), sym("i32"), sym("h4")]],
        [sym("store"), sym("i32"), sym("st"), 20n, [sym("trunc"), sym("i32"), sym("h5")]],
        [sym("store"), sym("i32"), sym("st"), 24n, [sym("trunc"), sym("i32"), sym("h6")]],
        [sym("store"), sym("i32"), sym("st"), 28n, [sym("trunc"), sym("i32"), sym("h7")]],
        [
          sym("let"),
          [[sym("wbase"), sym("i64"), [sym("ptr->i64"), sym("wbuf")]], [sym("wi"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("wi"), 256n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wbase"), sym("wi")]], 0n, 0n],
            [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 8n]]
          ]
        ],
        [sym("fence")],
        [sym("ret")]
      ]
    ]
  ];
}

/** Compact Wasm32 `rt_w1d_heap_down_max` and `rt_b_bytes_concat` under `--wasm-compact`. */
// local
function xaBeWasmDietCompactHeapRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_wasm_pair_lt",
      [[sym("k1"), sym("f64")], [sym("p1"), sym("f64")], [sym("k2"), sym("f64")], [sym("p2"), sym("f64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("f<"), sym("k1"), sym("k2")], [sym("ret"), 1n]],
      [sym("if"), [sym("f<"), sym("k2"), sym("k1")], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [
            sym("a"),
            sym("i64"),
            [
              sym("select"),
              [sym("f-ord"), sym("k1"), sym("k1")],
              [sym("f64->bits"), sym("k1")],
              9223372036854775807n
            ]
          ],
          [
            sym("b"),
            sym("i64"),
            [
              sym("select"),
              [sym("f-ord"), sym("k2"), sym("k2")],
              [sym("f64->bits"), sym("k2")],
              9223372036854775807n
            ]
          ]
        ],
        [sym("set!"), sym("a"), [sym("xor"), sym("a"), [sym("shr"), [sym("sar"), sym("a"), 63n], 1n]]],
        [sym("set!"), sym("b"), [sym("xor"), sym("b"), [sym("shr"), [sym("sar"), sym("b"), 63n], 1n]]],
        [
          sym("if"),
          [sym("!="), sym("a"), sym("b")],
          [sym("ret"), [sym("select"), [sym("<"), sym("a"), sym("b")], 1n, 0n]]
        ],
        [
          sym("set!"),
          sym("a"),
          [
            sym("select"),
            [sym("f-ord"), sym("p1"), sym("p1")],
            [sym("f64->bits"), sym("p1")],
            9223372036854775807n
          ]
        ],
        [
          sym("set!"),
          sym("b"),
          [
            sym("select"),
            [sym("f-ord"), sym("p2"), sym("p2")],
            [sym("f64->bits"), sym("p2")],
            9223372036854775807n
          ]
        ],
        [sym("set!"), sym("a"), [sym("xor"), sym("a"), [sym("shr"), [sym("sar"), sym("a"), 63n], 1n]]],
        [sym("set!"), sym("b"), [sym("xor"), sym("b"), [sym("shr"), [sym("sar"), sym("b"), 63n], 1n]]],
        [
          sym("if"),
          [sym("!="), sym("a"), sym("b")],
          [sym("ret"), [sym("select"), [sym("<"), sym("a"), sym("b")], 1n, 0n]]
        ],
        [sym("set!"), sym("a"), [sym("f64->bits"), sym("k1")]],
        [sym("set!"), sym("b"), [sym("f64->bits"), sym("k2")]],
        [
          sym("if"),
          [sym("!="), sym("a"), sym("b")],
          [sym("ret"), [sym("select"), [sym("<"), sym("a"), sym("b")], 1n, 0n]]
        ],
        [
          sym("ret"),
          [sym("select"), [sym("<"), [sym("f64->bits"), sym("p1")], [sym("f64->bits"), sym("p2")]], 1n, 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_heap_down_max",
      [
        [sym("h"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("i"), sym("i64")],
        [sym("key"), sym("f64")],
        [sym("pay"), sym("f64")],
        [sym("e"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("pe"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("n"), 4n]]],
          [sym("dh"), sym("i64"), [sym("-"), 16n, sym("h")]],
          [sym("pj"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("i"), 4n]]],
          [sym("pl"), sym("i64"), [sym("+"), [sym("+"), sym("pj"), sym("pj")], sym("dh")]],
          [sym("x"), sym("f64"), sym("key")],
          [sym("y"), sym("f64"), sym("pay")],
          [sym("left"), sym("i64"), sym("e")]
        ],
        [
          sym("while"),
          [sym(">="), sym("left"), 0n],
          [
            sym("while"),
            [sym("u<"), sym("pl"), sym("pe")],
            [
              sym("let"),
              [[sym("pc"), sym("i64"), sym("pl")]],
              [
                sym("if"),
                [sym("u<"), [sym("+"), sym("pl"), 16n], sym("pe")],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [
                      sym("call"),
                      "rt_wasm_pair_lt",
                      [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 0n],
                      [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 8n],
                      [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 16n],
                      [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 24n]
                    ],
                    0n
                  ],
                  [sym("set!"), sym("pc"), [sym("+"), sym("pl"), 16n]]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("ck"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pc")], 0n]],
                  [sym("cp"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pc")], 8n]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("call"), "rt_wasm_pair_lt", sym("x"), sym("y"), sym("ck"), sym("cp")], 0n],
                  [
                    sym("progn"),
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0n, sym("ck")],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8n, sym("cp")],
                    [sym("set!"), sym("pj"), sym("pc")],
                    [sym("set!"), sym("pl"), [sym("+"), [sym("+"), sym("pc"), sym("pc")], sym("dh")]]
                  ],
                  [sym("set!"), sym("pl"), sym("pe")]
                ]
              ]
            ]
          ],
          [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0n, sym("x")],
          [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8n, sym("y")],
          [sym("set!"), sym("left"), [sym("-"), sym("left"), 1n]],
          [
            sym("if"),
            [sym(">="), sym("left"), 0n],
            [
              sym("progn"),
              [sym("set!"), sym("pe"), [sym("-"), sym("pe"), 16n]],
              [sym("set!"), sym("pj"), [sym("-"), 16n, sym("dh")]],
              [sym("set!"), sym("x"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pe")], 0n]],
              [sym("set!"), sym("y"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pe")], 8n]],
              [
                sym("store"),
                sym("f64"),
                [sym("i64->ptr"), sym("pe")],
                0n,
                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0n]
              ],
              [
                sym("store"),
                sym("f64"),
                [sym("i64->ptr"), sym("pe")],
                8n,
                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8n]
              ],
              [sym("set!"), sym("pl"), [sym("+"), sym("pj"), 16n]]
            ]
          ]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_concat",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]], [sym("tot"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("=="), sym("cur"), 7n],
          [
            sym("ret"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("cur"), 7n], 1n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n], 7n],
          [
            sym("let"),
            [
              [
                sym("hd"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("hd"), 7n], 2n],
              [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
            ],
            [sym("ret"), [sym("i64->val"), sym("hd")]]
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("cur"), 7n],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("cur"), 7n], 1n],
            [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [
              [
                sym("hd"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("hd"), 7n], 2n],
              [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
            ],
            [
              sym("set!"),
              sym("tot"),
              [sym("+"), sym("tot"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("hd"), 2n]], 8n]]
            ],
            [
              sym("if"),
              [sym("<"), sym("tot"), 0n],
              [sym("progn"), [sym("call-void"), "rt_err_str_big_val"], [sym("ret"), [null]]]
            ]
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tot"), 0n],
          [
            sym("ret"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]], 0n]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot")]],
            [sym("dp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
            [sym("c2"), sym("i64"), [sym("val->i64"), sym("lst")]]
          ],
          [
            sym("while"),
            [sym("!="), sym("c2"), 7n],
            [
              sym("let*"),
              [
                [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("c2"), 1n]], 8n]],
                [sym("sl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("hd"), 2n]], 8n]]
              ],
              [
                sym("if"),
                [sym(">"), sym("sl"), 0n],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("dp")],
                  [sym("i64->ptr"), [sym("+"), [sym("-"), sym("hd"), 2n], 16n]],
                  sym("sl")
                ]
              ],
              [sym("set!"), sym("dp"), [sym("+"), sym("dp"), sym("sl")]],
              [
                sym("set!"),
                sym("c2"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("c2"), 1n]], 16n]
              ]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Build one `rt_alloc_vecK_wasm` routine form for `k` slots (`params` = `(a b ...)`). */
// local
function xaBeWasmDietMkAllocVecRt(k: unknown, params: unknown): unknown {
  const sz = al_wrap((16n + al_wrap((8n * k))));
  const hdr = (al_wrap((sz << 8n)) | 104n);
  const pds = xaBeWasmDietValParams(params, null);
  const sts = xaBeWasmDietVecStores(params, 16n, null);
  return [
    sym("routine"),
    ("rt_alloc_vec" + (al_str(k) + "_wasm")),
    pds,
    sym("->"),
    [sym("val")],
    cons(
      sym("let*"),
      cons(
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sz]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        cons(
          [sym("store"), sym("i64"), sym("pp"), 0n, hdr],
          cons(
            [sym("store"), sym("i64"), sym("pp"), 8n, k],
            xaAppendFast(sts, [[sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]])
          )
        )
      )
    )
  ];
}

/** Wrap parameter symbol list `ps` into `((p val) ...)` declarations. */
// local
function xaBeWasmDietValParams(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmDietValParams(tail(ps), cons([head(ps), sym("val")], acc));
  }
}

/** Emit `(store val pp off p)` forms for each symbol in `ps`. */
// local
function xaBeWasmDietVecStores(ps: unknown, off: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmDietVecStores(tail(ps), al_wrap((off + 8n)), cons([sym("store"), sym("val"), sym("pp"), off, head(ps)], acc));
  }
}

/** Build deduplicated `rt_tvec_set_<tag>_wasm` + `rt_b_<tag>_vec_set` + `rt_fbip_<tag>_vec_set` routines. */
// local
function xaBeWasmDietMkTvecSet(tag: unknown, sub: unknown, errFn: unknown, convTy: unknown, convFn: unknown, stTy: unknown, stride: unknown, stExpr: unknown): unknown {
  const wnm = ("rt_tvec_set_" + (tag + "_wasm"));
  return [
    [
      sym("routine"),
      wnm,
      [
        [sym("v"), sym("val")],
        [sym("idx"), sym("val")],
        [sym("val_v"), sym("val")],
        [sym("uniq"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              sub
            ]
          ],
          [sym("tailcall"), errFn, sym("w")]
        ],
        [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("let"),
          [
            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]
          ],
          [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
          [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]],
          [
            sym("let*"),
            [
              [sym("cv"), convTy, [sym("call"), convFn, sym("val_v")]],
              [
                sym("c"),
                sym("val"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("uniq"), 0n],
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                    [sym("!="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("v")], 5n]], 0n]
                  ],
                  sym("v"),
                  [sym("call"), "rt_tvec_copy_wasm", sym("v")]
                ]
              ]
            ],
            [
              sym("storex"),
              stTy,
              [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c")], 5n]],
              sym("i"),
              stride,
              16n,
              stExpr
            ],
            [sym("ret"), sym("c")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      ("rt_b_" + (tag + "_vec_set")),
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), wnm, sym("v"), sym("idx"), sym("val_v"), 0n]
    ],
    [
      sym("routine"),
      ("rt_fbip_" + (tag + "_vec_set")),
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), wnm, sym("v"), sym("idx"), sym("val_v"), 1n]
    ]
  ];
}

/** Compact Wasm32 fixed-size vec allocators and deduplicated `rt_b_*` / `rt_fbip_*` typed-vector setters under `--wasm-compact`. */
// local
function xaBeWasmDietCompactVecRoutines(): unknown {
  return xaAppendFast(
    [
      xaBeWasmDietMkAllocVecRt(1n, [sym("a")]),
      xaBeWasmDietMkAllocVecRt(2n, [sym("a"), sym("b")]),
      xaBeWasmDietMkAllocVecRt(3n, [sym("a"), sym("b"), sym("c")]),
      xaBeWasmDietMkAllocVecRt(4n, [sym("a"), sym("b"), sym("c"), sym("d")]),
      xaBeWasmDietMkAllocVecRt(5n, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e")]),
      xaBeWasmDietMkAllocVecRt(6n, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f")]),
      xaBeWasmDietMkAllocVecRt(7n, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g")]),
      xaBeWasmDietMkAllocVecRt(8n, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")]),
      [
        sym("routine"),
        "rt_tvec_copy_wasm",
        [[sym("v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
          sym("let*"),
          [
            [
              sym("totb"),
              sym("i64"),
              [
                sym("shr"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 0n],
                8n
              ]
            ],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("p")],
            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
            sym("totb")
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("p")],
            0n,
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n], -5n]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ],
    xaAppendFast(
      xaBeWasmDietMkTvecSet("f32", 88n, "rt_w1d_err_not_f32v_val", sym("i32"), "rt_w1d_val_to_f32_bits", sym("i32"), 4n, sym("cv")),
      xaAppendFast(
        xaBeWasmDietMkTvecSet("i32", 184n, "rt_w1d_err_not_i32v_val", sym("i64"), "rt_w1d_val_to_i32", sym("i32"), 4n, [sym("trunc"), sym("i32"), sym("cv")]),
        xaBeWasmDietMkTvecSet("u8", 248n, "rt_w1d_err_not_u8v_val", sym("i64"), "rt_w1d_val_to_u8", sym("i8"), 1n, [sym("trunc"), sym("i8"), sym("cv")])
      )
    )
  );
}

/** Compact deduplicated FBIP beam and vector-batch entrypoints (in-place when unique, copy otherwise without pulling `rt_b_*`). */
// local
function xaBeWasmDietCompactFbipBeamRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_fbip_f64_beam_reset",
      [
        [sym("s"), sym("val")],
        [sym("beam_v"), sym("val")],
        [sym("k_v"), sym("val")],
        [sym("a_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("=="),
          [sym("call"), "rt_w1d_beam_reset_chk", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [
          [
            sym("c"),
            sym("val"),
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
              sym("s"),
              [sym("call"), "rt_w1d_f64v_copy", sym("s")]
            ]
          ]
        ],
        [
          sym("call-void"),
          "rt_w1d_beam_reset_run",
          [sym("val->i64"), sym("c")],
          [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("k_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("a_v")], 3n]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f64_beam_merge",
      [
        [sym("s"), sym("val")],
        [sym("ko_v"), sym("val")],
        [sym("ids"), sym("val")],
        [sym("io_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("beam_v"), sym("val")],
        [sym("skip"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_w1d_beam_merge_chk",
            sym("s"),
            sym("ko_v"),
            sym("ids"),
            sym("io_v"),
            sym("cnt_v"),
            sym("beam_v"),
            sym("skip")
          ],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [
          [
            sym("c"),
            sym("val"),
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
              sym("s"),
              [sym("call"), "rt_w1d_f64v_copy", sym("s")]
            ]
          ]
        ],
        [
          sym("call-void"),
          "rt_w1d_beam_merge_run",
          [sym("val->i64"), sym("c")],
          [sym("sar"), [sym("val->i64"), sym("ko_v")], 3n],
          [sym("val->i64"), sym("ids")],
          [sym("sar"), [sym("val->i64"), sym("io_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n],
          [sym("val->i64"), sym("skip")]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f64_beam_sort",
      [[sym("s"), sym("val")], [sym("beam_v"), sym("val")], [sym("m_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("m_v")], 7n], 0n],
          [sym("<"), [sym("val->i64"), sym("m_v")], 0n]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let"),
        [
          [
            sym("c"),
            sym("val"),
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
              sym("s"),
              [sym("call"), "rt_w1d_f64v_copy", sym("s")]
            ]
          ]
        ],
        [
          sym("call-void"),
          "rt_w1d_beam_sort_run",
          [sym("val->i64"), sym("c")],
          [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("m_v")], 3n]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f32_beam_step",
      [
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("skip"), sym("val")],
        [sym("sl_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("lim"),
            sym("i64"),
            [
              sym("call"),
              "rt_w1d_beam_step_chk",
              sym("s"),
              sym("b_v"),
              sym("q"),
              sym("fl"),
              sym("rs_v"),
              sym("v"),
              sym("off_v"),
              sym("cnt_v"),
              sym("skip"),
              sym("sl_v")
            ]
          ]
        ],
        [sym("if"), [sym("<"), sym("lim"), 0n], [sym("ret"), [null]]],
        [
          sym("let"),
          [
            [
              sym("c"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
                sym("s"),
                [sym("call"), "rt_w1d_f64v_copy", sym("s")]
              ]
            ]
          ],
          [
            sym("call-void"),
            "rt_w1d_beam_step_run",
            [sym("val->i64"), sym("c")],
            [sym("sar"), [sym("val->i64"), sym("b_v")], 3n],
            [sym("val->i64"), sym("q")],
            [sym("val->i64"), sym("fl")],
            [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
            [sym("val->i64"), sym("v")],
            [sym("sar"), [sym("val->i64"), sym("off_v")], 3n],
            [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
            [sym("val->i64"), sym("skip")],
            [sym("sar"), [sym("val->i64"), sym("sl_v")], 3n]
          ],
          [sym("ret"), sym("c")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f32_beam_search",
      [
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("g"), sym("val")],
        [sym("gb_v"), sym("val")],
        [sym("gs_v"), sym("val")],
        [sym("skip"), sym("val")],
        [sym("sl_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("lim"),
            sym("i64"),
            [
              sym("call"),
              "rt_w1d_beam_search_chk",
              sym("s"),
              sym("b_v"),
              sym("q"),
              sym("fl"),
              sym("rs_v"),
              sym("g"),
              sym("gb_v"),
              sym("gs_v"),
              sym("skip"),
              sym("sl_v")
            ]
          ]
        ],
        [sym("if"), [sym("<"), sym("lim"), 0n], [sym("ret"), [null]]],
        [
          sym("let"),
          [
            [
              sym("c"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
                sym("s"),
                [sym("call"), "rt_w1d_f64v_copy", sym("s")]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                "rt_w1d_beam_search_run",
                [sym("val->i64"), sym("c")],
                [sym("sar"), [sym("val->i64"), sym("b_v")], 3n],
                [sym("val->i64"), sym("q")],
                [sym("val->i64"), sym("fl")],
                [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
                [sym("val->i64"), sym("g")],
                [sym("sar"), [sym("val->i64"), sym("gb_v")], 3n],
                [sym("sar"), [sym("val->i64"), sym("gs_v")], 3n],
                [sym("val->i64"), sym("skip")],
                [sym("sar"), [sym("val->i64"), sym("sl_v")], 3n],
                sym("lim")
              ],
              0n
            ],
            [sym("ret"), [null]]
          ],
          [sym("ret"), sym("c")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f32_vec_dot_batch",
      [
        [sym("q"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("dim_v"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("ids"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("out"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_w1d_f32_dots_chk",
            sym("q"),
            sym("fl"),
            sym("dim_v"),
            sym("rs_v"),
            sym("cnt_v"),
            sym("out")
          ],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_w1d_f32_dot_ids_chk",
            sym("fl"),
            sym("dim_v"),
            sym("rs_v"),
            sym("ids"),
            sym("off_v"),
            sym("cnt_v")
          ],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [
          [
            sym("c"),
            sym("val"),
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0n],
              sym("out"),
              [sym("call"), "rt_w1d_f64v_copy", sym("out")]
            ]
          ]
        ],
        [
          sym("call-void"),
          "rt_w1d_f32_dots",
          [sym("+"), [sym("val->i64"), sym("q")], 11n],
          [sym("+"), [sym("val->i64"), sym("fl")], 11n],
          [sym("sar"), [sym("val->i64"), sym("dim_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
          [
            sym("+"),
            [sym("+"), [sym("val->i64"), sym("ids")], 11n],
            [sym("shl"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n], 2n]
          ],
          0n,
          [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
          [sym("+"), [sym("val->i64"), sym("c")], 11n]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_ext_bytes_f32_dot_batch",
      [
        [sym("q"), sym("val")],
        [sym("eb"), sym("val")],
        [sym("bo_v"), sym("val")],
        [sym("dim_v"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("ids"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("out"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_w1d_eb_f32_dots_chk",
            sym("q"),
            sym("eb"),
            sym("bo_v"),
            sym("dim_v"),
            sym("rs_v"),
            sym("ids"),
            sym("off_v"),
            sym("cnt_v"),
            sym("out")
          ],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [
          [
            sym("c"),
            sym("val"),
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0n],
              sym("out"),
              [sym("call"), "rt_w1d_f64v_copy", sym("out")]
            ]
          ]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("_blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
          [
            sym("call-void"),
            "rt_w1d_f32_dots",
            [sym("+"), [sym("val->i64"), sym("q")], 11n],
            [sym("+"), sym("base"), [sym("sar"), [sym("val->i64"), sym("bo_v")], 3n]],
            [sym("sar"), [sym("val->i64"), sym("dim_v")], 3n],
            [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
            [
              sym("+"),
              [sym("+"), [sym("val->i64"), sym("ids")], 11n],
              [sym("shl"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n], 2n]
            ],
            0n,
            [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
            [sym("+"), [sym("val->i64"), sym("c")], 11n]
          ]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_ext_bytes_f32_beam_search",
      [[sym("q"), sym("val")], [sym("eb"), sym("val")], [sym("meta"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_eb_beam_chk", sym("q"), sym("eb"), sym("meta"), sym("s")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [
          [
            sym("c"),
            sym("val"),
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
              sym("s"),
              [sym("call"), "rt_w1d_f64v_copy", sym("s")]
            ]
          ]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("_blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                "rt_w1d_eb_beam_run",
                [sym("val->i64"), sym("q")],
                sym("base"),
                [sym("val->i64"), sym("meta")],
                [sym("val->i64"), sym("c")]
              ],
              0n
            ],
            [sym("ret"), [null]]
          ]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f32_vec_rng_select",
      [
        [sym("g"), sym("val")],
        [sym("ob_v"), sym("val")],
        [sym("mt_v"), sym("val")],
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("qadd"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("dim_v"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("mc_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_w1d_rng_chk",
            sym("g"),
            sym("ob_v"),
            sym("mt_v"),
            sym("s"),
            sym("b_v"),
            sym("qadd"),
            sym("fl"),
            sym("dim_v"),
            sym("rs_v"),
            sym("mc_v")
          ],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [
          [
            sym("c"),
            sym("val"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                [sym("!="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("g")], 5n]], 0n]
              ],
              sym("g"),
              [sym("call"), "rt_tvec_copy_wasm", sym("g")]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [
              sym("call"),
              "rt_w1d_rng_run",
              [sym("val->i64"), sym("c")],
              [sym("sar"), [sym("val->i64"), sym("ob_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("mt_v")], 3n],
              [sym("val->i64"), sym("s")],
              [sym("sar"), [sym("val->i64"), sym("b_v")], 3n],
              [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), sym("qadd")]], 3n],
              [sym("val->i64"), sym("fl")],
              [sym("sar"), [sym("val->i64"), sym("dim_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("mc_v")], 3n]
            ],
            0n
          ],
          [sym("ret"), [null]]
        ],
        [sym("ret"), sym("c")]
      ]
    ]
  ];
}

/**
 * Compact deduplicated 2-gen Wasm32 GC scanners under `--wasm-compact`: replaces 6 unrolled SIMD copy ladders,
 * duplicate minor/major root/frame/remset walkers, and dead Linux JIT root chains while keeping exact 2-gen GC semantics.
 */
// local
function xaBeWasmDietCompactGcLoops(): unknown {
  return [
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
            [sym("ret"), sym("v")]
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
              [
                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
                [sym("dst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("to_slot")],
                0n,
                [sym("+"), sym("dst"), sym("totb")]
              ],
              [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("obj")], sym("totb")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n, [sym("or"), sym("dst"), 1n]],
              [sym("ret"), [sym("or"), sym("dst"), sym("tg")]]
            ]
          ]
        ]
      ]
    ],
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
        [[sym("cur"), sym("i64"), sym("s_i")]],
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
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("nv")]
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
      "rt_wasm_gc_scan_fp",
      [
        [sym("fp_in"), sym("i64")],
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
        [[sym("fp"), sym("i64"), sym("fp_in")]],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("fp"), 0n], [sym("=="), [sym("and"), sym("fp"), 7n], 0n]],
          [
            sym("let"),
            [
              [
                sym("nsl"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("fp"), 8n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("nsl"), 0n], [sym("<"), sym("nsl"), 65536n]],
              [
                sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                [sym("-"), sym("fp"), [sym("shl"), [sym("+"), sym("nsl"), 1n], 3n]],
                [sym("-"), sym("fp"), 8n],
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                sym("to_slot"),
                sym("is_maj")
              ]
            ]
          ],
          [sym("set!"), sym("fp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]]
        ]
      ]
    ],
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
        sym("call-void"),
        "rt_wasm_gc_scan_fp",
        [sym("fp-get")],
        sym("ns"),
        sym("ne"),
        sym("os"),
        sym("oe"),
        sym("to_slot"),
        sym("is_maj")
      ],
      [
        sym("let"),
        [[sym("seg"), sym("i64"), [sym("tc-load"), sym("ffi-saved-fp")]]],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("seg"), 0n], [sym("=="), [sym("and"), sym("seg"), 7n], 0n]],
          [
            sym("call-void"),
            "rt_wasm_gc_scan_fp",
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("seg")], 8n],
            sym("ns"),
            sym("ne"),
            sym("os"),
            sym("oe"),
            sym("to_slot"),
            sym("is_maj")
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
        [[sym("eargc"), sym("i64"), [sym("tc-load"), sym("extra-argc")]]],
        [
          sym("if"),
          [sym(">"), sym("eargc"), 0n],
          [
            sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            [sym("+"), sym("tc"), 512n],
            [sym("+"), sym("tc"), [sym("+"), 512n, [sym("shl"), sym("eargc"), 3n]]],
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
                    sym("sa"),
                    sym("i64"),
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rbuf")], sym("ri"), 8n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("sa"), 1n], 0n],
                  [
                    sym("let"),
                    [[sym("wob"), sym("i64"), [sym("-"), sym("sa"), 1n]]],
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
                            sym("_nx"),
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
                        [sym("set!"), sym("_nx"), 0n]
                      ]
                    ]
                  ],
                  [
                    sym("call-void"),
                    "rt_w1s_gc_scan_range_2gen",
                    sym("sa"),
                    [sym("+"), sym("sa"), 8n],
                    sym("ns"),
                    sym("ne"),
                    sym("os"),
                    sym("oe"),
                    sym("to_slot"),
                    sym("is_maj")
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
                  [[sym("hs"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("hi"), 4n]]]],
                  [
                    sym("call-void"),
                    "rt_w1s_gc_scan_range_2gen",
                    sym("hs"),
                    [sym("+"), sym("hs"), 8n],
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
    ],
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
        sym("tailcall"),
        "rt_w1s_gc_scan_all_roots",
        sym("tc"),
        sym("ns"),
        [sym("+"), sym("ns"), sym("nsz")],
        0n,
        0n,
        sym("to_slot"),
        0n,
        1n
      ]
    ],
    [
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
        sym("tailcall"),
        "rt_w1s_gc_scan_major_loop",
        sym("scan_s"),
        sym("to_p_in"),
        sym("ns"),
        sym("nsz"),
        0n,
        0n
      ]
    ],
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
          [sym("u<"), sym("scan"), sym("to_p")],
          [sym("store"), sym("i64"), sym("tmp"), 0n, sym("to_p")],
          [
            sym("set!"),
            sym("scan"),
            [
              sym("call"),
              "rt_w1s_gc_scan_obj_2gen",
              sym("scan"),
              sym("ns"),
              [sym("+"), sym("ns"), sym("nsz")],
              sym("os"),
              [sym("+"), sym("os"), sym("osz")],
              [sym("ptr->i64"), sym("tmp")],
              1n
            ]
          ],
          [sym("set!"), sym("to_p"), [sym("load"), sym("i64"), sym("tmp"), 0n]]
        ],
        [sym("ret"), sym("to_p")]
      ]
    ]
  ];
}

/** Build self-equality action for `wa == wb` (`rt_w1d_eq_self_fast` only when `has-flt`, else instant 1). */
// local
function xaBeWasmDietEqSelf(hasFlt: unknown, w: unknown, t: unknown): unknown {
  if (al_truthy(hasFlt)) {
    return [
      sym("progn"),
      [sym("if"), [sym("and"), [sym("!="), t, 1n], [sym("!="), t, 5n]], [sym("ret"), 1n]],
      [sym("tailcall"), "rt_w1d_eq_self_fast", w]
    ];
  } else {
    return [sym("ret"), 1n];
  }
}

/** Build one nested element equality step for pair/vec elements in `rt_w1d_eq_rec`. */
// local
function xaBeWasmDietEqElem(hasFlt: unknown, ea: unknown, eb: unknown, eaw: unknown, ebw: unknown, et: unknown): unknown {
  return [
    sym("if"),
    [sym("=="), eaw, ebw],
    (
      al_truthy(hasFlt)
        ? [
          sym("if"),
          [sym("or"), [sym("=="), et, 1n], [sym("=="), et, 5n]],
          [
            sym("let"),
            [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_eq_self_fast", eaw]]],
            [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
          ]
        ]
        : [sym("set!"), sym("wa"), sym("wa")]
    ),
    [
      sym("progn"),
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), et, [sym("and"), ebw, 7n]],
          [sym("=="), et, 0n],
          [sym("=="), et, 3n],
          [sym("=="), et, 4n],
          [sym("=="), et, 7n]
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_eq_rec", ea, eb, sym("nrem"), sym("slim")]]],
        [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
      ]
    ]
  ];
}

/** Build a raw-byte typed-vector equality arm `(sub, shift)` for `rt_w1d_eq_rec` when `cap-k` is set in `caps`. */
// local
function xaBeWasmDietEqBvecArm(caps: unknown, capK: unknown, sub: unknown, sh: unknown): unknown {
  if ((!(al_truthy((caps.get(capK) ?? null))))) {
    return [sym("set!"), sym("suba"), sym("suba")];
  } else {
    return [
      sym("if"),
      [sym("=="), sym("suba"), sub],
      [
        sym("let"),
        [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]]],
        [
          sym("if"),
          [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]],
          [sym("ret"), 0n]
        ],
        [
          sym("tailcall"),
          "rt_w1d_eq_bytes",
          [sym("+"), sym("pa_i"), 16n],
          [sym("+"), sym("pb_i"), 16n],
          ((sh === 0n) ? sym("la") : [sym("shl"), sym("la"), sh])
        ]
      ]
    ];
  }
}

/** Closed-world subtype-pruned Wasm32 `rt_w1d_eq_rec`, `rt_w1d_eq_rec_top`, `rt_w1d_equal_slow`, `rt_equal_bool`, and `rt_w1d_eq_bytes*`. */
// local
function xaBeWasmDietEqRoutines(caps: unknown, hasFlt: unknown, compactP: unknown): unknown {
  const noop = [sym("set!"), sym("suba"), sym("suba")];
  const dchk = [
    sym("if"),
    [
      sym("or"),
      [sym("<"), sym("rem"), 2n],
      [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]]
    ],
    [
      sym("if"),
      [sym("!="), [sym("and"), sym("rem"), 1n], 0n],
      [sym("ret"), 2n],
      [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0n]]
    ]
  ];
  const hasRaws = (
    al_bool((!((caps.get("has-f64s") ?? null) === null))) ||
    al_bool((!((caps.get("has-i64s") ?? null) === null)))
  );
  const neqSub = (
    al_truthy(hasRaws)
      ? [
        sym("if"),
        [sym("!="), sym("suba"), sym("subb")],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("suba"), 152n], [sym("=="), sym("subb"), 104n]],
            [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 1n, sym("nrem"), sym("slim")]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("suba"), 104n], [sym("=="), sym("subb"), 152n]],
            [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 1n, sym("nrem"), sym("slim")]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("suba"), 120n], [sym("=="), sym("subb"), 104n]],
            [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 0n, sym("nrem"), sym("slim")]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("suba"), 104n], [sym("=="), sym("subb"), 120n]],
            [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 0n, sym("nrem"), sym("slim")]
          ],
          [sym("ret"), 0n]
        ]
      ]
      : [sym("if"), [sym("!="), sym("suba"), sym("subb")], [sym("ret"), 0n]]
  );
  const eqRec = [
    sym("routine"),
    "rt_w1d_eq_rec",
    [
      [sym("a"), sym("val")],
      [sym("b"), sym("val")],
      [sym("rem"), sym("i64")],
      [sym("slim"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("wa0"), sym("i64"), [sym("val->i64"), sym("a")]],
        [sym("wb0"), sym("i64"), [sym("val->i64"), sym("b")]],
        [sym("ta0"), sym("i64"), [sym("and"), sym("wa0"), 7n]]
      ],
      [sym("if"), [sym("=="), sym("wa0"), sym("wb0")], xaBeWasmDietEqSelf(hasFlt, sym("wa0"), sym("ta0"))],
      [
        sym("if"),
        [sym("or"), [sym("!="), sym("ta0"), [sym("and"), sym("wb0"), 7n]], [sym("=="), sym("ta0"), 0n]],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [sym("ca"), sym("val"), sym("a")],
          [sym("cb"), sym("val"), sym("b")],
          [sym("wa"), sym("i64"), sym("wa0")],
          [sym("wb"), sym("i64"), sym("wb0")],
          [sym("ta"), sym("i64"), sym("ta0")],
          [sym("nrem"), sym("i64"), [sym("-"), sym("rem"), 2n]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [sym("=="), sym("ta"), 1n],
            [
              sym("progn"),
              dchk,
              [
                sym("let*"),
                [
                  [sym("ha"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wa"), 1n]], 8n]],
                  [sym("hb"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wb"), 1n]], 8n]],
                  [sym("haw"), sym("i64"), [sym("val->i64"), sym("ha")]],
                  [sym("hbw"), sym("i64"), [sym("val->i64"), sym("hb")]],
                  [sym("ht"), sym("i64"), [sym("and"), sym("haw"), 7n]]
                ],
                xaBeWasmDietEqElem(hasFlt, sym("ha"), sym("hb"), sym("haw"), sym("hbw"), sym("ht"))
              ],
              [
                sym("set!"),
                sym("ca"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 1n]], 16n]
              ],
              [
                sym("set!"),
                sym("cb"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 1n]], 16n]
              ],
              [sym("set!"), sym("wa"), [sym("val->i64"), sym("ca")]],
              [sym("set!"), sym("wb"), [sym("val->i64"), sym("cb")]],
              [sym("set!"), sym("ta"), [sym("and"), sym("wa"), 7n]],
              [sym("if"), [sym("=="), sym("wa"), sym("wb")], xaBeWasmDietEqSelf(hasFlt, sym("wa"), sym("ta"))],
              [
                sym("if"),
                [sym("or"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7n]], [sym("=="), sym("ta"), 0n]],
                [sym("ret"), 0n]
              ],
              [sym("continue")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("ta"), 5n],
            [
              sym("let*"),
              [
                [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 5n]],
                [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 5n]],
                [sym("hdra"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 0n]],
                [sym("hdrb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 0n]],
                [sym("suba"), sym("i64"), [sym("and"), sym("hdra"), 248n]],
                [sym("subb"), sym("i64"), [sym("and"), sym("hdrb"), 248n]]
              ],
              neqSub,
              (
                al_truthy((caps.get("has-pid") ?? null))
                  ? [
                    sym("if"),
                    [sym("=="), sym("suba"), 72n],
                    [
                      sym("ret"),
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]
                        ],
                        1n,
                        0n
                      ]
                    ]
                  ]
                  : noop
              ),
              (
                al_truthy((caps.get("has-f64") ?? null))
                  ? [
                    sym("if"),
                    [sym("=="), sym("suba"), 216n],
                    [
                      sym("ret"),
                      [
                        sym("if"),
                        [
                          sym("f=="),
                          [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], 8n],
                          [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], 8n]
                        ],
                        1n,
                        0n
                      ]
                    ]
                  ]
                  : noop
              ),
              (
                al_truthy((caps.get("has-slice") ?? null))
                  ? [
                    sym("if"),
                    [sym("=="), sym("suba"), 200n],
                    [
                      sym("let"),
                      [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 24n]]],
                      [
                        sym("if"),
                        [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 24n]],
                        [sym("ret"), 0n]
                      ],
                      [
                        sym("tailcall"),
                        "rt_w1d_eq_bytes",
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("-"), [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 8n]], 2n],
                            16n
                          ],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 16n]
                        ],
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("-"), [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 8n]], 2n],
                            16n
                          ],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 16n]
                        ],
                        sym("la")
                      ]
                    ]
                  ]
                  : noop
              ),
              (
                al_truthy((caps.get("has-map") ?? null))
                  ? [
                    sym("if"),
                    [sym("=="), sym("suba"), 168n],
                    [
                      sym("let"),
                      [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]]],
                      [
                        sym("if"),
                        [sym("!="), sym("cnt"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]],
                        [sym("ret"), 0n]
                      ],
                      [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), 1n]],
                      dchk,
                      [
                        sym("tailcall"),
                        "rt_w1d_hnode_eq",
                        [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 16n],
                        [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 16n],
                        sym("nrem"),
                        sym("slim")
                      ]
                    ]
                  ]
                  : noop
              ),
              [
                sym("if"),
                [sym("=="), sym("suba"), 104n],
                [
                  sym("let"),
                  [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]]],
                  [
                    sym("if"),
                    [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]],
                    [sym("ret"), 0n]
                  ],
                  [sym("if"), [sym("=="), sym("la"), 0n], [sym("ret"), 1n]],
                  dchk,
                  [
                    sym("let"),
                    [[sym("k"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), sym("la")],
                      [
                        sym("let*"),
                        [
                          [
                            sym("ea"),
                            sym("val"),
                            [
                              sym("loadx"),
                              sym("val"),
                              [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 5n]],
                              sym("k"),
                              8n,
                              16n
                            ]
                          ],
                          [
                            sym("eb"),
                            sym("val"),
                            [
                              sym("loadx"),
                              sym("val"),
                              [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 5n]],
                              sym("k"),
                              8n,
                              16n
                            ]
                          ],
                          [sym("eaw"), sym("i64"), [sym("val->i64"), sym("ea")]],
                          [sym("ebw"), sym("i64"), [sym("val->i64"), sym("eb")]],
                          [sym("et"), sym("i64"), [sym("and"), sym("eaw"), 7n]]
                        ],
                        xaBeWasmDietEqElem(hasFlt, sym("ea"), sym("eb"), sym("eaw"), sym("ebw"), sym("et"))
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ],
                    [sym("ret"), 1n]
                  ]
                ]
              ],
              xaBeWasmDietEqBvecArm(caps, "has-i64v", 136n, 3n),
              (
                al_truthy((caps.get("has-f64v") ?? null))
                  ? [
                    sym("if"),
                    [sym("=="), sym("suba"), 56n],
                    [
                      sym("let"),
                      [
                        [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
                        [sym("k"), sym("i64"), 0n]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]],
                        [sym("ret"), 0n]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("k"), sym("la")],
                        [
                          sym("if"),
                          [
                            sym("not"),
                            [
                              sym("f=="),
                              [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 8n, 16n],
                              [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 8n, 16n]
                            ]
                          ],
                          [sym("ret"), 0n]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                      ],
                      [sym("ret"), 1n]
                    ]
                  ]
                  : noop
              ),
              (
                al_truthy((caps.get("has-f32v") ?? null))
                  ? [
                    sym("if"),
                    [sym("=="), sym("suba"), 88n],
                    [
                      sym("let"),
                      [
                        [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
                        [sym("k"), sym("i64"), 0n]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]],
                        [sym("ret"), 0n]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("k"), sym("la")],
                        [
                          sym("if"),
                          [
                            sym("not"),
                            [
                              sym("f=="),
                              [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 4n, 16n]],
                              [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 4n, 16n]]
                            ]
                          ],
                          [sym("ret"), 0n]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                      ],
                      [sym("ret"), 1n]
                    ]
                  ]
                  : noop
              ),
              xaBeWasmDietEqBvecArm(caps, "has-i32v", 184n, 2n),
              xaBeWasmDietEqBvecArm(caps, "has-u8v", 248n, 0n),
              (
                al_truthy(hasRaws)
                  ? [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("suba"), 120n], [sym("=="), sym("suba"), 152n]],
                    [
                      sym("progn"),
                      [sym("if"), [sym("!="), sym("hdra"), sym("hdrb")], [sym("ret"), 0n]],
                      dchk,
                      [
                        sym("let"),
                        [
                          [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdra"), 8n], 16n], 3n]],
                          [
                            sym("s0a"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 5n]], 8n]
                          ],
                          [
                            sym("s0b"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 5n]], 8n]
                          ],
                          [sym("k"), sym("i64"), 0n]
                        ],
                        [
                          sym("if"),
                          [sym("!="), [sym("val->i64"), sym("s0a")], [sym("val->i64"), sym("s0b")]],
                          [
                            sym("let"),
                            [
                              [
                                sym("r"),
                                sym("i64"),
                                [sym("call"), "rt_w1d_eq_rec", sym("s0a"), sym("s0b"), sym("nrem"), sym("slim")]
                              ]
                            ],
                            [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
                          ]
                        ],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), sym("n")],
                          [
                            sym("let"),
                            [
                              [sym("pa_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ca")], 5n]],
                              [sym("pb_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cb")], 5n]]
                            ],
                            [
                              sym("if"),
                              [sym("=="), sym("suba"), 120n],
                              [
                                sym("if"),
                                [
                                  sym("not"),
                                  [
                                    sym("f=="),
                                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_c")], sym("k"), 8n, 16n],
                                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_c")], sym("k"), 8n, 16n]
                                  ]
                                ],
                                [sym("ret"), 0n]
                              ],
                              [
                                sym("if"),
                                [
                                  sym("!="),
                                  [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pa_c")], sym("k"), 8n, 16n],
                                  [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pb_c")], sym("k"), 8n, 16n]
                                ],
                                [sym("ret"), 0n]
                              ]
                            ]
                          ],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ],
                        [sym("ret"), 1n]
                      ]
                    ]
                  ]
                  : noop
              )
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("ta"), 2n],
            [
              sym("let"),
              [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]]],
              [
                sym("if"),
                [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n]],
                [sym("ret"), 0n]
              ],
              [
                sym("tailcall"),
                "rt_w1d_eq_bytes",
                [sym("+"), [sym("-"), sym("wa"), 2n], 16n],
                [sym("+"), [sym("-"), sym("wb"), 2n], 16n],
                sym("la")
              ]
            ]
          ],
          (
            al_truthy((caps.get("has-big") ?? null))
              ? [
                sym("if"),
                [sym("=="), sym("ta"), 6n],
                [
                  sym("let"),
                  [
                    [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 6n]],
                    [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 6n]]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 16n]],
                      [sym("k"), sym("i64"), 0n]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [
                          sym("!="),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]
                        ],
                        [sym("!="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 16n]]
                      ],
                      [sym("ret"), 0n]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), sym("na")],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 4n, 24n]
                          ],
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 4n, 24n]
                          ]
                        ],
                        [sym("ret"), 0n]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ],
                    [sym("ret"), 1n]
                  ]
                ]
              ]
              : [sym("set!"), sym("ta"), sym("ta")]
          ),
          [sym("ret"), 0n]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
  const eqBool = [
    sym("routine"),
    "rt_equal_bool",
    [[sym("a"), sym("val")], [sym("b"), sym("val")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
        [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
        [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7n]]
      ],
      [sym("if"), [sym("=="), sym("wa"), sym("wb")], xaBeWasmDietEqSelf(hasFlt, sym("wa"), sym("ta"))],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7n]],
          [sym("=="), sym("ta"), 0n],
          [sym("=="), sym("ta"), 3n],
          [sym("=="), sym("ta"), 4n],
          [sym("=="), sym("ta"), 7n]
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("if"),
        [sym("=="), sym("ta"), 2n],
        [
          sym("let"),
          [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6n]]],
          [
            sym("if"),
            [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6n]],
            [sym("ret"), 0n]
          ],
          [
            sym("tailcall"),
            "rt_w1d_eq_bytes",
            [sym("+"), sym("wa"), 14n],
            [sym("+"), sym("wb"), 14n],
            sym("la")
          ]
        ]
      ],
      [sym("tailcall"), "rt_w1d_equal_slow", sym("a"), sym("b")]
    ]
  ];
  const eqBytes = [
    sym("routine"),
    "rt_w1d_eq_bytes",
    [[sym("b1"), sym("i64")], [sym("b2"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("=="), sym("b1"), sym("b2")], [sym("ret"), 1n]],
    [
      sym("let"),
      [
        [sym("p1"), sym("ptr"), [sym("i64->ptr"), sym("b1")]],
        [sym("p2"), sym("ptr"), [sym("i64->ptr"), sym("b2")]],
        [sym("i"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<="), [sym("+"), sym("i"), 8n], sym("n")],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load"), sym("i64"), sym("p1"), sym("i")],
            [sym("load"), sym("i64"), sym("p2"), sym("i")]
          ],
          [sym("ret"), 0n]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
      ],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("n")],
        [
          sym("if"),
          [
            sym("!="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p1"), sym("i")]],
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p2"), sym("i")]]
          ],
          [sym("ret"), 0n]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ],
      [sym("ret"), 1n]
    ]
  ];
  const base = [
    eqRec,
    eqBytes,
    [
      sym("routine"),
      "rt_w1d_eq_rec_top",
      [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("rem"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1d_eq_rec",
        sym("a"),
        sym("b"),
        sym("rem"),
        [sym("tc-load"), sym("stack-limit")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_equal_slow",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), 1024n, [sym("tc-load"), sym("stack-limit")]]
    ]
  ];
  if (al_truthy(compactP)) {
    return cons(
      eqBool,
      cons(
        [
          sym("routine"),
          "rt_w1d_key_eq",
          [[sym("a"), sym("val")], [sym("b"), sym("val")]],
          sym("->"),
          [sym("i64")],
          [sym("attrs"), sym("noguard")],
          [sym("tailcall"), "rt_equal_bool", sym("a"), sym("b")]
        ],
        cons(
          [
            sym("routine"),
            "rt_w1d_eq_bytes_raw",
            [[sym("a"), sym("i64")], [sym("la"), sym("i64")], [sym("b"), sym("i64")], [sym("lb"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
            [sym("tailcall"), "rt_w1d_eq_bytes", sym("a"), sym("b"), sym("la")]
          ],
          base
        )
      )
    );
  } else {
    return base;
  }
}

/**
 * Compact Wasm32 2-gen `rt_gc_run` under `--wasm-compact`: drops dead Linux sandbox/ring/THP/sbin/AArch64 branches while
 * preserving exact 2-gen minor promotion, major compaction, staged nursery swap, weak-sym sweep, and tight MCU sizing.
 */
// local
function xaBeWasmDietCompactGcRun(): unknown {
  return [
    [
      sym("routine"),
      "rt_gc_run",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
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
        [sym("tc-store"), sym("is-major"), 0n],
        [
          sym("tc-store"),
          sym("gc-bytes-alloc"),
          [sym("+"), [sym("tc-load"), sym("gc-bytes-alloc")], sym("used_n")]
        ],
        [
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
              [sym("isz"), sym("i64"), [sym("if"), [sym("u<"), sym("nsz"), 65536n], 65536n, sym("nsz")]],
              [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("isz"), 3n, 34n, -1n, 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
              [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
            ],
            [sym("tc-store"), sym("old-start"), sym("m")],
            [sym("tc-store"), sym("old-bump"), sym("m")],
            [sym("tc-store"), sym("old-end"), [sym("+"), sym("m"), sym("isz")]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("semi-size")], 0n],
              [sym("tc-store"), sym("semi-size"), sym("isz")]
            ],
            [sym("set!"), sym("os"), sym("m")],
            [sym("set!"), sym("ob"), sym("m")],
            [sym("set!"), sym("oe"), [sym("+"), sym("m"), sym("isz")]]
          ]
        ],
        [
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
                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
                  ],
                  [sym("set!"), sym("to_s"), sym("m")],
                  [sym("set!"), sym("to_e"), [sym("+"), sym("m"), sym("nsz")]]
                ]
              ]
            ],
            [sym("tc-store"), sym("nursery-start"), sym("to_s")],
            [sym("tc-store"), sym("nursery-end"), sym("to_e")],
            [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("to_e"), sym("to_s")]],
            [sym("tc-store"), sym("old-alt-start"), 0n],
            [sym("tc-store"), sym("old-alt-end"), 0n],
            [sym("tc-store"), sym("old-bump"), 0n],
            [sym("tc-store"), sym("remset-count"), 0n],
            [sym("tc-store"), sym("gc-minor-cnt"), [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], 1n]],
            [sym("tc-store"), sym("gc-bytes-live"), 0n],
            [sym("hp-set"), sym("to_s")],
            [sym("hl-set"), sym("to_e")],
            [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("to_s")],
            [sym("ret")]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("maj_req"), 0n],
            [sym("!="), sym("ns"), 0n],
            [sym("!="), sym("os"), 0n],
            [sym("u<="), [sym("+"), sym("ob"), sym("used_n")], sym("oe")]
          ],
          [
            sym("let"),
            [
              [sym("to_slot"), sym("i64"), [sym("+"), sym("tc"), 56n]],
              [sym("scan_s"), sym("i64"), sym("ob")],
              [
                sym("nsz_cur"),
                sym("i64"),
                [sym("if"), [sym("u>"), sym("ne"), sym("ns")], [sym("-"), sym("ne"), sym("ns")], 0n]
              ]
            ],
            [
              sym("call-void"),
              "rt_w1s_gc_scan_all_roots",
              sym("tc"),
              sym("ns"),
              sym("ne"),
              0n,
              0n,
              sym("to_slot"),
              0n,
              1n
            ],
            [
              sym("let"),
              [
                [
                  sym("new_ob"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1s_gc_scan_major_loop",
                    sym("scan_s"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n],
                    sym("ns"),
                    sym("nsz_cur"),
                    0n,
                    0n
                  ]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n, sym("new_ob")],
              [sym("call-void"), "rt_w1s_gc_sweep_syms_2gen", sym("tc"), sym("ns"), sym("ne"), 0n, 0n, 0n],
              [sym("tc-store"), sym("remset-count"), 0n],
              [sym("tc-store"), sym("gc-minor-cnt"), [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], 1n]],
              [sym("tc-store"), sym("gc-bytes-live"), [sym("-"), sym("new_ob"), sym("os")]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("alt_s"), 0n],
                  [sym("!="), sym("alt_s"), sym("os")],
                  [sym("u>"), sym("alt_e"), sym("alt_s")]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("u>"), [sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("ns"), [sym("-"), sym("ne"), sym("ns")]],
                      [sym("set!"), sym("ns"), sym("alt_s")],
                      [sym("set!"), sym("ne"), sym("alt_e")],
                      [sym("tc-store"), sym("nursery-start"), sym("alt_s")],
                      [sym("tc-store"), sym("nursery-end"), sym("alt_e")],
                      [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                    ],
                    [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                  ],
                  [sym("tc-store"), sym("old-alt-start"), 0n],
                  [sym("tc-store"), sym("old-alt-end"), 0n]
                ]
              ],
              [sym("hp-set"), sym("ns")],
              [sym("hl-set"), sym("ne")],
              [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")],
              [sym("ret")]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("old_used"),
              sym("i64"),
              [sym("if"), [sym("u>="), sym("ob"), sym("os")], [sym("-"), sym("ob"), sym("os")], 0n]
            ],
            [sym("extra_need"), sym("i64"), [sym("if"), [sym(">"), sym("maj_req"), 1n], sym("maj_req"), 0n]],
            [
              sym("need"),
              sym("i64"),
              [sym("+"), [sym("+"), [sym("+"), sym("old_used"), sym("used_n")], sym("extra_need")], 4096n]
            ],
            [sym("min_sz"), sym("i64"), [sym("and"), [sym("+"), sym("need"), 4095n], -4096n]],
            [sym("s0"), sym("i64"), [sym("+"), [sym("tc-load"), sym("semi-size")], sym("nsz")]],
            [sym("new_sz"), sym("i64"), [sym("if"), [sym("u<"), sym("s0"), 65536n], 65536n, sym("s0")]],
            [sym("new_old"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("and"), [sym("u<"), sym("new_sz"), sym("min_sz")], [sym("u<"), sym("new_sz"), 1073741824n]],
            [sym("set!"), sym("new_sz"), [sym("shl"), sym("new_sz"), 1n]]
          ],
          [sym("if"), [sym("u<"), sym("new_sz"), sym("min_sz")], [sym("set!"), sym("new_sz"), sym("min_sz")]],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">"), sym("extra_need"), 0n],
              [sym("u>"), sym("new_sz"), [sym("+"), sym("min_sz"), sym("nsz")]]
            ],
            [
              sym("set!"),
              sym("new_sz"),
              [sym("and"), [sym("+"), [sym("+"), sym("min_sz"), sym("nsz")], 4095n], -4096n]
            ]
          ],
          [sym("set!"), sym("new_old"), [sym("sys"), sym("mmap"), 0n, sym("new_sz"), 3n, 34n, -1n, 0n]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("or"), [sym("<="), sym("new_old"), 0n], [sym("u>"), sym("new_old"), -4096n]],
              [sym("u<"), sym("min_sz"), sym("new_sz")]
            ],
            [
              sym("progn"),
              [sym("set!"), sym("new_sz"), sym("min_sz")],
              [sym("set!"), sym("new_old"), [sym("sys"), sym("mmap"), 0n, sym("new_sz"), 3n, 34n, -1n, 0n]]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("new_old"), 0n], [sym("u>"), sym("new_old"), -4096n]],
            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
          ],
          [
            sym("let*"),
            [
              [sym("tmp"), sym("ptr"), [sym("alloca"), 8n]],
              [sym("to_slot"), sym("i64"), [sym("ptr->i64"), sym("tmp")]],
              [
                sym("nsz_cur"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("ne"), sym("ns")]],
                  [sym("-"), sym("ne"), sym("ns")],
                  0n
                ]
              ],
              [
                sym("osz_cur"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
                  [sym("-"), sym("oe"), sym("os")],
                  0n
                ]
              ]
            ],
            [sym("store"), sym("i64"), sym("tmp"), 0n, sym("new_old")],
            [
              sym("call-void"),
              "rt_w1s_gc_scan_all_roots",
              sym("tc"),
              sym("ns"),
              sym("ne"),
              sym("os"),
              sym("oe"),
              sym("to_slot"),
              1n,
              0n
            ],
            [
              sym("let*"),
              [
                [
                  sym("final_to"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1s_gc_scan_major_loop",
                    sym("new_old"),
                    [sym("load"), sym("i64"), sym("tmp"), 0n],
                    sym("ns"),
                    sym("nsz_cur"),
                    sym("os"),
                    sym("osz_cur")
                  ]
                ],
                [sym("live_o"), sym("i64"), [sym("-"), sym("final_to"), sym("new_old")]],
                [sym("s_need"), sym("i64"), [sym("shl"), sym("live_o"), 1n]],
                [sym("s_cur"), sym("i64"), [sym("if"), [sym("u<"), sym("nsz"), 65536n], 65536n, sym("nsz")]]
              ],
              [
                sym("call-void"),
                "rt_w1s_gc_sweep_syms_2gen",
                sym("tc"),
                sym("ns"),
                sym("ne"),
                sym("os"),
                sym("oe"),
                1n
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
                [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]]
              ],
              [sym("tc-store"), sym("old-start"), sym("new_old")],
              [sym("tc-store"), sym("old-end"), [sym("+"), sym("new_old"), sym("new_sz")]],
              [sym("tc-store"), sym("old-bump"), sym("final_to")],
              [
                sym("while"),
                [sym("and"), [sym("u<="), sym("s_cur"), sym("s_need")], [sym("u<"), sym("s_cur"), 1073741824n]],
                [sym("set!"), sym("s_cur"), [sym("shl"), sym("s_cur"), 1n]]
              ],
              [sym("tc-store"), sym("semi-size"), sym("s_cur")],
              [sym("tc-store"), sym("gc-bytes-live"), sym("live_o")],
              [sym("tc-store"), sym("remset-count"), 0n],
              [sym("tc-store"), sym("gc-major-cnt"), [sym("+"), [sym("tc-load"), sym("gc-major-cnt")], 1n]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("alt_s"), 0n],
                  [sym("!="), sym("alt_s"), sym("os")],
                  [sym("u>"), sym("alt_e"), sym("alt_s")]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("ns"), 0n],
                    [sym("u>"), [sym("-"), sym("alt_e"), sym("alt_s")], sym("nsz")]
                  ],
                  [
                    sym("progn"),
                    [sym("sys-void"), sym("munmap"), sym("ns"), [sym("-"), sym("ne"), sym("ns")]],
                    [sym("set!"), sym("ns"), sym("alt_s")],
                    [sym("set!"), sym("ne"), sym("alt_e")],
                    [sym("tc-store"), sym("nursery-start"), sym("alt_s")],
                    [sym("tc-store"), sym("nursery-end"), sym("alt_e")],
                    [sym("tc-store"), sym("nursery-size"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                  ],
                  [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                ]
              ],
              [sym("tc-store"), sym("old-alt-start"), 0n],
              [sym("tc-store"), sym("old-alt-end"), 0n],
              [
                sym("if"),
                [sym("!="), sym("ns"), 0n],
                [
                  sym("progn"),
                  [sym("hp-set"), sym("ns")],
                  [sym("hl-set"), sym("ne")],
                  [sym("call-void"), "rt_w1s_sync_arenas", sym("tc"), sym("ns")]
                ]
              ],
              [
                sym("call-void"),
                "rt_w1s_old_trim",
                sym("new_old"),
                sym("new_sz"),
                sym("live_o"),
                sym("extra_need"),
                [sym("if"), [sym("!="), sym("ns"), 0n], [sym("-"), sym("ne"), sym("ns")], 0n]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Compact no-BigInt `rt_w1n_f64_unbox_slow` and `rt_w1d_val_to_f32_bits` when BigInts are provably unconstructible. */
// local
function xaBeWasmDietNobigFltRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1n_f64_unbox_slow",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_err_not_num"],
      [sym("ret"), [sym("bits->f64"), 0n]]
    ],
    [
      sym("routine"),
      "rt_w1d_val_to_f32_bits",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("i32")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 0n],
          [
            sym("let"),
            [[sym("v"), sym("i64"), [sym("sar"), sym("w"), 3n]]],
            [sym("if"), [sym("=="), sym("v"), 0n], [sym("ret"), [sym("trunc"), sym("i32"), 0n]]],
            [
              sym("let*"),
              [
                [sym("neg"), sym("i64"), [sym("if"), [sym("<"), sym("v"), 0n], 1n, 0n]],
                [
                  sym("mag"),
                  sym("i64"),
                  [sym("if"), [sym("!="), sym("neg"), 0n], [sym("-"), 0n, sym("v")], sym("v")]
                ],
                [sym("lz"), sym("i64"), [sym("clz"), sym("mag")]],
                [sym("norm64"), sym("i64"), [sym("shl"), sym("mag"), sym("lz")]],
                [sym("exp"), sym("i64"), [sym("-"), 63n, sym("lz")]],
                [sym("mant"), sym("i64"), [sym("shr"), sym("norm64"), 40n]],
                [sym("rem40"), sym("i64"), [sym("and"), sym("norm64"), 1099511627775n]],
                [sym("rnd"), sym("i64"), [sym("shr"), sym("rem40"), 39n]],
                [sym("stk"), sym("i64"), [sym("and"), sym("rem40"), 549755813887n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("rnd"), 0n],
                  [sym("or"), [sym("!="), sym("stk"), 0n], [sym("!="), [sym("and"), sym("mant"), 1n], 0n]]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("mant"), [sym("+"), sym("mant"), 1n]],
                  [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("mant"), 24n], 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1n]],
                      [sym("set!"), sym("exp"), [sym("+"), sym("exp"), 1n]]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("fbits"),
                    sym("i64"),
                    [sym("or"), [sym("shl"), [sym("+"), sym("exp"), 127n], 23n], [sym("and"), sym("mant"), 8388607n]]
                  ]
                ],
                [
                  sym("ret"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("if"), [sym("!="), sym("neg"), 0n], [sym("or"), sym("fbits"), 2147483648n], sym("fbits")]
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("tg"), 5n],
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              216n
            ]
          ],
          [
            sym("ret"),
            [
              sym("f32->bits"),
              [sym("f64->f32"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]
            ]
          ]
        ],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), [sym("trunc"), sym("i32"), 0n]]
      ]
    ]
  ];
}

/** Zero-heap fixnum-only FFI scalar marshalers when `has-big` is nil and every `i64`/`u64`/`int` export param is guarded. */
// local
function xaBeWasmDietFfiFixRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_ffi_i64_to_val",
      [[sym("x"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("s"), sym("i64"), [sym("shl"), sym("x"), 3n]]],
        [
          sym("if"),
          [sym("!="), [sym("sar"), sym("s"), 3n], sym("x")],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_msg_i64ovf"]],
            [sym("ret"), [null]]
          ]
        ],
        [sym("ret"), [sym("i64->val"), sym("s")]]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_u64_to_val",
      [[sym("x"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), sym("x"), 1152921504606846975n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_msg_i64ovf"]],
          [sym("ret"), [null]]
        ]
      ],
      [sym("ret"), [sym("i64->val"), [sym("shl"), sym("x"), 3n]]]
    ],
    [
      sym("routine"),
      "rt_ffi_val_to_i64",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [sym("if"), [sym("=="), [sym("and"), sym("w"), 7n], 0n], [sym("ret"), [sym("sar"), sym("w"), 3n]]],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_val_to_u64",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("w"), 7n], 0n],
          [
            sym("let"),
            [[sym("n"), sym("i64"), [sym("sar"), sym("w"), 3n]]],
            [
              sym("if"),
              [sym("<"), sym("n"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_int_ovf"]],
                [sym("ret"), 0n]
              ]
            ],
            [sym("ret"), sym("n")]
          ]
        ],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Assemble all compact Wasm32 runtime overrides for raw-level overlay (pruned by closed-world `caps`). */
// local
function xaBeWasmRtDietOverridesFor(caps: unknown, rtSet: unknown, compactP: unknown, ffiFixP: unknown, mcuP: unknown): unknown {
  const usesSyms = al_bool((!((caps.get("uses-syms") ?? null) === null)));
  const usesHeap = al_bool((!((caps.get("uses-heap") ?? null) === null)));
  const hasBig = al_bool((!((caps.get("has-big") ?? null) === null)));
  const hasFlt = (
    al_bool((!((caps.get("has-f64") ?? null) === null))) ||
    (
      al_bool((!((caps.get("has-f64v") ?? null) === null))) ||
      (
        al_bool((!((caps.get("has-f32v") ?? null) === null))) ||
        al_bool((!((caps.get("has-f64s") ?? null) === null)))
      )
    )
  );
  const r0 = cons(
    [
      sym("routine"),
      "rt_restore_heap_regs",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ],
    cons(
      xaBeWasmDietInitTcRoutine(usesSyms, usesHeap, mcuP),
      xaAppendFast(
        xaBeWasmDietGcHooks(usesSyms, rtSet, compactP),
        xaAppendFast(
          xaBeWasmDietEqRoutines(caps, hasFlt, compactP),
          xaAppendFast(
            xaBeWasmDietHamtRoutines(rtSet),
            xaAppendFast(xaBeWasmDietF32DotRoutines(), xaBeWasmDietSymRoutines(true))
          )
        )
      )
    )
  );
  const r0a = (
    (!((caps.get("uses-arena") ?? null) === null))
      ? r0
      : xaAppendFast(
        [
          [
            sym("routine"),
            "rt_w1s_arena_grow",
            [[sym("need"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0n]
          ],
          [
            sym("routine"),
            "rt_w1s_sync_arenas",
            [[sym("tc"), sym("i64")], [sym("base_hp"), sym("i64")]],
            sym("->"),
            null,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
          ]
        ],
        r0
      )
  );
  const r0b = (
    al_truthy(compactP)
      ? xaAppendFast(
        xaBeWasmDietCompactGcLoops(),
        xaAppendFast(
          xaBeWasmDietCompactGcRun(),
          xaAppendFast(
            xaBeWasmDietCompactSha256Routine(),
            xaAppendFast(
              xaBeWasmDietCompactHeapRoutines(),
              xaAppendFast(
                xaBeWasmDietCompactVecRoutines(),
                xaAppendFast(xaBeWasmDietCompactFbipBeamRoutines(), r0a)
              )
            )
          )
        )
      )
      : r0a
  );
  const r0c = (
    (!((caps.get("has-map") ?? null) === null))
      ? r0b
      : xaAppendFast(
        [
          [
            sym("routine"),
            "rt_w1d_hnode_eq",
            [
              [sym("hn1"), sym("val")],
              [sym("hn2"), sym("val")],
              [sym("rem"), sym("i64")],
              [sym("slim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0n]
          ],
          [
            sym("routine"),
            "rt_w1d_hnode_eq_sb",
            [
              [sym("hn1"), sym("val")],
              [sym("hn2"), sym("val")],
              [sym("rem"), sym("i64")],
              [sym("slim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0n]
          ],
          [
            sym("routine"),
            "rt_w1d_hnode_no_nan",
            [[sym("hn"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 1n]
          ]
        ],
        r0b
      )
  );
  const r0d = (
    ((!((caps.get("has-f64s") ?? null) === null)) || (!((caps.get("has-i64s") ?? null) === null)))
      ? r0c
      : xaAppendFast(
        [
          [
            sym("routine"),
            "rt_vec_ref_raw",
            [[sym("col"), sym("val")], [sym("idx"), sym("val")], [sym("is_i64"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_err_type"],
            [sym("ret"), [null]]
          ],
          [
            sym("routine"),
            "rt_w1d_eq_cross_struct",
            [
              [sym("rs"), sym("val")],
              [sym("bv"), sym("val")],
              [sym("is_i64"), sym("i64")],
              [sym("nrem"), sym("i64")],
              [sym("slim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0n]
          ]
        ],
        r0c
      )
  );
  const r1a = (
    al_truthy(hasBig)
      ? r0d
      : xaAppendFast(
        xaBeWasmDietNobigFltRoutines(),
        (al_truthy(ffiFixP) ? xaAppendFast(xaBeWasmDietFfiFixRoutines(), r0d) : r0d)
      )
  );
  const r1 = (al_truthy(hasFlt) ? r1a : xaAppendFast(xaBeWasmDietNoF64Arith(rtSet), r1a));
  const r2 = cons(
    [
      sym("routine"),
      "rt_f64_parse_fast_raw",
      [[sym("s"), sym("val")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]
    ],
    r1
  );
  const r3 = xaAppendFast(
    xaBeWasmDietFmtNumRoutines(hasBig, compactP),
    xaAppendFast(
      xaBeWasmDietStrbufI64Routines(),
      xaAppendFast(
        xaBeWasmDietCrc32cRoutines(),
        xaAppendFast(
          xaBeWasmDietErrorRoutines(),
          xaAppendFast(xaBeWasmDietSgetRoutines(), xaAppendFast(xaBeWasmDietHasNanRoutines(hasFlt), r2))
        )
      )
    )
  );
  return cons(
    xaBeWasmDietPutRoutine(caps, rtSet),
    cons(
      xaBeWasmDietAtRoutine(caps, rtSet),
      cons(
        xaBeWasmDietStrRoutine(caps, rtSet),
        cons(
          xaBeWasmDietFmtInnerRoutine(caps, rtSet),
          cons(xaBeWasmDietErrI64Routine(caps), cons(xaBeWasmDietKeyCmpAtomRoutine(caps), r3))
        )
      )
    )
  );
}

/** True when `nm` is a generic arithmetic/formatting dispatcher whose `rt_f64_box` edge only runs if an f64 already exists. */
// local
function xaBeWasmGenericF64HubP(nm: unknown): unknown {
  return xaBeWasmStrCase(
    nm,
    ("rt_add2"(
      "rt_sub2",
      "rt_mul2",
      "rt_div2",
      "rt_mod2",
      "rt_w1n_add_slow",
      "rt_w1n_sub_slow",
      "rt_w1n_mul_slow",
      "rt_b_f64_add",
      "rt_b_f64_sub",
      "rt_b_f64_mul",
      "rt_b_f64_div",
      "rt_w1n_f64_add_slow",
      "rt_w1n_f64_sub_slow",
      "rt_w1n_f64_mul_slow",
      "rt_w1n_f64_div_slow",
      "rt_w1d_raws_at",
      "rt_w1d_fmt_inner",
      "rt_f64_box",
      "rt_w1d_f64_box",
      "rt_ffi_box_f64",
      "rt_b_f64_vec_ref",
      "rt_b_f32_vec_ref",
      "rt_vec_ref_raw"
    ))(true),
    else_(null)
  );
}

/** True when any non-hub surviving raw routine in `ks` calls `rt_f64_box` or `rt_w1d_f64_box`. */
// local
function xaBeWasmRawHasF64ProdP(ks: unknown, bodyM: unknown, td: unknown, bcloTbl: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const nm = head(ks);
    const bh = (al_truthy(xaBeWasmGenericF64HubP(nm)) ? null : xaSbGet(nm, bodyM));
    const refs = ((bh === null) ? null : xaAirRtRawScanBody(tail(bh), td, bcloTbl, null));
    if ((al_truthy(xaAirVInListP("rt_f64_box", refs)) ||
      al_truthy(xaAirVInListP("rt_w1d_f64_box", refs)))) {
      return true;
    } else {
      return xaBeWasmRawHasF64ProdP(tail(ks), bodyM, td, bcloTbl);
    }
  }
}

/** Set capability key `k` in `m` when already set or any runtime producer in `prods` survived in `rt-set`. */
// local
function xaBeWasmCapOrRt(m: unknown, k: unknown, prods: unknown, rtSet: unknown): unknown {
  if (((!((m.get(k) ?? null) === null)) || al_truthy(xaBeWasmBlkLiveP(prods, rtSet)))) {
    return mapPut(m, k, true);
  } else {
    return m;
  }
}

/**
 * Refine closed-world capability flags from raw shaken `visited` + `body-m` before lowering, ensuring
 * runtime-constructed BigInts, typed vectors, slices, pids, symbols, arenas, heap, and floats are never missed.
 */
// local
function xaBeWasmRefineCapsRaw(caps0: unknown, visited: unknown, bodyM: unknown, td: unknown, bcloTbl: unknown): unknown {
  const c1 = xaBeWasmCapOrRt(caps0, "has-big", [
    "rt_alloc_big",
    "rt_w1n_alloc_big_raw",
    "rt_i64_to_val",
    "rt_u64_to_val",
    "rt_w1d_i64_to_val",
    "rt_w1d_u64_to_val",
    "rt_w1d_alloc_big2",
    "rt_w1d_i128_to_val",
    "rt_big_norm",
    "rt_cstr_to_num"
  ], visited);
  const c2 = xaBeWasmCapOrRt(c1, "has-u8v", [
    "rt_b_u8_vec_make",
    "rt_b_u8_vec_from_list",
    "rt_w1d_u8_vec_make_slow",
    "rt_b_f64_vec_mask_filter",
    "rt_b_i32_vec_mask_range",
    "rt_b_sys_fd_read_bytes",
    "rt_b_fd_pread_u8",
    "rt_ffi_read_bytes"
  ], visited);
  const c3 = xaBeWasmCapOrRt(c2, "has-i32v", [
    "rt_b_i32_vec_make",
    "rt_b_i32_vec_from_list",
    "rt_w1d_i32_vec_make_slow",
    "rt_b_f64_vec_filter_sel",
    "rt_b_i32_vec_filter_range",
    "rt_b_i32_vec_filter_sel",
    "rt_b_i32_vec_pack_cond",
    "rt_b_i32_vec_add"
  ], visited);
  const c4 = xaBeWasmCapOrRt(c3, "has-i64v", [
    "rt_b_i64_vec_make",
    "rt_b_i64_vec_from_list",
    "rt_w1d_i64_vec_make_slow",
    "rt_b_i32_vec_hist",
    "rt_b_i64_vec_radix_part8",
    "rt_ffi_read_i64_vec"
  ], visited);
  const c5 = xaBeWasmCapOrRt(c4, "has-f32v", [
    "rt_b_f32_vec_make",
    "rt_b_f32_vec_from_list",
    "rt_w1d_f32_vec_make_slow",
    "rt_b_f32_vec_add",
    "rt_b_f32_vec_scale"
  ], visited);
  const c6 = xaBeWasmCapOrRt(c5, "has-f64v", [
    "rt_b_f64_vec_make",
    "rt_b_f64_vec_from_list",
    "rt_w1d_f64_vec_make_slow",
    "rt_b_f32_vec_dot_batch",
    "rt_b_f32_vec_dot_rows",
    "rt_b_i64_vec_hash_sum",
    "rt_b_i64_vec_radix_part8",
    "rt_ffi_read_f64_vec",
    "rt_b_fd_mmap_read_f64_vec"
  ], visited);
  const c7 = xaBeWasmCapOrRt(c6, "has-slice", ["rt_b_slice", "rt_w1d_slice_alloc_slow"], visited);
  const c7b = xaBeWasmCapOrRt(c7, "has-pid", ["rt_b_spawn", "rt_b_self", "rt_b_make_pid"], visited);
  const c7c = xaBeWasmCapOrRt(c7b, "has-ext-bytes", ["rt_ext_bytes_from_str", "rt_ext_bytes_slice", "rt_ffi_ext_bytes_wrap"], visited);
  const c7d = xaBeWasmCapOrRt(c7c, "has-mut-bytes", [
    "rt_mut_bytes_wrap",
    "rt_mut_bytes_len",
    "rt_mut_bytes_u8_at",
    "rt_mut_bytes_u16_at",
    "rt_mut_bytes_u32_at",
    "rt_mut_bytes_u8_set",
    "rt_mut_bytes_u16_set",
    "rt_mut_bytes_u32_set",
    "rt_mut_bytes_copy_from",
    "rt_mut_bytes_resolve"
  ], visited);
  const c8 = xaBeWasmCapOrRt(c7d, "uses-syms", [
    "rt_intern_buf",
    "rt_intern_buf_ptr",
    "rt_b_string_to_symbol",
    "rt_str_range_to_sym",
    "rt_init_syms_wasm"
  ], visited);
  const c9 = xaBeWasmCapOrRt(c8, "uses-arena", ["rt_arena_enter", "rt_arena_exit", "rt_arena_exit_mv", "rt_w2p_wasm_arena_unwind"], visited);
  const c10 = xaBeWasmCapOrRt(c9, "uses-heap", [
    "rt_alloc",
    "rt_alloc_slow",
    "rt_str_alloc",
    "rt_old_alloc",
    "rt_gc_run",
    "rt_b_cons",
    "rt_b_vec",
    "rt_b_map_from_pairs",
    "rt_intern_buf_ptr"
  ], visited);
  const c11 = (al_truthy((c10.get("uses-syms") ?? null)) ? mapPut(c10, "uses-heap", true) : c10);
  const hasF64 = (
    (!((c11.get("has-f64") ?? null) === null))
      ? true
      : (
        (!((c11.get("has-f64v") ?? null) === null))
          ? true
          : (
            (!((c11.get("has-f32v") ?? null) === null))
              ? true
              : (
                ((!((visited.get("rt_f64_box") ?? null) === null)) ||
                  (!((visited.get("rt_w1d_f64_box") ?? null) === null)))
                  ? xaBeWasmRawHasF64ProdP(mapKeys(visited), bodyM, td, bcloTbl)
                  : null
              )
          )
      )
  );
  if (al_truthy(hasF64)) {
    return mapPut(c11, "has-f64", true);
  } else {
    return c11;
  }
}

/** Overlay Alien-S routine forms `forms` onto `(list body-m alias-m sigs lbl-m form-m ovr-set)`. */
// local
function xaBeWasmOverlayForms(forms: unknown, st: unknown, markOvr: unknown): unknown {
  if ((forms === null)) {
    return st;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "routine"))) {
      const hdr = xaAirRtParseRoutineHdr(f);
      const nm = nth(0n, hdr);
      const ps = nth(1n, hdr);
      const rs = nth(2n, hdr);
      const ats = nth(3n, hdr);
      const bd = nth(4n, hdr);
      const ar = (al_truthy(xaAirRtVariadicRtP(nm)) ? -1n : xaListLen(ps));
      return xaBeWasmOverlayForms(tail(forms), [
        xaSbPut(nm, bd, nth(0n, st)),
        xaAirRtShakeRegAttrAliases(ats, nm, xaSbPut(nm, nm, nth(1n, st))),
        xaSbPut(nm, rs, nth(2n, st)),
        xaAirRtRegEntryAliases(ats, ar, xaSbPut(nm, [nm, null, ar], nth(3n, st))),
        mapPut(nth(4n, st), nm, f),
        (al_truthy(markOvr) ? mapPut(nth(5n, st), nm, true) : nth(5n, st))
      ], markOvr);
    } else {
      return xaBeWasmOverlayForms(tail(forms), st, markOvr);
    }
  }
}

/** Collect exact Wasm32 runtime roots from user AIR operands `ops` (`const-p` true only for `h.const`). */
// local
function xaBeWasmRootOps(ops: unknown, dm: unknown, constP: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    const a1 = xaAirVOpArg1(op);
    const acc1 = ((al_truthy(constP) &&
      al_eq(tg, sym("imm-sym")) &&
      (!(al_equal(stringDowncase(al_str(a1)), "t")))) ? cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", acc)) : ((al_truthy(constP) &&
      al_eq(tg, sym("imm-i")) &&
      numberp(a1) &&
      (!f64p(a1)) &&
      (!al_truthy(xaBeA64FixnumFits(a1)))) ? cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", acc)) : (al_eq(tg, sym("imm-data")) ? (() => {
      const e = ((dm === null) ? null : (dm.get(a1) ?? null));
      const kd = ((e === null) ? "" : nth(0n, e));
      if (al_equal(kd, "symbol")) {
        return cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", acc));
      } else if (al_equal(kd, "bigint")) {
        return cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", acc));
      } else if ((al_equal(kd, "pair") || al_equal(kd, "vec") || al_equal(kd, "map"))) {
        return cons(
          "rt_b_cons",
          cons(
            "rt_b_vec",
            cons(
              "rt_w2p_alloc_vec_nil",
              cons(
                "rt_rem_slot",
                cons("rt_b_map_from_pairs", cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", acc)))
              )
            )
          )
        );
      } else {
        return acc;
      }
    })() : acc)));
    return xaBeWasmRootOps(tail(ops), dm, constP, acc1);
  }
}

/** Collect exact Wasm32 runtime roots from user AIR instructions `i..n-1` onto `acc`. */
// local
function xaBeWasmRootInsts(insts: unknown, i: unknown, n: unknown, dm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const a0 = xaBeWasmRootOps(args, dm, al_equal(op, "h.const"), acc);
    const a1 = ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) ? (() => {
      const cn = xaAirVCalleeName(args);
      if ((stringp(cn) && al_truthy(stringEqAt(cn, 0n, "rt_")))) {
        return cons(cn, a0);
      } else {
        return a0;
      }
    })() : (al_equal(op, "l.sym.addr") ? (() => {
      const sn = al_str(xaAirVOpArg1(head(args)));
      if (al_truthy(stringEqAt(sn, 0n, "rt_"))) {
        return cons(sn, a0);
      } else {
        return a0;
      }
    })() : (al_equal(op, "l.alloc") ? cons("rt_cons_slow", cons("rt_alloc_slow", cons("rt_alloc", cons("rt_gc_run", a0)))) : (al_equal(op, "l.alloc.fill") ? cons(
      "rt_alloc_slow",
      cons("rt_alloc", cons("rt_gc_run", cons("rt_wasm_alloc_fill", cons("rt_rem_slot", a0))))
    ) : (al_equal(op, "l.store.wb") ? cons("rt_rem_slot", a0) : (al_equal(op, "h.clo.new") ? (
      (xaListLen(args) > 1n)
        ? cons(
          "rt_alloc_clo",
          cons("rt_rem_slot", cons("rt_alloc_slow", cons("rt_gc_run", cons("rt_err_arity_clo", a0))))
        )
        : cons("rt_err_arity_clo", a0)
    ) : ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) ? cons("rt_err_notfn", cons("rt_err_arity_clo", a0)) : ((al_equal(op, "l.sdiv") ||
      al_equal(op, "l.udiv") ||
      al_equal(op, "l.srem") ||
      al_equal(op, "l.urem")) ? cons("rt_div_zero", a0) : ((al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit")) ? cons(
      "rt_arena_enter",
      cons(
        "rt_arena_exit",
        cons("rt_arena_exit_mv", cons("rt_arena_unwind_to_depth", cons("rt_w2p_wasm_arena_unwind", a0)))
      )
    ) : (al_equal(op, "l.bswap") ? cons("rt_wasm_bswap64", a0) : (al_equal(op, "l.mulh") ? cons("rt_wasm_mulh", a0) : (al_equal(op, "l.umulh") ? cons("rt_wasm_umulh", a0) : (al_equal(op, "l.sys") ? cons(("rt_wasm_sys_" + al_str(xaAirVOpArg1(head(args)))), a0) : ((al_equal(op, "l.fma") || al_equal(op, "v.fma")) ? cons("rt_fma_soft_f64", cons("rt_fma_soft_f32", a0)) : ((al_equal(op, "l.fmsub") || al_equal(op, "v.fmsub")) ? cons("rt_fmsub_soft_f64", cons("rt_fmsub_soft_f32", a0)) : ((al_equal(op, "l.f16.widen") || al_equal(op, "v.f16.widen")) ? cons("rt_f16_to_f32", a0) : ((al_equal(op, "l.f16.narrow") || al_equal(op, "v.f16.narrow")) ? cons("rt_f32_to_f16", a0) : a0)))))))))))))))));
    return xaBeWasmRootInsts(insts, al_wrap((i + 1n)), n, dm, a1);
  }
}

/** Collect exact Wasm32 runtime roots across blocks `bi..nb-1` of a user function (including `unreachable` -> `rt_err_type`). */
// local
function xaBeWasmRootBlks(blks: unknown, bi: unknown, nb: unknown, dm: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return acc;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const a0 = xaBeWasmRootInsts(insts, 0n, xaAirVNinsts(insts), dm, acc);
    const tm = xaAirBlkTerm(b);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const a1 = xaBeWasmRootOps(targs, dm, null, a0);
    const rg = (
      ((!(tm === null)) && (!(xaBeWasmRetguard(xaAirTermAttrs(tm)) === null)))
        ? cons(
          "rt_wasm_retguard",
          cons("rt_wasm_retguard_state", cons("rt_err_i64_val", cons("rt_err_type", a1)))
        )
        : a1
    );
    const a2 = ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u") || al_equal(top, "tailcall.rt")) ? (() => {
      const cn = xaAirVCalleeName(targs);
      if ((stringp(cn) && al_truthy(stringEqAt(cn, 0n, "rt_")))) {
        return cons(cn, rg);
      } else {
        return rg;
      }
    })() : (al_equal(top, "tailcall.clo") ? cons("rt_err_notfn", cons("rt_err_arity_clo", rg)) : (al_equal(top, "trap") ? (() => {
      const k = al_str(xaAirVOpArg1(head(targs)));
      return cons(
        (al_equal(k, "user") ? "rt_b_error" : (al_equal(k, "user_str") ? "rt_wasm_error_str" : xaAirRtTrapLabel(k))),
        rg
      );
    })() : (al_equal(top, "unreachable") ? cons("rt_err_type", rg) : rg))));
    return xaBeWasmRootBlks(blks, al_wrap((bi + 1n)), nb, dm, a2);
  }
}

/** Collect exact Wasm32 runtime roots across all user functions `fns`. */
// local
function xaBeWasmRootFns(fns: unknown, dm: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    return xaBeWasmRootFns(tail(fns), dm, xaBeWasmRootBlks(blks, 0n, xaAirVNblks(blks), dm, acc));
  }
}

/**
 * True when `s` is a built-in Wasm32 backend intrinsic or unconditionally emitted Wasm static data cell (safe on the
 * zero-portable fast path without overlaying `xa-be-wasm-rt-diet-overrides-for`).
 */
// local
function xaBeWasmFastBuiltinP(s: unknown): unknown {
  return (
    al_equal(s, "rt_wasm_memory_size") ||
    (
      al_equal(s, "rt_wasm_memory_grow") ||
      (
        al_equal(s, "rt_wasm_host_write") ||
        (
          al_equal(s, "rt_wasm_host_read") ||
          (
            al_equal(s, "rt_wasm_host_exit") ||
            (
              al_equal(s, "rt_wasm_clock_ns") ||
              (
                al_equal(s, "rt_wasm_wall_ns") ||
                (
                  al_equal(s, "rt_wasm_stack_trap") ||
                  (
                    al_equal(s, "rt_wasm_oob_trap") ||
                    (
                      al_equal(s, "rt_wasm_sync_memlim") ||
                      (
                        al_equal(s, "rt_wasm_host_return") ||
                        (
                          al_equal(s, "rt_wasm_reset_state") ||
                          (
                            al_equal(s, "rt_wasm_leaf_cold") ||
                            (
                              al_equal(s, "rt_wasm_msg_i64ovf") ||
                              (
                                al_equal(s, "rt_wasm_restore_state") ||
                                (
                                  al_equal(s, "rt_wasm_image_end") ||
                                  (
                                    al_equal(s, "rt_wasm_mmap_base") ||
                                    (
                                      al_equal(s, "rt_wasm_mm_brk") ||
                                      (
                                        al_equal(s, "rt_wasm_mm_free") ||
                                        (
                                          al_equal(s, "rt_wasm_ffi_base") ||
                                          (
                                            al_equal(s, "rt_wasm_ffi_extent") ||
                                            (
                                              al_equal(s, "rt_wasm_ffi_free_head") ||
                                              (
                                                al_equal(s, "rt_wasm_ffi_limit") ||
                                                (
                                                  al_equal(s, "rt_wasm_msg_oob") ||
                                                  (
                                                    al_equal(s, "rt_wasm_msg_stk") ||
                                                    (
                                                      al_equal(s, "rt_wasm_sp_nl") ||
                                                      (
                                                        al_equal(s, "rt_wasm_tail_argv") ||
                                                        (
                                                          al_equal(s, "rt_wasm_scratch_cells") ||
                                                          (
                                                            al_equal(s, "rt_wasm_static_str_t") ||
                                                            (
                                                              al_equal(s, "rt_wasm_static_sym_t") ||
                                                              (
                                                                al_equal(s, "rt_semi_size") ||
                                                                (
                                                                  al_equal(s, "rt_hash_seed") ||
                                                                  (
                                                                    al_equal(s, "rt_val_empty_str") ||
                                                                    (al_equal(s, "rt_str_empty") || (al_equal(s, "rt_val_t") || al_equal(s, "rt_main_stk_limit")))
                                                                  )
                                                                )
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  );
}

/** True when every symbol in `ks` is either in `own-alias` or a built-in Wasm32 intrinsic/static data cell. */
// local
function xaBeWasmAllFastOkP(ks: unknown, ownAlias: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else {
    const s = head(ks);
    if ((al_truthy(xaSbHasP(s, ownAlias)) || al_truthy(xaBeWasmFastBuiltinP(s)))) {
      return xaBeWasmAllFastOkP(tail(ks), ownAlias);
    } else {
      return null;
    }
  }
}

/** Filter routine forms in `forms` to those visited in `vis` and matching `want-ovr` membership in `ovr-set`. */
// local
function xaBeWasmPickForms(forms: unknown, vis: unknown, ovrSet: unknown, wantOvr: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "routine"))) {
      const nm = xaAirRtRoutineName(f);
      const keep = (
        al_bool((!((vis.get(nm) ?? null) === null))) &&
        al_eq(al_bool((!((ovrSet.get(nm) ?? null) === null))), wantOvr)
      );
      return xaBeWasmPickForms(tail(forms), vis, ovrSet, wantOvr, (al_truthy(keep) ? cons(f, acc) : acc));
    } else {
      return xaBeWasmPickForms(tail(forms), vis, ovrSet, wantOvr, acc);
    }
  }
}

/** Collect visited own/override forms from `form-m` in deterministic order `names` (deduplicated via `seen`). */
// local
function xaBeWasmPickOwn(names: unknown, vis: unknown, formM: unknown, seen: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const nm = head(names);
    if ((((vis.get(nm) ?? null) === null) || (!((seen.get(nm) ?? null) === null)))) {
      return xaBeWasmPickOwn(tail(names), vis, formM, seen, acc);
    } else {
      const f = (formM.get(nm) ?? null);
      return xaBeWasmPickOwn(tail(names), vis, formM, mapPut(seen, nm, true), ((f === null) ? acc : cons(f, acc)));
    }
  }
}

/** True when maps `m1` and `m2` contain the exact same key set (used for monotonic fixpoint convergence). */
// local
function xaBeWasmMapEqP(m1: unknown, m2: unknown): unknown {
  return ((al_len(m1) === al_len(m2)) ? xaBeWasmNfAllInP(mapKeys(m1), m2) : null);
}

/** Compute exact raw-shaking roots for one fixpoint iteration given base `roots`, current `caps`, and previous `vis`. */
// local
function xaBeWasmRtIterRoots(roots: unknown, caps: unknown, vis: unknown): unknown {
  const w0 = (
    al_truthy((caps.get("uses-heap") ?? null))
      ? xaAppendFast(["rt_gc_run", "rt_alloc_slow", "rt_rem_slot", "rt_wasm_alloc_fill"], roots)
      : roots
  );
  const w1 = (
    al_truthy((caps.get("uses-arena") ?? null))
      ? xaAppendFast(["rt_arena_unwind_to_depth", "rt_w2p_wasm_arena_unwind"], w0)
      : w0
  );
  const w2 = (
    al_truthy((caps.get("uses-syms") ?? null))
      ? cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", w1))
      : w1
  );
  const w3 = (
    al_truthy((caps.get("has-big") ?? null))
      ? cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", w2))
      : w2
  );
  const w4 = (
    ((!(vis === null)) && al_truthy((vis.get("rt_call_clo") ?? null)))
      ? cons("rt_err_notfn", w3)
      : w3
  );
  if (((!(vis === null)) && al_truthy((vis.get("rt_call_clo_vec") ?? null)))) {
    return cons("rt_err_notfn", cons("rt_err_not_vec", cons("rt_prim_oob", w4)));
  } else {
    return w4;
  }
}

/**
 * True when S-expr `x` is a strippable ext-bytes (`sub`/`kind` 64, `code` 22) or mut-bytes (`sub`/`kind` 96, `code` 23)
 * atomic equality test under `(strip-eb strip-mb)`.
 */
// local
function xaBeWasmEbAtomTestP(x: unknown, stripEb: unknown, stripMb: unknown): unknown {
  return (
    pairp(x)
      ? (
        al_eq(head(x), sym("=="))
          ? (
            pairp(tail(x))
              ? (
                pairp(tail(tail(x)))
                  ? (
                    (tail(tail(tail(x))) === null)
                      ? al_or(
                        (
                          al_truthy(stripEb)
                            ? (
                              ((al_eq(nth(1n, x), sym("sub")) || al_eq(nth(1n, x), sym("kind"))) && al_equal(nth(2n, x), 64n)) ||
                              (al_eq(nth(1n, x), sym("code")) && al_equal(nth(2n, x), 22n))
                            )
                            : null
                        ),
                        () => (
                          al_truthy(stripMb)
                            ? (
                              ((al_eq(nth(1n, x), sym("sub")) || al_eq(nth(1n, x), sym("kind"))) && al_equal(nth(2n, x), 96n)) ||
                              (al_eq(nth(1n, x), sym("code")) && al_equal(nth(2n, x), 23n))
                            )
                            : null
                        )
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when every element of `xs` satisfies `xa-be-wasm-eb-atom-test-p`. */
// local
function xaBeWasmEbAllAtomsP(xs: unknown, stripEb: unknown, stripMb: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!(al_truthy(xaBeWasmEbAtomTestP(head(xs), stripEb, stripMb))))) {
    return null;
  } else {
    return xaBeWasmEbAllAtomsP(tail(xs), stripEb, stripMb);
  }
}

/** True when S-expr `x` is a strippable test (single equality or `(or ...)` whose arms are all strippable). */
// local
function xaBeWasmEbTestP(x: unknown, stripEb: unknown, stripMb: unknown): unknown {
  return al_or(
    xaBeWasmEbAtomTestP(x, stripEb, stripMb),
    () => (
      pairp(x)
        ? (
          al_eq(head(x), sym("or"))
            ? (pairp(tail(x)) ? xaBeWasmEbAllAtomsP(tail(x), stripEb, stripMb) : null)
            : null
        )
        : null
    )
  );
}

/**
 * Strip unreachable ext-bytes/mut-bytes arms and revert ext-bytes GC bitmasks in one Alien-S expression.
 * Uses explicit continuation stack so Stage-0 compliance holds (zero non-tail direct self-recursion).
 */
// local
function xaBeWasmStripEbExpr(expr: unknown, stripEb: unknown, stripMb: unknown): unknown {
  return xaBeWasmStripEbStep(expr, stripEb, stripMb, null);
}

/** Continuation trampoline for `xa-be-wasm-strip-eb-expr`. */
// local
function xaBeWasmStripEbStep(x: unknown, stripEb: unknown, stripMb: unknown, k: unknown): unknown {
  if ((al_truthy(stripEb) && al_equal(x, 38306088n))) {
    return xaBeWasmStripEbCont(38305832n, stripEb, stripMb, k);
  } else if ((al_truthy(stripEb) && al_equal(x, 577282360n))) {
    return xaBeWasmStripEbCont(577282104n, stripEb, stripMb, k);
  } else if ((al_truthy(stripEb) && al_equal(x, 577282362n))) {
    return xaBeWasmStripEbCont(577282106n, stripEb, stripMb, k);
  } else if ((!pairp(x))) {
    return xaBeWasmStripEbCont(x, stripEb, stripMb, k);
  } else if ((al_eq(head(x), sym("if")) &&
    pairp(tail(x)) &&
    al_truthy(xaBeWasmEbTestP(nth(1n, x), stripEb, stripMb)) &&
    (tail(tail(tail(x))) === null))) {
    return xaBeWasmStripEbCont([sym("progn")], stripEb, stripMb, k);
  } else {
    return xaBeWasmStripEbList(x, null, al_eq(head(x), sym("or")), stripEb, stripMb, k);
  }
}

/** Strip elements of list `xs`, dropping strippable tests from `(or ...)` forms and unwrapping 1-arm `(or a)`. */
// local
function xaBeWasmStripEbList(xs: unknown, acc: unknown, orP: unknown, stripEb: unknown, stripMb: unknown, k: unknown): unknown {
  if ((xs === null)) {
    const res = reverse(acc);
    const v = (
      (al_truthy(orP) && pairp(res) && pairp(tail(res)) && (tail(tail(res)) === null))
        ? head(tail(res))
        : res
    );
    return xaBeWasmStripEbCont(v, stripEb, stripMb, k);
  } else if ((al_truthy(orP) && al_truthy(xaBeWasmEbTestP(head(xs), stripEb, stripMb)))) {
    return xaBeWasmStripEbList(tail(xs), acc, orP, stripEb, stripMb, k);
  } else {
    return xaBeWasmStripEbStep(head(xs), stripEb, stripMb, cons([acc, tail(xs), orP], k));
  }
}

/** Apply one continuation frame of `xa-be-wasm-strip-eb-step`. */
// local
function xaBeWasmStripEbCont(v: unknown, stripEb: unknown, stripMb: unknown, k: unknown): unknown {
  if ((k === null)) {
    return v;
  } else {
    const fr = head(k);
    return xaBeWasmStripEbList(nth(1n, fr), cons(v, nth(0n, fr)), nth(2n, fr), stripEb, stripMb, tail(k));
  }
}

/** Shared routine names stripped of ext-bytes/mut-bytes arms when those types are absent. */
// local
function xaBeWasmEbNames(): unknown {
  return [
    "rt_type_name",
    "rt_w1d_hash_d",
    "rt_wasm_retguard",
    "rt_gc_scan_obj",
    "rt_w1s_gc_scan_major_loop",
    "rt_w1s_gc_scan_minor_loop",
    "rt_w1s_arena_evac_val",
    "rt_w1s_evac_slots",
    "rt_w1s_remset_ptr_obj_p",
    "rt_w1s_gc_scan_obj_2gen",
    "rt_w1s_gc_scan_obj_minor"
  ];
}

/** Collect routine forms matching `xa-be-wasm-eb-names` into a name -> form map for zero-bloat Wasm32 pruning. */
// local
function xaBeWasmEbCollectForms(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    return xaBeWasmEbCollectForms(tail(forms), (
      (pairp(f) &&
        al_equal(xaAirRtKwStr(head(f)), "routine") &&
        pairp(tail(f)) &&
        stringp(nth(1n, f)) &&
        al_truthy(xaTgtImplHasP(xaBeWasmEbNames(), nth(1n, f))))
        ? mapPut(acc, nth(1n, f), f)
        : acc
    ));
  }
}

/** Produce stripped Wasm32 overrides for shared routines containing kind-64/96 / code-22/23 arms when absent. */
// local
function xaBeWasmEbZeroBloatOverrides(caps: unknown, ebFmap: unknown, stBase: unknown): unknown {
  const stripEb = al_bool((!(al_truthy((caps.get("has-ext-bytes") ?? null)))));
  const stripMb = al_bool((!(al_truthy((caps.get("has-mut-bytes") ?? null)))));
  if (((!al_truthy(stripEb)) && (!al_truthy(stripMb)))) {
    return null;
  } else {
    return xaBeWasmEbZbLoop(xaBeWasmEbNames(), ebFmap, nth(4n, stBase), stripEb, stripMb, null);
  }
}

/** Lookup and strip each named routine in `nms` from `ovrmap` (preferred) or `base-fmap`, prepending to `acc`. */
// local
function xaBeWasmEbZbLoop(nms: unknown, baseFmap: unknown, ovrmap: unknown, stripEb: unknown, stripMb: unknown, acc: unknown): unknown {
  if ((nms === null)) {
    return acc;
  } else {
    const nm = head(nms);
    const f0 = (ovrmap.get(nm) ?? null);
    const f = ((f0 === null) ? (baseFmap.get(nm) ?? null) : f0);
    return xaBeWasmEbZbLoop(tail(nms), baseFmap, ovrmap, stripEb, stripMb, ((f === null) ? acc : cons(xaBeWasmStripEbExpr(f, stripEb, stripMb), acc)));
  }
}

/** Run monotonic capability-refinement and raw runtime shaking to a genuine fixpoint (fails closed if `rem` exhausts). */
// local
function xaBeWasmRtFixpoint(rem: unknown, caps: unknown, vis: unknown, st0: unknown, rtFullSet: unknown, ownBase: unknown, baseRoots: unknown, td: unknown, bcloTbl: unknown, compactP: unknown, ebFmap: unknown, ffiFixP: unknown, mcuP: unknown): unknown {
  const ovrs0 = xaAppendFast(
    ownBase,
    xaAppendFast(
      xaBeWasmRtOverrideRoutines(),
      xaAppendFast(
        xaBeWasmBulkRtOverrides(),
        xaAppendFast(
          xaBeWasmR5PngOverrides(),
          xaBeWasmRtDietOverridesFor(caps, rtFullSet, compactP, ffiFixP, mcuP)
        )
      )
    )
  );
  const stPre = xaBeWasmOverlayForms(ovrs0, st0, true);
  const zb = xaBeWasmEbZeroBloatOverrides(caps, ebFmap, stPre);
  const st = ((zb === null) ? stPre : xaBeWasmOverlayForms(zb, stPre, true));
  const w = xaBeWasmRtIterRoots(baseRoots, caps, vis);
  const visNext = xaAirRtRawWorklistIndexed(w, new Map(), nth(1n, st), nth(0n, st), td, bcloTbl, null);
  const capsNext = xaBeWasmRefineCapsRaw(caps, visNext, nth(0n, st), td, bcloTbl);
  if (((!(vis === null)) &&
    al_truthy(xaBeWasmMapEqP(caps, capsNext)) &&
    al_truthy(xaBeWasmMapEqP(vis, visNext)))) {
    return [capsNext, visNext, st];
  } else if ((rem <= 1n)) {
    throw new Error("xa-be-wasm: runtime capability/shaking fixpoint did not converge");
  } else {
    return xaBeWasmRtFixpoint(al_wrap((rem - 1n)), capsNext, visNext, st0, rtFullSet, ownBase, baseRoots, td, bcloTbl, compactP, ebFmap, ffiFixP, mcuP);
  }
}

/** Collect exact `rt_ffi_*` param marshalers for export-c parameter list `ps`. */
// local
function xaBeWasmExpProots(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaBeWasmExpProots(tail(ps), xaBeWasmStrCase(
      al_str(tail(head(ps))),
      ("i64"("int", "i32"))(cons("rt_ffi_i64_to_val", acc)),
      ("u64"("u32", "c-ptr"))(cons("rt_ffi_u64_to_val", acc)),
      "bool"(cons("rt_ffi_bool_to_val", acc)),
      "f64"("f32")(cons("rt_ffi_box_f64", acc)),
      "c-str"(cons("rt_ffi_cstr_to_val", acc)),
      "c-bytes"(cons("rt_ffi_cbytes_to_val", acc)),
      "c-mut-bytes"(cons("rt_ffi_cmutbytes_to_val", acc)),
      else_(acc)
    ));
  }
}

/** Collect exact `rt_ffi_*` param and return marshalers required across all export-c descriptors `exps`. */
// local
function xaBeWasmExpRoots(exps: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return acc;
  } else {
    const d = head(exps);
    const a0 = xaBeWasmExpProots(xaFfiExpParams(d), acc);
    return xaBeWasmExpRoots(tail(exps), xaBeWasmStrCase(
      al_str(xaFfiExpRet(d)),
      "i64"("int")(cons("rt_ffi_val_to_i64", a0)),
      "u64"(cons("rt_ffi_val_to_u64", a0)),
      "i32"(cons("rt_ffi_val_to_i32", a0)),
      "u32"("c-ptr")(cons("rt_ffi_val_to_u32", a0)),
      "bool"(cons("rt_ffi_val_to_bool", a0)),
      "f64"(cons("rt_ffi_val_to_f64", a0)),
      "f32"(cons("rt_ffi_val_to_f32", a0)),
      else_(a0)
    ));
  }
}

/** Scan instructions `i..n-1` of an entry guard block, recording `rt_wasm_chk_i64` vars until the first non-guard op. */
// local
function xaBeWasmFnFixInsts(insts: unknown, i: unknown, n: unknown, ok: unknown): unknown {
  if ((i >= n)) {
    return cons(true, ok);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "call.rt") &&
      al_equal(xaAirVCalleeName(args), "rt_wasm_chk_i64") &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")))) {
      return xaBeWasmFnFixInsts(insts, al_wrap((i + 1n)), n, mapPut(ok, xaAirVOpArg1(nth(1n, args)), true));
    } else if ((al_equal(op, "l.val.bits") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "h.const") ||
      al_equal(op, "h.refine"))) {
      return xaBeWasmFnFixInsts(insts, al_wrap((i + 1n)), n, ok);
    } else {
      return cons(null, ok);
    }
  }
}

/** Walk entry fixnum-guard blocks of `fn` (supporting both outlined `rt_wasm_chk_i64` and raw `br` -> `trap i64` diamonds). */
// local
function xaBeWasmFnFixWalk(blks: unknown, bidx: unknown, bi: unknown, rem: unknown, ok: unknown): unknown {
  if (((bi === null) || (rem <= 0n))) {
    return ok;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const ni = xaAirVNinsts(insts);
    const sr = xaBeWasmFnFixInsts(insts, 0n, ni, ok);
    const ok1 = tail(sr);
    const tm = xaAirBlkTerm(b);
    if (((head(sr) === null) || (tm === null))) {
      return ok1;
    } else {
      const top = al_str(xaAirTermOp(tm));
      const ta = xaAirTermArgs(tm);
      if ((al_equal(top, "jump") &&
        pairp(ta) &&
        al_eq(head(head(ta)), sym("blk-ref")) &&
        (nth(2n, head(ta)) === null))) {
        return xaBeWasmFnFixWalk(blks, bidx, (bidx.get(nth(1n, head(ta))) ?? null), al_wrap((rem - 1n)), ok1);
      } else if ((al_equal(top, "br") &&
        (xaListLen(ta) >= 3n) &&
        al_eq(xaAirVOpTag(head(ta)), sym("var")) &&
        al_eq(head(nth(1n, ta)), sym("blk-ref")) &&
        (nth(2n, nth(1n, ta)) === null) &&
        al_eq(head(nth(2n, ta)), sym("blk-ref")) &&
        (nth(2n, nth(2n, ta)) === null))) {
        const gv = xaBeWasmBlkTag0Var(insts, 0n, ni, xaAirVOpArg1(head(ta)), new Map(), new Map(), new Map());
        if ((gv === null)) {
          return ok1;
        } else {
          const okBn = nth(1n, (al_truthy(tail(gv)) ? nth(1n, ta) : nth(2n, ta)));
          const trBi = (bidx.get(nth(1n, (al_truthy(tail(gv)) ? nth(2n, ta) : nth(1n, ta)))) ?? null);
          const tb = ((trBi === null) ? null : xaAirVBlkAt(blks, trBi));
          const ttm = ((tb === null) ? null : xaAirBlkTerm(tb));
          const tta = ((ttm === null) ? null : xaAirTermArgs(ttm));
          if (((!(tb === null)) &&
            (xaAirVNinsts(xaAirBlkInsts(tb)) === 0n) &&
            (!(ttm === null)) &&
            al_equal(al_str(xaAirTermOp(ttm)), "trap") &&
            (xaListLen(tta) === 2n) &&
            al_equal(al_str(xaAirVOpArg1(head(tta))), "i64") &&
            al_eq(xaAirVOpTag(nth(1n, tta)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(1n, tta)), head(gv)))) {
            return xaBeWasmFnFixWalk(blks, bidx, (bidx.get(okBn) ?? null), al_wrap((rem - 1n)), mapPut(ok1, head(gv), true));
          } else {
            return ok1;
          }
        }
      } else {
        return ok1;
      }
    }
  }
}

/** Verify every export-c parameter in `eps` fits in fixnum/imm or is entry-guarded as `i64` in `ok`. */
// local
function xaBeWasmExpPfixP(eps: unknown, fps: unknown, ok: unknown): unknown {
  if ((eps === null)) {
    return true;
  } else if ((fps === null)) {
    return null;
  } else {
    const ty = al_str(tail(head(eps)));
    const pn = xaAirVParamName(head(fps));
    if ((al_equal(ty, "i32") || al_equal(ty, "u32") || al_equal(ty, "c-ptr") || al_equal(ty, "bool"))) {
      return xaBeWasmExpPfixP(tail(eps), tail(fps), ok);
    } else if (((al_equal(ty, "i64") || al_equal(ty, "int") || al_equal(ty, "u64")) &&
      (!((ok.get(pn) ?? null) === null)))) {
      return xaBeWasmExpPfixP(tail(eps), tail(fps), ok);
    } else {
      return null;
    }
  }
}

/** True when every export in `exps` has zero heap-allocating params and entry-guards all 64-bit integer params as `i64`. */
// local
function xaBeWasmExpsFixP(exps: unknown, fns: unknown): unknown {
  if ((exps === null)) {
    return true;
  } else {
    const d = head(exps);
    const fn = xaBeWasmFindFn(al_str(xaFfiExpAlienFn(d)), fns);
    if (((fn === null) || (xaAirVNblks(xaAirFnBlocks(fn)) <= 0n))) {
      return null;
    } else {
      const blks = xaAirFnBlocks(fn);
      const ep = xaAirBlkParams(xaAirVBlkAt(blks, 0n));
      const fps = ((ep === null) ? xaAirFnParams(fn) : ep);
      const ok = xaBeWasmFnFixWalk(blks, xaAirFnBlkidx(fn), 0n, 32n, new Map());
      if (al_truthy(xaBeWasmExpPfixP(xaFfiExpParams(d), fps, ok))) {
        return xaBeWasmExpsFixP(tail(exps), fns);
      } else {
        return null;
      }
    }
  }
}

/** Find AIR-L function named `nm` in list `fns`, or nil. */
export function xaBeWasmFindFn(nm: unknown, fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_equal(al_str(xaAirFnName(head(fns))), nm)) {
    return head(fns);
  } else {
    return xaBeWasmFindFn(nm, tail(fns));
  }
}

/** Build and tree-shake the Wasm runtime with optional MCU zero-pointer-FFI shaking (`allow-mcu`). */
export function xaBeWasmBuildRtMode(td: unknown, lmod: unknown, cmod: unknown, dm: unknown, bcloFlbls: unknown, bcloRefs0: unknown, exps: unknown, exts: unknown, caps0: unknown, libP: unknown, allowMcu: unknown): unknown {
  const bcloTbl = xaAirRtBcloTable();
  const ufns = xaAirModFuncs(lmod);
  const ffiFixP = (pairp(exps) ? xaBeWasmExpsFixP(exps, ufns) : null);
  const capsIn = (al_truthy(ffiFixP) ? xaBeWasmAnalyzeCaps(lmod, dm, null, exts, bcloFlbls) : caps0);
  const mcuP = (al_truthy(allowMcu) ? xaBeWasmMcuCandP(td, libP, capsIn, exps, exts, bcloFlbls, ufns) : null);
  const seedRt = (
    al_truthy(mcuP)
      ? ["rt_init_main_tc"]
      : ["rt_init_main_tc", "rt_wasm_ffi_alloc", "rt_wasm_ffi_free"]
  );
  const r0 = xaBeWasmRootFns(ufns, dm, xaAppendFast(bcloFlbls, seedRt));
  const r1 = (pairp(bcloFlbls) ? cons("rt_err_arity_clo", r0) : r0);
  const r2 = (pairp(exps) ? xaBeWasmExpRoots(exps, r1) : r1);
  const r3a = (
    (pairp(exts) || al_truthy((capsIn.get("uses-ffi-cleanup") ?? null)))
      ? cons("rt_ffi_cleanup_unwind", r2)
      : r2
  );
  const r3 = (
    (al_truthy(xaTgtImplHasP(r0, "rt_ffi_handle_take")) ||
      al_truthy(xaTgtImplHasP(r0, "rt_ffi_handle_new")))
      ? cons("rt_ffi_handle_poison_busy", r3a)
      : r3a
  );
  const r4 = (
    al_truthy((capsIn.get("uses-arena") ?? null))
      ? xaAppendFast(
        [
          "rt_arena_unwind_to_depth",
          "rt_w2p_wasm_arena_unwind",
          "rt_arena_enter",
          "rt_arena_exit",
          "rt_arena_exit_mv"
        ],
        r3
      )
      : r3
  );
  const r5 = (
    al_truthy((capsIn.get("uses-syms") ?? null))
      ? cons("rt_init_syms_wasm", cons("rt_intern_buf_ptr", r4))
      : r4
  );
  const r6 = (
    al_truthy((capsIn.get("has-big") ?? null))
      ? cons("rt_init_bigs_wasm", cons("rt_cstr_to_num", r5))
      : r5
  );
  const ownBase = xaAppendFast(
    xaBeWasmRtSysRoutines(),
    xaAppendFast(xaBeWasmRtHelperRoutines(), xaBeWasmRtFfiRoutines())
  );
  const fastTry = (
    al_bool(((capsIn.get("uses-heap") ?? null) === null)) &&
    (
      al_bool(((capsIn.get("uses-syms") ?? null) === null)) &&
      (
        al_bool(((capsIn.get("uses-arena") ?? null) === null)) &&
        (
          al_bool(((capsIn.get("uses-ffi-cleanup") ?? null) === null)) &&
          (al_bool((exps === null)) && (al_bool((exts === null)) && al_bool((bcloFlbls === null))))
        )
      )
    )
  );
  const fastForms = (
    al_truthy(fastTry)
      ? cons(
        xaBeWasmDietInitTcRoutine(null, null, null),
        cons(
          [
            sym("routine"),
            "rt_restore_heap_regs",
            null,
            sym("->"),
            null,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
          ],
          cons(
            [
              sym("routine"),
              "rt_sb_stack_err",
              null,
              sym("->"),
              null,
              [sym("attrs"), sym("noguard"), sym("noreturn")],
              [sym("call-void"), "rt_wasm_stack_trap"],
              [sym("ret")]
            ],
            ownBase
          )
        )
      )
      : null
  );
  const fst = (
    al_truthy(fastTry)
      ? xaBeWasmOverlayForms(fastForms, [new Map(), new Map(), xaBeWasmIntrinsicSigs(xaAirRtDefaultSigs()), new Map(), new Map(), new Map()], true)
      : null
  );
  const fvis = (
    al_truthy(fastTry)
      ? xaAirRtRawWorklistIndexed(r6, new Map(), nth(1n, fst), nth(0n, fst), td, bcloTbl, null)
      : null
  );
  if ((al_truthy(fastTry) && al_truthy(xaBeWasmAllFastOkP(mapKeys(fvis), nth(1n, fst))))) {
    const ofrms = xaBeWasmPickOwn(mapKeys(nth(5n, fst)), fvis, nth(4n, fst), new Map(), null);
    const ofns = xaAirRtLowerRoutines(ofrms, td, nth(2n, fst));
    return [null, ofns, new Map(), new Map(), null, capsIn, bcloRefs0, null];
  } else {
    return xaBeWasmBuildRtGeneral(td, cmod, r6, ownBase, bcloRefs0, bcloTbl, capsIn, ffiFixP, mcuP);
  }
}

/** General single-pass Wasm32 runtime builder when at least one portable runtime routine is reachable. */
// local
function xaBeWasmBuildRtGeneral(td: unknown, cmod: unknown, roots: unknown, ownBase: unknown, bcloRefs0: unknown, bcloTbl: unknown, caps0: unknown, ffiFixP: unknown, mcuP: unknown): unknown {
  const wo = nth(8n, td);
  const compactP = (al_bool((!(wo === null))) && al_bool((!((wo.get("compact") ?? null) === null))));
  const forms = xaAirRtFullMergedFormsFor(td);
  const maps = xaAirRtRawBuildMapsAndLbls(
    forms,
    new Map(),
    new Map(),
    xaBeWasmIntrinsicSigs(xaAirRtDefaultSigs()),
    null,
    new Map()
  );
  const st0 = [nth(0n, maps), nth(1n, maps), nth(2n, maps), nth(4n, maps), new Map(), new Map()];
  const rtFullSet = nth(0n, maps);
  const sysRoots = [
    "rt_sb_stack_err",
    "rt_wasm_sys_mmap",
    "rt_wasm_sys_munmap",
    "rt_wasm_sys_write",
    "rt_wasm_sys_read",
    "rt_wasm_sys_exit_group",
    "rt_wasm_sys_exit",
    "rt_wasm_sys_clock_gettime",
    "rt_wasm_bswap64",
    "rt_wasm_umulh",
    "rt_wasm_mulh"
  ];
  const baseRoots = xaAppendFast(sysRoots, roots);
  const ebFmap = xaBeWasmEbCollectForms(forms, new Map());
  const fp = xaBeWasmRtFixpoint(16n, caps0, null, st0, rtFullSet, ownBase, baseRoots, td, bcloTbl, compactP, ebFmap, ffiFixP, mcuP);
  const caps = nth(0n, fp);
  const vis = nth(1n, fp);
  const st = nth(2n, fp);
  const dr = xaAirRtSplitModItems(forms, null, null);
  const rtModData = xaAirRtRawLiveData(head(dr), vis, null);
  const rfnsRaw = xaBeWasmPickForms(tail(dr), vis, nth(5n, st), null, null);
  const ownRaw = xaBeWasmPickOwn(mapKeys(nth(5n, st)), vis, nth(4n, st), new Map(), null);
  const rfns = xaAirRtLowerRoutines(rfnsRaw, td, nth(2n, st));
  const ownFns = xaAirRtLowerRoutines(ownRaw, td, nth(2n, st));
  const rtMod = xaAirMkMod("xa_rt_full", rtModData, xaAppendFast(rfns, ownFns), ["privileged"]);
  const bcloRefs1 = xaAirM4bMergeBclos(bcloRefs0, xaAirRtCollectBcloRefs(rtMod, cmod));
  const rtDm = xaAirBuildDataMapLoop(rtModData, new Map());
  const rtLblMap = xaAirRtAddTrampLbls(nth(3n, st));
  return [rfns, ownFns, rtDm, rtLblMap, rtModData, caps, bcloRefs1, mcuP];
}

/** Return the first missing runtime dependency name for stub `nm` in `mc`, or nil when all required helpers exist. */
export function xaBeWasmStubMissingDep(nm: unknown, mc: unknown): unknown {
  return xaBeWasmStrCase(
    nm,
    "rt_gc_entry"(((xaBeWasmFnInfo("rt_gc_run", mc) === null) ? "rt_gc_run" : null)),
    "rt_call_clo"(((xaBeWasmFnInfo("rt_err_notfn", mc) === null) ? "rt_err_notfn" : null)),
    "rt_call_clo_vec"(((xaBeWasmFnInfo("rt_err_notfn", mc) === null) ? "rt_err_notfn" : ((xaBeWasmFnInfo("rt_err_not_vec", mc) === null) ? "rt_err_not_vec" : ((xaBeWasmFnInfo("rt_prim_oob", mc) === null) ? "rt_prim_oob" : null)))),
    "__wasm_alloc_hdr"(((xaBeWasmFnInfo("rt_alloc_slow", mc) === null) ? "rt_alloc_slow" : null)),
    ("__wasm_sdiv"("__wasm_udiv", "__wasm_srem", "__wasm_urem"))(((xaBeWasmFnInfo("rt_div_zero", mc) === null) ? "rt_div_zero" : null)),
    else_(null)
  );
}

/** Fail closed at build time if any reachable stub in `live-seen` is missing a required runtime dependency. */
export function xaBeWasmVerifyLiveStubs(specs: unknown, liveSeen: unknown, mc: unknown): unknown {
  if ((specs === null)) {
    return true;
  } else {
    const nm = nth(0n, head(specs));
    const idx = xaBeWasmFidx(nm, mc);
    const dep = (((liveSeen.get(idx) ?? null) === null) ? null : xaBeWasmStubMissingDep(nm, mc));
    if ((!(dep === null))) {
      throw new Error(("xa-be-wasm: reachable stub " + nm + " missing required runtime helper " + dep));
    } else {
      return xaBeWasmVerifyLiveStubs(tail(specs), liveSeen, mc);
    }
  }
}

/** True when runtime builtin `nm` always returns a tagged string (tag 2). */
// local
function xaBeWasmStrRtP(nm: unknown): unknown {
  return xaBeWasmStrCase(
    nm,
    ("rt_b_str"(
      "rt_str_append2",
      "rt_b_string_append",
      "rt_b_string_join",
      "rt_b_substring",
      "rt_b_string_downcase",
      "rt_b_symbol_to_string",
      "rt_b_number_to_string",
      "rt_b_format_sexp",
      "rt_b_f64_to_str",
      "rt_b_slice_to_string",
      "rt_b_strbuf_to_str",
      "rt_b_bytes_concat",
      "rt_b_read_file",
      "rt_b_mmap_file",
      "rt_wasm_print_str_fd"
    ))(true),
    else_(null)
  );
}

/** True when `fn` mentions any `rt_b_print`, `rt_b_print_err`, `rt_b_str`, or single-arg `trap user`. */
// local
function xaBeWasmFnHasPsP(blks: unknown, bi: unknown, nb: unknown): unknown {
  if ((bi >= nb)) {
    return null;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const tm = xaAirBlkTerm(b);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const tn = (al_equal(top, "tailcall.rt") ? xaAirVCalleeName(targs) : null);
    const isUerr = (
      al_equal(top, "trap") &&
      (al_bool((xaListLen(targs) === 2n)) && al_equal(al_str(xaAirVOpArg1(head(targs))), "user"))
    );
    if ((al_equal(tn, "rt_b_print") ||
      al_equal(tn, "rt_b_print_err") ||
      al_equal(tn, "rt_b_str") ||
      al_truthy(isUerr) ||
      al_truthy(xaBeWasmInstsHasPsP(xaAirBlkInsts(b), 0n, xaAirVNinsts(xaAirBlkInsts(b)))))) {
      return true;
    } else {
      return xaBeWasmFnHasPsP(blks, al_wrap((bi + 1n)), nb);
    }
  }
}

/** Helper for `xa-be-wasm-fn-has-ps-p` over block instructions `i..n-1`. */
// local
function xaBeWasmInstsHasPsP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const cn = (al_equal(al_str(xaAirInstOp(ins)), "call.rt") ? xaAirVCalleeName(xaAirInstArgs(ins)) : null);
    if ((al_equal(cn, "rt_b_print") || al_equal(cn, "rt_b_print_err") || al_equal(cn, "rt_b_str"))) {
      return true;
    } else {
      return xaBeWasmInstsHasPsP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Collect direct string-typed and fixnum-typed SSA defs across instructions `i..n-1` into `(cons sm fm)`. */
// local
function xaBeWasmSfInsts(insts: unknown, i: unknown, n: unknown, dm: unknown, sm: unknown, fm: unknown): unknown {
  if ((i >= n)) {
    return cons(sm, fm);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    if (((ds === null) || pairp(tail(ds)))) {
      return xaBeWasmSfInsts(insts, al_wrap((i + 1n)), n, dm, sm, fm);
    } else {
      const dn = xaAirVDstName(head(ds));
      const op = al_str(xaAirInstOp(ins));
      const args = xaAirInstArgs(ins);
      const fk = xaAirH2lExtractFactKind(xaAirInstFacts(ins));
      const isS = (
        al_equal(fk, "string")
          ? true
          : al_or(
            (
              al_equal(op, "h.const")
                ? (
                  pairp(args)
                    ? (
                      al_eq(xaAirVOpTag(head(args)), sym("imm-str"))
                        ? true
                        : (
                          al_eq(xaAirVOpTag(head(args)), sym("imm-data"))
                            ? (() => {
                              const e = ((dm === null) ? null : (dm.get(xaAirVOpArg1(head(args))) ?? null));
                              return (pairp(e) && al_equal(nth(0n, e), "string"));
                            })()
                            : null
                        )
                    )
                    : null
                )
                : null
            ),
            () => (
              (al_equal(op, "l.tag") &&
                pairp(tail(args)) &&
                al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
                al_equal(xaAirVOpArg1(nth(1n, args)), 2n))
                ? true
                : (al_equal(op, "call.rt") ? xaBeWasmStrRtP(xaAirVCalleeName(args)) : null)
            )
          )
      );
      const isF = (
        al_equal(fk, "fix")
          ? true
          : (
            al_equal(op, "l.fix.word")
              ? true
              : (
                al_equal(op, "h.const")
                  ? (
                    pairp(args)
                      ? (
                        al_eq(xaAirVOpTag(head(args)), sym("imm-i"))
                          ? (
                            numberp(xaAirVOpArg1(head(args)))
                              ? ((!f64p(xaAirVOpArg1(head(args)))) ? xaBeA64FixnumFits(xaAirVOpArg1(head(args))) : null)
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
          )
      );
      return xaBeWasmSfInsts(insts, al_wrap((i + 1n)), n, dm, (al_truthy(isS) ? mapPut(sm, dn, true) : sm), (al_truthy(isF) ? mapPut(fm, dn, true) : fm));
    }
  }
}

/** Collect `(blk-ref name args)` nodes from an operand worklist `stk` onto `acc` (100% tail-recursive). */
// local
function xaBeWasmCollectBrefs(stk: unknown, acc: unknown): unknown {
  if ((!pairp(stk))) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaBeWasmCollectBrefs(rem, acc);
    } else if (al_eq(head(x), sym("blk-ref"))) {
      return xaBeWasmCollectBrefs(rem, cons(x, acc));
    } else if (al_eq(head(x), sym("var"))) {
      return xaBeWasmCollectBrefs(rem, acc);
    } else if (symbolp(head(x))) {
      return xaBeWasmCollectBrefs(cons(tail(x), rem), acc);
    } else {
      return xaBeWasmCollectBrefs(cons(head(x), cons(tail(x), rem)), acc);
    }
  }
}

/** Collect `(blk-ref ...)` nodes from block instructions `i..n-1` (covers `h.catch.enter` handler edges). */
// local
function xaBeWasmInstBrefs(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    return xaBeWasmInstBrefs(insts, al_wrap((i + 1n)), n, xaBeWasmCollectBrefs(xaAirInstArgs(ins), acc));
  }
}

/** Collect direct `(sm fm)` facts and per-block outgoing `(blk-ref ...)` edges (instructions + terminators). */
// local
function xaBeWasmSfBlks(blks: unknown, bi: unknown, nb: unknown, dm: unknown, sm: unknown, fm: unknown, bmap: unknown, rawEdges: unknown): unknown {
  if ((bi >= nb)) {
    return [sm, fm, bmap, rawEdges];
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    const insts = xaAirBlkInsts(b);
    const ni = xaAirVNinsts(insts);
    const sf = xaBeWasmSfInsts(insts, 0n, ni, dm, sm, fm);
    const tm = xaAirBlkTerm(b);
    const eb0 = xaBeWasmInstBrefs(insts, 0n, ni, null);
    const ebs = ((tm === null) ? eb0 : xaBeWasmCollectBrefs(xaAirTermArgs(tm), eb0));
    return xaBeWasmSfBlks(blks, al_wrap((bi + 1n)), nb, dm, head(sf), tail(sf), mapPut(bmap, bn, b), mapPut(rawEdges, bn, ebs));
  }
}

/** Compute the exact set of block names reachable from entry worklist `wl` over `raw-edges`. */
// local
function xaBeWasmCfgReach(wl: unknown, reach: unknown, rawEdges: unknown): unknown {
  if ((wl === null)) {
    return reach;
  } else if ((!((reach.get(head(wl)) ?? null) === null))) {
    return xaBeWasmCfgReach(tail(wl), reach, rawEdges);
  } else {
    const bn = head(wl);
    return xaBeWasmCfgReach(xaAirIpaFwdNames((rawEdges.get(bn) ?? null), tail(wl)), mapPut(reach, bn, true), rawEdges);
  }
}

/** Record reachable outgoing edges `brs` from `src-bn` into `(list in-cnt rpreds rincs)` (counting multiplicity). */
// local
function xaBeWasmAddReachEdges(brs: unknown, srcBn: unknown, inCnt: unknown, rpreds: unknown, rincs: unknown): unknown {
  if ((brs === null)) {
    return [inCnt, rpreds, rincs];
  } else {
    const br = head(brs);
    const tn = nth(1n, br);
    const as = nth(2n, br);
    const c = (inCnt.get(tn) ?? null);
    return xaBeWasmAddReachEdges(tail(brs), srcBn, mapPut(inCnt, tn, ((c === null) ? 1n : al_wrap((c + 1n)))), mapPut(rpreds, tn, cons(srcBn, (rpreds.get(tn) ?? null))), ((as === null) ? rincs : mapPut(rincs, tn, cons(cons(srcBn, as), (rincs.get(tn) ?? null)))));
  }
}

/** Build `(list in-cnt rpreds rincs)` restricted to edges leaving reachable blocks in `reach`. */
// local
function xaBeWasmBuildReachCfg(blks: unknown, bi: unknown, nb: unknown, reach: unknown, rawEdges: unknown, inCnt: unknown, rpreds: unknown, rincs: unknown): unknown {
  if ((bi >= nb)) {
    return [inCnt, rpreds, rincs];
  } else {
    const bn = xaAirBlkName(xaAirVBlkAt(blks, bi));
    if (((reach.get(bn) ?? null) === null)) {
      return xaBeWasmBuildReachCfg(blks, al_wrap((bi + 1n)), nb, reach, rawEdges, inCnt, rpreds, rincs);
    } else {
      const st = xaBeWasmAddReachEdges((rawEdges.get(bn) ?? null), bn, inCnt, rpreds, rincs);
      return xaBeWasmBuildReachCfg(blks, al_wrap((bi + 1n)), nb, reach, rawEdges, nth(0n, st), nth(1n, st), nth(2n, st));
    }
  }
}

/** Scan block instructions for `(l.eq (l.and (l.val.bits v) 7) 2)` tag-2 guard on `cond-nm`; return `v` or nil. */
// local
function xaBeWasmBlkTag2Var(insts: unknown, i: unknown, n: unknown, condNm: unknown, bm: unknown, am: unknown, em: unknown): unknown {
  if ((i >= n)) {
    return (em.get(condNm) ?? null);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const bm1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.val.bits") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")))
        ? mapPut(bm, dn, xaAirVOpArg1(head(args)))
        : bm
    );
    const am1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.and") &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, args)), 7n) &&
        al_truthy((bm1.get(xaAirVOpArg1(head(args))) ?? null)))
        ? mapPut(am, dn, (bm1.get(xaAirVOpArg1(head(args))) ?? null))
        : am
    );
    const em1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.eq") &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, args)), 2n) &&
        al_truthy((am1.get(xaAirVOpArg1(head(args))) ?? null)))
        ? mapPut(em, dn, (am1.get(xaAirVOpArg1(head(args))) ?? null))
        : em
    );
    return xaBeWasmBlkTag2Var(insts, al_wrap((i + 1n)), n, condNm, bm1, am1, em1);
  }
}

/**
 * Attach tag-2 guard var `gv` strictly to single-predecessor true-branch targets (`in-cnt[tn] == 1`, `tn != entry`,
 * `tn != g`, `tn != fn-blk`), never to the guard block `g` itself or any block before it.
 */
// local
function xaBeWasmSeedGuards(blks: unknown, bi: unknown, nb: unknown, entry: unknown, reach: unknown, inCnt: unknown, sg: unknown): unknown {
  if ((bi >= nb)) {
    return sg;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    if (((reach.get(bn) ?? null) === null)) {
      return xaBeWasmSeedGuards(blks, al_wrap((bi + 1n)), nb, entry, reach, inCnt, sg);
    } else {
      const tm = xaAirBlkTerm(b);
      const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      const targs = ((tm === null) ? null : xaAirTermArgs(tm));
      const sg1 = (
        (al_equal(top, "br") &&
          (xaListLen(targs) >= 3n) &&
          al_eq(xaAirVOpTag(head(targs)), sym("var")) &&
          al_eq(head(nth(1n, targs)), sym("blk-ref")) &&
          al_eq(head(nth(2n, targs)), sym("blk-ref")))
          ? (() => {
            const tn = nth(1n, nth(1n, targs));
            const fn = nth(1n, nth(2n, targs));
            const ic = (() => {
              const v = (inCnt.get(tn) ?? null);
              if ((v === null)) {
                return 0n;
              } else {
                return v;
              }
            })();
            if (((!(al_equal(tn, entry))) && (!(al_equal(tn, bn))) && (!(al_equal(tn, fn))) && (ic === 1n))) {
              const gv = xaBeWasmBlkTag2Var(xaAirBlkInsts(b), 0n, xaAirVNinsts(xaAirBlkInsts(b)), xaAirVOpArg1(head(targs)), new Map(), new Map(), new Map());
              if ((gv === null)) {
                return sg;
              } else {
                return mapPut(sg, tn, gv);
              }
            } else {
              return sg;
            }
          })()
          : sg
      );
      return xaBeWasmSeedGuards(blks, al_wrap((bi + 1n)), nb, entry, reach, inCnt, sg1);
    }
  }
}

/** Intersect key sets of map `m1` (keys `ks`) and map `m2` into `acc`. */
export function xaBeWasmMapInter(ks: unknown, m2: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaBeWasmMapInter(tail(ks), m2, (((m2.get(k) ?? null) === null) ? acc : mapPut(acc, k, true)));
  }
}

/** Intersect predecessor guard maps across `preds` in `eff` (missing entry = `'top`). */
// local
function xaBeWasmPredInter(preds: unknown, eff: unknown, acc: unknown): unknown {
  if ((preds === null)) {
    return acc;
  } else {
    const pv = (eff.get(head(preds)) ?? null);
    if ((pv === null)) {
      return xaBeWasmPredInter(tail(preds), eff, acc);
    } else if (al_eq(acc, sym("top"))) {
      return xaBeWasmPredInter(tail(preds), eff, pv);
    } else {
      return xaBeWasmPredInter(tail(preds), eff, xaBeWasmMapInter(mapKeys(acc), pv, new Map()));
    }
  }
}

/** One forward must-analysis pass computing per-block guard-proven string vars `eff` (intersection of preds union seed). */
// local
function xaBeWasmEffPass(blks: unknown, bi: unknown, nb: unknown, entry: unknown, reach: unknown, rpreds: unknown, sg: unknown, eff: unknown, changed: unknown): unknown {
  if ((bi >= nb)) {
    return cons(eff, changed);
  } else {
    const bn = xaAirBlkName(xaAirVBlkAt(blks, bi));
    if ((al_equal(bn, entry) || ((reach.get(bn) ?? null) === null))) {
      return xaBeWasmEffPass(blks, al_wrap((bi + 1n)), nb, entry, reach, rpreds, sg, eff, changed);
    } else {
      const inter = xaBeWasmPredInter((rpreds.get(bn) ?? null), eff, sym("top"));
      if (al_eq(inter, sym("top"))) {
        return xaBeWasmEffPass(blks, al_wrap((bi + 1n)), nb, entry, reach, rpreds, sg, eff, changed);
      } else {
        const gv = (sg.get(bn) ?? null);
        const nxt = ((gv === null) ? inter : mapPut(inter, gv, true));
        const old = (eff.get(bn) ?? null);
        const diff = (al_bool((old === null)) || al_bool((!(al_truthy(xaBeWasmMapEqP(old, nxt))))));
        return xaBeWasmEffPass(blks, al_wrap((bi + 1n)), nb, entry, reach, rpreds, sg, (al_truthy(diff) ? mapPut(eff, bn, nxt) : eff), (al_truthy(changed) ? changed : diff));
      }
    }
  }
}

/** Iterate forward must-analysis to fixed point, returning `eff` mapping each reachable block to its guarded string vars. */
// local
function xaBeWasmEffLoop(blks: unknown, nb: unknown, entry: unknown, reach: unknown, rpreds: unknown, sg: unknown, eff: unknown): unknown {
  const pr = xaBeWasmEffPass(blks, 0n, nb, entry, reach, rpreds, sg, eff, null);
  if (al_truthy(tail(pr))) {
    return xaBeWasmEffLoop(blks, nb, entry, reach, rpreds, sg, head(pr));
  } else {
    return head(pr);
  }
}

/** Compute flow-sensitive per-block guarded string-var maps `eff` (empty map when no tag-2 guards exist). */
// local
function xaBeWasmComputeEff(blks: unknown, nb: unknown, entry: unknown, reach: unknown, rpreds: unknown, sg: unknown): unknown {
  if ((al_len(sg) === 0n)) {
    return new Map();
  } else {
    return xaBeWasmEffLoop(blks, nb, entry, reach, rpreds, sg, mapPut(new Map(), entry, new Map()));
  }
}

/** Look up guard-proven string map for block `bn` (nil when absent or unreachable). */
// local
function xaBeWasmBlkGm(bn: unknown, eff: unknown): unknown {
  const v = (eff.get(bn) ?? null);
  if (mapp(v)) {
    return v;
  } else {
    return null;
  }
}

/** True when SSA var `v` is proven a string either unconditionally (`sm`) or on entry to the current block (`gm`). */
// local
function xaBeWasmIsStrVarP(v: unknown, sm: unknown, gm: unknown): unknown {
  return (
    al_bool((!((sm.get(v) ?? null) === null))) ||
    (al_bool((!(gm === null))) && al_bool((!((gm.get(v) ?? null) === null))))
  );
}

/** True when every reachable incoming `(pred . args)` edge in `iedges` passes a string-proven var at index `k`. */
// local
function xaBeWasmAllIncStrP(iedges: unknown, k: unknown, sm: unknown, eff: unknown): unknown {
  if ((iedges === null)) {
    return true;
  } else if (al_truthy((() => {
    const ie = head(iedges);
    const op = nth(k, tail(ie));
    return (
      pairp(op)
        ? (
          al_eq(xaAirVOpTag(op), sym("var"))
            ? xaBeWasmIsStrVarP(xaAirVOpArg1(op), sm, xaBeWasmBlkGm(head(ie), eff))
            : null
        )
        : null
    );
  })())) {
    return xaBeWasmAllIncStrP(tail(iedges), k, sm, eff);
  } else {
    return null;
  }
}

/** Check block parameters `ps` from index `k` against reachable incoming `iedges` and add all-string params to `sm`. */
// local
function xaBeWasmBparamLoop(ps: unknown, k: unknown, iedges: unknown, sm: unknown, eff: unknown): unknown {
  if ((ps === null)) {
    return sm;
  } else {
    const pn = xaAirVParamName(head(ps));
    return xaBeWasmBparamLoop(tail(ps), al_wrap((k + 1n)), iedges, (
      (((sm.get(pn) ?? null) === null) && al_truthy(xaBeWasmAllIncStrP(iedges, k, sm, eff)))
        ? mapPut(sm, pn, true)
        : sm
    ), eff);
  }
}

/** One pass marking block parameters of reachable non-entry, non-handler blocks whose every incoming edge carries a proven string. */
// local
function xaBeWasmBparamPass(blks: unknown, bi: unknown, nb: unknown, reach: unknown, inCnt: unknown, rincs: unknown, eff: unknown, sm: unknown): unknown {
  if ((bi >= nb)) {
    return sm;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    const ps = xaAirBlkParams(b);
    const ic = (inCnt.get(bn) ?? null);
    const iedges = (
      ((bi === 0n) ||
        (ps === null) ||
        ((reach.get(bn) ?? null) === null) ||
        (ic === null) ||
        al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "handler")))
        ? null
        : (() => {
          const es = (rincs.get(bn) ?? null);
          if (((!(es === null)) && (xaListLen(es) === ic))) {
            return es;
          } else {
            return null;
          }
        })()
    );
    return xaBeWasmBparamPass(blks, al_wrap((bi + 1n)), nb, reach, inCnt, rincs, eff, ((iedges === null) ? sm : xaBeWasmBparamLoop(ps, 0n, iedges, sm, eff)));
  }
}

/** Propagate string-proven block parameters across reachable blocks to fixed point. */
// local
function xaBeWasmBparamStrs(blks: unknown, nb: unknown, reach: unknown, inCnt: unknown, rincs: unknown, eff: unknown, sm: unknown): unknown {
  const sm1 = xaBeWasmBparamPass(blks, 0n, nb, reach, inCnt, rincs, eff, sm);
  if ((al_len(sm1) > al_len(sm))) {
    return xaBeWasmBparamStrs(blks, nb, reach, inCnt, rincs, eff, sm1);
  } else {
    return sm1;
  }
}

/** True when every operand in `ops` is a var proven string in `(sm, gm)`. */
// local
function xaBeWasmAllStrOpsP(ops: unknown, sm: unknown, gm: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) &&
    al_truthy(xaBeWasmIsStrVarP(xaAirVOpArg1(head(ops)), sm, gm)))) {
    return xaBeWasmAllStrOpsP(tail(ops), sm, gm);
  } else {
    return null;
  }
}

/** Emit prefix `rt_wasm_print_str_sp` calls for `ops[0..len-2]` onto reversed `acc`, returning `(cons last-op acc)`. */
// local
function xaBeWasmEmitPrintSpPfx(fd: unknown, ops: unknown, src: unknown, attrs: unknown, acc: unknown): unknown {
  if ((tail(ops) === null)) {
    return cons(head(ops), acc);
  } else {
    return xaBeWasmEmitPrintSpPfx(fd, tail(ops), src, attrs, cons(
      xaAirMkInst(
        null,
        "call.rt",
        [[sym("imm-sym"), "rt_wasm_print_str_sp"], [sym("imm-i"), fd], head(ops)],
        null,
        src,
        attrs
      ),
      acc
    ));
  }
}

/**
 * Detect a tag-0 fixnum guard `((l.and (l.val.bits x) 7) == 0)` or `(!= 0)` in block `insts` for `cond-nm`.
 * Returns `(cons var eq-p)` (`eq-p` true when `cond-nm` true implies fixnum, false when `cond-nm` false implies fixnum).
 */
// local
function xaBeWasmBlkTag0Var(insts: unknown, i: unknown, n: unknown, condNm: unknown, bm: unknown, am: unknown, em: unknown): unknown {
  if ((i >= n)) {
    return (em.get(condNm) ?? null);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const bm1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.val.bits") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")))
        ? mapPut(bm, dn, xaAirVOpArg1(head(args)))
        : bm
    );
    const am1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.and") &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, args)), 7n) &&
        al_truthy((bm1.get(xaAirVOpArg1(head(args))) ?? null)))
        ? mapPut(am, dn, (bm1.get(xaAirVOpArg1(head(args))) ?? null))
        : am
    );
    const em1 = (
      (al_truthy(dn) &&
        (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, args)), 0n) &&
        al_truthy((am1.get(xaAirVOpArg1(head(args))) ?? null)))
        ? mapPut(em, dn, cons((am1.get(xaAirVOpArg1(head(args))) ?? null), al_equal(op, "l.eq")))
        : em
    );
    return xaBeWasmBlkTag0Var(insts, al_wrap((i + 1n)), n, condNm, bm1, am1, em1);
  }
}

/** Attach tag-0 fixnum guard vars strictly to single-predecessor guarded targets (`in-cnt[t] == 1`). */
// local
function xaBeWasmSeedFixGuards(blks: unknown, bi: unknown, nb: unknown, entry: unknown, reach: unknown, inCnt: unknown, fg: unknown): unknown {
  if ((bi >= nb)) {
    return fg;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    if (((reach.get(bn) ?? null) === null)) {
      return xaBeWasmSeedFixGuards(blks, al_wrap((bi + 1n)), nb, entry, reach, inCnt, fg);
    } else {
      const tm = xaAirBlkTerm(b);
      const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      const targs = ((tm === null) ? null : xaAirTermArgs(tm));
      const fg1 = (
        (al_equal(top, "br") &&
          (xaListLen(targs) >= 3n) &&
          al_eq(xaAirVOpTag(head(targs)), sym("var")) &&
          al_eq(head(nth(1n, targs)), sym("blk-ref")) &&
          al_eq(head(nth(2n, targs)), sym("blk-ref")))
          ? (() => {
            const gv = xaBeWasmBlkTag0Var(xaAirBlkInsts(b), 0n, xaAirVNinsts(xaAirBlkInsts(b)), xaAirVOpArg1(head(targs)), new Map(), new Map(), new Map());
            if ((gv === null)) {
              return fg;
            } else {
              const tgt = nth(1n, (al_truthy(tail(gv)) ? nth(1n, targs) : nth(2n, targs)));
              const oth = nth(1n, (al_truthy(tail(gv)) ? nth(2n, targs) : nth(1n, targs)));
              const ic = (() => {
                const v = (inCnt.get(tgt) ?? null);
                if ((v === null)) {
                  return 0n;
                } else {
                  return v;
                }
              })();
              if (((!(al_equal(tgt, entry))) && (!(al_equal(tgt, bn))) && (!(al_equal(tgt, oth))) && (ic === 1n))) {
                return mapPut(fg, tgt, head(gv));
              } else {
                return fg;
              }
            }
          })()
          : fg
      );
      return xaBeWasmSeedFixGuards(blks, al_wrap((bi + 1n)), nb, entry, reach, inCnt, fg1);
    }
  }
}

/** Rewrite string-proven `rt_b_print`/`rt_b_print_err` and string/fixnum `rt_b_str` calls in block instructions `i..n-1`. */
// local
function xaBeWasmSpecInsts(insts: unknown, i: unknown, n: unknown, sm: unknown, gm: unknown, fm: unknown, fgm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const nm = (al_equal(op, "call.rt") ? xaAirVCalleeName(args) : null);
    const cargs = ((nm === null) ? null : tail(args));
    const src = xaAirInstSrc(ins);
    const at = xaAirInstAttrs(ins);
    if ((al_equal(nm, "rt_b_str") &&
      (xaListLen(cargs) === 1n) &&
      al_truthy(xaBeWasmAllStrOpsP(cargs, sm, gm)))) {
      return xaBeWasmSpecInsts(insts, al_wrap((i + 1n)), n, sm, gm, fm, fgm, cons(xaAirMkInst(xaAirInstDsts(ins), "h.refine", cargs, xaAirInstFacts(ins), src, at), acc));
    } else if ((al_equal(nm, "rt_b_str") &&
      (xaListLen(cargs) === 1n) &&
      al_eq(xaAirVOpTag(head(cargs)), sym("var")) &&
      (al_truthy((fm.get(xaAirVOpArg1(head(cargs))) ?? null)) ||
        ((!(fgm === null)) && al_truthy((fgm.get(xaAirVOpArg1(head(cargs))) ?? null)))))) {
      return xaBeWasmSpecInsts(insts, al_wrap((i + 1n)), n, sm, gm, fm, fgm, cons(
        xaAirMkInst(
          xaAirInstDsts(ins),
          "call.rt",
          cons([sym("imm-sym"), "rt_b_number_to_string"], cargs),
          xaAirInstFacts(ins),
          src,
          at
        ),
        acc
      ));
    } else if (((al_equal(nm, "rt_b_print") || al_equal(nm, "rt_b_print_err")) &&
      al_truthy(xaBeWasmAllStrOpsP(cargs, sm, gm)))) {
      const fd = (al_equal(nm, "rt_b_print") ? 1n : 2n);
      if ((cargs === null)) {
        return xaBeWasmSpecInsts(insts, al_wrap((i + 1n)), n, sm, gm, fm, fgm, cons(
          xaAirMkInst(
            xaAirInstDsts(ins),
            "call.rt",
            [[sym("imm-sym"), "rt_wasm_print_nl_fd"], [sym("imm-i"), fd]],
            xaAirInstFacts(ins),
            src,
            at
          ),
          acc
        ));
      } else {
        const pr = xaBeWasmEmitPrintSpPfx(fd, cargs, src, at, acc);
        return xaBeWasmSpecInsts(insts, al_wrap((i + 1n)), n, sm, gm, fm, fgm, cons(
          xaAirMkInst(
            xaAirInstDsts(ins),
            "call.rt",
            [[sym("imm-sym"), "rt_wasm_print_str_fd"], [sym("imm-i"), fd], head(pr)],
            xaAirInstFacts(ins),
            src,
            at
          ),
          tail(pr)
        ));
      }
    } else {
      return xaBeWasmSpecInsts(insts, al_wrap((i + 1n)), n, sm, gm, fm, fgm, cons(ins, acc));
    }
  }
}

/** Rewrite all blocks of one function for flow-sensitive string-print and string/fixnum-`str` specialization. */
// local
function xaBeWasmSpecBlks(blks: unknown, bi: unknown, nb: unknown, reach: unknown, eff: unknown, feff: unknown, sm: unknown, fm: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    const gm = (((reach.get(bn) ?? null) === null) ? null : xaBeWasmBlkGm(bn, eff));
    const fgm = (((reach.get(bn) ?? null) === null) ? null : xaBeWasmBlkGm(bn, feff));
    const insts = xaAirBlkInsts(b);
    const irev = xaBeWasmSpecInsts(insts, 0n, xaAirVNinsts(insts), sm, gm, fm, fgm, null);
    const tm = xaAirBlkTerm(b);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const tnm = (al_equal(top, "tailcall.rt") ? xaAirVCalleeName(targs) : null);
    const tcargs = ((tnm === null) ? null : tail(targs));
    const tat = ((tm === null) ? null : xaAirTermAttrs(tm));
    const tsrc = ((tm === null) ? null : xaAirTermSrc(tm));
    const pair = ((al_equal(top, "trap") &&
      (xaListLen(targs) === 2n) &&
      al_equal(al_str(xaAirVOpArg1(head(targs))), "user") &&
      al_truthy(xaBeWasmAllStrOpsP(tail(targs), sm, gm))) ? cons(irev, xaAirMkTerm("trap", [[sym("imm-sym"), "user_str"], nth(1n, targs)], tsrc, tat)) : ((al_equal(tnm, "rt_b_str") &&
      (xaListLen(tcargs) === 1n) &&
      al_eq(xaAirVOpTag(head(tcargs)), sym("var")) &&
      (al_truthy((fm.get(xaAirVOpArg1(head(tcargs))) ?? null)) ||
        ((!(fgm === null)) && al_truthy((fgm.get(xaAirVOpArg1(head(tcargs))) ?? null))))) ? cons(
      irev,
      xaAirMkTerm("tailcall.rt", cons([sym("imm-sym"), "rt_b_number_to_string"], tcargs), tsrc, tat)
    ) : (((al_equal(tnm, "rt_b_print") || al_equal(tnm, "rt_b_print_err")) &&
      al_truthy(xaBeWasmAllStrOpsP(tcargs, sm, gm))) ? (() => {
      const fd = (al_equal(tnm, "rt_b_print") ? 1n : 2n);
      if ((tcargs === null)) {
        return cons(
          irev,
          xaAirMkTerm("tailcall.rt", [[sym("imm-sym"), "rt_wasm_print_nl_fd"], [sym("imm-i"), fd]], tsrc, tat)
        );
      } else {
        const pr = xaBeWasmEmitPrintSpPfx(fd, tcargs, tsrc, null, irev);
        return cons(
          tail(pr),
          xaAirMkTerm(
            "tailcall.rt",
            [[sym("imm-sym"), "rt_wasm_print_str_fd"], [sym("imm-i"), fd], head(pr)],
            tsrc,
            tat
          )
        );
      }
    })() : cons(irev, tm))));
    return xaBeWasmSpecBlks(blks, al_wrap((bi + 1n)), nb, reach, eff, feff, sm, fm, cons(
      xaAirMkBlk(
        xaAirBlkId(b),
        bn,
        xaAirBlkParams(b),
        xaAirListToVec(reverse(head(pair))),
        tail(pair),
        xaAirBlkAttrs(b)
      ),
      acc
    ));
  }
}

/** Seed `sm` and `fm` from proven closed-world parameter facts (`(kind string)` and `"fix"`) on `ps`. */
// local
function xaBeWasmSfSeedParams(ps: unknown, sm: unknown, fm: unknown): unknown {
  if ((ps === null)) {
    return cons(sm, fm);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const fs = xaAirVParamFacts(p);
    const kf = xaAirVGetFact(fs, "kind");
    const isS = (pairp(kf) && al_equal(al_str(tail(kf)), "string"));
    const isF = xaAirVHasFactP(fs, "fix");
    return xaBeWasmSfSeedParams(tail(ps), (al_truthy(isS) ? mapPut(sm, pn, true) : sm), (al_truthy(isF) ? mapPut(fm, pn, true) : fm));
  }
}

/** Apply flow-sensitive string-print and string/fixnum-`str` specialization across function list `fns`. */
// local
function xaBeWasmSpecPrintFns(fns: unknown, dm: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nb = xaAirVNblks(blks);
    return xaBeWasmSpecPrintFns(tail(fns), dm, cons(
      (
        ((nb <= 0n) || (!(al_truthy(xaBeWasmFnHasPsP(blks, 0n, nb)))))
          ? fn
          : (() => {
            const entry = xaAirBlkName(xaAirVBlkAt(blks, 0n));
            const p0 = xaBeWasmSfSeedParams(xaAirFnParams(fn), new Map(), new Map());
            const p1 = xaBeWasmSfSeedParams(xaAirBlkParams(xaAirVBlkAt(blks, 0n)), head(p0), tail(p0));
            const st = xaBeWasmSfBlks(blks, 0n, nb, dm, head(p1), tail(p1), new Map(), new Map());
            const reach = xaBeWasmCfgReach([entry], new Map(), nth(3n, st));
            const rcfg = xaBeWasmBuildReachCfg(blks, 0n, nb, reach, nth(3n, st), new Map(), new Map(), new Map());
            const sg = xaBeWasmSeedGuards(blks, 0n, nb, entry, reach, nth(0n, rcfg), new Map());
            const eff = xaBeWasmComputeEff(blks, nb, entry, reach, nth(1n, rcfg), sg);
            const fg = xaBeWasmSeedFixGuards(blks, 0n, nb, entry, reach, nth(0n, rcfg), new Map());
            const feff = xaBeWasmComputeEff(blks, nb, entry, reach, nth(1n, rcfg), fg);
            const sm = xaBeWasmBparamStrs(blks, nb, reach, nth(0n, rcfg), nth(2n, rcfg), eff, nth(0n, st));
            return xaAirMkFn(
              xaAirFnName(fn),
              xaAirFnParams(fn),
              xaAirFnRets(fn),
              xaAirFnEffects(fn),
              xaAirFnCaps(fn),
              xaBeWasmSpecBlks(blks, 0n, nb, reach, eff, feff, sm, nth(1n, st), null),
              xaAirFnValtbl(fn),
              xaAirFnValord(fn),
              xaAirFnBlkidx(fn),
              xaAirFnAttrs(fn)
            );
          })()
      ),
      acc
    ));
  }
}

/** Specialize statically-proven all-string `rt_b_print`/`rt_b_print_err` and fixnum `rt_b_str` calls in user `lmod`. */
export function xaBeWasmSpecPrintMod(lmod: unknown, dm: unknown): unknown {
  return xaAirMkMod(
    xaAirModName(lmod),
    xaAirModData(lmod),
    xaBeWasmSpecPrintFns(xaAirModFuncs(lmod), dm, null),
    xaAirModAttrs(lmod)
  );
}

/** True when `fn` mentions any `rt_b_f64` direct call or tail call. */
// local
function xaBeWasmFnHasF64P(blks: unknown, bi: unknown, nb: unknown): unknown {
  if ((bi >= nb)) {
    return null;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const tm = xaAirBlkTerm(b);
    const tn = (
      ((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "tailcall.rt"))
        ? xaAirVCalleeName(xaAirTermArgs(tm))
        : null
    );
    if ((al_equal(tn, "rt_b_f64") ||
      al_truthy(xaBeWasmInstsHasF64P(xaAirBlkInsts(b), 0n, xaAirVNinsts(xaAirBlkInsts(b)))))) {
      return true;
    } else {
      return xaBeWasmFnHasF64P(blks, al_wrap((bi + 1n)), nb);
    }
  }
}

/** Helper for `xa-be-wasm-fn-has-f64-p` over block instructions `i..n-1`. */
// local
function xaBeWasmInstsHasF64P(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const cn = (al_equal(al_str(xaAirInstOp(ins)), "call.rt") ? xaAirVCalleeName(xaAirInstArgs(ins)) : null);
    if (al_equal(cn, "rt_b_f64")) {
      return true;
    } else {
      return xaBeWasmInstsHasF64P(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Scan block instructions for a tag-0 fixnum guard (`(l.eq (l.and (l.val.bits v) 7) 0)`), returning `v` or nil. */
// local
function xaBeWasmBlkNumGuard(insts: unknown, i: unknown, n: unknown, condNm: unknown, bm: unknown, am: unknown, em: unknown): unknown {
  if ((i >= n)) {
    return (em.get(condNm) ?? null);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const bm1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.val.bits") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")))
        ? mapPut(bm, dn, xaAirVOpArg1(head(args)))
        : bm
    );
    const am1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.and") &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, args)), 7n) &&
        al_truthy((bm1.get(xaAirVOpArg1(head(args))) ?? null)))
        ? mapPut(am, dn, (bm1.get(xaAirVOpArg1(head(args))) ?? null))
        : am
    );
    const em1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.eq") &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, args)), 0n) &&
        al_truthy((am1.get(xaAirVOpArg1(head(args))) ?? null)))
        ? mapPut(em, dn, (am1.get(xaAirVOpArg1(head(args))) ?? null))
        : em
    );
    return xaBeWasmBlkNumGuard(insts, al_wrap((i + 1n)), n, condNm, bm1, am1, em1);
  }
}

/** True when a runtime callee name is one of the trapping fixnum comparison helpers (`rt_b_fx_eq/lt/gt/le/ge`). */
// local
function xaBeWasmFxCmpRtP(cn: unknown): unknown {
  return (
    al_equal(cn, "rt_b_fx_eq") ||
    (
      al_equal(cn, "rt_b_fx_lt") ||
      (al_equal(cn, "rt_b_fx_gt") || (al_equal(cn, "rt_b_fx_le") || al_equal(cn, "rt_b_fx_ge")))
    )
  );
}

/** Scan block instructions for a `call.rt rt_b_fx_eq/lt/gt/le/ge` whose argument `v` is proven fixnum on normal return. */
// local
function xaBeWasmBlkFxcallVar(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const cn = (al_equal(op, "call.rt") ? xaAirVCalleeName(args) : null);
    if (((!(cn === null)) &&
      al_truthy(xaBeWasmFxCmpRtP(cn)) &&
      (xaListLen(args) >= 2n) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")))) {
      return xaAirVOpArg1(nth(1n, args));
    } else {
      return xaBeWasmBlkFxcallVar(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Seed single-predecessor successor `sn` with fixnum var `fxv` if not entry/self and not already guarded. */
// local
function xaBeWasmSeedSuccFx(fg: unknown, sn: unknown, entry: unknown, bn: unknown, inCnt: unknown, fxv: unknown): unknown {
  if (((fxv === null) ||
    al_equal(sn, entry) ||
    al_equal(sn, bn) ||
    (!((fg.get(sn) ?? null) === null)))) {
    return fg;
  } else {
    const ic = (() => {
      const v = (inCnt.get(sn) ?? null);
      if ((v === null)) {
        return 0n;
      } else {
        return v;
      }
    })();
    if ((ic === 1n)) {
      return mapPut(fg, sn, fxv);
    } else {
      return fg;
    }
  }
}

/**
 * Seed single-predecessor true-branch targets with tag-0 fixnum guards (`fg`), plus single-predecessor
 * successors of blocks calling trapping `rt_b_fx_*` comparisons (never the block entry itself).
 */
// local
function xaBeWasmSeedNumGuards(blks: unknown, bi: unknown, nb: unknown, entry: unknown, reach: unknown, inCnt: unknown, fg: unknown): unknown {
  if ((bi >= nb)) {
    return fg;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    if (((reach.get(bn) ?? null) === null)) {
      return xaBeWasmSeedNumGuards(blks, al_wrap((bi + 1n)), nb, entry, reach, inCnt, fg);
    } else {
      const insts = xaAirBlkInsts(b);
      const ni = xaAirVNinsts(insts);
      const fxv = xaBeWasmBlkFxcallVar(insts, 0n, ni);
      const tm = xaAirBlkTerm(b);
      const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      const targs = ((tm === null) ? null : xaAirTermArgs(tm));
      const fgNext = ((al_equal(top, "br") &&
        (xaListLen(targs) >= 3n) &&
        al_eq(xaAirVOpTag(head(targs)), sym("var")) &&
        al_eq(head(nth(1n, targs)), sym("blk-ref")) &&
        al_eq(head(nth(2n, targs)), sym("blk-ref"))) ? (() => {
        const tn = nth(1n, nth(1n, targs));
        const fn = nth(1n, nth(2n, targs));
        const ic = (() => {
          const v = (inCnt.get(tn) ?? null);
          if ((v === null)) {
            return 0n;
          } else {
            return v;
          }
        })();
        const fg0 = (
          ((!(al_equal(tn, entry))) && (!(al_equal(tn, bn))) && (!(al_equal(tn, fn))) && (ic === 1n))
            ? (() => {
              const g = xaBeWasmBlkNumGuard(insts, 0n, ni, xaAirVOpArg1(head(targs)), new Map(), new Map(), new Map());
              if ((g === null)) {
                return fg;
              } else {
                return mapPut(fg, tn, g);
              }
            })()
            : fg
        );
        const fg1 = xaBeWasmSeedSuccFx(fg0, tn, entry, bn, inCnt, fxv);
        return xaBeWasmSeedSuccFx(fg1, fn, entry, bn, inCnt, fxv);
      })() : ((al_equal(top, "jump") && pairp(targs) && al_eq(head(head(targs)), sym("blk-ref"))) ? xaBeWasmSeedSuccFx(fg, nth(1n, head(targs)), entry, bn, inCnt, fxv) : fg));
      return xaBeWasmSeedNumGuards(blks, al_wrap((bi + 1n)), nb, entry, reach, inCnt, fgNext);
    }
  }
}

/** Collect runtime-proven numeric SSA defs (`fix`/`bigint`/`f64` facts and `l.fix.word`) in block instructions into `nm`. */
// local
function xaBeWasmNmInsts(insts: unknown, i: unknown, n: unknown, nm: unknown): unknown {
  if ((i >= n)) {
    return nm;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    if (((ds === null) || pairp(tail(ds)))) {
      return xaBeWasmNmInsts(insts, al_wrap((i + 1n)), n, nm);
    } else {
      const dn = xaAirVDstName(head(ds));
      const op = al_str(xaAirInstOp(ins));
      const fk = xaAirH2lExtractFactKind(xaAirInstFacts(ins));
      const isN = (
        al_equal(fk, "fix") ||
        (al_equal(fk, "bigint") || (al_equal(fk, "f64") || al_equal(op, "l.fix.word")))
      );
      return xaBeWasmNmInsts(insts, al_wrap((i + 1n)), n, (al_truthy(isN) ? mapPut(nm, dn, true) : nm));
    }
  }
}

/** Collect runtime-proven numeric SSA defs across all reachable blocks into `nm`. */
// local
function xaBeWasmNmBlks(blks: unknown, bi: unknown, nb: unknown, reach: unknown, nm: unknown): unknown {
  if ((bi >= nb)) {
    return nm;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    const nm1 = (
      ((reach.get(bn) ?? null) === null)
        ? nm
        : xaBeWasmNmInsts(xaAirBlkInsts(b), 0n, xaAirVNinsts(xaAirBlkInsts(b)), nm)
    );
    return xaBeWasmNmBlks(blks, al_wrap((bi + 1n)), nb, reach, nm1);
  }
}

/**
 * Rewrite `call.rt rt_b_f64 v` -> `call.rt rt_wasm_f64_from_num v` in instructions `i..n-1` when `v` is proven numeric.
 * Adds trapping `rt_b_fx_*` fixnum facts to `fgm` strictly AFTER visiting the call so earlier `(f64 x)` never sees them.
 * Returns `(cons rev-insts fgm-out)`.
 */
// local
function xaBeWasmSpecF64Insts(insts: unknown, i: unknown, n: unknown, nm: unknown, fgm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(acc, fgm);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const cn = (al_equal(op, "call.rt") ? xaAirVCalleeName(args) : null);
    const cargs = ((cn === null) ? null : tail(args));
    const fgm1 = (
      ((!(cn === null)) &&
        al_truthy(xaBeWasmFxCmpRtP(cn)) &&
        pairp(cargs) &&
        al_eq(xaAirVOpTag(head(cargs)), sym("var")))
        ? mapPut(((fgm === null) ? new Map() : fgm), xaAirVOpArg1(head(cargs)), true)
        : fgm
    );
    if ((al_equal(cn, "rt_b_f64") &&
      (xaListLen(cargs) === 1n) &&
      al_eq(xaAirVOpTag(head(cargs)), sym("var")) &&
      al_truthy(xaBeWasmIsStrVarP(xaAirVOpArg1(head(cargs)), nm, fgm)))) {
      return xaBeWasmSpecF64Insts(insts, al_wrap((i + 1n)), n, nm, fgm1, cons(
        xaAirMkInst(
          xaAirInstDsts(ins),
          "call.rt",
          cons([sym("imm-sym"), "rt_wasm_f64_from_num"], cargs),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        ),
        acc
      ));
    } else {
      return xaBeWasmSpecF64Insts(insts, al_wrap((i + 1n)), n, nm, fgm1, cons(ins, acc));
    }
  }
}

/** Rewrite all blocks of one function for numeric `(f64 x)` specialization. */
// local
function xaBeWasmSpecF64Blks(blks: unknown, bi: unknown, nb: unknown, reach: unknown, fgEff: unknown, nm: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    const fgm = (((reach.get(bn) ?? null) === null) ? null : xaBeWasmBlkGm(bn, fgEff));
    const insts = xaAirBlkInsts(b);
    const pr = xaBeWasmSpecF64Insts(insts, 0n, xaAirVNinsts(insts), nm, fgm, null);
    const irev = head(pr);
    const fgmOut = tail(pr);
    const tm = xaAirBlkTerm(b);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const tnm = (al_equal(top, "tailcall.rt") ? xaAirVCalleeName(targs) : null);
    const tcargs = ((tnm === null) ? null : tail(targs));
    const tm1 = (
      (al_equal(tnm, "rt_b_f64") &&
        (xaListLen(tcargs) === 1n) &&
        al_eq(xaAirVOpTag(head(tcargs)), sym("var")) &&
        al_truthy(xaBeWasmIsStrVarP(xaAirVOpArg1(head(tcargs)), nm, fgmOut)))
        ? xaAirMkTerm(
          "tailcall.rt",
          cons([sym("imm-sym"), "rt_wasm_f64_from_num"], tcargs),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
        : tm
    );
    return xaBeWasmSpecF64Blks(blks, al_wrap((bi + 1n)), nb, reach, fgEff, nm, cons(
      xaAirMkBlk(
        xaAirBlkId(b),
        bn,
        xaAirBlkParams(b),
        xaAirListToVec(reverse(irev)),
        tm1,
        xaAirBlkAttrs(b)
      ),
      acc
    ));
  }
}

/** Apply flow-sensitive runtime-proven numeric `(f64 x)` specialization across function list `fns`. */
// local
function xaBeWasmSpecF64Fns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nb = xaAirVNblks(blks);
    return xaBeWasmSpecF64Fns(tail(fns), cons(
      (
        ((nb <= 0n) || (!(al_truthy(xaBeWasmFnHasF64P(blks, 0n, nb)))))
          ? fn
          : (() => {
            const entry = xaAirBlkName(xaAirVBlkAt(blks, 0n));
            const st = xaBeWasmSfBlks(blks, 0n, nb, null, new Map(), new Map(), new Map(), new Map());
            const reach = xaBeWasmCfgReach([entry], new Map(), nth(3n, st));
            const rcfg = xaBeWasmBuildReachCfg(blks, 0n, nb, reach, nth(3n, st), new Map(), new Map(), new Map());
            const fg = xaBeWasmSeedNumGuards(blks, 0n, nb, entry, reach, nth(0n, rcfg), new Map());
            const fgEff = xaBeWasmComputeEff(blks, nb, entry, reach, nth(1n, rcfg), fg);
            const nm0 = xaBeWasmNmBlks(blks, 0n, nb, reach, nth(1n, st));
            const nm = xaBeWasmBparamStrs(blks, nb, reach, nth(0n, rcfg), nth(2n, rcfg), fgEff, nm0);
            return xaAirMkFn(
              xaAirFnName(fn),
              xaAirFnParams(fn),
              xaAirFnRets(fn),
              xaAirFnEffects(fn),
              xaAirFnCaps(fn),
              xaBeWasmSpecF64Blks(blks, 0n, nb, reach, fgEff, nm, null),
              xaAirFnValtbl(fn),
              xaAirFnValord(fn),
              xaAirFnBlkidx(fn),
              xaAirFnAttrs(fn)
            );
          })()
      ),
      acc
    ));
  }
}

/** Apply flow-sensitive numeric `(f64 x)` specialization (and `--wasm-compact` diamond/guard/alloc outlining) across `lmod`. */
export function xaBeWasmSpecF64Mod(lmod: unknown, cmod: unknown, td: unknown): unknown {
  const m1 = xaAirMkMod(
    xaAirModName(lmod),
    xaAirModData(lmod),
    xaBeWasmSpecF64Fns(xaAirModFuncs(lmod), null),
    xaAirModAttrs(lmod)
  );
  const wo = ((td === null) ? null : nth(8n, td));
  const dbgP = (al_bool((!(wo === null))) && al_bool((!((wo.get("dbg") ?? null) === null))));
  if (((!(wo === null)) && (!((wo.get("compact") ?? null) === null)))) {
    const m2 = xaAirMkMod(
      xaAirModName(m1),
      xaAirModData(m1),
      xaBeWasmDietDiamondsFns(xaAirModFuncs(m1), null),
      xaAirModAttrs(m1)
    );
    return xaBeWasmDietGuardsMod(m2, xaAirBuildDataMapLoop(xaAirModData(m2), new Map()), dbgP);
  } else {
    return m1;
  }
}

