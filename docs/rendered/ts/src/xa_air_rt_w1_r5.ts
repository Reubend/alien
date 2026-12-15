// [Alien pure view (ts) | 60 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Map natural 8x8 index (0..63) to JPEG zigzag index (0..63) for the read-only FDCT table. */
// local
function xaAirRtW1r5N2zOne(nat: unknown): unknown {
  const r = (nat >> 3n);
  const c = (nat & 7n);
  const s = al_wrap((r + c));
  if ((s <= 7n)) {
    const tri = (al_wrap((s * al_wrap((s + 1n)))) >> 1n);
    if (((s & 1n) === 0n)) {
      return al_wrap((tri + c));
    } else {
      return al_wrap((tri + r));
    }
  } else {
    const s2 = al_wrap((14n - s));
    const tri = al_wrap((64n - (al_wrap((al_wrap((s2 + 1n)) * al_wrap((s2 + 2n)))) >> 1n)));
    if (((s & 1n) === 0n)) {
      return al_wrap((tri + al_wrap((c - al_wrap((s - 7n))))));
    } else {
      return al_wrap((tri + al_wrap((r - al_wrap((s - 7n))))));
    }
  }
}

/** Append 64-byte nat->zz table onto reversed accumulator acc (occupies bytes 1024..1087 of rt_d_w1r5_qrecip). */
// local
function xaAirRtW1r5N2zLoop(i: unknown, acc: unknown): unknown {
  if ((i >= 64n)) {
    return reverse(acc);
  } else {
    return xaAirRtW1r5N2zLoop(al_wrap((i + 1n)), cons(xaAirRtW1r5N2zOne(i), acc));
  }
}

/**
 * Build 256-entry LE u32 table of exact 24-bit reciprocals ((1 << 24) + q - 1) / q for q=1..255 (entry 0 = 0),
 * followed by 64-byte nat->zz lookup table at byte offset 1024.
 */
// local
function xaAirRtW1r5QrecipLoop(q: unknown, acc: unknown): unknown {
  if ((q >= 256n)) {
    return xaAirRtW1r5N2zLoop(0n, acc);
  } else {
    const r = ((q === 0n) ? 0n : al_div(al_wrap((16777215n + q)), q));
    return xaAirRtW1r5QrecipLoop(al_wrap((q + 1n)), xaMachoPushU32(r, acc));
  }
}

/** Returns the 1088-byte read-only FDCT table (1024B 24-bit reciprocals + 64B nat->zz at offset 1024). */
export function xaAirRtW1r5QrecipBytes(): unknown {
  return xaAirRtW1r5QrecipLoop(0n, null);
}

/** Clone an i64-vec (charging sandbox copy fuel when sb == 2) keeping dst GC-rooted across rt_alloc. */
// local
function xaAirRtW1r5CloneI64vRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_clone_i64v",
    [[sym("dst"), sym("val")], [sym("dlen"), sym("i64")], [sym("sb"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("total"), sym("i64"), [sym("and"), [sym("+"), [sym("shl"), sym("dlen"), 3n], 23n], -8n]]],
      [
        sym("if"),
        [sym("=="), sym("sb"), 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("total"), 6n]]
      ],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("call"), "rt_alloc", sym("total")]],
          [sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), sym("obj"), 8n]],
          [sym("i64->ptr"), [sym("+"), sym("dsrc"), 8n]],
          [sym("-"), sym("total"), 8n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("obj")],
          0n,
          [sym("or"), [sym("shl"), sym("total"), 8n], 136n]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]
      ]
    ]
  ];
}

/** Hardware leaf stubs for all 5 R5 codec builtins (return 0 when not overridden by target SIMD leaf). */
// local
function xaAirRtW1r5HwStubs(): unknown {
  return [
    [
      sym("routine"),
      "rt_r5_png_unfilter_hw",
      [
        [sym("fbm"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("rp"), sym("i64")],
        [sym("pp"), sym("i64")],
        [sym("rb"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r5_media_ext_hw",
      [
        [sym("fbm"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("rp"), sym("i64")],
        [sym("pp"), sym("i64")],
        [sym("rb"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r5_inflate_hw",
      [
        [sym("fbm"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("rp"), sym("i64")],
        [sym("pp"), sym("i64")],
        [sym("rb"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r5_color_hw",
      [
        [sym("fbm"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("rp"), sym("i64")],
        [sym("pp"), sym("i64")],
        [sym("rb"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r5_jdec_hw",
      [
        [sym("fbm"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("rp"), sym("i64")],
        [sym("pp"), sym("i64")],
        [sym("rb"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r5_jenc_hw",
      [
        [sym("fbm"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("rp"), sym("i64")],
        [sym("pp"), sym("i64")],
        [sym("rb"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r5_vp8l_xform_hw",
      [
        [sym("opm"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("pp"), sym("i64")],
        [sym("px"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r5_idct8x8_hw",
      [
        [sym("dp"), sym("i64")],
        [sym("stride4"), sym("i64")],
        [sym("cp"), sym("i64")],
        [sym("mode"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r5_fdct8x8_hw",
      [
        [sym("wsp"), sym("i64")],
        [sym("coff"), sym("i64")],
        [sym("sp"), sym("i64")],
        [sym("stride"), sym("i64")],
        [sym("qp"), sym("i64")],
        [sym("rtab"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r5_vp8_lpf_hw",
      [
        [sym("mcm"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("stride"), sym("i64")],
        [sym("blh"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ]
  ];
}

/** Portable exact scalar PNG row unfilter starting at byte index `start` (filter 0/1/5/6 never touch pp). */
// local
function xaAirRtW1r5PngSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_png_unfilter_sw",
    [
      [sym("flt"), sym("i64")],
      [sym("bpp"), sym("i64")],
      [sym("dp"), sym("i64")],
      [sym("rp"), sym("i64")],
      [sym("pp"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("start"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("i"), sym("i64"), sym("start")]],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("rb")],
        [
          sym("let*"),
          [
            [
              sym("x"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("i")]]
            ],
            [sym("r"), sym("i64"), sym("x")]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("flt"), 1n], [sym("=="), sym("flt"), 6n]],
            [
              sym("if"),
              [sym(">="), sym("i"), sym("bpp")],
              [
                sym("set!"),
                sym("r"),
                [
                  sym("+"),
                  sym("x"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("i"), sym("bpp")]]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("flt"), 2n],
              [
                sym("set!"),
                sym("r"),
                [
                  sym("+"),
                  sym("x"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("i")]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("flt"), 3n],
                [
                  sym("let"),
                  [
                    [
                      sym("lf"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym(">="), sym("i"), sym("bpp")],
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("i"), sym("bpp")]]
                        ],
                        0n
                      ]
                    ],
                    [
                      sym("up"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("i")]]
                    ]
                  ],
                  [sym("set!"), sym("r"), [sym("+"), sym("x"), [sym("shr"), [sym("+"), sym("lf"), sym("up")], 1n]]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("flt"), 5n],
                  [
                    sym("if"),
                    [sym(">="), sym("i"), sym("bpp")],
                    [
                      sym("set!"),
                      sym("r"),
                      [
                        sym("+"),
                        sym("x"),
                        [
                          sym("shr"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("i"), sym("bpp")]]
                          ],
                          1n
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("flt"), 4n],
                    [
                      sym("let*"),
                      [
                        [
                          sym("lf"),
                          sym("i64"),
                          [
                            sym("if"),
                            [sym(">="), sym("i"), sym("bpp")],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("i"), sym("bpp")]]
                            ],
                            0n
                          ]
                        ],
                        [
                          sym("up"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("i")]]
                        ],
                        [
                          sym("ul"),
                          sym("i64"),
                          [
                            sym("if"),
                            [sym(">="), sym("i"), sym("bpp")],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("-"), sym("i"), sym("bpp")]]
                            ],
                            0n
                          ]
                        ],
                        [sym("p"), sym("i64"), [sym("-"), [sym("+"), sym("lf"), sym("up")], sym("ul")]],
                        [sym("da"), sym("i64"), [sym("-"), sym("p"), sym("lf")]],
                        [
                          sym("pa"),
                          sym("i64"),
                          [sym("if"), [sym("<"), sym("da"), 0n], [sym("-"), 0n, sym("da")], sym("da")]
                        ],
                        [sym("db"), sym("i64"), [sym("-"), sym("p"), sym("up")]],
                        [
                          sym("pb"),
                          sym("i64"),
                          [sym("if"), [sym("<"), sym("db"), 0n], [sym("-"), 0n, sym("db")], sym("db")]
                        ],
                        [sym("dc"), sym("i64"), [sym("-"), sym("p"), sym("ul")]],
                        [
                          sym("pc"),
                          sym("i64"),
                          [sym("if"), [sym("<"), sym("dc"), 0n], [sym("-"), 0n, sym("dc")], sym("dc")]
                        ],
                        [
                          sym("pr"),
                          sym("i64"),
                          [
                            sym("if"),
                            [sym("and"), [sym("<="), sym("pa"), sym("pb")], [sym("<="), sym("pa"), sym("pc")]],
                            sym("lf"),
                            [sym("if"), [sym("<="), sym("pb"), sym("pc")], sym("up"), sym("ul")]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("r"), [sym("+"), sym("x"), sym("pr")]]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), sym("dp")],
            sym("i"),
            [sym("trunc"), sym("i8"), sym("r")]
          ]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ]
    ]
  ];
}

/**
 * Portable fallback for extended media ops flt 7..8 (pal8 RGB/RGBA LUT expand) and flt 12 (i32-vec -> u8-vec pack).
 * Returns 0 on success or -1 if flt 7 encountered a negative (out-of-range) LUT entry.
 */
// local
function xaAirRtW1r5MediaExtSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_media_ext_sw",
    [
      [sym("flt"), sym("i64")],
      [sym("bpp"), sym("i64")],
      [sym("dp"), sym("i64")],
      [sym("rp"), sym("i64")],
      [sym("pp"), sym("i64")],
      [sym("rb"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("i"), sym("i64"), 0n], [sym("bad"), sym("i64"), 0n]],
      [
        sym("if"),
        [sym("=="), sym("flt"), 7n],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("rb")],
          [
            sym("let*"),
            [
              [
                sym("idx"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("i")]]
              ],
              [
                sym("v"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("shl"), sym("idx"), 2n]]
                ]
              ],
              [sym("o"), sym("i64"), [sym("*"), sym("i"), 3n]]
            ],
            [sym("set!"), sym("bad"), [sym("or"), sym("bad"), sym("v")]],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              sym("o"),
              [sym("trunc"), sym("i8"), sym("v")]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              [sym("+"), sym("o"), 1n],
              [sym("trunc"), sym("i8"), [sym("shr"), sym("v"), 8n]]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              [sym("+"), sym("o"), 2n],
              [sym("trunc"), sym("i8"), [sym("shr"), sym("v"), 16n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("flt"), 8n],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("rb")],
            [
              sym("let*"),
              [
                [
                  sym("idx"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("i")]]
                ],
                [
                  sym("v"),
                  sym("i32"),
                  [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("shl"), sym("idx"), 2n]]
                ]
              ],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("shl"), sym("i"), 2n], sym("v")],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("flt"), 12n],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("bpp"), 0n], [sym("=="), sym("bpp"), 3n]],
              [
                sym("progn"),
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("dp")],
                  [sym("i64->ptr"), sym("rp")],
                  [sym("shl"), sym("rb"), 2n]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("bpp"), 3n],
                  [
                    sym("let"),
                    [[sym("j"), sym("i64"), 2047n]],
                    [
                      sym("while"),
                      [sym(">="), sym("j"), 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("e0"),
                            sym("i64"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("shl"), sym("j"), 2n]]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym(">="), sym("e0"), 16777216n], [sym("<"), sym("e0"), 33554432n]],
                          [
                            sym("let"),
                            [[sym("l0"), sym("i64"), [sym("and"), sym("e0"), 15n]]],
                            [
                              sym("if"),
                              [sym("<="), sym("l0"), 10n],
                              [
                                sym("let"),
                                [
                                  [
                                    sym("e1"),
                                    sym("i64"),
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("dp")],
                                        [sym("shl"), [sym("shr"), sym("j"), sym("l0")], 2n]
                                      ]
                                    ]
                                  ]
                                ],
                                [
                                  sym("if"),
                                  [sym("and"), [sym(">="), sym("e1"), 16777216n], [sym("<"), sym("e1"), 33554432n]],
                                  [
                                    sym("let"),
                                    [[sym("tot"), sym("i64"), [sym("+"), sym("l0"), [sym("and"), sym("e1"), 15n]]]],
                                    [
                                      sym("if"),
                                      [sym("<="), sym("tot"), 11n],
                                      [
                                        sym("let"),
                                        [
                                          [
                                            sym("v"),
                                            sym("i64"),
                                            [
                                              sym("or"),
                                              33554432n,
                                              [
                                                sym("or"),
                                                [sym("shl"), [sym("and"), sym("e1"), 65280n], 8n],
                                                [sym("or"), [sym("and"), sym("e0"), 65280n], sym("tot")]
                                              ]
                                            ]
                                          ]
                                        ],
                                        [
                                          sym("store"),
                                          sym("i32"),
                                          [sym("i64->ptr"), sym("dp")],
                                          [sym("shl"), sym("j"), 2n],
                                          [sym("trunc"), sym("i32"), sym("v")]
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
                      [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
                    ]
                  ]
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("rb")],
                [
                  sym("let*"),
                  [
                    [
                      sym("w"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("rp")], [sym("shl"), sym("i"), 2n]]
                      ]
                    ],
                    [sym("b0"), sym("i64"), [sym("and"), sym("w"), 255n]],
                    [sym("g0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 8n], 255n]],
                    [sym("r0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 16n], 255n]],
                    [sym("a0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 24n], 255n]],
                    [
                      sym("b1"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("=="), sym("bpp"), 2n],
                        [sym("and"), [sym("+"), sym("b0"), sym("g0")], 255n],
                        sym("b0")
                      ]
                    ],
                    [
                      sym("r1"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("=="), sym("bpp"), 2n],
                        [sym("and"), [sym("+"), sym("r0"), sym("g0")], 255n],
                        sym("r0")
                      ]
                    ],
                    [
                      sym("px"),
                      sym("i64"),
                      [
                        sym("or"),
                        sym("r1"),
                        [
                          sym("or"),
                          [sym("shl"), sym("g0"), 8n],
                          [sym("or"), [sym("shl"), sym("b1"), 16n], [sym("shl"), sym("a0"), 24n]]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("dp")],
                    [sym("shl"), sym("i"), 2n],
                    [sym("trunc"), sym("i32"), sym("px")]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), [sym("if"), [sym("<"), sym("bad"), 0n], -1n, 0n]]
    ]
  ];
}

/**
 * Checked extended media-pack dispatcher (flt 7=pal8 RGB24, 8=pal8 RGBA32, 12=i32-vec->u8-vec copy/swizzle/green).
 * Multi-row ft==0 pal8 RGB24 expander (flt=7 bpp=11): expands nrows rows in ONE call (replaces 630 Alien calls!).
 */
// local
function xaAirRtW1r5Pal8RowsRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_pal8_rows",
    [
      [sym("dst"), sym("val")],
      [sym("doff"), sym("i64")],
      [sym("raw"), sym("val")],
      [sym("roff"), sym("i64")],
      [sym("prev"), sym("val")],
      [sym("nrows"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("rw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ],
      [
        sym("let*"),
        [
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("rstep"), sym("i64"), [sym("+"), sym("rb"), 1n]],
          [sym("dstep"), sym("i64"), [sym("*"), sym("rb"), 3n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("rb"), 1n],
            [sym("u>"), sym("rb"), 65536n],
            [sym("<"), sym("nrows"), 0n],
            [sym("u>"), sym("nrows"), 65536n],
            [sym("<"), sym("plen"), 1024n],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("u>"), [sym("*"), sym("nrows"), sym("dstep")], [sym("-"), sym("dlen"), sym("doff")]],
            [sym("u>"), sym("roff"), sym("rlen")],
            [sym("u>"), [sym("*"), sym("nrows"), sym("rstep")], [sym("-"), sym("rlen"), sym("roff")]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("nrows"), 0n], [sym("ret"), sym("dst")]],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [sym("+"), 1n, [sym("shr"), [sym("*"), sym("nrows"), sym("rb")], 4n]]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("in_p"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("!="), sym("dw"), sym("rw")],
                  [sym("!="), sym("dw"), sym("pw")],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), sym("in_p"), 0n],
                sym("dst"),
                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
              ]
            ],
            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
            [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11n], sym("roff")]],
            [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]],
            [sym("use_hw"), sym("i64"), 0n],
            [sym("r"), sym("i64"), 0n],
            [sym("ok"), sym("i64"), 1n]
          ],
          [
            sym("impl"),
            [sym("wasm32"), [sym("progn")]],
            [sym("windows"), [sym("progn")]],
            [
              sym("aarch64"),
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                [sym("set!"), sym("use_hw"), 1n]
              ]
            ],
            [
              sym("portable"),
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 12n], 0n],
                [sym("set!"), sym("use_hw"), 1n]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("use_hw"), 1n], [sym("<="), sym("nrows"), 65535n]],
            [
              sym("let"),
              [[sym("hd"), sym("i64"), 0n]],
              [
                sym("impl"),
                [sym("wasm32"), [sym("progn")]],
                [sym("windows"), [sym("progn")]],
                [
                  sym("aarch64"),
                  [
                    sym("set!"),
                    sym("hd"),
                    [
                      sym("call"),
                      "rt_r5_media_ext_hw",
                      [sym("or"), 55n, [sym("shl"), sym("nrows"), 12n]],
                      sym("dp"),
                      sym("rp"),
                      sym("pp"),
                      sym("rb")
                    ]
                  ]
                ],
                [
                  sym("portable"),
                  [
                    sym("set!"),
                    sym("hd"),
                    [
                      sym("call"),
                      "rt_r5_png_unfilter_hw",
                      [sym("or"), 55n, [sym("shl"), sym("nrows"), 12n]],
                      sym("dp"),
                      sym("rp"),
                      sym("pp"),
                      sym("rb")
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("hd"), sym("rb")],
                [sym("ret"), sym("out")],
                [sym("ret"), [sym("call"), "rt_b_u8_vec_make", [sym("i64->val"), 0n], [sym("i64->val"), 0n]]]
              ]
            ]
          ],
          [
            sym("while"),
            [sym("and"), [sym("<"), sym("r"), sym("nrows")], [sym("=="), sym("ok"), 1n]],
            [
              sym("if"),
              [
                sym("!="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 0n]],
                0n
              ],
              [sym("set!"), sym("ok"), 0n],
              [
                sym("if"),
                [
                  sym("<"),
                  [
                    sym("call"),
                    "rt_w1r5_media_ext_sw",
                    7n,
                    3n,
                    sym("dp"),
                    [sym("+"), sym("rp"), 1n],
                    sym("pp"),
                    sym("rb")
                  ],
                  0n
                ],
                [sym("set!"), sym("ok"), 0n]
              ]
            ],
            [sym("set!"), sym("dp"), [sym("+"), sym("dp"), sym("dstep")]],
            [sym("set!"), sym("rp"), [sym("+"), sym("rp"), sym("rstep")]],
            [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("ok"), 0n],
            [sym("ret"), [sym("call"), "rt_b_u8_vec_make", [sym("i64->val"), 0n], [sym("i64->val"), 0n]]],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Direct checked entrypoint for flt=7 bpp=11 multi-row pal8 expansion (tree-shakes independent of media_row). */
// local
function xaAirRtW1r5Pal8RowsExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_pal8_rows_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
          0n
        ],
        [sym("tailcall"), "rt_w1d_err_not_num_val"]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("doff_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("roff_v")],
                [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
              ]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n], 7n],
          [sym("!="), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n], 11n]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("tailcall"),
        "rt_w1r5_pal8_rows",
        sym("dst"),
        [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n],
        sym("raw"),
        [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n],
        sym("prev"),
        [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n],
        [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n],
        sym("affine")
      ]
    ]
  ];
}

/** Direct checked alpha-splice entrypoint for flt=12 bpp=4 (tree-shakes free of rt_r5_media_ext_hw on WebP-only builds). */
// local
function xaAirRtW1r5AlphaSpliceExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_alpha_splice_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
          0n
        ],
        [sym("tailcall"), "rt_w1d_err_not_num_val"]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("doff_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("roff_v")],
                [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
              ]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]],
          [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
          [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), sym("flt"), 12n],
            [sym("!="), sym("bpp"), 4n],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("<"), sym("rb"), 0n]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("rw"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
          ],
          [sym("tailcall"), "rt_err_type_val"]
        ],
        [
          sym("let"),
          [[sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("roff"), sym("rlen")],
              [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
              [sym("u>"), sym("rb"), [sym("shr"), [sym("-"), sym("dlen"), sym("doff")], 2n]]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [sym("if"), [sym("=="), sym("rb"), 0n], [sym("ret"), sym("dst")]],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("rb"), 4n]]]
          ],
          [
            sym("let*"),
            [
              [sym("dbytes"), sym("i64"), [sym("shl"), sym("rb"), 2n]],
              [
                sym("r_ov"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("dw"), sym("rw")],
                    [
                      sym("or"),
                      [
                        sym("and"),
                        [sym("u<"), sym("roff"), sym("doff")],
                        [sym("u<"), [sym("-"), sym("doff"), sym("roff")], sym("rb")]
                      ],
                      [
                        sym("and"),
                        [sym("u<="), sym("doff"), sym("roff")],
                        [sym("u<"), [sym("-"), sym("roff"), sym("doff")], sym("dbytes")]
                      ]
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("=="), sym("r_ov"), 0n],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("dst"),
                  [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                ]
              ],
              [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
              [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11n], sym("roff")]],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("rb")],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("dp")],
                [sym("+"), [sym("shl"), sym("i"), 2n], 3n],
                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("i")]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Contract for flt 7: LUT entries are 32-bit LE RGB24 with bit 31 = 1 (negative s32) as OOB sentinel; on any OOB
 * entry both HW and SW return an empty 0-byte u8-vec sentinel (pure callers check len==0 without requiring !try).
 * Single-row media-pack core (flt 7/8/12, excluding flt=7 bpp=11 pal8_rows so JPEG/WebP drop pal8_rows).
 */
// local
function xaAirRtW1r5MediaRowExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_media_row_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), [sym("val->i64"), sym("flt_v")], 96n],
        [sym("=="), [sym("val->i64"), sym("bpp_v")], 32n]
      ],
      [
        sym("tailcall"),
        "rt_w1r5_alpha_splice_ext",
        sym("flt_v"),
        sym("bpp_v"),
        sym("dst"),
        sym("doff_v"),
        sym("raw"),
        sym("roff_v"),
        sym("prev"),
        sym("poff_v"),
        sym("rb_v"),
        sym("affine")
      ]
    ],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
          0n
        ],
        [sym("tailcall"), "rt_w1d_err_not_num_val"]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("doff_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("roff_v")],
                [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
              ]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]],
          [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
          [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
          [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
          [sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("and"), [sym("!="), sym("flt"), 7n], [sym("!="), sym("flt"), 8n], [sym("!="), sym("flt"), 12n]],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("<"), sym("rb"), 0n]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let"),
          [
            [sym("rlen"), sym("i64"), 0n],
            [sym("rbase"), sym("i64"), 11n],
            [sym("rsh"), sym("i64"), 0n],
            [sym("dbpp"), sym("i64"), 4n],
            [sym("use_p"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("flt"), 12n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), sym("rtg"), 5n],
                  [
                    sym("and"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 184n],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
                  ]
                ],
                [sym("tailcall"), "rt_err_type_val"]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u>"), sym("bpp"), 3n],
                  [sym("and"), [sym("=="), sym("bpp"), 3n], [sym("<"), sym("rb"), 2048n]]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n],
                [
                  sym("set!"),
                  sym("rlen"),
                  [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n], 2n]
                ],
                [sym("set!"), sym("rlen"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]]
              ],
              [sym("set!"), sym("rsh"), 2n],
              [sym("set!"), sym("dbpp"), 4n]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("rtg"), 2n],
                  [
                    sym("or"),
                    [sym("!="), sym("rtg"), 5n],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
                  ]
                ],
                [sym("tailcall"), "rt_err_type_val"]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("and"), [sym("=="), sym("flt"), 7n], [sym("!="), sym("bpp"), 3n]],
                  [sym("and"), [sym("=="), sym("flt"), 8n], [sym("!="), sym("bpp"), 4n]]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [
                sym("set!"),
                sym("rlen"),
                [
                  sym("if"),
                  [sym("=="), sym("rtg"), 2n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]
                ]
              ],
              [sym("set!"), sym("rbase"), [sym("if"), [sym("=="), sym("rtg"), 2n], 14n, 11n]],
              [sym("set!"), sym("dbpp"), sym("bpp")],
              [sym("set!"), sym("use_p"), 1n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("roff"), sym("rlen")],
              [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
              [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("dbpp")]],
              [
                sym("and"),
                [sym("!="), sym("use_p"), 0n],
                [
                  sym("or"),
                  [sym("u>"), sym("poff"), sym("plen")],
                  [sym("<"), [sym("-"), sym("plen"), sym("poff")], 1024n]
                ]
              ]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [sym("if"), [sym("=="), sym("rb"), 0n], [sym("ret"), sym("dst")]],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("rb"), 4n]]]
          ],
          [
            sym("let*"),
            [
              [sym("dbytes"), sym("i64"), [sym("*"), sym("rb"), sym("dbpp")]],
              [sym("rboff"), sym("i64"), [sym("shl"), sym("roff"), sym("rsh")]],
              [sym("rbytes"), sym("i64"), [sym("shl"), sym("rb"), sym("rsh")]],
              [
                sym("p_ov"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("use_p"), 0n],
                    [sym("=="), sym("dw"), sym("pw")],
                    [
                      sym("or"),
                      [
                        sym("and"),
                        [sym("u<"), sym("poff"), sym("doff")],
                        [sym("u<"), [sym("-"), sym("doff"), sym("poff")], 1024n]
                      ],
                      [
                        sym("and"),
                        [sym("u<="), sym("doff"), sym("poff")],
                        [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("dbytes")]
                      ]
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("r_ov"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("rtg"), 5n],
                    [sym("=="), sym("dw"), sym("rw")],
                    [
                      sym("or"),
                      [
                        sym("and"),
                        [sym("u<"), sym("rboff"), sym("doff")],
                        [sym("u<"), [sym("-"), sym("doff"), sym("rboff")], sym("rbytes")]
                      ],
                      [
                        sym("and"),
                        [sym("u<="), sym("doff"), sym("rboff")],
                        [sym("u<"), [sym("-"), sym("rboff"), sym("doff")], sym("dbytes")]
                      ]
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("=="), sym("p_ov"), 0n],
                    [sym("=="), sym("r_ov"), 0n],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("dst"),
                  [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                ]
              ],
              [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
              [
                sym("rp"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("val->i64"), sym("raw")], sym("rbase")],
                  [sym("shl"), sym("roff"), sym("rsh")]
                ]
              ],
              [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11n], sym("poff")]],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("impl"),
              [sym("wasm32"), [sym("progn")]],
              [sym("windows"), [sym("progn")]],
              [
                sym("aarch64"),
                [
                  sym("if"),
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                  [
                    sym("let*"),
                    [
                      [sym("fbm"), sym("i64"), [sym("or"), sym("flt"), [sym("shl"), sym("bpp"), 4n]]],
                      [
                        sym("hd"),
                        sym("i64"),
                        [sym("call"), "rt_r5_media_ext_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("<"), sym("hd"), 0n],
                      [sym("tailcall"), "rt_b_u8_vec_make", [sym("i64->val"), 0n], [sym("i64->val"), 0n]]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("let"),
                  [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                    [
                      sym("let*"),
                      [
                        [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4n], 0n], 2n, 1n]],
                        [
                          sym("fbm"),
                          sym("i64"),
                          [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4n], [sym("shl"), sym("hm"), 8n]]]
                        ],
                        [
                          sym("hd"),
                          sym("i64"),
                          [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("<"), sym("hd"), 0n],
                        [sym("tailcall"), "rt_b_u8_vec_make", [sym("i64->val"), 0n], [sym("i64->val"), 0n]]
                      ],
                      [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("done"), 0n],
              [
                sym("if"),
                [
                  sym("<"),
                  [
                    sym("call"),
                    "rt_w1r5_media_ext_sw",
                    sym("flt"),
                    sym("bpp"),
                    sym("dp"),
                    sym("rp"),
                    sym("pp"),
                    sym("rb")
                  ],
                  0n
                ],
                [sym("tailcall"), "rt_b_u8_vec_make", [sym("i64->val"), 0n], [sym("i64->val"), 0n]]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** General media-ext dispatcher (routes flt=7 bpp=11 to pal8_rows_ext, else media_row_ext). */
// local
function xaAirRtW1r5MediaExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_media_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), [sym("val->i64"), sym("flt_v")], 56n],
        [sym("=="), [sym("val->i64"), sym("bpp_v")], 88n]
      ],
      [
        sym("tailcall"),
        "rt_w1r5_pal8_rows_ext",
        sym("flt_v"),
        sym("bpp_v"),
        sym("dst"),
        sym("doff_v"),
        sym("raw"),
        sym("roff_v"),
        sym("prev"),
        sym("poff_v"),
        sym("rb_v"),
        sym("affine")
      ]
    ],
    [
      sym("tailcall"),
      "rt_w1r5_media_row_ext",
      sym("flt_v"),
      sym("bpp_v"),
      sym("dst"),
      sym("doff_v"),
      sym("raw"),
      sym("roff_v"),
      sym("prev"),
      sym("poff_v"),
      sym("rb_v"),
      sym("affine")
    ]
  ];
}

/**
 * Portable exact scalar YCbCr<->RGB/RGBA fallback for flt 9 (4:4:4 IJG/VP8), flt 10 (4:2:0 fancy h2v2 IJG),
 * and flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr). Runs on [x0..x1) so AVX2 handles interior and SW handles edges.
 */
// local
function xaAirRtW1r5ColorSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_color_sw",
    [
      [sym("flt"), sym("i64")],
      [sym("bpp"), sym("i64")],
      [sym("dp"), sym("i64")],
      [sym("rp"), sym("i64")],
      [sym("pp"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("x0"), sym("i64")],
      [sym("x1"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("x"), sym("i64"), sym("x0")]],
      [
        sym("if"),
        [sym("=="), sym("flt"), 9n],
        [
          sym("while"),
          [sym("<"), sym("x"), sym("x1")],
          [
            sym("let*"),
            [
              [
                sym("y"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("x")]]
              ],
              [
                sym("u"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("x")]]
              ],
              [
                sym("v"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("rb"), sym("x")]]
                ]
              ],
              [sym("r"), sym("i64"), 0n],
              [sym("g"), sym("i64"), 0n],
              [sym("b"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("bpp"), 5n],
              [
                sym("let"),
                [[sym("ym"), sym("i64"), [sym("shr"), [sym("*"), 19077n, sym("y")], 8n]]],
                [
                  sym("set!"),
                  sym("r"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [
                      sym("sar"),
                      [sym("-"), [sym("+"), sym("ym"), [sym("shr"), [sym("*"), 26149n, sym("v")], 8n]], 14234n],
                      6n
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("g"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [
                      sym("sar"),
                      [
                        sym("+"),
                        [
                          sym("-"),
                          [sym("-"), sym("ym"), [sym("shr"), [sym("*"), 6419n, sym("u")], 8n]],
                          [sym("shr"), [sym("*"), 13320n, sym("v")], 8n]
                        ],
                        8708n
                      ],
                      6n
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("b"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [
                      sym("sar"),
                      [sym("-"), [sym("+"), sym("ym"), [sym("shr"), [sym("*"), 33050n, sym("u")], 8n]], 17685n],
                      6n
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("du"), sym("i64"), [sym("-"), sym("u"), 128n]],
                  [sym("dv"), sym("i64"), [sym("-"), sym("v"), 128n]]
                ],
                [
                  sym("set!"),
                  sym("r"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 91881n, sym("dv")], 32768n], 16n]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("g"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [
                      sym("+"),
                      sym("y"),
                      [
                        sym("sar"),
                        [sym("+"), [sym("+"), [sym("*"), -22554n, sym("du")], [sym("*"), -46802n, sym("dv")]], 32768n],
                        16n
                      ]
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("b"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 116130n, sym("du")], 32768n], 16n]]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("bpp"), 3n],
              [
                sym("let"),
                [[sym("o"), sym("i64"), [sym("*"), sym("x"), 3n]]],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("dp")],
                  sym("o"),
                  [sym("trunc"), sym("i8"), sym("r")]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("dp")],
                  [sym("+"), sym("o"), 1n],
                  [sym("trunc"), sym("i8"), sym("g")]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("dp")],
                  [sym("+"), sym("o"), 2n],
                  [sym("trunc"), sym("i8"), sym("b")]
                ]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("dp")],
                [sym("shl"), sym("x"), 2n],
                [
                  sym("trunc"),
                  sym("i32"),
                  [
                    sym("or"),
                    sym("r"),
                    [sym("or"), [sym("shl"), sym("g"), 8n], [sym("or"), [sym("shl"), sym("b"), 16n], -16777216n]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("x"), [sym("+"), sym("x"), 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("flt"), 10n],
          [
            sym("let"),
            [[sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("rb"), 1n], 1n]]],
            [
              sym("while"),
              [sym("<"), sym("x"), sym("x1")],
              [
                sym("let*"),
                [
                  [
                    sym("y"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("x")]]
                  ],
                  [sym("cx"), sym("i64"), [sym("shr"), sym("x"), 1n]],
                  [sym("odd"), sym("i64"), [sym("and"), sym("x"), 1n]],
                  [
                    sym("nx"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("odd"), 0n],
                      [sym("if"), [sym(">"), sym("cx"), 0n], [sym("-"), sym("cx"), 1n], 0n],
                      [sym("if"), [sym("<"), [sym("+"), sym("cx"), 1n], sym("cw")], [sym("+"), sym("cx"), 1n], sym("cx")]
                    ]
                  ],
                  [
                    sym("cb0"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("cx")]]
                  ],
                  [
                    sym("cb1"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("cw"), sym("cx")]]
                    ]
                  ],
                  [
                    sym("cbn0"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("nx")]]
                  ],
                  [
                    sym("cbn1"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("cw"), sym("nx")]]
                    ]
                  ],
                  [
                    sym("bias"),
                    sym("i64"),
                    [sym("if"), [sym("=="), sym("bpp"), 5n], 8n, [sym("if"), [sym("=="), sym("odd"), 0n], 8n, 7n]]
                  ],
                  [
                    sym("u"),
                    sym("i64"),
                    [
                      sym("shr"),
                      [
                        sym("+"),
                        [
                          sym("+"),
                          [sym("*"), 3n, [sym("+"), [sym("*"), 3n, sym("cb0")], sym("cb1")]],
                          [sym("+"), [sym("*"), 3n, sym("cbn0")], sym("cbn1")]
                        ],
                        sym("bias")
                      ],
                      4n
                    ]
                  ],
                  [
                    sym("cr0"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [
                        sym("load"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("pp")],
                        [sym("+"), [sym("shl"), sym("cw"), 1n], sym("cx")]
                      ]
                    ]
                  ],
                  [
                    sym("cr1"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [
                        sym("load"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("pp")],
                        [sym("+"), [sym("*"), 3n, sym("cw")], sym("cx")]
                      ]
                    ]
                  ],
                  [
                    sym("crn0"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [
                        sym("load"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("pp")],
                        [sym("+"), [sym("shl"), sym("cw"), 1n], sym("nx")]
                      ]
                    ]
                  ],
                  [
                    sym("crn1"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [
                        sym("load"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("pp")],
                        [sym("+"), [sym("*"), 3n, sym("cw")], sym("nx")]
                      ]
                    ]
                  ],
                  [
                    sym("v"),
                    sym("i64"),
                    [
                      sym("shr"),
                      [
                        sym("+"),
                        [
                          sym("+"),
                          [sym("*"), 3n, [sym("+"), [sym("*"), 3n, sym("cr0")], sym("cr1")]],
                          [sym("+"), [sym("*"), 3n, sym("crn0")], sym("crn1")]
                        ],
                        sym("bias")
                      ],
                      4n
                    ]
                  ],
                  [sym("du"), sym("i64"), [sym("-"), sym("u"), 128n]],
                  [sym("dv"), sym("i64"), [sym("-"), sym("v"), 128n]],
                  [sym("r"), sym("i64"), 0n],
                  [sym("g"), sym("i64"), 0n],
                  [sym("b"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("bpp"), 5n],
                  [
                    sym("let"),
                    [[sym("y0"), sym("i64"), [sym("shr"), [sym("*"), sym("y"), 19077n], 8n]]],
                    [
                      sym("set!"),
                      sym("r"),
                      [
                        sym("call"),
                        "rt_w1r5_clamp255",
                        [
                          sym("sar"),
                          [sym("+"), [sym("+"), sym("y0"), [sym("shr"), [sym("*"), sym("v"), 26149n], 8n]], -14234n],
                          6n
                        ]
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("g"),
                      [
                        sym("call"),
                        "rt_w1r5_clamp255",
                        [
                          sym("sar"),
                          [
                            sym("+"),
                            [
                              sym("-"),
                              [sym("-"), sym("y0"), [sym("shr"), [sym("*"), sym("u"), 6419n], 8n]],
                              [sym("shr"), [sym("*"), sym("v"), 13320n], 8n]
                            ],
                            8708n
                          ],
                          6n
                        ]
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("b"),
                      [
                        sym("call"),
                        "rt_w1r5_clamp255",
                        [
                          sym("sar"),
                          [sym("+"), [sym("+"), sym("y0"), [sym("shr"), [sym("*"), sym("u"), 33050n], 8n]], -17685n],
                          6n
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("set!"),
                      sym("r"),
                      [
                        sym("call"),
                        "rt_w1r5_clamp255",
                        [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 91881n, sym("dv")], 32768n], 16n]]
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("g"),
                      [
                        sym("call"),
                        "rt_w1r5_clamp255",
                        [
                          sym("+"),
                          sym("y"),
                          [
                            sym("sar"),
                            [sym("+"), [sym("+"), [sym("*"), -22554n, sym("du")], [sym("*"), -46802n, sym("dv")]], 32768n],
                            16n
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("b"),
                      [
                        sym("call"),
                        "rt_w1r5_clamp255",
                        [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 116130n, sym("du")], 32768n], 16n]]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("bpp"), 3n],
                  [
                    sym("let"),
                    [[sym("o"), sym("i64"), [sym("*"), sym("x"), 3n]]],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("dp")],
                      sym("o"),
                      [sym("trunc"), sym("i8"), sym("r")]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("dp")],
                      [sym("+"), sym("o"), 1n],
                      [sym("trunc"), sym("i8"), sym("g")]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("dp")],
                      [sym("+"), sym("o"), 2n],
                      [sym("trunc"), sym("i8"), sym("b")]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("dp")],
                    [sym("shl"), sym("x"), 2n],
                    [
                      sym("trunc"),
                      sym("i32"),
                      [
                        sym("or"),
                        sym("r"),
                        [sym("or"), [sym("shl"), sym("g"), 8n], [sym("or"), [sym("shl"), sym("b"), 16n], -16777216n]]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("x"), [sym("+"), sym("x"), 1n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("flt"), 11n],
            [
              sym("let*"),
              [
                [sym("w2"), sym("i64"), [sym("shr"), sym("rb"), 1n]],
                [sym("cx"), sym("i64"), [sym("shr"), sym("x0"), 1n]]
              ],
              [
                sym("while"),
                [sym("<"), sym("cx"), sym("w2")],
                [
                  sym("let*"),
                  [
                    [sym("px"), sym("i64"), [sym("shl"), sym("cx"), 1n]],
                    [sym("p0"), sym("i64"), [sym("*"), sym("px"), 3n]],
                    [
                      sym("r00"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("p0")]]
                    ],
                    [
                      sym("g00"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 1n]]
                      ]
                    ],
                    [
                      sym("b00"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 2n]]
                      ]
                    ],
                    [
                      sym("r01"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 3n]]
                      ]
                    ],
                    [
                      sym("g01"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 4n]]
                      ]
                    ],
                    [
                      sym("b01"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 5n]]
                      ]
                    ],
                    [
                      sym("r10"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("p0")]]
                    ],
                    [
                      sym("g10"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 1n]]
                      ]
                    ],
                    [
                      sym("b10"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 2n]]
                      ]
                    ],
                    [
                      sym("r11"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 3n]]
                      ]
                    ],
                    [
                      sym("g11"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 4n]]
                      ]
                    ],
                    [
                      sym("b11"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 5n]]
                      ]
                    ],
                    [
                      sym("cb00"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), -11059n, sym("r00")], [sym("*"), -21709n, sym("g00")]],
                            [sym("shl"), sym("b00"), 15n]
                          ],
                          8421375n
                        ],
                        16n
                      ]
                    ],
                    [
                      sym("cb01"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), -11059n, sym("r01")], [sym("*"), -21709n, sym("g01")]],
                            [sym("shl"), sym("b01"), 15n]
                          ],
                          8421375n
                        ],
                        16n
                      ]
                    ],
                    [
                      sym("cb10"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), -11059n, sym("r10")], [sym("*"), -21709n, sym("g10")]],
                            [sym("shl"), sym("b10"), 15n]
                          ],
                          8421375n
                        ],
                        16n
                      ]
                    ],
                    [
                      sym("cb11"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), -11059n, sym("r11")], [sym("*"), -21709n, sym("g11")]],
                            [sym("shl"), sym("b11"), 15n]
                          ],
                          8421375n
                        ],
                        16n
                      ]
                    ],
                    [
                      sym("cr00"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("shl"), sym("r00"), 15n], [sym("*"), -27439n, sym("g00")]],
                            [sym("*"), -5329n, sym("b00")]
                          ],
                          8421375n
                        ],
                        16n
                      ]
                    ],
                    [
                      sym("cr01"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("shl"), sym("r01"), 15n], [sym("*"), -27439n, sym("g01")]],
                            [sym("*"), -5329n, sym("b01")]
                          ],
                          8421375n
                        ],
                        16n
                      ]
                    ],
                    [
                      sym("cr10"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("shl"), sym("r10"), 15n], [sym("*"), -27439n, sym("g10")]],
                            [sym("*"), -5329n, sym("b10")]
                          ],
                          8421375n
                        ],
                        16n
                      ]
                    ],
                    [
                      sym("cr11"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("shl"), sym("r11"), 15n], [sym("*"), -27439n, sym("g11")]],
                            [sym("*"), -5329n, sym("b11")]
                          ],
                          8421375n
                        ],
                        16n
                      ]
                    ],
                    [sym("bias"), sym("i64"), [sym("+"), 1n, [sym("and"), sym("cx"), 1n]]]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("dp")],
                    sym("px"),
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), 19595n, sym("r00")], [sym("*"), 38470n, sym("g00")]],
                            [sym("*"), 7471n, sym("b00")]
                          ],
                          32768n
                        ],
                        16n
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("dp")],
                    [sym("+"), sym("px"), 1n],
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), 19595n, sym("r01")], [sym("*"), 38470n, sym("g01")]],
                            [sym("*"), 7471n, sym("b01")]
                          ],
                          32768n
                        ],
                        16n
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("dp")],
                    [sym("+"), sym("rb"), sym("px")],
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), 19595n, sym("r10")], [sym("*"), 38470n, sym("g10")]],
                            [sym("*"), 7471n, sym("b10")]
                          ],
                          32768n
                        ],
                        16n
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("dp")],
                    [sym("+"), [sym("+"), sym("rb"), sym("px")], 1n],
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), 19595n, sym("r11")], [sym("*"), 38470n, sym("g11")]],
                            [sym("*"), 7471n, sym("b11")]
                          ],
                          32768n
                        ],
                        16n
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("dp")],
                    [sym("+"), [sym("shl"), sym("rb"), 1n], sym("cx")],
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [sym("+"), [sym("+"), sym("cb00"), sym("cb01")], [sym("+"), sym("cb10"), sym("cb11")]],
                          sym("bias")
                        ],
                        2n
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("dp")],
                    [sym("+"), [sym("+"), [sym("shl"), sym("rb"), 1n], sym("w2")], sym("cx")],
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [sym("+"), [sym("+"), sym("cr00"), sym("cr01")], [sym("+"), sym("cr10"), sym("cr11")]],
                          sym("bias")
                        ],
                        2n
                      ]
                    ]
                  ],
                  [sym("set!"), sym("cx"), [sym("+"), sym("cx"), 1n]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("rb"), 1n], 1n],
                [
                  sym("let*"),
                  [
                    [sym("lx"), sym("i64"), [sym("-"), sym("rb"), 1n]],
                    [sym("p0"), sym("i64"), [sym("*"), sym("lx"), 3n]],
                    [
                      sym("r0"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], sym("p0")]]
                    ],
                    [
                      sym("g0"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 1n]]
                      ]
                    ],
                    [
                      sym("b0"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], [sym("+"), sym("p0"), 2n]]
                      ]
                    ],
                    [
                      sym("r1"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], sym("p0")]]
                    ],
                    [
                      sym("g1"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 1n]]
                      ]
                    ],
                    [
                      sym("b1"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("p0"), 2n]]
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("dp")],
                    sym("lx"),
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), 19595n, sym("r0")], [sym("*"), 38470n, sym("g0")]],
                            [sym("*"), 7471n, sym("b0")]
                          ],
                          32768n
                        ],
                        16n
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("dp")],
                    [sym("+"), sym("rb"), sym("lx")],
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("shr"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("+"), [sym("*"), 19595n, sym("r1")], [sym("*"), 38470n, sym("g1")]],
                            [sym("*"), 7471n, sym("b1")]
                          ],
                          32768n
                        ],
                        16n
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

/** Portable 4:2:0 fancy RGB24 fallback for direct-strip pointers (cb0, cb1, cr0, cr1) over x in [x0 .. x1). */
// local
function xaAirRtW1r5Color420DirSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_color420_dir_sw",
    [
      [sym("dp"), sym("i64")],
      [sym("yp"), sym("i64")],
      [sym("cb0p"), sym("i64")],
      [sym("cb1p"), sym("i64")],
      [sym("cr0p"), sym("i64")],
      [sym("cr1p"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("x0"), sym("i64")],
      [sym("x1"), sym("i64")]
    ],
    sym("->"),
    null,
    [
      sym("let"),
      [
        [sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("rb"), 1n], 1n]],
        [sym("x"), sym("i64"), sym("x0")]
      ],
      [
        sym("while"),
        [sym("<"), sym("x"), sym("x1")],
        [
          sym("let*"),
          [
            [
              sym("y"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("yp")], sym("x")]]
            ],
            [sym("cx"), sym("i64"), [sym("shr"), sym("x"), 1n]],
            [
              sym("nx"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("x"), 1n], 0n],
                [sym("if"), [sym(">"), sym("cx"), 0n], [sym("-"), sym("cx"), 1n], 0n],
                [
                  sym("if"),
                  [sym("<"), [sym("+"), sym("cx"), 1n], sym("cw")],
                  [sym("+"), sym("cx"), 1n],
                  [sym("-"), sym("cw"), 1n]
                ]
              ]
            ],
            [sym("bias"), sym("i64"), [sym("if"), [sym("=="), [sym("and"), sym("x"), 1n], 0n], 8n, 7n]],
            [
              sym("cb_c"),
              sym("i64"),
              [
                sym("+"),
                [
                  sym("*"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cb0p")], sym("cx")]],
                  3n
                ],
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cb1p")], sym("cx")]]
              ]
            ],
            [
              sym("cb_n"),
              sym("i64"),
              [
                sym("+"),
                [
                  sym("*"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cb0p")], sym("nx")]],
                  3n
                ],
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cb1p")], sym("nx")]]
              ]
            ],
            [
              sym("cb"),
              sym("i64"),
              [
                sym("-"),
                [sym("shr"), [sym("+"), [sym("+"), [sym("*"), sym("cb_c"), 3n], sym("cb_n")], sym("bias")], 4n],
                128n
              ]
            ],
            [
              sym("cr_c"),
              sym("i64"),
              [
                sym("+"),
                [
                  sym("*"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cr0p")], sym("cx")]],
                  3n
                ],
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cr1p")], sym("cx")]]
              ]
            ],
            [
              sym("cr_n"),
              sym("i64"),
              [
                sym("+"),
                [
                  sym("*"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cr0p")], sym("nx")]],
                  3n
                ],
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cr1p")], sym("nx")]]
              ]
            ],
            [
              sym("cr"),
              sym("i64"),
              [
                sym("-"),
                [sym("shr"), [sym("+"), [sym("+"), [sym("*"), sym("cr_c"), 3n], sym("cr_n")], sym("bias")], 4n],
                128n
              ]
            ],
            [
              sym("r"),
              sym("i64"),
              [
                sym("call"),
                "rt_w1r5_clamp255",
                [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 91881n, sym("cr")], 32768n], 16n]]
              ]
            ],
            [
              sym("g"),
              sym("i64"),
              [
                sym("call"),
                "rt_w1r5_clamp255",
                [
                  sym("+"),
                  sym("y"),
                  [
                    sym("sar"),
                    [sym("+"), [sym("+"), [sym("*"), -22554n, sym("cb")], [sym("*"), -46802n, sym("cr")]], 32768n],
                    16n
                  ]
                ]
              ]
            ],
            [
              sym("b"),
              sym("i64"),
              [
                sym("call"),
                "rt_w1r5_clamp255",
                [sym("+"), sym("y"), [sym("sar"), [sym("+"), [sym("*"), 116130n, sym("cb")], 32768n], 16n]]
              ]
            ],
            [sym("do"), sym("i64"), [sym("*"), sym("x"), 3n]]
          ],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), sym("dp")],
            sym("do"),
            [sym("trunc"), sym("i8"), sym("r")]
          ],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), sym("dp")],
            [sym("+"), sym("do"), 1n],
            [sym("trunc"), sym("i8"), sym("g")]
          ],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), sym("dp")],
            [sym("+"), sym("do"), 2n],
            [sym("trunc"), sym("i8"), sym("b")]
          ],
          [sym("set!"), sym("x"), [sym("+"), sym("x"), 1n]]
        ]
      ]
    ],
    [sym("ret")]
  ];
}

/** Portable SW helper for direct-strip VP8 fancy/nearest YUV420->RGBA8 (edge pixels x=0..1 and x=d2+2..rb-1, or full row on SW). */
// local
function xaAirRtW1r5Vp8FancyDirSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8_fancy_dir_sw",
    [
      [sym("dp"), sym("i64")],
      [sym("yp"), sym("i64")],
      [sym("u0p"), sym("i64")],
      [sym("u1p"), sym("i64")],
      [sym("v0p"), sym("i64")],
      [sym("v1p"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("x0"), sym("i64")],
      [sym("x1"), sym("i64")],
      [sym("nf"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("rb"), 1n], 1n]],
        [sym("x"), sym("i64"), sym("x0")]
      ],
      [
        sym("while"),
        [sym("<"), sym("x"), sym("x1")],
        [
          sym("let*"),
          [
            [
              sym("y"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("yp")], sym("x")]]
            ],
            [sym("cx"), sym("i64"), [sym("shr"), sym("x"), 1n]],
            [
              sym("u0"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("u0p")], sym("cx")]]
            ],
            [
              sym("v0"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("v0p")], sym("cx")]]
            ],
            [sym("u"), sym("i64"), sym("u0")],
            [sym("v"), sym("i64"), sym("v0")]
          ],
          [
            sym("if"),
            [sym("=="), sym("nf"), 0n],
            [
              sym("let*"),
              [
                [sym("odd"), sym("i64"), [sym("and"), sym("x"), 1n]],
                [
                  sym("nx"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("odd"), 0n],
                    [sym("if"), [sym(">"), sym("cx"), 0n], [sym("-"), sym("cx"), 1n], 0n],
                    [sym("if"), [sym("<"), [sym("+"), sym("cx"), 1n], sym("cw")], [sym("+"), sym("cx"), 1n], sym("cx")]
                  ]
                ],
                [
                  sym("u1"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("u1p")], sym("cx")]]
                ],
                [
                  sym("un0"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("u0p")], sym("nx")]]
                ],
                [
                  sym("un1"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("u1p")], sym("nx")]]
                ],
                [
                  sym("v1"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("v1p")], sym("cx")]]
                ],
                [
                  sym("vn0"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("v0p")], sym("nx")]]
                ],
                [
                  sym("vn1"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("v1p")], sym("nx")]]
                ]
              ],
              [
                sym("set!"),
                sym("u"),
                [
                  sym("shr"),
                  [
                    sym("+"),
                    [
                      sym("+"),
                      [sym("*"), 3n, [sym("+"), [sym("*"), 3n, sym("u0")], sym("u1")]],
                      [sym("+"), [sym("*"), 3n, sym("un0")], sym("un1")]
                    ],
                    8n
                  ],
                  4n
                ]
              ],
              [
                sym("set!"),
                sym("v"),
                [
                  sym("shr"),
                  [
                    sym("+"),
                    [
                      sym("+"),
                      [sym("*"), 3n, [sym("+"), [sym("*"), 3n, sym("v0")], sym("v1")]],
                      [sym("+"), [sym("*"), 3n, sym("vn0")], sym("vn1")]
                    ],
                    8n
                  ],
                  4n
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("ym"), sym("i64"), [sym("shr"), [sym("*"), sym("y"), 19077n], 8n]],
              [
                sym("r"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1r5_clamp255",
                  [
                    sym("sar"),
                    [sym("+"), [sym("+"), sym("ym"), [sym("shr"), [sym("*"), sym("v"), 26149n], 8n]], -14234n],
                    6n
                  ]
                ]
              ],
              [
                sym("g"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1r5_clamp255",
                  [
                    sym("sar"),
                    [
                      sym("+"),
                      [
                        sym("-"),
                        [sym("-"), sym("ym"), [sym("shr"), [sym("*"), sym("u"), 6419n], 8n]],
                        [sym("shr"), [sym("*"), sym("v"), 13320n], 8n]
                      ],
                      8708n
                    ],
                    6n
                  ]
                ]
              ],
              [
                sym("b"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1r5_clamp255",
                  [
                    sym("sar"),
                    [sym("+"), [sym("+"), sym("ym"), [sym("shr"), [sym("*"), sym("u"), 33050n], 8n]], -17685n],
                    6n
                  ]
                ]
              ],
              [sym("do"), sym("i64"), [sym("shl"), sym("x"), 2n]]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              sym("do"),
              [sym("trunc"), sym("i8"), sym("r")]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              [sym("+"), sym("do"), 1n],
              [sym("trunc"), sym("i8"), sym("g")]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              [sym("+"), sym("do"), 2n],
              [sym("trunc"), sym("i8"), sym("b")]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              [sym("+"), sym("do"), 3n],
              [sym("trunc"), sym("i8"), 255n]
            ]
          ],
          [sym("set!"), sym("x"), [sym("+"), sym("x"), 1n]]
        ]
      ]
    ],
    [sym("ret")]
  ];
}

/**
 * Direct 16-row VP8 fancy/nearest YUV420->RGBA8 strip helper (flt=10 bpp=15): 68 calls vs 5,400 calls/frame!
 * roff = (y_st << 24) | (no_fancy << 18) | (has_top << 17) | (has_next << 16) | (rend << 8) | slot_idx; prev = 20*uv_st; poff = uv_st.
 */
// local
function xaAirRtW1r5Vp8FancyStripRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8_fancy_strip",
    [
      [sym("dst"), sym("val")],
      [sym("doff"), sym("i64")],
      [sym("raw"), sym("val")],
      [sym("roff"), sym("i64")],
      [sym("prev"), sym("val")],
      [sym("poff"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]],
        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
        [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
        [sym("slot"), sym("i64"), [sym("and"), sym("roff"), 255n]],
        [sym("rend"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 8n], 255n]],
        [sym("hnext"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 16n], 1n]],
        [sym("htop"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 17n], 1n]],
        [sym("nf"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 18n], 1n]],
        [sym("yst"), sym("i64"), [sym("shr"), sym("roff"), 24n]],
        [sym("uvst"), sym("i64"), sym("poff")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<"), sym("rb"), 1n],
          [sym(">"), sym("rb"), 16384n],
          [sym("<"), sym("yst"), sym("rb")],
          [sym(">"), sym("yst"), 32768n],
          [sym("<"), sym("uvst"), [sym("shr"), [sym("+"), sym("rb"), 1n], 1n]],
          [sym(">"), sym("uvst"), 16384n],
          [sym("<"), sym("slot"), 0n],
          [sym(">"), sym("slot"), 1n],
          [sym("<"), sym("rend"), 1n],
          [sym(">"), sym("rend"), 16n],
          [sym("u>"), sym("doff"), sym("dlen")],
          [
            sym("u>"),
            [sym("*"), sym("rend"), [sym("shl"), sym("rb"), 2n]],
            [sym("-"), sym("dlen"), sym("doff")]
          ],
          [
            sym("u>"),
            [sym("*"), [sym("+"), [sym("shl"), sym("slot"), 4n], sym("rend")], sym("yst")],
            sym("rlen")
          ],
          [sym("u>"), [sym("*"), 20n, sym("uvst")], sym("plen")]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("if"),
        [sym("=="), sym("sb"), 2n],
        [
          sym("call-void"),
          "rt_w1d_sb_charge",
          [sym("+"), 1n, [sym("shr"), [sym("*"), sym("rend"), sym("rb")], 4n]]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("in_p"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("affine"), 0n],
                [sym("!="), sym("sb"), 2n],
                [sym("!="), sym("dw"), sym("rw")],
                [sym("!="), sym("dw"), sym("pw")],
                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
              ],
              1n,
              0n
            ]
          ],
          [
            sym("out"),
            sym("val"),
            [
              sym("if"),
              [sym("!="), sym("in_p"), 0n],
              sym("dst"),
              [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
            ]
          ],
          [sym("dp_b"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
          [
            sym("yp_b"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("val->i64"), sym("raw")], 11n],
              [sym("*"), [sym("shl"), sym("slot"), 4n], sym("yst")]
            ]
          ],
          [sym("uv_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]],
          [sym("v_off"), sym("i64"), [sym("*"), 10n, sym("uvst")]],
          [sym("use_avx"), sym("i64"), 0n],
          [sym("r"), sym("i64"), 0n]
        ],
        [
          sym("impl"),
          [sym("wasm32"), [sym("progn")]],
          [sym("windows"), [sym("progn")]],
          [
            sym("aarch64"),
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
              [sym("set!"), sym("use_avx"), 1n]
            ]
          ],
          [
            sym("portable"),
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
              [sym("set!"), sym("use_avx"), 1n]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("r"), sym("rend")],
          [
            sym("let*"),
            [
              [
                sym("dp_r"),
                sym("i64"),
                [sym("+"), sym("dp_b"), [sym("*"), sym("r"), [sym("shl"), sym("rb"), 2n]]]
              ],
              [sym("yp_r"), sym("i64"), [sym("+"), sym("yp_b"), [sym("*"), sym("r"), sym("yst")]]],
              [sym("cy"), sym("i64"), [sym("shr"), sym("r"), 1n]],
              [
                sym("u0p"),
                sym("i64"),
                [sym("+"), sym("uv_b"), [sym("*"), [sym("+"), 1n, sym("cy")], sym("uvst")]]
              ],
              [
                sym("dmode"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("nf"), 0n],
                  3n,
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("r"), 1n], 0n],
                    [sym("if"), [sym("or"), [sym(">"), sym("r"), 0n], [sym("!="), sym("htop"), 0n]], 2n, 0n],
                    [
                      sym("if"),
                      [sym("or"), [sym("<"), [sym("+"), sym("r"), 1n], sym("rend")], [sym("!="), sym("hnext"), 0n]],
                      1n,
                      0n
                    ]
                  ]
                ]
              ],
              [
                sym("u1p"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("dmode"), 1n],
                  [sym("+"), sym("u0p"), sym("uvst")],
                  [sym("if"), [sym("=="), sym("dmode"), 2n], [sym("-"), sym("u0p"), sym("uvst")], sym("u0p")]
                ]
              ],
              [sym("v0p"), sym("i64"), [sym("+"), sym("u0p"), sym("v_off")]],
              [sym("v1p"), sym("i64"), [sym("+"), sym("u1p"), sym("v_off")]],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("use_avx"), 1n],
              [
                sym("impl"),
                [sym("wasm32"), [sym("progn")]],
                [sym("windows"), [sym("progn")]],
                [
                  sym("aarch64"),
                  [
                    sym("let*"),
                    [
                      [
                        sym("fbm"),
                        sym("i64"),
                        [
                          sym("or"),
                          10n,
                          [
                            sym("or"),
                            [sym("shl"), 15n, 4n],
                            [sym("or"), 512n, [sym("or"), [sym("shl"), sym("dmode"), 12n], [sym("shl"), sym("uvst"), 16n]]]
                          ]
                        ]
                      ],
                      [
                        sym("hd"),
                        sym("i64"),
                        [sym("call"), "rt_r5_color_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("u0p"), sym("rb")]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ],
                [
                  sym("portable"),
                  [
                    sym("let*"),
                    [
                      [
                        sym("fbm"),
                        sym("i64"),
                        [
                          sym("or"),
                          10n,
                          [
                            sym("or"),
                            [sym("shl"), 15n, 4n],
                            [sym("or"), 512n, [sym("or"), [sym("shl"), sym("dmode"), 12n], [sym("shl"), sym("uvst"), 16n]]]
                          ]
                        ]
                      ],
                      [
                        sym("hd"),
                        sym("i64"),
                        [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("u0p"), sym("rb")]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("done"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("d2"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym(">"), [sym("+"), sym("done"), 2n], sym("rb")],
                      [sym("-"), sym("rb"), 2n],
                      sym("done")
                    ]
                  ]
                ],
                [
                  sym("call-void"),
                  "rt_w1r5_vp8_fancy_dir_sw",
                  sym("dp_r"),
                  sym("yp_r"),
                  sym("u0p"),
                  sym("u1p"),
                  sym("v0p"),
                  sym("v1p"),
                  sym("rb"),
                  0n,
                  2n,
                  sym("nf")
                ],
                [
                  sym("if"),
                  [sym("<"), [sym("+"), sym("d2"), 2n], sym("rb")],
                  [
                    sym("call-void"),
                    "rt_w1r5_vp8_fancy_dir_sw",
                    sym("dp_r"),
                    sym("yp_r"),
                    sym("u0p"),
                    sym("u1p"),
                    sym("v0p"),
                    sym("v1p"),
                    sym("rb"),
                    [sym("+"), sym("d2"), 2n],
                    sym("rb"),
                    sym("nf")
                  ]
                ]
              ],
              [
                sym("call-void"),
                "rt_w1r5_vp8_fancy_dir_sw",
                sym("dp_r"),
                sym("yp_r"),
                sym("u0p"),
                sym("u1p"),
                sym("v0p"),
                sym("v1p"),
                sym("rb"),
                0n,
                sym("rb"),
                sym("nf")
              ]
            ]
          ],
          [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
        ],
        [sym("ret"), sym("out")]
      ]
    ]
  ];
}

/** Direct 16-row 4:2:0 strip YCbCr->RGB24 helper (flt=10 bpp=11): ZERO pack-420-cpack copy! */
// local
function xaAirRtW1r5ColorStrip420Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_color_strip420",
    [
      [sym("dst"), sym("val")],
      [sym("doff"), sym("i64")],
      [sym("raw"), sym("val")],
      [sym("roff"), sym("i64")],
      [sym("prev"), sym("val")],
      [sym("poff"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]],
        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
        [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
        [sym("r0"), sym("i64"), [sym("and"), sym("roff"), 255n]],
        [sym("r1"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 8n], 255n]],
        [sym("hprev"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 16n], 1n]],
        [sym("pw_s"), sym("i64"), [sym("shr"), sym("roff"), 24n]],
        [sym("cw_s"), sym("i64"), sym("poff")],
        [sym("nr"), sym("i64"), [sym("-"), sym("r1"), sym("r0")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<"), sym("rb"), 1n],
          [sym(">"), sym("rb"), 65536n],
          [sym("<"), sym("pw_s"), sym("rb")],
          [sym(">"), sym("pw_s"), 65536n],
          [sym("<"), sym("cw_s"), [sym("shr"), [sym("+"), sym("rb"), 1n], 1n]],
          [sym(">"), sym("cw_s"), 32768n],
          [sym("<"), sym("r0"), 0n],
          [sym(">"), sym("r1"), 16n],
          [sym("<"), sym("nr"), 0n],
          [sym("u>"), sym("doff"), sym("dlen")],
          [sym("u>"), [sym("*"), sym("nr"), [sym("*"), sym("rb"), 3n]], [sym("-"), sym("dlen"), sym("doff")]],
          [sym("u>"), [sym("+"), [sym("shl"), sym("pw_s"), 4n], [sym("shl"), sym("cw_s"), 4n]], sym("rlen")],
          [
            sym("and"),
            [sym("!="), sym("hprev"), 0n],
            [sym("u>"), [sym("+"), sym("pw_s"), [sym("shl"), sym("cw_s"), 1n]], sym("plen")]
          ]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [sym("if"), [sym("=="), sym("nr"), 0n], [sym("ret"), sym("dst")]],
      [
        sym("if"),
        [sym("=="), sym("sb"), 2n],
        [
          sym("call-void"),
          "rt_w1d_sb_charge",
          [sym("+"), 1n, [sym("shr"), [sym("*"), sym("nr"), sym("rb")], 4n]]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("in_p"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("affine"), 0n],
                [sym("!="), sym("sb"), 2n],
                [sym("!="), sym("dw"), sym("rw")],
                [sym("!="), sym("dw"), sym("pw")],
                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
              ],
              1n,
              0n
            ]
          ],
          [
            sym("out"),
            sym("val"),
            [
              sym("if"),
              [sym("!="), sym("in_p"), 0n],
              sym("dst"),
              [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
            ]
          ],
          [sym("dp_b"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
          [sym("rp_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 11n]],
          [sym("cb_b"), sym("i64"), [sym("+"), sym("rp_b"), [sym("shl"), sym("pw_s"), 4n]]],
          [sym("cr_b"), sym("i64"), [sym("+"), sym("cb_b"), [sym("shl"), sym("cw_s"), 3n]]],
          [sym("pp_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]],
          [sym("use_avx"), sym("i64"), 0n],
          [sym("r"), sym("i64"), sym("r0")]
        ],
        [
          sym("impl"),
          [sym("wasm32"), [sym("progn")]],
          [sym("windows"), [sym("progn")]],
          [
            sym("aarch64"),
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
              [sym("set!"), sym("use_avx"), 1n]
            ]
          ],
          [
            sym("portable"),
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
              [sym("set!"), sym("use_avx"), 1n]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("r"), sym("r1")],
          [
            sym("let*"),
            [
              [
                sym("dp_r"),
                sym("i64"),
                [sym("+"), sym("dp_b"), [sym("*"), [sym("-"), sym("r"), sym("r0")], [sym("*"), sym("rb"), 3n]]]
              ],
              [sym("yp_r"), sym("i64"), [sym("+"), sym("rp_b"), [sym("*"), sym("r"), sym("pw_s")]]],
              [sym("cy"), sym("i64"), [sym("shr"), sym("r"), 1n]],
              [sym("cb0p"), sym("i64"), [sym("+"), sym("cb_b"), [sym("*"), sym("cy"), sym("cw_s")]]],
              [sym("cr0p"), sym("i64"), [sym("+"), sym("cr_b"), [sym("*"), sym("cy"), sym("cw_s")]]],
              [
                sym("is_r0p"),
                sym("i64"),
                [sym("if"), [sym("and"), [sym("=="), sym("r"), 0n], [sym("!="), sym("hprev"), 0n]], 1n, 0n]
              ],
              [
                sym("dmode"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("is_r0p"), 0n],
                  3n,
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("r"), 1n], 0n],
                    [sym("if"), [sym(">"), sym("r"), 0n], 2n, 0n],
                    [sym("if"), [sym("<"), [sym("+"), sym("r"), 1n], sym("r1")], 1n, 0n]
                  ]
                ]
              ],
              [
                sym("cb1p"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("is_r0p"), 1n],
                  [sym("+"), sym("pp_b"), sym("pw_s")],
                  [
                    sym("if"),
                    [sym("=="), sym("dmode"), 1n],
                    [sym("+"), sym("cb0p"), sym("cw_s")],
                    [sym("if"), [sym("=="), sym("dmode"), 2n], [sym("-"), sym("cb0p"), sym("cw_s")], sym("cb0p")]
                  ]
                ]
              ],
              [
                sym("cr1p"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("is_r0p"), 1n],
                  [sym("+"), [sym("+"), sym("pp_b"), sym("pw_s")], sym("cw_s")],
                  [
                    sym("if"),
                    [sym("=="), sym("dmode"), 1n],
                    [sym("+"), sym("cr0p"), sym("cw_s")],
                    [sym("if"), [sym("=="), sym("dmode"), 2n], [sym("-"), sym("cr0p"), sym("cw_s")], sym("cr0p")]
                  ]
                ]
              ],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("use_avx"), 1n], [sym("<"), sym("dmode"), 3n]],
              [
                sym("impl"),
                [sym("wasm32"), [sym("progn")]],
                [sym("windows"), [sym("progn")]],
                [
                  sym("aarch64"),
                  [
                    sym("let*"),
                    [
                      [
                        sym("fbm"),
                        sym("i64"),
                        [
                          sym("or"),
                          10n,
                          [
                            sym("or"),
                            [sym("shl"), 11n, 4n],
                            [sym("or"), 512n, [sym("or"), [sym("shl"), sym("dmode"), 12n], [sym("shl"), sym("cw_s"), 16n]]]
                          ]
                        ]
                      ],
                      [
                        sym("hd"),
                        sym("i64"),
                        [sym("call"), "rt_r5_color_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("cb0p"), sym("rb")]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ],
                [
                  sym("portable"),
                  [
                    sym("let*"),
                    [
                      [
                        sym("fbm"),
                        sym("i64"),
                        [
                          sym("or"),
                          10n,
                          [
                            sym("or"),
                            [sym("shl"), 11n, 4n],
                            [sym("or"), 512n, [sym("or"), [sym("shl"), sym("dmode"), 12n], [sym("shl"), sym("cw_s"), 16n]]]
                          ]
                        ]
                      ],
                      [
                        sym("hd"),
                        sym("i64"),
                        [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("cb0p"), sym("rb")]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("done"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("d2"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym(">"), [sym("+"), sym("done"), 2n], sym("rb")],
                      [sym("-"), sym("rb"), 2n],
                      sym("done")
                    ]
                  ]
                ],
                [
                  sym("call-void"),
                  "rt_w1r5_color420_dir_sw",
                  sym("dp_r"),
                  sym("yp_r"),
                  sym("cb0p"),
                  sym("cb1p"),
                  sym("cr0p"),
                  sym("cr1p"),
                  sym("rb"),
                  0n,
                  2n
                ],
                [
                  sym("if"),
                  [sym("<"), [sym("+"), sym("d2"), 2n], sym("rb")],
                  [
                    sym("call-void"),
                    "rt_w1r5_color420_dir_sw",
                    sym("dp_r"),
                    sym("yp_r"),
                    sym("cb0p"),
                    sym("cb1p"),
                    sym("cr0p"),
                    sym("cr1p"),
                    sym("rb"),
                    [sym("+"), sym("d2"), 2n],
                    sym("rb")
                  ]
                ]
              ],
              [
                sym("call-void"),
                "rt_w1r5_color420_dir_sw",
                sym("dp_r"),
                sym("yp_r"),
                sym("cb0p"),
                sym("cb1p"),
                sym("cr0p"),
                sym("cr1p"),
                sym("rb"),
                0n,
                sym("rb")
              ]
            ]
          ],
          [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
        ],
        [sym("ret"), sym("out")]
      ]
    ]
  ];
}

/** Direct 16-row RGB24->Y420 strip helper (flt=11 bpp=11): ZERO temp alloc, ZERO u8-vec-copy! */
// local
function xaAirRtW1r5ColorStripRgb420Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_color_strip_rgb420",
    [
      [sym("dst"), sym("val")],
      [sym("pw_s"), sym("i64")],
      [sym("raw"), sym("val")],
      [sym("roff"), sym("i64")],
      [sym("row_b"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
        [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<"), sym("rb"), 8n],
          [sym(">"), sym("rb"), 65536n],
          [sym("!="), [sym("and"), sym("rb"), 7n], 0n],
          [sym("!="), sym("pw_s"), sym("rb")],
          [sym("<"), sym("row_b"), [sym("*"), sym("rb"), 3n]],
          [sym(">"), sym("row_b"), 262144n],
          [sym("u>"), [sym("*"), sym("pw_s"), 24n], sym("dlen")],
          [sym("u>"), sym("roff"), sym("rlen")],
          [sym("u>"), [sym("*"), 16n, sym("row_b")], [sym("-"), sym("rlen"), sym("roff")]]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("if"),
        [sym("=="), sym("sb"), 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), [sym("*"), 16n, sym("rb")], 4n]]]
      ],
      [
        sym("let*"),
        [
          [
            sym("in_p"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("affine"), 0n],
                [sym("!="), sym("sb"), 2n],
                [sym("!="), sym("dw"), sym("rw")],
                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
              ],
              1n,
              0n
            ]
          ],
          [
            sym("out"),
            sym("val"),
            [
              sym("if"),
              [sym("!="), sym("in_p"), 0n],
              sym("dst"),
              [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
            ]
          ],
          [sym("dp_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
          [sym("rp_b"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11n], sym("roff")]],
          [sym("cw_s"), sym("i64"), [sym("shr"), sym("pw_s"), 1n]],
          [sym("use_avx"), sym("i64"), 0n],
          [sym("cr"), sym("i64"), 0n]
        ],
        [
          sym("impl"),
          [sym("wasm32"), [sym("progn")]],
          [sym("windows"), [sym("progn")]],
          [sym("aarch64"), [sym("progn")]],
          [
            sym("portable"),
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
              [sym("set!"), sym("use_avx"), 1n]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("cr"), 8n],
          [
            sym("let*"),
            [
              [
                sym("y0p"),
                sym("i64"),
                [sym("+"), sym("dp_b"), [sym("*"), [sym("shl"), sym("cr"), 1n], sym("pw_s")]]
              ],
              [
                sym("s0p"),
                sym("i64"),
                [sym("+"), sym("rp_b"), [sym("*"), [sym("shl"), sym("cr"), 1n], sym("row_b")]]
              ],
              [sym("s1p"), sym("i64"), [sym("+"), sym("s0p"), sym("row_b")]],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("use_avx"), 1n],
              [
                sym("impl"),
                [sym("wasm32"), [sym("progn")]],
                [sym("windows"), [sym("progn")]],
                [sym("aarch64"), [sym("progn")]],
                [
                  sym("portable"),
                  [
                    sym("let*"),
                    [
                      [
                        sym("fbm"),
                        sym("i64"),
                        [
                          sym("or"),
                          11n,
                          [
                            sym("or"),
                            [sym("shl"), 11n, 4n],
                            [sym("or"), 512n, [sym("or"), [sym("shl"), sym("cr"), 12n], [sym("shl"), sym("pw_s"), 16n]]]
                          ]
                        ]
                      ],
                      [
                        sym("hd"),
                        sym("i64"),
                        [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("y0p"), sym("s0p"), sym("s1p"), sym("rb")]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("done"), sym("rb")],
              [
                sym("let*"),
                [
                  [sym("y1p"), sym("i64"), [sym("+"), sym("y0p"), sym("pw_s")]],
                  [
                    sym("cbp"),
                    sym("i64"),
                    [
                      sym("+"),
                      [sym("+"), sym("dp_b"), [sym("shl"), sym("pw_s"), 4n]],
                      [sym("*"), sym("cr"), sym("cw_s")]
                    ]
                  ],
                  [sym("crp"), sym("i64"), [sym("+"), sym("cbp"), [sym("shl"), sym("pw_s"), 2n]]],
                  [sym("x"), sym("i64"), sym("done")]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("x"), sym("rb")],
                  [
                    sym("let*"),
                    [
                      [sym("so0"), sym("i64"), [sym("*"), sym("x"), 3n]],
                      [sym("so1"), sym("i64"), [sym("+"), sym("so0"), 3n]],
                      [
                        sym("r00"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], sym("so0")]]
                      ],
                      [
                        sym("g00"),
                        sym("i64"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], [sym("+"), sym("so0"), 1n]]
                        ]
                      ],
                      [
                        sym("b00"),
                        sym("i64"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], [sym("+"), sym("so0"), 2n]]
                        ]
                      ],
                      [
                        sym("r01"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], sym("so1")]]
                      ],
                      [
                        sym("g01"),
                        sym("i64"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], [sym("+"), sym("so1"), 1n]]
                        ]
                      ],
                      [
                        sym("b01"),
                        sym("i64"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s0p")], [sym("+"), sym("so1"), 2n]]
                        ]
                      ],
                      [
                        sym("r10"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], sym("so0")]]
                      ],
                      [
                        sym("g10"),
                        sym("i64"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], [sym("+"), sym("so0"), 1n]]
                        ]
                      ],
                      [
                        sym("b10"),
                        sym("i64"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], [sym("+"), sym("so0"), 2n]]
                        ]
                      ],
                      [
                        sym("r11"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], sym("so1")]]
                      ],
                      [
                        sym("g11"),
                        sym("i64"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], [sym("+"), sym("so1"), 1n]]
                        ]
                      ],
                      [
                        sym("b11"),
                        sym("i64"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s1p")], [sym("+"), sym("so1"), 2n]]
                        ]
                      ],
                      [
                        sym("cb00"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("*"), -11059n, sym("r00")], [sym("*"), -21709n, sym("g00")]],
                              [sym("shl"), sym("b00"), 15n]
                            ],
                            8421375n
                          ],
                          16n
                        ]
                      ],
                      [
                        sym("cb01"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("*"), -11059n, sym("r01")], [sym("*"), -21709n, sym("g01")]],
                              [sym("shl"), sym("b01"), 15n]
                            ],
                            8421375n
                          ],
                          16n
                        ]
                      ],
                      [
                        sym("cb10"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("*"), -11059n, sym("r10")], [sym("*"), -21709n, sym("g10")]],
                              [sym("shl"), sym("b10"), 15n]
                            ],
                            8421375n
                          ],
                          16n
                        ]
                      ],
                      [
                        sym("cb11"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("*"), -11059n, sym("r11")], [sym("*"), -21709n, sym("g11")]],
                              [sym("shl"), sym("b11"), 15n]
                            ],
                            8421375n
                          ],
                          16n
                        ]
                      ],
                      [
                        sym("cr00"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("shl"), sym("r00"), 15n], [sym("*"), -27439n, sym("g00")]],
                              [sym("*"), -5329n, sym("b00")]
                            ],
                            8421375n
                          ],
                          16n
                        ]
                      ],
                      [
                        sym("cr01"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("shl"), sym("r01"), 15n], [sym("*"), -27439n, sym("g01")]],
                              [sym("*"), -5329n, sym("b01")]
                            ],
                            8421375n
                          ],
                          16n
                        ]
                      ],
                      [
                        sym("cr10"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("shl"), sym("r10"), 15n], [sym("*"), -27439n, sym("g10")]],
                              [sym("*"), -5329n, sym("b10")]
                            ],
                            8421375n
                          ],
                          16n
                        ]
                      ],
                      [
                        sym("cr11"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("shl"), sym("r11"), 15n], [sym("*"), -27439n, sym("g11")]],
                              [sym("*"), -5329n, sym("b11")]
                            ],
                            8421375n
                          ],
                          16n
                        ]
                      ],
                      [sym("cx"), sym("i64"), [sym("shr"), sym("x"), 1n]],
                      [sym("bias"), sym("i64"), [sym("+"), 1n, [sym("and"), sym("cx"), 1n]]]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("y0p")],
                      sym("x"),
                      [
                        sym("trunc"),
                        sym("i8"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("*"), 19595n, sym("r00")], [sym("*"), 38470n, sym("g00")]],
                              [sym("*"), 7471n, sym("b00")]
                            ],
                            32768n
                          ],
                          16n
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("y0p")],
                      [sym("+"), sym("x"), 1n],
                      [
                        sym("trunc"),
                        sym("i8"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("*"), 19595n, sym("r01")], [sym("*"), 38470n, sym("g01")]],
                              [sym("*"), 7471n, sym("b01")]
                            ],
                            32768n
                          ],
                          16n
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("y1p")],
                      sym("x"),
                      [
                        sym("trunc"),
                        sym("i8"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("*"), 19595n, sym("r10")], [sym("*"), 38470n, sym("g10")]],
                              [sym("*"), 7471n, sym("b10")]
                            ],
                            32768n
                          ],
                          16n
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("y1p")],
                      [sym("+"), sym("x"), 1n],
                      [
                        sym("trunc"),
                        sym("i8"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("*"), 19595n, sym("r11")], [sym("*"), 38470n, sym("g11")]],
                              [sym("*"), 7471n, sym("b11")]
                            ],
                            32768n
                          ],
                          16n
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("cbp")],
                      sym("cx"),
                      [
                        sym("trunc"),
                        sym("i8"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [sym("+"), [sym("+"), [sym("+"), sym("cb00"), sym("cb01")], sym("cb10")], sym("cb11")],
                            sym("bias")
                          ],
                          2n
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("crp")],
                      sym("cx"),
                      [
                        sym("trunc"),
                        sym("i8"),
                        [
                          sym("shr"),
                          [
                            sym("+"),
                            [sym("+"), [sym("+"), [sym("+"), sym("cr00"), sym("cr01")], sym("cr10")], sym("cr11")],
                            sym("bias")
                          ],
                          2n
                        ]
                      ]
                    ],
                    [sym("set!"), sym("x"), [sym("+"), sym("x"), 2n]]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cr"), [sym("+"), sym("cr"), 1n]]
        ],
        [sym("ret"), sym("out")]
      ]
    ]
  ];
}

/** Direct checked strip color entrypoints (each tree-shakes independently per codec). */
// local
function xaAirRtW1r5ColorStripExtRoutine(rname: unknown, target: unknown, wantFlt: unknown, wantBpp: unknown, passPrevP: unknown): unknown {
  return [sym("routine"), rname, [[sym("flt_v"), sym("val")], [sym("bpp_v"), sym("val")], [sym("dst"), sym("val")], [sym("doff_v"), sym("val")], [sym("raw"), sym("val")], [sym("roff_v"), sym("val")], [sym("prev"), sym("val")], [sym("poff_v"), sym("val")], [sym("rb_v"), sym("val")], [sym("affine"), sym("i64")]], sym("->"), [sym("val")], [sym("let"), [[sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]], [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]], [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("dw"), 7n], 5n], [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]], [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("rw"), 7n], 5n], [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]], [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("pw"), 7n], 5n], [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]], [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]], [sym("if"), [sym("!="), [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n], 0n], [sym("tailcall"), "rt_w1d_err_not_num_val"]], [sym("if"), [sym("!="), [sym("and"), [sym("or"), [sym("val->i64"), sym("doff_v")], [sym("or"), [sym("val->i64"), sym("roff_v")], [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]]], 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]], [sym("if"), [sym("or"), [sym("!="), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n], wantFlt], [sym("!="), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n], wantBpp]], [sym("tailcall"), "rt_prim_oob_val"]], (
    al_truthy(passPrevP)
      ? [sym("tailcall"), target, sym("dst"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n], sym("raw"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n], sym("prev"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n], [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n], sym("affine")]
      : [sym("tailcall"), target, sym("dst"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n], sym("raw"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n], [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n], [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n], sym("affine")]
  )]];
}

/** Checked row-only extended color kernel (flt 9/10/11, bpp 3/4/5; zero references to strip420/vp8_fancy/rgb420). */
// local
function xaAirRtW1r5ColorRowExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_color_row_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("rw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
          0n
        ],
        [sym("tailcall"), "rt_w1d_err_not_num_val"]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("doff_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("roff_v")],
                [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
              ]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]],
          [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
          [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
          [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("rb"), 0n],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("u>"), sym("roff"), sym("rlen")],
            [sym("u>"), sym("poff"), sym("plen")]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let"),
          [[sym("dreq"), sym("i64"), 0n], [sym("rreq"), sym("i64"), 0n], [sym("preq"), sym("i64"), 0n]],
          [
            sym("if"),
            [sym("=="), sym("flt"), 9n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("bpp"), 3n], [sym("!="), sym("bpp"), 4n], [sym("!="), sym("bpp"), 5n]],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [
                sym("let"),
                [[sym("db"), sym("i64"), [sym("if"), [sym("=="), sym("bpp"), 3n], 3n, 4n]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("db")]],
                    [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                    [sym("u>"), sym("rb"), [sym("shr"), [sym("-"), sym("plen"), sym("poff")], 1n]]
                  ],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("set!"), sym("dreq"), [sym("*"), sym("rb"), sym("db")]],
                [sym("set!"), sym("rreq"), sym("rb")],
                [sym("set!"), sym("preq"), [sym("shl"), sym("rb"), 1n]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("flt"), 10n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("bpp"), 3n], [sym("!="), sym("bpp"), 4n], [sym("!="), sym("bpp"), 5n]],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                  sym("let"),
                  [
                    [sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("rb"), 1n], 1n]],
                    [sym("db"), sym("i64"), [sym("if"), [sym("=="), sym("bpp"), 3n], 3n, 4n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("db")]],
                      [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                      [sym("u>"), sym("cw"), [sym("shr"), [sym("-"), sym("plen"), sym("poff")], 2n]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                  ],
                  [sym("set!"), sym("dreq"), [sym("*"), sym("rb"), sym("db")]],
                  [sym("set!"), sym("rreq"), sym("rb")],
                  [sym("set!"), sym("preq"), [sym("shl"), sym("cw"), 2n]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("flt"), 11n],
                [
                  sym("progn"),
                  [sym("if"), [sym("!="), sym("bpp"), 3n], [sym("tailcall"), "rt_prim_oob_val"]],
                  [
                    sym("let"),
                    [[sym("w2"), sym("i64"), [sym("shr"), sym("rb"), 1n]]],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("rlen"), sym("roff")], 3n]],
                        [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("plen"), sym("poff")], 3n]],
                        [
                          sym("u>"),
                          [sym("+"), [sym("shl"), sym("rb"), 1n], [sym("shl"), sym("w2"), 1n]],
                          [sym("-"), sym("dlen"), sym("doff")]
                        ]
                      ],
                      [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("set!"), sym("dreq"), [sym("+"), [sym("shl"), sym("rb"), 1n], [sym("shl"), sym("w2"), 1n]]],
                    [sym("set!"), sym("rreq"), [sym("*"), sym("rb"), 3n]],
                    [sym("set!"), sym("preq"), [sym("*"), sym("rb"), 3n]]
                  ]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("rb"), 0n], [sym("ret"), sym("dst")]],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("rb"), 4n]]]
          ],
          [
            sym("let*"),
            [
              [
                sym("r_ov"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("dw"), sym("rw")],
                    [
                      sym("or"),
                      [
                        sym("and"),
                        [sym("u<"), sym("roff"), sym("doff")],
                        [sym("u<"), [sym("-"), sym("doff"), sym("roff")], sym("rreq")]
                      ],
                      [
                        sym("and"),
                        [sym("u<="), sym("doff"), sym("roff")],
                        [sym("u<"), [sym("-"), sym("roff"), sym("doff")], sym("dreq")]
                      ]
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("p_ov"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("dw"), sym("pw")],
                    [
                      sym("or"),
                      [
                        sym("and"),
                        [sym("u<"), sym("poff"), sym("doff")],
                        [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("preq")]
                      ],
                      [
                        sym("and"),
                        [sym("u<="), sym("doff"), sym("poff")],
                        [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("dreq")]
                      ]
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("=="), sym("r_ov"), 0n],
                    [sym("=="), sym("p_ov"), 0n],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("dst"),
                  [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                ]
              ],
              [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
              [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11n], sym("roff")]],
              [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11n], sym("poff")]],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("impl"),
              [sym("wasm32"), [sym("progn")]],
              [sym("windows"), [sym("progn")]],
              [sym("aarch64"), [sym("progn")]],
              [
                sym("portable"),
                [
                  sym("let"),
                  [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("fl"), 4n], 0n],
                    [
                      sym("let*"),
                      [
                        [sym("fbm"), sym("i64"), [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4n], 512n]]],
                        [
                          sym("hd"),
                          sym("i64"),
                          [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                        ]
                      ],
                      [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("flt"), 10n], [sym(">"), sym("done"), 0n]],
              [
                sym("let"),
                [
                  [
                    sym("d2"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym(">"), [sym("+"), sym("done"), 2n], sym("rb")],
                      [sym("-"), sym("rb"), 2n],
                      sym("done")
                    ]
                  ]
                ],
                [
                  sym("call-void"),
                  "rt_w1r5_color_sw",
                  sym("flt"),
                  sym("bpp"),
                  sym("dp"),
                  sym("rp"),
                  sym("pp"),
                  sym("rb"),
                  0n,
                  2n
                ],
                [
                  sym("if"),
                  [sym("<"), [sym("+"), sym("d2"), 2n], sym("rb")],
                  [
                    sym("call-void"),
                    "rt_w1r5_color_sw",
                    sym("flt"),
                    sym("bpp"),
                    sym("dp"),
                    sym("rp"),
                    sym("pp"),
                    sym("rb"),
                    [sym("+"), sym("d2"), 2n],
                    sym("rb")
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("done"), sym("rb")],
                [
                  sym("call-void"),
                  "rt_w1r5_color_sw",
                  sym("flt"),
                  sym("bpp"),
                  sym("dp"),
                  sym("rp"),
                  sym("pp"),
                  sym("rb"),
                  sym("done"),
                  sym("rb")
                ]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** General color dispatcher (routes strip modes to their specialized *_ext routines, else color_row_ext). */
// local
function xaAirRtW1r5ColorExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_color_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), [sym("val->i64"), sym("flt_v")], 80n],
        [sym("=="), [sym("val->i64"), sym("bpp_v")], 88n]
      ],
      [
        sym("tailcall"),
        "rt_w1r5_color_strip420_ext",
        sym("flt_v"),
        sym("bpp_v"),
        sym("dst"),
        sym("doff_v"),
        sym("raw"),
        sym("roff_v"),
        sym("prev"),
        sym("poff_v"),
        sym("rb_v"),
        sym("affine")
      ]
    ],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), [sym("val->i64"), sym("flt_v")], 80n],
        [sym("=="), [sym("val->i64"), sym("bpp_v")], 120n]
      ],
      [
        sym("tailcall"),
        "rt_w1r5_vp8_fancy_strip_ext",
        sym("flt_v"),
        sym("bpp_v"),
        sym("dst"),
        sym("doff_v"),
        sym("raw"),
        sym("roff_v"),
        sym("prev"),
        sym("poff_v"),
        sym("rb_v"),
        sym("affine")
      ]
    ],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), [sym("val->i64"), sym("flt_v")], 88n],
        [sym("=="), [sym("val->i64"), sym("bpp_v")], 88n]
      ],
      [
        sym("tailcall"),
        "rt_w1r5_color_strip_rgb420_ext",
        sym("flt_v"),
        sym("bpp_v"),
        sym("dst"),
        sym("doff_v"),
        sym("raw"),
        sym("roff_v"),
        sym("prev"),
        sym("poff_v"),
        sym("rb_v"),
        sym("affine")
      ]
    ],
    [
      sym("tailcall"),
      "rt_w1r5_color_row_ext",
      sym("flt_v"),
      sym("bpp_v"),
      sym("dst"),
      sym("doff_v"),
      sym("raw"),
      sym("roff_v"),
      sym("prev"),
      sym("poff_v"),
      sym("rb_v"),
      sym("affine")
    ]
  ];
}

/**
 * Checked DEFLATE fast-inflate entrypoint (flt 13): validates bounds/aliasing, clamps lim_bits/olen_lim, and calls HW.
 * State layout at dst[out_cap..out_cap+40): five i64 words [bp, olen, lim_bits, olen_lim, ran_hw].
 */
// local
function xaAirRtW1r5InflateExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_inflate_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("let"),
        [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7n]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("rtg"), 2n],
            [
              sym("or"),
              [sym("!="), sym("rtg"), 5n],
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
            ]
          ],
          [sym("tailcall"), "rt_err_type_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
            0n
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("doff_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("roff_v")],
                  [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                ]
              ],
              7n
            ],
            0n
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
            [sym("ocap"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
            [sym("send"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
            [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
            [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
            [
              sym("rlen"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("rtg"), 2n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]
              ]
            ],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), sym("bpp"), 0n],
              [sym("!="), sym("rb"), 0n],
              [sym("u>"), sym("ocap"), sym("dlen")],
              [sym("u<"), [sym("-"), sym("dlen"), sym("ocap")], 40n],
              [sym("u>"), sym("send"), sym("rlen")],
              [sym("u>"), sym("poff"), sym("plen")],
              [sym("u<"), [sym("-"), sym("plen"), sym("poff")], 16384n]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("ocap"), 5n]]]
          ],
          [
            sym("let*"),
            [
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("!="), sym("dw"), sym("pw")],
                    [sym("or"), [sym("!="), sym("rtg"), 5n], [sym("!="), sym("dw"), sym("rw")]],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("dst"),
                  [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                ]
              ],
              [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
              [
                sym("rp"),
                sym("i64"),
                [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("=="), sym("rtg"), 2n], 14n, 11n]]
              ],
              [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11n], sym("poff")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 32n], 0n],
            [
              sym("if"),
              [sym("and"), [sym(">="), sym("send"), 8n], [sym(">="), sym("ocap"), 288n]],
              [
                sym("let*"),
                [
                  [sym("bp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("ocap")]],
                  [
                    sym("olen"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 8n]]
                  ],
                  [
                    sym("lb0"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 16n]]
                  ],
                  [
                    sym("ol0"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 24n]]
                  ],
                  [sym("mlb"), sym("i64"), [sym("shl"), [sym("-"), sym("send"), 8n], 3n]],
                  [sym("mol"), sym("i64"), [sym("-"), sym("ocap"), 288n]],
                  [sym("lb"), sym("i64"), [sym("if"), [sym(">"), sym("lb0"), sym("mlb")], sym("mlb"), sym("lb0")]],
                  [sym("ol"), sym("i64"), [sym("if"), [sym(">"), sym("ol0"), sym("mol")], sym("mol"), sym("ol0")]]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">="), sym("bp"), 0n],
                    [sym(">="), sym("olen"), 0n],
                    [sym(">="), sym("lb"), 0n],
                    [sym(">="), sym("ol"), 0n],
                    [sym("<="), sym("bp"), sym("lb")],
                    [sym("<="), sym("olen"), sym("ol")]
                  ],
                  [
                    sym("impl"),
                    [sym("wasm32"), [sym("progn")]],
                    [sym("windows"), [sym("progn")]],
                    [
                      sym("aarch64"),
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 16n], sym("lb")],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 24n], sym("ol")],
                          [
                            sym("let"),
                            [
                              [
                                sym("hd"),
                                sym("i64"),
                                [sym("call"), "rt_r5_inflate_hw", 13n, sym("dp"), sym("rp"), sym("pp"), sym("ocap")]
                              ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 32n], sym("hd")]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("portable"),
                      [
                        sym("let"),
                        [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                          [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 16n], sym("lb")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 24n], sym("ol")],
                            [
                              sym("let"),
                              [
                                [
                                  sym("hd"),
                                  sym("i64"),
                                  [sym("call"), "rt_r5_png_unfilter_hw", 13n, sym("dp"), sym("rp"), sym("pp"), sym("ocap")]
                                ]
                              ],
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("ocap"), 32n], sym("hd")]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Checked JPEG SWAR token bitstream emitter entrypoint (flt 14): emits toks[soff..soff+n) via 4 KiB htab into out.
 * Writes emitted token count to out[56..59] (0 when HW unavailable or buffer needs growth); preserves all invariants.
 */
// local
function xaAirRtW1r5JpegEmitExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_jpeg_emit_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("let"),
        [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), sym("rtg"), 5n],
            [
              sym("and"),
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 184n],
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
            ]
          ],
          [sym("tailcall"), "rt_err_type_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
            0n
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("doff_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("roff_v")],
                  [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                ]
              ],
              7n
            ],
            0n
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
            [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
            [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
            [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
            [
              sym("rlen"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n],
                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n], 2n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]
              ]
            ],
            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), sym("bpp"), 0n],
              [sym("!="), sym("doff"), 0n],
              [sym("<"), sym("dlen"), 64n],
              [sym("<"), sym("cnt"), 0n],
              [sym("u>"), sym("roff"), sym("rlen")],
              [sym("u>"), sym("cnt"), [sym("-"), sym("rlen"), sym("roff")]],
              [sym("u>"), sym("poff"), sym("plen")],
              [sym("u<"), [sym("-"), sym("plen"), sym("poff")], 4096n]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("cnt"), 4n]]]
          ],
          [
            sym("let*"),
            [
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("!="), sym("dw"), sym("pw")],
                    [sym("!="), sym("dw"), sym("rw")],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("dst"),
                  [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                ]
              ],
              [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
              [
                sym("rp"),
                sym("i64"),
                [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11n], [sym("shl"), sym("roff"), 2n]]
              ],
              [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11n], sym("poff")]],
              [
                sym("pos"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 0n]]
              ],
              [
                sym("cap"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 4n]]
              ],
              [
                sym("bc"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 20n]]
              ],
              [
                sym("err"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24n]]
              ]
            ],
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56n, [sym("trunc"), sym("i32"), 0n]],
            [
              sym("let"),
              [[sym("hok"), sym("i64"), 1n], [sym("hi"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("hi"), 1024n],
                [
                  sym("if"),
                  [
                    sym("u>"),
                    [
                      sym("shr"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("shl"), sym("hi"), 2n]]
                      ],
                      16n
                    ],
                    16n
                  ],
                  [sym("set!"), sym("hok"), 0n]
                ],
                [sym("set!"), sym("hi"), [sym("+"), sym("hi"), 1n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("hok"), 1n],
                  [sym(">"), sym("cnt"), 0n],
                  [sym("=="), sym("err"), 0n],
                  [sym("<="), sym("cap"), sym("dlen")],
                  [sym(">="), sym("pos"), 64n],
                  [sym("<="), sym("pos"), sym("cap")],
                  [sym(">="), [sym("-"), sym("cap"), sym("pos")], 16n],
                  [sym("<="), sym("bc"), 31n]
                ],
                [
                  sym("impl"),
                  [sym("wasm32"), [sym("progn")]],
                  [sym("windows"), [sym("progn")]],
                  [sym("aarch64"), [sym("progn")]],
                  [
                    sym("portable"),
                    [
                      sym("let"),
                      [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                        [sym("call-void"), "rt_r5_png_unfilter_hw", 14n, sym("dp"), sym("rp"), sym("pp"), sym("cnt")]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Checked fused 1-pass MCU-row AVX2 FDCT + Quant + Direct Huffman encoder entrypoint (flt 15).
 * mode (bpp): 0=Gray8 (n 8x8 blocks), 1=Y420 (n MCUs = 6*n blocks). Validates all quant/zz tables once per row.
 */
// local
function xaAirRtW1r5JpegEncRowExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_jpeg_enc_row_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw_v"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("let*"),
        [
          [sym("rtag"), sym("i64"), [sym("and"), sym("rw"), 7n]],
          [
            sym("rstr"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("rtag"), 2n],
                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -2n], 248n], 16n]
              ],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("rstr"), 0n],
            [
              sym("or"),
              [sym("!="), sym("rtag"), 5n],
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
            ]
          ],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("pw_v"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw_v")], -5n], 248n],
              248n
            ]
          ],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw_v")]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
            0n
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("doff_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("roff_v")],
                  [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                ]
              ],
              7n
            ],
            0n
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
            [sym("stride"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
            [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
            [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
            [sym("nmcu"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
            [
              sym("rlen"),
              sym("i64"),
              [
                sym("if"),
                [sym("!="), sym("rstr"), 0n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]
              ]
            ],
            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw_v")], 3n]],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [
                sym("and"),
                [sym("!="), sym("mode"), 0n],
                [sym("!="), sym("mode"), 1n],
                [sym("!="), sym("mode"), 4n],
                [sym("!="), sym("mode"), 5n],
                [sym("!="), sym("mode"), 11n],
                [sym("!="), sym("mode"), 15n]
              ],
              [sym("<"), sym("dlen"), 64n],
              [sym("<"), sym("nmcu"), 0n],
              [sym("<"), sym("stride"), 8n],
              [sym(">"), sym("stride"), 1048576n],
              [sym("<"), sym("roff"), 0n],
              [sym("u>"), sym("roff"), sym("rlen")],
              [sym("<"), sym("poff"), 0n],
              [sym(">"), sym("poff"), 4096n],
              [
                sym("and"),
                [sym(">"), sym("poff"), 0n],
                [sym("!="), sym("mode"), 0n],
                [sym("!="), sym("mode"), 11n]
              ],
              [sym("<"), sym("plen"), 6144n]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let"),
            [[sym("nrows"), sym("i64"), [sym("if"), [sym(">"), sym("poff"), 0n], sym("poff"), 1n]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("mode"), 8n], 0n],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u>"), sym("nmcu"), [sym("udiv"), sym("stride"), 48n]],
                  [
                    sym("<"),
                    [sym("-"), sym("rlen"), sym("roff")],
                    [sym("*"), sym("nrows"), [sym("shl"), sym("stride"), 4n]]
                  ]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("mode"), 1n], 0n],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u>"), sym("nmcu"), [sym("shr"), sym("stride"), 3n]],
                    [
                      sym("<"),
                      [sym("-"), sym("rlen"), sym("roff")],
                      [sym("*"), sym("nrows"), [sym("shl"), sym("stride"), 3n]]
                    ]
                  ],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("stride"), 1n], 0n],
                    [sym("u>"), sym("nmcu"), [sym("shr"), sym("stride"), 4n]],
                    [sym("<"), [sym("-"), sym("rlen"), sym("roff")], [sym("*"), sym("stride"), 24n]]
                  ],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sb"), 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [
                  sym("+"),
                  1n,
                  [
                    sym("*"),
                    sym("nrows"),
                    [sym("*"), sym("nmcu"), [sym("if"), [sym("!="), [sym("and"), sym("mode"), 1n], 0n], 12n, 2n]]
                  ]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("in_p"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("affine"), 0n],
                      [sym("!="), sym("sb"), 2n],
                      [sym("!="), sym("dw"), sym("rw")],
                      [sym("!="), sym("dw"), sym("pw_v")],
                      [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                    ],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("out"),
                  sym("val"),
                  [
                    sym("if"),
                    [sym("!="), sym("in_p"), 0n],
                    sym("dst"),
                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                  ]
                ],
                [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
                [
                  sym("rp"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("!="), sym("rstr"), 0n], 14n, 11n]],
                    sym("roff")
                  ]
                ],
                [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]],
                [
                  sym("pos"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 0n]]
                ],
                [
                  sym("cap"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 4n]]
                ],
                [
                  sym("bc"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 20n]]
                ],
                [
                  sym("err"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24n]]
                ],
                [sym("is_opt"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("mode"), 4n], 0n], 1n, 0n]],
                [sym("min_pos"), sym("i64"), [sym("if"), [sym("!="), sym("is_opt"), 0n], 4160n, 64n]],
                [sym("min_rsv"), sym("i64"), [sym("if"), [sym("!="), sym("is_opt"), 0n], 1600n, 3072n]],
                [
                  sym("row_step"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("mode"), 8n], 0n],
                    [sym("shl"), sym("stride"), 4n],
                    [sym("shl"), sym("stride"), 3n]
                  ]
                ],
                [sym("ok"), sym("i64"), 1n],
                [sym("k"), sym("i64"), 0n]
              ],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56n, [sym("trunc"), sym("i32"), 0n]],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 60n, [sym("trunc"), sym("i32"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("k"), 64n],
                [
                  sym("let"),
                  [
                    [
                      sym("zz"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1536n, sym("k")]]
                      ]
                    ],
                    [
                      sym("nz"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1600n, sym("k")]]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym(">"), sym("zz"), 63n], [sym(">"), sym("nz"), 63n]],
                    [sym("set!"), sym("ok"), 0n]
                  ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("is_opt"), 0n],
                [
                  sym("if"),
                  [sym("<"), sym("plen"), 18432n],
                  [sym("set!"), sym("ok"), 0n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("k"), 0n],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), 1024n],
                      [
                        sym("if"),
                        [
                          sym("u>"),
                          [
                            sym("shr"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [
                                sym("load"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("pp")],
                                [sym("+"), 2048n, [sym("shl"), sym("k"), 2n]]
                              ]
                            ],
                            16n
                          ],
                          16n
                        ],
                        [sym("set!"), sym("ok"), 0n]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ],
                    [sym("set!"), sym("k"), 0n],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), 2048n],
                      [
                        sym("if"),
                        [
                          sym("u>"),
                          [
                            sym("shr"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [
                                sym("load"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("pp")],
                                [sym("+"), 6144n, [sym("shl"), sym("k"), 2n]]
                              ]
                            ],
                            16n
                          ],
                          10n
                        ],
                        [sym("set!"), sym("ok"), 0n]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ],
                    [sym("set!"), sym("k"), 0n],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), 512n],
                      [
                        sym("if"),
                        [
                          sym("u>"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [
                              sym("load"),
                              sym("i32"),
                              [sym("i64->ptr"), sym("pp")],
                              [sym("+"), 14340n, [sym("shl"), sym("k"), 3n]]
                            ]
                          ],
                          26n
                        ],
                        [sym("set!"), sym("ok"), 0n]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ],
                    [sym("set!"), sym("k"), 0n],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), 32n],
                      [
                        sym("if"),
                        [
                          sym("u>"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [
                              sym("load"),
                              sym("i32"),
                              [sym("i64->ptr"), sym("pp")],
                              [sym("+"), 1796n, [sym("shl"), sym("k"), 3n]]
                            ]
                          ],
                          27n
                        ],
                        [sym("set!"), sym("ok"), 0n]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("ok"), 1n],
                  [sym(">"), sym("nmcu"), 0n],
                  [sym("=="), sym("err"), 0n],
                  [sym("<="), sym("cap"), sym("dlen")],
                  [sym(">="), sym("pos"), sym("min_pos")],
                  [sym("<="), sym("pos"), sym("cap")],
                  [sym(">="), [sym("-"), sym("cap"), sym("pos")], sym("min_rsv")],
                  [sym("<="), sym("bc"), 31n]
                ],
                [
                  sym("impl"),
                  [sym("wasm32"), [sym("progn")]],
                  [sym("windows"), [sym("progn")]],
                  [
                    sym("aarch64"),
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                        [
                          sym("or"),
                          [sym("=="), sym("mode"), 0n],
                          [sym("=="), sym("mode"), 1n],
                          [sym("=="), sym("mode"), 11n]
                        ]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("fbm"),
                            sym("i64"),
                            [sym("or"), 15n, [sym("or"), [sym("shl"), sym("mode"), 4n], [sym("shl"), sym("stride"), 16n]]]
                          ],
                          [sym("ry"), sym("i64"), 0n]
                        ],
                        [
                          sym("while"),
                          [sym("<"), sym("ry"), sym("nrows")],
                          [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56n, [sym("trunc"), sym("i32"), 0n]],
                          [
                            sym("let"),
                            [
                              [
                                sym("cp"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 0n]]
                              ],
                              [
                                sym("ce"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24n]]
                              ]
                            ],
                            [
                              sym("if"),
                              [
                                sym("or"),
                                [sym("!="), sym("ce"), 0n],
                                [sym("<"), [sym("-"), sym("cap"), sym("cp")], sym("min_rsv")]
                              ],
                              [sym("break")]
                            ]
                          ],
                          [
                            sym("call-void"),
                            "rt_r5_jenc_hw",
                            sym("fbm"),
                            sym("dp"),
                            [sym("+"), sym("rp"), [sym("*"), sym("ry"), sym("row_step")]],
                            sym("pp"),
                            sym("nmcu")
                          ],
                          [
                            sym("if"),
                            [
                              sym("or"),
                              [
                                sym("!="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24n]],
                                0n
                              ],
                              [
                                sym("<"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56n]],
                                sym("nmcu")
                              ]
                            ],
                            [sym("break")]
                          ],
                          [sym("set!"), sym("ry"), [sym("+"), sym("ry"), 1n]]
                        ],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 60n, [sym("trunc"), sym("i32"), sym("ry")]]
                      ]
                    ]
                  ],
                  [
                    sym("portable"),
                    [
                      sym("let"),
                      [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 4n], 0n],
                        [
                          sym("let"),
                          [
                            [
                              sym("fbm"),
                              sym("i64"),
                              [sym("or"), 15n, [sym("or"), [sym("shl"), sym("mode"), 4n], [sym("shl"), sym("stride"), 16n]]]
                            ],
                            [sym("ry"), sym("i64"), 0n]
                          ],
                          [
                            sym("while"),
                            [sym("<"), sym("ry"), sym("nrows")],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56n, [sym("trunc"), sym("i32"), 0n]],
                            [
                              sym("let"),
                              [
                                [
                                  sym("cp"),
                                  sym("i64"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 0n]]
                                ],
                                [
                                  sym("ce"),
                                  sym("i64"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24n]]
                                ]
                              ],
                              [
                                sym("if"),
                                [
                                  sym("or"),
                                  [sym("!="), sym("ce"), 0n],
                                  [sym("<"), [sym("-"), sym("cap"), sym("cp")], sym("min_rsv")]
                                ],
                                [sym("break")]
                              ]
                            ],
                            [
                              sym("call-void"),
                              "rt_r5_png_unfilter_hw",
                              sym("fbm"),
                              sym("dp"),
                              [sym("+"), sym("rp"), [sym("*"), sym("ry"), sym("row_step")]],
                              sym("pp"),
                              sym("nmcu")
                            ],
                            [
                              sym("if"),
                              [
                                sym("or"),
                                [
                                  sym("!="),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 24n]],
                                  0n
                                ],
                                [
                                  sym("<"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56n]],
                                  sym("nmcu")
                                ]
                              ],
                              [sym("break")]
                            ],
                            [sym("set!"), sym("ry"), [sym("+"), sym("ry"), 1n]]
                          ],
                          [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 60n, [sym("trunc"), sym("i32"), sym("ry")]]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Checked fused Baseline 4:2:0 JPEG Huffman + pure-VEX AVX2 IDCT MCU-row decoder (flt 16).
 * Writes Y(16*pw) | Cb(8*cw) | Cr(8*cw) directly into dst[doff..] and updates 64B state at dst[poff..poff+64).
 * Rolls back cleanly to exact MCU boundary on markers, EOF, invalid codes, or |c|>1023 so Alien fallback is bit-exact.
 */
// local
function xaAirRtW1r5JpegDecExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_jpeg_dec_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw_v"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw_v"), 7n], 5n],
          [
            sym("!="),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw_v")], -5n], 248n],
            248n
          ]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw_v")]
      ],
      [
        sym("let"),
        [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7n]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("rtg"), 2n],
            [
              sym("or"),
              [sym("!="), sym("rtg"), 5n],
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
            ]
          ],
          [sym("tailcall"), "rt_err_type_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
            0n
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("doff_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("roff_v")],
                  [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                ]
              ],
              7n
            ],
            0n
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
            [sym("pw"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
            [sym("send"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
            [sym("st_off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
            [sym("nmcu"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw_v")], 3n]],
            [
              sym("rlen"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("rtg"), 2n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]
              ]
            ],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
          ],
          [sym("if"), [sym("u>"), sym("mode"), 3n], [sym("tailcall"), "rt_prim_oob_val"]],
          [
            sym("let*"),
            [
              [sym("sh"), sym("i64"), [sym("-"), 4n, sym("mode")]],
              [sym("ms"), sym("i64"), [sym("shl"), 1n, sym("sh")]],
              [
                sym("min_st"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("mode"), 0n],
                  [sym("*"), sym("pw"), 24n],
                  [sym("*"), sym("pw"), [sym("*"), 3n, sym("ms")]]
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("pw"), sym("ms")],
                [sym(">"), sym("pw"), 1048576n],
                [sym("!="), [sym("and"), sym("pw"), [sym("-"), sym("ms"), 1n]], 0n],
                [sym("<"), sym("nmcu"), 0n],
                [sym("u>"), sym("nmcu"), [sym("shr"), sym("pw"), sym("sh")]],
                [sym("u>"), sym("send"), sym("rlen")],
                [sym("u>"), sym("st_off"), sym("dlen")],
                [sym("u<"), [sym("-"), sym("dlen"), sym("st_off")], 64n],
                [sym("<"), sym("st_off"), sym("min_st")],
                [sym("<"), sym("plen"), 19456n]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("*"), sym("nmcu"), 12n]]]
          ],
          [
            sym("let*"),
            [
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("!="), sym("dw"), sym("pw_v")],
                    [sym("or"), [sym("!="), sym("rtg"), 5n], [sym("!="), sym("dw"), sym("rw")]],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("dst"),
                  [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                ]
              ],
              [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
              [
                sym("rp"),
                sym("i64"),
                [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("=="), sym("rtg"), 2n], 14n, 11n]]
              ],
              [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]],
              [sym("pos"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("st_off")]],
              [
                sym("bc"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 16n]]
              ],
              [sym("ok"), sym("i64"), 1n],
              [sym("k"), sym("i64"), 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 48n], 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 56n], 0n],
            [
              sym("while"),
              [sym("<"), sym("k"), 128n],
              [
                sym("let"),
                [
                  [
                    sym("bo"),
                    sym("i64"),
                    [
                      sym("and"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("load"),
                          sym("i32"),
                          [sym("i64->ptr"), sym("pp")],
                          [sym("+"), 16384n, [sym("shl"), sym("k"), 2n]]
                        ]
                      ],
                      65535n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym(">"), sym("bo"), 126n], [sym("!="), [sym("and"), sym("bo"), 1n], 0n]],
                  [sym("set!"), sym("ok"), 0n]
                ]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("ok"), 1n],
                [sym(">"), sym("nmcu"), 0n],
                [sym(">="), sym("pos"), 0n],
                [sym("<="), sym("pos"), sym("send")],
                [sym(">="), sym("bc"), 0n],
                [sym("<="), sym("bc"), 63n]
              ],
              [
                sym("impl"),
                [sym("wasm32"), [sym("progn")]],
                [sym("windows"), [sym("progn")]],
                [
                  sym("aarch64"),
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("dp")],
                        [sym("+"), sym("st_off"), 56n],
                        sym("send")
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("fbm"),
                            sym("i64"),
                            [
                              sym("or"),
                              15n,
                              [
                                sym("or"),
                                32n,
                                [
                                  sym("or"),
                                  [sym("shl"), sym("mode"), 12n],
                                  [sym("or"), [sym("shl"), sym("pw"), 16n], [sym("shl"), sym("nmcu"), 40n]]
                                ]
                              ]
                            ]
                          ]
                        ],
                        [sym("call-void"), "rt_r5_jdec_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("st_off")]
                      ]
                    ]
                  ]
                ],
                [
                  sym("portable"),
                  [
                    sym("let"),
                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("fl"), 4n], 0n],
                      [
                        sym("progn"),
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("dp")],
                          [sym("+"), sym("st_off"), 56n],
                          sym("send")
                        ],
                        [
                          sym("let"),
                          [
                            [
                              sym("fbm"),
                              sym("i64"),
                              [
                                sym("or"),
                                15n,
                                [
                                  sym("or"),
                                  32n,
                                  [
                                    sym("or"),
                                    [sym("shl"), sym("mode"), 12n],
                                    [sym("or"), [sym("shl"), sym("pw"), 16n], [sym("shl"), sym("nmcu"), 40n]]
                                  ]
                                ]
                              ]
                            ]
                          ],
                          [
                            sym("call-void"),
                            "rt_r5_png_unfilter_hw",
                            sym("fbm"),
                            sym("dp"),
                            sym("rp"),
                            sym("pp"),
                            sym("st_off")
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Checked R5 VP8L whole-image zero-copy pixel-stream decoder entrypoint (flt=17):
 * dst=pix_u8 (!u8-vec, pixels|cc|80B state at doff), raw=s (str), roff=send, prev=all_vtabs (u8-vec), poff=vtabs_off.
 */
// local
function xaAirRtW1r5Vp8lDecExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8l_dec_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7n], 2n], [sym("tailcall"), "rt_err_type_val"]],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("bpp_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("doff_v")],
                [sym("or"), [sym("val->i64"), sym("roff_v")], [sym("val->i64"), sym("poff_v")]]
              ]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("st_off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("send"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
          [sym("vtabs_off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("dlen"), 80n],
            [sym("u>"), sym("st_off"), [sym("-"), sym("dlen"), 80n]],
            [sym("<"), sym("send"), 16n],
            [sym("u>"), sym("send"), sym("rlen")],
            [sym("u>"), sym("send"), 134217728n],
            [sym("<"), sym("plen"), 128n],
            [sym("u>"), sym("vtabs_off"), sym("plen")]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 32n]],
        [
          sym("let*"),
          [
            [
              sym("in_p"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), sym("in_p"), 0n],
                sym("dst"),
                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
              ]
            ],
            [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
            [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14n]],
            [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]],
            [sym("p0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("st_off")]],
            [
              sym("i0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 8n]]
            ],
            [
              sym("x0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 16n]]
            ],
            [
              sym("y0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 24n]]
            ],
            [
              sym("n0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 32n]]
            ],
            [
              sym("cb0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 40n]]
            ],
            [
              sym("w0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 48n]]
            ],
            [
              sym("sh0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 56n]]
            ],
            [
              sym("str0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 64n]]
            ],
            [
              sym("cnt"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], 120n]]
            ],
            [
              sym("moff"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], 124n]]
            ],
            [
              sym("cc_sz"),
              sym("i64"),
              [sym("if"), [sym(">"), sym("cb0"), 0n], [sym("shl"), 1n, sym("cb0")], 0n]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 72n], 0n],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("cnt"), 1n],
              [sym("u>"), sym("cnt"), 512n],
              [sym("u>"), sym("cb0"), 11n],
              [sym("u>"), sym("n0"), 16777216n],
              [sym("<"), sym("w0"), 1n],
              [sym("u>"), sym("w0"), 16384n],
              [
                sym("and"),
                [sym("!="), sym("sh0"), 0n],
                [sym("or"), [sym("<"), sym("sh0"), 2n], [sym("u>"), sym("sh0"), 9n]]
              ],
              [sym("u>"), [sym("+"), sym("n0"), sym("cc_sz")], [sym("shr"), sym("st_off"), 2n]],
              [sym("u>"), sym("i0"), sym("n0")],
              [sym("u>="), sym("x0"), sym("w0")],
              [sym("<"), sym("y0"), 0n],
              [sym("u>"), sym("y0"), [sym("udiv"), sym("n0"), sym("w0")]],
              [sym("!="), [sym("+"), [sym("*"), sym("y0"), sym("w0")], sym("x0")], sym("i0")],
              [sym("<"), sym("p0"), 0n],
              [sym("u>"), sym("p0"), [sym("shl"), [sym("-"), sym("send"), 16n], 3n]],
              [sym("!="), sym("moff"), [sym("+"), 128n, [sym("shl"), sym("cnt"), 3n]]],
              [sym("u>"), sym("moff"), sym("vtabs_off")],
              [sym("u>"), [sym("*"), sym("cnt"), 20480n], [sym("-"), sym("plen"), sym("vtabs_off")]]
            ],
            [sym("ret"), sym("out")]
          ],
          [
            sym("if"),
            [sym("!="), sym("sh0"), 0n],
            [
              sym("let*"),
              [
                [sym("h0"), sym("i64"), [sym("udiv"), sym("n0"), sym("w0")]],
                [
                  sym("ew"),
                  sym("i64"),
                  [sym("shr"), [sym("+"), sym("w0"), [sym("-"), [sym("shl"), 1n, sym("sh0")], 1n]], sym("sh0")]
                ],
                [
                  sym("eh"),
                  sym("i64"),
                  [sym("shr"), [sym("+"), sym("h0"), [sym("-"), [sym("shl"), 1n, sym("sh0")], 1n]], sym("sh0")]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), sym("str0"), sym("ew")],
                  [sym("!="), [sym("*"), sym("h0"), sym("w0")], sym("n0")],
                  [
                    sym("u>"),
                    [sym("shl"), [sym("*"), sym("ew"), sym("eh")], 2n],
                    [sym("-"), sym("vtabs_off"), sym("moff")]
                  ]
                ],
                [sym("ret"), sym("out")]
              ]
            ]
          ],
          [
            sym("impl"),
            [sym("wasm32"), [sym("progn")]],
            [sym("windows"), [sym("progn")]],
            [sym("aarch64"), [sym("progn")]],
            [
              sym("portable"),
              [
                sym("let"),
                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                  [
                    sym("let*"),
                    [
                      [sym("sec_off"), sym("i64"), [sym("+"), sym("vtabs_off"), [sym("*"), sym("cnt"), 20480n]]],
                      [sym("sec_len"), sym("i64"), [sym("shr"), [sym("-"), sym("plen"), sym("sec_off")], 2n]]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("dp")],
                      [sym("+"), sym("st_off"), 72n],
                      [sym("or"), sym("vtabs_off"), [sym("shl"), sym("sec_len"), 32n]]
                    ],
                    [
                      sym("let"),
                      [[sym("fbm"), sym("i64"), [sym("or"), 15n, [sym("or"), 48n, [sym("shl"), sym("send"), 8n]]]]],
                      [
                        sym("call-void"),
                        "rt_r5_png_unfilter_hw",
                        sym("fbm"),
                        sym("dp"),
                        sym("rp"),
                        sym("pp"),
                        sym("st_off")
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/**
 * Checked in-place VP8L inverse transform on !u8-vec (flt=18, bpp=op 0..14): reuses rt_r5_vp8l_xform_hw directly.
 * dst=!u8-vec (4B/px), doff=px_off, prev=u8-vec or i32-vec (4B/px), poff=px_off, rb=px_count.
 */
// local
function xaAirRtW1r5Vp8lXformU8Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8l_xform_u8_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("let"),
        [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), sym("rtg"), 5n],
            [
              sym("and"),
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 184n],
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
            ]
          ],
          [sym("tailcall"), "rt_err_type_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("bpp_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("doff_v")],
                  [sym("or"), [sym("val->i64"), sym("roff_v")], [sym("val->i64"), sym("rb_v")]]
                ]
              ],
              7n
            ],
            0n
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("op"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
            [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
            [sym("px"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
            [
              sym("dlen"),
              sym("i64"),
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n], 2n]
            ],
            [
              sym("plen"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n],
                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n], 2n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]
              ]
            ],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("op"), 14n],
              [sym("u>"), sym("doff"), sym("dlen")],
              [sym("u>"), sym("px"), [sym("-"), sym("dlen"), sym("doff")]],
              [sym("u>"), sym("poff"), sym("plen")]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [sym("if"), [sym("=="), sym("px"), 0n], [sym("ret"), sym("dst")]],
          [
            sym("let"),
            [
              [
                sym("rd_l"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("op"), 1n],
                    [sym("=="), sym("op"), 5n],
                    [sym("=="), sym("op"), 6n],
                    [sym("=="), sym("op"), 7n],
                    [sym("=="), sym("op"), 10n],
                    [sym("=="), sym("op"), 11n],
                    [sym("=="), sym("op"), 12n],
                    [sym("=="), sym("op"), 13n]
                  ],
                  1n,
                  0n
                ]
              ],
              [sym("pspan"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("rd_l"), 0n], [sym("<"), sym("doff"), 1n]],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("if"),
              [sym("=="), sym("op"), 14n],
              [
                sym("progn"),
                [sym("if"), [sym("u>="), sym("poff"), sym("plen")], [sym("tailcall"), "rt_prim_oob_val"]],
                [sym("set!"), sym("pspan"), 1n]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("op"), 4n], [sym("=="), sym("op"), 6n]],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("u>"), sym("px"), [sym("-"), sym("plen"), sym("poff")]],
                    [sym("tailcall"), "rt_prim_oob_val"]
                  ],
                  [sym("set!"), sym("pspan"), sym("px")]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("op"), 2n],
                    [sym("=="), sym("op"), 7n],
                    [sym("=="), sym("op"), 8n],
                    [sym("=="), sym("op"), 11n],
                    [sym("=="), sym("op"), 12n],
                    [sym("=="), sym("op"), 13n]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("u>="), sym("poff"), sym("plen")],
                        [sym("u>"), sym("px"), [sym("-"), [sym("-"), sym("plen"), sym("poff")], 1n]]
                      ],
                      [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("set!"), sym("pspan"), [sym("+"), sym("px"), 1n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("op"), 3n],
                      [sym("=="), sym("op"), 5n],
                      [sym("=="), sym("op"), 9n],
                      [sym("=="), sym("op"), 10n]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("<"), sym("plen"), 2n],
                          [sym("u>"), sym("poff"), [sym("-"), sym("plen"), 2n]],
                          [sym("u>"), sym("px"), [sym("-"), [sym("-"), sym("plen"), 2n], sym("poff")]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                      ],
                      [sym("set!"), sym("pspan"), [sym("+"), sym("px"), 2n]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sb"), 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("px"), 4n]]]
            ],
            [
              sym("let*"),
              [
                [
                  sym("p_ov"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">"), sym("pspan"), 0n],
                      [sym("=="), sym("dw"), sym("rw")],
                      [
                        sym("or"),
                        [
                          sym("and"),
                          [sym("u<"), sym("poff"), sym("doff")],
                          [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("pspan")]
                        ],
                        [
                          sym("and"),
                          [sym("u<="), sym("doff"), sym("poff")],
                          [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("px")]
                        ]
                      ]
                    ],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("in_p"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("affine"), 0n],
                      [sym("!="), sym("sb"), 2n],
                      [sym("=="), sym("p_ov"), 0n],
                      [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                    ],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("out"),
                  sym("val"),
                  [
                    sym("if"),
                    [sym("!="), sym("in_p"), 0n],
                    sym("dst"),
                    [
                      sym("call"),
                      "rt_w1f_clone_u8v",
                      sym("dst"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n],
                      sym("sb")
                    ]
                  ]
                ],
                [
                  sym("dp"),
                  sym("i64"),
                  [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], [sym("shl"), sym("doff"), 2n]]
                ],
                [
                  sym("pp"),
                  sym("i64"),
                  [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11n], [sym("shl"), sym("poff"), 2n]]
                ],
                [sym("done"), sym("i64"), 0n]
              ],
              [
                sym("impl"),
                [sym("wasm32"), [sym("progn")]],
                [sym("windows"), [sym("progn")]],
                [
                  sym("aarch64"),
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                    [
                      sym("let"),
                      [
                        [
                          sym("hd"),
                          sym("i64"),
                          [sym("call"), "rt_r5_vp8l_xform_hw", [sym("or"), sym("op"), 256n], sym("dp"), sym("pp"), sym("px")]
                        ]
                      ],
                      [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                    ]
                  ]
                ],
                [
                  sym("portable"),
                  [
                    sym("let"),
                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                      [
                        sym("let*"),
                        [
                          [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4n], 0n], 2n, 1n]],
                          [
                            sym("hd"),
                            sym("i64"),
                            [
                              sym("call"),
                              "rt_r5_vp8l_xform_hw",
                              [sym("or"), sym("op"), [sym("shl"), sym("hm"), 8n]],
                              sym("dp"),
                              sym("pp"),
                              sym("px")
                            ]
                          ]
                        ],
                        [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("done"), sym("px")],
                [
                  sym("call-void"),
                  "rt_w1r5_vp8l_xform_sw",
                  sym("op"),
                  [sym("+"), sym("dp"), [sym("shl"), sym("done"), 2n]],
                  [
                    sym("if"),
                    [sym("=="), sym("op"), 14n],
                    sym("pp"),
                    [sym("+"), sym("pp"), [sym("shl"), sym("done"), 2n]]
                  ],
                  [sym("-"), sym("px"), sym("done")]
                ]
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Progressive 4:2:0 interleaved DC First/Refine helper (flt 19 mode 3). */
// local
function xaAirRtW1r5JpegProgDcRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_jpeg_prog_dc",
    [
      [sym("dst"), sym("val")],
      [sym("doff"), sym("i64")],
      [sym("raw"), sym("val")],
      [sym("roff"), sym("i64")],
      [sym("prev"), sym("val")],
      [sym("poff"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7n], 2n], [sym("tailcall"), "rt_err_type_val"]],
      [
        sym("let"),
        [
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("dlen"), 64n],
            [sym("u>"), sym("doff"), [sym("-"), sym("dlen"), 64n]],
            [sym("<"), sym("roff"), 0n],
            [sym("u>"), sym("roff"), sym("rlen")],
            [sym("u>"), sym("roff"), 134217728n],
            [sym("!="), sym("poff"), 0n],
            [sym("<"), sym("plen"), 9216n]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 64n]],
        [
          sym("let*"),
          [
            [
              sym("in_p"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("!="), sym("dw"), sym("pw")],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), sym("in_p"), 0n],
                sym("dst"),
                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
              ]
            ],
            [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
            [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14n]],
            [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]],
            [sym("pos0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("doff")]],
            [
              sym("al0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 16n]]
            ],
            [
              sym("gm"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 24n]]
            ],
            [sym("mc"), sym("i64"), [sym("and"), sym("gm"), 65535n]],
            [sym("mr"), sym("i64"), [sym("and"), [sym("shr"), sym("gm"), 16n], 65535n]],
            [sym("bw0"), sym("i64"), [sym("and"), [sym("shr"), sym("gm"), 32n], 65535n]],
            [sym("bw1"), sym("i64"), [sym("and"), [sym("shr"), sym("gm"), 48n], 65535n]],
            [
              sym("off1"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 32n]]
            ],
            [
              sym("off2"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 40n]]
            ],
            [sym("ny_b"), sym("i64"), [sym("shl"), [sym("*"), [sym("*"), sym("mr"), 2n], sym("bw0")], 1n]],
            [sym("nc_b"), sym("i64"), [sym("shl"), [sym("*"), sym("mr"), sym("bw1")], 1n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 56n], 0n],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">="), sym("pos0"), 0n],
              [sym("<="), sym("pos0"), sym("roff")],
              [sym(">="), sym("al0"), 0n],
              [sym("<="), sym("al0"), 13n],
              [sym(">="), sym("mc"), 1n],
              [sym(">="), sym("mr"), 1n],
              [sym(">="), sym("bw0"), [sym("shl"), sym("mc"), 1n]],
              [sym(">="), sym("bw1"), sym("mc")],
              [sym("u<="), sym("ny_b"), sym("off1")],
              [sym("u<="), sym("off1"), sym("off2")],
              [sym("u<="), sym("nc_b"), [sym("-"), sym("off2"), sym("off1")]],
              [sym("u<="), sym("off2"), sym("doff")],
              [sym("u<="), sym("nc_b"), [sym("-"), sym("doff"), sym("off2")]]
            ],
            [
              sym("impl"),
              [sym("wasm32"), [sym("progn")]],
              [sym("windows"), [sym("progn")]],
              [sym("aarch64"), [sym("progn")]],
              [
                sym("portable"),
                [
                  sym("let"),
                  [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 56n], sym("roff")],
                      [
                        sym("let"),
                        [[sym("fbm"), sym("i64"), [sym("or"), 15n, [sym("shl"), 9n, 4n]]]],
                        [
                          sym("call-void"),
                          "rt_r5_png_unfilter_hw",
                          sym("fbm"),
                          sym("dp"),
                          sym("rp"),
                          sym("pp"),
                          sym("doff")
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Progressive DC scatter helper (flt 19 mode 4): scatters s16[rb] from raw[roff..] into dst[0,128,...]. */
// local
function xaAirRtW1r5JpegProgDcScRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_jpeg_prog_dc_sc",
    [
      [sym("dst"), sym("val")],
      [sym("doff"), sym("i64")],
      [sym("raw"), sym("val")],
      [sym("roff"), sym("i64")],
      [sym("poff"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("rw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ],
      [
        sym("let"),
        [
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), sym("doff"), 0n],
            [sym("<"), sym("rb"), 0n],
            [sym("u>"), sym("rb"), 1048576n],
            [sym("u>"), sym("roff"), sym("rlen")],
            [sym("u>"), [sym("shl"), sym("rb"), 1n], [sym("-"), sym("rlen"), sym("roff")]],
            [sym("u>"), [sym("shl"), sym("rb"), 7n], sym("dlen")]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("rb"), 6n]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("in_p"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("!="), sym("dw"), sym("rw")],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), sym("in_p"), 0n],
                sym("dst"),
                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
              ]
            ],
            [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
            [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11n], sym("roff")]],
            [sym("k"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("poff"), 0n],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("rb")],
              [
                sym("store"),
                sym("i16"),
                [sym("i64->ptr"), sym("dp")],
                [sym("shl"), sym("k"), 7n],
                [sym("load"), sym("i16"), [sym("i64->ptr"), sym("rp")], [sym("shl"), sym("k"), 1n]]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("rb")],
              [
                sym("let*"),
                [
                  [sym("o"), sym("i64"), [sym("shl"), sym("k"), 7n]],
                  [
                    sym("cur"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("dp")], sym("o")]]
                  ],
                  [
                    sym("add"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i16"), [sym("i64->ptr"), sym("rp")], [sym("shl"), sym("k"), 1n]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("add"), 0n],
                  [
                    sym("store"),
                    sym("i16"),
                    [sym("i64->ptr"), sym("dp")],
                    sym("o"),
                    [sym("trunc"), sym("i16"), [sym("or"), sym("cur"), sym("add")]]
                  ]
                ]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Progressive s16 dequant range checker helper (flt 19 mode 5): verifies -1024 <= c*q <= 1023 on all non-DC-only blocks in AVX2! */
// local
function xaAirRtW1r5JpegProgSafeRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_jpeg_prog_safe",
    [
      [sym("dst"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("nblks"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("rw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ],
      [
        sym("let"),
        [
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("dlen"), 8n],
            [sym("<"), sym("plen"), 128n],
            [sym("<"), sym("nblks"), 0n],
            [sym("u>"), sym("nblks"), 1048576n],
            [sym("u>"), [sym("shl"), sym("nblks"), 7n], sym("rlen")]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("nblks"), 5n]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("in_p"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("!="), sym("dw"), sym("rw")],
                  [sym("!="), sym("dw"), sym("pw")],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), sym("in_p"), 0n],
                sym("dst"),
                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
              ]
            ],
            [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
            [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 11n]],
            [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]]
          ],
          [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dp")], 0n, [sym("trunc"), sym("i8"), 0n]],
          [
            sym("impl"),
            [sym("wasm32"), [sym("progn")]],
            [sym("windows"), [sym("progn")]],
            [sym("aarch64"), [sym("progn")]],
            [
              sym("portable"),
              [
                sym("let"),
                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl"), 4n], 0n],
                  [
                    sym("call-void"),
                    "rt_r5_png_unfilter_hw",
                    [sym("or"), 15n, [sym("shl"), 10n, 4n]],
                    sym("dp"),
                    sym("rp"),
                    sym("pp"),
                    sym("nblks")
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Checked R5 Progressive JPEG AC First (mode 0), AC Refine (mode 1), Strip IDCT (mode 2), DC (mode 3/4), SafeChk (mode 5) (flt 19). */
// local
function xaAirRtW1r5JpegProgExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_jpeg_prog_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("bpp_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("doff_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("roff_v")],
                  [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                ]
              ]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
          [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
          [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [sym("if"), [sym("u>"), sym("mode"), 5n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("if"),
          [sym("=="), sym("mode"), 5n],
          [
            sym("tailcall"),
            "rt_w1r5_jpeg_prog_safe",
            sym("dst"),
            sym("raw"),
            sym("prev"),
            sym("rb"),
            sym("affine")
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("mode"), 3n],
          [
            sym("tailcall"),
            "rt_w1r5_jpeg_prog_dc",
            sym("dst"),
            sym("doff"),
            sym("raw"),
            sym("roff"),
            sym("prev"),
            sym("poff"),
            sym("affine")
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("mode"), 4n],
          [
            sym("tailcall"),
            "rt_w1r5_jpeg_prog_dc_sc",
            sym("dst"),
            sym("doff"),
            sym("raw"),
            sym("roff"),
            sym("poff"),
            sym("rb"),
            sym("affine")
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("mode"), 2n],
          [
            sym("let"),
            [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), sym("rtg"), 5n],
                [
                  sym("and"),
                  [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n],
                  [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 184n]
                ]
              ],
              [sym("tailcall"), "rt_err_type_val"]
            ],
            [
              sym("let*"),
              [
                [
                  sym("rbytes"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n],
                    [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n], 2n]
                  ]
                ],
                [sym("bw"), sym("i64"), sym("doff")],
                [sym("by0"), sym("i64"), sym("roff")],
                [sym("nrows"), sym("i64"), sym("rb")],
                [sym("dst_off"), sym("i64"), sym("poff")]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("bw"), 1n],
                  [sym("u>"), sym("bw"), 4096n],
                  [sym("<"), sym("nrows"), 1n],
                  [sym("u>"), sym("nrows"), 4096n],
                  [sym("<"), sym("by0"), 0n],
                  [sym("u>"), sym("by0"), 65536n],
                  [sym("<"), sym("plen"), 192n],
                  [sym("<"), sym("dst_off"), 0n],
                  [sym("u>"), sym("dst_off"), sym("dlen")],
                  [
                    sym("u>"),
                    [sym("*"), [sym("*"), sym("bw"), sym("nrows")], 64n],
                    [sym("-"), sym("dlen"), sym("dst_off")]
                  ],
                  [
                    sym("u>"),
                    [sym("*"), [sym("*"), [sym("+"), sym("by0"), sym("nrows")], sym("bw")], 128n],
                    sym("rbytes")
                  ]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [
                sym("let"),
                [[sym("k"), sym("i64"), 0n], [sym("ok"), sym("i64"), 1n]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), 64n],
                  [
                    sym("if"),
                    [
                      sym("u>"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("pw"), 11n]], [sym("+"), 128n, sym("k")]]
                      ],
                      63n
                    ],
                    [sym("set!"), sym("ok"), 0n]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [sym("if"), [sym("=="), sym("ok"), 0n], [sym("tailcall"), "rt_prim_oob_val"]]
              ],
              [
                sym("if"),
                [sym("=="), sym("sb"), 2n],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("*"), sym("bw"), sym("nrows")]]]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("in_p"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("affine"), 0n],
                        [sym("!="), sym("sb"), 2n],
                        [sym("!="), sym("dw"), sym("rw")],
                        [sym("!="), sym("dw"), sym("pw")],
                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                      ],
                      1n,
                      0n
                    ]
                  ],
                  [
                    sym("out"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("!="), sym("in_p"), 0n],
                      sym("dst"),
                      [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                    ]
                  ],
                  [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("dst_off")]],
                  [
                    sym("rp"),
                    sym("i64"),
                    [
                      sym("+"),
                      [sym("+"), [sym("val->i64"), sym("raw")], 11n],
                      [sym("shl"), [sym("*"), sym("by0"), sym("bw")], 7n]
                    ]
                  ],
                  [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]]
                ],
                [
                  sym("impl"),
                  [sym("wasm32"), [sym("progn")]],
                  [sym("windows"), [sym("progn")]],
                  [sym("aarch64"), [sym("progn")]],
                  [
                    sym("portable"),
                    [
                      sym("let"),
                      [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 4n], 0n],
                        [
                          sym("let"),
                          [[sym("fbm"), sym("i64"), [sym("or"), 15n, [sym("or"), 128n, [sym("shl"), sym("bw"), 8n]]]]],
                          [
                            sym("call-void"),
                            "rt_r5_png_unfilter_hw",
                            sym("fbm"),
                            sym("dp"),
                            sym("rp"),
                            sym("pp"),
                            sym("nrows")
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), sym("out")]
              ]
            ]
          ],
          [
            sym("progn"),
            [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7n], 2n], [sym("tailcall"), "rt_err_type_val"]],
            [
              sym("let"),
              [
                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n]],
                [sym("st_off"), sym("i64"), sym("doff")],
                [sym("send"), sym("i64"), sym("roff")]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("dlen"), 64n],
                  [sym("u>"), sym("st_off"), [sym("-"), sym("dlen"), 64n]],
                  [sym("<"), sym("send"), 0n],
                  [sym("u>"), sym("send"), sym("rlen")],
                  [sym("u>"), sym("send"), 134217728n],
                  [sym("!="), sym("poff"), 0n],
                  [sym("<"), sym("plen"), 4608n]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 32n]],
              [
                sym("let*"),
                [
                  [
                    sym("in_p"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("affine"), 0n],
                        [sym("!="), sym("sb"), 2n],
                        [sym("!="), sym("dw"), sym("pw")],
                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                      ],
                      1n,
                      0n
                    ]
                  ],
                  [
                    sym("out"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("!="), sym("in_p"), 0n],
                      sym("dst"),
                      [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                    ]
                  ],
                  [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
                  [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14n]],
                  [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]],
                  [sym("pos0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("st_off")]],
                  [
                    sym("bc0"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 16n]]
                  ],
                  [
                    sym("blk0"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 24n]]
                  ],
                  [
                    sym("nblks"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 32n]]
                  ],
                  [
                    sym("eb0"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 40n]]
                  ],
                  [
                    sym("prm"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 48n]]
                  ],
                  [sym("ss"), sym("i64"), [sym("and"), sym("prm"), 63n]],
                  [sym("se"), sym("i64"), [sym("and"), [sym("shr"), sym("prm"), 8n], 63n]],
                  [sym("al"), sym("i64"), [sym("and"), [sym("shr"), sym("prm"), 16n], 15n]],
                  [sym("bw"), sym("i64"), [sym("and"), [sym("shr"), sym("prm"), 24n], 65535n]],
                  [sym("cbw"), sym("i64"), [sym("and"), [sym("shr"), sym("prm"), 40n], 65535n]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("st_off"), 56n], 0n],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), sym("pos0"), 0n],
                    [sym("u>"), sym("pos0"), sym("send")],
                    [sym("u>"), sym("bc0"), 63n],
                    [sym("<"), sym("nblks"), 1n],
                    [sym("u>"), sym("nblks"), 16777216n],
                    [sym("<"), sym("blk0"), 0n],
                    [sym("u>"), sym("blk0"), sym("nblks")],
                    [sym("<"), sym("eb0"), 0n],
                    [sym("<"), sym("ss"), 1n],
                    [sym(">"), sym("ss"), sym("se")],
                    [sym(">"), sym("se"), 63n],
                    [sym(">"), sym("al"), 13n],
                    [sym("<"), sym("bw"), 1n],
                    [sym("<"), sym("cbw"), 1n],
                    [sym(">"), sym("cbw"), sym("bw")]
                  ],
                  [sym("ret"), sym("out")]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("cbh"),
                      sym("i64"),
                      [sym("udiv"), [sym("+"), sym("nblks"), [sym("-"), sym("cbw"), 1n]], sym("cbw")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u>"), [sym("*"), sym("cbh"), sym("bw")], [sym("shr"), sym("st_off"), 7n]],
                    [sym("ret"), sym("out")]
                  ]
                ],
                [
                  sym("impl"),
                  [sym("wasm32"), [sym("progn")]],
                  [sym("windows"), [sym("progn")]],
                  [sym("aarch64"), [sym("progn")]],
                  [
                    sym("portable"),
                    [
                      sym("let"),
                      [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                        [
                          sym("let"),
                          [
                            [
                              sym("fbm"),
                              sym("i64"),
                              [
                                sym("or"),
                                15n,
                                [sym("or"), [sym("shl"), [sym("+"), 6n, sym("mode")], 4n], [sym("shl"), sym("send"), 8n]]
                              ]
                            ]
                          ],
                          [
                            sym("call-void"),
                            "rt_r5_png_unfilter_hw",
                            sym("fbm"),
                            sym("dp"),
                            sym("rp"),
                            sym("pp"),
                            sym("st_off")
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), sym("out")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Whole-plane (rb==0) or single-row sliding-window (rb==1 no-top, rb==2 has-top at slot 1) normal VP8 loop filter (flt=20 mode=7). */
// local
function xaAirRtW1r5Vp8LpfPlaneRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8_lpf_plane",
    [
      [sym("dst"), sym("val")],
      [sym("is_y"), sym("i64")],
      [sym("raw"), sym("val")],
      [sym("mbw"), sym("i64")],
      [sym("mbh"), sym("i64")],
      [sym("rb"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("rw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ],
      [
        sym("let*"),
        [
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("paired"), sym("i64"), [sym("if"), [sym(">="), sym("is_y"), 2n], 1n, 0n]],
          [sym("uv_in_yuv"), sym("i64"), [sym("if"), [sym("=="), sym("is_y"), 3n], 1n, 0n]],
          [sym("sz"), sym("i64"), [sym("if"), [sym("=="), sym("is_y"), 1n], 16n, 8n]],
          [sym("st"), sym("i64"), [sym("*"), sym("mbw"), sym("sz")]],
          [sym("s4"), sym("i64"), [sym("shl"), sym("st"), 2n]],
          [sym("sl_mode"), sym("i64"), [sym("if"), [sym("!="), sym("rb"), 0n], 1n, 0n]],
          [sym("rows"), sym("i64"), [sym("if"), [sym("!="), sym("sl_mode"), 0n], 1n, sym("mbh")]],
          [
            sym("base_off"),
            sym("i64"),
            [sym("if"), [sym("!="), sym("uv_in_yuv"), 0n], [sym("*"), 96n, sym("st")], 0n]
          ],
          [
            sym("need_rows"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("paired"), 0n],
              6n,
              [sym("if"), [sym("!="), sym("sl_mode"), 0n], 2n, sym("mbh")]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u>"), sym("rb"), 2n],
            [sym("u>"), sym("is_y"), 3n],
            [sym("and"), [sym("!="), sym("paired"), 0n], [sym("=="), sym("sl_mode"), 0n]],
            [sym("<"), sym("mbw"), 1n],
            [sym("u>"), sym("mbw"), 1024n],
            [sym("<"), sym("rows"), 1n],
            [sym("u>"), sym("rows"), 1024n],
            [sym("u>"), [sym("shl"), [sym("*"), sym("mbw"), sym("rows")], 2n], sym("rlen")],
            [
              sym("u>"),
              [sym("+"), sym("base_off"), [sym("*"), [sym("*"), sym("need_rows"), sym("sz")], sym("st")]],
              sym("dlen")
            ]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("*"), sym("mbw"), sym("rows")]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("in_p"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("!="), sym("dw"), sym("rw")],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), sym("in_p"), 0n],
                sym("dst"),
                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
              ]
            ],
            [
              sym("dp_b"),
              sym("i64"),
              [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("base_off")]
            ],
            [sym("mp_b"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 11n]],
            [sym("use_hw"), sym("i64"), 0n],
            [sym("pl_i"), sym("i64"), 0n],
            [sym("n_pl"), sym("i64"), [sym("if"), [sym("!="), sym("paired"), 0n], 2n, 1n]]
          ],
          [
            sym("impl"),
            [
              sym("wasm32"),
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n],
                [sym("set!"), sym("use_hw"), 1n]
              ]
            ],
            [sym("windows"), [sym("progn")]],
            [
              sym("aarch64"),
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                [sym("set!"), sym("use_hw"), 1n]
              ]
            ],
            [
              sym("portable"),
              [
                sym("let"),
                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl"), 4n], 0n],
                  [sym("set!"), sym("use_hw"), 2n],
                  [sym("if"), [sym("!="), [sym("and"), sym("fl"), 8n], 0n], [sym("set!"), sym("use_hw"), 1n]]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("use_hw"), 0n],
            [
              sym("impl"),
              [sym("wasm32"), [sym("progn")]],
              [sym("windows"), [sym("progn")]],
              [
                sym("aarch64"),
                [
                  sym("let*"),
                  [
                    [sym("ft"), sym("i64"), [sym("if"), [sym("=="), sym("rb"), 2n], 1n, 0n]],
                    [
                      sym("base_p"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("!="), sym("sl_mode"), 0n],
                        [sym("+"), sym("dp_b"), [sym("*"), sym("sz"), sym("st")]],
                        sym("dp_b")
                      ]
                    ],
                    [
                      sym("cmd"),
                      sym("i64"),
                      [
                        sym("or"),
                        720896n,
                        [
                          sym("or"),
                          [sym("shl"), [sym("if"), [sym("=="), sym("is_y"), 1n], 1n, 0n], 20n],
                          [
                            sym("or"),
                            [sym("shl"), sym("mbw"), 21n],
                            [
                              sym("or"),
                              [sym("shl"), sym("rows"), 32n],
                              [sym("or"), [sym("shl"), sym("ft"), 43n], [sym("shl"), sym("paired"), 44n]]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("cmd"), sym("base_p"), sym("st"), sym("mp_b")],
                  [sym("ret"), sym("out")]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("let*"),
                  [
                    [sym("ft"), sym("i64"), [sym("if"), [sym("=="), sym("rb"), 2n], 1n, 0n]],
                    [
                      sym("base_p"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("!="), sym("sl_mode"), 0n],
                        [sym("+"), sym("dp_b"), [sym("*"), sym("sz"), sym("st")]],
                        sym("dp_b")
                      ]
                    ],
                    [
                      sym("cmd"),
                      sym("i64"),
                      [
                        sym("or"),
                        720896n,
                        [
                          sym("or"),
                          [sym("shl"), [sym("if"), [sym("=="), sym("is_y"), 1n], 1n, 0n], 20n],
                          [
                            sym("or"),
                            [sym("shl"), sym("mbw"), 21n],
                            [
                              sym("or"),
                              [sym("shl"), sym("rows"), 32n],
                              [sym("or"), [sym("shl"), sym("ft"), 43n], [sym("shl"), sym("paired"), 44n]]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("cmd"), sym("base_p"), sym("st"), sym("mp_b")],
                  [sym("ret"), sym("out")]
                ]
              ]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("pl_i"), sym("n_pl")],
            [
              sym("let"),
              [
                [sym("mby"), sym("i64"), 0n],
                [
                  sym("pl_off"),
                  sym("i64"),
                  [sym("*"), [sym("*"), [sym("*"), sym("pl_i"), 3n], sym("sz")], sym("st")]
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("mby"), sym("rows")],
                [
                  sym("let"),
                  [
                    [sym("mbx"), sym("i64"), 0n],
                    [
                      sym("row_p"),
                      sym("i64"),
                      [
                        sym("+"),
                        [sym("+"), sym("dp_b"), sym("pl_off")],
                        [
                          sym("*"),
                          [sym("*"), [sym("if"), [sym("!="), sym("sl_mode"), 0n], 1n, sym("mby")], sym("sz")],
                          sym("st")
                        ]
                      ]
                    ],
                    [
                      sym("do_top"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("!="), sym("sl_mode"), 0n],
                        [sym("if"), [sym("=="), sym("rb"), 2n], 1n, 0n],
                        [sym("if"), [sym(">"), sym("mby"), 0n], 1n, 0n]
                      ]
                    ],
                    [sym("hm"), sym("i64"), [sym("shl"), sym("use_hw"), 12n]],
                    [sym("sc"), sym("i64"), [sym("shl"), sym("sz"), 4n]]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("mbx"), sym("mbw")],
                    [
                      sym("let*"),
                      [
                        [
                          sym("mi"),
                          sym("i64"),
                          [sym("shl"), [sym("+"), [sym("*"), sym("mby"), sym("mbw")], sym("mbx")], 2n]
                        ],
                        [
                          sym("lvl"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("mp_b")], sym("mi")]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("lvl"), 0n],
                        [
                          sym("let*"),
                          [
                            [
                              sym("il"),
                              sym("i64"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("mp_b")], [sym("+"), sym("mi"), 1n]]
                              ]
                            ],
                            [
                              sym("hev"),
                              sym("i64"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("mp_b")], [sym("+"), sym("mi"), 2n]]
                              ]
                            ],
                            [
                              sym("sk"),
                              sym("i64"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("mp_b")], [sym("+"), sym("mi"), 3n]]
                              ]
                            ],
                            [sym("blim"), sym("i64"), [sym("+"), [sym("shl"), sym("lvl"), 1n], sym("il")]],
                            [
                              sym("mb_blh"),
                              sym("i64"),
                              [
                                sym("or"),
                                [sym("shl"), [sym("+"), sym("blim"), 4n], 16n],
                                [sym("or"), [sym("shl"), sym("il"), 8n], sym("hev")]
                              ]
                            ],
                            [
                              sym("in_blh"),
                              sym("i64"),
                              [sym("or"), [sym("shl"), sym("blim"), 16n], [sym("or"), [sym("shl"), sym("il"), 8n], sym("hev")]]
                            ],
                            [sym("p"), sym("i64"), [sym("+"), sym("row_p"), [sym("*"), sym("mbx"), sym("sz")]]]
                          ],
                          [
                            sym("if"),
                            [sym("!="), sym("use_hw"), 0n],
                            [
                              sym("progn"),
                              [
                                sym("if"),
                                [sym(">"), sym("mbx"), 0n],
                                [
                                  sym("call-void"),
                                  "rt_r5_vp8_lpf_hw",
                                  [sym("or"), sym("hm"), [sym("or"), 1n, sym("sc")]],
                                  sym("p"),
                                  sym("st"),
                                  sym("mb_blh")
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("=="), sym("sk"), 0n],
                                [
                                  sym("progn"),
                                  [
                                    sym("call-void"),
                                    "rt_r5_vp8_lpf_hw",
                                    [sym("or"), sym("hm"), [sym("or"), 3n, sym("sc")]],
                                    [sym("+"), sym("p"), 4n],
                                    sym("st"),
                                    sym("in_blh")
                                  ],
                                  [
                                    sym("if"),
                                    [sym("=="), sym("sz"), 16n],
                                    [
                                      sym("progn"),
                                      [
                                        sym("call-void"),
                                        "rt_r5_vp8_lpf_hw",
                                        [sym("or"), sym("hm"), [sym("or"), 3n, sym("sc")]],
                                        [sym("+"), sym("p"), 8n],
                                        sym("st"),
                                        sym("in_blh")
                                      ],
                                      [
                                        sym("call-void"),
                                        "rt_r5_vp8_lpf_hw",
                                        [sym("or"), sym("hm"), [sym("or"), 3n, sym("sc")]],
                                        [sym("+"), sym("p"), 12n],
                                        sym("st"),
                                        sym("in_blh")
                                      ]
                                    ]
                                  ]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("!="), sym("do_top"), 0n],
                                [
                                  sym("call-void"),
                                  "rt_r5_vp8_lpf_hw",
                                  [sym("or"), sym("hm"), [sym("or"), 0n, sym("sc")]],
                                  sym("p"),
                                  sym("st"),
                                  sym("mb_blh")
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("=="), sym("sk"), 0n],
                                [
                                  sym("progn"),
                                  [
                                    sym("call-void"),
                                    "rt_r5_vp8_lpf_hw",
                                    [sym("or"), sym("hm"), [sym("or"), 2n, sym("sc")]],
                                    [sym("+"), sym("p"), sym("s4")],
                                    sym("st"),
                                    sym("in_blh")
                                  ],
                                  [
                                    sym("if"),
                                    [sym("=="), sym("sz"), 16n],
                                    [
                                      sym("progn"),
                                      [
                                        sym("call-void"),
                                        "rt_r5_vp8_lpf_hw",
                                        [sym("or"), sym("hm"), [sym("or"), 2n, sym("sc")]],
                                        [sym("+"), sym("p"), [sym("shl"), sym("s4"), 1n]],
                                        sym("st"),
                                        sym("in_blh")
                                      ],
                                      [
                                        sym("call-void"),
                                        "rt_r5_vp8_lpf_hw",
                                        [sym("or"), sym("hm"), [sym("or"), 2n, sym("sc")]],
                                        [sym("+"), sym("p"), [sym("*"), 3n, sym("s4")]],
                                        sym("st"),
                                        sym("in_blh")
                                      ]
                                    ]
                                  ]
                                ]
                              ]
                            ],
                            [
                              sym("progn"),
                              [
                                sym("if"),
                                [sym(">"), sym("mbx"), 0n],
                                [sym("call-void"), "rt_w1r5_vp8_lpf_sw", 1n, sym("p"), sym("st"), sym("sz"), sym("mb_blh")]
                              ],
                              [
                                sym("if"),
                                [sym("=="), sym("sk"), 0n],
                                [
                                  sym("progn"),
                                  [
                                    sym("call-void"),
                                    "rt_w1r5_vp8_lpf_sw",
                                    3n,
                                    [sym("+"), sym("p"), 4n],
                                    sym("st"),
                                    sym("sz"),
                                    sym("in_blh")
                                  ],
                                  [
                                    sym("if"),
                                    [sym("=="), sym("sz"), 16n],
                                    [
                                      sym("progn"),
                                      [
                                        sym("call-void"),
                                        "rt_w1r5_vp8_lpf_sw",
                                        3n,
                                        [sym("+"), sym("p"), 8n],
                                        sym("st"),
                                        16n,
                                        sym("in_blh")
                                      ],
                                      [
                                        sym("call-void"),
                                        "rt_w1r5_vp8_lpf_sw",
                                        3n,
                                        [sym("+"), sym("p"), 12n],
                                        sym("st"),
                                        16n,
                                        sym("in_blh")
                                      ]
                                    ]
                                  ]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("!="), sym("do_top"), 0n],
                                [sym("call-void"), "rt_w1r5_vp8_lpf_sw", 0n, sym("p"), sym("st"), sym("sz"), sym("mb_blh")]
                              ],
                              [
                                sym("if"),
                                [sym("=="), sym("sk"), 0n],
                                [
                                  sym("progn"),
                                  [
                                    sym("call-void"),
                                    "rt_w1r5_vp8_lpf_sw",
                                    2n,
                                    [sym("+"), sym("p"), sym("s4")],
                                    sym("st"),
                                    sym("sz"),
                                    sym("in_blh")
                                  ],
                                  [
                                    sym("if"),
                                    [sym("=="), sym("sz"), 16n],
                                    [
                                      sym("progn"),
                                      [
                                        sym("call-void"),
                                        "rt_w1r5_vp8_lpf_sw",
                                        2n,
                                        [sym("+"), sym("p"), [sym("shl"), sym("s4"), 1n]],
                                        sym("st"),
                                        16n,
                                        sym("in_blh")
                                      ],
                                      [
                                        sym("call-void"),
                                        "rt_w1r5_vp8_lpf_sw",
                                        2n,
                                        [sym("+"), sym("p"), [sym("*"), 3n, sym("s4")]],
                                        sym("st"),
                                        16n,
                                        sym("in_blh")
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
                    [sym("set!"), sym("mbx"), [sym("+"), sym("mbx"), 1n]]
                  ]
                ],
                [sym("set!"), sym("mby"), [sym("+"), sym("mby"), 1n]]
              ]
            ],
            [sym("set!"), sym("pl_i"), [sym("+"), sym("pl_i"), 1n]]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Whole-row VP8 Partition 0 intra-mode bool-decoder helper (flt=20 mode=8): writes meta[mb_w*20] directly into v8tab[1456..]! */
// local
function xaAirRtW1r5Vp8P0RowRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8_p0_row",
    [
      [sym("dst"), sym("val")],
      [sym("p0_off"), sym("i64")],
      [sym("raw"), sym("val")],
      [sym("send"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]]
      ],
      [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7n], 2n], [sym("tailcall"), "rt_err_type_val"]],
      [
        sym("let"),
        [
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("dlen"), 2440n],
            [sym("<"), sym("p0_off"), 1456n],
            [sym("u>"), sym("p0_off"), [sym("-"), sym("dlen"), 984n]],
            [sym("<"), sym("send"), 0n],
            [sym("u>"), sym("send"), sym("rlen")],
            [sym("u>"), sym("send"), 134217728n]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 64n]],
        [
          sym("let*"),
          [
            [
              sym("in_p"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), sym("in_p"), 0n],
                sym("dst"),
                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
              ]
            ],
            [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
            [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14n]],
            [sym("pos0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], sym("p0_off")]],
            [
              sym("rng0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("p0_off"), 16n]]
            ],
            [
              sym("bits0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("p0_off"), 24n]]
            ],
            [
              sym("mbw"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("p0_off"), 40n]]
            ],
            [sym("ok"), sym("i64"), 1n],
            [sym("k"), sym("i64"), 0n]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("p0_off"), 56n], 0n],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("pos0"), 0n],
              [sym("u>"), sym("pos0"), sym("send")],
              [sym("<"), sym("rng0"), 128n],
              [sym("u>"), sym("rng0"), 256n],
              [sym("<"), sym("bits0"), -8n],
              [sym(">"), sym("bits0"), 52n],
              [sym("<"), sym("mbw"), 1n],
              [sym("u>"), sym("mbw"), 1024n],
              [sym("u>"), [sym("+"), 1456n, [sym("*"), sym("mbw"), 20n]], sym("p0_off")],
              [sym("u>"), [sym("+"), [sym("+"), sym("p0_off"), 984n], [sym("shl"), sym("mbw"), 2n]], sym("dlen")]
            ],
            [sym("set!"), sym("ok"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("ok"), 1n],
            [
              sym("progn"),
              [
                sym("while"),
                [sym("<"), sym("k"), 18n],
                [
                  sym("let"),
                  [
                    [
                      sym("tv"),
                      sym("i64"),
                      [
                        sym("sext"),
                        sym("i64"),
                        [
                          sym("load"),
                          sym("i8"),
                          [sym("i64->ptr"), sym("dp")],
                          [sym("+"), [sym("+"), sym("p0_off"), 964n], sym("k")]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("tv"), -9n], [sym(">"), sym("tv"), 8n]],
                    [sym("set!"), sym("ok"), 0n]
                  ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ],
              [sym("set!"), sym("k"), 0n],
              [
                sym("let"),
                [[sym("nt"), sym("i64"), [sym("shl"), sym("mbw"), 2n]]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("nt")],
                  [
                    sym("if"),
                    [
                      sym("u>"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("load"),
                          sym("i8"),
                          [sym("i64->ptr"), sym("dp")],
                          [sym("+"), [sym("+"), sym("p0_off"), 984n], sym("k")]
                        ]
                      ],
                      9n
                    ],
                    [sym("set!"), sym("ok"), 0n]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("ok"), 1n],
            [
              sym("impl"),
              [sym("wasm32"), [sym("progn")]],
              [sym("windows"), [sym("progn")]],
              [
                sym("aarch64"),
                [
                  sym("if"),
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                  [
                    sym("let"),
                    [[sym("fbm"), sym("i64"), [sym("or"), 589824n, [sym("shl"), sym("send"), 20n]]]],
                    [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("p0_off")]
                  ]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("let"),
                  [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                    [
                      sym("let"),
                      [[sym("fbm"), sym("i64"), [sym("or"), 589824n, [sym("shl"), sym("send"), 20n]]]],
                      [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("p0_off")]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Checked R5 VP8 Lossy Macroblock Token Bool-Decoder (mode 0) + 4x4 IDCT Add (mode 1/2/3) + Row/Plane (mode 4..8) (flt 20). */
// local
function xaAirRtW1r5Vp8ExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("bpp_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("doff_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("roff_v")],
                  [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                ]
              ]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
          [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
          [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [sym("if"), [sym("u>"), sym("mode"), 8n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("if"),
          [sym("=="), sym("mode"), 8n],
          [
            sym("tailcall"),
            "rt_w1r5_vp8_p0_row",
            sym("dst"),
            sym("doff"),
            sym("raw"),
            sym("roff"),
            sym("affine")
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("mode"), 7n],
          [
            sym("tailcall"),
            "rt_w1r5_vp8_lpf_plane",
            sym("dst"),
            sym("doff"),
            sym("raw"),
            sym("roff"),
            sym("poff"),
            sym("rb"),
            sym("affine")
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("mode"), 5n], [sym("=="), sym("mode"), 6n]],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("rw"), 7n], 5n],
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
              ],
              [sym("tailcall"), "rt_err_type_val"]
            ],
            [
              sym("let*"),
              [
                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
                [sym("kind"), sym("i64"), [sym("and"), sym("poff"), 3n]],
                [sym("ht"), sym("i64"), [sym("and"), [sym("shr"), sym("poff"), 2n], 1n]],
                [sym("mbw"), sym("i64"), [sym("shr"), sym("poff"), 4n]],
                [sym("dn"), sym("i64"), sym("rb")],
                [sym("stride"), sym("i64"), sym("roff")],
                [sym("pxh"), sym("i64"), [sym("if"), [sym("=="), sym("kind"), 0n], 16n, 8n]],
                [sym("mbb"), sym("i64"), [sym("and"), [sym("+"), 71n, [sym("shl"), sym("mbw"), 1n]], -8n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym(">"), sym("kind"), 2n],
                  [sym("<"), sym("mbw"), 1n],
                  [sym("u>"), sym("mbw"), 1024n],
                  [sym("<"), sym("dn"), 0n],
                  [sym("u>"), sym("dn"), sym("mbw")],
                  [sym("<"), sym("stride"), [sym("*"), sym("mbw"), sym("pxh")]],
                  [sym("u>"), sym("stride"), 32767n],
                  [sym("u>"), sym("doff"), sym("dlen")],
                  [sym("and"), [sym("!="), sym("ht"), 0n], [sym("u<"), sym("doff"), sym("stride")]],
                  [
                    sym("u>"),
                    [
                      sym("+"),
                      [sym("*"), [sym("-"), sym("pxh"), 1n], sym("stride")],
                      [sym("*"), sym("mbw"), sym("pxh")]
                    ],
                    [sym("-"), sym("dlen"), sym("doff")]
                  ],
                  [sym("u>"), [sym("+"), 1456n, [sym("*"), sym("mbw"), 20n]], sym("plen")],
                  [sym("u>"), [sym("+"), sym("mbb"), [sym("*"), sym("dn"), 896n]], sym("rlen")]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [sym("if"), [sym("=="), sym("dn"), 0n], [sym("ret"), sym("dst")]],
              [
                sym("if"),
                [sym("=="), sym("sb"), 2n],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("*"), sym("dn"), 4n]]]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("in_p"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("affine"), 0n],
                        [sym("!="), sym("sb"), 2n],
                        [sym("!="), sym("dw"), sym("rw")],
                        [sym("!="), sym("dw"), sym("pw")],
                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                      ],
                      1n,
                      0n
                    ]
                  ],
                  [
                    sym("out"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("!="), sym("in_p"), 0n],
                      sym("dst"),
                      [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                    ]
                  ],
                  [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
                  [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 11n]],
                  [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]]
                ],
                [
                  sym("impl"),
                  [sym("wasm32"), [sym("progn")]],
                  [sym("windows"), [sym("progn")]],
                  [sym("aarch64"), [sym("progn")]],
                  [
                    sym("portable"),
                    [
                      sym("let"),
                      [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                        [
                          sym("let"),
                          [
                            [
                              sym("arg"),
                              sym("i64"),
                              [
                                sym("or"),
                                sym("kind"),
                                [
                                  sym("or"),
                                  [sym("shl"), sym("ht"), 2n],
                                  [
                                    sym("or"),
                                    [sym("shl"), sym("mbw"), 4n],
                                    [sym("or"), [sym("shl"), sym("dn"), 16n], [sym("shl"), sym("stride"), 28n]]
                                  ]
                                ]
                              ]
                            ]
                          ],
                          [
                            sym("call-void"),
                            "rt_r5_vp8_lpf_hw",
                            [sym("or"), 458752n, [sym("shl"), sym("arg"), 19n]],
                            sym("dp"),
                            sym("rp"),
                            sym("pp")
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), sym("out")]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("mode"), 0n], [sym("=="), sym("mode"), 4n]],
          [
            sym("progn"),
            [sym("if"), [sym("!="), [sym("and"), sym("rw"), 7n], 2n], [sym("tailcall"), "rt_err_type_val"]],
            [
              sym("let*"),
              [
                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n]],
                [sym("mbw0"), sym("i64"), [sym("if"), [sym("=="), sym("mode"), 0n], sym("rb"), 1n]],
                [
                  sym("st_off"),
                  sym("i64"),
                  [sym("if"), [sym("=="), sym("mode"), 0n], [sym("*"), 1152n, sym("mbw0")], 0n]
                ],
                [
                  sym("lf_off"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("mode"), 0n],
                    [
                      sym("+"),
                      [sym("+"), sym("st_off"), 96n],
                      [sym("and"), [sym("+"), [sym("shl"), sym("mbw0"), 1n], 7n], -8n]
                    ],
                    0n
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), sym("poff"), 0n],
                  [sym("<"), sym("roff"), 0n],
                  [sym("u>"), sym("roff"), sym("rlen")],
                  [sym("u>"), sym("roff"), 134217728n],
                  [
                    sym("if"),
                    [sym("=="), sym("mode"), 0n],
                    [
                      sym("or"),
                      [sym("u>"), sym("doff"), 1n],
                      [sym("<"), sym("mbw0"), 1n],
                      [sym("u>"), sym("mbw0"), 1024n],
                      [sym("u>"), [sym("+"), sym("lf_off"), [sym("shl"), sym("mbw0"), 2n]], sym("dlen")],
                      [sym("u>"), [sym("+"), 1456n, [sym("*"), sym("mbw0"), 20n]], sym("plen")]
                    ],
                    [
                      sym("or"),
                      [sym("!="), sym("doff"), 0n],
                      [sym("<"), sym("dlen"), 64n],
                      [sym("<"), sym("plen"), 1456n]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 128n]],
              [
                sym("let*"),
                [
                  [
                    sym("in_p"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("affine"), 0n],
                        [sym("!="), sym("sb"), 2n],
                        [sym("!="), sym("dw"), sym("pw")],
                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                      ],
                      1n,
                      0n
                    ]
                  ],
                  [
                    sym("out"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("!="), sym("in_p"), 0n],
                      sym("dst"),
                      [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                    ]
                  ],
                  [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
                  [sym("sp"), sym("i64"), [sym("+"), sym("dp"), sym("st_off")]],
                  [sym("rp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("raw")], 14n]],
                  [sym("pp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("prev")], 11n]],
                  [sym("pos0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]],
                  [sym("rng0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16n]],
                  [sym("bits0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24n]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56n, 0n],
                [
                  sym("let"),
                  [[sym("ok"), sym("i64"), 1n], [sym("k"), sym("i64"), 0n]],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("<"), sym("pos0"), 0n],
                      [sym("u>"), sym("pos0"), sym("roff")],
                      [sym("<"), sym("rng0"), 128n],
                      [sym("u>"), sym("rng0"), 256n],
                      [sym("<"), sym("bits0"), -8n],
                      [sym(">"), sym("bits0"), 52n]
                    ],
                    [sym("set!"), sym("ok"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("mode"), 4n],
                    [
                      sym("let*"),
                      [
                        [sym("mbw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], 32n]],
                        [sym("mbb"), sym("i64"), [sym("and"), [sym("+"), 71n, [sym("shl"), sym("mbw"), 1n]], -8n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("<"), sym("mbw"), 1n],
                          [sym("u>"), sym("mbw"), 1024n],
                          [sym("u>"), [sym("+"), 1456n, [sym("*"), sym("mbw"), 20n]], sym("plen")],
                          [sym("u>"), [sym("+"), sym("mbb"), [sym("*"), sym("mbw"), 896n]], sym("dlen")]
                        ],
                        [sym("set!"), sym("ok"), 0n]
                      ]
                    ]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), 16n],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [
                          sym("u>"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1312n, sym("k")]]
                          ],
                          15n
                        ],
                        [
                          sym("u>"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1328n, sym("k")]]
                          ],
                          231n
                        ]
                      ],
                      [sym("set!"), sym("ok"), 0n]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ],
                  [sym("set!"), sym("k"), 0n],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), 25n],
                    [
                      sym("let"),
                      [
                        [
                          sym("nzb"),
                          sym("i64"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pp")], [sym("+"), 1344n, sym("k")]]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("u>"), [sym("and"), sym("nzb"), 15n], 8n],
                          [sym("u>"), [sym("shr"), sym("nzb"), 4n], 8n]
                        ],
                        [sym("set!"), sym("ok"), 0n]
                      ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("ok"), 1n],
                    [
                      sym("impl"),
                      [sym("wasm32"), [sym("progn")]],
                      [sym("windows"), [sym("progn")]],
                      [
                        sym("aarch64"),
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("=="), sym("mode"), 0n],
                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n]
                          ],
                          [
                            sym("let"),
                            [
                              [
                                sym("fbm"),
                                sym("i64"),
                                [
                                  sym("or"),
                                  65536n,
                                  [
                                    sym("or"),
                                    [sym("shl"), sym("doff"), 20n],
                                    [sym("or"), [sym("shl"), sym("mbw0"), 21n], [sym("shl"), sym("roff"), 32n]]
                                  ]
                                ]
                              ]
                            ],
                            [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp")]
                          ]
                        ]
                      ],
                      [
                        sym("portable"),
                        [
                          sym("let"),
                          [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                          [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                            [
                              sym("let"),
                              [
                                [
                                  sym("fbm"),
                                  sym("i64"),
                                  [
                                    sym("if"),
                                    [sym("=="), sym("mode"), 4n],
                                    [sym("or"), 327680n, [sym("shl"), sym("roff"), 19n]],
                                    [
                                      sym("or"),
                                      65536n,
                                      [
                                        sym("or"),
                                        [sym("shl"), sym("doff"), 20n],
                                        [sym("or"), [sym("shl"), sym("mbw0"), 21n], [sym("shl"), sym("roff"), 32n]]
                                      ]
                                    ]
                                  ]
                                ]
                              ],
                              [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp")]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), sym("out")]
              ]
            ]
          ],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("rw"), 7n], 5n],
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
              ],
              [sym("tailcall"), "rt_err_type_val"]
            ],
            [
              sym("let*"),
              [
                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
                [sym("stride"), sym("i64"), sym("roff")],
                [
                  sym("hpx"),
                  sym("i64"),
                  [sym("if"), [sym("=="), sym("mode"), 1n], 16n, [sym("if"), [sym("=="), sym("mode"), 2n], 8n, 4n]]
                ],
                [sym("wpx"), sym("i64"), sym("hpx")]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("rlen"), 896n],
                  [sym("u>"), sym("poff"), [sym("-"), sym("rlen"), 896n]],
                  [sym("<"), sym("stride"), sym("wpx")],
                  [sym("u>"), sym("stride"), 65536n],
                  [sym("u>"), sym("doff"), sym("dlen")],
                  [
                    sym("u>"),
                    [sym("+"), [sym("*"), [sym("-"), sym("hpx"), 1n], sym("stride")], sym("wpx")],
                    [sym("-"), sym("dlen"), sym("doff")]
                  ],
                  [
                    sym("and"),
                    [sym("=="), sym("mode"), 2n],
                    [sym("and"), [sym("!="), sym("rb"), 16n], [sym("!="), sym("rb"), 20n]]
                  ],
                  [sym("and"), [sym("=="), sym("mode"), 3n], [sym("u>"), sym("rb"), 23n]]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 16n]],
              [
                sym("let*"),
                [
                  [
                    sym("in_p"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("affine"), 0n],
                        [sym("!="), sym("sb"), 2n],
                        [sym("!="), sym("dw"), sym("rw")],
                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                      ],
                      1n,
                      0n
                    ]
                  ],
                  [
                    sym("out"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("!="), sym("in_p"), 0n],
                      sym("dst"),
                      [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                    ]
                  ],
                  [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
                  [sym("rp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("raw")], 11n], sym("poff")]]
                ],
                [
                  sym("impl"),
                  [sym("wasm32"), [sym("progn")]],
                  [sym("windows"), [sym("progn")]],
                  [sym("aarch64"), [sym("progn")]],
                  [
                    sym("portable"),
                    [
                      sym("let"),
                      [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                        [
                          sym("let"),
                          [
                            [
                              sym("fbm"),
                              sym("i64"),
                              [
                                sym("or"),
                                196608n,
                                [
                                  sym("or"),
                                  [sym("shl"), sym("mode"), 20n],
                                  [sym("shl"), [sym("if"), [sym("=="), sym("mode"), 1n], 0n, sym("rb")], 23n]
                                ]
                              ]
                            ]
                          ],
                          [sym("call-void"), "rt_r5_vp8_lpf_hw", sym("fbm"), sym("dp"), sym("rp"), sym("stride")]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), sym("out")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Checked PNG row unfilter core (flt 0..6 ONLY; zero references to JPEG/WebP/color/inflate extensions). */
// local
function xaAirRtW1r5PngCoreRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_png_core",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("let"),
        [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7n]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("rtg"), 2n],
            [
              sym("or"),
              [sym("!="), sym("rtg"), 5n],
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
            ]
          ],
          [sym("tailcall"), "rt_err_type_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
            0n
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("doff_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("roff_v")],
                  [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                ]
              ],
              7n
            ],
            0n
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]],
            [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
            [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
            [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
            [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
            [
              sym("rlen"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("rtg"), 2n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]
              ]
            ],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
            [
              sym("bpp_ok"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("bpp"), 1n],
                  [sym("=="), sym("bpp"), 2n],
                  [sym("=="), sym("bpp"), 3n],
                  [sym("=="), sym("bpp"), 4n],
                  [sym("=="), sym("bpp"), 6n],
                  [sym("=="), sym("bpp"), 8n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("uprev"),
              sym("i64"),
              [sym("if"), [sym("and"), [sym(">="), sym("flt"), 2n], [sym("<="), sym("flt"), 4n]], 1n, 0n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("flt"), 6n],
              [sym("=="), sym("bpp_ok"), 0n],
              [sym("u>"), sym("doff"), sym("dlen")],
              [sym("u>"), sym("rb"), [sym("-"), sym("dlen"), sym("doff")]],
              [sym("u>"), sym("roff"), sym("rlen")],
              [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
              [sym("u>"), sym("poff"), sym("plen")],
              [
                sym("and"),
                [sym("!="), sym("uprev"), 0n],
                [sym("u>"), sym("rb"), [sym("-"), sym("plen"), sym("poff")]]
              ]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [sym("if"), [sym("=="), sym("rb"), 0n], [sym("ret"), sym("dst")]],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("rb"), 5n]]]
          ],
          [
            sym("let*"),
            [
              [
                sym("p_ov"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("uprev"), 0n],
                    [sym("=="), sym("dw"), sym("pw")],
                    [
                      sym("or"),
                      [
                        sym("and"),
                        [sym("u<"), sym("poff"), sym("doff")],
                        [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("rb")]
                      ],
                      [
                        sym("and"),
                        [sym("u<="), sym("doff"), sym("poff")],
                        [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("rb")]
                      ]
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("r_bwd"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("rtg"), 5n],
                    [sym("=="), sym("dw"), sym("rw")],
                    [sym("u<"), sym("roff"), sym("doff")],
                    [sym("u<"), [sym("-"), sym("doff"), sym("roff")], sym("rb")]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("=="), sym("p_ov"), 0n],
                    [sym("=="), sym("r_bwd"), 0n],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("dst"),
                  [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                ]
              ],
              [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
              [
                sym("rp"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("=="), sym("rtg"), 2n], 14n, 11n]],
                  sym("roff")
                ]
              ],
              [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11n], sym("poff")]],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("flt"), 0n],
              [
                sym("if"),
                [sym("=="), sym("dp"), sym("rp")],
                [sym("set!"), sym("done"), sym("rb")],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("!="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("raw")]],
                    [sym("u<="), [sym("+"), sym("doff"), sym("rb")], sym("roff")],
                    [sym("u<="), [sym("+"), sym("roff"), sym("rb")], sym("doff")]
                  ],
                  [
                    sym("progn"),
                    [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("rp")], sym("rb")],
                    [sym("set!"), sym("done"), sym("rb")]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("disj"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("=="), sym("rtg"), 2n],
                        [sym("!="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("raw")]],
                        [sym("u<="), [sym("+"), sym("doff"), sym("rb")], sym("roff")],
                        [sym("u<="), [sym("+"), sym("roff"), sym("rb")], sym("doff")]
                      ],
                      4096n,
                      0n
                    ]
                  ],
                  [
                    sym("fb"),
                    sym("i64"),
                    [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4n], sym("disj")]]
                  ]
                ],
                [
                  sym("impl"),
                  [
                    sym("wasm32"),
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("hd"),
                            sym("i64"),
                            [
                              sym("call"),
                              "rt_r5_png_unfilter_hw",
                              [sym("or"), sym("fb"), 256n],
                              sym("dp"),
                              sym("rp"),
                              sym("pp"),
                              sym("rb")
                            ]
                          ]
                        ],
                        [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                      ]
                    ]
                  ],
                  [sym("windows"), [sym("progn")]],
                  [
                    sym("aarch64"),
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("hd"),
                            sym("i64"),
                            [
                              sym("call"),
                              "rt_r5_png_unfilter_hw",
                              [sym("or"), sym("fb"), 256n],
                              sym("dp"),
                              sym("rp"),
                              sym("pp"),
                              sym("rb")
                            ]
                          ]
                        ],
                        [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                      ]
                    ]
                  ],
                  [
                    sym("portable"),
                    [
                      sym("let"),
                      [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                        [
                          sym("let*"),
                          [
                            [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4n], 0n], 2n, 1n]],
                            [
                              sym("hd"),
                              sym("i64"),
                              [
                                sym("call"),
                                "rt_r5_png_unfilter_hw",
                                [sym("or"), sym("fb"), [sym("shl"), sym("hm"), 8n]],
                                sym("dp"),
                                sym("rp"),
                                sym("pp"),
                                sym("rb")
                              ]
                            ]
                          ],
                          [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("done"), sym("rb")],
              [
                sym("call-void"),
                "rt_w1r5_png_unfilter_sw",
                sym("flt"),
                sym("bpp"),
                sym("dp"),
                sym("rp"),
                sym("pp"),
                sym("rb"),
                sym("done")
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** General fallback R5 dispatcher (used only when flt is unknown at compile time or via `apply`). */
// local
function xaAirRtW1r5PngRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_png_unfilter",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), [sym("and"), [sym("val->i64"), sym("flt_v")], 7n], 0n],
        [sym("u>"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n], 6n]
      ],
      [
        sym("let"),
        [[sym("f0"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]]],
        [
          sym("if"),
          [sym("=="), sym("f0"), 13n],
          [
            sym("tailcall"),
            "rt_w1r5_inflate_ext",
            sym("flt_v"),
            sym("bpp_v"),
            sym("dst"),
            sym("doff_v"),
            sym("raw"),
            sym("roff_v"),
            sym("prev"),
            sym("poff_v"),
            sym("rb_v"),
            sym("affine")
          ],
          [
            sym("if"),
            [sym("=="), sym("f0"), 14n],
            [
              sym("tailcall"),
              "rt_w1r5_jpeg_emit_ext",
              sym("flt_v"),
              sym("bpp_v"),
              sym("dst"),
              sym("doff_v"),
              sym("raw"),
              sym("roff_v"),
              sym("prev"),
              sym("poff_v"),
              sym("rb_v"),
              sym("affine")
            ],
            [
              sym("if"),
              [sym("=="), sym("f0"), 15n],
              [
                sym("tailcall"),
                "rt_w1r5_jpeg_enc_row_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
              ],
              [
                sym("if"),
                [sym("=="), sym("f0"), 16n],
                [
                  sym("tailcall"),
                  "rt_w1r5_jpeg_dec_ext",
                  sym("flt_v"),
                  sym("bpp_v"),
                  sym("dst"),
                  sym("doff_v"),
                  sym("raw"),
                  sym("roff_v"),
                  sym("prev"),
                  sym("poff_v"),
                  sym("rb_v"),
                  sym("affine")
                ],
                [
                  sym("if"),
                  [sym("=="), sym("f0"), 17n],
                  [
                    sym("tailcall"),
                    "rt_w1r5_vp8l_dec_ext",
                    sym("flt_v"),
                    sym("bpp_v"),
                    sym("dst"),
                    sym("doff_v"),
                    sym("raw"),
                    sym("roff_v"),
                    sym("prev"),
                    sym("poff_v"),
                    sym("rb_v"),
                    sym("affine")
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("f0"), 18n],
                    [
                      sym("tailcall"),
                      "rt_w1r5_vp8l_xform_u8_ext",
                      sym("flt_v"),
                      sym("bpp_v"),
                      sym("dst"),
                      sym("doff_v"),
                      sym("raw"),
                      sym("roff_v"),
                      sym("prev"),
                      sym("poff_v"),
                      sym("rb_v"),
                      sym("affine")
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("f0"), 19n],
                      [
                        sym("tailcall"),
                        "rt_w1r5_jpeg_prog_ext",
                        sym("flt_v"),
                        sym("bpp_v"),
                        sym("dst"),
                        sym("doff_v"),
                        sym("raw"),
                        sym("roff_v"),
                        sym("prev"),
                        sym("poff_v"),
                        sym("rb_v"),
                        sym("affine")
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("f0"), 20n],
                        [
                          sym("tailcall"),
                          "rt_w1r5_vp8_ext",
                          sym("flt_v"),
                          sym("bpp_v"),
                          sym("dst"),
                          sym("doff_v"),
                          sym("raw"),
                          sym("roff_v"),
                          sym("prev"),
                          sym("poff_v"),
                          sym("rb_v"),
                          sym("affine")
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym(">="), sym("f0"), 9n], [sym("<="), sym("f0"), 11n]],
                          [
                            sym("tailcall"),
                            "rt_w1r5_color_ext",
                            sym("flt_v"),
                            sym("bpp_v"),
                            sym("dst"),
                            sym("doff_v"),
                            sym("raw"),
                            sym("roff_v"),
                            sym("prev"),
                            sym("poff_v"),
                            sym("rb_v"),
                            sym("affine")
                          ],
                          [
                            sym("tailcall"),
                            "rt_w1r5_media_ext",
                            sym("flt_v"),
                            sym("bpp_v"),
                            sym("dst"),
                            sym("doff_v"),
                            sym("raw"),
                            sym("roff_v"),
                            sym("prev"),
                            sym("poff_v"),
                            sym("rb_v"),
                            sym("affine")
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
      sym("tailcall"),
      "rt_w1r5_png_core",
      sym("flt_v"),
      sym("bpp_v"),
      sym("dst"),
      sym("doff_v"),
      sym("raw"),
      sym("roff_v"),
      sym("prev"),
      sym("poff_v"),
      sym("rb_v"),
      sym("affine")
    ]
  ];
}

/** Portable helper: byte-wise floor average of two packed u32 ARGB words. */
// local
function xaAirRtW1r5Vp8lAvg2Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8l_avg2",
    [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("ret"),
      [
        sym("+"),
        [sym("and"), sym("a"), sym("b")],
        [sym("and"), [sym("shr"), [sym("xor"), sym("a"), sym("b")], 1n], 2139062143n]
      ]
    ]
  ];
}

/** Portable helper: byte-wise modular add of two packed u32 ARGB words. */
// local
function xaAirRtW1r5Vp8lAddRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8l_add",
    [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("ret"),
      [
        sym("and"),
        [
          sym("xor"),
          [sym("+"), [sym("and"), sym("a"), 2139062143n], [sym("and"), sym("b"), 2139062143n]],
          [sym("and"), [sym("xor"), sym("a"), sym("b")], 2155905152n]
        ],
        4294967295n
      ]
    ]
  ];
}

/** Portable helper: sum of absolute channel differences between two packed u32 ARGB words. */
// local
function xaAirRtW1r5Vp8lSadRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8l_sad",
    [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("d0"), sym("i64"), [sym("-"), [sym("and"), sym("a"), 255n], [sym("and"), sym("b"), 255n]]],
        [
          sym("d1"),
          sym("i64"),
          [
            sym("-"),
            [sym("and"), [sym("shr"), sym("a"), 8n], 255n],
            [sym("and"), [sym("shr"), sym("b"), 8n], 255n]
          ]
        ],
        [
          sym("d2"),
          sym("i64"),
          [
            sym("-"),
            [sym("and"), [sym("shr"), sym("a"), 16n], 255n],
            [sym("and"), [sym("shr"), sym("b"), 16n], 255n]
          ]
        ],
        [
          sym("d3"),
          sym("i64"),
          [
            sym("-"),
            [sym("and"), [sym("shr"), sym("a"), 24n], 255n],
            [sym("and"), [sym("shr"), sym("b"), 24n], 255n]
          ]
        ],
        [
          sym("s0"),
          sym("i64"),
          [sym("if"), [sym("<"), sym("d0"), 0n], [sym("-"), 0n, sym("d0")], sym("d0")]
        ],
        [
          sym("s1"),
          sym("i64"),
          [sym("if"), [sym("<"), sym("d1"), 0n], [sym("-"), 0n, sym("d1")], sym("d1")]
        ],
        [
          sym("s2"),
          sym("i64"),
          [sym("if"), [sym("<"), sym("d2"), 0n], [sym("-"), 0n, sym("d2")], sym("d2")]
        ],
        [
          sym("s3"),
          sym("i64"),
          [sym("if"), [sym("<"), sym("d3"), 0n], [sym("-"), 0n, sym("d3")], sym("d3")]
        ]
      ],
      [sym("ret"), [sym("+"), [sym("+"), sym("s0"), sym("s1")], [sym("+"), sym("s2"), sym("s3")]]]
    ]
  ];
}

/** Portable helper: ClampAddSubtractFull (mode 12) or ClampAddSubtractHalf (mode 13) per channel. */
// local
function xaAirRtW1r5Vp8lClampRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8l_clamp",
    [
      [sym("mode"), sym("i64")],
      [sym("l"), sym("i64")],
      [sym("tp"), sym("i64")],
      [sym("tl"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("out"), sym("i64"), 0n], [sym("sh"), sym("i64"), 0n]],
      [
        sym("while"),
        [sym("<"), sym("sh"), 32n],
        [
          sym("let*"),
          [
            [sym("lc"), sym("i64"), [sym("and"), [sym("shr"), sym("l"), sym("sh")], 255n]],
            [sym("tc"), sym("i64"), [sym("and"), [sym("shr"), sym("tp"), sym("sh")], 255n]],
            [sym("tlc"), sym("i64"), [sym("and"), [sym("shr"), sym("tl"), sym("sh")], 255n]],
            [sym("v"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("mode"), 12n],
            [sym("set!"), sym("v"), [sym("-"), [sym("+"), sym("lc"), sym("tc")], sym("tlc")]],
            [
              sym("let*"),
              [
                [sym("av"), sym("i64"), [sym("shr"), [sym("+"), sym("lc"), sym("tc")], 1n]],
                [sym("df"), sym("i64"), [sym("-"), sym("av"), sym("tlc")]],
                [
                  sym("tr"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("<"), sym("df"), 0n],
                    [sym("-"), 0n, [sym("shr"), [sym("-"), 0n, sym("df")], 1n]],
                    [sym("shr"), sym("df"), 1n]
                  ]
                ]
              ],
              [sym("set!"), sym("v"), [sym("+"), sym("av"), sym("tr")]]
            ]
          ],
          [sym("if"), [sym("<"), sym("v"), 0n], [sym("set!"), sym("v"), 0n]],
          [sym("if"), [sym(">"), sym("v"), 255n], [sym("set!"), sym("v"), 255n]],
          [sym("set!"), sym("out"), [sym("or"), sym("out"), [sym("shl"), sym("v"), sym("sh")]]]
        ],
        [sym("set!"), sym("sh"), [sym("+"), sym("sh"), 8n]]
      ],
      [sym("ret"), sym("out")]
    ]
  ];
}

/** Portable exact scalar VP8L inverse transform (op 0..14) on live LE 0xAARRGGBB i32-vec payload. */
// local
function xaAirRtW1r5Vp8lSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8l_xform_sw",
    [[sym("op"), sym("i64")], [sym("dp"), sym("i64")], [sym("pp"), sym("i64")], [sym("px"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("i"), sym("i64"), 0n]],
      [
        sym("if"),
        [sym("=="), sym("op"), 0n],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("px")],
          [
            sym("let*"),
            [
              [sym("off"), sym("i64"), [sym("shl"), sym("i"), 2n]],
              [
                sym("w"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], sym("off")]]
              ],
              [sym("g"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 8n], 255n]],
              [sym("b"), sym("i64"), [sym("and"), [sym("+"), [sym("and"), sym("w"), 255n], sym("g")], 255n]],
              [
                sym("r"),
                sym("i64"),
                [sym("and"), [sym("+"), [sym("and"), [sym("shr"), sym("w"), 16n], 255n], sym("g")], 255n]
              ],
              [
                sym("nw"),
                sym("i64"),
                [sym("or"), [sym("and"), sym("w"), 4278255360n], [sym("or"), sym("b"), [sym("shl"), sym("r"), 16n]]]
              ]
            ],
            [
              sym("store"),
              sym("i32"),
              [sym("i64->ptr"), sym("dp")],
              sym("off"),
              [sym("trunc"), sym("i32"), sym("nw")]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 14n],
          [
            sym("let*"),
            [
              [
                sym("k"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], 0n]]
              ],
              [sym("g2r"), sym("i64"), [sym("sar"), [sym("shl"), [sym("and"), sym("k"), 255n], 56n], 56n]],
              [
                sym("g2b"),
                sym("i64"),
                [sym("sar"), [sym("shl"), [sym("and"), [sym("shr"), sym("k"), 8n], 255n], 56n], 56n]
              ],
              [
                sym("r2b"),
                sym("i64"),
                [sym("sar"), [sym("shl"), [sym("and"), [sym("shr"), sym("k"), 16n], 255n], 56n], 56n]
              ]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("px")],
              [
                sym("let*"),
                [
                  [sym("off"), sym("i64"), [sym("shl"), sym("i"), 2n]],
                  [
                    sym("w"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], sym("off")]]
                  ],
                  [
                    sym("gs"),
                    sym("i64"),
                    [sym("sar"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 8n], 255n], 56n], 56n]
                  ],
                  [
                    sym("r"),
                    sym("i64"),
                    [
                      sym("and"),
                      [
                        sym("+"),
                        [sym("and"), [sym("shr"), sym("w"), 16n], 255n],
                        [sym("sar"), [sym("*"), sym("g2r"), sym("gs")], 5n]
                      ],
                      255n
                    ]
                  ],
                  [sym("rs"), sym("i64"), [sym("sar"), [sym("shl"), sym("r"), 56n], 56n]],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("and"),
                      [
                        sym("+"),
                        [sym("and"), sym("w"), 255n],
                        [
                          sym("+"),
                          [sym("sar"), [sym("*"), sym("g2b"), sym("gs")], 5n],
                          [sym("sar"), [sym("*"), sym("r2b"), sym("rs")], 5n]
                        ]
                      ],
                      255n
                    ]
                  ],
                  [
                    sym("nw"),
                    sym("i64"),
                    [sym("or"), [sym("and"), sym("w"), 4278255360n], [sym("or"), sym("b"), [sym("shl"), sym("r"), 16n]]]
                  ]
                ],
                [
                  sym("store"),
                  sym("i32"),
                  [sym("i64->ptr"), sym("dp")],
                  sym("off"),
                  [sym("trunc"), sym("i32"), sym("nw")]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("px")],
            [
              sym("let*"),
              [
                [sym("off"), sym("i64"), [sym("shl"), sym("i"), 2n]],
                [
                  sym("res"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], sym("off")]]
                ],
                [sym("p"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("=="), sym("op"), 1n],
                [
                  sym("set!"),
                  sym("p"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("op"), 2n],
                  [
                    sym("set!"),
                    sym("p"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("op"), 3n],
                    [
                      sym("set!"),
                      sym("p"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 8n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("op"), 4n],
                      [
                        sym("set!"),
                        sym("p"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("op"), 5n],
                        [
                          sym("let"),
                          [
                            [
                              sym("l"),
                              sym("i64"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4n]]
                              ]
                            ],
                            [
                              sym("tp"),
                              sym("i64"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4n]]
                              ]
                            ],
                            [
                              sym("tr"),
                              sym("i64"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 8n]]
                              ]
                            ]
                          ],
                          [
                            sym("set!"),
                            sym("p"),
                            [
                              sym("call"),
                              "rt_w1r5_vp8l_avg2",
                              [sym("call"), "rt_w1r5_vp8l_avg2", sym("l"), sym("tr")],
                              sym("tp")
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("op"), 6n],
                          [
                            sym("set!"),
                            sym("p"),
                            [
                              sym("call"),
                              "rt_w1r5_vp8l_avg2",
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4n]]
                              ],
                              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("op"), 7n],
                            [
                              sym("set!"),
                              sym("p"),
                              [
                                sym("call"),
                                "rt_w1r5_vp8l_avg2",
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4n]]
                                ],
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4n]]
                                ]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("=="), sym("op"), 8n],
                              [
                                sym("set!"),
                                sym("p"),
                                [
                                  sym("call"),
                                  "rt_w1r5_vp8l_avg2",
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]],
                                  [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4n]]
                                  ]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("=="), sym("op"), 9n],
                                [
                                  sym("set!"),
                                  sym("p"),
                                  [
                                    sym("call"),
                                    "rt_w1r5_vp8l_avg2",
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4n]]
                                    ],
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 8n]]
                                    ]
                                  ]
                                ],
                                [
                                  sym("if"),
                                  [sym("=="), sym("op"), 10n],
                                  [
                                    sym("let"),
                                    [
                                      [
                                        sym("a1"),
                                        sym("i64"),
                                        [
                                          sym("call"),
                                          "rt_w1r5_vp8l_avg2",
                                          [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4n]]
                                          ],
                                          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                                        ]
                                      ],
                                      [
                                        sym("a2"),
                                        sym("i64"),
                                        [
                                          sym("call"),
                                          "rt_w1r5_vp8l_avg2",
                                          [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4n]]
                                          ],
                                          [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 8n]]
                                          ]
                                        ]
                                      ]
                                    ],
                                    [sym("set!"), sym("p"), [sym("call"), "rt_w1r5_vp8l_avg2", sym("a1"), sym("a2")]]
                                  ],
                                  [
                                    sym("if"),
                                    [sym("=="), sym("op"), 11n],
                                    [
                                      sym("let*"),
                                      [
                                        [
                                          sym("l"),
                                          sym("i64"),
                                          [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4n]]
                                          ]
                                        ],
                                        [
                                          sym("tl"),
                                          sym("i64"),
                                          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                                        ],
                                        [
                                          sym("tp"),
                                          sym("i64"),
                                          [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4n]]
                                          ]
                                        ],
                                        [sym("pl"), sym("i64"), [sym("call"), "rt_w1r5_vp8l_sad", sym("tp"), sym("tl")]],
                                        [sym("pt"), sym("i64"), [sym("call"), "rt_w1r5_vp8l_sad", sym("l"), sym("tl")]]
                                      ],
                                      [sym("set!"), sym("p"), [sym("if"), [sym("<"), sym("pl"), sym("pt")], sym("l"), sym("tp")]]
                                    ],
                                    [
                                      sym("let"),
                                      [
                                        [
                                          sym("l"),
                                          sym("i64"),
                                          [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("dp")], [sym("-"), sym("off"), 4n]]
                                          ]
                                        ],
                                        [
                                          sym("tl"),
                                          sym("i64"),
                                          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], sym("off")]]
                                        ],
                                        [
                                          sym("tp"),
                                          sym("i64"),
                                          [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pp")], [sym("+"), sym("off"), 4n]]
                                          ]
                                        ]
                                      ],
                                      [
                                        sym("set!"),
                                        sym("p"),
                                        [sym("call"), "rt_w1r5_vp8l_clamp", sym("op"), sym("l"), sym("tp"), sym("tl")]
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
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("dp")],
                sym("off"),
                [sym("trunc"), sym("i32"), [sym("call"), "rt_w1r5_vp8l_add", sym("res"), sym("p")]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ]
    ]
  ];
}

/** Checked VP8L inverse transform entrypoint: validates tags, wrap-free bounds, aliasing, fuel, and dispatches HW. */
// local
function xaAirRtW1r5Vp8lRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8l_xform",
    [
      [sym("op_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("px_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 184n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 184n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("pw")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("op_v")], 7n], 0n],
        [sym("tailcall"), "rt_w1d_err_not_num_val"]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("doff_v")],
              [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("px_v")]]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("op"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("op_v")], 3n]],
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
          [sym("px"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("px_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u>"), sym("op"), 14n],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("u>"), sym("px"), [sym("-"), sym("dlen"), sym("doff")]],
            [sym("u>"), sym("poff"), sym("plen")]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("px"), 0n], [sym("ret"), sym("dst")]],
        [
          sym("let"),
          [
            [
              sym("rd_l"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("op"), 1n],
                  [sym("=="), sym("op"), 5n],
                  [sym("=="), sym("op"), 6n],
                  [sym("=="), sym("op"), 7n],
                  [sym("=="), sym("op"), 10n],
                  [sym("=="), sym("op"), 11n],
                  [sym("=="), sym("op"), 12n],
                  [sym("=="), sym("op"), 13n]
                ],
                1n,
                0n
              ]
            ],
            [sym("pspan"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("rd_l"), 0n], [sym("<"), sym("doff"), 1n]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("=="), sym("op"), 14n],
            [
              sym("progn"),
              [sym("if"), [sym("u>="), sym("poff"), sym("plen")], [sym("tailcall"), "rt_prim_oob_val"]],
              [sym("set!"), sym("pspan"), 1n]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("op"), 4n], [sym("=="), sym("op"), 6n]],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("u>"), sym("px"), [sym("-"), sym("plen"), sym("poff")]],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("set!"), sym("pspan"), sym("px")]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("op"), 2n],
                  [sym("=="), sym("op"), 7n],
                  [sym("=="), sym("op"), 8n],
                  [sym("=="), sym("op"), 11n],
                  [sym("=="), sym("op"), 12n],
                  [sym("=="), sym("op"), 13n]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("u>="), sym("poff"), sym("plen")],
                      [sym("u>"), sym("px"), [sym("-"), [sym("-"), sym("plen"), sym("poff")], 1n]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                  ],
                  [sym("set!"), sym("pspan"), [sym("+"), sym("px"), 1n]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("op"), 3n],
                    [sym("=="), sym("op"), 5n],
                    [sym("=="), sym("op"), 9n],
                    [sym("=="), sym("op"), 10n]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("<"), sym("plen"), 2n],
                        [sym("u>"), sym("poff"), [sym("-"), sym("plen"), 2n]],
                        [sym("u>"), sym("px"), [sym("-"), [sym("-"), sym("plen"), 2n], sym("poff")]]
                      ],
                      [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("set!"), sym("pspan"), [sym("+"), sym("px"), 2n]]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("px"), 4n]]]
          ],
          [
            sym("let*"),
            [
              [
                sym("p_ov"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">"), sym("pspan"), 0n],
                    [sym("=="), sym("dw"), sym("pw")],
                    [
                      sym("or"),
                      [
                        sym("and"),
                        [sym("u<"), sym("poff"), sym("doff")],
                        [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("pspan")]
                      ],
                      [
                        sym("and"),
                        [sym("u<="), sym("doff"), sym("poff")],
                        [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("px")]
                      ]
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("=="), sym("p_ov"), 0n],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("dst"),
                  [sym("call"), "rt_w1f_clone_i32v", sym("dst"), sym("dlen"), sym("sb")]
                ]
              ],
              [
                sym("dp"),
                sym("i64"),
                [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], [sym("shl"), sym("doff"), 2n]]
              ],
              [
                sym("pp"),
                sym("i64"),
                [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11n], [sym("shl"), sym("poff"), 2n]]
              ],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("if"),
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("hd"),
                        sym("i64"),
                        [sym("call"), "rt_r5_vp8l_xform_hw", [sym("or"), sym("op"), 256n], sym("dp"), sym("pp"), sym("px")]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ],
              [sym("windows"), [sym("progn")]],
              [
                sym("aarch64"),
                [
                  sym("if"),
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("hd"),
                        sym("i64"),
                        [sym("call"), "rt_r5_vp8l_xform_hw", [sym("or"), sym("op"), 256n], sym("dp"), sym("pp"), sym("px")]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("let"),
                  [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                    [
                      sym("let*"),
                      [
                        [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4n], 0n], 2n, 1n]],
                        [
                          sym("hd"),
                          sym("i64"),
                          [
                            sym("call"),
                            "rt_r5_vp8l_xform_hw",
                            [sym("or"), sym("op"), [sym("shl"), sym("hm"), 8n]],
                            sym("dp"),
                            sym("pp"),
                            sym("px")
                          ]
                        ]
                      ],
                      [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("done"), sym("px")],
              [
                sym("call-void"),
                "rt_w1r5_vp8l_xform_sw",
                sym("op"),
                [sym("+"), sym("dp"), [sym("shl"), sym("done"), 2n]],
                [
                  sym("if"),
                  [sym("=="), sym("op"), 14n],
                  sym("pp"),
                  [sym("+"), sym("pp"), [sym("shl"), sym("done"), 2n]]
                ],
                [sym("-"), sym("px"), sym("done")]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Helper: clamp a signed i64 sample to [0, 255]. */
// local
function xaAirRtW1r5Clamp255Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_clamp255",
    [[sym("v"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("<"), sym("v"), 0n], [sym("ret"), 0n]],
    [sym("if"), [sym(">"), sym("v"), 255n], [sym("ret"), 255n]],
    [sym("ret"), sym("v")]
  ];
}

/** Exact 64-bit scalar Loeffler 8x8 IDCT (Pass 1 cols into stack scratch, Pass 2 rows into packed i32 dst). */
// local
function xaAirRtW1r5IdctSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_idct8x8_sw",
    [[sym("dp"), sym("i64")], [sym("stride4"), sym("i64")], [sym("cp"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("ws"), sym("ptr"), [sym("alloca"), 512n]],
        [sym("c"), sym("i64"), 0n],
        [sym("r"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<"), sym("c"), 8n],
        [
          sym("let*"),
          [
            [sym("b"), sym("i64"), [sym("shl"), sym("c"), 3n]],
            [sym("d0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], sym("b")]],
            [
              sym("d1"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 64n]]
            ],
            [
              sym("d2"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 128n]]
            ],
            [
              sym("d3"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 192n]]
            ],
            [
              sym("d4"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 256n]]
            ],
            [
              sym("d5"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 320n]]
            ],
            [
              sym("d6"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 384n]]
            ],
            [
              sym("d7"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("+"), sym("b"), 448n]]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("or"),
                [sym("or"), [sym("or"), sym("d1"), sym("d2")], [sym("or"), sym("d3"), sym("d4")]],
                [sym("or"), [sym("or"), sym("d5"), sym("d6")], sym("d7")]
              ],
              0n
            ],
            [
              sym("let"),
              [[sym("dc"), sym("i64"), [sym("shl"), sym("d0"), 2n]]],
              [sym("store"), sym("i64"), sym("ws"), sym("b"), sym("dc")],
              [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 64n], sym("dc")],
              [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 128n], sym("dc")],
              [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 192n], sym("dc")],
              [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 256n], sym("dc")],
              [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 320n], sym("dc")],
              [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 384n], sym("dc")],
              [sym("store"), sym("i64"), sym("ws"), [sym("+"), sym("b"), 448n], sym("dc")]
            ],
            [
              sym("let*"),
              [
                [sym("z1"), sym("i64"), [sym("*"), [sym("+"), sym("d2"), sym("d6")], 4433n]],
                [sym("tmp2"), sym("i64"), [sym("+"), sym("z1"), [sym("*"), sym("d6"), -15137n]]],
                [sym("tmp3"), sym("i64"), [sym("+"), sym("z1"), [sym("*"), sym("d2"), 6270n]]],
                [sym("tmp0"), sym("i64"), [sym("shl"), [sym("+"), sym("d0"), sym("d4")], 13n]],
                [sym("tmp1"), sym("i64"), [sym("shl"), [sym("-"), sym("d0"), sym("d4")], 13n]],
                [sym("t10"), sym("i64"), [sym("+"), sym("tmp0"), sym("tmp3")]],
                [sym("t13"), sym("i64"), [sym("-"), sym("tmp0"), sym("tmp3")]],
                [sym("t11"), sym("i64"), [sym("+"), sym("tmp1"), sym("tmp2")]],
                [sym("t12"), sym("i64"), [sym("-"), sym("tmp1"), sym("tmp2")]],
                [sym("oz1"), sym("i64"), [sym("+"), sym("d7"), sym("d1")]],
                [sym("oz2"), sym("i64"), [sym("+"), sym("d5"), sym("d3")]],
                [sym("oz3"), sym("i64"), [sym("+"), sym("d7"), sym("d3")]],
                [sym("oz4"), sym("i64"), [sym("+"), sym("d5"), sym("d1")]],
                [sym("oz5"), sym("i64"), [sym("*"), [sym("+"), sym("oz3"), sym("oz4")], 9633n]],
                [sym("mz1"), sym("i64"), [sym("*"), sym("oz1"), -7373n]],
                [sym("mz2"), sym("i64"), [sym("*"), sym("oz2"), -20995n]],
                [sym("mz3"), sym("i64"), [sym("+"), [sym("*"), sym("oz3"), -16069n], sym("oz5")]],
                [sym("mz4"), sym("i64"), [sym("+"), [sym("*"), sym("oz4"), -3196n], sym("oz5")]],
                [
                  sym("s0"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("d7"), 2446n], [sym("+"), sym("mz1"), sym("mz3")]]
                ],
                [
                  sym("s1"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("d5"), 16819n], [sym("+"), sym("mz2"), sym("mz4")]]
                ],
                [
                  sym("s2"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("d3"), 25172n], [sym("+"), sym("mz2"), sym("mz3")]]
                ],
                [
                  sym("s3"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("d1"), 12299n], [sym("+"), sym("mz1"), sym("mz4")]]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ws"),
                sym("b"),
                [sym("sar"), [sym("+"), [sym("+"), sym("t10"), sym("s3")], 1024n], 11n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ws"),
                [sym("+"), sym("b"), 64n],
                [sym("sar"), [sym("+"), [sym("+"), sym("t11"), sym("s2")], 1024n], 11n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ws"),
                [sym("+"), sym("b"), 128n],
                [sym("sar"), [sym("+"), [sym("+"), sym("t12"), sym("s1")], 1024n], 11n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ws"),
                [sym("+"), sym("b"), 192n],
                [sym("sar"), [sym("+"), [sym("+"), sym("t13"), sym("s0")], 1024n], 11n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ws"),
                [sym("+"), sym("b"), 256n],
                [sym("sar"), [sym("+"), [sym("-"), sym("t13"), sym("s0")], 1024n], 11n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ws"),
                [sym("+"), sym("b"), 320n],
                [sym("sar"), [sym("+"), [sym("-"), sym("t12"), sym("s1")], 1024n], 11n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ws"),
                [sym("+"), sym("b"), 384n],
                [sym("sar"), [sym("+"), [sym("-"), sym("t11"), sym("s2")], 1024n], 11n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ws"),
                [sym("+"), sym("b"), 448n],
                [sym("sar"), [sym("+"), [sym("-"), sym("t10"), sym("s3")], 1024n], 11n]
              ]
            ]
          ]
        ],
        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
      ],
      [
        sym("while"),
        [sym("<"), sym("r"), 8n],
        [
          sym("let*"),
          [
            [sym("rb"), sym("i64"), [sym("shl"), sym("r"), 6n]],
            [sym("doff"), sym("i64"), [sym("shl"), [sym("*"), sym("r"), sym("stride4")], 2n]],
            [sym("w0"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), sym("rb")]],
            [sym("w1"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 8n]]],
            [sym("w2"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 16n]]],
            [sym("w3"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 24n]]],
            [sym("w4"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 32n]]],
            [sym("w5"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 40n]]],
            [sym("w6"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 48n]]],
            [sym("w7"), sym("i64"), [sym("load"), sym("i64"), sym("ws"), [sym("+"), sym("rb"), 56n]]]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("or"),
                [sym("or"), [sym("or"), sym("w1"), sym("w2")], [sym("or"), sym("w3"), sym("w4")]],
                [sym("or"), [sym("or"), sym("w5"), sym("w6")], sym("w7")]
              ],
              0n
            ],
            [
              sym("let*"),
              [
                [
                  sym("v"),
                  sym("i64"),
                  [sym("call"), "rt_w1r5_clamp255", [sym("+"), 128n, [sym("sar"), [sym("+"), sym("w0"), 16n], 5n]]]
                ],
                [
                  sym("pw"),
                  sym("i64"),
                  [
                    sym("or"),
                    sym("v"),
                    [
                      sym("or"),
                      [sym("shl"), sym("v"), 8n],
                      [sym("or"), [sym("shl"), sym("v"), 16n], [sym("shl"), sym("v"), 24n]]
                    ]
                  ]
                ]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("dp")],
                sym("doff"),
                [sym("trunc"), sym("i32"), sym("pw")]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("dp")],
                [sym("+"), sym("doff"), 4n],
                [sym("trunc"), sym("i32"), sym("pw")]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("z1"), sym("i64"), [sym("*"), [sym("+"), sym("w2"), sym("w6")], 4433n]],
                [sym("tmp2"), sym("i64"), [sym("+"), sym("z1"), [sym("*"), sym("w6"), -15137n]]],
                [sym("tmp3"), sym("i64"), [sym("+"), sym("z1"), [sym("*"), sym("w2"), 6270n]]],
                [sym("tmp0"), sym("i64"), [sym("shl"), [sym("+"), sym("w0"), sym("w4")], 13n]],
                [sym("tmp1"), sym("i64"), [sym("shl"), [sym("-"), sym("w0"), sym("w4")], 13n]],
                [sym("t10"), sym("i64"), [sym("+"), sym("tmp0"), sym("tmp3")]],
                [sym("t13"), sym("i64"), [sym("-"), sym("tmp0"), sym("tmp3")]],
                [sym("t11"), sym("i64"), [sym("+"), sym("tmp1"), sym("tmp2")]],
                [sym("t12"), sym("i64"), [sym("-"), sym("tmp1"), sym("tmp2")]],
                [sym("oz1"), sym("i64"), [sym("+"), sym("w7"), sym("w1")]],
                [sym("oz2"), sym("i64"), [sym("+"), sym("w5"), sym("w3")]],
                [sym("oz3"), sym("i64"), [sym("+"), sym("w7"), sym("w3")]],
                [sym("oz4"), sym("i64"), [sym("+"), sym("w5"), sym("w1")]],
                [sym("oz5"), sym("i64"), [sym("*"), [sym("+"), sym("oz3"), sym("oz4")], 9633n]],
                [sym("mz1"), sym("i64"), [sym("*"), sym("oz1"), -7373n]],
                [sym("mz2"), sym("i64"), [sym("*"), sym("oz2"), -20995n]],
                [sym("mz3"), sym("i64"), [sym("+"), [sym("*"), sym("oz3"), -16069n], sym("oz5")]],
                [sym("mz4"), sym("i64"), [sym("+"), [sym("*"), sym("oz4"), -3196n], sym("oz5")]],
                [
                  sym("s0"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("w7"), 2446n], [sym("+"), sym("mz1"), sym("mz3")]]
                ],
                [
                  sym("s1"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("w5"), 16819n], [sym("+"), sym("mz2"), sym("mz4")]]
                ],
                [
                  sym("s2"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("w3"), 25172n], [sym("+"), sym("mz2"), sym("mz3")]]
                ],
                [
                  sym("s3"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("w1"), 12299n], [sym("+"), sym("mz1"), sym("mz4")]]
                ],
                [
                  sym("p0"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), 128n, [sym("sar"), [sym("+"), [sym("+"), sym("t10"), sym("s3")], 131072n], 18n]]
                  ]
                ],
                [
                  sym("p1"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), 128n, [sym("sar"), [sym("+"), [sym("+"), sym("t11"), sym("s2")], 131072n], 18n]]
                  ]
                ],
                [
                  sym("p2"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), 128n, [sym("sar"), [sym("+"), [sym("+"), sym("t12"), sym("s1")], 131072n], 18n]]
                  ]
                ],
                [
                  sym("p3"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), 128n, [sym("sar"), [sym("+"), [sym("+"), sym("t13"), sym("s0")], 131072n], 18n]]
                  ]
                ],
                [
                  sym("p4"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), 128n, [sym("sar"), [sym("+"), [sym("-"), sym("t13"), sym("s0")], 131072n], 18n]]
                  ]
                ],
                [
                  sym("p5"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), 128n, [sym("sar"), [sym("+"), [sym("-"), sym("t12"), sym("s1")], 131072n], 18n]]
                  ]
                ],
                [
                  sym("p6"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), 128n, [sym("sar"), [sym("+"), [sym("-"), sym("t11"), sym("s2")], 131072n], 18n]]
                  ]
                ],
                [
                  sym("p7"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp255",
                    [sym("+"), 128n, [sym("sar"), [sym("+"), [sym("-"), sym("t10"), sym("s3")], 131072n], 18n]]
                  ]
                ],
                [
                  sym("pw0"),
                  sym("i64"),
                  [
                    sym("or"),
                    sym("p0"),
                    [
                      sym("or"),
                      [sym("shl"), sym("p1"), 8n],
                      [sym("or"), [sym("shl"), sym("p2"), 16n], [sym("shl"), sym("p3"), 24n]]
                    ]
                  ]
                ],
                [
                  sym("pw1"),
                  sym("i64"),
                  [
                    sym("or"),
                    sym("p4"),
                    [
                      sym("or"),
                      [sym("shl"), sym("p5"), 8n],
                      [sym("or"), [sym("shl"), sym("p6"), 16n], [sym("shl"), sym("p7"), 24n]]
                    ]
                  ]
                ]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("dp")],
                sym("doff"),
                [sym("trunc"), sym("i32"), sym("pw0")]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("dp")],
                [sym("+"), sym("doff"), 4n],
                [sym("trunc"), sym("i32"), sym("pw1")]
              ]
            ]
          ]
        ],
        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
      ]
    ]
  ];
}

/** Checked JPEG 8x8 IDCT entrypoint: validates tags (i64-vec=136), bounds, [-2147483647,2147483647] domain, fuel. */
// local
function xaAirRtW1r5IdctRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_idct8x8",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("stride4_v"), sym("val")],
      [sym("coeffs"), sym("val")],
      [sym("coff_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("cw"), sym("i64"), [sym("val->i64"), sym("coeffs")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 184n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("cw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], -5n], 248n], 136n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("cw")]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("doff_v")],
              [sym("or"), [sym("val->i64"), sym("stride4_v")], [sym("val->i64"), sym("coff_v")]]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("stride4"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("stride4_v")], 3n]],
          [sym("coff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("coff_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("clen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("<"), [sym("-"), sym("dlen"), sym("doff")], 2n],
            [sym("<"), sym("stride4"), 2n],
            [sym("u>"), sym("stride4"), [sym("udiv"), [sym("-"), [sym("-"), sym("dlen"), sym("doff")], 2n], 7n]],
            [sym("u>"), sym("coff"), sym("clen")],
            [sym("<"), [sym("-"), sym("clen"), sym("coff")], 64n]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 8n]],
        [
          sym("let*"),
          [
            [
              sym("in_p"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), sym("in_p"), 0n],
                sym("dst"),
                [sym("call"), "rt_w1f_clone_i32v", sym("dst"), sym("dlen"), sym("sb")]
              ]
            ],
            [
              sym("dp"),
              sym("i64"),
              [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], [sym("shl"), sym("doff"), 2n]]
            ],
            [
              sym("cp"),
              sym("i64"),
              [sym("+"), [sym("+"), [sym("val->i64"), sym("coeffs")], 11n], [sym("shl"), sym("coff"), 3n]]
            ],
            [sym("done"), sym("i64"), 0n]
          ],
          [
            sym("impl"),
            [
              sym("wasm32"),
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n],
                [
                  sym("let"),
                  [[sym("hd"), sym("i64"), [sym("call"), "rt_r5_idct8x8_hw", sym("dp"), sym("stride4"), sym("cp"), 1n]]],
                  [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                ]
              ]
            ],
            [sym("windows"), [sym("progn")]],
            [
              sym("aarch64"),
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                [
                  sym("let"),
                  [[sym("hd"), sym("i64"), [sym("call"), "rt_r5_idct8x8_hw", sym("dp"), sym("stride4"), sym("cp"), 1n]]],
                  [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                ]
              ]
            ],
            [
              sym("portable"),
              [
                sym("let"),
                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                  [
                    sym("let*"),
                    [
                      [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4n], 0n], 2n, 1n]],
                      [
                        sym("hd"),
                        sym("i64"),
                        [sym("call"), "rt_r5_idct8x8_hw", sym("dp"), sym("stride4"), sym("cp"), sym("hm")]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("done"), 0n],
            [
              sym("let"),
              [[sym("k"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("k"), 64n],
                [
                  sym("let"),
                  [
                    [
                      sym("cv"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], [sym("shl"), sym("k"), 3n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("cv"), -2147483647n], [sym(">"), sym("cv"), 2147483647n]],
                    [sym("tailcall"), "rt_prim_oob_val"]
                  ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ],
              [sym("call-void"), "rt_w1r5_idct8x8_sw", sym("dp"), sym("stride4"), sym("cp")]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Helper: quantize one Pass-2 FDCT value v with raw quantizer q in 1..255 using exact 24-bit reciprocal table. */
// local
function xaAirRtW1r5Quant1Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_quant1",
    [[sym("v"), sym("i64")], [sym("q"), sym("i64")], [sym("rtab"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("h"), sym("i64"), [sym("shl"), sym("q"), 2n]],
        [
          sym("rec"),
          sym("i64"),
          [
            sym("zext"),
            sym("i64"),
            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("rtab")], [sym("shl"), sym("q"), 2n]]
          ]
        ]
      ],
      [
        sym("if"),
        [sym(">="), sym("v"), 0n],
        [
          sym("ret"),
          [sym("shr"), [sym("*"), [sym("shr"), [sym("+"), sym("v"), sym("h")], 3n], sym("rec")], 24n]
        ],
        [
          sym("ret"),
          [
            sym("-"),
            0n,
            [
              sym("shr"),
              [sym("*"), [sym("shr"), [sym("+"), [sym("-"), 0n, sym("v")], sym("h")], 3n], sym("rec")],
              24n
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Helper: map natural index (0..63) to JPEG zigzag index (0..63). */
// local
function xaAirRtW1r5NatToZzRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_nat_to_zz",
    [[sym("nat"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("r"), sym("i64"), [sym("shr"), sym("nat"), 3n]],
        [sym("c"), sym("i64"), [sym("and"), sym("nat"), 7n]],
        [sym("s"), sym("i64"), [sym("+"), [sym("shr"), sym("nat"), 3n], [sym("and"), sym("nat"), 7n]]]
      ],
      [
        sym("if"),
        [sym("<="), sym("s"), 7n],
        [
          sym("let"),
          [[sym("tri"), sym("i64"), [sym("shr"), [sym("*"), sym("s"), [sym("+"), sym("s"), 1n]], 1n]]],
          [
            sym("ret"),
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("s"), 1n], 0n],
              [sym("+"), sym("tri"), sym("c")],
              [sym("+"), sym("tri"), sym("r")]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("s2"), sym("i64"), [sym("-"), 14n, sym("s")]],
            [
              sym("tri"),
              sym("i64"),
              [sym("-"), 64n, [sym("shr"), [sym("*"), [sym("+"), sym("s2"), 1n], [sym("+"), sym("s2"), 2n]], 1n]]
            ]
          ],
          [
            sym("ret"),
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("s"), 1n], 0n],
              [sym("+"), sym("tri"), [sym("-"), sym("c"), [sym("-"), sym("s"), 7n]]],
              [sym("+"), sym("tri"), [sym("-"), sym("r"), [sym("-"), sym("s"), 7n]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Portable exact scalar JPEG 8x8 FDCT + quantization + zigzag store using private stack scratch. */
// local
function xaAirRtW1r5FdctSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_fdct8x8_sw",
    [
      [sym("wsp"), sym("i64")],
      [sym("coff"), sym("i64")],
      [sym("sp"), sym("i64")],
      [sym("stride"), sym("i64")],
      [sym("qp"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("scr"), sym("ptr"), [sym("alloca"), 512n]],
        [sym("r"), sym("i64"), 0n],
        [sym("c"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<"), sym("r"), 8n],
        [
          sym("let*"),
          [
            [sym("rp"), sym("i64"), [sym("+"), sym("sp"), [sym("*"), sym("r"), sym("stride")]]],
            [
              sym("d0"),
              sym("i64"),
              [
                sym("-"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 0n]],
                128n
              ]
            ],
            [
              sym("d1"),
              sym("i64"),
              [
                sym("-"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 1n]],
                128n
              ]
            ],
            [
              sym("d2"),
              sym("i64"),
              [
                sym("-"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 2n]],
                128n
              ]
            ],
            [
              sym("d3"),
              sym("i64"),
              [
                sym("-"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 3n]],
                128n
              ]
            ],
            [
              sym("d4"),
              sym("i64"),
              [
                sym("-"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 4n]],
                128n
              ]
            ],
            [
              sym("d5"),
              sym("i64"),
              [
                sym("-"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 5n]],
                128n
              ]
            ],
            [
              sym("d6"),
              sym("i64"),
              [
                sym("-"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 6n]],
                128n
              ]
            ],
            [
              sym("d7"),
              sym("i64"),
              [
                sym("-"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("rp")], 7n]],
                128n
              ]
            ],
            [sym("t0"), sym("i64"), [sym("+"), sym("d0"), sym("d7")]],
            [sym("t7"), sym("i64"), [sym("-"), sym("d0"), sym("d7")]],
            [sym("t1"), sym("i64"), [sym("+"), sym("d1"), sym("d6")]],
            [sym("t6"), sym("i64"), [sym("-"), sym("d1"), sym("d6")]],
            [sym("t2"), sym("i64"), [sym("+"), sym("d2"), sym("d5")]],
            [sym("t5"), sym("i64"), [sym("-"), sym("d2"), sym("d5")]],
            [sym("t3"), sym("i64"), [sym("+"), sym("d3"), sym("d4")]],
            [sym("t4"), sym("i64"), [sym("-"), sym("d3"), sym("d4")]],
            [sym("t10"), sym("i64"), [sym("+"), sym("t0"), sym("t3")]],
            [sym("t13"), sym("i64"), [sym("-"), sym("t0"), sym("t3")]],
            [sym("t11"), sym("i64"), [sym("+"), sym("t1"), sym("t2")]],
            [sym("t12"), sym("i64"), [sym("-"), sym("t1"), sym("t2")]],
            [sym("ez1"), sym("i64"), [sym("*"), [sym("+"), sym("t12"), sym("t13")], 4433n]],
            [sym("oz1"), sym("i64"), [sym("+"), sym("t4"), sym("t7")]],
            [sym("oz2"), sym("i64"), [sym("+"), sym("t5"), sym("t6")]],
            [sym("oz3"), sym("i64"), [sym("+"), sym("t4"), sym("t6")]],
            [sym("oz4"), sym("i64"), [sym("+"), sym("t5"), sym("t7")]],
            [sym("oz5"), sym("i64"), [sym("*"), [sym("+"), sym("oz3"), sym("oz4")], 9633n]],
            [sym("mz1"), sym("i64"), [sym("*"), sym("oz1"), -7373n]],
            [sym("mz2"), sym("i64"), [sym("*"), sym("oz2"), -20995n]],
            [sym("mz3"), sym("i64"), [sym("+"), [sym("*"), sym("oz3"), -16069n], sym("oz5")]],
            [sym("mz4"), sym("i64"), [sym("+"), [sym("*"), sym("oz4"), -3196n], sym("oz5")]],
            [sym("rb"), sym("i64"), [sym("shl"), sym("r"), 6n]]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("scr"),
            sym("rb"),
            [sym("shl"), [sym("+"), sym("t10"), sym("t11")], 2n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("scr"),
            [sym("+"), sym("rb"), 32n],
            [sym("shl"), [sym("-"), sym("t10"), sym("t11")], 2n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("scr"),
            [sym("+"), sym("rb"), 16n],
            [sym("sar"), [sym("+"), [sym("+"), sym("ez1"), [sym("*"), sym("t13"), 6270n]], 1024n], 11n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("scr"),
            [sym("+"), sym("rb"), 48n],
            [sym("sar"), [sym("+"), [sym("+"), sym("ez1"), [sym("*"), sym("t12"), -15137n]], 1024n], 11n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("scr"),
            [sym("+"), sym("rb"), 56n],
            [
              sym("sar"),
              [sym("+"), [sym("+"), [sym("*"), sym("t4"), 2446n], [sym("+"), sym("mz1"), sym("mz3")]], 1024n],
              11n
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("scr"),
            [sym("+"), sym("rb"), 40n],
            [
              sym("sar"),
              [sym("+"), [sym("+"), [sym("*"), sym("t5"), 16819n], [sym("+"), sym("mz2"), sym("mz4")]], 1024n],
              11n
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("scr"),
            [sym("+"), sym("rb"), 24n],
            [
              sym("sar"),
              [sym("+"), [sym("+"), [sym("*"), sym("t6"), 25172n], [sym("+"), sym("mz2"), sym("mz3")]], 1024n],
              11n
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("scr"),
            [sym("+"), sym("rb"), 8n],
            [
              sym("sar"),
              [sym("+"), [sym("+"), [sym("*"), sym("t7"), 12299n], [sym("+"), sym("mz1"), sym("mz4")]], 1024n],
              11n
            ]
          ]
        ],
        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
      ],
      [
        sym("let"),
        [
          [sym("lnz"), sym("i64"), 0n],
          [sym("outp"), sym("i64"), [sym("+"), sym("wsp"), [sym("shl"), sym("coff"), 3n]]]
        ],
        [
          sym("while"),
          [sym("<"), sym("c"), 8n],
          [
            sym("let*"),
            [
              [sym("cb"), sym("i64"), [sym("shl"), sym("c"), 3n]],
              [sym("d0"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), sym("cb")]],
              [sym("d1"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 64n]]],
              [sym("d2"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 128n]]],
              [sym("d3"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 192n]]],
              [sym("d4"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 256n]]],
              [sym("d5"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 320n]]],
              [sym("d6"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 384n]]],
              [sym("d7"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 448n]]],
              [sym("t0"), sym("i64"), [sym("+"), sym("d0"), sym("d7")]],
              [sym("t7"), sym("i64"), [sym("-"), sym("d0"), sym("d7")]],
              [sym("t1"), sym("i64"), [sym("+"), sym("d1"), sym("d6")]],
              [sym("t6"), sym("i64"), [sym("-"), sym("d1"), sym("d6")]],
              [sym("t2"), sym("i64"), [sym("+"), sym("d2"), sym("d5")]],
              [sym("t5"), sym("i64"), [sym("-"), sym("d2"), sym("d5")]],
              [sym("t3"), sym("i64"), [sym("+"), sym("d3"), sym("d4")]],
              [sym("t4"), sym("i64"), [sym("-"), sym("d3"), sym("d4")]],
              [sym("t10"), sym("i64"), [sym("+"), sym("t0"), sym("t3")]],
              [sym("t13"), sym("i64"), [sym("-"), sym("t0"), sym("t3")]],
              [sym("t11"), sym("i64"), [sym("+"), sym("t1"), sym("t2")]],
              [sym("t12"), sym("i64"), [sym("-"), sym("t1"), sym("t2")]],
              [sym("ez1"), sym("i64"), [sym("*"), [sym("+"), sym("t12"), sym("t13")], 4433n]],
              [sym("oz1"), sym("i64"), [sym("+"), sym("t4"), sym("t7")]],
              [sym("oz2"), sym("i64"), [sym("+"), sym("t5"), sym("t6")]],
              [sym("oz3"), sym("i64"), [sym("+"), sym("t4"), sym("t6")]],
              [sym("oz4"), sym("i64"), [sym("+"), sym("t5"), sym("t7")]],
              [sym("oz5"), sym("i64"), [sym("*"), [sym("+"), sym("oz3"), sym("oz4")], 9633n]],
              [sym("mz1"), sym("i64"), [sym("*"), sym("oz1"), -7373n]],
              [sym("mz2"), sym("i64"), [sym("*"), sym("oz2"), -20995n]],
              [sym("mz3"), sym("i64"), [sym("+"), [sym("*"), sym("oz3"), -16069n], sym("oz5")]],
              [sym("mz4"), sym("i64"), [sym("+"), [sym("*"), sym("oz4"), -3196n], sym("oz5")]],
              [sym("y0"), sym("i64"), [sym("sar"), [sym("+"), [sym("+"), sym("t10"), sym("t11")], 2n], 2n]],
              [sym("y4"), sym("i64"), [sym("sar"), [sym("+"), [sym("-"), sym("t10"), sym("t11")], 2n], 2n]],
              [
                sym("y2"),
                sym("i64"),
                [sym("sar"), [sym("+"), [sym("+"), sym("ez1"), [sym("*"), sym("t13"), 6270n]], 16384n], 15n]
              ],
              [
                sym("y6"),
                sym("i64"),
                [sym("sar"), [sym("+"), [sym("+"), sym("ez1"), [sym("*"), sym("t12"), -15137n]], 16384n], 15n]
              ],
              [
                sym("y7"),
                sym("i64"),
                [
                  sym("sar"),
                  [sym("+"), [sym("+"), [sym("*"), sym("t4"), 2446n], [sym("+"), sym("mz1"), sym("mz3")]], 16384n],
                  15n
                ]
              ],
              [
                sym("y5"),
                sym("i64"),
                [
                  sym("sar"),
                  [sym("+"), [sym("+"), [sym("*"), sym("t5"), 16819n], [sym("+"), sym("mz2"), sym("mz4")]], 16384n],
                  15n
                ]
              ],
              [
                sym("y3"),
                sym("i64"),
                [
                  sym("sar"),
                  [sym("+"), [sym("+"), [sym("*"), sym("t6"), 25172n], [sym("+"), sym("mz2"), sym("mz3")]], 16384n],
                  15n
                ]
              ],
              [
                sym("y1"),
                sym("i64"),
                [
                  sym("sar"),
                  [sym("+"), [sym("+"), [sym("*"), sym("t7"), 12299n], [sym("+"), sym("mz1"), sym("mz4")]], 16384n],
                  15n
                ]
              ]
            ],
            [sym("store"), sym("i64"), sym("scr"), sym("cb"), sym("y0")],
            [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 64n], sym("y1")],
            [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 128n], sym("y2")],
            [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 192n], sym("y3")],
            [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 256n], sym("y4")],
            [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 320n], sym("y5")],
            [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 384n], sym("y6")],
            [sym("store"), sym("i64"), sym("scr"), [sym("+"), sym("cb"), 448n], sym("y7")]
          ],
          [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
        ],
        [
          sym("let"),
          [
            [sym("nat"), sym("i64"), 0n],
            [sym("rtab"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1r5_qrecip"]]]
          ],
          [
            sym("while"),
            [sym("<"), sym("nat"), 64n],
            [
              sym("let*"),
              [
                [sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("scr"), [sym("shl"), sym("nat"), 3n]]],
                [
                  sym("q"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp")], [sym("shl"), sym("nat"), 3n]]
                ],
                [sym("qv"), sym("i64"), [sym("call"), "rt_w1r5_quant1", sym("v"), sym("q"), sym("rtab")]],
                [sym("zz"), sym("i64"), [sym("call"), "rt_w1r5_nat_to_zz", sym("nat")]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("outp")], [sym("shl"), sym("zz"), 3n], sym("qv")],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("qv"), 0n], [sym(">"), sym("zz"), sym("lnz")]],
                [sym("set!"), sym("lnz"), sym("zz")]
              ]
            ],
            [sym("set!"), sym("nat"), [sym("+"), sym("nat"), 1n]]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wsp")], 0n, sym("lnz")]
      ]
    ]
  ];
}

/** Portable scalar range validation for 64-entry JPEG quantization table (1 <= q[0..63] <= 255). */
// local
function xaAirRtW1r5FdctChkqSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_fdct_chkq_sw",
    [[sym("qp0"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("k"), sym("i64"), 0n], [sym("qacc"), sym("i64"), 0n]],
      [
        sym("while"),
        [sym("<"), sym("k"), 512n],
        [
          sym("let*"),
          [
            [sym("q0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp0")], sym("k")]],
            [
              sym("q1"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp0")], [sym("+"), sym("k"), 8n]]
            ],
            [
              sym("q2"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp0")], [sym("+"), sym("k"), 16n]]
            ],
            [
              sym("q3"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qp0")], [sym("+"), sym("k"), 24n]]
            ],
            [sym("m0"), sym("i64"), [sym("or"), [sym("-"), sym("q0"), 1n], [sym("-"), 255n, sym("q0")]]],
            [sym("m1"), sym("i64"), [sym("or"), [sym("-"), sym("q1"), 1n], [sym("-"), 255n, sym("q1")]]],
            [sym("m2"), sym("i64"), [sym("or"), [sym("-"), sym("q2"), 1n], [sym("-"), 255n, sym("q2")]]],
            [sym("m3"), sym("i64"), [sym("or"), [sym("-"), sym("q3"), 1n], [sym("-"), 255n, sym("q3")]]]
          ],
          [
            sym("set!"),
            sym("qacc"),
            [
              sym("or"),
              sym("qacc"),
              [sym("or"), [sym("or"), sym("m0"), sym("m1")], [sym("or"), sym("m2"), sym("m3")]]
            ]
          ]
        ],
        [sym("set!"), sym("k"), [sym("+"), sym("k"), 32n]]
      ],
      [sym("ret"), [sym("if"), [sym("<"), sym("qacc"), 0n], -1n, 0n]]
    ]
  ];
}

/** Checked JPEG 8x8 FDCT entrypoint: validates tags (i64-vec=136), bounds, q in 1..255, aliasing, fuel. */
// local
function xaAirRtW1r5FdctRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_fdct8x8",
    [
      [sym("ws"), sym("val")],
      [sym("coff_v"), sym("val")],
      [sym("src"), sym("val")],
      [sym("soff_v"), sym("val")],
      [sym("stride_v"), sym("val")],
      [sym("quant"), sym("val")],
      [sym("qoff_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("ww"), sym("i64"), [sym("val->i64"), sym("ws")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
        [sym("qw"), sym("i64"), [sym("val->i64"), sym("quant")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("ww"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], -5n], 248n], 136n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("ww")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("sw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("qw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qw")], -5n], 248n], 136n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("qw")]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("coff_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("soff_v")],
                [sym("or"), [sym("val->i64"), sym("stride_v")], [sym("val->i64"), sym("qoff_v")]]
              ]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("coff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("coff_v")], 3n]],
          [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
          [sym("stride"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("stride_v")], 3n]],
          [sym("qoff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("qoff_v")], 3n]],
          [sym("wlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], 3n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]],
          [sym("qlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("wlen"), 1n],
            [sym("<"), sym("coff"), 1n],
            [sym("u>"), sym("coff"), sym("wlen")],
            [sym("<"), [sym("-"), sym("wlen"), sym("coff")], 64n],
            [sym("u>"), sym("soff"), sym("slen")],
            [sym("<"), [sym("-"), sym("slen"), sym("soff")], 8n],
            [sym("<"), sym("stride"), 8n],
            [sym("u>"), sym("stride"), [sym("udiv"), [sym("-"), [sym("-"), sym("slen"), sym("soff")], 8n], 7n]],
            [sym("u>"), sym("qoff"), sym("qlen")],
            [sym("<"), [sym("-"), sym("qlen"), sym("qoff")], 64n]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 8n]],
        [
          sym("let*"),
          [[sym("fl0"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]], [sym("avx_q"), sym("i64"), 0n]],
          [
            sym("impl"),
            [sym("wasm32"), [sym("progn")]],
            [sym("windows"), [sym("progn")]],
            [sym("aarch64"), [sym("progn")]],
            [
              sym("portable"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), [sym("and"), sym("fl0"), 4n], 0n],
                  [sym(">="), sym("coff"), 0n],
                  [sym("<"), sym("coff"), 4294967296n]
                ],
                [sym("set!"), sym("avx_q"), 1n]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("avx_q"), 0n],
              [
                sym("<"),
                [
                  sym("call"),
                  "rt_w1r5_fdct_chkq_sw",
                  [sym("+"), [sym("+"), sym("qw"), 11n], [sym("shl"), sym("qoff"), 3n]]
                ],
                0n
              ]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let*"),
            [
              [
                sym("q_ov"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("ww"), sym("qw")],
                    [
                      sym("or"),
                      [sym("=="), sym("qoff"), 0n],
                      [
                        sym("and"),
                        [sym("u<"), sym("qoff"), sym("coff")],
                        [sym("u<"), [sym("-"), sym("coff"), sym("qoff")], 64n]
                      ],
                      [
                        sym("and"),
                        [sym("u<="), sym("coff"), sym("qoff")],
                        [sym("u<"), [sym("-"), sym("qoff"), sym("coff")], 64n]
                      ]
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("=="), sym("q_ov"), 0n],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("ww"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("ws"),
                  [sym("call"), "rt_w1f_clone_i64v", sym("ws"), sym("wlen"), sym("sb")]
                ]
              ],
              [sym("wsp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]],
              [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11n], sym("soff")]],
              [
                sym("qp"),
                sym("i64"),
                [sym("+"), [sym("+"), [sym("val->i64"), sym("quant")], 11n], [sym("shl"), sym("qoff"), 3n]]
              ],
              [sym("rtab"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1r5_qrecip"]]],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl0"), 1n], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("hd"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_r5_fdct8x8_hw",
                          sym("wsp"),
                          sym("coff"),
                          sym("sp"),
                          sym("stride"),
                          sym("qp"),
                          sym("rtab")
                        ]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ],
              [sym("windows"), [sym("progn")]],
              [
                sym("aarch64"),
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl0"), 4n], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("hd"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_r5_fdct8x8_hw",
                          sym("wsp"),
                          sym("coff"),
                          sym("sp"),
                          sym("stride"),
                          sym("qp"),
                          sym("rtab")
                        ]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), [sym("and"), sym("fl0"), 12n], 0n],
                    [sym(">="), sym("coff"), 0n],
                    [sym("<"), sym("coff"), 4294967296n]
                  ],
                  [
                    sym("let*"),
                    [
                      [
                        sym("coff_m"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), sym("fl0"), 4n], 0n],
                          [sym("or"), sym("coff"), 4294967296n],
                          sym("coff")
                        ]
                      ],
                      [
                        sym("hd"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_r5_fdct8x8_hw",
                          sym("wsp"),
                          sym("coff_m"),
                          sym("sp"),
                          sym("stride"),
                          sym("qp"),
                          sym("rtab")
                        ]
                      ]
                    ],
                    [sym("if"), [sym("<"), sym("hd"), 0n], [sym("tailcall"), "rt_prim_oob_val"]],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("done"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("avx_q"), 0n],
                    [sym("<"), [sym("call"), "rt_w1r5_fdct_chkq_sw", sym("qp")], 0n]
                  ],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                  sym("call-void"),
                  "rt_w1r5_fdct8x8_sw",
                  sym("wsp"),
                  sym("coff"),
                  sym("sp"),
                  sym("stride"),
                  sym("qp")
                ]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Helper: clamp signed i64 to [-128, 127]. */
// local
function xaAirRtW1r5ClampS8Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_clamp_s8",
    [[sym("v"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("<"), sym("v"), -128n], [sym("ret"), -128n]],
    [sym("if"), [sym(">"), sym("v"), 127n], [sym("ret"), 127n]],
    [sym("ret"), sym("v")]
  ];
}

/** Helper: absolute difference |a - b|. */
// local
function xaAirRtW1r5AdiffRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_adiff",
    [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("ret"),
      [
        sym("if"),
        [sym(">="), sym("a"), sym("b")],
        [sym("-"), sym("a"), sym("b")],
        [sym("-"), sym("b"), sym("a")]
      ]
    ]
  ];
}

/** Helper: filter one 8-tap VP8 normal edge line at base `p` with tap step `step` (writes ONLY modified taps). */
// local
function xaAirRtW1r5Vp8LpfLineRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8_lpf_line",
    [
      [sym("is_mb"), sym("i64")],
      [sym("p"), sym("i64")],
      [sym("step"), sym("i64")],
      [sym("thresh2"), sym("i64")],
      [sym("lim"), sym("i64")],
      [sym("hev"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("s2"), sym("i64"), [sym("+"), sym("step"), sym("step")]],
        [sym("s3"), sym("i64"), [sym("+"), sym("s2"), sym("step")]],
        [sym("s4"), sym("i64"), [sym("+"), sym("s2"), sym("s2")]],
        [
          sym("p0"),
          sym("i64"),
          [
            sym("zext"),
            sym("i64"),
            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("-"), sym("p"), sym("step")]], 0n]
          ]
        ],
        [
          sym("q0"),
          sym("i64"),
          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]]
        ],
        [
          sym("p1"),
          sym("i64"),
          [
            sym("zext"),
            sym("i64"),
            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("-"), sym("p"), sym("s2")]], 0n]
          ]
        ],
        [
          sym("q1"),
          sym("i64"),
          [
            sym("zext"),
            sym("i64"),
            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("step")]], 0n]
          ]
        ],
        [
          sym("p2"),
          sym("i64"),
          [
            sym("zext"),
            sym("i64"),
            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("-"), sym("p"), sym("s3")]], 0n]
          ]
        ],
        [
          sym("q2"),
          sym("i64"),
          [
            sym("zext"),
            sym("i64"),
            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("s2")]], 0n]
          ]
        ],
        [
          sym("p3"),
          sym("i64"),
          [
            sym("zext"),
            sym("i64"),
            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("-"), sym("p"), sym("s4")]], 0n]
          ]
        ],
        [
          sym("q3"),
          sym("i64"),
          [
            sym("zext"),
            sym("i64"),
            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("s3")]], 0n]
          ]
        ],
        [sym("dq0"), sym("i64"), [sym("-"), sym("q0"), sym("p0")]],
        [sym("dp1"), sym("i64"), [sym("-"), sym("p1"), sym("q1")]],
        [sym("adq0"), sym("i64"), [sym("call"), "rt_w1r5_adiff", sym("q0"), sym("p0")]],
        [sym("adp1"), sym("i64"), [sym("call"), "rt_w1r5_adiff", sym("p1"), sym("q1")]]
      ],
      [
        sym("if"),
        [sym(">"), [sym("+"), [sym("shl"), sym("adq0"), 2n], sym("adp1")], sym("thresh2")],
        [sym("ret")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("p1"), sym("p0")], sym("lim")],
          [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("q1"), sym("q0")], sym("lim")],
          [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("p2"), sym("p1")], sym("lim")],
          [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("q2"), sym("q1")], sym("lim")],
          [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("p3"), sym("p2")], sym("lim")],
          [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("q3"), sym("q2")], sym("lim")]
        ],
        [sym("ret")]
      ],
      [
        sym("let"),
        [
          [
            sym("is_hev"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("or"),
                [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("p1"), sym("p0")], sym("hev")],
                [sym(">"), [sym("call"), "rt_w1r5_adiff", sym("q1"), sym("q0")], sym("hev")]
              ],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("is_hev"), 0n],
          [
            sym("let*"),
            [
              [
                sym("a"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1r5_clamp_s8",
                  [sym("+"), [sym("*"), 3n, sym("dq0")], [sym("call"), "rt_w1r5_clamp_s8", sym("dp1")]]
                ]
              ],
              [
                sym("a1"),
                sym("i64"),
                [sym("sar"), [sym("call"), "rt_w1r5_clamp_s8", [sym("+"), sym("a"), 4n]], 3n]
              ],
              [
                sym("a2"),
                sym("i64"),
                [sym("sar"), [sym("call"), "rt_w1r5_clamp_s8", [sym("+"), sym("a"), 3n]], 3n]
              ]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), [sym("-"), sym("p"), sym("step")]],
              0n,
              [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p0"), sym("a2")]]]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("p")],
              0n,
              [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q0"), sym("a1")]]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("is_mb"), 0n],
            [
              sym("let*"),
              [
                [
                  sym("a"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1r5_clamp_s8",
                    [sym("+"), [sym("*"), 3n, sym("dq0")], [sym("call"), "rt_w1r5_clamp_s8", sym("dp1")]]
                  ]
                ],
                [sym("a1"), sym("i64"), [sym("sar"), [sym("+"), [sym("*"), 27n, sym("a")], 63n], 7n]],
                [sym("a2"), sym("i64"), [sym("sar"), [sym("+"), [sym("*"), 18n, sym("a")], 63n], 7n]],
                [sym("a3"), sym("i64"), [sym("sar"), [sym("+"), [sym("*"), 9n, sym("a")], 63n], 7n]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("-"), sym("p"), sym("s3")]],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p2"), sym("a3")]]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("-"), sym("p"), sym("s2")]],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p1"), sym("a2")]]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("-"), sym("p"), sym("step")]],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p0"), sym("a1")]]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("p")],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q0"), sym("a1")]]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("p"), sym("step")]],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q1"), sym("a2")]]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("p"), sym("s2")]],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q2"), sym("a3")]]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("fw"), sym("i64"), [sym("call"), "rt_w1r5_clamp_s8", [sym("*"), 3n, sym("dq0")]]],
                [
                  sym("a1"),
                  sym("i64"),
                  [sym("sar"), [sym("call"), "rt_w1r5_clamp_s8", [sym("+"), sym("fw"), 4n]], 3n]
                ],
                [
                  sym("a2"),
                  sym("i64"),
                  [sym("sar"), [sym("call"), "rt_w1r5_clamp_s8", [sym("+"), sym("fw"), 3n]], 3n]
                ],
                [sym("a3"), sym("i64"), [sym("sar"), [sym("+"), sym("a1"), 1n], 1n]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("-"), sym("p"), sym("s2")]],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p1"), sym("a3")]]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("-"), sym("p"), sym("step")]],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("+"), sym("p0"), sym("a2")]]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("p")],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q0"), sym("a1")]]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("p"), sym("step")]],
                0n,
                [sym("trunc"), sym("i8"), [sym("call"), "rt_w1r5_clamp255", [sym("-"), sym("q1"), sym("a3")]]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Portable exact scalar VP8 normal loop filter across `count` (8 or 16) lines. */
// local
function xaAirRtW1r5Vp8LpfSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8_lpf_sw",
    [
      [sym("mode"), sym("i64")],
      [sym("dp"), sym("i64")],
      [sym("stride"), sym("i64")],
      [sym("cnt"), sym("i64")],
      [sym("blh"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("is_mb"), sym("i64"), [sym("if"), [sym("<"), sym("mode"), 2n], 1n, 0n]],
        [sym("is_v"), sym("i64"), [sym("and"), sym("mode"), 1n]],
        [sym("tap_step"), sym("i64"), [sym("if"), [sym("!="), sym("is_v"), 0n], 1n, sym("stride")]],
        [sym("line_step"), sym("i64"), [sym("if"), [sym("!="), sym("is_v"), 0n], sym("stride"), 1n]],
        [sym("blim"), sym("i64"), [sym("and"), [sym("shr"), sym("blh"), 16n], 255n]],
        [sym("thresh2"), sym("i64"), [sym("+"), [sym("shl"), sym("blim"), 1n], 1n]],
        [sym("lim"), sym("i64"), [sym("and"), [sym("shr"), sym("blh"), 8n], 255n]],
        [sym("hev"), sym("i64"), [sym("and"), sym("blh"), 255n]],
        [sym("i"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("cnt")],
        [
          sym("call-void"),
          "rt_w1r5_vp8_lpf_line",
          sym("is_mb"),
          [sym("+"), sym("dp"), [sym("*"), sym("i"), sym("line_step")]],
          sym("tap_step"),
          sym("thresh2"),
          sym("lim"),
          sym("hev")
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ]
    ]
  ];
}

/** Checked VP8 normal loop filter entrypoint: validates tags, H/V row-local column bounds, fuel, and dispatches HW. */
// local
function xaAirRtW1r5Vp8LpfRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_vp8_lpf",
    [
      [sym("mode_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("stride_v"), sym("val")],
      [sym("cnt_v"), sym("val")],
      [sym("blh_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]]],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("mode_v")], 7n], 0n],
        [sym("tailcall"), "rt_w1d_err_not_num_val"]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("doff_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("stride_v")],
                [sym("or"), [sym("val->i64"), sym("cnt_v")], [sym("val->i64"), sym("blh_v")]]
              ]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("mode"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("mode_v")], 3n]],
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("stride"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("stride_v")], 3n]],
          [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
          [sym("blh"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("blh_v")], 3n]],
          [sym("blim"), sym("i64"), [sym("and"), [sym("shr"), sym("blh"), 16n], 255n]],
          [sym("lim"), sym("i64"), [sym("and"), [sym("shr"), sym("blh"), 8n], 255n]],
          [sym("hev"), sym("i64"), [sym("and"), sym("blh"), 255n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u>"), sym("mode"), 3n],
            [sym("and"), [sym("!="), sym("cnt"), 8n], [sym("!="), sym("cnt"), 16n]],
            [sym("u>"), sym("blim"), 193n],
            [sym("u>"), sym("lim"), 63n],
            [sym("u>"), sym("hev"), 2n],
            [
              sym("!="),
              sym("blh"),
              [sym("or"), [sym("shl"), sym("blim"), 16n], [sym("or"), [sym("shl"), sym("lim"), 8n], sym("hev")]]
            ],
            [sym("u>"), sym("doff"), sym("dlen")]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("mode"), 1n], 0n],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("stride"), sym("cnt")],
              [sym("u>"), sym("stride"), [sym("shr"), sym("dlen"), 2n]],
              [sym("u<"), sym("doff"), [sym("shl"), sym("stride"), 2n]],
              [sym("<"), [sym("-"), sym("dlen"), sym("doff")], sym("cnt")],
              [
                sym("u>"),
                [sym("*"), 3n, sym("stride")],
                [sym("-"), [sym("-"), sym("dlen"), sym("doff")], sym("cnt")]
              ],
              [sym("u>"), [sym("urem"), sym("doff"), sym("stride")], [sym("-"), sym("stride"), sym("cnt")]]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("dlen"), 8n],
                [sym("<"), sym("stride"), 8n],
                [sym("u>"), sym("stride"), [sym("udiv"), [sym("-"), sym("dlen"), 4n], [sym("-"), sym("cnt"), 1n]]],
                [sym("<"), sym("doff"), 4n],
                [sym("<"), [sym("-"), sym("dlen"), sym("doff")], 4n],
                [
                  sym("u>"),
                  [sym("*"), [sym("-"), sym("cnt"), 1n], sym("stride")],
                  [sym("-"), [sym("-"), sym("dlen"), sym("doff")], 4n]
                ]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("let"),
              [[sym("col"), sym("i64"), [sym("urem"), sym("doff"), sym("stride")]]],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("col"), 4n], [sym("u>"), sym("col"), [sym("-"), sym("stride"), 4n]]],
                [sym("tailcall"), "rt_prim_oob_val"]
              ]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 4n]],
        [
          sym("let*"),
          [
            [
              sym("in_p"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("!="), sym("in_p"), 0n],
                sym("dst"),
                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
              ]
            ],
            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
            [sym("done"), sym("i64"), 0n],
            [sym("mc"), sym("i64"), [sym("or"), sym("mode"), [sym("shl"), sym("cnt"), 4n]]]
          ],
          [
            sym("impl"),
            [
              sym("wasm32"),
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("hd"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_r5_vp8_lpf_hw",
                        [sym("or"), sym("mc"), 4096n],
                        sym("dp"),
                        sym("stride"),
                        sym("blh")
                      ]
                    ]
                  ],
                  [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                ]
              ]
            ],
            [sym("windows"), [sym("progn")]],
            [
              sym("aarch64"),
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("hd"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_r5_vp8_lpf_hw",
                        [sym("or"), sym("mc"), 4096n],
                        sym("dp"),
                        sym("stride"),
                        sym("blh")
                      ]
                    ]
                  ],
                  [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                ]
              ]
            ],
            [
              sym("portable"),
              [
                sym("let"),
                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl"), 12n], 0n],
                  [
                    sym("let*"),
                    [
                      [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4n], 0n], 2n, 1n]],
                      [
                        sym("hd"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_r5_vp8_lpf_hw",
                          [sym("or"), sym("mc"), [sym("shl"), sym("hm"), 12n]],
                          sym("dp"),
                          sym("stride"),
                          sym("blh")
                        ]
                      ]
                    ],
                    [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("done"), 0n],
            [
              sym("call-void"),
              "rt_w1r5_vp8_lpf_sw",
              sym("mode"),
              sym("dp"),
              sym("stride"),
              sym("cnt"),
              sym("blh")
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Build one shared/affine pair of 9-arg R5 codec entrypoints tailcalling `target` with affine 0 or 1. */
// local
function xaAirRtW1r5MkPair(sfx: unknown, target: unknown): unknown {
  return [
    [sym("routine"), ("rt_b_r5_" + sfx), [[sym("flt"), sym("val")], [sym("bpp"), sym("val")], [sym("dst"), sym("val")], [sym("doff"), sym("val")], [sym("raw"), sym("val")], [sym("roff"), sym("val")], [sym("prev"), sym("val")], [sym("poff"), sym("val")], [sym("rb"), sym("val")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("tailcall"), target, sym("flt"), sym("bpp"), sym("dst"), sym("doff"), sym("raw"), sym("roff"), sym("prev"), sym("poff"), sym("rb"), 0n]],
    [sym("routine"), ("rt_fbip_r5_" + sfx), [[sym("flt"), sym("val")], [sym("bpp"), sym("val")], [sym("dst"), sym("val")], [sym("doff"), sym("val")], [sym("raw"), sym("val")], [sym("roff"), sym("val")], [sym("prev"), sym("val")], [sym("poff"), sym("val")], [sym("rb"), sym("val")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("tailcall"), target, sym("flt"), sym("bpp"), sym("dst"), sym("doff"), sym("raw"), sym("roff"), sym("prev"), sym("poff"), sym("rb"), 1n]]
  ];
}

/** Build all per-codec specialized R5 entrypoints for automatic dead-code tree-shaking. */
// local
function xaAirRtW1r5SplitEntries(specs: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return acc;
  } else {
    return xaAirRtW1r5SplitEntries(tail(specs), append(xaAirRtW1r5MkPair(head(head(specs)), tail(head(specs))), acc));
  }
}

/** Shared and affine FBIP entrypoints for all 5 R5 codec builtins plus per-codec tree-shaken entrypoints. */
// local
function xaAirRtW1r5Entries(): unknown {
  return append(
    xaAirRtW1r5SplitEntries([
      cons("png_core", "rt_w1r5_png_core"),
      cons("pal8_rows", "rt_w1r5_pal8_rows_ext"),
      cons("alpha_splice", "rt_w1r5_alpha_splice_ext"),
      cons("media_row", "rt_w1r5_media_row_ext"),
      cons("media_ext", "rt_w1r5_media_ext"),
      cons("color_row", "rt_w1r5_color_row_ext"),
      cons("color_strip420", "rt_w1r5_color_strip420_ext"),
      cons("vp8_fancy_strip", "rt_w1r5_vp8_fancy_strip_ext"),
      cons("color_strip_rgb420", "rt_w1r5_color_strip_rgb420_ext"),
      cons("color_ext", "rt_w1r5_color_ext"),
      cons("inflate_ext", "rt_w1r5_inflate_ext"),
      cons("jpeg_emit_ext", "rt_w1r5_jpeg_emit_ext"),
      cons("jpeg_enc_row_ext", "rt_w1r5_jpeg_enc_row_ext"),
      cons("jpeg_dec_ext", "rt_w1r5_jpeg_dec_ext"),
      cons("vp8l_dec_ext", "rt_w1r5_vp8l_dec_ext"),
      cons("vp8l_xform_u8_ext", "rt_w1r5_vp8l_xform_u8_ext"),
      cons("jpeg_prog_ext", "rt_w1r5_jpeg_prog_ext"),
      cons("vp8_ext", "rt_w1r5_vp8_ext")
    ], null),
    [
      [
        sym("routine"),
        "rt_b_u8_vec_png_unfilter_row",
        [
          [sym("flt"), sym("val")],
          [sym("bpp"), sym("val")],
          [sym("dst"), sym("val")],
          [sym("doff"), sym("val")],
          [sym("raw"), sym("val")],
          [sym("roff"), sym("val")],
          [sym("prev"), sym("val")],
          [sym("poff"), sym("val")],
          [sym("rb"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_png_unfilter",
          sym("flt"),
          sym("bpp"),
          sym("dst"),
          sym("doff"),
          sym("raw"),
          sym("roff"),
          sym("prev"),
          sym("poff"),
          sym("rb"),
          0n
        ]
      ],
      [
        sym("routine"),
        "rt_fbip_u8_vec_png_unfilter_row",
        [
          [sym("flt"), sym("val")],
          [sym("bpp"), sym("val")],
          [sym("dst"), sym("val")],
          [sym("doff"), sym("val")],
          [sym("raw"), sym("val")],
          [sym("roff"), sym("val")],
          [sym("prev"), sym("val")],
          [sym("poff"), sym("val")],
          [sym("rb"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_png_unfilter",
          sym("flt"),
          sym("bpp"),
          sym("dst"),
          sym("doff"),
          sym("raw"),
          sym("roff"),
          sym("prev"),
          sym("poff"),
          sym("rb"),
          1n
        ]
      ],
      [
        sym("routine"),
        "rt_b_i32_vec_vp8l_xform",
        [
          [sym("op"), sym("val")],
          [sym("dst"), sym("val")],
          [sym("doff"), sym("val")],
          [sym("prev"), sym("val")],
          [sym("poff"), sym("val")],
          [sym("px"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_vp8l_xform",
          sym("op"),
          sym("dst"),
          sym("doff"),
          sym("prev"),
          sym("poff"),
          sym("px"),
          0n
        ]
      ],
      [
        sym("routine"),
        "rt_fbip_i32_vec_vp8l_xform",
        [
          [sym("op"), sym("val")],
          [sym("dst"), sym("val")],
          [sym("doff"), sym("val")],
          [sym("prev"), sym("val")],
          [sym("poff"), sym("val")],
          [sym("px"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_vp8l_xform",
          sym("op"),
          sym("dst"),
          sym("doff"),
          sym("prev"),
          sym("poff"),
          sym("px"),
          1n
        ]
      ],
      [
        sym("routine"),
        "rt_b_i32_vec_jpeg_idct8x8",
        [
          [sym("dst"), sym("val")],
          [sym("doff"), sym("val")],
          [sym("stride4"), sym("val")],
          [sym("coeffs"), sym("val")],
          [sym("coff"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_idct8x8",
          sym("dst"),
          sym("doff"),
          sym("stride4"),
          sym("coeffs"),
          sym("coff"),
          0n
        ]
      ],
      [
        sym("routine"),
        "rt_fbip_i32_vec_jpeg_idct8x8",
        [
          [sym("dst"), sym("val")],
          [sym("doff"), sym("val")],
          [sym("stride4"), sym("val")],
          [sym("coeffs"), sym("val")],
          [sym("coff"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_idct8x8",
          sym("dst"),
          sym("doff"),
          sym("stride4"),
          sym("coeffs"),
          sym("coff"),
          1n
        ]
      ],
      [
        sym("routine"),
        "rt_b_i64_vec_jpeg_fdct8x8",
        [
          [sym("ws"), sym("val")],
          [sym("coff"), sym("val")],
          [sym("src"), sym("val")],
          [sym("soff"), sym("val")],
          [sym("stride"), sym("val")],
          [sym("quant"), sym("val")],
          [sym("qoff"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_fdct8x8",
          sym("ws"),
          sym("coff"),
          sym("src"),
          sym("soff"),
          sym("stride"),
          sym("quant"),
          sym("qoff"),
          0n
        ]
      ],
      [
        sym("routine"),
        "rt_fbip_i64_vec_jpeg_fdct8x8",
        [
          [sym("ws"), sym("val")],
          [sym("coff"), sym("val")],
          [sym("src"), sym("val")],
          [sym("soff"), sym("val")],
          [sym("stride"), sym("val")],
          [sym("quant"), sym("val")],
          [sym("qoff"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_fdct8x8",
          sym("ws"),
          sym("coff"),
          sym("src"),
          sym("soff"),
          sym("stride"),
          sym("quant"),
          sym("qoff"),
          1n
        ]
      ],
      [
        sym("routine"),
        "rt_b_u8_vec_vp8_lpf",
        [
          [sym("mode"), sym("val")],
          [sym("dst"), sym("val")],
          [sym("doff"), sym("val")],
          [sym("stride"), sym("val")],
          [sym("cnt"), sym("val")],
          [sym("blh"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_vp8_lpf",
          sym("mode"),
          sym("dst"),
          sym("doff"),
          sym("stride"),
          sym("cnt"),
          sym("blh"),
          0n
        ]
      ],
      [
        sym("routine"),
        "rt_fbip_u8_vec_vp8_lpf",
        [
          [sym("mode"), sym("val")],
          [sym("dst"), sym("val")],
          [sym("doff"), sym("val")],
          [sym("stride"), sym("val")],
          [sym("cnt"), sym("val")],
          [sym("blh"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("tailcall"),
          "rt_w1r5_vp8_lpf",
          sym("mode"),
          sym("dst"),
          sym("doff"),
          sym("stride"),
          sym("cnt"),
          sym("blh"),
          1n
        ]
      ]
    ]
  );
}

/** Assemble all Wave 13 R5 runtime routines into one flat list appended to xa-air-rt-w1f-routines. */
export function xaAirRtW1r5Routines(): unknown {
  return append(
    [xaAirRtW1r5CloneI64vRoutine()],
    append(
      xaAirRtW1r5HwStubs(),
      append(
        [
          xaAirRtW1r5PngSwRoutine(),
          xaAirRtW1r5MediaExtSwRoutine(),
          xaAirRtW1r5Pal8RowsRoutine(),
          xaAirRtW1r5Pal8RowsExtRoutine(),
          xaAirRtW1r5AlphaSpliceExtRoutine(),
          xaAirRtW1r5MediaRowExtRoutine(),
          xaAirRtW1r5MediaExtRoutine(),
          xaAirRtW1r5ColorSwRoutine(),
          xaAirRtW1r5Color420DirSwRoutine(),
          xaAirRtW1r5ColorStrip420Routine(),
          xaAirRtW1r5Vp8FancyDirSwRoutine(),
          xaAirRtW1r5Vp8FancyStripRoutine(),
          xaAirRtW1r5ColorStripRgb420Routine(),
          xaAirRtW1r5ColorStripExtRoutine("rt_w1r5_color_strip420_ext", "rt_w1r5_color_strip420", 10n, 11n, true),
          xaAirRtW1r5ColorStripExtRoutine("rt_w1r5_vp8_fancy_strip_ext", "rt_w1r5_vp8_fancy_strip", 10n, 15n, true),
          xaAirRtW1r5ColorStripExtRoutine("rt_w1r5_color_strip_rgb420_ext", "rt_w1r5_color_strip_rgb420", 11n, 11n, null),
          xaAirRtW1r5ColorRowExtRoutine(),
          xaAirRtW1r5ColorExtRoutine(),
          xaAirRtW1r5InflateExtRoutine(),
          xaAirRtW1r5JpegEmitExtRoutine(),
          xaAirRtW1r5JpegEncRowExtRoutine(),
          xaAirRtW1r5JpegDecExtRoutine(),
          xaAirRtW1r5Vp8lDecExtRoutine(),
          xaAirRtW1r5Vp8lXformU8Routine(),
          xaAirRtW1r5JpegProgDcRoutine(),
          xaAirRtW1r5JpegProgDcScRoutine(),
          xaAirRtW1r5JpegProgSafeRoutine(),
          xaAirRtW1r5JpegProgExtRoutine(),
          xaAirRtW1r5Vp8LpfPlaneRoutine(),
          xaAirRtW1r5Vp8P0RowRoutine(),
          xaAirRtW1r5Vp8ExtRoutine(),
          xaAirRtW1r5PngCoreRoutine(),
          xaAirRtW1r5PngRoutine(),
          xaAirRtW1r5Vp8lAvg2Routine(),
          xaAirRtW1r5Vp8lAddRoutine(),
          xaAirRtW1r5Vp8lSadRoutine(),
          xaAirRtW1r5Vp8lClampRoutine(),
          xaAirRtW1r5Vp8lSwRoutine(),
          xaAirRtW1r5Vp8lRoutine(),
          xaAirRtW1r5Clamp255Routine(),
          xaAirRtW1r5IdctSwRoutine(),
          xaAirRtW1r5IdctRoutine(),
          xaAirRtW1r5Quant1Routine(),
          xaAirRtW1r5NatToZzRoutine(),
          xaAirRtW1r5FdctSwRoutine(),
          xaAirRtW1r5FdctChkqSwRoutine(),
          xaAirRtW1r5FdctRoutine(),
          xaAirRtW1r5ClampS8Routine(),
          xaAirRtW1r5AdiffRoutine(),
          xaAirRtW1r5Vp8LpfLineRoutine(),
          xaAirRtW1r5Vp8LpfSwRoutine(),
          xaAirRtW1r5Vp8LpfRoutine()
        ],
        xaAirRtW1r5Entries()
      )
    )
  );
}

