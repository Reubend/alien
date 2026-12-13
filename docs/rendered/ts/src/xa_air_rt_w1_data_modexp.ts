// [Alien pure view (ts) | 16 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Static modexp data: lazy CPUID flag word (8 B) and parameter validation error message. */
export function xaAirRtW1dModexpData(): unknown {
  return [
    [sym("data"), "rt_d_modexp_hw_flags", "raw", [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]],
    [
      sym("data"),
      "rt_d_modexp_bad",
      "string",
      "bytes-modexp-ct: invalid modulus (odd >= 3, 1..512 bytes) or input length (> 512 bytes)\n"
    ]
  ];
}

/** Portable fallback stubs for targets without the x86-64 BMI2+ADX+AVX2 Montgomery leaves. */
export function xaAirRtW1dModexpNonx64Stubs(): unknown {
  return [
    [
      sym("routine"),
      "rt_modexp_hw_probe",
      [[sym("dummy"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 1n]
    ],
    [
      sym("routine"),
      "rt_mont_mul_hw",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("tp"), sym("i64")],
        [sym("nl"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_mont_sqr_hw",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("tp"), sym("i64")],
        [sym("nl"), sym("i64")],
        [sym("cnt"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_mont_gather_hw",
      [
        [sym("dp"), sym("i64")],
        [sym("tblp"), sym("i64")],
        [sym("idx"), sym("i64")],
        [sym("nl"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_mont_rmodn_hw",
      [[sym("dp"), sym("i64")], [sym("mp"), sym("i64")], [sym("tp"), sym("i64")], [sym("nl"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_p384_mont_mul_hw",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_p384_mont_sq_hw",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_p384_add_hw",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_p384_sub_hw",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_p384_lookup_hw",
      [[sym("dp"), sym("i64")], [sym("tp"), sym("i64")], [sym("k"), sym("i64")], [sym("e"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ]
  ];
}

/** Lazy HW dispatch probe, portable 64-bit CIOS Montgomery multiply, and mul/sqr dispatch wrappers. */
// local
function xaAirRtW1dModexpMulRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_modexp_hw_flags",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("fp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_modexp_hw_flags"]]]],
          [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0n]]
        ],
        [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
        [
          sym("let"),
          [[sym("v"), sym("i64"), [sym("call"), "rt_modexp_hw_probe", 0n]]],
          [sym("store"), sym("i64"), sym("fp"), 0n, sym("v")],
          [sym("ret"), sym("v")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_modexp_mont_mul_sw",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("tp"), sym("i64")],
        [sym("nl"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("n"), sym("ptr"), [sym("i64->ptr"), sym("mp")]],
          [true, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
          [sym("n0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 1040n]],
          [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3n]],
          [sym("z"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<="), sym("z"), sym("nb")],
          [sym("store"), sym("i64"), true, sym("z"), 0n],
          [sym("set!"), sym("z"), [sym("+"), sym("z"), 8n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("nb")],
          [
            sym("let"),
            [
              [sym("bi"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
              [sym("c"), sym("i64"), 0n],
              [sym("j"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), sym("nb")],
              [
                sym("let*"),
                [
                  [sym("aj"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("j")]],
                  [sym("lo"), sym("i64"), [sym("*"), sym("aj"), sym("bi")]],
                  [sym("hi"), sym("i64"), [sym("umulh"), sym("aj"), sym("bi")]],
                  [sym("tj"), sym("i64"), [sym("load"), sym("i64"), true, sym("j")]],
                  [sym("s1"), sym("i64"), [sym("+"), sym("tj"), sym("lo")]],
                  [sym("c1"), sym("i64"), [sym("select"), [sym("u<"), sym("s1"), sym("tj")], 1n, 0n]],
                  [sym("s2"), sym("i64"), [sym("+"), sym("s1"), sym("c")]],
                  [sym("c2"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("s1")], 1n, 0n]]
                ],
                [sym("store"), sym("i64"), true, sym("j"), sym("s2")],
                [sym("set!"), sym("c"), [sym("+"), sym("hi"), [sym("+"), sym("c1"), sym("c2")]]]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
            ],
            [
              sym("let*"),
              [
                [sym("tn"), sym("i64"), [sym("load"), sym("i64"), true, sym("nb")]],
                [sym("s3"), sym("i64"), [sym("+"), sym("tn"), sym("c")]]
              ],
              [sym("store"), sym("i64"), true, sym("nb"), sym("s3")],
              [
                sym("store"),
                sym("i64"),
                true,
                [sym("+"), sym("nb"), 8n],
                [sym("select"), [sym("u<"), sym("s3"), sym("tn")], 1n, 0n]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("m"), sym("i64"), [sym("*"), [sym("load"), sym("i64"), true, 0n], sym("n0")]],
              [sym("n0w"), sym("i64"), [sym("load"), sym("i64"), sym("n"), 0n]],
              [sym("lo0"), sym("i64"), [sym("*"), sym("m"), sym("n0w")]],
              [sym("hi0"), sym("i64"), [sym("umulh"), sym("m"), sym("n0w")]],
              [sym("s0"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), true, 0n], sym("lo0")]],
              [
                sym("c"),
                sym("i64"),
                [sym("+"), sym("hi0"), [sym("select"), [sym("u<"), sym("s0"), sym("lo0")], 1n, 0n]]
              ],
              [sym("j"), sym("i64"), 8n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), sym("nb")],
              [
                sym("let*"),
                [
                  [sym("nj"), sym("i64"), [sym("load"), sym("i64"), sym("n"), sym("j")]],
                  [sym("lo"), sym("i64"), [sym("*"), sym("m"), sym("nj")]],
                  [sym("hi"), sym("i64"), [sym("umulh"), sym("m"), sym("nj")]],
                  [sym("tj"), sym("i64"), [sym("load"), sym("i64"), true, sym("j")]],
                  [sym("s1"), sym("i64"), [sym("+"), sym("tj"), sym("lo")]],
                  [sym("c1"), sym("i64"), [sym("select"), [sym("u<"), sym("s1"), sym("tj")], 1n, 0n]],
                  [sym("s2"), sym("i64"), [sym("+"), sym("s1"), sym("c")]],
                  [sym("c2"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("s1")], 1n, 0n]]
                ],
                [sym("store"), sym("i64"), true, [sym("-"), sym("j"), 8n], sym("s2")],
                [sym("set!"), sym("c"), [sym("+"), sym("hi"), [sym("+"), sym("c1"), sym("c2")]]]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
            ],
            [
              sym("let*"),
              [
                [sym("tn"), sym("i64"), [sym("load"), sym("i64"), true, sym("nb")]],
                [sym("s3"), sym("i64"), [sym("+"), sym("tn"), sym("c")]],
                [sym("c3"), sym("i64"), [sym("select"), [sym("u<"), sym("s3"), sym("tn")], 1n, 0n]]
              ],
              [sym("store"), sym("i64"), true, [sym("-"), sym("nb"), 8n], sym("s3")],
              [
                sym("store"),
                sym("i64"),
                true,
                sym("nb"),
                [sym("+"), [sym("load"), sym("i64"), true, [sym("+"), sym("nb"), 8n]], sym("c3")]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("let"),
          [[sym("bor"), sym("i64"), 0n], [sym("j"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("j"), sym("nb")],
            [
              sym("let*"),
              [
                [sym("tj"), sym("i64"), [sym("load"), sym("i64"), true, sym("j")]],
                [sym("nj"), sym("i64"), [sym("load"), sym("i64"), sym("n"), sym("j")]],
                [sym("d1"), sym("i64"), [sym("-"), sym("tj"), sym("nj")]],
                [sym("b1"), sym("i64"), [sym("select"), [sym("u<"), sym("tj"), sym("nj")], 1n, 0n]],
                [sym("d2"), sym("i64"), [sym("-"), sym("d1"), sym("bor")]],
                [sym("b2"), sym("i64"), [sym("select"), [sym("u<"), sym("d1"), sym("bor")], 1n, 0n]]
              ],
              [sym("store"), sym("i64"), sym("d"), sym("j"), sym("d2")],
              [sym("set!"), sym("bor"), [sym("or"), sym("b1"), sym("b2")]]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
          ],
          [
            sym("let"),
            [
              [
                sym("keep"),
                sym("i64"),
                [
                  sym("-"),
                  0n,
                  [sym("select"), [sym("u<"), [sym("load"), sym("i64"), true, sym("nb")], sym("bor")], 1n, 0n]
                ]
              ],
              [sym("k"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("nb")],
              [
                sym("let"),
                [
                  [sym("tv"), sym("i64"), [sym("load"), sym("i64"), true, sym("k")]],
                  [sym("dv"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("k")]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("d"),
                  sym("k"),
                  [sym("xor"), sym("dv"), [sym("and"), sym("keep"), [sym("xor"), sym("tv"), sym("dv")]]]
                ]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_modexp_mont_mul",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("sb"), sym("i64")],
        [sym("nl"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("hw"), 2n], 0n],
        [
          sym("call-void"),
          "rt_mont_mul_hw",
          sym("dp"),
          sym("ap"),
          sym("bp"),
          sym("sb"),
          [sym("+"), sym("sb"), 3072n],
          sym("nl")
        ],
        [
          sym("call-void"),
          "rt_w1d_modexp_mont_mul_sw",
          sym("dp"),
          sym("ap"),
          sym("bp"),
          sym("sb"),
          [sym("+"), sym("sb"), 3072n],
          sym("nl")
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_modexp_mont_sqr_n",
      [
        [sym("dp"), sym("i64")],
        [sym("sb"), sym("i64")],
        [sym("nl"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("hw"), 2n], 0n],
        [
          sym("call-void"),
          "rt_mont_sqr_hw",
          sym("dp"),
          sym("dp"),
          sym("sb"),
          [sym("+"), sym("sb"), 3072n],
          sym("nl"),
          sym("cnt")
        ],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("cnt")],
            [
              sym("call-void"),
              "rt_w1d_modexp_mont_mul_sw",
              sym("dp"),
              sym("dp"),
              sym("dp"),
              sym("sb"),
              [sym("+"), sym("sb"), 3072n],
              sym("nl")
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ]
    ]
  ];
}

/** Constant-time limb arithmetic helpers: fused 2-pass modular doubling and modular addition. */
// local
function xaAirRtW1dModexpArithRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_modexp_dbl_mod",
      [
        [sym("dp"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("tmp_p"), sym("i64")],
        [sym("nl"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("n"), sym("ptr"), [sym("i64->ptr"), sym("mp")]],
          [sym("u"), sym("ptr"), [sym("i64->ptr"), sym("tmp_p")]],
          [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3n]],
          [sym("carry"), sym("i64"), 0n],
          [sym("bor"), sym("i64"), 0n],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("nb")],
          [
            sym("let*"),
            [
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("j")]],
              [sym("y"), sym("i64"), [sym("or"), [sym("shl"), sym("x"), 1n], sym("carry")]],
              [sym("nj"), sym("i64"), [sym("load"), sym("i64"), sym("n"), sym("j")]],
              [sym("d1"), sym("i64"), [sym("-"), sym("y"), sym("nj")]],
              [sym("b1"), sym("i64"), [sym("select"), [sym("u<"), sym("y"), sym("nj")], 1n, 0n]],
              [sym("d2"), sym("i64"), [sym("-"), sym("d1"), sym("bor")]],
              [sym("b2"), sym("i64"), [sym("select"), [sym("u<"), sym("d1"), sym("bor")], 1n, 0n]]
            ],
            [sym("set!"), sym("carry"), [sym("shr"), sym("x"), 63n]],
            [sym("store"), sym("i64"), sym("d"), sym("j"), sym("y")],
            [sym("store"), sym("i64"), sym("u"), sym("j"), sym("d2")],
            [sym("set!"), sym("bor"), [sym("or"), sym("b1"), sym("b2")]]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
        ],
        [
          sym("let"),
          [
            [
              sym("keep"),
              sym("i64"),
              [sym("-"), 0n, [sym("select"), [sym("u<"), sym("carry"), sym("bor")], 1n, 0n]]
            ],
            [sym("k"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("nb")],
            [
              sym("let"),
              [
                [sym("xv"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("k")]],
                [sym("uv"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("k")]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("d"),
                sym("k"),
                [sym("xor"), sym("uv"), [sym("and"), sym("keep"), [sym("xor"), sym("xv"), sym("uv")]]]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_modexp_add_mod",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("tmp_p"), sym("i64")],
        [sym("nl"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("n"), sym("ptr"), [sym("i64->ptr"), sym("mp")]],
          [sym("u"), sym("ptr"), [sym("i64->ptr"), sym("tmp_p")]],
          [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3n]],
          [sym("carry"), sym("i64"), 0n],
          [sym("bor"), sym("i64"), 0n],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("nb")],
          [
            sym("let*"),
            [
              [sym("aj"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("j")]],
              [sym("bj"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("j")]],
              [sym("s1"), sym("i64"), [sym("+"), sym("aj"), sym("bj")]],
              [sym("c1"), sym("i64"), [sym("select"), [sym("u<"), sym("s1"), sym("aj")], 1n, 0n]],
              [sym("s2"), sym("i64"), [sym("+"), sym("s1"), sym("carry")]],
              [sym("c2"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("s1")], 1n, 0n]],
              [sym("nj"), sym("i64"), [sym("load"), sym("i64"), sym("n"), sym("j")]],
              [sym("d1"), sym("i64"), [sym("-"), sym("s2"), sym("nj")]],
              [sym("b1"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("nj")], 1n, 0n]],
              [sym("d2"), sym("i64"), [sym("-"), sym("d1"), sym("bor")]],
              [sym("b2"), sym("i64"), [sym("select"), [sym("u<"), sym("d1"), sym("bor")], 1n, 0n]]
            ],
            [sym("store"), sym("i64"), sym("d"), sym("j"), sym("s2")],
            [sym("store"), sym("i64"), sym("u"), sym("j"), sym("d2")],
            [sym("set!"), sym("carry"), [sym("or"), sym("c1"), sym("c2")]],
            [sym("set!"), sym("bor"), [sym("or"), sym("b1"), sym("b2")]]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
        ],
        [
          sym("let"),
          [
            [
              sym("keep"),
              sym("i64"),
              [sym("-"), 0n, [sym("select"), [sym("u<"), sym("carry"), sym("bor")], 1n, 0n]]
            ],
            [sym("k"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("nb")],
            [
              sym("let"),
              [
                [sym("sv"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("k")]],
                [sym("uv"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("k")]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("d"),
                sym("k"),
                [sym("xor"), sym("uv"), [sym("and"), sym("keep"), [sym("xor"), sym("sv"), sym("uv")]]]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
          ]
        ]
      ]
    ]
  ];
}

/** Big-endian byte pack/unpack and constant-time masked 16-entry table gather (AVX2 + portable). */
// local
function xaAirRtW1dModexpIoRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_modexp_unpack_be",
      [
        [sym("dp"), sym("i64")],
        [sym("sp"), sym("i64")],
        [sym("blen"), sym("i64")],
        [sym("nl"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
          [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3n]],
          [sym("j"), sym("i64"), 0n],
          [sym("k"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("nb")],
          [sym("store"), sym("i64"), sym("d"), sym("j"), 0n],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("blen")],
          [
            sym("let*"),
            [
              [
                sym("bv"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i8"), sym("s"), [sym("-"), [sym("-"), sym("blen"), 1n], sym("k")]]
                ]
              ],
              [sym("off"), sym("i64"), [sym("shl"), [sym("shr"), sym("k"), 3n], 3n]],
              [sym("sh"), sym("i64"), [sym("shl"), [sym("and"), sym("k"), 7n], 3n]]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("d"),
              sym("off"),
              [sym("or"), [sym("load"), sym("i64"), sym("d"), sym("off")], [sym("shl"), sym("bv"), sym("sh")]]
            ]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_modexp_pack_be",
      [[sym("op"), sym("i64")], [sym("sp"), sym("i64")], [sym("mlen"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]],
          [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
          [sym("k"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("mlen")],
          [
            sym("let*"),
            [
              [
                sym("w"),
                sym("i64"),
                [sym("load"), sym("i64"), sym("s"), [sym("shl"), [sym("shr"), sym("k"), 3n], 3n]]
              ],
              [
                sym("bv"),
                sym("i64"),
                [sym("and"), [sym("shr"), sym("w"), [sym("shl"), [sym("and"), sym("k"), 7n], 3n]], 255n]
              ]
            ],
            [
              sym("store"),
              sym("i8"),
              sym("o"),
              [sym("-"), [sym("-"), sym("mlen"), 1n], sym("k")],
              [sym("trunc"), sym("i8"), sym("bv")]
            ]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_modexp_ct_gather",
      [
        [sym("dp"), sym("i64")],
        [sym("tblp"), sym("i64")],
        [sym("idx"), sym("i64")],
        [sym("nl"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("hw"), 2n], 0n],
        [sym("call-void"), "rt_mont_gather_hw", sym("dp"), sym("tblp"), sym("idx"), sym("nl")],
        [
          sym("let"),
          [
            [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
            [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3n]],
            [sym("j"), sym("i64"), 0n],
            [sym("k"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("j"), sym("nb")],
            [sym("store"), sym("i64"), sym("d"), sym("j"), 0n],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), 16n],
            [
              sym("let*"),
              [
                [sym("diff"), sym("i64"), [sym("xor"), sym("k"), sym("idx")]],
                [sym("nz"), sym("i64"), [sym("shr"), [sym("or"), sym("diff"), [sym("-"), 0n, sym("diff")]], 63n]],
                [sym("mask"), sym("i64"), [sym("-"), sym("nz"), 1n]],
                [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tblp"), [sym("*"), sym("k"), sym("nb")]]]],
                [sym("o"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("o"), sym("nb")],
                [
                  sym("store"),
                  sym("i64"),
                  sym("d"),
                  sym("o"),
                  [
                    sym("or"),
                    [sym("load"), sym("i64"), sym("d"), sym("o")],
                    [sym("and"), [sym("load"), sym("i64"), sym("ep"), sym("o")], sym("mask")]
                  ]
                ],
                [sym("set!"), sym("o"), [sym("+"), sym("o"), 8n]]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ]
        ]
      ]
    ]
  ];
}

/** Montgomery setup (`R mod N`, `R^2 mod N`), Horner base reduction, and 4-bit window step. */
// local
function xaAirRtW1dModexpPrepRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_modexp_setup_r2",
      [[sym("sb"), sym("i64")], [sym("nl"), sym("i64")], [sym("hw"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("omp"), sym("i64"), [sym("+"), sym("sb"), 1024n]],
          [sym("r2p"), sym("i64"), [sym("+"), sym("sb"), 512n]],
          [sym("winp"), sym("i64"), [sym("+"), sym("sb"), 2560n]],
          [sym("tmpp"), sym("i64"), [sym("+"), sym("sb"), 2048n]],
          [sym("om"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sb"), 1024n]]],
          [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 2n], 0n],
          [sym("call-void"), "rt_mont_rmodn_hw", sym("omp"), sym("sb"), sym("tmpp"), sym("nl")],
          [
            sym("let"),
            [
              [sym("j"), sym("i64"), 0n],
              [sym("bits"), sym("i64"), [sym("shl"), sym("nl"), 6n]],
              [sym("b"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), sym("nb")],
              [sym("store"), sym("i64"), sym("om"), sym("j"), 0n],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
            ],
            [sym("store"), sym("i64"), sym("om"), 0n, 1n],
            [
              sym("while"),
              [sym("<"), sym("b"), sym("bits")],
              [sym("call-void"), "rt_w1d_modexp_dbl_mod", sym("omp"), sym("sb"), sym("tmpp"), sym("nl")],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
            ]
          ]
        ],
        [sym("memcpy"), [sym("i64->ptr"), sym("winp")], sym("om"), sym("nb")],
        [sym("call-void"), "rt_w1d_modexp_dbl_mod", sym("winp"), sym("sb"), sym("tmpp"), sym("nl")],
        [sym("call-void"), "rt_w1d_modexp_mont_sqr_n", sym("winp"), sym("sb"), sym("nl"), 6n, sym("hw")],
        [sym("memcpy"), [sym("i64->ptr"), sym("r2p")], sym("om"), sym("nb")],
        [
          sym("let"),
          [[sym("e"), sym("i64"), sym("nl")]],
          [
            sym("while"),
            [sym(">"), sym("e"), 0n],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("e"), 1n], 0n],
              [
                sym("call-void"),
                "rt_w1d_modexp_mont_mul",
                sym("r2p"),
                sym("r2p"),
                sym("winp"),
                sym("sb"),
                sym("nl"),
                sym("hw")
              ]
            ],
            [sym("set!"), sym("e"), [sym("shr"), sym("e"), 1n]],
            [
              sym("if"),
              [sym(">"), sym("e"), 0n],
              [sym("call-void"), "rt_w1d_modexp_mont_sqr_n", sym("winp"), sym("sb"), sym("nl"), 1n, sym("hw")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_modexp_reduce_base",
      [
        [sym("sb"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("blen"), sym("i64")],
        [sym("nl"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("accp"), sym("i64"), [sym("+"), sym("sb"), 1536n]],
          [sym("r2p"), sym("i64"), [sym("+"), sym("sb"), 512n]],
          [sym("tmpp"), sym("i64"), [sym("+"), sym("sb"), 2048n]],
          [sym("winp"), sym("i64"), [sym("+"), sym("sb"), 2560n]],
          [sym("ap"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sb"), 1536n]]],
          [sym("cbytes"), sym("i64"), [sym("shl"), sym("nl"), 3n]],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("cbytes")],
          [sym("store"), sym("i64"), sym("ap"), sym("j"), 0n],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
        ],
        [
          sym("if"),
          [sym(">"), sym("blen"), 0n],
          [
            sym("let"),
            [[sym("first"), sym("i64"), sym("blen")]],
            [
              sym("while"),
              [sym(">"), sym("first"), sym("cbytes")],
              [sym("set!"), sym("first"), [sym("-"), sym("first"), sym("cbytes")]]
            ],
            [sym("call-void"), "rt_w1d_modexp_unpack_be", sym("winp"), sym("bp"), sym("first"), sym("nl")],
            [
              sym("call-void"),
              "rt_w1d_modexp_mont_mul",
              sym("accp"),
              sym("winp"),
              sym("r2p"),
              sym("sb"),
              sym("nl"),
              sym("hw")
            ],
            [
              sym("let"),
              [[sym("pos"), sym("i64"), sym("first")]],
              [
                sym("while"),
                [sym("<"), sym("pos"), sym("blen")],
                [
                  sym("call-void"),
                  "rt_w1d_modexp_mont_mul",
                  sym("tmpp"),
                  sym("accp"),
                  sym("r2p"),
                  sym("sb"),
                  sym("nl"),
                  sym("hw")
                ],
                [
                  sym("call-void"),
                  "rt_w1d_modexp_unpack_be",
                  sym("winp"),
                  [sym("+"), sym("bp"), sym("pos")],
                  sym("cbytes"),
                  sym("nl")
                ],
                [
                  sym("call-void"),
                  "rt_w1d_modexp_mont_mul",
                  sym("accp"),
                  sym("winp"),
                  sym("r2p"),
                  sym("sb"),
                  sym("nl"),
                  sym("hw")
                ],
                [
                  sym("call-void"),
                  "rt_w1d_modexp_add_mod",
                  sym("accp"),
                  sym("tmpp"),
                  sym("accp"),
                  sym("sb"),
                  sym("winp"),
                  sym("nl")
                ],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("cbytes")]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_modexp_step4",
      [
        [sym("sb"), sym("i64")],
        [sym("nib"), sym("i64")],
        [sym("nl"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("accp"), sym("i64"), [sym("+"), sym("sb"), 1536n]],
          [sym("winp"), sym("i64"), [sym("+"), sym("sb"), 2560n]],
          [sym("tblp"), sym("i64"), [sym("+"), sym("sb"), 4128n]]
        ],
        [sym("call-void"), "rt_w1d_modexp_mont_sqr_n", sym("accp"), sym("sb"), sym("nl"), 4n, sym("hw")],
        [
          sym("call-void"),
          "rt_w1d_modexp_ct_gather",
          sym("winp"),
          sym("tblp"),
          sym("nib"),
          sym("nl"),
          sym("hw")
        ],
        [
          sym("call-void"),
          "rt_w1d_modexp_mont_mul",
          sym("accp"),
          sym("accp"),
          sym("winp"),
          sym("sb"),
          sym("nl"),
          sym("hw")
        ]
      ]
    ]
  ];
}

/** Exponentiation driver and `bytes-modexp-ct` builtin entrypoint. */
// local
function xaAirRtW1dModexpEntryRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_modexp_raw",
      [[sym("ob"), sym("i64")], [sym("oe"), sym("i64")], [sym("om"), sym("i64")], [sym("oo"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("blen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob")], 8n]],
          [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oe")], 8n]],
          [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8n]],
          [sym("nl"), sym("i64"), [sym("shr"), [sym("+"), sym("mlen"), 7n], 3n]],
          [sym("stride"), sym("i64"), [sym("shl"), sym("nl"), 3n]],
          [sym("hw"), sym("i64"), [sym("call"), "rt_w1d_modexp_hw_flags"]],
          [sym("scr"), sym("ptr"), [sym("alloca"), 12800n]],
          [sym("sb"), sym("i64"), [sym("ptr->i64"), sym("scr")]],
          [sym("omp"), sym("i64"), [sym("+"), sym("sb"), 1024n]],
          [sym("accp"), sym("i64"), [sym("+"), sym("sb"), 1536n]],
          [sym("tmpp"), sym("i64"), [sym("+"), sym("sb"), 2048n]],
          [sym("winp"), sym("i64"), [sym("+"), sym("sb"), 2560n]],
          [sym("tblp"), sym("i64"), [sym("+"), sym("sb"), 4128n]]
        ],
        [
          sym("call-void"),
          "rt_w1d_modexp_unpack_be",
          sym("sb"),
          [sym("+"), sym("om"), 16n],
          sym("mlen"),
          sym("nl")
        ],
        [
          sym("let*"),
          [
            [sym("w0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n]],
            [sym("inv"), sym("i64"), 1n]
          ],
          [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2n, [sym("*"), sym("w0"), sym("inv")]]]],
          [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2n, [sym("*"), sym("w0"), sym("inv")]]]],
          [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2n, [sym("*"), sym("w0"), sym("inv")]]]],
          [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2n, [sym("*"), sym("w0"), sym("inv")]]]],
          [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2n, [sym("*"), sym("w0"), sym("inv")]]]],
          [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2n, [sym("*"), sym("w0"), sym("inv")]]]],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("sb"), 3072n]],
            1040n,
            [sym("-"), 0n, sym("inv")]
          ]
        ],
        [sym("call-void"), "rt_w1d_modexp_setup_r2", sym("sb"), sym("nl"), sym("hw")],
        [
          sym("call-void"),
          "rt_w1d_modexp_reduce_base",
          sym("sb"),
          [sym("+"), sym("ob"), 16n],
          sym("blen"),
          sym("nl"),
          sym("hw")
        ],
        [sym("memcpy"), [sym("i64->ptr"), sym("tblp")], [sym("i64->ptr"), sym("omp")], sym("stride")],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), sym("tblp"), sym("stride")]],
          [sym("i64->ptr"), sym("accp")],
          sym("stride")
        ],
        [
          sym("let"),
          [[sym("k"), sym("i64"), 2n]],
          [
            sym("while"),
            [sym("<"), sym("k"), 16n],
            [
              sym("call-void"),
              "rt_w1d_modexp_mont_mul",
              [sym("+"), sym("tblp"), [sym("*"), sym("k"), sym("stride")]],
              [sym("+"), sym("tblp"), [sym("*"), [sym("-"), sym("k"), 1n], sym("stride")]],
              [sym("+"), sym("tblp"), sym("stride")],
              sym("sb"),
              sym("nl"),
              sym("hw")
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("elen"), 0n],
          [sym("memcpy"), [sym("i64->ptr"), sym("accp")], [sym("i64->ptr"), sym("omp")], sym("stride")],
          [
            sym("let*"),
            [
              [sym("es"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("oe"), 16n]]],
              [sym("b0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("es"), 0n]]],
              [sym("i"), sym("i64"), 1n]
            ],
            [
              sym("call-void"),
              "rt_w1d_modexp_ct_gather",
              sym("accp"),
              sym("tblp"),
              [sym("shr"), sym("b0"), 4n],
              sym("nl"),
              sym("hw")
            ],
            [
              sym("call-void"),
              "rt_w1d_modexp_step4",
              sym("sb"),
              [sym("and"), sym("b0"), 15n],
              sym("nl"),
              sym("hw")
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("elen")],
              [
                sym("let"),
                [[sym("eb"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("es"), sym("i")]]]],
                [
                  sym("call-void"),
                  "rt_w1d_modexp_step4",
                  sym("sb"),
                  [sym("shr"), sym("eb"), 4n],
                  sym("nl"),
                  sym("hw")
                ],
                [
                  sym("call-void"),
                  "rt_w1d_modexp_step4",
                  sym("sb"),
                  [sym("and"), sym("eb"), 15n],
                  sym("nl"),
                  sym("hw")
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("j"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("j"), sym("stride")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("winp")], sym("j"), 0n],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("winp")], 0n, 1n],
        [
          sym("call-void"),
          "rt_w1d_modexp_mont_mul",
          sym("tmpp"),
          sym("accp"),
          sym("winp"),
          sym("sb"),
          sym("nl"),
          sym("hw")
        ],
        [sym("call-void"), "rt_w1d_modexp_pack_be", [sym("+"), sym("oo"), 16n], sym("tmpp"), sym("mlen")],
        [
          sym("call-void"),
          "rt_w1d_aead_zero_buf",
          sym("scr"),
          [sym("+"), 4128n, [sym("shl"), sym("stride"), 4n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_modexp_scrub_stack",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noinline")],
      [
        sym("let"),
        [[sym("buf"), sym("ptr"), [sym("alloca"), 14336n]]],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 14336n]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_modexp_ct",
      [[sym("base"), sym("val")], [sym("exp"), sym("val")], [sym("mod"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("base")]],
          [sym("we"), sym("i64"), [sym("val->i64"), sym("exp")]],
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("mod")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wb"), 7n], 2n],
            [sym("!="), [sym("and"), sym("we"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wm"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [
              sym("blen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n]
            ],
            [
              sym("elen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("we"), 2n]], 8n]
            ],
            [
              sym("mlen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), [sym("-"), sym("mlen"), 1n], 511n],
              [sym("u>"), sym("blen"), 512n],
              [sym("u>"), sym("elen"), 512n]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_modexp_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("mp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("-"), sym("wm"), 2n], 16n]]],
              [
                sym("last"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("mp0"), [sym("-"), sym("mlen"), 1n]]]
              ],
              [sym("hi_or"), sym("i64"), 0n],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), [sym("-"), sym("mlen"), 1n]],
              [
                sym("set!"),
                sym("hi_or"),
                [sym("or"), sym("hi_or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("mp0"), sym("i")]]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("bad"),
                  sym("i64"),
                  [
                    sym("or"),
                    [sym("xor"), [sym("and"), sym("last"), 1n], 1n],
                    [
                      sym("and"),
                      [sym("select"), [sym("=="), sym("hi_or"), 0n], 1n, 0n],
                      [sym("select"), [sym("<"), sym("last"), 3n], 1n, 0n]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("bad"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_modexp_bad"]],
                  [sym("ret"), [null]]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("let*"),
              [
                [sym("nl"), sym("i64"), [sym("shr"), [sym("+"), sym("mlen"), 7n], 3n]],
                [sym("nl2"), sym("i64"), [sym("*"), sym("nl"), sym("nl")]]
              ],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [
                  sym("+"),
                  [sym("+"), 1n, [sym("shl"), sym("nl2"), 2n]],
                  [sym("shr"), [sym("*"), sym("nl2"), [sym("+"), [sym("shl"), sym("elen"), 3n], 48n]], 2n]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("mlen")]],
              [sym("ob"), sym("i64"), [sym("-"), [sym("val->i64"), sym("base")], 2n]],
              [sym("oe"), sym("i64"), [sym("-"), [sym("val->i64"), sym("exp")], 2n]],
              [sym("om"), sym("i64"), [sym("-"), [sym("val->i64"), sym("mod")], 2n]],
              [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
            ],
            [sym("call-void"), "rt_w1d_modexp_raw", sym("ob"), sym("oe"), sym("om"), sym("oo")],
            [sym("call-void"), "rt_w1d_modexp_scrub_stack"],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Portable 6x64-bit P-384 field arithmetic (part 1): prime words, csub, add, and sub. */
// local
function xaAirRtW1dP384SwLo(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_p384_pw",
      [[sym("i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("select"),
          [sym("=="), sym("i"), 0n],
          4294967295n,
          [
            sym("select"),
            [sym("=="), sym("i"), 1n],
            -4294967296n,
            [sym("select"), [sym("=="), sym("i"), 2n], -2n, -1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_csub",
      [[sym("dp"), sym("i64")], [sym("sp"), sym("i64")], [sym("top"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
          [sym("u"), sym("ptr"), [sym("alloca"), 48n]],
          [sym("w"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 6n],
          [
            sym("let*"),
            [
              [sym("o"), sym("i64"), [sym("shl"), sym("i"), 3n]],
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("s"), sym("o")]],
              [sym("pj"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_pw", sym("i")]],
              [sym("y"), sym("i64"), [sym("-"), sym("x"), sym("pj")]]
            ],
            [sym("store"), sym("i64"), sym("u"), sym("o"), [sym("-"), sym("y"), sym("w")]],
            [
              sym("set!"),
              sym("w"),
              [
                sym("+"),
                [sym("select"), [sym("u<"), sym("x"), sym("pj")], 1n, 0n],
                [sym("select"), [sym("u<"), sym("y"), sym("w")], 1n, 0n]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("let"),
          [
            [
              sym("keep"),
              sym("i64"),
              [sym("-"), 0n, [sym("select"), [sym("u<"), sym("top"), sym("w")], 1n, 0n]]
            ],
            [sym("j"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("j"), 48n],
            [
              sym("let"),
              [
                [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("s"), sym("j")]],
                [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("j")]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("d"),
                sym("j"),
                [sym("xor"), sym("y"), [sym("and"), sym("keep"), [sym("xor"), sym("x"), sym("y")]]]
              ],
              [sym("store"), sym("i64"), sym("u"), sym("j"), 0n]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_add_sw",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("u"), sym("ptr"), [sym("alloca"), 48n]],
          [sym("c"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 48n],
          [
            sym("let*"),
            [
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("i")]],
              [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("load"), sym("i64"), sym("b"), sym("i")]]],
              [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
            ],
            [sym("store"), sym("i64"), sym("u"), sym("i"), sym("s2")],
            [
              sym("set!"),
              sym("c"),
              [
                sym("+"),
                [sym("select"), [sym("u<"), sym("s"), sym("x")], 1n, 0n],
                [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1n, 0n]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [sym("call-void"), "rt_w1d_ecc_p384_csub", sym("dp"), [sym("ptr->i64"), sym("u")], sym("c")],
        [sym("memset"), sym("u"), 0n, 48n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_sub_sw",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("u"), sym("ptr"), [sym("alloca"), 48n]],
          [sym("w"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 48n],
          [
            sym("let*"),
            [
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("i")]],
              [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
              [sym("z"), sym("i64"), [sym("-"), sym("x"), sym("y")]]
            ],
            [sym("store"), sym("i64"), sym("u"), sym("i"), [sym("-"), sym("z"), sym("w")]],
            [
              sym("set!"),
              sym("w"),
              [
                sym("+"),
                [sym("select"), [sym("u<"), sym("x"), sym("y")], 1n, 0n],
                [sym("select"), [sym("u<"), sym("z"), sym("w")], 1n, 0n]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("let"),
          [
            [sym("m"), sym("i64"), [sym("-"), 0n, sym("w")]],
            [sym("c"), sym("i64"), 0n],
            [sym("j"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("j"), 6n],
            [
              sym("let*"),
              [
                [sym("o"), sym("i64"), [sym("shl"), sym("j"), 3n]],
                [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("o")]],
                [
                  sym("s"),
                  sym("i64"),
                  [sym("+"), sym("x"), [sym("and"), sym("m"), [sym("call"), "rt_w1d_ecc_p384_pw", sym("j")]]]
                ],
                [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
              ],
              [sym("store"), sym("i64"), sym("d"), sym("o"), sym("s2")],
              [sym("store"), sym("i64"), sym("u"), sym("o"), 0n],
              [
                sym("set!"),
                sym("c"),
                [
                  sym("+"),
                  [sym("select"), [sym("u<"), sym("s"), sym("x")], 1n, 0n],
                  [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1n, 0n]
                ]
              ]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
          ]
        ]
      ]
    ]
  ];
}

/** Portable 6x64-bit P-384 CIOS Montgomery multiply/square (multiply-free sparse reduction) and HW/SW dispatch. */
// local
function xaAirRtW1dP384SwHi(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_p384_mul_sw",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("tp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [true, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("memset"), true, 0n, 64n],
        [
          sym("while"),
          [sym("<"), sym("i"), 48n],
          [
            sym("let"),
            [
              [sym("bi"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
              [sym("c"), sym("i64"), 0n],
              [sym("j"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), 48n],
              [
                sym("let*"),
                [
                  [sym("aj"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("j")]],
                  [sym("lo"), sym("i64"), [sym("*"), sym("aj"), sym("bi")]],
                  [sym("hi"), sym("i64"), [sym("umulh"), sym("aj"), sym("bi")]],
                  [sym("tj"), sym("i64"), [sym("load"), sym("i64"), true, sym("j")]],
                  [sym("s1"), sym("i64"), [sym("+"), sym("tj"), sym("lo")]],
                  [sym("s2"), sym("i64"), [sym("+"), sym("s1"), sym("c")]]
                ],
                [sym("store"), sym("i64"), true, sym("j"), sym("s2")],
                [
                  sym("set!"),
                  sym("c"),
                  [
                    sym("+"),
                    sym("hi"),
                    [
                      sym("+"),
                      [sym("select"), [sym("u<"), sym("s1"), sym("tj")], 1n, 0n],
                      [sym("select"), [sym("u<"), sym("s2"), sym("s1")], 1n, 0n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
            ],
            [
              sym("let*"),
              [
                [sym("t6"), sym("i64"), [sym("load"), sym("i64"), true, 48n]],
                [sym("s6"), sym("i64"), [sym("+"), sym("t6"), sym("c")]]
              ],
              [sym("store"), sym("i64"), true, 48n, sym("s6")],
              [sym("store"), sym("i64"), true, 56n, [sym("select"), [sym("u<"), sym("s6"), sym("t6")], 1n, 0n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("t0"), sym("i64"), [sym("load"), sym("i64"), true, 0n]],
              [sym("lv"), sym("i64"), [sym("shl"), sym("t0"), 32n]],
              [sym("m"), sym("i64"), [sym("+"), sym("t0"), sym("lv")]],
              [sym("cf"), sym("i64"), [sym("select"), [sym("u<"), sym("m"), sym("t0")], 1n, 0n]],
              [sym("hv"), sym("i64"), [sym("shr"), sym("m"), 32n]],
              [sym("c0"), sym("i64"), [sym("+"), sym("hv"), sym("cf")]],
              [sym("v1"), sym("i64"), [sym("load"), sym("i64"), true, 8n]],
              [sym("r1"), sym("i64"), [sym("+"), sym("v1"), sym("c0")]],
              [sym("c"), sym("i64"), [sym("select"), [sym("u<"), sym("r1"), sym("v1")], 1n, 0n]],
              [sym("k"), sym("i64"), 16n]
            ],
            [sym("store"), sym("i64"), true, 8n, sym("r1")],
            [
              sym("while"),
              [sym("<"), sym("k"), 48n],
              [
                sym("let*"),
                [
                  [sym("vk"), sym("i64"), [sym("load"), sym("i64"), true, sym("k")]],
                  [sym("rk"), sym("i64"), [sym("+"), sym("vk"), sym("c")]]
                ],
                [sym("store"), sym("i64"), true, sym("k"), sym("rk")],
                [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("rk"), sym("vk")], 1n, 0n]]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
            ],
            [
              sym("let*"),
              [
                [sym("v6"), sym("i64"), [sym("load"), sym("i64"), true, 48n]],
                [sym("r6a"), sym("i64"), [sym("+"), sym("v6"), sym("m")]],
                [sym("c6a"), sym("i64"), [sym("select"), [sym("u<"), sym("r6a"), sym("v6")], 1n, 0n]],
                [sym("r6b"), sym("i64"), [sym("+"), sym("r6a"), sym("c")]],
                [sym("c6b"), sym("i64"), [sym("select"), [sym("u<"), sym("r6b"), sym("r6a")], 1n, 0n]]
              ],
              [sym("store"), sym("i64"), true, 48n, sym("r6b")],
              [
                sym("store"),
                sym("i64"),
                true,
                56n,
                [sym("+"), [sym("load"), sym("i64"), true, 56n], [sym("+"), sym("c6a"), sym("c6b")]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("mh"), sym("i64"), [sym("+"), sym("m"), sym("hv")]],
                [sym("mh_hi"), sym("i64"), [sym("select"), [sym("u<"), sym("mh"), sym("m")], 1n, 0n]],
                [sym("u1"), sym("i64"), [sym("load"), sym("i64"), true, 8n]],
                [sym("bor"), sym("i64"), [sym("select"), [sym("u<"), sym("u1"), sym("lv")], 1n, 0n]],
                [sym("u2"), sym("i64"), [sym("load"), sym("i64"), true, 16n]],
                [sym("d2a"), sym("i64"), [sym("-"), sym("u2"), sym("mh")]],
                [sym("b2a"), sym("i64"), [sym("select"), [sym("u<"), sym("u2"), sym("mh")], 1n, 0n]],
                [sym("d2b"), sym("i64"), [sym("-"), sym("d2a"), sym("bor")]],
                [sym("b2b"), sym("i64"), [sym("select"), [sym("u<"), sym("d2a"), sym("bor")], 1n, 0n]],
                [sym("q"), sym("i64"), 24n]
              ],
              [sym("store"), sym("i64"), true, 0n, [sym("-"), sym("u1"), sym("lv")]],
              [sym("store"), sym("i64"), true, 8n, sym("d2b")],
              [sym("set!"), sym("bor"), [sym("+"), sym("mh_hi"), [sym("+"), sym("b2a"), sym("b2b")]]],
              [
                sym("while"),
                [sym("<"), sym("q"), 56n],
                [
                  sym("let"),
                  [[sym("uq"), sym("i64"), [sym("load"), sym("i64"), true, sym("q")]]],
                  [sym("store"), sym("i64"), true, [sym("-"), sym("q"), 8n], [sym("-"), sym("uq"), sym("bor")]],
                  [sym("set!"), sym("bor"), [sym("select"), [sym("u<"), sym("uq"), sym("bor")], 1n, 0n]]
                ],
                [sym("set!"), sym("q"), [sym("+"), sym("q"), 8n]]
              ],
              [sym("store"), sym("i64"), true, 48n, [sym("-"), [sym("load"), sym("i64"), true, 56n], sym("bor")]],
              [sym("store"), sym("i64"), true, 56n, 0n]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("call-void"),
          "rt_w1d_ecc_p384_csub",
          sym("dp"),
          sym("tp"),
          [sym("load"), sym("i64"), true, 48n]
        ],
        [sym("memset"), true, 0n, 64n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_sqr_sw",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")], [sym("tp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("src"), sym("i64"), sym("ap")], [sym("k"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("n")],
          [sym("call-void"), "rt_w1d_ecc_p384_mul_sw", sym("dp"), sym("src"), sym("src"), sym("tp")],
          [sym("set!"), sym("src"), sym("dp")],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_mul",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("hw"), sym("i64")],
        [sym("tp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), sym("hw"), 0n],
        [sym("call-void"), "rt_p384_mont_mul_hw", sym("dp"), sym("ap"), sym("bp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul_sw", sym("dp"), sym("ap"), sym("bp"), sym("tp")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_sqr",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("hw"), sym("i64")],
        [sym("tp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), sym("hw"), 0n],
        [sym("call-void"), "rt_p384_mont_sq_hw", sym("dp"), sym("ap"), sym("n")],
        [sym("call-void"), "rt_w1d_ecc_p384_sqr_sw", sym("dp"), sym("ap"), sym("n"), sym("tp")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_add",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("hw"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), sym("hw"), 0n],
        [sym("call-void"), "rt_p384_add_hw", sym("dp"), sym("ap"), sym("bp")],
        [sym("call-void"), "rt_w1d_ecc_p384_add_sw", sym("dp"), sym("ap"), sym("bp")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_sub",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("hw"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), sym("hw"), 0n],
        [sym("call-void"), "rt_p384_sub_hw", sym("dp"), sym("ap"), sym("bp")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub_sw", sym("dp"), sym("ap"), sym("bp")]
      ]
    ]
  ];
}

/** P-384 8x48 <-> 6x64 lane codec, branch-free zero mask, and signed 5-bit Booth window extractor. */
// local
function xaAirRtW1dP384Codec(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_p384_pack",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("m"), sym("i64"), 281474976710655n],
          [sym("l0"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 0n], sym("m")]],
          [sym("l1"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 8n], sym("m")]],
          [sym("l2"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 16n], sym("m")]],
          [sym("l3"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 24n], sym("m")]],
          [sym("l4"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 32n], sym("m")]],
          [sym("l5"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 40n], sym("m")]],
          [sym("l6"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 48n], sym("m")]],
          [sym("l7"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 56n], sym("m")]]
        ],
        [sym("store"), sym("i64"), sym("d"), 0n, [sym("or"), sym("l0"), [sym("shl"), sym("l1"), 48n]]],
        [
          sym("store"),
          sym("i64"),
          sym("d"),
          8n,
          [sym("or"), [sym("shr"), sym("l1"), 16n], [sym("shl"), sym("l2"), 32n]]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("d"),
          16n,
          [sym("or"), [sym("shr"), sym("l2"), 32n], [sym("shl"), sym("l3"), 16n]]
        ],
        [sym("store"), sym("i64"), sym("d"), 24n, [sym("or"), sym("l4"), [sym("shl"), sym("l5"), 48n]]],
        [
          sym("store"),
          sym("i64"),
          sym("d"),
          32n,
          [sym("or"), [sym("shr"), sym("l5"), 16n], [sym("shl"), sym("l6"), 32n]]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("d"),
          40n,
          [sym("or"), [sym("shr"), sym("l6"), 32n], [sym("shl"), sym("l7"), 16n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_unpack",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("m"), sym("i64"), 281474976710655n],
          [sym("w0"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 0n]],
          [sym("w1"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 8n]],
          [sym("w2"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 16n]],
          [sym("w3"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 24n]],
          [sym("w4"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 32n]],
          [sym("w5"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 40n]]
        ],
        [sym("store"), sym("i64"), sym("d"), 0n, [sym("and"), sym("w0"), sym("m")]],
        [
          sym("store"),
          sym("i64"),
          sym("d"),
          8n,
          [sym("and"), [sym("or"), [sym("shr"), sym("w0"), 48n], [sym("shl"), sym("w1"), 16n]], sym("m")]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("d"),
          16n,
          [sym("and"), [sym("or"), [sym("shr"), sym("w1"), 32n], [sym("shl"), sym("w2"), 32n]], sym("m")]
        ],
        [sym("store"), sym("i64"), sym("d"), 24n, [sym("shr"), sym("w2"), 16n]],
        [sym("store"), sym("i64"), sym("d"), 32n, [sym("and"), sym("w3"), sym("m")]],
        [
          sym("store"),
          sym("i64"),
          sym("d"),
          40n,
          [sym("and"), [sym("or"), [sym("shr"), sym("w3"), 48n], [sym("shl"), sym("w4"), 16n]], sym("m")]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("d"),
          48n,
          [sym("and"), [sym("or"), [sym("shr"), sym("w4"), 32n], [sym("shl"), sym("w5"), 32n]], sym("m")]
        ],
        [sym("store"), sym("i64"), sym("d"), 56n, [sym("shr"), sym("w5"), 16n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_zero_mask",
      [[sym("ap"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [
            sym("v"),
            sym("i64"),
            [
              sym("or"),
              [sym("or"), [sym("load"), sym("i64"), sym("a"), 0n], [sym("load"), sym("i64"), sym("a"), 8n]],
              [
                sym("or"),
                [sym("or"), [sym("load"), sym("i64"), sym("a"), 16n], [sym("load"), sym("i64"), sym("a"), 24n]],
                [sym("or"), [sym("load"), sym("i64"), sym("a"), 32n], [sym("load"), sym("i64"), sym("a"), 40n]]
              ]
            ]
          ]
        ],
        [sym("ret"), [sym("-"), [sym("shr"), [sym("or"), sym("v"), [sym("-"), 0n, sym("v")]], 63n], 1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_booth",
      [[sym("kp"), sym("i64")], [sym("win"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("k"), sym("ptr"), [sym("i64->ptr"), sym("kp")]]],
        [
          sym("if"),
          [sym("=="), sym("win"), 0n],
          [sym("ret"), [sym("and"), [sym("shl"), [sym("load"), sym("i64"), sym("k"), 0n], 1n], 63n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("win"), 76n],
          [sym("ret"), [sym("and"), [sym("shr"), [sym("load"), sym("i64"), sym("k"), 40n], 59n], 31n]]
        ],
        [
          sym("let*"),
          [
            [sym("pos"), sym("i64"), [sym("-"), [sym("*"), 5n, sym("win")], 1n]],
            [sym("wi"), sym("i64"), [sym("shr"), sym("pos"), 6n]],
            [sym("sh"), sym("i64"), [sym("and"), sym("pos"), 63n]],
            [
              sym("lo"),
              sym("i64"),
              [sym("shr"), [sym("load"), sym("i64"), sym("k"), [sym("shl"), sym("wi"), 3n]], sym("sh")]
            ],
            [
              sym("hi"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym(">"), sym("sh"), 58n], [sym("<"), sym("wi"), 5n]],
                [
                  sym("shl"),
                  [sym("load"), sym("i64"), sym("k"), [sym("shl"), [sym("+"), sym("wi"), 1n], 3n]],
                  [sym("-"), 64n, sym("sh")]
                ],
                0n
              ]
            ]
          ],
          [sym("ret"), [sym("and"), [sym("or"), sym("lo"), sym("hi")], 63n]]
        ]
      ]
    ]
  ];
}

/** P-384 Jacobian a = -3 point doubling (3M + 5S, complete on O) and Jacobian addition (11M + 5S). */
// local
function xaAirRtW1dP384PtOps(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_p384_dbl",
      [
        [sym("pp"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("hw"), sym("i64")],
        [sym("tp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 336n]],
          [sym("t0"), sym("i64"), [sym("ptr->i64"), sym("st")]],
          [sym("t1"), sym("i64"), [sym("+"), sym("t0"), 48n]],
          [sym("t2"), sym("i64"), [sym("+"), sym("t0"), 96n]],
          [sym("t3"), sym("i64"), [sym("+"), sym("t0"), 144n]],
          [sym("t4"), sym("i64"), [sym("+"), sym("t0"), 192n]],
          [sym("t5"), sym("i64"), [sym("+"), sym("t0"), 240n]],
          [sym("t6"), sym("i64"), [sym("+"), sym("t0"), 288n]],
          [sym("px"), sym("i64"), sym("pp")],
          [sym("py"), sym("i64"), [sym("+"), sym("pp"), 48n]],
          [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 96n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t0"), sym("pz"), 1n, sym("hw"), sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t1"), sym("py"), 1n, sym("hw"), sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("t2"), sym("px"), sym("t1"), sym("hw"), sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("t4"), sym("px"), sym("t0"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t5"), sym("px"), sym("t0"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("t3"), sym("t4"), sym("t5"), sym("hw"), sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("t3"), sym("t3"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t3"), sym("t4"), sym("t3"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("py"), sym("pz"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t4"), sym("t4"), 1n, sym("hw"), sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("t4"), sym("t4"), sym("t1"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("pz"), sym("t4"), sym("t0"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("t2"), sym("t2"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("t4"), sym("t4"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t5"), sym("t4"), sym("t4"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t6"), sym("t3"), 1n, sym("hw"), sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("px"), sym("t6"), sym("t5"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("t4"), sym("t4"), sym("px"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("t4"), sym("t3"), sym("t4"), sym("hw"), sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t6"), sym("t1"), 1n, sym("hw"), sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t6"), sym("t6"), sym("t6"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t6"), sym("t6"), sym("t6"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t6"), sym("t6"), sym("t6"), sym("hw")],
          [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("py"), sym("t4"), sym("t6"), sym("hw")],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 336n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_jadd",
      [
        [sym("pp"), sym("i64")],
        [sym("qp"), sym("i64")],
        [sym("neg"), sym("i64")],
        [sym("hw"), sym("i64")],
        [sym("tp"), sym("i64")],
        [sym("dbl_fb"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 912n]],
          [sym("z1z1"), sym("i64"), [sym("ptr->i64"), sym("st")]],
          [sym("z2z2"), sym("i64"), [sym("+"), sym("z1z1"), 48n]],
          [sym("u1"), sym("i64"), [sym("+"), sym("z1z1"), 96n]],
          [sym("u2"), sym("i64"), [sym("+"), sym("z1z1"), 144n]],
          [sym("s1"), sym("i64"), [sym("+"), sym("z1z1"), 192n]],
          [sym("s2"), sym("i64"), [sym("+"), sym("z1z1"), 240n]],
          [sym("hh"), sym("i64"), [sym("+"), sym("z1z1"), 288n]],
          [sym("ii"), sym("i64"), [sym("+"), sym("z1z1"), 336n]],
          [sym("jj"), sym("i64"), [sym("+"), sym("z1z1"), 384n]],
          [sym("rr"), sym("i64"), [sym("+"), sym("z1z1"), 432n]],
          [sym("vv"), sym("i64"), [sym("+"), sym("z1z1"), 480n]],
          [sym("qy"), sym("i64"), [sym("+"), sym("z1z1"), 528n]],
          [sym("rx"), sym("i64"), [sym("+"), sym("z1z1"), 576n]],
          [sym("ry"), sym("i64"), [sym("+"), sym("z1z1"), 624n]],
          [sym("rz"), sym("i64"), [sym("+"), sym("z1z1"), 672n]],
          [sym("z0"), sym("i64"), [sym("+"), sym("z1z1"), 720n]],
          [sym("dt"), sym("i64"), [sym("+"), sym("z1z1"), 768n]],
          [sym("px"), sym("i64"), sym("pp")],
          [sym("py"), sym("i64"), [sym("+"), sym("pp"), 48n]],
          [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 96n]],
          [sym("qx"), sym("i64"), sym("qp")],
          [sym("qy0"), sym("i64"), [sym("+"), sym("qp"), 48n]],
          [sym("qz"), sym("i64"), [sym("+"), sym("qp"), 96n]],
          [sym("nm"), sym("i64"), [sym("-"), 0n, [sym("and"), sym("neg"), 1n]]],
          [sym("z1z"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("pz")]],
          [sym("z2z"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("qz")]]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("z0")], 0n, 48n],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("u1"), sym("z0"), sym("qy0"), sym("hw")],
        [sym("memcpy"), [sym("i64->ptr"), sym("qy")], [sym("i64->ptr"), sym("qy0")], 48n],
        [sym("call-void"), "rt_w1d_ecc_cmov", sym("qy"), sym("u1"), 6n, sym("nm")],
        [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("z1z1"), sym("pz"), 1n, sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("z2z2"), sym("qz"), 1n, sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("u1"), sym("px"), sym("z2z2"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("u2"), sym("qx"), sym("z1z1"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s1"), sym("qz"), sym("z2z2"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s1"), sym("py"), sym("s1"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s2"), sym("pz"), sym("z1z1"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s2"), sym("qy"), sym("s2"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("hh"), sym("u2"), sym("u1"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rr"), sym("s2"), sym("s1"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_add", sym("rr"), sym("rr"), sym("rr"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_add", sym("ii"), sym("hh"), sym("hh"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("ii"), sym("ii"), 1n, sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("jj"), sym("hh"), sym("ii"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("vv"), sym("u1"), sym("ii"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("rx"), sym("rr"), 1n, sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rx"), sym("rx"), sym("jj"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rx"), sym("rx"), sym("vv"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rx"), sym("rx"), sym("vv"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("ry"), sym("vv"), sym("rx"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("ry"), sym("rr"), sym("ry"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("u1"), sym("s1"), sym("jj"), sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_add", sym("u1"), sym("u1"), sym("u1"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("ry"), sym("ry"), sym("u1"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_add", sym("rz"), sym("pz"), sym("qz"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("rz"), sym("rz"), 1n, sym("hw"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rz"), sym("rz"), sym("z1z1"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rz"), sym("rz"), sym("z2z2"), sym("hw")],
        [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("rz"), sym("rz"), sym("hh"), sym("hw"), sym("tp")],
        [
          sym("if"),
          [sym("!="), sym("dbl_fb"), 0n],
          [
            sym("let*"),
            [
              [sym("hz"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("hh")]],
              [sym("rzm"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("rr")]],
              [
                sym("dm"),
                sym("i64"),
                [
                  sym("and"),
                  [sym("and"), sym("hz"), sym("rzm")],
                  [sym("and"), [sym("xor"), sym("z1z"), -1n], [sym("xor"), sym("z2z"), -1n]]
                ]
              ]
            ],
            [sym("memcpy"), [sym("i64->ptr"), sym("dt")], [sym("i64->ptr"), sym("pp")], 144n],
            [sym("call-void"), "rt_w1d_ecc_p384_dbl", sym("dt"), 1n, sym("hw"), sym("tp")],
            [sym("call-void"), "rt_w1d_ecc_cmov", sym("rx"), sym("dt"), 18n, sym("dm")]
          ]
        ],
        [sym("call-void"), "rt_w1d_ecc_cmov", sym("rx"), sym("qx"), 6n, sym("z1z")],
        [sym("call-void"), "rt_w1d_ecc_cmov", sym("ry"), sym("qy"), 6n, sym("z1z")],
        [sym("call-void"), "rt_w1d_ecc_cmov", sym("rz"), sym("qz"), 6n, sym("z1z")],
        [sym("call-void"), "rt_w1d_ecc_cmov", sym("rx"), sym("pp"), 18n, sym("z2z")],
        [sym("memcpy"), [sym("i64->ptr"), sym("pp")], [sym("i64->ptr"), sym("rx")], 144n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 912n]
      ]
    ]
  ];
}

/** P-384 constant-time signed 5-bit Booth scalar multiplication, VM ops 17..25 dispatcher, fuel surcharge, and stack scrub. */
// local
function xaAirRtW1dP384MulpOps(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_p384_mulp",
      [[sym("dp"), sym("i64")], [sym("kp"), sym("i64")], [sym("bp"), sym("i64")], [sym("hw"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 2656n]],
          [sym("tbl"), sym("i64"), [sym("ptr->i64"), sym("st")]],
          [sym("qpt"), sym("i64"), [sym("+"), sym("tbl"), 2304n]],
          [sym("acc"), sym("i64"), [sym("+"), sym("tbl"), 2448n]],
          [sym("tp"), sym("i64"), [sym("+"), sym("tbl"), 2592n]],
          [sym("m"), sym("i64"), 1n],
          [sym("win"), sym("i64"), 76n]
        ],
        [sym("memcpy"), [sym("i64->ptr"), sym("tbl")], [sym("i64->ptr"), sym("bp")], 96n],
        [
          sym("let"),
          [[sym("z1p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), 96n]]]],
          [sym("store"), sym("i64"), sym("z1p"), 0n, -4294967295n],
          [sym("store"), sym("i64"), sym("z1p"), 8n, 4294967295n],
          [sym("store"), sym("i64"), sym("z1p"), 16n, 1n],
          [sym("store"), sym("i64"), sym("z1p"), 24n, 0n],
          [sym("store"), sym("i64"), sym("z1p"), 32n, 0n],
          [sym("store"), sym("i64"), sym("z1p"), 40n, 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("m"), 16n],
          [
            sym("let"),
            [[sym("dst"), sym("i64"), [sym("+"), sym("tbl"), [sym("*"), sym("m"), 144n]]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("m"), 1n], 0n],
              [
                sym("progn"),
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("dst")],
                  [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("*"), [sym("shr"), sym("m"), 1n], 144n]]],
                  144n
                ],
                [sym("call-void"), "rt_w1d_ecc_p384_dbl", sym("dst"), 1n, sym("hw"), sym("tp")]
              ],
              [
                sym("progn"),
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("dst")],
                  [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("*"), [sym("-"), sym("m"), 1n], 144n]]],
                  144n
                ],
                [sym("call-void"), "rt_w1d_ecc_p384_jadd", sym("dst"), sym("tbl"), 0n, sym("hw"), sym("tp"), 0n]
              ]
            ]
          ],
          [sym("set!"), sym("m"), [sym("+"), sym("m"), 1n]]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("acc")], 0n, 144n],
        [
          sym("while"),
          [sym(">="), sym("win"), 0n],
          [
            sym("let*"),
            [
              [sym("w6"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_booth", sym("kp"), sym("win")]],
              [sym("sign"), sym("i64"), [sym("and"), [sym("shr"), sym("w6"), 5n], 1n]],
              [sym("sm"), sym("i64"), [sym("-"), 0n, sym("sign")]],
              [sym("wabs"), sym("i64"), [sym("xor"), sym("w6"), [sym("and"), sym("sm"), 63n]]],
              [sym("mag"), sym("i64"), [sym("shr"), [sym("+"), sym("wabs"), 1n], 1n]],
              [sym("idx"), sym("i64"), [sym("-"), sym("mag"), 1n]]
            ],
            [
              sym("if"),
              [sym("<"), sym("win"), 76n],
              [sym("call-void"), "rt_w1d_ecc_p384_dbl", sym("acc"), 5n, sym("hw"), sym("tp")]
            ],
            [
              sym("if"),
              [sym("!="), sym("hw"), 0n],
              [sym("call-void"), "rt_p384_lookup_hw", sym("qpt"), sym("tbl"), sym("idx"), 16n],
              [sym("call-void"), "rt_w1d_ecc_lookup", sym("qpt"), sym("tbl"), 18n, 16n, sym("idx")]
            ],
            [
              sym("call-void"),
              "rt_w1d_ecc_p384_jadd",
              sym("acc"),
              sym("qpt"),
              sym("sign"),
              sym("hw"),
              sym("tp"),
              [sym("select"), [sym("=="), sym("win"), 0n], 1n, 0n]
            ]
          ],
          [sym("set!"), sym("win"), [sym("-"), sym("win"), 1n]]
        ],
        [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("acc")], 144n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 2656n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_op",
      [
        [sym("w"), sym("i64")],
        [sym("sb"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("hw"), sym("i64")],
        [sym("tp"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("op"), sym("i64"), [sym("and"), sym("w"), 31n]],
          [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5n], 1n]],
          [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6n], 8191n]],
          [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19n], 65535n]],
          [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n]],
          [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]]],
          [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]],
          [sym("bp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]]]
        ],
        [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("=="), sym("op"), 17n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<="), [sym("+"), sym("d"), 6n], sym("n")],
              [sym("u<="), [sym("+"), sym("a"), 6n], sym("n")],
              [sym("u<="), [sym("+"), sym("b"), 6n], sym("n")]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("dp"), sym("ap"), sym("bp"), sym("hw"), sym("tp")],
              [sym("ret"), 1n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 18n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<="), [sym("+"), sym("d"), 6n], sym("n")],
              [sym("u<="), [sym("+"), sym("a"), 6n], sym("n")],
              [sym("!="), sym("b"), 0n]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("dp"), sym("ap"), sym("b"), sym("hw"), sym("tp")],
              [sym("ret"), 1n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 19n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<="), [sym("+"), sym("d"), 6n], sym("n")],
              [sym("u<="), [sym("+"), sym("a"), 6n], sym("n")],
              [sym("u<="), [sym("+"), sym("b"), 6n], sym("n")]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_ecc_p384_add", sym("dp"), sym("ap"), sym("bp"), sym("hw")],
              [sym("ret"), 1n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 20n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<="), [sym("+"), sym("d"), 6n], sym("n")],
              [sym("u<="), [sym("+"), sym("a"), 6n], sym("n")],
              [sym("u<="), [sym("+"), sym("b"), 6n], sym("n")]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("dp"), sym("ap"), sym("bp"), sym("hw")],
              [sym("ret"), 1n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 21n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<="), [sym("+"), sym("d"), 6n], sym("n")],
              [sym("u<="), [sym("+"), sym("a"), 8n], sym("n")]
            ],
            [sym("progn"), [sym("call-void"), "rt_w1d_ecc_p384_pack", sym("dp"), sym("ap")], [sym("ret"), 1n]],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 22n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<="), [sym("+"), sym("d"), 8n], sym("n")],
              [sym("u<="), [sym("+"), sym("a"), 6n], sym("n")]
            ],
            [sym("progn"), [sym("call-void"), "rt_w1d_ecc_p384_unpack", sym("dp"), sym("ap")], [sym("ret"), 1n]],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 23n],
          [
            sym("let*"),
            [
              [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
              [
                sym("cn"),
                sym("i64"),
                [sym("*"), 6n, [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0n], 1n, 0n]]]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<="), [sym("+"), sym("d"), sym("cn")], sym("n")],
                [sym("u<="), [sym("+"), sym("a"), sym("cn")], sym("n")],
                [sym("u<"), sym("b"), sym("n")]
              ],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1d_ecc_cmov",
                  sym("dp"),
                  sym("ap"),
                  sym("cn"),
                  [sym("-"), 0n, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n], 1n]]
                ],
                [sym("ret"), 1n]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 24n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<="), [sym("+"), sym("d"), 18n], sym("n")],
              [sym("u<="), [sym("+"), sym("a"), 6n], sym("n")],
              [sym("u<="), [sym("+"), sym("b"), 12n], sym("n")]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_ecc_p384_mulp", sym("dp"), sym("ap"), sym("bp"), sym("hw")],
              [sym("ret"), 1n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 25n],
          [
            sym("if"),
            [sym("and"), [sym("u<"), sym("d"), sym("n")], [sym("u<="), [sym("+"), sym("a"), 6n], sym("n")]],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("dp")],
                0n,
                [sym("and"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("ap")], 1n]
              ],
              [sym("ret"), 1n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p384_fuel",
      [[sym("w"), sym("i64")], [sym("op"), sym("i64")], [sym("c"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("op"), 17n], [sym("ret"), 8n]],
      [
        sym("if"),
        [sym("=="), sym("op"), 18n],
        [sym("ret"), [sym("*"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n], 10n]]
      ],
      [
        sym("if"),
        [sym("and"), [sym("u>="), sym("op"), 19n], [sym("u<="), sym("op"), 22n]],
        [sym("ret"), 2n]
      ],
      [sym("if"), [sym("=="), sym("op"), 23n], [sym("ret"), [sym("*"), sym("c"), 6n]]],
      [sym("if"), [sym("=="), sym("op"), 24n], [sym("ret"), 81920n]],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_scrub_stack",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noinline")],
      [
        sym("let"),
        [[sym("buf"), sym("ptr"), [sym("alloca"), 7168n]]],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 7168n]
      ]
    ]
  ];
}

/** Field VM non-arithmetic op dispatcher (ops 4..25, including op 16 comb/vmul and P-384 ops 17..25). */
// local
function xaAirRtW1dEccDispatch(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_op",
      [
        [sym("w"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("tp"), sym("i64")],
        [sym("sb"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("op"), sym("i64"), [sym("and"), sym("w"), 31n]],
          [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5n], 1n]],
          [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
          [sym("c"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0n], 1n, 0n]]],
          [sym("cn"), sym("i64"), [sym("shl"), sym("c"), 2n]],
          [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 4n],
          [
            sym("call-void"),
            "rt_w1d_ecc_cswap",
            sym("ap"),
            sym("bp"),
            sym("cn"),
            [sym("-"), 0n, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0n], 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 5n],
          [
            sym("call-void"),
            "rt_w1d_ecc_cmov",
            sym("dp"),
            sym("ap"),
            sym("cn"),
            [sym("-"), 0n, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n], 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 10n],
          [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), sym("cn"), -1n]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 6n],
          [sym("call-void"), "rt_w1d_ecc_pack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 7n],
          [sym("call-void"), "rt_w1d_ecc_unpack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 8n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("dp")],
            [sym("i64->ptr"), sym("ap")],
            [sym("shl"), sym("c"), 5n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 9n],
          [
            sym("let"),
            [[sym("k"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("hw"), 0n],
                [sym("or"), [sym("=="), sym("c"), 2n], [sym("=="), sym("c"), 3n]]
              ],
              [sym("call-void"), "rt_ecc_lookup_hw", sym("dp"), sym("ap"), sym("c"), sym("e"), sym("k")],
              [sym("call-void"), "rt_w1d_ecc_lookup", sym("dp"), sym("ap"), sym("cn"), sym("e"), sym("k")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 11n],
          [
            sym("let"),
            [
              [
                sym("m"),
                sym("i64"),
                [sym("-"), 0n, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n], 1n]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("hw"), 0n],
              [
                sym("if"),
                [sym("=="), sym("f"), 0n],
                [sym("call-void"), "rt_fe25519_sub_hw", sym("tp"), [sym("+"), sym("tp"), 64n], sym("ap")],
                [sym("call-void"), "rt_p256_sub_hw", sym("tp"), [sym("+"), sym("tp"), 64n], sym("ap")]
              ],
              [sym("call-void"), "rt_w1d_ecc_sub", sym("tp"), [sym("+"), sym("tp"), 64n], sym("ap"), sym("f")]
            ],
            [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), 4n, -1n],
            [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("tp"), 4n, sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_slow",
      [[sym("w"), sym("i64")], [sym("cx"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("cx")]],
          [sym("sb"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 0n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 8n]],
          [sym("cb"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 16n]],
          [sym("cl"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 24n]],
          [sym("hw"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 128n]],
          [sym("op"), sym("i64"), [sym("and"), sym("w"), 31n]],
          [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5n], 1n]],
          [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6n], 8191n]],
          [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19n], 65535n]],
          [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 12n],
          [
            sym("let"),
            [[sym("dn"), sym("i64"), [sym("select"), [sym("=="), sym("f"), 0n], 16n, 12n]]],
            [
              sym("if"),
              [sym("and"), [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")], [sym("!="), sym("b"), 0n]],
              [
                sym("let"),
                [
                  [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]]],
                  [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("f"), 0n],
                  [
                    sym("if"),
                    [sym("!="), sym("hw"), 0n],
                    [sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("dp"), sym("b"), sym("e")],
                    [sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("dp"), sym("b"), sym("e")]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("hw"), 0n],
                    [sym("call-void"), "rt_p256_dbl_hw", sym("dp"), sym("b")],
                    [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("dp"), sym("b")]
                  ]
                ],
                [sym("ret"), 1n]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 13n],
          [
            sym("let*"),
            [
              [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56n]],
              [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
              [sym("dn"), sym("i64"), [sym("select"), [sym("=="), sym("f"), 0n], 16n, 12n]],
              [
                sym("an"),
                sym("i64"),
                [
                  sym("select"),
                  [sym("=="), sym("f"), 0n],
                  [sym("select"), [sym("!="), [sym("and"), sym("e"), 2n], 0n], 16n, 12n],
                  8n
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")],
                [sym("u<="), [sym("+"), sym("a"), sym("an")], sym("n")],
                [sym("or"), [sym("u>="), sym("b"), 8190n], [sym("u<"), sym("b"), sym("n")]],
                [sym("or"), [sym("=="), sym("f"), 0n], [sym("u<"), sym("c0"), sym("n")]]
              ],
              [
                sym("let"),
                [
                  [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]]],
                  [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]],
                  [
                    sym("neg"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("b"), 8191n],
                      0n,
                      [
                        sym("if"),
                        [sym("=="), sym("b"), 8190n],
                        1n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]]], 0n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("f"), 0n],
                  [
                    sym("if"),
                    [sym("!="), sym("hw"), 0n],
                    [sym("call-void"), "rt_fe25519_ed_add_hw", sym("dp"), sym("ap"), sym("neg"), sym("e")],
                    [sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("dp"), sym("ap"), sym("neg"), sym("e")]
                  ],
                  [
                    sym("let"),
                    [[sym("rp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("c0"), 3n]]]],
                    [
                      sym("if"),
                      [sym("!="), sym("hw"), 0n],
                      [sym("call-void"), "rt_p256_madd_hw", sym("dp"), sym("ap"), sym("neg"), sym("rp")],
                      [sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("dp"), sym("ap"), sym("neg"), sym("rp")]
                    ]
                  ]
                ],
                [sym("ret"), 1n]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("op"), 9n], [sym("!="), sym("hw"), 0n]],
          [
            sym("let*"),
            [
              [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
              [sym("c1"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0n], 1n, 0n]]],
              [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("=="), sym("c1"), 2n], [sym("=="), sym("c1"), 3n]],
                [sym("u<="), [sym("+"), sym("d"), [sym("shl"), sym("c1"), 2n]], sym("n")],
                [sym("u<"), sym("b"), sym("n")],
                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), [sym("*"), sym("c1"), sym("e")]], 5n], sym("cl")]
              ],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_ecc_lookup_hw",
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                  sym("c1"),
                  sym("e"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]]], 0n]
                ],
                [sym("ret"), 1n]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 14n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<="), [sym("+"), sym("d"), 5n], sym("n")],
              [sym("u<="), [sym("+"), sym("a"), 5n], sym("n")]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("=="), sym("f"), 1n],
                [
                  sym("call-void"),
                  "rt_w1d_ecc_inv_n",
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]
                ],
                [
                  sym("call-void"),
                  "rt_w1d_ecc_inv_n_pub",
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]
                ]
              ],
              [sym("ret"), 1n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 15n],
          [
            sym("if"),
            [sym("=="), sym("f"), 1n],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<="), 256n, sym("n")],
                [sym("u<="), [sym("+"), sym("d"), 5n], sym("n")],
                [sym("u<="), [sym("+"), sym("b"), 5n], sym("n")],
                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 128n], 5n], sym("cl")]
              ],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1d_ecc_p256_straus",
                  sym("sb"),
                  [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]],
                  sym("hw")
                ],
                [sym("ret"), 1n]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<="), 310n, sym("n")],
                [sym("u<="), [sym("+"), sym("d"), 256n], sym("n")],
                [sym("u<="), [sym("+"), sym("b"), 256n], sym("n")],
                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 96n], 5n], sym("cl")]
              ],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1d_ecc_ed_straus",
                  sym("sb"),
                  [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]],
                  sym("hw")
                ],
                [sym("ret"), 1n]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 16n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("f"), 1n],
              [sym("u<="), 220n, sym("n")],
              [sym("u<="), [sym("+"), sym("d"), 5n], sym("n")]
            ],
            [
              sym("if"),
              [sym("!="), [sym("shr"), sym("w"), 56n], 0n],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1d_ecc_p256_vmul",
                  sym("sb"),
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  sym("hw")
                ],
                [sym("ret"), 1n]
              ],
              [
                sym("if"),
                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 1024n], 5n], sym("cl")],
                [
                  sym("progn"),
                  [
                    sym("call-void"),
                    "rt_w1d_ecc_p256_comb",
                    sym("sb"),
                    [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                    sym("hw")
                  ],
                  [sym("ret"), 1n]
                ],
                [sym("ret"), 0n]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("u>="), sym("op"), 17n], [sym("u<="), sym("op"), 25n]],
          [
            sym("ret"),
            [
              sym("call"),
              "rt_w1d_ecc_p384_op",
              sym("w"),
              sym("sb"),
              sym("n"),
              sym("hw"),
              [sym("+"), sym("cx"), 32n]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("code"),
              sym("i64"),
              [sym("select"), [sym("or"), [sym("=="), sym("op"), 8n], [sym("=="), sym("op"), 9n]], 1n, 0n]
            ],
            [sym("ok"), sym("i64"), [sym("call"), "rt_w1d_ecc_ok", sym("w"), sym("n"), sym("cl")]]
          ],
          [
            sym("if"),
            [sym("!="), sym("ok"), 0n],
            [
              sym("call-void"),
              "rt_w1d_ecc_op",
              sym("w"),
              [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
              [
                sym("select"),
                [sym("=="), sym("code"), 1n],
                [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]
              ],
              [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]],
              [sym("+"), sym("cx"), 32n],
              sym("sb"),
              sym("hw")
            ]
          ],
          [sym("ret"), sym("ok")]
        ]
      ]
    ]
  ];
}

/** Field VM main interpreter loop, output lane sanitizer, and argument validator. */
// local
function xaAirRtW1dEccVmRun(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_run",
      [
        [sym("sb"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("cb"), sym("i64")],
        [sym("cl"), sym("i64")],
        [sym("lo"), sym("i64")],
        [sym("hi"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cx"), sym("ptr"), [sym("alloca"), 136n]],
          [sym("tp"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("cx")], 32n]],
          [sym("n4"), sym("i64"), [sym("-"), sym("n"), 4n]],
          [sym("pc"), sym("i64"), sym("lo")],
          [sym("ok"), sym("i64"), 1n],
          [sym("hw"), sym("i64"), [sym("and"), [sym("call"), "rt_w1d_ecc_hw_flags"], 2n]]
        ],
        [sym("memset"), [sym("i64->ptr"), [sym("+"), sym("tp"), 64n]], 0n, 32n],
        [sym("store"), sym("i64"), sym("cx"), 0n, sym("sb")],
        [sym("store"), sym("i64"), sym("cx"), 8n, sym("n")],
        [sym("store"), sym("i64"), sym("cx"), 16n, sym("cb")],
        [sym("store"), sym("i64"), sym("cx"), 24n, sym("cl")],
        [sym("store"), sym("i64"), sym("cx"), 128n, sym("hw")],
        [
          sym("while"),
          [sym("and"), [sym("<"), sym("pc"), sym("hi")], [sym("!="), sym("ok"), 0n]],
          [
            sym("let*"),
            [
              [
                sym("w"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cb")], [sym("shl"), sym("pc"), 3n]]
              ],
              [sym("op"), sym("i64"), [sym("and"), sym("w"), 63n]],
              [sym("k"), sym("i64"), [sym("and"), sym("w"), 31n]],
              [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6n], 8191n]],
              [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19n], 65535n]],
              [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n]]
            ],
            [
              sym("if"),
              [sym("u<"), sym("k"), 4n],
              [
                sym("if"),
                [sym(">="), sym("n4"), 0n],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("u<="), sym("d"), sym("n4")],
                    [
                      sym("and"),
                      [sym("u<="), sym("a"), sym("n4")],
                      [sym("if"), [sym("=="), sym("k"), 1n], [sym("!="), sym("b"), 0n], [sym("u<="), sym("b"), sym("n4")]]
                    ]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]]],
                      [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]],
                      [sym("bp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]]],
                      [sym("f"), sym("i64"), [sym("shr"), sym("op"), 5n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("k"), 0n],
                      [
                        sym("if"),
                        [sym("!="), sym("hw"), 0n],
                        [
                          sym("if"),
                          [sym("=="), sym("f"), 0n],
                          [sym("call-void"), "rt_fe25519_mul_hw", sym("dp"), sym("ap"), sym("bp")],
                          [sym("call-void"), "rt_p256_mont_mul_hw", sym("dp"), sym("ap"), sym("bp")]
                        ],
                        [sym("call-void"), "rt_w1d_ecc_mul", sym("dp"), sym("ap"), sym("bp"), sym("f"), sym("tp")]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("k"), 1n],
                        [
                          sym("if"),
                          [sym("!="), sym("hw"), 0n],
                          [
                            sym("if"),
                            [sym("=="), sym("f"), 0n],
                            [sym("call-void"), "rt_fe25519_sq_hw", sym("dp"), sym("ap"), sym("b")],
                            [sym("call-void"), "rt_p256_mont_sq_hw", sym("dp"), sym("ap"), sym("b")]
                          ],
                          [sym("call-void"), "rt_w1d_ecc_sqr", sym("dp"), sym("ap"), sym("b"), sym("f"), sym("tp")]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("hw"), 0n],
                          [
                            sym("if"),
                            [sym("=="), sym("k"), 2n],
                            [
                              sym("if"),
                              [sym("=="), sym("f"), 0n],
                              [sym("call-void"), "rt_fe25519_add_hw", sym("dp"), sym("ap"), sym("bp")],
                              [sym("call-void"), "rt_p256_add_hw", sym("dp"), sym("ap"), sym("bp")]
                            ],
                            [
                              sym("if"),
                              [sym("=="), sym("f"), 0n],
                              [sym("call-void"), "rt_fe25519_sub_hw", sym("dp"), sym("ap"), sym("bp")],
                              [sym("call-void"), "rt_p256_sub_hw", sym("dp"), sym("ap"), sym("bp")]
                            ]
                          ],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym("=="), sym("k"), 2n],
                              [sym("call-void"), "rt_w1d_ecc_add", sym("tp"), sym("ap"), sym("bp"), sym("f")],
                              [sym("call-void"), "rt_w1d_ecc_sub", sym("tp"), sym("ap"), sym("bp"), sym("f")]
                            ],
                            [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("tp")], 32n]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("ok"), 0n]
                ],
                [sym("set!"), sym("ok"), 0n]
              ],
              [sym("set!"), sym("ok"), [sym("call"), "rt_w1d_ecc_slow", sym("w"), [sym("ptr->i64"), sym("cx")]]]
            ],
            [sym("set!"), sym("pc"), [sym("+"), sym("pc"), 1n]]
          ]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("tp")], 0n, 64n],
        [sym("ret"), sym("ok")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_san",
      [[sym("sb"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("sb")]], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let"),
            [[sym("o"), sym("i64"), [sym("shl"), sym("i"), 3n]]],
            [
              sym("store"),
              sym("i64"),
              sym("p"),
              sym("o"),
              [sym("and"), [sym("load"), sym("i64"), sym("p"), sym("o")], 4503599627370495n]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_chk",
      [
        [sym("st"), sym("val")],
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("st")]],
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("code")]],
          [sym("wl"), sym("i64"), [sym("val->i64"), sym("lo")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hi")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5n], 248n], 136n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("ws")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wc"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("or"), [sym("and"), sym("wl"), 7n], [sym("and"), sym("wh"), 7n]], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0n]]
        ],
        [
          sym("let*"),
          [
            [sym("u_lo"), sym("i64"), [sym("sar"), sym("wl"), 3n]],
            [sym("u_hi"), sym("i64"), [sym("sar"), sym("wh"), 3n]],
            [sym("r_hi"), sym("i64"), [sym("and"), sym("u_hi"), 4095n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("u_lo"), 0n],
              [sym("<"), sym("u_hi"), 0n],
              [sym(">="), sym("u_hi"), 8192n],
              [sym(">"), sym("u_lo"), sym("r_hi")],
              [
                sym("u>"),
                sym("r_hi"),
                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2n]], 8n], 3n]
              ]
            ],
            [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_ecc_bad"]], [sym("ret"), 0n]]
          ]
        ],
        [sym("ret"), 1n]
      ]
    ]
  ];
}

/** Field VM execution driver, sandbox fuel precharge, and `i64-vec-ecc` copying/FBIP entrypoints. */
// local
function xaAirRtW1dEccVmEntry(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_exec",
      [
        [sym("ws"), sym("i64")],
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")]
      ],
      sym("->"),
      null,
      [
        sym("let*"),
        [
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("code")]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3n]],
          [sym("u_lo"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("lo")], 3n]],
          [sym("u_hi"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hi")], 3n]],
          [sym("r_hi"), sym("i64"), [sym("and"), sym("u_hi"), 4095n]]
        ],
        [
          sym("if"),
          [sym("<"), sym("u_lo"), sym("r_hi")],
          [
            sym("let"),
            [
              [
                sym("ok"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1d_ecc_run",
                  [sym("+"), sym("ws"), 11n],
                  sym("n"),
                  [sym("+"), sym("wc"), 14n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2n]], 8n],
                  sym("u_lo"),
                  sym("r_hi")
                ]
              ]
            ],
            [sym("call-void"), "rt_w1d_ecc_scrub_stack"],
            [
              sym("if"),
              [sym("=="), sym("ok"), 0n],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_ecc_bad"]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("u_hi"), 4096n], 0n],
          [sym("call-void"), "rt_w1d_ecc_san", [sym("+"), sym("ws"), 11n], sym("n")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_fuel",
      [
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")],
        [sym("n"), sym("i64")]
      ],
      sym("->"),
      null,
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("code")], 14n]]],
          [sym("pc"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("lo")], 3n]],
          [sym("flags"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hi")], 3n]],
          [sym("end"), sym("i64"), [sym("and"), sym("flags"), 4095n]],
          [
            sym("cost"),
            sym("i64"),
            [
              sym("+"),
              1n,
              [
                sym("select"),
                [sym("=="), [sym("and"), sym("flags"), 4096n], 0n],
                sym("n"),
                [sym("shl"), sym("n"), 1n]
              ]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("pc"), sym("end")],
          [
            sym("let*"),
            [
              [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("pc"), 3n]]],
              [sym("op"), sym("i64"), [sym("and"), sym("w"), 31n]],
              [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
              [sym("c"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0n], 1n, 0n]]]
            ],
            [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 4n]],
            [
              sym("if"),
              [sym("=="), sym("op"), 1n],
              [
                sym("set!"),
                sym("cost"),
                [sym("+"), sym("cost"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n], 2n]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("op"), 12n],
              [
                sym("set!"),
                sym("cost"),
                [sym("+"), sym("cost"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n], 6n]]
              ]
            ],
            [sym("if"), [sym("=="), sym("op"), 13n], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 64n]]],
            [sym("if"), [sym("=="), sym("op"), 14n], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 128n]]],
            [
              sym("if"),
              [sym("=="), sym("op"), 15n],
              [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 24576n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("op"), 16n],
              [
                sym("set!"),
                sym("cost"),
                [
                  sym("+"),
                  sym("cost"),
                  [sym("select"), [sym("=="), [sym("shr"), sym("w"), 56n], 0n], 16384n, 24576n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("op"), 17n], [sym("u<="), sym("op"), 25n]],
              [
                sym("set!"),
                sym("cost"),
                [sym("+"), sym("cost"), [sym("call"), "rt_w1d_ecc_p384_fuel", sym("w"), sym("op"), sym("c")]]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("op"), 4n],
                [
                  sym("or"),
                  [sym("=="), sym("op"), 5n],
                  [
                    sym("or"),
                    [sym("=="), sym("op"), 8n],
                    [sym("or"), [sym("=="), sym("op"), 9n], [sym("=="), sym("op"), 10n]]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("cost"),
                [
                  sym("+"),
                  sym("cost"),
                  [
                    sym("shl"),
                    [
                      sym("*"),
                      sym("c"),
                      [sym("select"), [sym("=="), sym("op"), 9n], [sym("+"), 1n, [sym("shr"), sym("w"), 56n]], 1n]
                    ],
                    2n
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("pc"), [sym("+"), sym("pc"), 1n]]
        ],
        [sym("call-void"), "rt_w1d_sb_charge", sym("cost")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_ecc",
      [
        [sym("st"), sym("val")],
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("call-void"),
          "rt_w1d_ecc_fuel",
          sym("code"),
          sym("lo"),
          sym("hi"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("st")]], 3n]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("cnt"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("st")]], 3n]
          ],
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("cnt"), 3n]]],
          [sym("pc"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), sym("pc")],
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 5n]],
          sym("totb")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("pc")],
          0n,
          [
            sym("and"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 5n]], 0n],
            -5n
          ]
        ],
        [sym("call-void"), "rt_w1d_ecc_exec", [sym("+"), sym("pc"), 5n], sym("code"), sym("lo"), sym("hi")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("pc"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_i64_vec_ecc",
      [
        [sym("st"), sym("val")],
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("sar"), [sym("val->i64"), sym("hi")], 3n], 4096n], 0n],
          [sym("=="), [sym("call"), "rt_w1d_i64v_inplace", sym("st")], 0n]
        ],
        [sym("tailcall"), "rt_b_i64_vec_ecc", sym("st"), sym("code"), sym("lo"), sym("hi")]
      ],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("call-void"),
        "rt_w1d_ecc_exec",
        [sym("val->i64"), sym("st")],
        sym("code"),
        sym("lo"),
        sym("hi")
      ],
      [sym("ret"), sym("st")]
    ]
  ];
}

/** Complete modexp, P-384, and ECC VM dispatch/entry routine list merged into `xa-air-rt-w1d-routines`. */
export function xaAirRtW1dModexpRoutines(): unknown {
  return xaAppendFast(
    xaAirRtW1dModexpMulRoutines(),
    xaAppendFast(
      xaAirRtW1dModexpArithRoutines(),
      xaAppendFast(
        xaAirRtW1dModexpIoRoutines(),
        xaAppendFast(
          xaAirRtW1dModexpPrepRoutines(),
          xaAppendFast(
            xaAirRtW1dModexpEntryRoutines(),
            xaAppendFast(
              xaAirRtW1dP384SwLo(),
              xaAppendFast(
                xaAirRtW1dP384SwHi(),
                xaAppendFast(
                  xaAirRtW1dP384Codec(),
                  xaAppendFast(
                    xaAirRtW1dP384PtOps(),
                    xaAppendFast(
                      xaAirRtW1dP384MulpOps(),
                      xaAppendFast(xaAirRtW1dEccDispatch(), xaAppendFast(xaAirRtW1dEccVmRun(), xaAirRtW1dEccVmEntry()))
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

