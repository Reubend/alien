// [Alien pure view (ts) | 41 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/**
 * Returns static data forms for uring/mmap error strings.
 * The 8208-byte (16B-aligned for .bss) spinlock-protected slot table (rt_mmap_tab) is emitted in xa_comp_mod/xa_be_a64_prog_a.
 */
export function xaAirRtW1uData(): unknown {
  return [
    [sym("data"), "rt_d_w1u_bad_vec", "string", "uring: expected vec"],
    [sym("data"), "rt_d_w1u_bad_strv", "string", "uring: expected vec of strings"],
    [sym("data"), "rt_d_w1u_max_batch", "string", "uring: batch exceeds 1024 entries"]
  ];
}

/** Acquire the mmap slot-table spinlock (matches rt_w1s_ux_lock pattern). */
export function xaAirRtW1uLockRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_lock",
    null,
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mmap_tab"]]]],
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
      ]
    ]
  ];
}

/** Release the mmap slot-table spinlock. */
export function xaAirRtW1uUnlockRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_unlock",
    null,
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mmap_tab"]], 0n, 0n]
  ];
}

/** Slot base address: rt_mmap_tab + 8 + slot_idx * 32. */
export function xaAirRtW1uSlotAddrRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_slot_addr",
    [[sym("idx"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("ret"),
      [sym("+"), [sym("+"), [sym("sym-addr"), "rt_mmap_tab"], 8n], [sym("shl"), sym("idx"), 5n]]
    ]
  ];
}

/** fd-mmap-ro: fstat-guarded read-only mmap into opaque handle (gen<<8|slot_idx). */
export function xaAirRtW1uFdMmapRoRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_mmap_ro",
    [[sym("fd_v"), sym("val")], [sym("len_v"), sym("val")], [sym("off_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
        [sym("mlen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3n]],
        [sym("moff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]]
      ],
      [
        sym("if"),
        [sym("u>"), sym("fd"), 2147483647n],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<="), sym("mlen"), 0n],
          [sym("<"), sym("moff"), 0n],
          [sym("!="), [sym("and"), sym("moff"), 4095n], 0n]
        ],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
      ],
      [
        sym("let"),
        [[sym("st"), sym("ptr"), [sym("alloca"), 48n]]],
        [
          sym("let"),
          [[sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]]],
          [sym("if"), [sym("!="), sym("src"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]],
          [
            sym("let*"),
            [
              [sym("st_mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
              [sym("st_size"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("st_mode"), 61440n], 32768n],
                [sym("<="), sym("st_size"), 0n],
                [sym("u>"), sym("moff"), sym("st_size")],
                [sym("u>"), sym("mlen"), [sym("-"), sym("st_size"), sym("moff")]]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
            ],
            [sym("call-void"), "rt_w1u_lock"],
            [
              sym("let*"),
              [[sym("slot_idx"), sym("i64"), -1n], [sym("si"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("si"), 256n],
                [
                  sym("let"),
                  [[sym("sa"), sym("i64"), [sym("call"), "rt_w1u_slot_addr", sym("si")]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n], 0n],
                    [sym("progn"), [sym("set!"), sym("slot_idx"), sym("si")], [sym("break")]]
                  ]
                ],
                [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
              ],
              [
                sym("if"),
                [sym("<"), sym("slot_idx"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1u_unlock"],
                  [sym("ret"), [sym("fix-word"), [sym("shl"), -24n, 3n]]]
                ]
              ],
              [
                sym("let"),
                [[sym("sa"), sym("i64"), [sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n, 1n],
                [
                  sym("let"),
                  [[sym("gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n]]],
                  [
                    sym("if"),
                    [sym("<"), sym("gen"), 1n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n, 1n]
                  ],
                  [
                    sym("let"),
                    [[sym("gen2"), sym("i64"), [sym("if"), [sym("<"), sym("gen"), 1n], 1n, sym("gen")]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n, 0n],
                    [sym("call-void"), "rt_w1u_unlock"],
                    [
                      sym("let"),
                      [
                        [
                          sym("addr"),
                          sym("i64"),
                          [sym("sys"), sym("mmap"), 0n, sym("mlen"), 1n, 2n, sym("fd"), sym("moff")]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("<"), sym("addr"), 0n],
                        [
                          sym("progn"),
                          [sym("call-void"), "rt_w1u_lock"],
                          [
                            sym("let"),
                            [[sym("sa2"), sym("i64"), [sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa2")], 0n, 0n]
                          ],
                          [sym("call-void"), "rt_w1u_unlock"],
                          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("addr"), 3n]]]
                        ],
                        [
                          sym("progn"),
                          [sym("sys-void"), sym("madvise"), sym("addr"), sym("mlen"), 3n],
                          [sym("call-void"), "rt_w1u_lock"],
                          [
                            sym("let"),
                            [[sym("sa3"), sym("i64"), [sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa3")], 0n, sym("addr")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa3")], 8n, sym("mlen")]
                          ],
                          [sym("call-void"), "rt_w1u_unlock"],
                          [
                            sym("ret"),
                            [sym("fix-word"), [sym("shl"), [sym("or"), [sym("shl"), sym("gen2"), 8n], sym("slot_idx")], 3n]]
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
    ]
  ];
}

/** Decode and validate opaque mmap handle under lock. Returns base addr (0 if unmapped/reserved/stale). */
export function xaAirRtW1uHandleDecodeRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_handle_decode",
    [[sym("handle"), sym("i64")], [sym("out"), sym("ptr")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("slot_idx"), sym("i64"), [sym("and"), sym("handle"), 255n]],
        [sym("handle_gen"), sym("i64"), [sym("shr"), sym("handle"), 8n]]
      ],
      [sym("if"), [sym("u>="), sym("slot_idx"), 256n], [sym("ret"), 0n]],
      [
        sym("let"),
        [[sym("sa"), sym("i64"), [sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]],
        [
          sym("let*"),
          [
            [sym("base"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n]],
            [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 8n]],
            [sym("gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("u<="), sym("base"), 1n], [sym("!="), sym("gen"), sym("handle_gen")]],
            [sym("ret"), 0n]
          ],
          [sym("store"), sym("i64"), sym("out"), 0n, sym("mlen")],
          [sym("ret"), sym("base")]
        ]
      ]
    ]
  ];
}

/** fd-munmap: validate handle, require active_readers == 0, clear slot, bump gen, munmap. */
export function xaAirRtW1uFdMunmapRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_munmap",
    [[sym("handle_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("handle_v")], 7n], 0n],
      [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
    ],
    [
      sym("let"),
      [[sym("handle"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("handle_v")], 3n]]],
      [sym("if"), [sym("<="), sym("handle"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]],
      [sym("call-void"), "rt_w1u_lock"],
      [
        sym("let"),
        [[sym("info"), sym("ptr"), [sym("alloca"), 8n]]],
        [
          sym("let"),
          [[sym("base"), sym("i64"), [sym("call"), "rt_w1u_handle_decode", sym("handle"), sym("info")]]],
          [
            sym("if"),
            [sym("=="), sym("base"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1u_unlock"],
              [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("slot_idx"), sym("i64"), [sym("and"), sym("handle"), 255n]],
              [sym("sa"), sym("i64"), [sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]],
              [sym("readers"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("readers"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1u_unlock"],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -16n, 3n]]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]],
                [sym("old_gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 8n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n, [sym("+"), sym("old_gen"), 1n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n, 0n],
              [sym("call-void"), "rt_w1u_unlock"],
              [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("munmap"), sym("base"), sym("mlen")]]],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** fd-mmap-len: returns mapped byte length of handle or -EINVAL. */
export function xaAirRtW1uFdMmapLenRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_mmap_len",
    [[sym("handle_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("handle_v")], 7n], 0n],
      [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
    ],
    [
      sym("let"),
      [[sym("handle"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("handle_v")], 3n]]],
      [sym("if"), [sym("<="), sym("handle"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]],
      [sym("call-void"), "rt_w1u_lock"],
      [
        sym("let"),
        [[sym("info"), sym("ptr"), [sym("alloca"), 8n]]],
        [
          sym("let"),
          [[sym("base"), sym("i64"), [sym("call"), "rt_w1u_handle_decode", sym("handle"), sym("info")]]],
          [
            sym("if"),
            [sym("=="), sym("base"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1u_unlock"],
              [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
            ]
          ],
          [
            sym("let"),
            [[sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]]],
            [sym("call-void"), "rt_w1u_unlock"],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("mlen"), 3n]]]
          ]
        ]
      ]
    ]
  ];
}

/** Internal: peek handle validity and bounds without holding active_readers (prevents leak across GC alloc). */
export function xaAirRtW1uCheckRangeRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_check_range",
    [[sym("handle"), sym("i64")], [sym("off"), sym("i64")], [sym("nbytes"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("call-void"), "rt_w1u_lock"],
    [
      sym("let"),
      [[sym("info"), sym("ptr"), [sym("alloca"), 8n]]],
      [
        sym("let"),
        [[sym("base"), sym("i64"), [sym("call"), "rt_w1u_handle_decode", sym("handle"), sym("info")]]],
        [
          sym("if"),
          [sym("=="), sym("base"), 0n],
          [sym("progn"), [sym("call-void"), "rt_w1u_unlock"], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [[sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]]],
          [sym("call-void"), "rt_w1u_unlock"],
          [
            sym("ret"),
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>"), sym("off"), sym("mlen")],
                [sym("u>"), sym("nbytes"), [sym("-"), sym("mlen"), sym("off")]]
              ],
              0n,
              1n
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Internal: acquire reader refcount under lock, returning base (0 on failure). Writes mlen to out[0]. */
export function xaAirRtW1uAcquireReaderRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_acquire_reader",
    [[sym("handle"), sym("i64")], [sym("out"), sym("ptr")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("call-void"), "rt_w1u_lock"],
    [
      sym("let"),
      [[sym("base"), sym("i64"), [sym("call"), "rt_w1u_handle_decode", sym("handle"), sym("out")]]],
      [
        sym("if"),
        [sym("=="), sym("base"), 0n],
        [sym("progn"), [sym("call-void"), "rt_w1u_unlock"], [sym("ret"), 0n]]
      ],
      [
        sym("let*"),
        [
          [sym("slot_idx"), sym("i64"), [sym("and"), sym("handle"), 255n]],
          [sym("sa"), sym("i64"), [sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]],
          [sym("readers"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n, [sym("+"), sym("readers"), 1n]],
        [sym("call-void"), "rt_w1u_unlock"],
        [sym("ret"), sym("base")]
      ]
    ]
  ];
}

/** Internal: release reader refcount under lock. */
export function xaAirRtW1uReleaseReaderRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_release_reader",
    [[sym("handle"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("slot_idx"), sym("i64"), [sym("and"), sym("handle"), 255n]],
        [sym("sa"), sym("i64"), [sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]
      ],
      [sym("call-void"), "rt_w1u_lock"],
      [
        sym("let"),
        [[sym("readers"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n, [sym("-"), sym("readers"), 1n]]
      ],
      [sym("call-void"), "rt_w1u_unlock"]
    ]
  ];
}

/** fd-mmap-read-u8: bounds-checked copy from mapped region into fresh u8-vec (allocates before acquiring reader). */
export function xaAirRtW1uFdMmapReadU8Routine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_mmap_read_u8",
    [[sym("handle_v"), sym("val")], [sym("off_v"), sym("val")], [sym("rlen_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("handle_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("rlen_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("handle"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("handle_v")], 3n]],
        [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
        [sym("rlen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rlen_v")], 3n]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<="), sym("handle"), 0n],
          [sym("<"), sym("off"), 0n],
          [sym("<"), sym("rlen"), 0n],
          [sym("u>"), sym("rlen"), 67108864n]
        ],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1u_check_range", sym("handle"), sym("off"), sym("rlen")], 0n],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [
          [
            sym("u8v"),
            sym("val"),
            [
              sym("call"),
              "rt_b_u8_vec_make",
              [sym("fix-word"), [sym("shl"), sym("rlen"), 3n]],
              [sym("fix-word"), 0n]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("rlen"), 0n], [sym("ret"), sym("u8v")]],
        [
          sym("let"),
          [[sym("info"), sym("ptr"), [sym("alloca"), 8n]]],
          [
            sym("let"),
            [[sym("base"), sym("i64"), [sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]]],
            [
              sym("if"),
              [sym("=="), sym("base"), 0n],
              [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [[sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u>"), sym("off"), sym("mlen")],
                  [sym("u>"), sym("rlen"), [sym("-"), sym("mlen"), sym("off")]]
                ],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [[sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("u8v")], 5n], 16n]]],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("dst")],
                  [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]],
                  sym("rlen")
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("u8v")], 5n]],
                  8n,
                  sym("rlen")
                ],
                [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                [sym("ret"), sym("u8v")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** fd-mmap-read-i64: bounds-checked 8-byte LE i64 load returning full 64-bit value via rt_i64_to_val. */
export function xaAirRtW1uFdMmapReadI64Routine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_mmap_read_i64",
    [[sym("handle_v"), sym("val")], [sym("boff_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("handle_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("boff_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("handle"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("handle_v")], 3n]],
        [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3n]]
      ],
      [
        sym("if"),
        [sym("or"), [sym("<="), sym("handle"), 0n], [sym("<"), sym("boff"), 0n]],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("info"), sym("ptr"), [sym("alloca"), 8n]]],
        [
          sym("let"),
          [[sym("base"), sym("i64"), [sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]]],
          [
            sym("if"),
            [sym("=="), sym("base"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [[sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>"), sym("boff"), sym("mlen")],
                [sym("u>"), 8n, [sym("-"), sym("mlen"), sym("boff")]]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("v"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("boff")]], 0n]
                ]
              ],
              [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
              [sym("ret"), [sym("call"), "rt_i64_to_val", sym("v")]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** fd-mmap-read-i64-vec: bulk copy count i64s from mapped region into fresh i64-vec. */
export function xaAirRtW1uFdMmapReadI64VecRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_mmap_read_i64_vec",
    [[sym("handle_v"), sym("val")], [sym("boff_v"), sym("val")], [sym("count_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("handle_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("boff_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("count_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("handle"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("handle_v")], 3n]],
        [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3n]],
        [sym("count"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("count_v")], 3n]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<="), sym("handle"), 0n],
          [sym("<"), sym("boff"), 0n],
          [sym("<"), sym("count"), 0n],
          [sym("u>"), sym("count"), 8388608n]
        ],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("nbytes"), sym("i64"), [sym("shl"), sym("count"), 3n]]],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_w1u_check_range", sym("handle"), sym("boff"), sym("nbytes")], 0n],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [
              sym("iv"),
              sym("val"),
              [
                sym("call"),
                "rt_b_i64_vec_make",
                [sym("fix-word"), [sym("shl"), sym("count"), 3n]],
                [sym("fix-word"), 0n]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("nbytes"), 0n], [sym("ret"), sym("iv")]],
          [
            sym("let"),
            [[sym("info"), sym("ptr"), [sym("alloca"), 8n]]],
            [
              sym("let"),
              [[sym("base"), sym("i64"), [sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]]],
              [
                sym("if"),
                [sym("=="), sym("base"), 0n],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
              ],
              [
                sym("let"),
                [[sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u>"), sym("boff"), sym("mlen")],
                    [sym("u>"), sym("nbytes"), [sym("-"), sym("mlen"), sym("boff")]]
                  ],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                    [sym("call-void"), "rt_w1s_io_err"],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("iv")], 5n], 16n]],
                  [sym("i64->ptr"), [sym("+"), sym("base"), sym("boff")]],
                  sym("nbytes")
                ],
                [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                [sym("ret"), sym("iv")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** fd-mmap-read-f64-vec: bulk copy count IEEE-754 f64s from mapped region into fresh f64-vec (subtag 56). */
export function xaAirRtW1uFdMmapReadF64VecRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_mmap_read_f64_vec",
    [[sym("handle_v"), sym("val")], [sym("boff_v"), sym("val")], [sym("count_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("handle_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("boff_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("count_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("handle"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("handle_v")], 3n]],
        [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3n]],
        [sym("count"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("count_v")], 3n]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<="), sym("handle"), 0n],
          [sym("<"), sym("boff"), 0n],
          [sym("<"), sym("count"), 0n],
          [sym("u>"), sym("count"), 8388608n]
        ],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("nbytes"), sym("i64"), [sym("shl"), sym("count"), 3n]]],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_w1u_check_range", sym("handle"), sym("boff"), sym("nbytes")], 0n],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("+"), 16n, sym("nbytes")]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("count")],
          [
            sym("let"),
            [[sym("fv"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]],
            [sym("if"), [sym("=="), sym("nbytes"), 0n], [sym("ret"), sym("fv")]],
            [
              sym("let"),
              [[sym("info"), sym("ptr"), [sym("alloca"), 8n]]],
              [
                sym("let"),
                [[sym("base"), sym("i64"), [sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]]],
                [
                  sym("if"),
                  [sym("=="), sym("base"), 0n],
                  [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                ],
                [
                  sym("let"),
                  [[sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]]],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("u>"), sym("boff"), sym("mlen")],
                      [sym("u>"), sym("nbytes"), [sym("-"), sym("mlen"), sym("boff")]]
                    ],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                      [sym("call-void"), "rt_w1s_io_err"],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("fv")], 5n], 16n]],
                    [sym("i64->ptr"), [sym("+"), sym("base"), sym("boff")]],
                    sym("nbytes")
                  ],
                  [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                  [sym("ret"), sym("fv")]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Shared 4-byte-element bulk mmap reader into fresh i32-vec (subtag 184) or f32-vec (subtag 88). */
export function xaAirRtW1uMmapReadVec4Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_mmap_read_vec4",
    [
      [sym("handle_v"), sym("val")],
      [sym("boff_v"), sym("val")],
      [sym("count_v"), sym("val")],
      [sym("subtag"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("handle_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("boff_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("count_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("handle"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("handle_v")], 3n]],
        [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3n]],
        [sym("count"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("count_v")], 3n]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<="), sym("handle"), 0n],
          [sym("<"), sym("boff"), 0n],
          [sym("<"), sym("count"), 0n],
          [sym("u>"), sym("count"), 16777216n]
        ],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("nbytes"), sym("i64"), [sym("shl"), sym("count"), 2n]]],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_w1u_check_range", sym("handle"), sym("boff"), sym("nbytes")], 0n],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("nbytes")], 7n], -8n]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], sym("subtag")]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("count")],
          [
            sym("if"),
            [sym(">"), sym("nbytes"), 0n],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8n]]],
              0n,
              0n
            ]
          ],
          [
            sym("let"),
            [[sym("vv"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]],
            [sym("if"), [sym("=="), sym("nbytes"), 0n], [sym("ret"), sym("vv")]],
            [
              sym("let"),
              [[sym("info"), sym("ptr"), [sym("alloca"), 8n]]],
              [
                sym("let"),
                [[sym("base"), sym("i64"), [sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]]],
                [
                  sym("if"),
                  [sym("=="), sym("base"), 0n],
                  [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                ],
                [
                  sym("let"),
                  [[sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]]],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("u>"), sym("boff"), sym("mlen")],
                      [sym("u>"), sym("nbytes"), [sym("-"), sym("mlen"), sym("boff")]]
                    ],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                      [sym("call-void"), "rt_w1s_io_err"],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("vv")], 5n], 16n]],
                    [sym("i64->ptr"), [sym("+"), sym("base"), sym("boff")]],
                    sym("nbytes")
                  ],
                  [sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                  [sym("ret"), sym("vv")]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** fd-mmap-read-i32-vec: bulk copy count little-endian i32s from mapped region into fresh i32-vec (subtag 184). */
export function xaAirRtW1uFdMmapReadI32VecRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_mmap_read_i32_vec",
    [[sym("handle_v"), sym("val")], [sym("boff_v"), sym("val")], [sym("count_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("tailcall"), "rt_w1u_mmap_read_vec4", sym("handle_v"), sym("boff_v"), sym("count_v"), 184n]
  ];
}

/** fd-mmap-read-f32-vec: bulk copy count IEEE-754 f32s from mapped region into fresh f32-vec (subtag 88). */
export function xaAirRtW1uFdMmapReadF32VecRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_mmap_read_f32_vec",
    [[sym("handle_v"), sym("val")], [sym("boff_v"), sym("val")], [sym("count_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("tailcall"), "rt_w1u_mmap_read_vec4", sym("handle_v"), sym("boff_v"), sym("count_v"), 88n]
  ];
}

/** uring-probe: test Linux io_uring availability by attempting io_uring_setup and closing. */
export function xaAirRtW1uUringProbeRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_uring_probe",
    null,
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("let"),
      [[sym("params"), sym("ptr"), [sym("alloca"), 120n]]],
      [sym("memset"), sym("params"), [sym("trunc"), sym("i8"), 0n], 120n],
      [
        sym("let"),
        [[sym("fd"), sym("i64"), [sym("sys"), sym("io_uring_setup"), 8n, [sym("ptr->i64"), sym("params")]]]],
        [
          sym("if"),
          [sym(">="), sym("fd"), 0n],
          [
            sym("progn"),
            [sym("sys-void"), sym("close"), sym("fd")],
            [sym("ret"), [sym("fix-word"), [sym("shl"), 1n, 3n]]]
          ],
          [sym("ret"), [sym("fix-word"), 0n]]
        ]
      ]
    ]
  ];
}

/** Internal: perform pwrite64 batch with EINTR/short-write loops and optional fdatasync. */
export function xaAirRtW1uPwriteFallbackRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_pwrite_fallback",
    [
      [sym("fd"), sym("i64")],
      [sym("n"), sym("i64")],
      [sym("bufs_arr"), sym("i64")],
      [sym("offs_arr"), sym("i64")],
      [sym("lens_arr"), sym("i64")],
      [sym("do_sync"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [[sym("total"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("n")],
        [
          sym("let*"),
          [
            [
              sym("buf"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("bufs_arr"), [sym("*"), sym("i"), 8n]]],
                0n
              ]
            ],
            [
              sym("slen"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("lens_arr"), [sym("*"), sym("i"), 8n]]],
                0n
              ]
            ],
            [
              sym("foff"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("offs_arr"), [sym("*"), sym("i"), 8n]]],
                0n
              ]
            ],
            [sym("done"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("done"), sym("slen")],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sys"),
                    sym("pwrite64"),
                    sym("fd"),
                    [sym("+"), sym("buf"), sym("done")],
                    [sym("-"), sym("slen"), sym("done")],
                    [sym("+"), sym("foff"), sym("done")]
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
              [
                sym("if"),
                [sym("<="), sym("rc"), 0n],
                [sym("ret"), [sym("if"), [sym("<"), sym("rc"), 0n], sym("rc"), -5n]]
              ],
              [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
            ]
          ],
          [sym("set!"), sym("total"), [sym("+"), sym("total"), sym("done")]]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ],
      [
        sym("if"),
        [sym("!="), sym("do_sync"), 0n],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), -4n]],
          [
            sym("while"),
            [sym("=="), sym("rc"), -4n],
            [sym("set!"), sym("rc"), [sym("sys"), sym("fdatasync"), sym("fd")]]
          ],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), sym("rc")]]
        ]
      ],
      [sym("ret"), sym("total")]
    ]
  ];
}

/** Internal: perform pread64 batch with EINTR/short-read loops. */
export function xaAirRtW1uPreadFallbackRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_pread_fallback",
    [
      [sym("fd"), sym("i64")],
      [sym("n"), sym("i64")],
      [sym("bufs_arr"), sym("i64")],
      [sym("lens_arr"), sym("i64")],
      [sym("offs_arr"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("i"), sym("i64"), 0n]],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("n")],
        [
          sym("let*"),
          [
            [
              sym("buf"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("bufs_arr"), [sym("*"), sym("i"), 8n]]],
                0n
              ]
            ],
            [
              sym("rlen"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("lens_arr"), [sym("*"), sym("i"), 8n]]],
                0n
              ]
            ],
            [
              sym("foff"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("offs_arr"), [sym("*"), sym("i"), 8n]]],
                0n
              ]
            ],
            [sym("done"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("done"), sym("rlen")],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sys"),
                    sym("pread64"),
                    sym("fd"),
                    [sym("+"), sym("buf"), sym("done")],
                    [sym("-"), sym("rlen"), sym("done")],
                    [sym("+"), sym("foff"), sym("done")]
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), sym("rc")]],
              [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
              [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("lens_arr"), [sym("*"), sym("i"), 8n]]],
            0n,
            sym("done")
          ]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ],
      [sym("ret"), 0n]
    ]
  ];
}

/**
 * Internal: io_uring_setup(entries) plus its SQ ring, CQ ring and SQE array mappings. Returns the ring fd and fills the
 * 12-word info block at info, or a negative errno with nothing left open or mapped. info: [0]sqes [8]sq_entries
 * [16]sq_ring [24]sq tail|mask<<32 [32]sq array|cq head<<32 [40]cq_ring [48]cq tail|mask<<32 [56]cqes|sq head<<32
 * (ring offsets) [64]sq_ring size [72]cq_ring size [80]sqes size [88]single-mmap flag.
 */
export function xaAirRtW1uRingSetupRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_ring_setup",
    [[sym("entries"), sym("i64")], [sym("info"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("params"), sym("ptr"), [sym("alloca"), 120n]]],
      [sym("memset"), sym("params"), [sym("trunc"), sym("i8"), 0n], 120n],
      [
        sym("let"),
        [
          [
            sym("ring_fd"),
            sym("i64"),
            [sym("sys"), sym("io_uring_setup"), sym("entries"), [sym("ptr->i64"), sym("params")]]
          ]
        ],
        [sym("if"), [sym("<"), sym("ring_fd"), 0n], [sym("ret"), sym("ring_fd")]],
        [
          sym("let*"),
          [
            [sym("sq_ent"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 0n]]],
            [sym("cq_ent"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 4n]]],
            [
              sym("smm"),
              sym("i64"),
              [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 20n]], 1n]
            ],
            [
              sym("sq_arr"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 64n]]
            ],
            [
              sym("cq_cqes"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 100n]]
            ],
            [sym("ssz0"), sym("i64"), [sym("+"), sym("sq_arr"), [sym("shl"), sym("sq_ent"), 2n]]],
            [sym("csz"), sym("i64"), [sym("+"), sym("cq_cqes"), [sym("shl"), sym("cq_ent"), 4n]]],
            [
              sym("ssz"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("smm"), 0n], [sym(">"), sym("csz"), sym("ssz0")]],
                sym("csz"),
                sym("ssz0")
              ]
            ],
            [sym("esz"), sym("i64"), [sym("shl"), sym("sq_ent"), 6n]],
            [
              sym("sp"),
              sym("i64"),
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("sq_ent"), 0n], [sym("u<"), sym("cq_ent"), sym("sq_ent")]],
                -22n,
                [sym("sys"), sym("mmap"), 0n, sym("ssz"), 3n, 32769n, sym("ring_fd"), 0n]
              ]
            ],
            [
              sym("cp"),
              sym("i64"),
              [
                sym("if"),
                [sym("<"), sym("sp"), 0n],
                sym("sp"),
                [
                  sym("if"),
                  [sym("!="), sym("smm"), 0n],
                  sym("sp"),
                  [sym("sys"), sym("mmap"), 0n, sym("csz"), 3n, 32769n, sym("ring_fd"), 134217728n]
                ]
              ]
            ],
            [
              sym("ep"),
              sym("i64"),
              [
                sym("if"),
                [sym("<"), sym("cp"), 0n],
                sym("cp"),
                [sym("sys"), sym("mmap"), 0n, sym("esz"), 3n, 32769n, sym("ring_fd"), 268435456n]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("ep"), 0n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("and"), [sym(">="), sym("cp"), 0n], [sym("=="), sym("smm"), 0n]],
                [sym("sys-void"), sym("munmap"), sym("cp"), sym("csz")]
              ],
              [sym("if"), [sym(">="), sym("sp"), 0n], [sym("sys-void"), sym("munmap"), sym("sp"), sym("ssz")]],
              [sym("sys-void"), sym("close"), sym("ring_fd")],
              [sym("ret"), sym("ep")]
            ]
          ],
          [
            sym("let"),
            [[sym("o"), sym("ptr"), [sym("i64->ptr"), sym("info")]]],
            [sym("store"), sym("i64"), sym("o"), 0n, sym("ep")],
            [sym("store"), sym("i64"), sym("o"), 8n, sym("sq_ent")],
            [sym("store"), sym("i64"), sym("o"), 16n, sym("sp")],
            [
              sym("store"),
              sym("i64"),
              sym("o"),
              24n,
              [
                sym("or"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 44n]],
                [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 48n]], 32n]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("o"),
              32n,
              [
                sym("or"),
                sym("sq_arr"),
                [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 80n]], 32n]
              ]
            ],
            [sym("store"), sym("i64"), sym("o"), 40n, sym("cp")],
            [
              sym("store"),
              sym("i64"),
              sym("o"),
              48n,
              [
                sym("or"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 84n]],
                [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 88n]], 32n]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("o"),
              56n,
              [
                sym("or"),
                sym("cq_cqes"),
                [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("params"), 40n]], 32n]
              ]
            ],
            [sym("store"), sym("i64"), sym("o"), 64n, sym("ssz")],
            [sym("store"), sym("i64"), sym("o"), 72n, sym("csz")],
            [sym("store"), sym("i64"), sym("o"), 80n, sym("esz")],
            [sym("store"), sym("i64"), sym("o"), 88n, sym("smm")],
            [sym("ret"), sym("ring_fd")]
          ]
        ]
      ]
    ]
  ];
}

/** Internal: unmap a ring that rt_w1u_ring_setup mapped (info as it filled it) and close its fd. */
export function xaAirRtW1uRingUnmapRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_ring_unmap",
    [[sym("ring_fd"), sym("i64")], [sym("info"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("o"), sym("ptr"), [sym("i64->ptr"), sym("info")]],
        [sym("ep"), sym("i64"), [sym("load"), sym("i64"), sym("o"), 0n]],
        [sym("sp"), sym("i64"), [sym("load"), sym("i64"), sym("o"), 16n]],
        [sym("cp"), sym("i64"), [sym("load"), sym("i64"), sym("o"), 40n]]
      ],
      [
        sym("if"),
        [sym(">"), sym("ep"), 0n],
        [sym("sys-void"), sym("munmap"), sym("ep"), [sym("load"), sym("i64"), sym("o"), 80n]]
      ],
      [
        sym("if"),
        [sym("and"), [sym("=="), [sym("load"), sym("i64"), sym("o"), 88n], 0n], [sym(">"), sym("cp"), 0n]],
        [sym("sys-void"), sym("munmap"), sym("cp"), [sym("load"), sym("i64"), sym("o"), 72n]]
      ],
      [
        sym("if"),
        [sym(">"), sym("sp"), 0n],
        [sym("sys-void"), sym("munmap"), sym("sp"), [sym("load"), sym("i64"), sym("o"), 64n]]
      ],
      [sym("if"), [sym(">="), sym("ring_fd"), 0n], [sym("sys-void"), sym("close"), sym("ring_fd")]]
    ]
  ];
}

/**
 * Internal: one-shot io_uring batch (IORING_OP_WRITE=23 / IORING_OP_READ=22, then fdatasync when asked) on a ring set
 * up for this call alone, falling back to pwrite64/pread64 when io_uring is unavailable. rt_w1u_ring_exec_mapped
 * reaps every SQE the kernel consumed before the ring is unmapped, so no I/O on the caller's buffers outlives the call.
 */
export function xaAirRtW1uUringSubmitRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_uring_submit",
    [
      [sym("fd"), sym("i64")],
      [sym("n"), sym("i64")],
      [sym("bufs_arr"), sym("i64")],
      [sym("offs_arr"), sym("i64")],
      [sym("lens_arr"), sym("i64")],
      [sym("do_sync"), sym("i64")],
      [sym("is_write"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("u>"), sym("fd"), 2147483647n], [sym("ret"), -9n]],
    [
      sym("let*"),
      [
        [sym("info"), sym("ptr"), [sym("alloca"), 96n]],
        [
          sym("ring_fd"),
          sym("i64"),
          [
            sym("call"),
            "rt_w1u_ring_setup",
            [sym("if"), [sym("<"), sym("n"), 8n], 8n, sym("n")],
            [sym("ptr->i64"), sym("info")]
          ]
        ],
        [
          sym("rc"),
          sym("i64"),
          [
            sym("call"),
            "rt_w1u_ring_exec_mapped",
            sym("ring_fd"),
            sym("fd"),
            sym("n"),
            sym("bufs_arr"),
            sym("offs_arr"),
            sym("lens_arr"),
            sym("do_sync"),
            sym("is_write"),
            [sym("ptr->i64"), sym("info")]
          ]
        ]
      ],
      [
        sym("if"),
        [sym(">="), sym("ring_fd"), 0n],
        [sym("call-void"), "rt_w1u_ring_unmap", sym("ring_fd"), [sym("ptr->i64"), sym("info")]]
      ],
      [sym("ret"), sym("rc")]
    ]
  ];
}

/** Check vec tag (5) and header kind (104), returning payload pointer or 0 on mismatch. */
export function xaAirRtW1uCheckVecRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_check_vec",
    [[sym("v"), sym("val")], [sym("out"), sym("ptr")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("!="), [sym("and"), [sym("val->i64"), sym("v")], 7n], 5n], [sym("ret"), 0n]],
    [
      sym("let*"),
      [
        [sym("p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]],
        [sym("kind"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
      ],
      [sym("if"), [sym("!="), sym("kind"), 104n], [sym("ret"), 0n]],
      [
        sym("let"),
        [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n]]],
        [sym("store"), sym("i64"), sym("out"), 0n, sym("n")],
        [sym("ret"), [sym("+"), sym("p"), 16n]]
      ]
    ]
  ];
}

/**
 * Internal shared pwrite implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
 * Validates all inputs and prepares stack/mmap scratch BEFORE acquiring persistent ring busy flag.
 */
export function xaAirRtW1uPwriteImplRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_pwrite_impl",
    [
      [sym("rh"), sym("i64")],
      [sym("fd_v"), sym("val")],
      [sym("bufs_v"), sym("val")],
      [sym("offs_v"), sym("val")],
      [sym("sync_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
        [sym("do_sync"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sync_v")], 3n]],
        [sym("binfo"), sym("ptr"), [sym("alloca"), 8n]],
        [sym("oinfo"), sym("ptr"), [sym("alloca"), 8n]],
        [sym("bufs_data"), sym("i64"), [sym("call"), "rt_w1u_check_vec", sym("bufs_v"), sym("binfo")]],
        [sym("offs_data"), sym("i64"), [sym("call"), "rt_w1u_check_vec", sym("offs_v"), sym("oinfo")]]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("bufs_data"), 0n], [sym("=="), sym("offs_data"), 0n]],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1u_bad_vec"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("bn"), sym("i64"), [sym("load"), sym("i64"), sym("binfo"), 0n]],
          [sym("on"), sym("i64"), [sym("load"), sym("i64"), sym("oinfo"), 0n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("bn"), sym("on")],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1u_bad_vec"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), sym("bn"), 1024n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1u_max_batch"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("bn"), 0n], [sym("=="), sym("rh"), 0n]],
          [sym("ret"), [sym("fix-word"), 0n]]
        ],
        [
          sym("let*"),
          [
            [sym("small_scr"), sym("ptr"), [sym("alloca"), 768n]],
            [sym("use_mm"), sym("i64"), [sym("if"), [sym(">"), sym("bn"), 32n], 1n, 0n]],
            [
              sym("mm_ptr"),
              sym("i64"),
              [sym("if"), [sym("!="), sym("use_mm"), 0n], [sym("call"), "rt_w1s_mmap_anon", 24576n, 0n], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("use_mm"), 0n], [sym("<"), sym("mm_ptr"), 0n]],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [
                sym("base_s"),
                sym("i64"),
                [sym("if"), [sym("!="), sym("use_mm"), 0n], sym("mm_ptr"), [sym("ptr->i64"), sym("small_scr")]]
              ],
              [sym("stride"), sym("i64"), [sym("if"), [sym("!="), sym("use_mm"), 0n], 8192n, 256n]],
              [sym("bufs_arr"), sym("i64"), sym("base_s")],
              [sym("offs_arr"), sym("i64"), [sym("+"), sym("base_s"), sym("stride")]],
              [sym("lens_arr"), sym("i64"), [sym("+"), sym("base_s"), [sym("*"), sym("stride"), 2n]]],
              [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bufs_v")], 5n], 16n]],
              [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("offs_v")], 5n], 16n]],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("bn")],
              [
                sym("let*"),
                [
                  [
                    sym("bv"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("bp")], [sym("*"), sym("i"), 8n]]
                  ],
                  [
                    sym("ov"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("op")], [sym("*"), sym("i"), 8n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), [sym("val->i64"), sym("bv")], 7n], 2n],
                  [
                    sym("progn"),
                    [sym("if"), [sym("!="), sym("use_mm"), 0n], [sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576n]],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1u_bad_strv"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), [sym("val->i64"), sym("ov")], 7n], 0n],
                  [
                    sym("progn"),
                    [sym("if"), [sym("!="), sym("use_mm"), 0n], [sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576n]],
                    [sym("call-void"), "rt_err_not_num"],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("off_i"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("ov")], 3n]],
                    [sym("s_obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("bv")], 2n]],
                    [sym("s_len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s_obj")], 8n]],
                    [sym("s_buf"), sym("i64"), [sym("+"), sym("s_obj"), 16n]]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("off_i"), 0n],
                    [
                      sym("progn"),
                      [sym("if"), [sym("!="), sym("use_mm"), 0n], [sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576n]],
                      [sym("call-void"), "rt_w1s_io_err"],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("bufs_arr"), [sym("*"), sym("i"), 8n]]],
                    0n,
                    sym("s_buf")
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("offs_arr"), [sym("*"), sym("i"), 8n]]],
                    0n,
                    sym("off_i")
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("lens_arr"), [sym("*"), sym("i"), 8n]]],
                    0n,
                    sym("s_len")
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("rh"), 0n],
                    [
                      sym("call"),
                      "rt_w1u_uring_submit",
                      sym("fd"),
                      sym("bn"),
                      sym("bufs_arr"),
                      sym("offs_arr"),
                      sym("lens_arr"),
                      sym("do_sync"),
                      1n
                    ],
                    [
                      sym("call"),
                      "rt_w1u_ring_acquire_exec",
                      sym("rh"),
                      sym("fd"),
                      sym("bn"),
                      sym("bufs_arr"),
                      sym("offs_arr"),
                      sym("lens_arr"),
                      sym("do_sync"),
                      1n
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("!="), sym("use_mm"), 0n], [sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576n]],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** uring-batch-pwrite-sync: validates vec inputs, submits via real io_uring (with pwrite64 fallback). */
export function xaAirRtW1uUringBatchPwriteRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_uring_batch_pwrite_sync",
    [
      [sym("fd_v"), sym("val")],
      [sym("bufs_v"), sym("val")],
      [sym("offs_v"), sym("val")],
      [sym("sync_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("sync_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("ret"),
      [sym("call"), "rt_w1u_pwrite_impl", 0n, sym("fd_v"), sym("bufs_v"), sym("offs_v"), sym("sync_v")]
    ]
  ];
}

/**
 * Internal shared pread implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
 * Pre-allocates all GC output u8-vec buffers BEFORE acquiring persistent ring busy flag (zero GC while busy=1).
 */
export function xaAirRtW1uPreadImplRoutine(): unknown {
  return [sym("routine"), "rt_w1u_pread_impl", [
    [sym("rh"), sym("i64")],
    [sym("fd_v"), sym("val")],
    [sym("lens_v"), sym("val")],
    [sym("offs_v"), sym("val")]
  ], sym("->"), [sym("val")], [sym("let*"), [
    [sym("linfo"), sym("ptr"), [sym("alloca"), 8n]],
    [sym("oinfo"), sym("ptr"), [sym("alloca"), 8n]],
    [sym("lens_data"), sym("i64"), [sym("call"), "rt_w1u_check_vec", sym("lens_v"), sym("linfo")]],
    [sym("offs_data"), sym("i64"), [sym("call"), "rt_w1u_check_vec", sym("offs_v"), sym("oinfo")]]
  ], [
    sym("if"),
    [sym("or"), [sym("=="), sym("lens_data"), 0n], [sym("=="), sym("offs_data"), 0n]],
    [
      sym("progn"),
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1u_bad_vec"]],
      [sym("ret"), [null]]
    ]
  ], [sym("let*"), [
    [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
    [sym("ln"), sym("i64"), [sym("load"), sym("i64"), sym("linfo"), 0n]],
    [sym("on"), sym("i64"), [sym("load"), sym("i64"), sym("oinfo"), 0n]]
  ], [
    sym("if"),
    [sym("!="), sym("ln"), sym("on")],
    [
      sym("progn"),
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1u_bad_vec"]],
      [sym("ret"), [null]]
    ]
  ], [
    sym("if"),
    [sym("u>"), sym("ln"), 1024n],
    [
      sym("progn"),
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1u_max_batch"]],
      [sym("ret"), [null]]
    ]
  ], [
    sym("if"),
    [sym("and"), [sym("=="), sym("ln"), 0n], [sym("=="), sym("rh"), 0n]],
    [sym("ret"), [sym("call"), "rt_b_vec", 0n, [sym("i64->ptr"), 0n]]]
  ], [sym("let*"), [[sym("total"), sym("i64"), 0n], [sym("vi"), sym("i64"), 0n]], [
    sym("while"),
    [sym("<"), sym("vi"), sym("ln")],
    [
      sym("let*"),
      [
        [sym("lp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("lens_v")], 5n], 16n]],
        [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("offs_v")], 5n], 16n]],
        [
          sym("lv"),
          sym("val"),
          [sym("load"), sym("val"), [sym("i64->ptr"), sym("lp")], [sym("*"), sym("vi"), 8n]]
        ],
        [
          sym("ov"),
          sym("val"),
          [sym("load"), sym("val"), [sym("i64->ptr"), sym("op")], [sym("*"), sym("vi"), 8n]]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("lv")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("ov")], 7n], 0n]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("rlen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("lv")], 3n]],
          [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("ov")], 3n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<"), sym("rlen"), 0n], [sym("<"), sym("roff"), 0n]],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [sym("set!"), sym("total"), [sym("+"), sym("total"), sym("rlen")]],
        [
          sym("if"),
          [sym("u>"), sym("total"), 67108864n],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ]
      ]
    ],
    [sym("set!"), sym("vi"), [sym("+"), sym("vi"), 1n]]
  ], [sym("let*"), [
    [sym("vtot"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("ln"), 3n]]],
    [sym("vp"), sym("i64"), [sym("call"), "rt_alloc", sym("vtot")]],
    [sym("vpp"), sym("ptr"), [sym("i64->ptr"), sym("vp")]]
  ], [sym("store"), sym("i64"), sym("vpp"), 0n, [sym("or"), [sym("shl"), sym("vtot"), 8n], 104n]], [sym("store"), sym("i64"), sym("vpp"), 8n, sym("ln")], [
    sym("let"),
    [[sym("ni"), sym("i64"), 0n]],
    [
      sym("while"),
      [sym("<"), sym("ni"), sym("ln")],
      [sym("store"), sym("val"), sym("vpp"), [sym("+"), 16n, [sym("*"), sym("ni"), 8n]], [null]],
      [sym("set!"), sym("ni"), [sym("+"), sym("ni"), 1n]]
    ]
  ], [
    sym("let"),
    [[sym("out_v"), sym("val"), [sym("i64->val"), [sym("or"), sym("vp"), 5n]]]],
    [
      sym("let"),
      [[sym("ai"), sym("i64"), 0n]],
      [
        sym("while"),
        [sym("<"), sym("ai"), sym("ln")],
        [
          sym("let*"),
          [
            [sym("lp2"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("lens_v")], 5n], 16n]],
            [
              sym("lv2"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), sym("lp2")], [sym("*"), sym("ai"), 8n]]
            ],
            [sym("rlen2"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("lv2")], 3n]],
            [
              sym("u8v"),
              sym("val"),
              [
                sym("call"),
                "rt_b_u8_vec_make",
                [sym("fix-word"), [sym("shl"), sym("rlen2"), 3n]],
                [sym("fix-word"), 0n]
              ]
            ],
            [sym("out_p"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out_v")], 5n], 16n]],
            [sym("slot_addr"), sym("i64"), [sym("+"), sym("out_p"), [sym("*"), sym("ai"), 8n]]]
          ],
          [sym("store"), sym("val"), [sym("i64->ptr"), sym("slot_addr")], 0n, sym("u8v")],
          [sym("call-void"), "rt_rem_slot", sym("slot_addr"), [sym("val->i64"), sym("u8v")]]
        ],
        [sym("set!"), sym("ai"), [sym("+"), sym("ai"), 1n]]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("small_scr"), sym("ptr"), [sym("alloca"), 768n]],
        [sym("use_mm"), sym("i64"), [sym("if"), [sym(">"), sym("ln"), 32n], 1n, 0n]],
        [
          sym("mm_ptr"),
          sym("i64"),
          [sym("if"), [sym("!="), sym("use_mm"), 0n], [sym("call"), "rt_w1s_mmap_anon", 24576n, 0n], 0n]
        ]
      ],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("use_mm"), 0n], [sym("<"), sym("mm_ptr"), 0n]],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [
            sym("base_s"),
            sym("i64"),
            [sym("if"), [sym("!="), sym("use_mm"), 0n], sym("mm_ptr"), [sym("ptr->i64"), sym("small_scr")]]
          ],
          [sym("stride"), sym("i64"), [sym("if"), [sym("!="), sym("use_mm"), 0n], 8192n, 256n]],
          [sym("bufs_arr"), sym("i64"), sym("base_s")],
          [sym("lens_arr"), sym("i64"), [sym("+"), sym("base_s"), sym("stride")]],
          [sym("offs_arr"), sym("i64"), [sym("+"), sym("base_s"), [sym("*"), sym("stride"), 2n]]],
          [sym("bi"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("bi"), sym("ln")],
          [
            sym("let*"),
            [
              [sym("out_p"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out_v")], 5n], 16n]],
              [
                sym("u8v"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), sym("out_p")], [sym("*"), sym("bi"), 8n]]
              ],
              [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("u8v")], 5n], 16n]],
              [sym("lp3"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("lens_v")], 5n], 16n]],
              [sym("op3"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("offs_v")], 5n], 16n]],
              [
                sym("lv3"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), sym("lp3")], [sym("*"), sym("bi"), 8n]]
              ],
              [
                sym("ov3"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), sym("op3")], [sym("*"), sym("bi"), 8n]]
              ],
              [sym("rlen3"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("lv3")], 3n]],
              [sym("roff3"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("ov3")], 3n]]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("bufs_arr"), [sym("*"), sym("bi"), 8n]]],
              0n,
              sym("dst")
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("lens_arr"), [sym("*"), sym("bi"), 8n]]],
              0n,
              sym("rlen3")
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("offs_arr"), [sym("*"), sym("bi"), 8n]]],
              0n,
              sym("roff3")
            ]
          ],
          [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1n]]
        ],
        [
          sym("let"),
          [
            [
              sym("rc"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("rh"), 0n],
                [
                  sym("call"),
                  "rt_w1u_uring_submit",
                  sym("fd"),
                  sym("ln"),
                  sym("bufs_arr"),
                  sym("offs_arr"),
                  sym("lens_arr"),
                  0n,
                  0n
                ],
                [
                  sym("call"),
                  "rt_w1u_ring_acquire_exec",
                  sym("rh"),
                  sym("fd"),
                  sym("ln"),
                  sym("bufs_arr"),
                  sym("offs_arr"),
                  sym("lens_arr"),
                  0n,
                  0n
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("rc"), 0n],
            [
              sym("progn"),
              [sym("if"), [sym("!="), sym("use_mm"), 0n], [sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576n]],
              [sym("call-void"), "rt_w1s_io_err"],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [[sym("ui"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("ui"), sym("ln")],
              [
                sym("let*"),
                [
                  [sym("out_p2"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out_v")], 5n], 16n]],
                  [
                    sym("u8v2"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("out_p2")], [sym("*"), sym("ui"), 8n]]
                  ],
                  [
                    sym("actual"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("lens_arr"), [sym("*"), sym("ui"), 8n]]],
                      0n
                    ]
                  ]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("u8v2")], 5n]],
                  8n,
                  sym("actual")
                ]
              ],
              [sym("set!"), sym("ui"), [sym("+"), sym("ui"), 1n]]
            ]
          ],
          [sym("if"), [sym("!="), sym("use_mm"), 0n], [sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576n]],
          [
            sym("let"),
            [[sym("si"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("si"), sym("ln")],
              [
                sym("let*"),
                [
                  [sym("out_p3"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out_v")], 5n], 16n]],
                  [
                    sym("u8v3"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("out_p3")], [sym("*"), sym("si"), 8n]]
                  ],
                  [sym("obj3"), sym("i64"), [sym("-"), [sym("val->i64"), sym("u8v3")], 5n]],
                  [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj3")], 8n]],
                  [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("act")], 7n], -8n]]
                ],
                [
                  sym("if"),
                  [
                    sym("!="),
                    sym("totb"),
                    [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj3")], 0n], 8n]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                      [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                    ],
                    [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 248n]],
                    [sym("store"), sym("i64"), sym("pp"), 8n, sym("act")],
                    [
                      sym("if"),
                      [sym(">"), sym("act"), 0n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n],
                        [sym("memcpy"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]], [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("u8v3")], 5n], 16n]], sym("act")]
                      ]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("nv"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]],
                        [sym("slot_addr"), sym("i64"), [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out_v")], 5n], 16n], [sym("*"), sym("si"), 8n]]]
                      ],
                      [sym("call-void"), "rt_rem_slot", sym("slot_addr"), [sym("val->i64"), sym("nv")]]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
            ]
          ],
          [sym("ret"), sym("out_v")]
        ]
      ]
    ]
  ]]]]]];
}

/** uring-batch-pread-u8: GC-safe batch pread via real io_uring (with pread64 fallback). */
export function xaAirRtW1uUringBatchPreadU8Routine(): unknown {
  return [
    sym("routine"),
    "rt_b_uring_batch_pread_u8",
    [[sym("fd_v"), sym("val")], [sym("lens_v"), sym("val")], [sym("offs_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [sym("ret"), [sym("call"), "rt_w1u_pread_impl", 0n, sym("fd_v"), sym("lens_v"), sym("offs_v")]]
  ];
}

/** Acquire the uring slot-table spinlock. */
export function xaAirRtW1uUringLockRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_uring_lock",
    null,
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_uring_tab"]]]],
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
      ]
    ]
  ];
}

/** Release the uring slot-table spinlock. */
export function xaAirRtW1uUringUnlockRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_uring_unlock",
    null,
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_uring_tab"]], 0n, 0n]
  ];
}

/** Uring slot base address: rt_uring_tab + 8 + slot * 128. */
export function xaAirRtW1uUringSlotAddrRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_uring_slot_addr",
    [[sym("idx"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("ret"),
      [sym("+"), [sym("+"), [sym("sym-addr"), "rt_uring_tab"], 8n], [sym("shl"), sym("idx"), 7n]]
    ]
  ];
}

/**
 * uring-open: set up and mmap a persistent io_uring ring once (with transparent fallback on ENOSYS/EPERM).
 * Slot layout (128B): [0]state [8]gen [16]busy [24]ring_fd (-1: pwrite64/pread64 fallback) [32..120] the
 * rt_w1u_ring_setup info block (all zero for a fallback slot).
 */
export function xaAirRtW1uUringOpenRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_uring_open",
    [[sym("entries_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("entries_v")], 7n], 0n],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let"),
      [[sym("entries"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("entries_v")], 3n]]],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("entries"), 1n], [sym(">"), sym("entries"), 1024n]],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
      ],
      [sym("call-void"), "rt_w1u_uring_lock"],
      [
        sym("let*"),
        [[sym("slot_idx"), sym("i64"), -1n], [sym("si"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("si"), 64n],
          [
            sym("let"),
            [[sym("sa"), sym("i64"), [sym("call"), "rt_w1u_uring_slot_addr", sym("si")]]],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n], 0n],
              [sym("progn"), [sym("set!"), sym("slot_idx"), sym("si")], [sym("break")]]
            ]
          ],
          [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
        ],
        [
          sym("if"),
          [sym("<"), sym("slot_idx"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1u_uring_unlock"],
            [sym("ret"), [sym("fix-word"), [sym("shl"), -24n, 3n]]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("sa"), sym("i64"), [sym("call"), "rt_w1u_uring_slot_addr", sym("slot_idx")]],
            [
              sym("new_gen"),
              sym("i64"),
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 8n], 1n]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n, 1n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 8n, sym("new_gen")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n, 0n],
          [sym("call-void"), "rt_w1u_uring_unlock"],
          [
            sym("let"),
            [[sym("info"), sym("ptr"), [sym("alloca"), 96n]]],
            [sym("memset"), sym("info"), [sym("trunc"), sym("i8"), 0n], 96n],
            [
              sym("let"),
              [
                [
                  sym("ring_fd"),
                  sym("i64"),
                  [sym("call"), "rt_w1u_ring_setup", sym("entries"), [sym("ptr->i64"), sym("info")]]
                ]
              ],
              [sym("call-void"), "rt_w1u_uring_lock"],
              [
                sym("let"),
                [
                  [sym("sa2"), sym("i64"), [sym("call"), "rt_w1u_uring_slot_addr", sym("slot_idx")]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("sa2")],
                  24n,
                  [sym("if"), [sym("<"), sym("ring_fd"), 0n], -1n, sym("ring_fd")]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), 96n],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("sa2"), 32n]],
                    sym("k"),
                    [sym("load"), sym("i64"), sym("info"), sym("k")]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa2")], 0n, 2n],
                [sym("call-void"), "rt_w1u_uring_unlock"],
                [
                  sym("ret"),
                  [sym("fix-word"), [sym("shl"), [sym("or"), [sym("shl"), sym("new_gen"), 8n], sym("slot_idx")], 3n]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** uring-close: transition state=3 (closing), wait for busy==0, preserve gen, unmap/close outside lock. */
export function xaAirRtW1uUringCloseRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_uring_close",
    [[sym("handle_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("handle_v")], 7n], 0n],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let"),
      [[sym("handle"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("handle_v")], 3n]]],
      [sym("if"), [sym("<="), sym("handle"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]],
      [
        sym("let*"),
        [
          [sym("slot_idx"), sym("i64"), [sym("and"), sym("handle"), 255n]],
          [sym("handle_gen"), sym("i64"), [sym("shr"), sym("handle"), 8n]]
        ],
        [
          sym("if"),
          [sym("u>="), sym("slot_idx"), 64n],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
        ],
        [sym("call-void"), "rt_w1u_uring_lock"],
        [
          sym("let*"),
          [
            [sym("sa"), sym("i64"), [sym("call"), "rt_w1u_uring_slot_addr", sym("slot_idx")]],
            [sym("state"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n]],
            [sym("gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 8n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("!="), sym("state"), 2n], [sym("!="), sym("gen"), sym("handle_gen")]],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1u_uring_unlock"],
              [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n, 3n],
          [sym("call-void"), "rt_w1u_uring_unlock"],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [sym("call-void"), "rt_w1u_uring_lock"],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n], 0n],
              [sym("break")]
            ],
            [sym("call-void"), "rt_w1u_uring_unlock"],
            [sym("spin-hint")]
          ],
          [
            sym("let*"),
            [
              [sym("ring_fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n]],
              [sym("info"), sym("ptr"), [sym("alloca"), 96n]],
              [sym("k"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), 96n],
              [
                sym("store"),
                sym("i64"),
                sym("info"),
                sym("k"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sa"), 32n]], sym("k")]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sa"), 32n]], sym("k"), 0n],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n, 0n],
            [sym("call-void"), "rt_w1u_uring_unlock"],
            [sym("call-void"), "rt_w1u_ring_unmap", sym("ring_fd"), [sym("ptr->i64"), sym("info")]],
            [sym("ret"), [sym("fix-word"), 0n]]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Internal: drain every posted CQE into the chunk described by cx (layout at rt_w1u_ring_chunk). A CQE whose user_data
 * is not an unreaped ring position of this chunk is consumed but never credited and fails the batch with -EIO. A
 * credited write finishes a short completion with pwrite64; a read finishes a short read before EOF with pread64 and
 * stores its final length. Ring counters are u32, so the head wraps modulo 2^32.
 */
export function xaAirRtW1uRingReapRoutine(): unknown {
  return [sym("routine"), "rt_w1u_ring_reap", [[sym("rp"), sym("i64")], [sym("cxp"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [
    sym("let*"),
    [
      [sym("r"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
      [sym("cx"), sym("ptr"), [sym("i64->ptr"), sym("cxp")]],
      [sym("cq_ptr"), sym("i64"), [sym("load"), sym("i64"), sym("r"), 40n]],
      [sym("pcq1"), sym("i64"), [sym("load"), sym("i64"), sym("r"), 48n]],
      [
        sym("head_p"),
        sym("ptr"),
        [
          sym("i64->ptr"),
          [sym("+"), sym("cq_ptr"), [sym("shr"), [sym("load"), sym("i64"), sym("r"), 32n], 32n]]
        ]
      ],
      [
        sym("cqes"),
        sym("i64"),
        [sym("+"), sym("cq_ptr"), [sym("and"), [sym("load"), sym("i64"), sym("r"), 56n], 4294967295n]]
      ],
      [
        sym("cq_msk"),
        sym("i64"),
        [
          sym("zext"),
          sym("i64"),
          [
            sym("load"),
            sym("i32"),
            [sym("i64->ptr"), [sym("+"), sym("cq_ptr"), [sym("shr"), sym("pcq1"), 32n]]],
            0n
          ]
        ]
      ],
      [
        sym("cq_tl"),
        sym("i64"),
        [
          sym("zext"),
          sym("i64"),
          [
            sym("load-acq"),
            sym("i32"),
            [sym("i64->ptr"), [sym("+"), sym("cq_ptr"), [sym("and"), sym("pcq1"), 4294967295n]]],
            0n
          ]
        ]
      ],
      [sym("cq_hd"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("head_p"), 0n]]],
      [sym("fd"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 0n]],
      [sym("is_write"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 8n]],
      [sym("pos0"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 40n]],
      [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 48n]]
    ],
    [
      sym("while"),
      [sym("!="), sym("cq_hd"), sym("cq_tl")],
      [
        sym("let*"),
        [
          [
            sym("cqe"),
            sym("ptr"),
            [
              sym("i64->ptr"),
              [sym("+"), sym("cqes"), [sym("shl"), [sym("and"), sym("cq_hd"), sym("cq_msk")], 4n]]
            ]
          ],
          [sym("ud"), sym("i64"), [sym("load"), sym("i64"), sym("cqe"), 0n]],
          [sym("res"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("cqe"), 8n]]],
          [sym("rel"), sym("i64"), [sym("and"), [sym("-"), sym("ud"), sym("pos0")], 4294967295n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("u>"), sym("ud"), 4294967295n], [sym("u>="), sym("rel"), sym("cnt")]],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), sym("cx"), 72n], 0n],
            [sym("store"), sym("i64"), sym("cx"), 72n, -5n]
          ],
          [
            sym("let*"),
            [
              [
                sym("bit_p"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [sym("+"), [sym("+"), sym("cxp"), 80n], [sym("shl"), [sym("shr"), sym("rel"), 6n], 3n]]
                ]
              ],
              [sym("bit"), sym("i64"), [sym("shl"), 1n, [sym("and"), sym("rel"), 63n]]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("bit_p"), 0n], sym("bit")], 0n],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), sym("cx"), 72n], 0n],
                [sym("store"), sym("i64"), sym("cx"), 72n, -5n]
              ],
              [
                sym("let*"),
                [
                  [sym("slot"), sym("i64"), [sym("shl"), sym("rel"), 3n]],
                  [
                    sym("want"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), sym("cx"), 32n], sym("slot")]],
                      0n
                    ]
                  ],
                  [
                    sym("buf"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), sym("cx"), 16n], sym("slot")]],
                      0n
                    ]
                  ],
                  [
                    sym("foff"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), sym("cx"), 24n], sym("slot")]],
                      0n
                    ]
                  ],
                  [sym("done"), sym("i64"), sym("res")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("bit_p"),
                  0n,
                  [sym("or"), [sym("load"), sym("i64"), sym("bit_p"), 0n], sym("bit")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("cx"),
                  56n,
                  [sym("+"), [sym("load"), sym("i64"), sym("cx"), 56n], 1n]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("res"), 0n],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), sym("cx"), 72n], 0n],
                    [sym("store"), sym("i64"), sym("cx"), 72n, sym("res")]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("is_write"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("while"),
                        [sym("<"), sym("done"), sym("want")],
                        [
                          sym("let"),
                          [
                            [
                              sym("wrc"),
                              sym("i64"),
                              [
                                sym("sys"),
                                sym("pwrite64"),
                                sym("fd"),
                                [sym("+"), sym("buf"), sym("done")],
                                [sym("-"), sym("want"), sym("done")],
                                [sym("+"), sym("foff"), sym("done")]
                              ]
                            ]
                          ],
                          [sym("if"), [sym("=="), sym("wrc"), -4n], [sym("continue")]],
                          [
                            sym("if"),
                            [sym("<="), sym("wrc"), 0n],
                            [
                              sym("progn"),
                              [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), sym("cx"), 72n], 0n],
                                [sym("store"), sym("i64"), sym("cx"), 72n, [sym("if"), [sym("<"), sym("wrc"), 0n], sym("wrc"), -5n]]
                              ],
                              [sym("break")]
                            ]
                          ],
                          [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("wrc")]]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("cx"),
                        64n,
                        [sym("+"), [sym("load"), sym("i64"), sym("cx"), 64n], sym("done")]
                      ]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym(">"), sym("res"), 0n],
                        [
                          sym("while"),
                          [sym("<"), sym("done"), sym("want")],
                          [
                            sym("let"),
                            [
                              [
                                sym("rrc"),
                                sym("i64"),
                                [sym("sys"), sym("pread64"), sym("fd"), [sym("+"), sym("buf"), sym("done")], [sym("-"), sym("want"), sym("done")], [sym("+"), sym("foff"), sym("done")]]
                              ]
                            ],
                            [sym("if"), [sym("=="), sym("rrc"), -4n], [sym("continue")]],
                            [
                              sym("if"),
                              [sym("<"), sym("rrc"), 0n],
                              [
                                sym("progn"),
                                [sym("if"), [sym("=="), [sym("load"), sym("i64"), sym("cx"), 72n], 0n], [sym("store"), sym("i64"), sym("cx"), 72n, sym("rrc")]],
                                [sym("break")]
                              ]
                            ],
                            [sym("if"), [sym("=="), sym("rrc"), 0n], [sym("break")]],
                            [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rrc")]]
                          ]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), sym("cx"), 32n], sym("slot")]],
                        0n,
                        sym("done")
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("set!"), sym("cq_hd"), [sym("and"), [sym("+"), sym("cq_hd"), 1n], 4294967295n]]
    ],
    [sym("store-rel"), sym("i32"), sym("head_p"), 0n, [sym("trunc"), sym("i32"), sym("cq_hd")]]
  ]];
}

/**
 * Internal: publish one chunk at the kernel's SQ head and settle it, so it never leaves a published SQE or I/O in
 * flight. user_data is the SQE's ring position, so only this chunk's CQEs are credited. Consumption is read from the
 * kernel SQ head, not trusted from the io_uring_enter count: a short submission is resubmitted, EINTR/EAGAIN/ENOMEM/
 * EBUSY or no progress is retried up to 16 times, and any other submit error (or an exhausted budget) stops submission
 * and withdraws the unconsumed SQEs (tail = head). A failed wait backs off 1 ms and waits again, since the buffers stay
 * the kernel's until every consumed SQE is reaped. Returns bytes written (writes), 0 (reads) or the first error.
 * cx: [0]fd [8]is_write [16]bufs [24]offs [32]lens (this chunk's slices) [40]first ring position [48]count [56]reaped
 * [64]bytes written [72]first error [80..208) reaped bitmap (count <= 1024).
 */
export function xaAirRtW1uRingChunkRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_ring_chunk",
    [[sym("ring_fd"), sym("i64")], [sym("rp"), sym("i64")], [sym("cxp"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("r"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
        [sym("cx"), sym("ptr"), [sym("i64->ptr"), sym("cxp")]],
        [sym("sqes_ptr"), sym("i64"), [sym("load"), sym("i64"), sym("r"), 0n]],
        [sym("sq_ptr"), sym("i64"), [sym("load"), sym("i64"), sym("r"), 16n]],
        [
          sym("tail_p"),
          sym("ptr"),
          [
            sym("i64->ptr"),
            [sym("+"), sym("sq_ptr"), [sym("and"), [sym("load"), sym("i64"), sym("r"), 24n], 4294967295n]]
          ]
        ],
        [
          sym("head_p"),
          sym("ptr"),
          [
            sym("i64->ptr"),
            [sym("+"), sym("sq_ptr"), [sym("shr"), [sym("load"), sym("i64"), sym("r"), 56n], 32n]]
          ]
        ],
        [
          sym("sq_mask"),
          sym("i64"),
          [
            sym("zext"),
            sym("i64"),
            [
              sym("load"),
              sym("i32"),
              [
                sym("i64->ptr"),
                [sym("+"), sym("sq_ptr"), [sym("shr"), [sym("load"), sym("i64"), sym("r"), 24n], 32n]]
              ],
              0n
            ]
          ]
        ],
        [
          sym("sq_arr"),
          sym("i64"),
          [sym("+"), sym("sq_ptr"), [sym("and"), [sym("load"), sym("i64"), sym("r"), 32n], 4294967295n]]
        ],
        [sym("fd"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 0n]],
        [
          sym("op_code"),
          sym("i64"),
          [sym("if"), [sym("!="), [sym("load"), sym("i64"), sym("cx"), 8n], 0n], 23n, 22n]
        ],
        [sym("bufs"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 16n]],
        [sym("offs"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 24n]],
        [sym("lens"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 32n]],
        [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 48n]],
        [
          sym("pos0"),
          sym("i64"),
          [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("head_p"), 0n]]
        ],
        [sym("ci"), sym("i64"), 0n],
        [sym("tries"), sym("i64"), 0n],
        [sym("stop"), sym("i64"), 0n],
        [sym("ts"), sym("ptr"), [sym("alloca"), 16n]]
      ],
      [sym("store"), sym("i64"), sym("cx"), 40n, sym("pos0")],
      [sym("store"), sym("i64"), sym("cx"), 56n, 0n],
      [sym("store"), sym("i64"), sym("cx"), 64n, 0n],
      [sym("store"), sym("i64"), sym("cx"), 72n, 0n],
      [sym("memset"), [sym("i64->ptr"), [sym("+"), sym("cxp"), 80n]], [sym("trunc"), sym("i8"), 0n], 128n],
      [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
      [sym("store"), sym("i64"), sym("ts"), 8n, 1000000n],
      [
        sym("while"),
        [sym("<"), sym("ci"), sym("cnt")],
        [
          sym("let*"),
          [
            [sym("pos"), sym("i64"), [sym("and"), [sym("+"), sym("pos0"), sym("ci")], 4294967295n]],
            [sym("idx"), sym("i64"), [sym("and"), sym("pos"), sym("sq_mask")]],
            [
              sym("sqe"),
              sym("ptr"),
              [sym("i64->ptr"), [sym("+"), sym("sqes_ptr"), [sym("shl"), sym("idx"), 6n]]]
            ]
          ],
          [sym("memset"), sym("sqe"), [sym("trunc"), sym("i8"), 0n], 64n],
          [sym("store"), sym("i8"), sym("sqe"), 0n, [sym("trunc"), sym("i8"), sym("op_code")]],
          [sym("store"), sym("i32"), sym("sqe"), 4n, [sym("trunc"), sym("i32"), sym("fd")]],
          [
            sym("store"),
            sym("i64"),
            sym("sqe"),
            8n,
            [
              sym("load"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("offs"), [sym("shl"), sym("ci"), 3n]]],
              0n
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sqe"),
            16n,
            [
              sym("load"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("bufs"), [sym("shl"), sym("ci"), 3n]]],
              0n
            ]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("sqe"),
            24n,
            [
              sym("trunc"),
              sym("i32"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("lens"), [sym("shl"), sym("ci"), 3n]]],
                0n
              ]
            ]
          ],
          [sym("store"), sym("i64"), sym("sqe"), 32n, sym("pos")],
          [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), [sym("+"), sym("sq_arr"), [sym("shl"), sym("idx"), 2n]]],
            0n,
            [sym("trunc"), sym("i32"), sym("idx")]
          ]
        ],
        [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1n]]
      ],
      [
        sym("store-rel"),
        sym("i32"),
        sym("tail_p"),
        0n,
        [sym("trunc"), sym("i32"), [sym("+"), sym("pos0"), sym("cnt")]]
      ],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let*"),
          [
            [
              sym("done0"),
              sym("i64"),
              [
                sym("and"),
                [sym("-"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("head_p"), 0n]], sym("pos0")],
                4294967295n
              ]
            ],
            [sym("reaped0"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 56n]],
            [sym("inflight"), sym("i64"), [sym("-"), sym("done0"), sym("reaped0")]],
            [
              sym("to_sub"),
              sym("i64"),
              [sym("if"), [sym("=="), sym("stop"), 0n], [sym("-"), sym("cnt"), sym("done0")], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("<="), sym("inflight"), 0n], [sym("=="), sym("to_sub"), 0n]],
            [sym("break")]
          ],
          [
            sym("let"),
            [
              [
                sym("erc"),
                sym("i64"),
                [
                  sym("sys"),
                  sym("io_uring_enter"),
                  sym("ring_fd"),
                  sym("to_sub"),
                  [sym("if"), [sym(">"), sym("to_sub"), 0n], [sym("-"), sym("cnt"), sym("reaped0")], sym("inflight")],
                  1n,
                  0n,
                  0n
                ]
              ]
            ],
            [sym("call-void"), "rt_w1u_ring_reap", sym("rp"), sym("cxp")],
            [
              sym("if"),
              [sym(">"), sym("to_sub"), 0n],
              [
                sym("if"),
                [
                  sym("or"),
                  [
                    sym("!="),
                    [
                      sym("and"),
                      [sym("-"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("head_p"), 0n]], sym("pos0")],
                      4294967295n
                    ],
                    sym("done0")
                  ],
                  [sym("!="), [sym("load"), sym("i64"), sym("cx"), 56n], sym("reaped0")]
                ],
                [sym("set!"), sym("tries"), 0n],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("<"), sym("tries"), 16n],
                    [
                      sym("or"),
                      [sym(">="), sym("erc"), 0n],
                      [sym("=="), sym("erc"), -4n],
                      [sym("=="), sym("erc"), -11n],
                      [sym("=="), sym("erc"), -12n],
                      [sym("=="), sym("erc"), -16n]
                    ]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("tries"), [sym("+"), sym("tries"), 1n]],
                    [sym("sys-void"), sym("sched_yield")]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("stop"), 1n],
                    [
                      sym("if"),
                      [sym("=="), [sym("load"), sym("i64"), sym("cx"), 72n], 0n],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("cx"),
                        72n,
                        [sym("if"), [sym("<"), sym("erc"), 0n], sym("erc"), -11n]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym("<"), sym("erc"), 0n], [sym("!="), sym("erc"), -4n]],
                [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0n]
              ]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("khead"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("head_p"), 0n]]
          ],
          [sym("err"), sym("i64"), [sym("load"), sym("i64"), sym("cx"), 72n]]
        ],
        [sym("store-rel"), sym("i32"), sym("tail_p"), 0n, [sym("trunc"), sym("i32"), sym("khead")]],
        [
          sym("ret"),
          [sym("if"), [sym("<"), sym("err"), 0n], sym("err"), [sym("load"), sym("i64"), sym("cx"), 64n]]
        ]
      ]
    ]
  ];
}

/**
 * Internal: run a batch on a mapped ring (rp: rt_w1u_ring_setup info block) in chunks of at most min(sq_entries, 1024)
 * SQEs, each settled by rt_w1u_ring_chunk, so a failed io_uring_enter leaves neither a stale SQE for the next batch
 * nor I/O in flight on the caller's buffers. ring_fd<0 falls back to pwrite64/pread64. Returns bytes written (writes),
 * 0 (reads) or a negative errno.
 */
export function xaAirRtW1uRingExecMappedRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_ring_exec_mapped",
    [
      [sym("ring_fd"), sym("i64")],
      [sym("fd"), sym("i64")],
      [sym("n"), sym("i64")],
      [sym("bufs_arr"), sym("i64")],
      [sym("offs_arr"), sym("i64")],
      [sym("lens_arr"), sym("i64")],
      [sym("do_sync"), sym("i64")],
      [sym("is_write"), sym("i64")],
      [sym("rp"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("u>"), sym("fd"), 2147483647n], [sym("ret"), -9n]],
    [
      sym("if"),
      [sym("<"), sym("ring_fd"), 0n],
      [
        sym("ret"),
        [
          sym("if"),
          [sym("!="), sym("is_write"), 0n],
          [
            sym("call"),
            "rt_w1u_pwrite_fallback",
            sym("fd"),
            sym("n"),
            sym("bufs_arr"),
            sym("offs_arr"),
            sym("lens_arr"),
            sym("do_sync")
          ],
          [
            sym("call"),
            "rt_w1u_pread_fallback",
            sym("fd"),
            sym("n"),
            sym("bufs_arr"),
            sym("lens_arr"),
            sym("offs_arr")
          ]
        ]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("sq_entries"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rp")], 8n]],
        [
          sym("max_chunk"),
          sym("i64"),
          [sym("if"), [sym("u>"), sym("sq_entries"), 1024n], 1024n, sym("sq_entries")]
        ],
        [sym("cx"), sym("ptr"), [sym("alloca"), 208n]],
        [sym("total"), sym("i64"), 0n],
        [sym("err_rc"), sym("i64"), 0n],
        [sym("base_i"), sym("i64"), 0n]
      ],
      [sym("if"), [sym("<="), sym("max_chunk"), 0n], [sym("ret"), -22n]],
      [sym("store"), sym("i64"), sym("cx"), 0n, sym("fd")],
      [sym("store"), sym("i64"), sym("cx"), 8n, sym("is_write")],
      [
        sym("while"),
        [sym("and"), [sym("<"), sym("base_i"), sym("n")], [sym("=="), sym("err_rc"), 0n]],
        [
          sym("let*"),
          [
            [sym("chunk"), sym("i64"), [sym("-"), sym("n"), sym("base_i")]],
            [
              sym("cnt"),
              sym("i64"),
              [sym("if"), [sym("u>"), sym("chunk"), sym("max_chunk")], sym("max_chunk"), sym("chunk")]
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("cx"),
            16n,
            [sym("+"), sym("bufs_arr"), [sym("shl"), sym("base_i"), 3n]]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("cx"),
            24n,
            [sym("+"), sym("offs_arr"), [sym("shl"), sym("base_i"), 3n]]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("cx"),
            32n,
            [sym("+"), sym("lens_arr"), [sym("shl"), sym("base_i"), 3n]]
          ],
          [sym("store"), sym("i64"), sym("cx"), 48n, sym("cnt")],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [sym("call"), "rt_w1u_ring_chunk", sym("ring_fd"), sym("rp"), [sym("ptr->i64"), sym("cx")]]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("rc"), 0n],
              [sym("set!"), sym("err_rc"), sym("rc")],
              [sym("set!"), sym("total"), [sym("+"), sym("total"), sym("rc")]]
            ]
          ],
          [sym("set!"), sym("base_i"), [sym("+"), sym("base_i"), sym("cnt")]]
        ]
      ],
      [sym("if"), [sym("<"), sym("err_rc"), 0n], [sym("ret"), sym("err_rc")]],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("is_write"), 0n], [sym("!="), sym("do_sync"), 0n]],
        [
          sym("let"),
          [[sym("frc"), sym("i64"), -4n]],
          [
            sym("while"),
            [sym("=="), sym("frc"), -4n],
            [sym("set!"), sym("frc"), [sym("sys"), sym("fdatasync"), sym("fd")]]
          ],
          [sym("if"), [sym("<"), sym("frc"), 0n], [sym("ret"), sym("frc")]]
        ]
      ],
      [sym("ret"), [sym("if"), [sym("!="), sym("is_write"), 0n], sym("total"), 0n]]
    ]
  ];
}

/**
 * Internal: validate handle & gen, acquire busy=1 (rejecting -EBUSY if busy), execute mapped ring, release busy=0.
 * noguard: zero GC allocations and zero traps can ever occur while busy==1!
 */
export function xaAirRtW1uRingAcquireExecRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1u_ring_acquire_exec",
    [
      [sym("rh"), sym("i64")],
      [sym("fd"), sym("i64")],
      [sym("n"), sym("i64")],
      [sym("bufs_arr"), sym("i64")],
      [sym("offs_arr"), sym("i64")],
      [sym("lens_arr"), sym("i64")],
      [sym("do_sync"), sym("i64")],
      [sym("is_write"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("slot_idx"), sym("i64"), [sym("and"), sym("rh"), 255n]],
        [sym("handle_gen"), sym("i64"), [sym("shr"), sym("rh"), 8n]]
      ],
      [
        sym("if"),
        [sym("or"), [sym("<="), sym("rh"), 0n], [sym("u>="), sym("slot_idx"), 64n]],
        [sym("ret"), -22n]
      ],
      [sym("call-void"), "rt_w1u_uring_lock"],
      [
        sym("let*"),
        [
          [sym("sa"), sym("i64"), [sym("call"), "rt_w1u_uring_slot_addr", sym("slot_idx")]],
          [sym("state"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 0n]],
          [sym("gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 8n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("!="), sym("state"), 2n], [sym("!="), sym("gen"), sym("handle_gen")]],
          [sym("progn"), [sym("call-void"), "rt_w1u_uring_unlock"], [sym("ret"), -22n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n], 0n],
          [sym("progn"), [sym("call-void"), "rt_w1u_uring_unlock"], [sym("ret"), -16n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("n"), 0n],
          [sym("progn"), [sym("call-void"), "rt_w1u_uring_unlock"], [sym("ret"), 0n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n, 1n],
        [
          sym("let"),
          [[sym("ring_fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sa")], 24n]]],
          [sym("call-void"), "rt_w1u_uring_unlock"],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1u_ring_exec_mapped",
                  sym("ring_fd"),
                  sym("fd"),
                  sym("n"),
                  sym("bufs_arr"),
                  sym("offs_arr"),
                  sym("lens_arr"),
                  sym("do_sync"),
                  sym("is_write"),
                  [sym("+"), sym("sa"), 32n]
                ]
              ]
            ],
            [sym("call-void"), "rt_w1u_uring_lock"],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 16n, 0n],
            [sym("call-void"), "rt_w1u_uring_unlock"],
            [sym("ret"), sym("rc")]
          ]
        ]
      ]
    ]
  ];
}

/** uring-ring-pwrite-sync: submit batch writes directly on a persistent mapped io_uring ring handle. */
export function xaAirRtW1uUringRingPwriteSyncRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_uring_ring_pwrite_sync",
    [
      [sym("rh_v"), sym("val")],
      [sym("fd_v"), sym("val")],
      [sym("bufs_v"), sym("val")],
      [sym("offs_v"), sym("val")],
      [sym("sync_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("rh_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("sync_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let"),
      [[sym("rh"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rh_v")], 3n]]],
      [sym("if"), [sym("<="), sym("rh"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]],
      [
        sym("ret"),
        [
          sym("call"),
          "rt_w1u_pwrite_impl",
          sym("rh"),
          sym("fd_v"),
          sym("bufs_v"),
          sym("offs_v"),
          sym("sync_v")
        ]
      ]
    ]
  ];
}

/** uring-ring-pread-u8: submit batch reads directly on a persistent mapped io_uring ring handle. */
export function xaAirRtW1uUringRingPreadU8Routine(): unknown {
  return [
    sym("routine"),
    "rt_b_uring_ring_pread_u8",
    [
      [sym("rh_v"), sym("val")],
      [sym("fd_v"), sym("val")],
      [sym("lens_v"), sym("val")],
      [sym("offs_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("rh_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let"),
      [[sym("rh"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rh_v")], 3n]]],
      [
        sym("if"),
        [sym("<="), sym("rh"), 0n],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("ret"),
        [sym("call"), "rt_w1u_pread_impl", sym("rh"), sym("fd_v"), sym("lens_v"), sym("offs_v")]
      ]
    ]
  ];
}

/** Assembles all uring/mmap routines for the runtime linker. */
export function xaAirRtW1uRoutines(): unknown {
  return [
    xaAirRtW1uLockRoutine(),
    xaAirRtW1uUnlockRoutine(),
    xaAirRtW1uSlotAddrRoutine(),
    xaAirRtW1uFdMmapRoRoutine(),
    xaAirRtW1uHandleDecodeRoutine(),
    xaAirRtW1uFdMunmapRoutine(),
    xaAirRtW1uFdMmapLenRoutine(),
    xaAirRtW1uCheckRangeRoutine(),
    xaAirRtW1uAcquireReaderRoutine(),
    xaAirRtW1uReleaseReaderRoutine(),
    xaAirRtW1uFdMmapReadU8Routine(),
    xaAirRtW1uFdMmapReadI64Routine(),
    xaAirRtW1uFdMmapReadI64VecRoutine(),
    xaAirRtW1uFdMmapReadF64VecRoutine(),
    xaAirRtW1uMmapReadVec4Routine(),
    xaAirRtW1uFdMmapReadI32VecRoutine(),
    xaAirRtW1uFdMmapReadF32VecRoutine(),
    xaAirRtW1uUringProbeRoutine(),
    xaAirRtW1uPwriteFallbackRoutine(),
    xaAirRtW1uPreadFallbackRoutine(),
    xaAirRtW1uRingSetupRoutine(),
    xaAirRtW1uRingUnmapRoutine(),
    xaAirRtW1uUringSubmitRoutine(),
    xaAirRtW1uCheckVecRoutine(),
    xaAirRtW1uPwriteImplRoutine(),
    xaAirRtW1uUringBatchPwriteRoutine(),
    xaAirRtW1uPreadImplRoutine(),
    xaAirRtW1uUringBatchPreadU8Routine(),
    xaAirRtW1uUringLockRoutine(),
    xaAirRtW1uUringUnlockRoutine(),
    xaAirRtW1uUringSlotAddrRoutine(),
    xaAirRtW1uUringOpenRoutine(),
    xaAirRtW1uUringCloseRoutine(),
    xaAirRtW1uRingReapRoutine(),
    xaAirRtW1uRingChunkRoutine(),
    xaAirRtW1uRingExecMappedRoutine(),
    xaAirRtW1uRingAcquireExecRoutine(),
    xaAirRtW1uUringRingPwriteSyncRoutine(),
    xaAirRtW1uUringRingPreadU8Routine()
  ];
}

