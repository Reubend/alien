// [Alien pure view (ts) | 17 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}

/**
 * Lazy thread-safe no-TC hardware capability probes for AEAD (`rt_w1d_aead_hw_flags`) and SHA-256/SHA-1
 * (`rt_w1d_sha256_hw_flag`), supporting static ELFs (zero libc), Linux/Android `--lib` (getauxval + getenv),
 * and Apple arm64 (mandatory ARMv8.0-Crypto baseline + getenv).
 */
// local
function xaAirRtW1dZcHwProbes(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_aead_hw_flags",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_aead_hw_flags"]]]],
          [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]]
        ],
        [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
        [
          sym("let"),
          [[sym("v"), sym("i64"), 1n]],
          [
            sym("impl"),
            [sym("wasm32"), [sym("set!"), sym("v"), 1n]],
            [sym("windows"), [sym("set!"), sym("v"), 1n]],
            [sym("x86-64-none"), [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0n]]],
            [sym("freestanding"), [sym("set!"), sym("v"), 1n]],
            [sym("static"), [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0n]]],
            [
              sym("apple"),
              [
                sym("let"),
                [
                  [
                    sym("p_no"),
                    sym("i64"),
                    [
                      sym("call-ext-raw"),
                      "getenv",
                      0n,
                      [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_aead_no_hw"]], 14n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("p_no"), 0n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 0n]],
                      49n
                    ],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 1n]],
                      0n
                    ]
                  ],
                  [sym("set!"), sym("v"), 1n],
                  [sym("set!"), sym("v"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 67n, 1n]]
                ]
              ]
            ],
            [
              sym("aarch64"),
              [
                sym("let"),
                [
                  [
                    sym("envp"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("envp"), 0n],
                  [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0n]],
                  [
                    sym("let"),
                    [
                      [
                        sym("p_no"),
                        sym("i64"),
                        [
                          sym("call-ext-raw"),
                          "getenv",
                          0n,
                          [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_aead_no_hw"]], 14n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("p_no"), 0n],
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 0n]],
                          49n
                        ],
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 1n]],
                          0n
                        ]
                      ],
                      [sym("set!"), sym("v"), 1n],
                      [
                        sym("let"),
                        [[sym("hw"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0n, 16n]]],
                        [
                          sym("set!"),
                          sym("v"),
                          [sym("call"), "rt_aead_hw_probe", [sym("or"), [sym("shl"), sym("hw"), 1n], 1n]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("x86-64"),
              [
                sym("let"),
                [
                  [
                    sym("envp"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("envp"), 0n],
                  [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0n]],
                  [
                    sym("let*"),
                    [
                      [
                        sym("p_no"),
                        sym("i64"),
                        [
                          sym("call-ext-raw"),
                          "getenv",
                          0n,
                          [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_aead_no_hw"]], 14n]
                        ]
                      ],
                      [
                        sym("c0"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("!="), sym("p_no"), 0n],
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 0n]],
                          0n
                        ]
                      ],
                      [
                        sym("c1"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("and"), [sym(">="), sym("c0"), 49n], [sym("<="), sym("c0"), 52n]],
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 1n]],
                          1n
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("=="), sym("c0"), 49n], [sym("=="), sym("c1"), 0n]],
                      [sym("set!"), sym("v"), 1n],
                      [
                        sym("let"),
                        [[sym("hw"), sym("i64"), [sym("call"), "rt_aead_hw_probe", 0n]]],
                        [
                          sym("if"),
                          [sym("and"), [sym("=="), sym("c0"), 50n], [sym("=="), sym("c1"), 0n]],
                          [sym("set!"), sym("v"), [sym("and"), sym("hw"), -217n]],
                          [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("c0"), 51n], [sym("=="), sym("c1"), 0n]],
                            [sym("set!"), sym("v"), [sym("and"), sym("hw"), -193n]],
                            [
                              sym("if"),
                              [sym("and"), [sym("=="), sym("c0"), 52n], [sym("=="), sym("c1"), 0n]],
                              [sym("set!"), sym("v"), [sym("and"), sym("hw"), -129n]],
                              [sym("set!"), sym("v"), sym("hw")]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("portable"), [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0n]]]
          ],
          [sym("store-rel"), sym("i64"), sym("p"), 0n, sym("v")],
          [sym("ret"), sym("v")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sha256_hw_flag",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("static"),
          [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n]]
        ],
        [sym("wasm32"), [sym("ret"), 0n]],
        [sym("windows"), [sym("ret"), 0n]],
        [sym("freestanding"), [sym("ret"), 0n]],
        [
          sym("apple"),
          [
            sym("let"),
            [
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_hw_probed"]]]],
              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("load-acq"), sym("i64"), sym("pp"), 0n], 0n],
              [sym("ret"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]
            ],
            [
              sym("let*"),
              [
                [
                  sym("p_ns"),
                  sym("i64"),
                  [
                    sym("call-ext-raw"),
                    "getenv",
                    0n,
                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sha_ni"]], 14n]
                  ]
                ],
                [
                  sym("p_s2"),
                  sym("i64"),
                  [
                    sym("call-ext-raw"),
                    "getenv",
                    0n,
                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_a64_sha2"]], 14n]
                  ]
                ],
                [
                  sym("off1"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("p_ns"), 0n],
                      [
                        sym("=="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ns")], 0n]],
                        49n
                      ],
                      [
                        sym("=="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ns")], 1n]],
                        0n
                      ]
                    ],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("off2"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("p_s2"), 0n],
                      [
                        sym("=="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_s2")], 0n]],
                        48n
                      ],
                      [
                        sym("=="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_s2")], 1n]],
                        0n
                      ]
                    ],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("v"),
                  sym("i64"),
                  [sym("if"), [sym("or"), [sym("!="), sym("off1"), 0n], [sym("!="), sym("off2"), 0n]], 0n, 1n]
                ]
              ],
              [sym("store-rel"), sym("i64"), sym("sp"), 0n, sym("v")],
              [sym("store-rel"), sym("i64"), sym("pp"), 0n, 1n],
              [sym("ret"), sym("v")]
            ]
          ]
        ],
        [
          sym("aarch64"),
          [
            sym("let"),
            [
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_hw_probed"]]]],
              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("load-acq"), sym("i64"), sym("pp"), 0n], 0n],
              [sym("ret"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("envp"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("envp"), 0n],
                [
                  sym("let"),
                  [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]],
                  [sym("store-rel"), sym("i64"), sym("pp"), 0n, 1n],
                  [sym("ret"), sym("cur")]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("p_ns"),
                    sym("i64"),
                    [
                      sym("call-ext-raw"),
                      "getenv",
                      0n,
                      [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sha_ni"]], 14n]
                    ]
                  ],
                  [
                    sym("p_s2"),
                    sym("i64"),
                    [
                      sym("call-ext-raw"),
                      "getenv",
                      0n,
                      [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_a64_sha2"]], 14n]
                    ]
                  ],
                  [
                    sym("off1"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("p_ns"), 0n],
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ns")], 0n]],
                          49n
                        ],
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ns")], 1n]],
                          0n
                        ]
                      ],
                      1n,
                      0n
                    ]
                  ],
                  [
                    sym("off2"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("p_s2"), 0n],
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_s2")], 0n]],
                          48n
                        ],
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_s2")], 1n]],
                          0n
                        ]
                      ],
                      1n,
                      0n
                    ]
                  ],
                  [sym("v"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("off1"), 0n], [sym("=="), sym("off2"), 0n]],
                  [
                    sym("let"),
                    [[sym("hw"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0n, 16n]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("hw"), 64n], 0n],
                      [sym("set!"), sym("v"), [sym("if"), [sym("!="), [sym("and"), sym("hw"), 32n], 0n], 1n, 2n]]
                    ]
                  ]
                ],
                [sym("store-rel"), sym("i64"), sym("sp"), 0n, sym("v")],
                [sym("store-rel"), sym("i64"), sym("pp"), 0n, 1n],
                [sym("ret"), sym("v")]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("ret"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Apple arm64 AEAD HW leaf stubs: mandatory ARMv8.0-Crypto AES/PMULL/NEON leaves use `a64-aead-hw` replacement,
 * while optional ARMv8.2 SHA-512/SHA3 and x64-only leaves remain portable stubs for full minos compatibility.
 */
export function xaAirRtW1dAeadAppleStubs(): unknown {
  return xaAppendFast(
    xaAppendFast(xaAirRtW1dSimdX64Stubs(), xaAirRtW1dAesBlkStubs(true)),
    [
      [
        sym("routine"),
        "rt_sha512_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_sha512_blocks_hw",
        [[sym("st"), sym("i64")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")], [sym("kp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 67n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_ecb_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_gcm_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes256_gcm_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_chacha20_avx2",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_pqc_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_keccak4x_hw",
        [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_keccak1x_hw",
        [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_ntt_avx2",
        [
          [sym("vp"), sym("i64")],
          [sym("mode"), sym("i64")],
          [sym("zt"), sym("i64")],
          [sym("aux"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_pqmul_avx2",
        [
          [sym("dp"), sym("i64")],
          [sym("ap"), sym("i64")],
          [sym("bp"), sym("i64")],
          [sym("ctl"), sym("i64")],
          [sym("asb"), sym("i64")],
          [sym("zt"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_ecc_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_fe25519_mul_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_sq_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_mont_mul_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_mont_sq_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_add_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_sub_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_add_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_sub_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_dbl_hw",
        [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_madd_hw",
        [
          [sym("pp"), sym("i64")],
          [sym("qp"), sym("i64")],
          [sym("neg"), sym("i64")],
          [sym("rp"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_ed_dbl_hw",
        [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")], [sym("wt"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_ed_add_hw",
        [
          [sym("pp"), sym("i64")],
          [sym("qp"), sym("i64")],
          [sym("neg"), sym("i64")],
          [sym("fl"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_ecc_lookup_hw",
        [
          [sym("dp"), sym("i64")],
          [sym("tp"), sym("i64")],
          [sym("c"), sym("i64")],
          [sym("e"), sym("i64")],
          [sym("k"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("ret"), 0n]
      ]
    ]
  );
}

/** Validation, overlap, and DSE-immune zeroing helpers for borrowed-buffer zero-copy crypto kernels. */
// local
function xaAirRtW1dZcHelpers(): unknown {
  return [
    [
      sym("routine"),
      "rt_zc_span_bad",
      [
        [sym("p"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("max_n"), sym("i64")],
        [sym("req_nonnull"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("n"), 0n], [sym(">"), sym("n"), sym("max_n")]],
        [sym("ret"), 1n]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), sym("p"), 0n],
          [sym("or"), [sym("!="), sym("req_nonnull"), 0n], [sym(">"), sym("n"), 0n]]
        ],
        [sym("ret"), 1n]
      ],
      [
        sym("if"),
        [sym("and"), [sym(">"), sym("n"), 0n], [sym("u<"), [sym("+"), sym("p"), sym("n")], sym("p")]],
        [sym("ret"), 1n]
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_zc_overlaps",
      [
        [sym("a"), sym("i64")],
        [sym("alen"), sym("i64")],
        [sym("b"), sym("i64")],
        [sym("blen"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [
          sym("and"),
          [sym(">"), sym("alen"), 0n],
          [sym(">"), sym("blen"), 0n],
          [sym("u<"), sym("a"), [sym("+"), sym("b"), sym("blen")]],
          [sym("u<"), sym("b"), [sym("+"), sym("a"), sym("alen")]]
        ],
        [sym("ret"), 1n]
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_zc_zero_bytes",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline")],
      [sym("if"), [sym("or"), [sym("<="), sym("n"), 0n], [sym("=="), sym("p"), 0n]], [sym("ret")]],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [
            sym("and"),
            [sym("<"), sym("i"), sym("n")],
            [sym("!="), [sym("and"), [sym("+"), sym("p"), sym("i")], 7n], 0n]
          ],
          [
            sym("store-rel"),
            sym("i8"),
            [sym("i64->ptr"), [sym("+"), sym("p"), sym("i")]],
            0n,
            [sym("trunc"), sym("i8"), 0n]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("while"),
          [sym("<="), [sym("+"), sym("i"), 8n], sym("n")],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("i")]], 0n, 0n],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("store-rel"),
            sym("i8"),
            [sym("i64->ptr"), [sym("+"), sym("p"), sym("i")]],
            0n,
            [sym("trunc"), sym("i8"), 0n]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ],
      [sym("fence")]
    ],
    [
      sym("routine"),
      "rt_zc_aead_check_seal",
      [[sym("args"), sym("ptr")], [sym("req_klen"), sym("i64")], [sym("ctx"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), [sym("ptr->i64"), sym("args")], 0n], [sym("ret"), -1n]],
      [
        sym("let*"),
        [
          [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 0n]],
          [sym("klen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 8n]],
          [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 16n]],
          [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 24n]],
          [sym("ap"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 32n]],
          [sym("alen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 40n]],
          [sym("sp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 48n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 56n]],
          [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 64n]],
          [sym("dcap"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 72n]],
          [sym("tp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 80n]],
          [sym("tlen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 88n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), sym("klen"), sym("req_klen")],
            [sym("!="), sym("nlen"), 12n],
            [sym("!="), sym("tlen"), 16n]
          ],
          [sym("ret"), -1n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("kp"), sym("klen"), 32n, 1n], 0n],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("np"), sym("nlen"), 12n, 1n], 0n],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("ap"), sym("alen"), 1073741824n, 0n], 0n],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("sp"), sym("slen"), 1073741824n, 0n], 0n],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("dp"), sym("dcap"), 1073741824n, 0n], 0n],
            [sym("<"), sym("dcap"), sym("slen")],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("tp"), sym("tlen"), 16n, 1n], 0n]
          ],
          [sym("ret"), -1n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("dp"), sym("sp")],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("sp"), sym("slen")], 0n]
          ],
          [sym("ret"), -1n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("kp"), sym("klen")], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("np"), 12n], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("ap"), sym("alen")], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("tp"), 16n], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("tp"), 16n, sym("sp"), sym("slen")], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("tp"), 16n, sym("kp"), sym("klen")], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("tp"), 16n, sym("np"), 12n], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("tp"), 16n, sym("ap"), sym("alen")], 0n]
          ],
          [sym("ret"), -1n]
        ],
        [sym("store"), sym("i64"), sym("ctx"), 0n, sym("kp")],
        [sym("store"), sym("i64"), sym("ctx"), 8n, sym("np")],
        [sym("store"), sym("i64"), sym("ctx"), 16n, sym("ap")],
        [sym("store"), sym("i64"), sym("ctx"), 24n, sym("alen")],
        [sym("store"), sym("i64"), sym("ctx"), 32n, sym("sp")],
        [sym("store"), sym("i64"), sym("ctx"), 40n, sym("slen")],
        [sym("store"), sym("i64"), sym("ctx"), 48n, sym("dp")],
        [sym("store"), sym("i64"), sym("ctx"), 56n, sym("tp")],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_zc_aead_check_open",
      [[sym("args"), sym("ptr")], [sym("req_klen"), sym("i64")], [sym("ctx"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), [sym("ptr->i64"), sym("args")], 0n], [sym("ret"), -1n]],
      [
        sym("let*"),
        [
          [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 0n]],
          [sym("klen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 8n]],
          [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 16n]],
          [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 24n]],
          [sym("ap"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 32n]],
          [sym("alen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 40n]],
          [sym("sp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 48n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 56n]],
          [sym("tp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 64n]],
          [sym("tlen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 72n]],
          [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 80n]],
          [sym("dcap"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 88n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), sym("klen"), sym("req_klen")],
            [sym("!="), sym("nlen"), 12n],
            [sym("!="), sym("tlen"), 16n]
          ],
          [sym("ret"), -1n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("kp"), sym("klen"), 32n, 1n], 0n],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("np"), sym("nlen"), 12n, 1n], 0n],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("ap"), sym("alen"), 1073741824n, 0n], 0n],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("sp"), sym("slen"), 1073741824n, 0n], 0n],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("tp"), sym("tlen"), 16n, 1n], 0n],
            [sym("!="), [sym("call"), "rt_zc_span_bad", sym("dp"), sym("dcap"), 1073741824n, 0n], 0n],
            [sym("<"), sym("dcap"), sym("slen")]
          ],
          [sym("ret"), -1n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("dp"), sym("sp")],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("sp"), sym("slen")], 0n]
          ],
          [sym("ret"), -1n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("kp"), sym("klen")], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("np"), 12n], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("ap"), sym("alen")], 0n],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("tp"), 16n], 0n]
          ],
          [sym("ret"), -1n]
        ],
        [sym("store"), sym("i64"), sym("ctx"), 0n, sym("kp")],
        [sym("store"), sym("i64"), sym("ctx"), 8n, sym("np")],
        [sym("store"), sym("i64"), sym("ctx"), 16n, sym("ap")],
        [sym("store"), sym("i64"), sym("ctx"), 24n, sym("alen")],
        [sym("store"), sym("i64"), sym("ctx"), 32n, sym("sp")],
        [sym("store"), sym("i64"), sym("ctx"), 40n, sym("slen")],
        [sym("store"), sym("i64"), sym("ctx"), 48n, sym("dp")],
        [sym("store"), sym("i64"), sym("ctx"), 56n, sym("tp")],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Borrowed-buffer zero-copy AES-128/256-GCM seal and open kernels (zero GC/TC/alloc). */
// local
function xaAirRtW1dZcGcmKernels(): unknown {
  return [
    [
      sym("routine"),
      "rt_zc_aes_gcm_seal_k",
      [[sym("args"), sym("ptr")], [sym("klen"), sym("i64")], [sym("nr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("ctx"), sym("ptr"), [sym("alloca"), 112n]]],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_zc_aead_check_seal", sym("args"), sym("klen"), sym("ctx")], 0n],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40n]]],
          [sym("store"), sym("i64"), sym("ctx"), 64n, 0n],
          [sym("store"), sym("i64"), sym("ctx"), 80n, 12n],
          [sym("store"), sym("i64"), sym("ctx"), 88n, 0n],
          [sym("store"), sym("i64"), sym("ctx"), 96n, 0n],
          [sym("store"), sym("i64"), sym("ctx"), 104n, 0n],
          [
            sym("let"),
            [[sym("ok"), sym("i64"), [sym("call"), "rt_w1d_aes_gcm_dispatch", sym("ctx"), sym("nr")]]],
            [sym("ret"), [sym("select"), [sym("=="), sym("ok"), 1n], sym("slen"), -1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_zc_aes_gcm_open_k",
      [[sym("args"), sym("ptr")], [sym("klen"), sym("i64")], [sym("nr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("ctx"), sym("ptr"), [sym("alloca"), 112n]]],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_zc_aead_check_open", sym("args"), sym("klen"), sym("ctx")], 0n],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40n]],
            [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48n]],
            [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
          ],
          [sym("store"), sym("i64"), sym("ctx"), 64n, 1n],
          [sym("store"), sym("i64"), sym("ctx"), 72n, sym("fl")],
          [sym("store"), sym("i64"), sym("ctx"), 80n, 12n],
          [sym("store"), sym("i64"), sym("ctx"), 88n, 0n],
          [sym("store"), sym("i64"), sym("ctx"), 96n, 0n],
          [sym("store"), sym("i64"), sym("ctx"), 104n, 0n],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("fl"), 2n], 0n],
            [
              sym("let"),
              [
                [
                  sym("ok"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("nr"), 14n],
                    [sym("call"), "rt_aead_aes256_gcm_hw", [sym("ptr->i64"), sym("ctx")]],
                    [sym("call"), "rt_aead_aes128_gcm_hw", [sym("ptr->i64"), sym("ctx")]]
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("ok"), 1n], [sym("ret"), sym("slen")]],
              [
                sym("if"),
                [sym(">"), sym("slen"), 0n],
                [sym("call-void"), "rt_zc_zero_bytes", sym("dp"), sym("slen")]
              ],
              [sym("ret"), -2n]
            ],
            [
              sym("let"),
              [[sym("ok"), sym("i64"), [sym("call"), "rt_w1d_aes_gcm_sw", sym("ctx"), sym("nr")]]],
              [sym("ret"), [sym("select"), [sym("=="), sym("ok"), 1n], sym("slen"), -2n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_zc_aes128_gcm_seal_ctx",
      [[sym("args"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("tailcall"), "rt_zc_aes_gcm_seal_k", sym("args"), 16n, 10n]
    ],
    [
      sym("routine"),
      "rt_zc_aes128_gcm_open_ctx",
      [[sym("args"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("tailcall"), "rt_zc_aes_gcm_open_k", sym("args"), 16n, 10n]
    ],
    [
      sym("routine"),
      "rt_zc_aes256_gcm_seal_ctx",
      [[sym("args"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("tailcall"), "rt_zc_aes_gcm_seal_k", sym("args"), 32n, 14n]
    ],
    [
      sym("routine"),
      "rt_zc_aes256_gcm_open_ctx",
      [[sym("args"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("tailcall"), "rt_zc_aes_gcm_open_k", sym("args"), 32n, 14n]
    ]
  ];
}

/** Borrowed-buffer zero-copy ChaCha20-Poly1305 seal and open kernels (zero GC/TC/alloc). */
// local
function xaAirRtW1dZcChachaKernels(): unknown {
  return [
    [
      sym("routine"),
      "rt_zc_cc_aead_hw",
      [[sym("ctx"), sym("ptr")], [sym("isdec"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("store"), sym("i64"), sym("ctx"), 64n, sym("isdec")],
      [sym("store"), sym("i64"), sym("ctx"), 72n, 0n],
      [
        sym("let"),
        [
          [sym("fl"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 80n]],
          [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), [sym("and"), sym("fl"), 16n], 0n], [sym(">"), sym("ilen"), 512n]],
          [sym("ret"), [sym("call"), "rt_aead_chacha20_avx512", [sym("ptr->i64"), sym("ctx")]]],
          [sym("ret"), [sym("call"), "rt_aead_chacha20_avx2", [sym("ptr->i64"), sym("ctx")]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_zc_chacha20_poly1305_seal_ctx",
      [[sym("args"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("ctx"), sym("ptr"), [sym("alloca"), 88n]]],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_zc_aead_check_seal", sym("args"), 32n, sym("ctx")], 0n],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40n]],
            [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("fl"), 68n], 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("ctx"), 80n, sym("fl")],
              [
                sym("let"),
                [[sym("ok"), sym("i64"), [sym("call"), "rt_zc_cc_aead_hw", sym("ctx"), 0n]]],
                [sym("ret"), [sym("select"), [sym("=="), sym("ok"), 1n], sym("slen"), -1n]]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("otk"), sym("ptr"), [sym("alloca"), 64n]],
              [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0n]],
              [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8n]],
              [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48n]]
            ],
            [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0n, sym("otk")],
            [
              sym("if"),
              [sym(">"), sym("slen"), 0n],
              [
                sym("call-void"),
                "rt_w1d_chacha20_xor_sw",
                sym("kp"),
                sym("np"),
                1n,
                [sym("load"), sym("i64"), sym("ctx"), 32n],
                sym("slen"),
                sym("dp")
              ]
            ],
            [
              sym("call-void"),
              "rt_w1d_poly1305_aead",
              sym("otk"),
              [sym("load"), sym("i64"), sym("ctx"), 16n],
              [sym("load"), sym("i64"), sym("ctx"), 24n],
              sym("dp"),
              sym("slen"),
              [sym("load"), sym("i64"), sym("ctx"), 56n]
            ],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64n],
            [sym("ret"), sym("slen")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_zc_chacha20_poly1305_open_ctx",
      [[sym("args"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("ctx"), sym("ptr"), [sym("alloca"), 88n]]],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_zc_aead_check_open", sym("args"), 32n, sym("ctx")], 0n],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40n]],
            [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48n]],
            [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("fl"), 68n], 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("ctx"), 80n, sym("fl")],
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_zc_cc_aead_hw", sym("ctx"), 1n], 1n],
                [sym("ret"), sym("slen")]
              ],
              [
                sym("if"),
                [sym(">"), sym("slen"), 0n],
                [sym("call-void"), "rt_zc_zero_bytes", sym("dp"), sym("slen")]
              ],
              [sym("ret"), -2n]
            ]
          ],
          [
            sym("let"),
            [
              [sym("otk"), sym("ptr"), [sym("alloca"), 64n]],
              [sym("ctag"), sym("ptr"), [sym("alloca"), 16n]],
              [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0n]],
              [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8n]],
              [sym("sp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 32n]]
            ],
            [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0n, sym("otk")],
            [
              sym("call-void"),
              "rt_w1d_poly1305_aead",
              sym("otk"),
              [sym("load"), sym("i64"), sym("ctx"), 16n],
              [sym("load"), sym("i64"), sym("ctx"), 24n],
              sym("sp"),
              sym("slen"),
              [sym("ptr->i64"), sym("ctag")]
            ],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64n],
            [
              sym("let*"),
              [
                [
                  sym("ok"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1d_aead_tag_eq",
                    [sym("ptr->i64"), sym("ctag")],
                    [sym("load"), sym("i64"), sym("ctx"), 56n]
                  ]
                ],
                [sym("mask"), sym("i64"), [sym("-"), 0n, sym("ok")]]
              ],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ctag"), 16n],
              [
                sym("if"),
                [sym(">"), sym("slen"), 0n],
                [
                  sym("call-void"),
                  "rt_w1d_chacha20_xor_open_sw",
                  sym("kp"),
                  sym("np"),
                  sym("sp"),
                  sym("slen"),
                  sym("dp"),
                  sym("mask")
                ]
              ],
              [sym("ret"), [sym("select"), [sym("=="), sym("ok"), 1n], sym("slen"), -2n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Borrowed-buffer zero-copy SHA-256 and HMAC-SHA256 kernels (register-arg no-TC entries, zero GC/alloc). */
// local
function xaAirRtW1dZcHashKernels(): unknown {
  return [
    [
      sym("routine"),
      "rt_zc_sha256_raw",
      [
        [sym("mp"), sym("i64")],
        [sym("mlen"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("ocap"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("call"), "rt_zc_span_bad", sym("mp"), sym("mlen"), 1073741824n, 0n], 0n],
          [sym("!="), [sym("call"), "rt_zc_span_bad", sym("op"), sym("ocap"), 1073741824n, 1n], 0n],
          [sym("<"), sym("ocap"), 32n]
        ],
        [sym("ret"), -1n]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("op"), sym("mp")],
          [sym("!="), [sym("call"), "rt_zc_overlaps", sym("op"), 32n, sym("mp"), sym("mlen")], 0n]
        ],
        [sym("ret"), -1n]
      ],
      [sym("call-void"), "rt_sha256_raw", sym("mp"), sym("mlen"), sym("op")],
      [sym("ret"), 32n]
    ],
    [
      sym("routine"),
      "rt_zc_hmac_sha256_raw",
      [
        [sym("kp"), sym("i64")],
        [sym("klen"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("mlen"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("ocap"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("call"), "rt_zc_span_bad", sym("kp"), sym("klen"), 1073741824n, 0n], 0n],
          [sym("!="), [sym("call"), "rt_zc_span_bad", sym("mp"), sym("mlen"), 1073741824n, 0n], 0n],
          [sym("!="), [sym("call"), "rt_zc_span_bad", sym("op"), sym("ocap"), 1073741824n, 1n], 0n],
          [sym("<"), sym("ocap"), 32n]
        ],
        [sym("ret"), -1n]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [
            sym("and"),
            [sym("!="), sym("op"), sym("mp")],
            [sym("!="), [sym("call"), "rt_zc_overlaps", sym("op"), 32n, sym("mp"), sym("mlen")], 0n]
          ],
          [sym("!="), [sym("call"), "rt_zc_overlaps", sym("op"), 32n, sym("kp"), sym("klen")], 0n]
        ],
        [sym("ret"), -1n]
      ],
      [sym("call-void"), "rt_hmac_sha256_raw", sym("kp"), sym("klen"), sym("mp"), sym("mlen"), sym("op")],
      [sym("ret"), 32n]
    ]
  ];
}

/**
 * Boxed !ffi fallback helpers and hash wrappers (`rt_ffi_zc_sha256`, `rt_ffi_zc_hmac_sha256`), with Tier-1 sandbox -3
 * denial and live Wasm32 linear-memory bounds validation.
 */
// local
function xaAirRtW1dZcFfiHashWrappers(): unknown {
  return [
    [
      sym("routine"),
      "rt_ffi_zc_wasm_span_ok",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("n"), 0n], [sym(">"), sym("n"), 1073741824n]],
            [sym("ret"), 0n]
          ],
          [
            sym("let"),
            [[sym("top"), sym("i64"), [sym("shl"), [sym("call"), "rt_wasm_memory_size"], 16n]]],
            [
              sym("if"),
              [sym("=="), sym("n"), 0n],
              [sym("ret"), [sym("if"), [sym("u<="), sym("p"), sym("top")], 1n, 0n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("p"), 0n],
                [sym("u>"), sym("p"), sym("top")],
                [sym("u>"), sym("n"), [sym("-"), sym("top"), sym("p")]]
              ],
              [sym("ret"), 0n]
            ],
            [sym("ret"), 1n]
          ]
        ],
        [sym("portable"), [sym("ret"), 1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_zc_pack2",
      [
        [sym("args"), sym("ptr")],
        [sym("off"), sym("i64")],
        [sym("pv"), sym("val")],
        [sym("nv"), sym("val")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
          [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
        ],
        [sym("store"), sym("i64"), sym("args"), sym("off"), sym("p")],
        [sym("store"), sym("i64"), sym("args"), [sym("+"), sym("off"), 8n], sym("n")],
        [sym("tailcall"), "rt_ffi_zc_wasm_span_ok", sym("p"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_zc_sha256",
      [[sym("mp"), sym("val")], [sym("ml"), sym("val")], [sym("op"), sym("val")], [sym("oc"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let*"),
        [
          [sym("m"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("mp")]],
          [sym("mn"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ml")]],
          [sym("o"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("op")]],
          [sym("on"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("oc")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("m"), sym("mn")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("o"), sym("on")], 0n]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
        ],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_sha256_raw", sym("m"), sym("mn"), sym("o"), sym("on")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_zc_hmac_sha256",
      [
        [sym("kp"), sym("val")],
        [sym("kl"), sym("val")],
        [sym("mp"), sym("val")],
        [sym("ml"), sym("val")],
        [sym("op"), sym("val")],
        [sym("oc"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let*"),
        [
          [sym("k"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("kp")]],
          [sym("kn"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("kl")]],
          [sym("m"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("mp")]],
          [sym("mn"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ml")]],
          [sym("o"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("op")]],
          [sym("on"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("oc")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("k"), sym("kn")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("m"), sym("mn")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("o"), sym("on")], 0n]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
        ],
        [
          sym("let"),
          [
            [
              sym("rc"),
              sym("i64"),
              [
                sym("call"),
                "rt_zc_hmac_sha256_raw",
                sym("k"),
                sym("kn"),
                sym("m"),
                sym("mn"),
                sym("o"),
                sym("on")
              ]
            ]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
        ]
      ]
    ]
  ];
}

/** Boxed !ffi fallback wrappers for the 6 zero-copy 12-arg AEAD builtins (per-algorithm direct dispatch for shaking). */
// local
function xaAirRtW1dZcFfiAeadWrappers(): unknown {
  return [
    [
      sym("routine"),
      "rt_ffi_zc_aes128_gcm_seal",
      [
        [sym("kp"), sym("val")],
        [sym("kl"), sym("val")],
        [sym("np"), sym("val")],
        [sym("nl"), sym("val")],
        [sym("ap"), sym("val")],
        [sym("al"), sym("val")],
        [sym("sp"), sym("val")],
        [sym("sl"), sym("val")],
        [sym("dp"), sym("val")],
        [sym("dc"), sym("val")],
        [sym("tp"), sym("val")],
        [sym("tl"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("args"), sym("ptr"), [sym("alloca"), 96n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0n, sym("kp"), sym("kl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16n, sym("np"), sym("nl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32n, sym("ap"), sym("al")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48n, sym("sp"), sym("sl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64n, sym("dp"), sym("dc")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80n, sym("tp"), sym("tl")], 0n]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
        ],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_aes128_gcm_seal_ctx", sym("args")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_zc_aes128_gcm_open",
      [
        [sym("kp"), sym("val")],
        [sym("kl"), sym("val")],
        [sym("np"), sym("val")],
        [sym("nl"), sym("val")],
        [sym("ap"), sym("val")],
        [sym("al"), sym("val")],
        [sym("sp"), sym("val")],
        [sym("sl"), sym("val")],
        [sym("tp"), sym("val")],
        [sym("tl"), sym("val")],
        [sym("dp"), sym("val")],
        [sym("dc"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("args"), sym("ptr"), [sym("alloca"), 96n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0n, sym("kp"), sym("kl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16n, sym("np"), sym("nl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32n, sym("ap"), sym("al")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48n, sym("sp"), sym("sl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64n, sym("tp"), sym("tl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80n, sym("dp"), sym("dc")], 0n]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
        ],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_aes128_gcm_open_ctx", sym("args")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_zc_aes256_gcm_seal",
      [
        [sym("kp"), sym("val")],
        [sym("kl"), sym("val")],
        [sym("np"), sym("val")],
        [sym("nl"), sym("val")],
        [sym("ap"), sym("val")],
        [sym("al"), sym("val")],
        [sym("sp"), sym("val")],
        [sym("sl"), sym("val")],
        [sym("dp"), sym("val")],
        [sym("dc"), sym("val")],
        [sym("tp"), sym("val")],
        [sym("tl"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("args"), sym("ptr"), [sym("alloca"), 96n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0n, sym("kp"), sym("kl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16n, sym("np"), sym("nl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32n, sym("ap"), sym("al")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48n, sym("sp"), sym("sl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64n, sym("dp"), sym("dc")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80n, sym("tp"), sym("tl")], 0n]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
        ],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_aes256_gcm_seal_ctx", sym("args")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_zc_aes256_gcm_open",
      [
        [sym("kp"), sym("val")],
        [sym("kl"), sym("val")],
        [sym("np"), sym("val")],
        [sym("nl"), sym("val")],
        [sym("ap"), sym("val")],
        [sym("al"), sym("val")],
        [sym("sp"), sym("val")],
        [sym("sl"), sym("val")],
        [sym("tp"), sym("val")],
        [sym("tl"), sym("val")],
        [sym("dp"), sym("val")],
        [sym("dc"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("args"), sym("ptr"), [sym("alloca"), 96n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0n, sym("kp"), sym("kl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16n, sym("np"), sym("nl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32n, sym("ap"), sym("al")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48n, sym("sp"), sym("sl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64n, sym("tp"), sym("tl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80n, sym("dp"), sym("dc")], 0n]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
        ],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_aes256_gcm_open_ctx", sym("args")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_zc_chacha20_poly1305_seal",
      [
        [sym("kp"), sym("val")],
        [sym("kl"), sym("val")],
        [sym("np"), sym("val")],
        [sym("nl"), sym("val")],
        [sym("ap"), sym("val")],
        [sym("al"), sym("val")],
        [sym("sp"), sym("val")],
        [sym("sl"), sym("val")],
        [sym("dp"), sym("val")],
        [sym("dc"), sym("val")],
        [sym("tp"), sym("val")],
        [sym("tl"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("args"), sym("ptr"), [sym("alloca"), 96n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0n, sym("kp"), sym("kl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16n, sym("np"), sym("nl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32n, sym("ap"), sym("al")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48n, sym("sp"), sym("sl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64n, sym("dp"), sym("dc")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80n, sym("tp"), sym("tl")], 0n]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
        ],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_chacha20_poly1305_seal_ctx", sym("args")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_zc_chacha20_poly1305_open",
      [
        [sym("kp"), sym("val")],
        [sym("kl"), sym("val")],
        [sym("np"), sym("val")],
        [sym("nl"), sym("val")],
        [sym("ap"), sym("val")],
        [sym("al"), sym("val")],
        [sym("sp"), sym("val")],
        [sym("sl"), sym("val")],
        [sym("tp"), sym("val")],
        [sym("tl"), sym("val")],
        [sym("dp"), sym("val")],
        [sym("dc"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("args"), sym("ptr"), [sym("alloca"), 96n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0n, sym("kp"), sym("kl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16n, sym("np"), sym("nl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32n, sym("ap"), sym("al")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48n, sym("sp"), sym("sl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64n, sym("tp"), sym("tl")], 0n],
            [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80n, sym("dp"), sym("dc")], 0n]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
        ],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_chacha20_poly1305_open_ctx", sym("args")]]],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
        ]
      ]
    ]
  ];
}

/** Exported Wave 1 Data zero-copy borrowed-buffer crypto and lazy HW probe routines. */
export function xaAirRtW1dZcCryptoRoutines(): unknown {
  return xaAirRtW1dConcat(
    [
      xaAirRtW1dZcHwProbes(),
      xaAirRtW1dZcHelpers(),
      xaAirRtW1dZcGcmKernels(),
      xaAirRtW1dZcChachaKernels(),
      xaAirRtW1dZcHashKernels(),
      xaAirRtW1dZcFfiHashWrappers(),
      xaAirRtW1dZcFfiAeadWrappers()
    ]
  );
}

/** Runtime symbols rooted and exported by the zero-copy crypto verification `.o` emitter. */
// local
function xaAirRtW1dZcTestRoots(): unknown {
  return [
    "rt_zc_aes128_gcm_seal_ctx",
    "rt_zc_aes128_gcm_open_ctx",
    "rt_zc_aes256_gcm_seal_ctx",
    "rt_zc_aes256_gcm_open_ctx",
    "rt_zc_chacha20_poly1305_seal_ctx",
    "rt_zc_chacha20_poly1305_open_ctx",
    "rt_zc_sha256_raw",
    "rt_zc_hmac_sha256_raw",
    "rt_zc_zero_bytes",
    "rt_w1d_aead_hw_flags",
    "rt_w1d_sha256_hw_flag",
    "rt_w1d_aead_tag_eq"
  ];
}

/** Emit a standalone verified x86-64 ELF64 `.o` containing only the `rt_zc_*` no-TC call tree and HW leaves. */
// local
/** @caps (!io !fs-rw) */
function xaAirRtW1dZcEmitX64(td: unknown, lmod: unknown, rtLmap: unknown, cmod1: unknown, o2P: unknown, outPath: unknown): unknown {
  const cr = xaBeX64CompileModFullOpts(lmod, rtLmap, cmod1, al_bool((!al_truthy(o2P))), true, true, true);
  const _chk = (
    al_truthy(xaAirErrP(cr))
      ? (() => { throw new Error(("zc-emit-x64: " + al_str(tail(cr)))); })()
      : true
  );
  const irs = head(tail(cr));
  const cmod2 = head(tail(tail(cr)));
  const hwIr = xaAppendFast(
    xaRtAeadX64Ir(),
    xaAppendFast(reverse(xaAirM4bTrampShaniOnlyIr(null)), reverse(xaRtX64DetectSse41Onto(null)))
  );
  const code = xaNormInsts(xaAppendFast(hwIr, xaObjFlattenIrsRev(irs, null)));
  const rtd = reverse(
    xaAsm(
      xaRtDataQ("rt_has_sse41", 0n, xaRtDataQ("rt_has_sha_ni", 0n, xaRtDataQ("rt_cli_envp", 0n, null))),
      align16(),
      label("m4b_shani_shuf"),
      xaRtActEmitU32sOnto([66051n, 67438087n, 134810123n, 202182159n]),
      align16(),
      label("m4b_shani_k32"),
      xaRtActEmitU32sOnto(xaRtActShaKList()),
      align8()
    )
  );
  const dat = xaNormInsts(xaAppendFast(rtd, xaBuildUserData(cmod2)));
  const gdefs = cons("rt_x64_detect_sha_ni", cons("rt_has_sha_ni", xaAirRtW1dZcTestRoots()));
  const defs = xaObjX64CollectDefs(dat, xaObjX64CollectDefs(code, new Map()));
  const exts = xaObjX64CollectExts(code, defs, new Map(), null);
  const bundle = xaEmitX64ObjBundle(code, dat, 0n, gdefs, exts, [cons(sym("target"), td)]);
  return xaObjWriteFile(outPath, xaObjElfEmit(bundle));
}

/** Emit a standalone verified AArch64 ELF64 or Apple Mach-O `.o` containing only the `rt_zc_*` no-TC call tree. */
// local
/** @caps (!io !fs-rw) */
function xaAirRtW1dZcEmitA64(td: unknown, lmod: unknown, rtLmap: unknown, cmod1: unknown, o2P: unknown, outPath: unknown): unknown {
  const cr = xaBeA64CompileModFullOpts(lmod, rtLmap, cmod1, al_bool((!al_truthy(o2P))), true, true, true);
  const _chk = (
    al_truthy(xaAirErrP(cr))
      ? (() => { throw new Error(("zc-emit-a64: " + al_str(tail(cr)))); })()
      : true
  );
  const irs = head(tail(cr));
  const cmod2 = head(tail(tail(cr)));
  const code = xaAppendFast(xaBeA64TrampSbRawIr(null, true, null, null), xaObjFlattenIrsRev(irs, null));
  const udata = xaBeA64X86dataToA64Loop(xaBuildUserData(cmod2), null);
  const refs = xaObjA64CollectRefLbls(udata, xaObjA64CollectRefLbls(code, new Map()));
  const rtd = xaObjA64ShakeRtDataLoop(xaBeA64RtDataGlobalsBaseTgt(td, null), refs, null, null, null, null);
  const dat = xaAppendFast(rtd, udata);
  const gdefs = cons("rt_has_sha_ni", xaAirRtW1dZcTestRoots());
  const bundle = xaBeA64EmitObjBundle(code, dat, 0n, gdefs, null, td, [cons(sym("lib-p"), true)]);
  return xaObjWriteFile(
    outPath,
    (al_truthy(xaTgtAppleP(td)) ? xaObjMachoEmit(bundle) : xaObjElfEmit(bundle))
  );
}

/** Shake `forms` to ONLY the transitive call tree of `roots` (zero GC/PAL/error roots), returning `(lmod . lmap)`. */
// local
function xaAirRtW1dZcShakeMod(td: unknown, roots: unknown): unknown {
  const forms = xaAirRtFullMergedFormsFor(td);
  const maps = xaAirRtRawBuildMapsAndLbls(forms, new Map(), new Map(), xaAirRtDefaultSigs(), null, new Map());
  const bodyM = nth(0n, maps);
  const aliasM = nth(1n, maps);
  const sigs = nth(2n, maps);
  const lmap = xaAirRtAddTrampLbls(nth(4n, maps));
  const visited = xaAirRtRawWorklistIndexed(roots, new Map(), aliasM, bodyM, td, xaAirRtBcloTable(), null);
  const kept = xaAirRtRawFilterForms(forms, visited, null);
  const dr = xaAirRtSplitModItems(kept, null, null);
  const data = xaAirRtRawLiveData(head(dr), visited, null);
  const fns = xaAirLFixEffectsOpts(xaAirRtLowerRoutines(tail(dr), td, sigs), true);
  return cons(xaAirMkMod("xa_rt_zc_test", data, fns, ["privileged"]), lmap);
}

/** Compiler CLI entry (`--call xa-air-rt-w1d-zc-emit-test-obj-cli -- <target> <-O1|-O2> <out.o>`) for Wave 1 runtime tests. */
/** @caps (!io !fs-rw) */
export function xaAirRtW1dZcEmitTestObjCli(): unknown {
  const args = xaObjCliAfterDd(sysArgv());
  const tname = head(args);
  const o2P = al_equal(head(tail(args)), "-O2");
  const outPath = nth(2n, args);
  const td = xaTgtLookup(tname);
  const _tchk = ((td === null) ? (() => { throw new Error(("zc-emit: unknown target " + tname)); })() : true);
  const shk = xaAirRtW1dZcShakeMod(td, xaAirRtW1dZcTestRoots());
  const lmod0 = head(shk);
  const lmodr = (al_truthy(o2P) ? xaAirOptLMod(lmod0) : xaAirOk(lmod0));
  const lmod = (
    al_truthy(xaAirErrP(lmodr))
      ? (() => { throw new Error(("zc-emit opt: " + al_str(tail(lmodr)))); })()
      : tail(lmodr)
  );
  const cmod0 = (al_truthy(o2P) ? xaCmodSetO2(xaCmodNew(), [true, null, null, null]) : xaCmodNew());
  const cmod1 = xaAirPreinternDataLoop(xaAirModData(lmod), cmod0);
  if (al_truthy(xaTgtX64P(td))) {
    xaAirRtW1dZcEmitX64(td, lmod, tail(shk), cmod1, o2P, outPath);
  } else {
    xaAirRtW1dZcEmitA64(td, lmod, tail(shk), cmod1, o2P, outPath);
  }
  return 0n;
}

/**
 * True when AIR-L routine `afn` is a hand-emitted HW leaf stub (replaced by native asm at link time) to keep external
 * in CT dumps so `alien-ir-verify --ct-check --ct-rt` applies the audited HW leaf summaries instead of dummy `(ret 0)`.
 */
// local
function xaAirRtW1dZcHwStubP(afn: unknown): unknown {
  const nm = al_str(xaAirFnName(afn));
  return al_or(
    xaAirVHasAttrP(xaAirFnAttrs(afn), "a64-aead-hw"),
    () => (
      al_equal(nm, "rt_aead_hw_probe") ||
      (
        al_equal(nm, "rt_aead_aes128_gcm_hw") ||
        (
          al_equal(nm, "rt_aead_aes256_gcm_hw") ||
          (
            al_equal(nm, "rt_aead_chacha20_avx2") ||
            (al_equal(nm, "rt_aead_chacha20_avx512") || al_equal(nm, "rt_sha256_blocks_shani"))
          )
        )
      )
    )
  );
}

/** Filter out HW leaf stub functions from `fns` in order so CT dumps keep HW leaves external. */
// local
function xaAirRtW1dZcFilterStubs(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else if (al_truthy(xaAirRtW1dZcHwStubP(head(fns)))) {
    return xaAirRtW1dZcFilterStubs(tail(fns), acc);
  } else {
    return xaAirRtW1dZcFilterStubs(tail(fns), cons(head(fns), acc));
  }
}

/**
 * Compiler CLI entry (`--call xa-air-rt-w1d-zc-dump-mir-cli -- <target> <-O1|-O2> <out.airdump>`) dumping the exact
 * shaken `rt_zc_*` AIR-L and post-RA x86-64/AArch64 MIR for `alien-ir-verify --ct-check --ct-rt`.
 */
/** @caps (!io !fs-rw !try) */
export function xaAirRtW1dZcDumpMirCli(): unknown {
  const args = xaObjCliAfterDd(sysArgv());
  const tname = head(args);
  const o2P = al_equal(head(tail(args)), "-O2");
  const outPath = nth(2n, args);
  const td = xaTgtLookup(tname);
  const _tchk = ((td === null) ? (() => { throw new Error(("zc-dump: unknown target " + tname)); })() : true);
  const shk = xaAirRtW1dZcShakeMod(td, xaAirRtW1dZcTestRoots());
  const lmod0 = head(shk);
  const lmod1 = xaAirMkMod(
    xaAirModName(lmod0),
    xaAirModData(lmod0),
    xaAirRtW1dZcFilterStubs(xaAirModFuncs(lmod0), null),
    xaAirModAttrs(lmod0)
  );
  const lmodr = (al_truthy(o2P) ? xaAirOptLMod(lmod1) : xaAirOk(lmod1));
  const lmod = (
    al_truthy(xaAirErrP(lmodr))
      ? (() => { throw new Error(("zc-dump opt: " + al_str(tail(lmodr)))); })()
      : tail(lmodr)
  );
  const vres = xaAirVerifyModOpts(lmod, true);
  const _vchk = (
    (nth(0n, vres) === null)
      ? (() => { throw new Error(("zc-dump verify: " + al_str(nth(1n, vres)))); })()
      : true
  );
  const cmod0 = (al_truthy(o2P) ? xaCmodSetO2(xaCmodNew(), [true, null, null, null]) : xaCmodNew());
  const cmod1 = xaAirPreinternDataLoop(xaAirModData(lmod), cmod0);
  const dm = xaBeX64BuildDataMapLoop(xaAirModData(lmod), new Map());
  const lfuncs = xaAirModFuncs(lmod);
  const lmap = tail(shk);
  const sl = xaAirPrintMod(lmod);
  const x64P = xaTgtX64P(td);
  const root = (al_truthy(x64P) ? xaBeX64MirDumpRoot() : xaBeA64MirDumpRoot());
  const mstr = (al_truthy(x64P) ? (al_truthy(o2P) ? "\"rt-zc-o2\"" : "\"rt-zc-o1\"") : (al_truthy(o2P) ? "\"rt-zc-a64-o2\"" : "\"rt-zc-a64-o1\""));
  const smir = (
    al_truthy(x64P)
      ? xaDumpAirMirFnsLoop(lfuncs, lmap, dm, cmod1, null, null, cons("(\n", null))
      : xaDumpAirA64FnsLoop(lfuncs, lmap, dm, cmod1, xaAirRaTargetA64(), new Map(), null, cons("(\n", null))
  );
  xaDumpAirA64Write(outPath, [xaCat5("(", root, " ", mstr, "\nnil\n"), sl, "\n", smir, ")\n"]);
  return 0n;
}

