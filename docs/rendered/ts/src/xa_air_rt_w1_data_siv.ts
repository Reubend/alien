// [Alien pure view (ts) | 34 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Static data for AES-256-GCM-SIV and the lazily mapped non-moving SecretSlot table. */
export function xaAirRtW1dSivData(): unknown {
  return [
    [
      sym("data"),
      "rt_d_sslot_hdr",
      "raw",
      [
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n,
        0n
      ]
    ],
    [
      sym("data"),
      "rt_d_sslot_bad",
      "string",
      "secret-slot: invalid handle, length, algorithm, or table full\n"
    ],
    [sym("data"), "rt_d_eb_wrong_thr", "string", "ext-bytes: wrong-thread\n"],
    [sym("data"), "rt_d_eb_revoked", "string", "ext-bytes: revoked\n"],
    [sym("data"), "rt_d_eb_len_max", "string", "ext-bytes: length-exceeds-max\n"],
    [
      sym("data"),
      "rt_d_eb_escape",
      "string",
      "ext-bytes: cannot escape thread-local host-mapped view\n"
    ],
    [
      sym("data"),
      "rt_d_eb_bad_thr",
      "string",
      "ext-bytes: host registration/wrap rejected on this thread\n"
    ]
  ];
}

// local
function xaAirRtW1dSivCore(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_siv_rev16",
      [[sym("src"), sym("i64")], [sym("dst"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), 16n],
          [
            sym("store"),
            sym("i8"),
            sym("dst"),
            sym("i"),
            [sym("load"), sym("i8"), sym("sp"), [sym("-"), 15n, sym("i")]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_siv_mulx_ghash",
      [[sym("h"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("lsb"),
            sym("i64"),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("h"), 15n]], 1n]
          ],
          [sym("mask"), sym("i64"), [sym("-"), 0n, sym("lsb")]],
          [sym("i"), sym("i64"), 15n]
        ],
        [
          sym("while"),
          [sym(">"), sym("i"), 0n],
          [
            sym("let"),
            [
              [sym("cur"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("h"), sym("i")]]],
              [
                sym("prev"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("h"), [sym("-"), sym("i"), 1n]]]
              ]
            ],
            [
              sym("store"),
              sym("i8"),
              sym("h"),
              sym("i"),
              [
                sym("trunc"),
                sym("i8"),
                [sym("or"), [sym("shr"), sym("cur"), 1n], [sym("shl"), [sym("and"), sym("prev"), 1n], 7n]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
        ],
        [
          sym("let"),
          [
            [
              sym("b0"),
              sym("i64"),
              [sym("shr"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("h"), 0n]], 1n]
            ]
          ],
          [
            sym("store"),
            sym("i8"),
            sym("h"),
            0n,
            [sym("trunc"), sym("i8"), [sym("xor"), sym("b0"), [sym("and"), 225n, sym("mask")]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_siv_pv_buf",
      [[sym("acc"), sym("ptr")], [sym("h"), sym("ptr")], [sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("blk"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("rev"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("off"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<="), [sym("+"), sym("off"), 16n], sym("n")],
          [sym("call-void"), "rt_w1d_siv_rev16", [sym("+"), sym("p"), sym("off")], sym("rev")],
          [
            sym("store"),
            sym("i64"),
            sym("acc"),
            0n,
            [
              sym("xor"),
              [sym("load"), sym("i64"), sym("acc"), 0n],
              [sym("bswap64"), [sym("load"), sym("i64"), sym("rev"), 0n]]
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("acc"),
            8n,
            [
              sym("xor"),
              [sym("load"), sym("i64"), sym("acc"), 8n],
              [sym("bswap64"), [sym("load"), sym("i64"), sym("rev"), 8n]]
            ]
          ],
          [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("acc"), sym("h")],
          [sym("set!"), sym("off"), [sym("+"), sym("off"), 16n]]
        ],
        [
          sym("if"),
          [sym("<"), sym("off"), sym("n")],
          [
            sym("let"),
            [[sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("off")]]],
            [sym("store"), sym("i64"), sym("blk"), 0n, 0n],
            [sym("store"), sym("i64"), sym("blk"), 8n, 0n],
            [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("off")]], sym("rem")],
            [sym("call-void"), "rt_w1d_siv_rev16", [sym("ptr->i64"), sym("blk")], sym("rev")],
            [
              sym("store"),
              sym("i64"),
              sym("acc"),
              0n,
              [
                sym("xor"),
                [sym("load"), sym("i64"), sym("acc"), 0n],
                [sym("bswap64"), [sym("load"), sym("i64"), sym("rev"), 0n]]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("acc"),
              8n,
              [
                sym("xor"),
                [sym("load"), sym("i64"), sym("acc"), 8n],
                [sym("bswap64"), [sym("load"), sym("i64"), sym("rev"), 8n]]
              ]
            ],
            [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("acc"), sym("h")]
          ]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("blk"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rev"), 16n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_siv_ctr_sw",
      [
        [sym("rk"), sym("ptr")],
        [sym("ctr"), sym("ptr")],
        [sym("ip"), sym("i64")],
        [sym("ilen"), sym("i64")],
        [sym("op"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ks"), sym("ptr"), [sym("alloca"), 16n]], [sym("off"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("ilen")],
          [
            sym("call-void"),
            "rt_w1d_aes_enc_sw",
            sym("rk"),
            14n,
            [sym("ptr->i64"), sym("ctr")],
            [sym("ptr->i64"), sym("ks")]
          ],
          [
            sym("let"),
            [
              [
                sym("c32"),
                sym("i64"),
                [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ctr"), 0n]], 1n]
              ]
            ],
            [sym("store"), sym("i32"), sym("ctr"), 0n, [sym("trunc"), sym("i32"), sym("c32")]]
          ],
          [
            sym("let"),
            [[sym("rem"), sym("i64"), [sym("-"), sym("ilen"), sym("off")]], [sym("k"), sym("i64"), 0n]],
            [sym("if"), [sym(">"), sym("rem"), 16n], [sym("set!"), sym("rem"), 16n]],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("rem")],
              [
                sym("let"),
                [
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("load"),
                          sym("i8"),
                          [sym("i64->ptr"), [sym("+"), sym("ip"), [sym("+"), sym("off"), sym("k")]]],
                          0n
                        ]
                      ],
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ks"), sym("k")]]
                    ]
                  ]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), [sym("+"), sym("op"), [sym("+"), sym("off"), sym("k")]]],
                  0n,
                  [sym("trunc"), sym("i8"), sym("b")]
                ]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ]
          ],
          [sym("set!"), sym("off"), [sym("+"), sym("off"), 16n]]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 16n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_siv_tag_sw",
      [
        [sym("h"), sym("ptr")],
        [sym("rk"), sym("ptr")],
        [sym("np"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("alen"), sym("i64")],
        [sym("pp"), sym("i64")],
        [sym("plen"), sym("i64")],
        [sym("out_tag"), sym("ptr")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("acc"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("accb"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("lblk"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("s"), sym("ptr"), [sym("alloca"), 16n]]
        ],
        [sym("store"), sym("i64"), sym("acc"), 0n, 0n],
        [sym("store"), sym("i64"), sym("acc"), 8n, 0n],
        [sym("call-void"), "rt_w1d_siv_pv_buf", sym("acc"), sym("h"), sym("ap"), sym("alen")],
        [sym("call-void"), "rt_w1d_siv_pv_buf", sym("acc"), sym("h"), sym("pp"), sym("plen")],
        [sym("store"), sym("i64"), sym("lblk"), 0n, [sym("shl"), sym("alen"), 3n]],
        [sym("store"), sym("i64"), sym("lblk"), 8n, [sym("shl"), sym("plen"), 3n]],
        [sym("call-void"), "rt_w1d_siv_pv_buf", sym("acc"), sym("h"), [sym("ptr->i64"), sym("lblk")], 16n],
        [
          sym("store"),
          sym("i64"),
          sym("accb"),
          0n,
          [sym("bswap64"), [sym("load"), sym("i64"), sym("acc"), 0n]]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("accb"),
          8n,
          [sym("bswap64"), [sym("load"), sym("i64"), sym("acc"), 8n]]
        ],
        [sym("call-void"), "rt_w1d_siv_rev16", [sym("ptr->i64"), sym("accb")], sym("s")],
        [
          sym("store"),
          sym("i64"),
          sym("s"),
          0n,
          [
            sym("xor"),
            [sym("load"), sym("i64"), sym("s"), 0n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("np")], 0n]
          ]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("s"),
          8n,
          [
            sym("trunc"),
            sym("i32"),
            [
              sym("xor"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("s"), 8n]],
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("np")], 8n]]
            ]
          ]
        ],
        [
          sym("store"),
          sym("i8"),
          sym("s"),
          15n,
          [
            sym("trunc"),
            sym("i8"),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("s"), 15n]], 127n]
          ]
        ],
        [
          sym("call-void"),
          "rt_w1d_aes_enc_sw",
          sym("rk"),
          14n,
          [sym("ptr->i64"), sym("s")],
          [sym("ptr->i64"), sym("out_tag")]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("acc"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("accb"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("lblk"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("s"), 16n]
      ]
    ]
  ];
}

// local
function xaAirRtW1dSivDrivers(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_aes256_gcm_siv_sw_inner",
      [[sym("ctx"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline")],
      [
        sym("let*"),
        [
          [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0n]],
          [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8n]],
          [sym("ap"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 16n]],
          [sym("alen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 24n]],
          [sym("ip"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 32n]],
          [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40n]],
          [sym("op"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48n]],
          [sym("tagp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 56n]],
          [sym("isdec"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 64n]],
          [sym("rk"), sym("ptr"), [sym("alloca"), 240n]],
          [sym("blk"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("tmp"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("akey"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("ekey"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("h"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("ctr"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("etag"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("bi"), sym("i64"), 0n],
          [sym("ok"), sym("i64"), 1n]
        ],
        [sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
        [sym("memcpy"), [sym("ptr+"), sym("blk"), 4n], [sym("i64->ptr"), sym("np")], 12n],
        [
          sym("while"),
          [sym("<"), sym("bi"), 6n],
          [sym("store"), sym("i32"), sym("blk"), 0n, [sym("trunc"), sym("i32"), sym("bi")]],
          [
            sym("call-void"),
            "rt_w1d_aes_enc_sw",
            sym("rk"),
            14n,
            [sym("ptr->i64"), sym("blk")],
            [sym("ptr->i64"), sym("tmp")]
          ],
          [
            sym("if"),
            [sym("<"), sym("bi"), 2n],
            [
              sym("store"),
              sym("i64"),
              sym("akey"),
              [sym("shl"), sym("bi"), 3n],
              [sym("load"), sym("i64"), sym("tmp"), 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("ekey"),
              [sym("shl"), [sym("-"), sym("bi"), 2n], 3n],
              [sym("load"), sym("i64"), sym("tmp"), 0n]
            ]
          ],
          [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1n]]
        ],
        [sym("call-void"), "rt_w1d_aes256_expand_sw", [sym("ptr->i64"), sym("ekey")], sym("rk")],
        [sym("call-void"), "rt_w1d_siv_rev16", [sym("ptr->i64"), sym("akey")], sym("h")],
        [sym("call-void"), "rt_w1d_siv_mulx_ghash", sym("h")],
        [sym("store"), sym("i64"), sym("h"), 0n, [sym("bswap64"), [sym("load"), sym("i64"), sym("h"), 0n]]],
        [sym("store"), sym("i64"), sym("h"), 8n, [sym("bswap64"), [sym("load"), sym("i64"), sym("h"), 8n]]],
        [
          sym("if"),
          [sym("=="), sym("isdec"), 0n],
          [
            sym("progn"),
            [
              sym("call-void"),
              "rt_w1d_siv_tag_sw",
              sym("h"),
              sym("rk"),
              sym("np"),
              sym("ap"),
              sym("alen"),
              sym("ip"),
              sym("ilen"),
              sym("etag")
            ],
            [sym("memcpy"), [sym("i64->ptr"), sym("tagp")], sym("etag"), 16n],
            [sym("memcpy"), sym("ctr"), sym("etag"), 16n],
            [
              sym("store"),
              sym("i8"),
              sym("ctr"),
              15n,
              [
                sym("trunc"),
                sym("i8"),
                [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ctr"), 15n]], 128n]
              ]
            ],
            [sym("call-void"), "rt_w1d_siv_ctr_sw", sym("rk"), sym("ctr"), sym("ip"), sym("ilen"), sym("op")]
          ],
          [
            sym("progn"),
            [sym("memcpy"), sym("ctr"), [sym("i64->ptr"), sym("tagp")], 16n],
            [
              sym("store"),
              sym("i8"),
              sym("ctr"),
              15n,
              [
                sym("trunc"),
                sym("i8"),
                [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ctr"), 15n]], 128n]
              ]
            ],
            [sym("call-void"), "rt_w1d_siv_ctr_sw", sym("rk"), sym("ctr"), sym("ip"), sym("ilen"), sym("op")],
            [
              sym("call-void"),
              "rt_w1d_siv_tag_sw",
              sym("h"),
              sym("rk"),
              sym("np"),
              sym("ap"),
              sym("alen"),
              sym("op"),
              sym("ilen"),
              sym("etag")
            ],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_aead_tag_eq", [sym("ptr->i64"), sym("etag")], sym("tagp")], 1n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym(">"), sym("ilen"), 0n],
                  [sym("memset"), [sym("i64->ptr"), sym("op")], [sym("trunc"), sym("i8"), 0n], sym("ilen")]
                ],
                [sym("set!"), sym("ok"), 0n]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("blk"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("akey"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ekey"), 32n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("h"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ctr"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("etag"), 16n],
        [sym("ret"), sym("ok")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes256_gcm_siv_sw",
      [[sym("ctx"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ok"), sym("i64"), [sym("call"), "rt_w1d_aes256_gcm_siv_sw_inner", sym("ctx")]]],
        [sym("call-void"), "rt_w1d_aes_scrub_stack"],
        [sym("ret"), sym("ok")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes256_gcm_siv_run",
      [
        [sym("kp"), sym("i64")],
        [sym("np"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("alen"), sym("i64")],
        [sym("ip"), sym("i64")],
        [sym("ilen"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("tagp"), sym("i64")],
        [sym("isdec"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("flags"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
          [sym("ctx"), sym("ptr"), [sym("alloca"), 80n]]
        ],
        [sym("store"), sym("i64"), sym("ctx"), 0n, sym("kp")],
        [sym("store"), sym("i64"), sym("ctx"), 8n, sym("np")],
        [sym("store"), sym("i64"), sym("ctx"), 16n, sym("ap")],
        [sym("store"), sym("i64"), sym("ctx"), 24n, sym("alen")],
        [sym("store"), sym("i64"), sym("ctx"), 32n, sym("ip")],
        [sym("store"), sym("i64"), sym("ctx"), 40n, sym("ilen")],
        [sym("store"), sym("i64"), sym("ctx"), 48n, sym("op")],
        [sym("store"), sym("i64"), sym("ctx"), 56n, sym("tagp")],
        [sym("store"), sym("i64"), sym("ctx"), 64n, sym("isdec")],
        [sym("store"), sym("i64"), sym("ctx"), 72n, sym("flags")],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("flags"), 2n], 0n],
          [
            sym("let"),
            [[sym("r"), sym("i64"), [sym("call"), "rt_aead_aes256_gcm_siv_hw", [sym("ptr->i64"), sym("ctx")]]]],
            [sym("if"), [sym(">="), sym("r"), 0n], [sym("ret"), sym("r")]]
          ]
        ],
        [sym("ret"), [sym("call"), "rt_w1d_aes256_gcm_siv_sw", sym("ctx")]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes256_gcm_siv_seal",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("pt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
          [sym("wp"), sym("i64"), [sym("val->i64"), sym("pt")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wn"), 7n], 2n],
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
                [sym("!="), [sym("and"), sym("wp"), 7n], 2n]
              ]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n], 32n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2n]], 8n], 12n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("alen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]
            ],
            [
              sym("plen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym(">"), sym("plen"), 68719476736n], [sym(">"), sym("alen"), 68719476736n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("+"), 1n, [sym("shr"), [sym("+"), sym("alen"), sym("plen")], 4n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 16n]]],
              [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]]
            ],
            [
              sym("call"),
              "rt_w1d_aes256_gcm_siv_run",
              [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n],
              [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2n], 16n],
              [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2n], 16n],
              sym("alen"),
              [sym("+"), [sym("-"), [sym("val->i64"), sym("pt")], 2n], 16n],
              sym("plen"),
              sym("op"),
              [sym("+"), sym("op"), sym("plen")],
              0n
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes256_gcm_siv_open",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("ct"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("ct")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wn"), 7n], 2n],
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
                [sym("!="), [sym("and"), sym("wc"), 7n], 2n]
              ]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n], 32n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2n]], 8n], 12n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("alen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]
            ],
            [
              sym("clen0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2n]], 8n]
            ]
          ],
          [sym("if"), [sym("<"), sym("clen0"), 16n], [sym("ret"), [null]]],
          [
            sym("let"),
            [[sym("clen"), sym("i64"), [sym("-"), sym("clen0"), 16n]]],
            [
              sym("if"),
              [sym("or"), [sym(">"), sym("clen"), 68719476736n], [sym(">"), sym("alen"), 68719476736n]],
              [sym("ret"), [null]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [sym("+"), 1n, [sym("shr"), [sym("+"), sym("alen"), sym("clen")], 4n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                [sym("cp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("ct")], 2n], 16n]],
                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                [
                  sym("ok"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1d_aes256_gcm_siv_run",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n],
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2n], 16n],
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2n], 16n],
                    sym("alen"),
                    sym("cp"),
                    sym("clen"),
                    sym("op"),
                    [sym("+"), sym("cp"), sym("clen")],
                    1n
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("ok"), 1n], [sym("ret"), sym("out")], [sym("ret"), [null]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Core SecretSlot header, allocator spinlock, per-slot seqlock write helpers, and lazy table allocator. */
// local
function xaAirRtW1dSslotCore(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_hdr",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline")],
      [sym("ret"), [sym("val->i64"), [sym("data"), "rt_d_sslot_hdr"]]]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_lock",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("wasm32"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]]],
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
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_unlock",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("wasm32"), [sym("ret")]],
        [
          sym("portable"),
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]], 0n, 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_slot_wlock",
      [[sym("sp"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("wasm32"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let"),
              [[sym("s"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 112n]]],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("s"), 1n], 0n],
                [
                  sym("let-mv"),
                  [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                  [sym("cas"), sym("i64"), sym("sp"), 112n, sym("s"), [sym("+"), sym("s"), 1n]],
                  [sym("if"), sym("ok"), [sym("ret"), sym("s")]]
                ]
              ]
            ],
            [sym("spin-hint")]
          ],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_slot_wunlock",
      [[sym("sp"), sym("ptr")], [sym("s"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("wasm32"), [sym("ret")]],
        [sym("portable"), [sym("store-rel"), sym("i64"), sym("sp"), 112n, [sym("+"), sym("s"), 2n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_table",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
          [sym("tbl"), sym("i64"), [sym("load"), sym("i64"), sym("hdr"), 8n]]
        ],
        [sym("if"), [sym("!="), sym("tbl"), 0n], [sym("ret"), sym("tbl")]],
        [
          sym("let"),
          [[sym("m"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", 524288n]]],
          [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
          [sym("call"), "rt_pal_madvise", sym("m"), 524288n, 16n],
          [sym("call"), "rt_pal_madvise", sym("m"), 524288n, 18n],
          [sym("store"), sym("i64"), sym("hdr"), 16n, 1n],
          [sym("store"), sym("i64"), sym("hdr"), 24n, 0n],
          [sym("store-rel"), sym("i64"), sym("hdr"), 8n, sym("m")],
          [sym("ret"), sym("m")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_alloc_copy",
      [[sym("src"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_w1d_sslot_lock"],
      [
        sym("let*"),
        [
          [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
          [sym("tbl"), sym("i64"), [sym("call"), "rt_w1d_sslot_table"]],
          [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("hdr"), 24n]],
          [sym("k"), sym("i64"), 0n],
          [sym("h"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("tbl"), 0n],
          [
            sym("while"),
            [sym("<"), sym("k"), 4096n],
            [
              sym("let*"),
              [
                [sym("idx"), sym("i64"), [sym("and"), [sym("+"), sym("cur"), sym("k")], 4095n]],
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7n]]]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0n], 0n],
                [
                  sym("let"),
                  [[sym("seq"), sym("i64"), [sym("call"), "rt_w1d_sslot_slot_wlock", sym("sp")]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], 0n],
                    [
                      sym("let"),
                      [[sym("g"), sym("i64"), [sym("load"), sym("i64"), sym("hdr"), 16n]]],
                      [sym("store"), sym("i64"), sym("hdr"), 16n, [sym("+"), sym("g"), 1n]],
                      [sym("store"), sym("i64"), sym("hdr"), 24n, [sym("and"), [sym("+"), sym("idx"), 1n], 4095n]],
                      [sym("store"), sym("i64"), sym("sp"), 8n, sym("n")],
                      [sym("memcpy"), [sym("ptr+"), sym("sp"), 16n], [sym("i64->ptr"), sym("src")], sym("n")],
                      [sym("store-rel"), sym("i64"), sym("sp"), 0n, sym("g")],
                      [sym("call-void"), "rt_w1d_sslot_slot_wunlock", sym("sp"), sym("seq")],
                      [sym("set!"), sym("h"), [sym("or"), [sym("shl"), sym("g"), 12n], sym("idx")]],
                      [sym("set!"), sym("k"), 4096n]
                    ],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_w1d_sslot_slot_wunlock", sym("sp"), sym("seq")],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ]
                  ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_w1d_sslot_unlock"],
        [sym("ret"), sym("h")]
      ]
    ]
  ];
}

/** Lock-free seqlock SecretSlot readers (`rt_w1d_sslot_meta_len`, `rt_w1d_sslot_read`) with zero atomic writes. */
// local
function xaAirRtW1dSslotRead(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_meta_len",
      [[sym("h"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("h"), 0n], [sym("ret"), -1n]],
      [
        sym("let"),
        [
          [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095n]],
          [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym(">="), sym("idx"), 4096n], [sym("<="), sym("gen"), 0n]],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [
            [
              sym("tbl"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]], 8n]
            ]
          ],
          [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), -1n]],
          [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7n]]]]],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("gen")],
                  [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]]],
                    [
                      sym("if"),
                      [sym("and"), [sym(">="), sym("n"), 1n], [sym("<="), sym("n"), 96n]],
                      [sym("ret"), sym("n")]
                    ]
                  ]
                ],
                [sym("ret"), -1n]
              ],
              [
                sym("portable"),
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
                    0n
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("gen")],
                    [
                      sym("let"),
                      [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]]],
                      [
                        sym("if"),
                        [sym("and"), [sym(">="), sym("ln"), 1n], [sym("<="), sym("ln"), 96n]],
                        [sym("ret"), sym("ln")]
                      ]
                    ]
                  ],
                  [
                    sym("while"),
                    [sym("=="), 1n, 1n],
                    [
                      sym("let"),
                      [[sym("s1"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 112n]]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("s1"), 1n], 0n],
                        [sym("progn"), [sym("spin-hint")], [sym("continue")]]
                      ],
                      [
                        sym("let"),
                        [[sym("n"), sym("i64"), -1n]],
                        [
                          sym("if"),
                          [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("gen")],
                          [
                            sym("let"),
                            [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]]],
                            [
                              sym("if"),
                              [sym("and"), [sym(">="), sym("ln"), 1n], [sym("<="), sym("ln"), 96n]],
                              [sym("set!"), sym("n"), sym("ln")]
                            ]
                          ]
                        ],
                        [sym("impl"), [sym("x86-64"), [sym("progn")]], [sym("portable"), [sym("fence")]]],
                        [
                          sym("if"),
                          [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 112n], sym("s1")],
                          [sym("ret"), sym("n")]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), -1n]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_read",
      [[sym("h"), sym("i64")], [sym("dst"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("h"), 0n], [sym("ret"), -1n]],
      [
        sym("let"),
        [
          [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095n]],
          [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym(">="), sym("idx"), 4096n], [sym("<="), sym("gen"), 0n]],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [
            [
              sym("tbl"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]], 8n]
            ]
          ],
          [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), -1n]],
          [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7n]]]]],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("gen")],
                  [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]]],
                    [
                      sym("if"),
                      [sym("and"), [sym(">="), sym("n"), 1n], [sym("<="), sym("n"), 96n]],
                      [
                        sym("progn"),
                        [sym("memcpy"), sym("dst"), [sym("ptr+"), sym("sp"), 16n], sym("n")],
                        [sym("ret"), sym("n")]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), -1n]
              ],
              [
                sym("portable"),
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
                    0n
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("gen")],
                    [
                      sym("let"),
                      [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]]],
                      [
                        sym("if"),
                        [sym("and"), [sym(">="), sym("ln"), 1n], [sym("<="), sym("ln"), 96n]],
                        [
                          sym("progn"),
                          [sym("memcpy"), sym("dst"), [sym("ptr+"), sym("sp"), 16n], sym("ln")],
                          [sym("ret"), sym("ln")]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("while"),
                    [sym("=="), 1n, 1n],
                    [
                      sym("let"),
                      [[sym("s1"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 112n]]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("s1"), 1n], 0n],
                        [sym("progn"), [sym("spin-hint")], [sym("continue")]]
                      ],
                      [
                        sym("let"),
                        [[sym("n"), sym("i64"), -1n]],
                        [
                          sym("if"),
                          [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("gen")],
                          [
                            sym("let"),
                            [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]]],
                            [
                              sym("if"),
                              [sym("and"), [sym(">="), sym("ln"), 1n], [sym("<="), sym("ln"), 96n]],
                              [
                                sym("progn"),
                                [sym("memcpy"), sym("dst"), [sym("ptr+"), sym("sp"), 16n], sym("ln")],
                                [sym("set!"), sym("n"), sym("ln")]
                              ]
                            ]
                          ]
                        ],
                        [sym("impl"), [sym("x86-64"), [sym("progn")]], [sym("portable"), [sym("fence")]]],
                        [
                          sym("if"),
                          [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 112n], sym("s1")],
                          [sym("ret"), sym("n")]
                        ],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("dst"), 96n]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), -1n]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_borrow",
      [[sym("h"), sym("i64")], [sym("want"), sym("i64")], [sym("kbuf"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("h"), 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]], 8n]
          ],
          [sym("mc"), sym("i64"), 0n]
        ],
        [
          sym("impl"),
          [sym("wasm32"), [sym("progn")]],
          [
            sym("portable"),
            [
              sym("set!"),
              sym("mc"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("mc"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("!="), sym("tbl"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("sp"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 4095n], 7n]]]
                  ],
                  [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12n]]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">"), sym("gen"), 0n],
                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("gen")],
                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 8n], sym("want")]
                  ],
                  [sym("ret"), [sym("+"), [sym("ptr->i64"), sym("sp")], 16n]]
                ]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")], sym("want")],
        [sym("ret"), [sym("ptr->i64"), sym("kbuf")]]
      ],
      [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n],
      [sym("ret"), 0n]
    ]
  ];
}

/** Raw-pointer HMAC helper for SecretSlot SHA-256/384/512 (isolated shard for Phase 0 function caps). */
// local
function xaAirRtW1dSslotHmacCore(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_hmac_raw",
      [
        [sym("alg"), sym("i64")],
        [sym("kp"), sym("i64")],
        [sym("klen"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("mlen"), sym("i64")],
        [sym("op"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), sym("alg"), 1n],
        [
          sym("progn"),
          [sym("call-void"), "rt_hmac_sha256_raw", sym("kp"), sym("klen"), sym("mp"), sym("mlen"), sym("op")],
          [sym("ret"), 32n]
        ]
      ],
      [
        sym("let"),
        [
          [sym("olen"), sym("i64"), [sym("if"), [sym("=="), sym("alg"), 2n], 48n, 64n]],
          [sym("kblk"), sym("ptr"), [sym("alloca"), 128n]],
          [sym("ipad"), sym("ptr"), [sym("alloca"), 128n]],
          [sym("opad"), sym("ptr"), [sym("alloca"), 128n]],
          [sym("inner"), sym("ptr"), [sym("alloca"), 64n]],
          [sym("obuf"), sym("ptr"), [sym("alloca"), 192n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("memset"), sym("kblk"), [sym("trunc"), sym("i8"), 0n], 128n],
        [
          sym("if"),
          [sym(">"), sym("klen"), 128n],
          [
            sym("call-void"),
            "rt_w1d_sha512_raw",
            sym("kp"),
            sym("klen"),
            [sym("ptr->i64"), sym("kblk")],
            sym("olen")
          ],
          [sym("memcpy"), sym("kblk"), [sym("i64->ptr"), sym("kp")], sym("klen")]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 128n],
          [
            sym("let"),
            [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("kblk"), sym("i")]]]],
            [
              sym("store"),
              sym("i8"),
              sym("ipad"),
              sym("i"),
              [sym("trunc"), sym("i8"), [sym("xor"), sym("b"), 54n]]
            ],
            [
              sym("store"),
              sym("i8"),
              sym("opad"),
              sym("i"),
              [sym("trunc"), sym("i8"), [sym("xor"), sym("b"), 92n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("let*"),
          [
            [sym("ilen"), sym("i64"), [sym("+"), 128n, sym("mlen")]],
            [
              sym("ibuf"),
              sym("i64"),
              [
                sym("if"),
                [sym("<="), sym("ilen"), 512n],
                [sym("ptr->i64"), [sym("alloca"), 512n]],
                [sym("call"), "rt_pal_mmap_anon", [sym("and"), [sym("+"), sym("ilen"), 4095n], -4096n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("ibuf"), 0n], [sym("u>"), sym("ibuf"), -4096n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kblk"), 128n],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ipad"), 128n],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("opad"), 128n],
              [sym("ret"), 0n]
            ]
          ],
          [sym("memcpy"), [sym("i64->ptr"), sym("ibuf")], sym("ipad"), 128n],
          [
            sym("if"),
            [sym(">"), sym("mlen"), 0n],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("ibuf"), 128n]],
              [sym("i64->ptr"), sym("mp")],
              sym("mlen")
            ]
          ],
          [
            sym("call-void"),
            "rt_w1d_sha512_raw",
            sym("ibuf"),
            sym("ilen"),
            [sym("ptr->i64"), sym("inner")],
            sym("olen")
          ],
          [
            sym("call-void"),
            "rt_w1d_aead_zero_buf",
            [sym("i64->ptr"), sym("ibuf")],
            [sym("and"), [sym("+"), sym("ilen"), 7n], -8n]
          ],
          [
            sym("if"),
            [sym(">"), sym("ilen"), 512n],
            [sym("call"), "rt_pal_munmap", sym("ibuf"), [sym("and"), [sym("+"), sym("ilen"), 4095n], -4096n]]
          ]
        ],
        [sym("memcpy"), sym("obuf"), sym("opad"), 128n],
        [sym("memcpy"), [sym("ptr+"), sym("obuf"), 128n], sym("inner"), sym("olen")],
        [
          sym("call-void"),
          "rt_w1d_sha512_raw",
          [sym("ptr->i64"), sym("obuf")],
          [sym("+"), 128n, sym("olen")],
          sym("op"),
          sym("olen")
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kblk"), 128n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ipad"), 128n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("opad"), 128n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("inner"), 64n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 192n],
        [sym("ret"), sym("olen")]
      ]
    ]
  ];
}

// local
function xaAirRtW1dSslotBuiltins(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_secret_slot_from_bytes",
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
          [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("n"), 1n], [sym(">"), sym("n"), 96n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("h"),
                sym("i64"),
                [sym("call"), "rt_w1d_sslot_alloc_copy", [sym("+"), [sym("-"), sym("ws"), 2n], 16n], sym("n")]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("h"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                [sym("ret"), [null]]
              ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_from_ffi",
      [[sym("pv"), sym("val")], [sym("nv"), sym("val")]],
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
          [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
          [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("p"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<"), sym("n"), 1n], [sym(">"), sym("n"), 96n]],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
            [sym("ret"), [null]]
          ]
        ],
        [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
        [
          sym("let"),
          [[sym("h"), sym("i64"), [sym("call"), "rt_w1d_sslot_alloc_copy", sym("p"), sym("n")]]],
          [
            sym("if"),
            [sym("=="), sym("h"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_random",
      [[sym("nv"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [
        sym("let"),
        [[sym("wn"), sym("i64"), [sym("val->i64"), sym("nv")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wn"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3n]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("n"), 1n], [sym(">"), sym("n"), 96n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [[sym("buf"), sym("ptr"), [sym("alloca"), 96n]], [sym("off"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("off"), sym("n")],
              [
                sym("let"),
                [
                  [
                    sym("got"),
                    sym("i64"),
                    [
                      sym("sys"),
                      sym("getrandom"),
                      [sym("+"), [sym("ptr->i64"), sym("buf")], sym("off")],
                      [sym("-"), sym("n"), sym("off")],
                      0n
                    ]
                  ]
                ],
                [sym("if"), [sym("=="), sym("got"), -4n], [sym("continue")]],
                [
                  sym("if"),
                  [sym("<="), sym("got"), 0n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 96n],
                    [sym("call-void"), "rt_w1s_io_err"],
                    [sym("ret"), [null]]
                  ]
                ],
                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("got")]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("h"),
                  sym("i64"),
                  [sym("call"), "rt_w1d_sslot_alloc_copy", [sym("ptr->i64"), sym("buf")], sym("n")]
                ]
              ],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 96n],
              [
                sym("if"),
                [sym("=="), sym("h"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3n]]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_len",
      [[sym("hv"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wh"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("call"), "rt_w1d_sslot_meta_len", [sym("sar"), sym("wh"), 3n]]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("n"), 1n], [sym(">"), sym("n"), 96n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("n"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_live_p",
      [[sym("hv"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wh"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym(">"), [sym("call"), "rt_w1d_sslot_meta_len", [sym("sar"), sym("wh"), 3n]], 0n],
          [sym("ret"), [sym("true")]],
          [sym("ret"), [null]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_slice",
      [[sym("hv"), sym("val")], [sym("offv"), sym("val")], [sym("nv"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("offv")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nv")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wh"), 7n], 0n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wo"), 7n], 0n],
              [sym("!="), [sym("and"), sym("wn"), 7n], 0n]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("off"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3n]],
            [sym("tmp"), sym("ptr"), [sym("alloca"), 96n]],
            [sym("sn"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("wh"), 3n], sym("tmp")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("sn"), 1n],
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [
                  sym("or"),
                  [sym("<"), sym("n"), 1n],
                  [
                    sym("or"),
                    [sym(">"), sym("off"), sym("sn")],
                    [sym(">"), sym("n"), [sym("-"), sym("sn"), sym("off")]]
                  ]
                ]
              ]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 96n],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("nh"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1d_sslot_alloc_copy",
                  [sym("+"), [sym("ptr->i64"), sym("tmp")], sym("off")],
                  sym("n")
                ]
              ]
            ],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 96n],
            [
              sym("if"),
              [sym("=="), sym("nh"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                [sym("ret"), [null]]
              ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("nh"), 3n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_concat",
      [[sym("h1v"), sym("val")], [sym("h2v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("w1"), sym("i64"), [sym("val->i64"), sym("h1v")]],
          [sym("w2"), sym("i64"), [sym("val->i64"), sym("h2v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w1"), 7n], 0n],
            [sym("!="), [sym("and"), sym("w2"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("b1"), sym("ptr"), [sym("alloca"), 96n]],
            [sym("b2"), sym("ptr"), [sym("alloca"), 96n]],
            [sym("n1"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("w1"), 3n], sym("b1")]],
            [sym("n2"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("w2"), 3n], sym("b2")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("n1"), 1n],
              [sym("or"), [sym("<"), sym("n2"), 1n], [sym(">"), [sym("+"), sym("n1"), sym("n2")], 96n]]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96n],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96n],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [sym("memcpy"), [sym("ptr+"), sym("b1"), sym("n1")], sym("b2"), sym("n2")],
          [
            sym("let"),
            [
              [
                sym("nh"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1d_sslot_alloc_copy",
                  [sym("ptr->i64"), sym("b1")],
                  [sym("+"), sym("n1"), sym("n2")]
                ]
              ]
            ],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96n],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96n],
            [
              sym("if"),
              [sym("=="), sym("nh"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                [sym("ret"), [null]]
              ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("nh"), 3n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_wipe",
      [[sym("hv"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wh"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3n]],
            [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095n]],
            [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12n]],
            [sym("wiped"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("and"), [sym(">"), sym("h"), 0n], [sym("<"), sym("idx"), 4096n], [sym(">"), sym("gen"), 0n]],
            [
              sym("let*"),
              [
                [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
                [sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 8n]]
              ],
              [
                sym("if"),
                [sym("!="), sym("tbl"), 0n],
                [
                  sym("let*"),
                  [
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7n]]]],
                    [sym("seq"), sym("i64"), [sym("call"), "rt_w1d_sslot_slot_wlock", sym("sp")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("gen")],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_w1d_aead_zero_buf", [sym("ptr+"), sym("sp"), 16n], 96n],
                      [sym("store-rel"), sym("i64"), sym("sp"), 8n, 0n],
                      [sym("store-rel"), sym("i64"), sym("sp"), 0n, 0n],
                      [sym("fence")],
                      [sym("set!"), sym("wiped"), 1n]
                    ]
                  ],
                  [sym("call-void"), "rt_w1d_sslot_slot_wunlock", sym("sp"), sym("seq")]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("ctbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 32n]],
                  [sym("smask"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 40n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("ctbl"), 0n], [sym("!="), sym("smask"), 0n]],
                  [
                    sym("let"),
                    [[sym("sh"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("<"), sym("sh"), 16n],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("smask"), [sym("shl"), 1n, sym("sh")]], 0n],
                        [
                          sym("let"),
                          [
                            [sym("sbase"), sym("i64"), [sym("+"), sym("ctbl"), [sym("shl"), sym("sh"), 15n]]],
                            [sym("k"), sym("i64"), 0n]
                          ],
                          [
                            sym("while"),
                            [sym("<"), sym("k"), 16n],
                            [
                              sym("let"),
                              [[sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sbase"), [sym("shl"), sym("k"), 11n]]]]],
                              [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("ep")],
                              [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), sym("ep"), 0n], sym("h")],
                                [
                                  sym("progn"),
                                  [sym("store-rel"), sym("i64"), sym("ep"), 0n, 0n],
                                  [sym("store-rel"), sym("i64"), sym("ep"), 16n, 0n],
                                  [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("ep"), 32n], 0n],
                                    [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("ep")]
                                  ]
                                ]
                              ],
                              [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("ep")]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("sh"), [sym("+"), sym("sh"), 1n]]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("wiped"), 1n], [sym("ret"), [sym("true")]], [sym("ret"), [null]]]
        ]
      ]
    ]
  ];
}

/** Per-entry lock/zero/shard helpers for the 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM/TLS1.3 cache. */
// local
function xaAirRtW1dSslotGcmSync(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_shard",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("wasm32"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("b"), sym("i64"), [sym("tc-load"), sym("base")]]],
            [
              sym("ret"),
              [sym("and"), [sym("+"), [sym("shr"), sym("b"), 14n], [sym("shr"), sym("b"), 18n]], 15n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_mark_shard",
      [[sym("sh"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
          [sym("bit"), sym("i64"), [sym("shl"), 1n, sym("sh")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("load-acq"), sym("i64"), sym("hdr"), 40n], sym("bit")], 0n],
          [sym("ret")]
        ],
        [
          sym("impl"),
          [
            sym("wasm32"),
            [
              sym("store"),
              sym("i64"),
              sym("hdr"),
              40n,
              [sym("or"), [sym("load"), sym("i64"), sym("hdr"), 40n], sym("bit")]
            ]
          ],
          [
            sym("portable"),
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 40n]]],
                [sym("if"), [sym("!="), [sym("and"), sym("cur"), sym("bit")], 0n], [sym("break")]],
                [
                  sym("let-mv"),
                  [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                  [sym("cas"), sym("i64"), sym("hdr"), 40n, sym("cur"), [sym("or"), sym("cur"), sym("bit")]],
                  [sym("if"), sym("ok"), [sym("progn"), [sym("fence")], [sym("break")]]]
                ]
              ],
              [sym("spin-hint")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_ent_lock",
      [[sym("e"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("wasm32"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
              0n
            ],
            [sym("ret")]
          ],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let-mv"),
              [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), sym("e"), 56n, 0n, 1n],
              [sym("if"), sym("ok"), [sym("break")]]
            ],
            [sym("spin-hint")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_ent_unlock",
      [[sym("e"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("wasm32"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
              0n
            ],
            [sym("ret")]
          ],
          [sym("store-rel"), sym("i64"), sym("e"), 56n, 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_ent_zero",
      [[sym("e"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_w1d_aead_zero_buf", sym("e"), 56n],
      [sym("call-void"), "rt_w1d_aead_zero_buf", [sym("ptr+"), sym("e"), 64n], 1984n],
      [sym("fence")]
    ]
  ];
}

/** Pre-expanded 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM cache table + release + exact byte-length wipe. */
// local
function xaAirRtW1dSslotGcmCache(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_gcm_has_cache",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("x86-64"), [sym("ret"), 1n]],
        [sym("aarch64"), [sym("ret"), 1n]],
        [sym("portable"), [sym("ret"), 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_zero_bytes",
      [[sym("p"), sym("ptr")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("n8"), sym("i64"), [sym("and"), sym("n"), -8n]],
          [sym("base"), sym("i64"), [sym("ptr->i64"), sym("p")]]
        ],
        [
          sym("if"),
          [sym(">"), sym("n8"), 0n],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("p"), sym("n8")]
        ],
        [
          sym("let"),
          [[sym("i"), sym("i64"), sym("n8")]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("store-rel"),
              sym("i8"),
              [sym("i64->ptr"), [sym("+"), sym("base"), sym("i")]],
              0n,
              [sym("trunc"), sym("i8"), 0n]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("fence")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_gcm_table",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
          [sym("ctbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 32n]]
        ],
        [sym("if"), [sym("!="), sym("ctbl"), 0n], [sym("ret"), sym("ctbl")]],
        [sym("call-void"), "rt_w1d_sslot_lock"],
        [
          sym("let"),
          [[sym("c2"), sym("i64"), [sym("load"), sym("i64"), sym("hdr"), 32n]]],
          [
            sym("if"),
            [sym("!="), sym("c2"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1d_sslot_unlock"], [sym("ret"), sym("c2")]]
          ],
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", 524288n]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
              [sym("progn"), [sym("call-void"), "rt_w1d_sslot_unlock"], [sym("ret"), 0n]]
            ],
            [sym("call"), "rt_pal_madvise", sym("m"), 524288n, 16n],
            [sym("call"), "rt_pal_madvise", sym("m"), 524288n, 18n],
            [sym("store-rel"), sym("i64"), sym("hdr"), 32n, sym("m")],
            [sym("call-void"), "rt_w1d_sslot_unlock"],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_gcm_release",
      [[sym("ep"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("ep"), 0n], [sym("ret")]],
      [
        sym("let"),
        [[sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]],
        [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
        [
          sym("let"),
          [[sym("u"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("e"), 32n], 1n]]],
          [sym("store"), sym("i64"), sym("e"), 32n, sym("u")],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), sym("e"), 0n], 0n],
            [sym("if"), [sym("=="), sym("u"), 0n], [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]],
            [sym("if"), [sym("=="), sym("mode"), 1n], [sym("store-rel"), sym("i64"), sym("e"), 16n, 2n]]
          ]
        ],
        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
      ]
    ]
  ];
}

/** Sharded zero-global-lock AES-GCM cache acquisition (`rt_w1d_sslot_gcm_acquire`). */
// local
function xaAirRtW1dSslotGcmAcq(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_gcm_acquire",
      [
        [sym("h"), sym("i64")],
        [sym("alg"), sym("i64")],
        [sym("fl"), sym("i64")],
        [sym("kbuf"), sym("ptr")],
        [sym("info"), sym("ptr")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), sym("info"), 0n, 0n],
      [sym("store"), sym("i64"), sym("info"), 8n, 0n],
      [sym("if"), [sym("<="), sym("h"), 0n], [sym("ret"), -1n]],
      [
        sym("let*"),
        [
          [
            sym("wantk"),
            sym("i64"),
            [sym("if"), [sym("or"), [sym("=="), sym("alg"), 1n], [sym("=="), sym("alg"), 5n]], 16n, 32n]
          ],
          [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095n]],
          [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12n]],
          [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
          [sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 8n]],
          [sym("hasc"), sym("i64"), 0n]
        ],
        [
          sym("impl"),
          [sym("x86-64"), [sym("set!"), sym("hasc"), 1n]],
          [sym("aarch64"), [sym("if"), [sym("!="), sym("alg"), 5n], [sym("set!"), sym("hasc"), 1n]]],
          [sym("portable"), [sym("set!"), sym("hasc"), 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("gen"), 0n], [sym("=="), sym("tbl"), 0n]],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7n]]]]],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("hasc"), 0n], [sym("!="), [sym("and"), sym("fl"), 2n], 0n]],
            [
              sym("let*"),
              [
                [sym("c0"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 32n]],
                [
                  sym("ctbl"),
                  sym("i64"),
                  [sym("if"), [sym("!="), sym("c0"), 0n], sym("c0"), [sym("call"), "rt_w1d_sslot_gcm_table"]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("ctbl"), 0n],
                [
                  sym("let"),
                  [[sym("sh"), sym("i64"), 0n], [sym("st_p"), sym("i64"), 1n], [sym("k"), sym("i64"), 0n]],
                  [
                    sym("impl"),
                    [sym("wasm32"), [sym("progn")]],
                    [
                      sym("portable"),
                      [
                        sym("let"),
                        [[sym("b"), sym("i64"), [sym("tc-load"), sym("base")]]],
                        [
                          sym("set!"),
                          sym("sh"),
                          [sym("and"), [sym("+"), [sym("shr"), sym("b"), 14n], [sym("shr"), sym("b"), 18n]], 15n]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
                          0n
                        ],
                        [sym("set!"), sym("st_p"), 0n]
                      ]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("sbase"), sym("i64"), [sym("+"), sym("ctbl"), [sym("shl"), sym("sh"), 15n]]]],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), 4n],
                      [
                        sym("let*"),
                        [
                          [
                            sym("ep"),
                            sym("i64"),
                            [
                              sym("+"),
                              sym("sbase"),
                              [sym("shl"), [sym("and"), [sym("+"), [sym("+"), sym("h"), sym("alg")], sym("k")], 15n], 11n]
                            ]
                          ],
                          [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 0n], sym("h")],
                            [
                              sym("and"),
                              [sym("=="), [sym("load"), sym("i64"), sym("e"), 8n], sym("alg")],
                              [
                                sym("and"),
                                [sym("=="), [sym("load"), sym("i64"), sym("e"), 24n], sym("fl")],
                                [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 16n], 2n]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("!="), sym("st_p"), 0n],
                            [
                              sym("if"),
                              [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("gen")],
                              [
                                sym("progn"),
                                [sym("store"), sym("i64"), sym("info"), 0n, sym("ep")],
                                [sym("store"), sym("i64"), sym("info"), 8n, 2n],
                                [sym("ret"), sym("wantk")]
                              ],
                              [sym("ret"), -1n]
                            ],
                            [
                              sym("progn"),
                              [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                              [
                                sym("if"),
                                [
                                  sym("and"),
                                  [sym("=="), [sym("load"), sym("i64"), sym("e"), 0n], sym("h")],
                                  [
                                    sym("and"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("e"), 8n], sym("alg")],
                                    [
                                      sym("and"),
                                      [sym("=="), [sym("load"), sym("i64"), sym("e"), 24n], sym("fl")],
                                      [sym("=="), [sym("load"), sym("i64"), sym("e"), 16n], 2n]
                                    ]
                                  ]
                                ],
                                [
                                  sym("if"),
                                  [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0n], sym("gen")],
                                  [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("e"), 32n, [sym("+"), [sym("load"), sym("i64"), sym("e"), 32n], 1n]],
                                    [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                    [sym("store"), sym("i64"), sym("info"), 0n, sym("ep")],
                                    [sym("store"), sym("i64"), sym("info"), 8n, 2n],
                                    [sym("ret"), sym("wantk")]
                                  ],
                                  [sym("progn"), [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")], [sym("ret"), -1n]]
                                ]
                              ],
                              [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                            ]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("call"), "rt_w1d_sslot_meta_len", sym("h")], sym("wantk")],
                      [sym("ret"), -1n]
                    ],
                    [sym("call-void"), "rt_w1d_sslot_mark_shard", sym("sh")],
                    [sym("set!"), sym("k"), 0n],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), 4n],
                      [
                        sym("let*"),
                        [
                          [
                            sym("ep"),
                            sym("i64"),
                            [
                              sym("+"),
                              sym("sbase"),
                              [sym("shl"), [sym("and"), [sym("+"), [sym("+"), sym("h"), sym("alg")], sym("k")], 15n], 11n]
                            ]
                          ],
                          [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 32n], 0n],
                          [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                            [
                              sym("if"),
                              [sym("=="), [sym("load"), sym("i64"), sym("e"), 32n], 0n],
                              [
                                sym("let"),
                                [[sym("got"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")]]],
                                [
                                  sym("if"),
                                  [
                                    sym("and"),
                                    [sym("=="), sym("got"), sym("wantk")],
                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0n], sym("gen")]
                                  ],
                                  [
                                    sym("progn"),
                                    [
                                      sym("if"),
                                      [sym("!="), [sym("load"), sym("i64"), sym("e"), 16n], 0n],
                                      [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]
                                    ],
                                    [sym("store"), sym("i64"), sym("e"), 8n, sym("alg")],
                                    [sym("store"), sym("i64"), sym("e"), 24n, sym("fl")],
                                    [sym("store"), sym("i64"), sym("e"), 32n, 1n],
                                    [sym("store-rel"), sym("i64"), sym("e"), 16n, 1n],
                                    [sym("store-rel"), sym("i64"), sym("e"), 0n, sym("h")],
                                    [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                    [sym("store"), sym("i64"), sym("info"), 0n, sym("ep")],
                                    [sym("store"), sym("i64"), sym("info"), 8n, 1n],
                                    [sym("ret"), sym("wantk")]
                                  ],
                                  [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n],
                                    [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                    [sym("ret"), -1n]
                                  ]
                                ]
                              ]
                            ],
                            [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("got"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")]]],
            [
              sym("if"),
              [sym("=="), sym("got"), sym("wantk")],
              [sym("ret"), sym("wantk")],
              [sym("progn"), [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n], [sym("ret"), -1n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Shared zero-GC AEAD executor for SecretSlot (algs 1..4) and both str-returning and FBIP u8-vec-into entrypoints. */
// local
function xaAirRtW1dSslotAead(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_aead_exec",
      [
        [sym("alg"), sym("i64")],
        [sym("h"), sym("i64")],
        [sym("np"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("alen"), sym("i64")],
        [sym("ip"), sym("i64")],
        [sym("plen"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("tagp"), sym("i64")],
        [sym("isdec"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline")],
      [
        sym("let"),
        [[sym("kbuf"), sym("ptr"), [sym("alloca"), 96n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("alg"), 1n], [sym("=="), sym("alg"), 2n]],
          [
            sym("let*"),
            [
              [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
              [sym("info"), sym("ptr"), [sym("alloca"), 16n]],
              [
                sym("klen"),
                sym("i64"),
                [sym("call"), "rt_w1d_sslot_gcm_acquire", sym("h"), sym("alg"), sym("fl"), sym("kbuf"), sym("info")]
              ]
            ],
            [sym("if"), [sym("<"), sym("klen"), 0n], [sym("ret"), -1n]],
            [
              sym("let*"),
              [
                [sym("cep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]],
                [sym("cmode"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 8n]],
                [sym("ctx"), sym("ptr"), [sym("alloca"), 112n]]
              ],
              [sym("store"), sym("i64"), sym("ctx"), 0n, [sym("ptr->i64"), sym("kbuf")]],
              [sym("store"), sym("i64"), sym("ctx"), 8n, sym("np")],
              [sym("store"), sym("i64"), sym("ctx"), 16n, sym("ap")],
              [sym("store"), sym("i64"), sym("ctx"), 24n, sym("alen")],
              [sym("store"), sym("i64"), sym("ctx"), 32n, sym("ip")],
              [sym("store"), sym("i64"), sym("ctx"), 40n, sym("plen")],
              [sym("store"), sym("i64"), sym("ctx"), 48n, sym("op")],
              [sym("store"), sym("i64"), sym("ctx"), 56n, sym("tagp")],
              [sym("store"), sym("i64"), sym("ctx"), 64n, sym("isdec")],
              [sym("store"), sym("i64"), sym("ctx"), 72n, sym("fl")],
              [sym("store"), sym("i64"), sym("ctx"), 80n, 12n],
              [sym("store"), sym("i64"), sym("ctx"), 88n, sym("cep")],
              [sym("store"), sym("i64"), sym("ctx"), 96n, sym("cmode")],
              [sym("store"), sym("i64"), sym("ctx"), 104n, 0n],
              [
                sym("let"),
                [
                  [
                    sym("ok"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("fl"), 2n], 0n],
                      [
                        sym("if"),
                        [sym("=="), sym("alg"), 1n],
                        [sym("call"), "rt_aead_aes128_gcm_hw", [sym("ptr->i64"), sym("ctx")]],
                        [sym("call"), "rt_aead_aes256_gcm_hw", [sym("ptr->i64"), sym("ctx")]]
                      ],
                      [sym("call"), "rt_w1d_aes_gcm_sw", sym("ctx"), [sym("if"), [sym("=="), sym("alg"), 1n], 10n, 14n]]
                    ]
                  ],
                  [sym("mc"), sym("i64"), 0n]
                ],
                [
                  sym("impl"),
                  [sym("wasm32"), [sym("progn")]],
                  [
                    sym("portable"),
                    [
                      sym("set!"),
                      sym("mc"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("cep"), 0n],
                    [sym("or"), [sym("!="), sym("cmode"), 2n], [sym("!="), sym("mc"), 0n]]
                  ],
                  [sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("cmode"), 2n],
                  [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 32n]
                ],
                [sym("ret"), sym("ok")]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("kp"), sym("i64"), [sym("call"), "rt_w1d_sslot_borrow", sym("h"), 32n, sym("kbuf")]],
            [sym("ok"), sym("i64"), 0n]
          ],
          [sym("if"), [sym("=="), sym("kp"), 0n], [sym("ret"), -1n]],
          [
            sym("if"),
            [sym("=="), sym("alg"), 3n],
            [
              sym("let"),
              [[sym("otk"), sym("ptr"), [sym("alloca"), 64n]], [sym("tried"), sym("i64"), 0n]],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1d_aead_hw_flags"], 68n], 0n],
                [
                  sym("let"),
                  [[sym("ctx"), sym("ptr"), [sym("alloca"), 88n]]],
                  [sym("call-void"), "rt_w1d_cc_ctx_init", sym("ctx"), sym("kp"), sym("np"), sym("ap"), sym("alen")],
                  [
                    sym("set!"),
                    sym("ok"),
                    [sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("ip"), sym("plen"), sym("op"), sym("isdec")]
                  ],
                  [sym("set!"), sym("tried"), 1n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("tried"), 0n],
                [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0n, sym("otk")]
              ],
              [
                sym("if"),
                [sym("=="), sym("tried"), 0n],
                [
                  sym("if"),
                  [sym("=="), sym("isdec"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym(">"), sym("plen"), 0n],
                      [
                        sym("call-void"),
                        "rt_w1d_chacha20_xor_sw",
                        sym("kp"),
                        sym("np"),
                        1n,
                        sym("ip"),
                        sym("plen"),
                        sym("op")
                      ]
                    ],
                    [
                      sym("call-void"),
                      "rt_w1d_poly1305_aead",
                      sym("otk"),
                      sym("ap"),
                      sym("alen"),
                      sym("op"),
                      sym("plen"),
                      sym("tagp")
                    ],
                    [sym("set!"), sym("ok"), 1n]
                  ],
                  [
                    sym("let"),
                    [[sym("tag"), sym("ptr"), [sym("alloca"), 16n]]],
                    [
                      sym("call-void"),
                      "rt_w1d_poly1305_aead",
                      sym("otk"),
                      sym("ap"),
                      sym("alen"),
                      sym("ip"),
                      sym("plen"),
                      [sym("ptr->i64"), sym("tag")]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("call"), "rt_w1d_aead_tag_eq", [sym("ptr->i64"), sym("tag")], sym("tagp")], 1n],
                      [
                        sym("progn"),
                        [
                          sym("if"),
                          [sym(">"), sym("plen"), 0n],
                          [
                            sym("call-void"),
                            "rt_w1d_chacha20_xor_sw",
                            sym("kp"),
                            sym("np"),
                            1n,
                            sym("ip"),
                            sym("plen"),
                            sym("op")
                          ]
                        ],
                        [sym("set!"), sym("ok"), 1n]
                      ]
                    ],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("tried"), 0n],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64n]
              ]
            ],
            [
              sym("set!"),
              sym("ok"),
              [
                sym("call"),
                "rt_w1d_aes256_gcm_siv_run",
                sym("kp"),
                sym("np"),
                sym("ap"),
                sym("alen"),
                sym("ip"),
                sym("plen"),
                sym("op"),
                sym("tagp"),
                sym("isdec")
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("kp"), [sym("ptr->i64"), sym("kbuf")]],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 32n]
          ],
          [sym("ret"), sym("ok")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_aead_seal",
      [
        [sym("algv"), sym("val")],
        [sym("hv"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("pt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
          [sym("wp"), sym("i64"), [sym("val->i64"), sym("pt")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa0"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wh"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wn"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
              [sym("!="), [sym("and"), sym("wp"), 7n], 2n]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3n]],
            [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("alg"), 1n], [sym(">"), sym("alg"), 4n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2n]], 8n], 12n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("alen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]
              ],
              [
                sym("plen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2n]], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym(">"), sym("plen"), 68719476704n], [sym(">"), sym("alen"), 68719476736n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [sym("+"), 1n, [sym("shr"), [sym("+"), sym("alen"), sym("plen")], 4n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 16n]]],
                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1d_sslot_aead_exec",
                    sym("alg"),
                    sym("h"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2n], 16n],
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2n], 16n],
                    sym("alen"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("pt")], 2n], 16n],
                    sym("plen"),
                    sym("op"),
                    [sym("+"), sym("op"), sym("plen")],
                    0n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("rc"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_aead_open",
      [
        [sym("algv"), sym("val")],
        [sym("hv"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("ct"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("ct")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa0"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wh"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wn"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
              [sym("!="), [sym("and"), sym("wc"), 7n], 2n]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3n]],
            [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("alg"), 1n], [sym(">"), sym("alg"), 4n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2n]], 8n], 12n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("alen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]
              ],
              [
                sym("clen0"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2n]], 8n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("clen0"), 16n],
                [sym(">"), sym("alen"), 68719476736n],
                [sym(">"), [sym("-"), sym("clen0"), 16n], 68719476704n]
              ],
              [sym("ret"), [null]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [sym("+"), 1n, [sym("shr"), [sym("+"), sym("alen"), [sym("-"), sym("clen0"), 16n]], 4n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("clen"), sym("i64"), [sym("-"), sym("clen0"), 16n]],
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                [sym("cp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("ct")], 2n], 16n]],
                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1d_sslot_aead_exec",
                    sym("alg"),
                    sym("h"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2n], 16n],
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2n], 16n],
                    sym("alen"),
                    sym("cp"),
                    sym("clen"),
                    sym("op"),
                    [sym("+"), sym("cp"), sym("clen")],
                    1n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("rc"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("if"), [sym("=="), sym("rc"), 1n], [sym("ret"), sym("out")], [sym("ret"), [null]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Pure FBIP `!u8-vec` in-place AEAD builtins (`secret-slot-aead-seal-into` and `secret-slot-aead-open-into`). */
// local
function xaAirRtW1dSslotAeadInto(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_aead_into",
      [
        [sym("affine"), sym("i64")],
        [sym("isdec"), sym("i64")],
        [sym("dst"), sym("val")],
        [sym("algv"), sym("val")],
        [sym("hv"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("src"), sym("val")],
        [sym("slenv"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
          [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
          [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wsl"), sym("i64"), [sym("val->i64"), sym("slenv")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("sw"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5n], 248n], 248n],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), [sym("or"), sym("wa0"), sym("wh")], sym("wsl")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wn"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wa"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3n]],
            [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3n]],
            [sym("slen"), sym("i64"), [sym("sar"), sym("wsl"), 3n]],
            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
            [sym("srclen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]],
            [
              sym("alen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("alg"), 1n], [sym(">"), sym("alg"), 4n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2n]], 8n], 12n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("slen"), 0n], [sym(">"), sym("slen"), sym("srclen")]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("isdec"), 1n], [sym("<"), sym("slen"), 16n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [
              [
                sym("plen"),
                sym("i64"),
                [sym("if"), [sym("=="), sym("isdec"), 0n], sym("slen"), [sym("-"), sym("slen"), 16n]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym(">"), sym("plen"), 68719476704n], [sym(">"), sym("alen"), 68719476736n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("isdec"), 0n],
              [
                sym("if"),
                [sym(">"), [sym("+"), sym("plen"), 16n], sym("dlen")],
                [sym("tailcall"), "rt_prim_oob_val"]
              ],
              [sym("if"), [sym(">"), sym("plen"), sym("dlen")], [sym("tailcall"), "rt_prim_oob_val"]]
            ],
            [
              sym("let"),
              [
                [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                [sym("reuse"), sym("i64"), 0n],
                [sym("obj"), sym("i64"), 0n],
                [sym("dobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [
                    sym("or"),
                    [
                      sym("and"),
                      [sym("=="), [sym("tc-load"), sym("arena-base")], 0n],
                      [
                        sym("and"),
                        [sym("u>="), sym("dobj"), [sym("tc-load"), sym("nursery-start")]],
                        [sym("u<"), sym("dobj"), [sym("tc-load"), sym("nursery-end")]]
                      ]
                    ],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", sym("dobj")], 1n]
                  ]
                ],
                [sym("set!"), sym("reuse"), 1n]
              ],
              [
                sym("if"),
                [sym("=="), sym("sb"), 2n],
                [
                  sym("call-void"),
                  "rt_w1d_sb_charge",
                  [
                    sym("+"),
                    [sym("+"), 1n, [sym("shr"), [sym("+"), sym("alen"), sym("plen")], 4n]],
                    [
                      sym("if"),
                      [sym("=="), sym("reuse"), 0n],
                      [sym("shr"), [sym("and"), [sym("+"), sym("dlen"), 23n], -8n], 6n],
                      0n
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("reuse"), 1n],
                [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]],
                [
                  sym("let"),
                  [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23n], -8n]]],
                  [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
                  [
                    sym("let"),
                    [[sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]]],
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
                      [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dsrc")], 0n], -5n]
                    ]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]],
                  [sym("ip"), sym("i64"), [sym("+"), [sym("val->i64"), sym("src")], 11n]],
                  [sym("op"), sym("i64"), [sym("+"), [sym("val->i64"), sym("res")], 11n]],
                  [
                    sym("tagp"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("isdec"), 0n],
                      [sym("+"), sym("op"), sym("plen")],
                      [sym("+"), sym("ip"), sym("plen")]
                    ]
                  ],
                  [
                    sym("rc"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_w1d_sslot_aead_exec",
                      sym("alg"),
                      sym("h"),
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2n], 16n],
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2n], 16n],
                      sym("alen"),
                      sym("ip"),
                      sym("plen"),
                      sym("op"),
                      sym("tagp"),
                      sym("isdec")
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("rc"), 0n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [sym("if"), [sym("=="), sym("isdec"), 0n], [sym("ret"), sym("res")]],
                [sym("if"), [sym("=="), sym("rc"), 1n], [sym("ret"), sym("res")]],
                [
                  sym("if"),
                  [sym("and"), [sym(">"), sym("plen"), 0n], [sym("!="), sym("alg"), 3n]],
                  [sym("call-void"), "rt_w1d_sslot_zero_bytes", [sym("i64->ptr"), sym("op")], sym("plen")]
                ],
                [sym("ret"), [null]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_aead_seal_into",
      [
        [sym("dst"), sym("val")],
        [sym("alg"), sym("val")],
        [sym("h"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("src"), sym("val")],
        [sym("slen"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1d_sslot_aead_into",
        0n,
        0n,
        sym("dst"),
        sym("alg"),
        sym("h"),
        sym("nonce"),
        sym("aad"),
        sym("src"),
        sym("slen")
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_secret_slot_aead_seal_into",
      [
        [sym("dst"), sym("val")],
        [sym("alg"), sym("val")],
        [sym("h"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("src"), sym("val")],
        [sym("slen"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1d_sslot_aead_into",
        1n,
        0n,
        sym("dst"),
        sym("alg"),
        sym("h"),
        sym("nonce"),
        sym("aad"),
        sym("src"),
        sym("slen")
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_aead_open_into",
      [
        [sym("dst"), sym("val")],
        [sym("alg"), sym("val")],
        [sym("h"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("src"), sym("val")],
        [sym("slen"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1d_sslot_aead_into",
        0n,
        1n,
        sym("dst"),
        sym("alg"),
        sym("h"),
        sym("nonce"),
        sym("aad"),
        sym("src"),
        sym("slen")
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_secret_slot_aead_open_into",
      [
        [sym("dst"), sym("val")],
        [sym("alg"), sym("val")],
        [sym("h"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("src"), sym("val")],
        [sym("slen"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1d_sslot_aead_into",
        1n,
        1n,
        sym("dst"),
        sym("alg"),
        sym("h"),
        sym("nonce"),
        sym("aad"),
        sym("src"),
        sym("slen")
      ]
    ]
  ];
}

/** Cached RFC 8446 TLS 1.3 record key derivation and MADV_DONTDUMP cache acquisition helpers. */
// local
function xaAirRtW1dSslotTls13Core(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_tls13_kdf",
      [
        [sym("halg"), sym("i64")],
        [sym("sec"), sym("ptr")],
        [sym("hl"), sym("i64")],
        [sym("kl"), sym("i64")],
        [sym("kout"), sym("ptr")],
        [sym("ivout"), sym("ptr")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("mbuf"), sym("ptr"), [sym("alloca"), 16n]], [sym("obuf"), sym("ptr"), [sym("alloca"), 64n]]],
        [sym("store"), sym("i8"), sym("mbuf"), 0n, [sym("trunc"), sym("i8"), 0n]],
        [sym("store"), sym("i8"), sym("mbuf"), 1n, [sym("trunc"), sym("i8"), sym("kl")]],
        [sym("store"), sym("i8"), sym("mbuf"), 2n, [sym("trunc"), sym("i8"), 9n]],
        [sym("store"), sym("i8"), sym("mbuf"), 3n, [sym("trunc"), sym("i8"), 116n]],
        [sym("store"), sym("i8"), sym("mbuf"), 4n, [sym("trunc"), sym("i8"), 108n]],
        [sym("store"), sym("i8"), sym("mbuf"), 5n, [sym("trunc"), sym("i8"), 115n]],
        [sym("store"), sym("i8"), sym("mbuf"), 6n, [sym("trunc"), sym("i8"), 49n]],
        [sym("store"), sym("i8"), sym("mbuf"), 7n, [sym("trunc"), sym("i8"), 51n]],
        [sym("store"), sym("i8"), sym("mbuf"), 8n, [sym("trunc"), sym("i8"), 32n]],
        [sym("store"), sym("i8"), sym("mbuf"), 9n, [sym("trunc"), sym("i8"), 107n]],
        [sym("store"), sym("i8"), sym("mbuf"), 10n, [sym("trunc"), sym("i8"), 101n]],
        [sym("store"), sym("i8"), sym("mbuf"), 11n, [sym("trunc"), sym("i8"), 121n]],
        [sym("store"), sym("i8"), sym("mbuf"), 12n, [sym("trunc"), sym("i8"), 0n]],
        [sym("store"), sym("i8"), sym("mbuf"), 13n, [sym("trunc"), sym("i8"), 1n]],
        [
          sym("call"),
          "rt_w1d_sslot_hmac_raw",
          sym("halg"),
          [sym("ptr->i64"), sym("sec")],
          sym("hl"),
          [sym("ptr->i64"), sym("mbuf")],
          14n,
          [sym("ptr->i64"), sym("obuf")]
        ],
        [sym("memcpy"), sym("kout"), sym("obuf"), sym("kl")],
        [sym("store"), sym("i8"), sym("mbuf"), 1n, [sym("trunc"), sym("i8"), 12n]],
        [sym("store"), sym("i8"), sym("mbuf"), 2n, [sym("trunc"), sym("i8"), 8n]],
        [sym("store"), sym("i8"), sym("mbuf"), 9n, [sym("trunc"), sym("i8"), 105n]],
        [sym("store"), sym("i8"), sym("mbuf"), 10n, [sym("trunc"), sym("i8"), 118n]],
        [sym("store"), sym("i8"), sym("mbuf"), 11n, [sym("trunc"), sym("i8"), 0n]],
        [sym("store"), sym("i8"), sym("mbuf"), 12n, [sym("trunc"), sym("i8"), 1n]],
        [
          sym("call"),
          "rt_w1d_sslot_hmac_raw",
          sym("halg"),
          [sym("ptr->i64"), sym("sec")],
          sym("hl"),
          [sym("ptr->i64"), sym("mbuf")],
          13n,
          [sym("ptr->i64"), sym("obuf")]
        ],
        [sym("memcpy"), sym("ivout"), sym("obuf"), 12n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("mbuf"), 16n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 64n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sslot_tls13_acquire",
      [
        [sym("h"), sym("i64")],
        [sym("suite"), sym("i64")],
        [sym("dir"), sym("i64")],
        [sym("fl"), sym("i64")],
        [sym("sbuf"), sym("ptr")],
        [sym("ivout"), sym("ptr")],
        [sym("kbuf"), sym("ptr")],
        [sym("info"), sym("ptr")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), sym("info"), 0n, 0n],
      [sym("store"), sym("i64"), sym("info"), 8n, 0n],
      [
        sym("let*"),
        [
          [sym("hl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 2n], 48n, 32n]],
          [sym("wantp"), sym("i64"), [sym("shl"), sym("hl"), 1n]],
          [sym("kl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 1n], 16n, 32n]],
          [
            sym("calg"),
            sym("i64"),
            [sym("+"), [sym("if"), [sym("=="), sym("dir"), 0n], 10n, 20n], sym("suite")]
          ],
          [sym("soff"), sym("i64"), [sym("if"), [sym("=="), sym("dir"), 0n], 0n, sym("hl")]],
          [
            sym("gcm_hw"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("=="), sym("suite"), 1n], [sym("=="), sym("suite"), 2n]],
                [
                  sym("and"),
                  [sym("!="), [sym("call"), "rt_w1d_sslot_gcm_has_cache"], 0n],
                  [sym("!="), [sym("and"), sym("fl"), 2n], 0n]
                ]
              ],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_w1d_sslot_meta_len", sym("h")], sym("wantp")],
          [sym("ret"), -1n]
        ],
        [
          sym("let*"),
          [
            [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095n]],
            [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12n]],
            [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
            [sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 8n]]
          ],
          [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), -1n]],
          [
            sym("let"),
            [
              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7n]]]],
              [sym("ctbl"), sym("i64"), [sym("call"), "rt_w1d_sslot_gcm_table"]]
            ],
            [
              sym("if"),
              [sym("!="), sym("ctbl"), 0n],
              [
                sym("let*"),
                [
                  [sym("sh"), sym("i64"), [sym("call"), "rt_w1d_sslot_shard"]],
                  [sym("sbase"), sym("i64"), [sym("+"), sym("ctbl"), [sym("shl"), sym("sh"), 15n]]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), 4n],
                  [
                    sym("let*"),
                    [
                      [
                        sym("ep"),
                        sym("i64"),
                        [sym("+"), sym("sbase"), [sym("shl"), [sym("and"), [sym("+"), sym("h"), sym("k")], 15n], 11n]]
                      ],
                      [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 0n], sym("h")],
                        [
                          sym("and"),
                          [sym("=="), [sym("load"), sym("i64"), sym("e"), 8n], sym("calg")],
                          [
                            sym("and"),
                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 24n], sym("fl")],
                            [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 16n], 2n]
                          ]
                        ]
                      ],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 0n], sym("h")],
                            [
                              sym("and"),
                              [sym("=="), [sym("load"), sym("i64"), sym("e"), 8n], sym("calg")],
                              [
                                sym("and"),
                                [sym("=="), [sym("load"), sym("i64"), sym("e"), 24n], sym("fl")],
                                [sym("=="), [sym("load"), sym("i64"), sym("e"), 16n], 2n]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0n], sym("gen")],
                            [
                              sym("progn"),
                              [sym("store"), sym("i64"), sym("e"), 32n, [sym("+"), [sym("load"), sym("i64"), sym("e"), 32n], 1n]],
                              [sym("memcpy"), sym("ivout"), [sym("ptr+"), sym("e"), 40n], 12n],
                              [
                                sym("if"),
                                [sym("=="), sym("gcm_hw"), 0n],
                                [sym("memcpy"), sym("kbuf"), [sym("ptr+"), sym("e"), 64n], sym("kl")]
                              ],
                              [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                              [sym("store"), sym("i64"), sym("info"), 0n, sym("ep")],
                              [sym("store"), sym("i64"), sym("info"), 8n, 2n],
                              [sym("ret"), sym("hl")]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")], [sym("ret"), -1n]]
                          ]
                        ],
                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [sym("call-void"), "rt_w1d_sslot_mark_shard", sym("sh")],
                [
                  sym("let"),
                  [[sym("pass"), sym("i64"), 0n], [sym("full"), sym("ptr"), [sym("alloca"), 96n]]],
                  [
                    sym("while"),
                    [sym("<"), sym("pass"), 2n],
                    [sym("set!"), sym("k"), 0n],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), 4n],
                      [
                        sym("let*"),
                        [
                          [
                            sym("ep"),
                            sym("i64"),
                            [sym("+"), sym("sbase"), [sym("shl"), [sym("and"), [sym("+"), sym("h"), sym("k")], 15n], 11n]]
                          ],
                          [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]],
                          [sym("eh0"), sym("i64"), [sym("load-acq"), sym("i64"), sym("e"), 0n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 32n], 0n],
                            [
                              sym("or"),
                              [sym("!="), sym("pass"), 0n],
                              [sym("or"), [sym("=="), sym("eh0"), 0n], [sym("!="), sym("eh0"), sym("h")]]
                            ]
                          ],
                          [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                            [
                              sym("if"),
                              [sym("=="), [sym("load"), sym("i64"), sym("e"), 32n], 0n],
                              [
                                sym("let"),
                                [[sym("got"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("full")]]],
                                [
                                  sym("if"),
                                  [
                                    sym("and"),
                                    [sym("=="), sym("got"), sym("wantp")],
                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0n], sym("gen")]
                                  ],
                                  [
                                    sym("progn"),
                                    [
                                      sym("if"),
                                      [sym("!="), [sym("load"), sym("i64"), sym("e"), 16n], 0n],
                                      [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]
                                    ],
                                    [sym("store"), sym("i64"), sym("e"), 8n, sym("calg")],
                                    [sym("store"), sym("i64"), sym("e"), 24n, sym("fl")],
                                    [sym("store"), sym("i64"), sym("e"), 32n, 1n],
                                    [sym("store-rel"), sym("i64"), sym("e"), 16n, 1n],
                                    [sym("store-rel"), sym("i64"), sym("e"), 0n, sym("h")],
                                    [sym("memcpy"), sym("sbuf"), [sym("ptr+"), sym("full"), sym("soff")], sym("hl")],
                                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96n],
                                    [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                    [sym("store"), sym("i64"), sym("info"), 0n, sym("ep")],
                                    [sym("store"), sym("i64"), sym("info"), 8n, 1n],
                                    [sym("ret"), sym("hl")]
                                  ],
                                  [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96n],
                                    [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                    [sym("ret"), -1n]
                                  ]
                                ]
                              ]
                            ],
                            [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ],
                    [sym("set!"), sym("pass"), [sym("+"), sym("pass"), 1n]]
                  ]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("full"), sym("ptr"), [sym("alloca"), 96n]],
                [sym("got"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("full")]]
              ],
              [
                sym("if"),
                [sym("=="), sym("got"), sym("wantp")],
                [
                  sym("progn"),
                  [sym("memcpy"), sym("sbuf"), [sym("ptr+"), sym("full"), sym("soff")], sym("hl")],
                  [sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96n],
                  [sym("ret"), sym("hl")]
                ],
                [sym("progn"), [sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96n], [sym("ret"), -1n]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Cached RFC 8446 TLS 1.3 record AEAD executor and `secret-slot-tls13-{seal,open}` builtin entrypoints. */
// local
function xaAirRtW1dSslotTls13Ops(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sslot_tls13_exec",
      [
        [sym("suite"), sym("i64")],
        [sym("h"), sym("i64")],
        [sym("dir"), sym("i64")],
        [sym("seq"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("alen"), sym("i64")],
        [sym("ip"), sym("i64")],
        [sym("plen"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("tagp"), sym("i64")],
        [sym("isdec"), sym("i64")],
        [sym("tail_ict"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline")],
      [
        sym("let*"),
        [
          [sym("hl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 2n], 48n, 32n]],
          [sym("halg"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 2n], 2n, 1n]],
          [sym("kl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 1n], 16n, 32n]],
          [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
          [
            sym("gcm_hw"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("=="), sym("suite"), 1n], [sym("=="), sym("suite"), 2n]],
                [
                  sym("and"),
                  [sym("!="), [sym("call"), "rt_w1d_sslot_gcm_has_cache"], 0n],
                  [sym("!="), [sym("and"), sym("fl"), 2n], 0n]
                ]
              ],
              1n,
              0n
            ]
          ],
          [sym("sbuf"), sym("ptr"), [sym("alloca"), 48n]],
          [sym("ivbuf"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("kbuf"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("nonce"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("info"), sym("ptr"), [sym("alloca"), 16n]],
          [
            sym("rc"),
            sym("i64"),
            [
              sym("call"),
              "rt_w1d_sslot_tls13_acquire",
              sym("h"),
              sym("suite"),
              sym("dir"),
              sym("fl"),
              sym("sbuf"),
              sym("ivbuf"),
              sym("kbuf"),
              sym("info")
            ]
          ]
        ],
        [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), -1n]],
        [
          sym("let"),
          [
            [sym("cep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]],
            [sym("cmode"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 8n]],
            [sym("ok"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("!="), sym("cmode"), 2n],
            [
              sym("progn"),
              [
                sym("call-void"),
                "rt_w1d_sslot_tls13_kdf",
                sym("halg"),
                sym("sbuf"),
                sym("hl"),
                sym("kl"),
                sym("kbuf"),
                sym("ivbuf")
              ],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("sbuf"), 48n],
              [
                sym("if"),
                [sym("=="), sym("cmode"), 1n],
                [
                  sym("let"),
                  [[sym("ce"), sym("ptr"), [sym("i64->ptr"), sym("cep")]]],
                  [sym("memcpy"), [sym("ptr+"), sym("ce"), 40n], sym("ivbuf"), 12n],
                  [
                    sym("if"),
                    [sym("=="), sym("gcm_hw"), 0n],
                    [sym("memcpy"), [sym("ptr+"), sym("ce"), 64n], sym("kbuf"), sym("kl")]
                  ]
                ]
              ]
            ]
          ],
          [sym("store"), sym("i32"), sym("nonce"), 0n, [sym("load"), sym("i32"), sym("ivbuf"), 0n]],
          [
            sym("store"),
            sym("i32"),
            sym("nonce"),
            4n,
            [
              sym("trunc"),
              sym("i32"),
              [
                sym("xor"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ivbuf"), 4n]],
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("bswap32"), [sym("trunc"), sym("i32"), [sym("shr"), sym("seq"), 32n]]]
                ]
              ]
            ]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("nonce"),
            8n,
            [
              sym("trunc"),
              sym("i32"),
              [
                sym("xor"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ivbuf"), 8n]],
                [sym("zext"), sym("i64"), [sym("bswap32"), [sym("trunc"), sym("i32"), sym("seq")]]]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("e_ip"), sym("i64"), sym("ip")],
              [sym("e_plen"), sym("i64"), sym("plen")],
              [sym("e_tail"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("!="), sym("tail_ict"), 0n],
              [
                sym("if"),
                [sym("=="), sym("gcm_hw"), 1n],
                [sym("set!"), sym("e_tail"), sym("tail_ict")],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">"), sym("plen"), 0n],
                    [sym("memcpy"), [sym("i64->ptr"), sym("op")], [sym("i64->ptr"), sym("ip")], sym("plen")]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), [sym("+"), sym("op"), sym("plen")]],
                    0n,
                    [sym("trunc"), sym("i8"), [sym("and"), sym("tail_ict"), 255n]]
                  ],
                  [sym("set!"), sym("e_ip"), sym("op")],
                  [sym("set!"), sym("e_plen"), [sym("+"), sym("plen"), 1n]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("suite"), 1n], [sym("=="), sym("suite"), 2n]],
              [
                sym("let"),
                [[sym("ctx"), sym("ptr"), [sym("alloca"), 112n]]],
                [sym("store"), sym("i64"), sym("ctx"), 0n, [sym("ptr->i64"), sym("kbuf")]],
                [sym("store"), sym("i64"), sym("ctx"), 8n, [sym("ptr->i64"), sym("nonce")]],
                [sym("store"), sym("i64"), sym("ctx"), 16n, sym("ap")],
                [sym("store"), sym("i64"), sym("ctx"), 24n, sym("alen")],
                [sym("store"), sym("i64"), sym("ctx"), 32n, sym("e_ip")],
                [sym("store"), sym("i64"), sym("ctx"), 40n, sym("e_plen")],
                [sym("store"), sym("i64"), sym("ctx"), 48n, sym("op")],
                [sym("store"), sym("i64"), sym("ctx"), 56n, sym("tagp")],
                [sym("store"), sym("i64"), sym("ctx"), 64n, sym("isdec")],
                [sym("store"), sym("i64"), sym("ctx"), 72n, sym("fl")],
                [sym("store"), sym("i64"), sym("ctx"), 80n, 12n],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ctx"),
                  88n,
                  [sym("if"), [sym("=="), sym("gcm_hw"), 1n], sym("cep"), 0n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ctx"),
                  96n,
                  [sym("if"), [sym("=="), sym("gcm_hw"), 1n], sym("cmode"), 0n]
                ],
                [sym("store"), sym("i64"), sym("ctx"), 104n, sym("e_tail")],
                [
                  sym("set!"),
                  sym("ok"),
                  [
                    sym("call"),
                    "rt_w1d_aes_gcm_dispatch",
                    sym("ctx"),
                    [sym("if"), [sym("=="), sym("suite"), 1n], 10n, 14n]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("kp"), sym("i64"), [sym("ptr->i64"), sym("kbuf")]],
                  [sym("np"), sym("i64"), [sym("ptr->i64"), sym("nonce")]],
                  [sym("otk"), sym("ptr"), [sym("alloca"), 64n]],
                  [sym("tried"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl"), 68n], 0n],
                  [
                    sym("let"),
                    [[sym("ctx"), sym("ptr"), [sym("alloca"), 88n]]],
                    [sym("call-void"), "rt_w1d_cc_ctx_init", sym("ctx"), sym("kp"), sym("np"), sym("ap"), sym("alen")],
                    [
                      sym("set!"),
                      sym("ok"),
                      [sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("e_ip"), sym("e_plen"), sym("op"), sym("isdec")]
                    ],
                    [sym("set!"), sym("tried"), 1n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("tried"), 0n],
                  [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0n, sym("otk")]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("tried"), 0n],
                  [
                    sym("if"),
                    [sym("=="), sym("isdec"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym(">"), sym("e_plen"), 0n],
                        [
                          sym("call-void"),
                          "rt_w1d_chacha20_xor_sw",
                          sym("kp"),
                          sym("np"),
                          1n,
                          sym("e_ip"),
                          sym("e_plen"),
                          sym("op")
                        ]
                      ],
                      [
                        sym("call-void"),
                        "rt_w1d_poly1305_aead",
                        sym("otk"),
                        sym("ap"),
                        sym("alen"),
                        sym("op"),
                        sym("e_plen"),
                        sym("tagp")
                      ],
                      [sym("set!"), sym("ok"), 1n]
                    ],
                    [
                      sym("let"),
                      [[sym("tag"), sym("ptr"), [sym("alloca"), 16n]]],
                      [
                        sym("call-void"),
                        "rt_w1d_poly1305_aead",
                        sym("otk"),
                        sym("ap"),
                        sym("alen"),
                        sym("e_ip"),
                        sym("e_plen"),
                        [sym("ptr->i64"), sym("tag")]
                      ],
                      [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_w1d_aead_tag_eq", [sym("ptr->i64"), sym("tag")], sym("tagp")], 1n],
                        [
                          sym("progn"),
                          [
                            sym("if"),
                            [sym(">"), sym("e_plen"), 0n],
                            [
                              sym("call-void"),
                              "rt_w1d_chacha20_xor_sw",
                              sym("kp"),
                              sym("np"),
                              1n,
                              sym("e_ip"),
                              sym("e_plen"),
                              sym("op")
                            ]
                          ],
                          [sym("set!"), sym("ok"), 1n]
                        ]
                      ],
                      [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("tried"), 0n],
                  [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64n]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("cep"), 0n],
            [sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
          ],
          [
            sym("if"),
            [sym("or"), [sym("!="), sym("cmode"), 2n], [sym("=="), sym("gcm_hw"), 0n]],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 32n]
          ],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ivbuf"), 16n],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("nonce"), 16n],
          [sym("ret"), sym("ok")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_tls13_seal",
      [
        [sym("sv"), sym("val")],
        [sym("hv"), sym("val")],
        [sym("seqv"), sym("val")],
        [sym("ictv"), sym("val")],
        [sym("body"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wq"), sym("i64"), [sym("val->i64"), sym("seqv")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("ictv")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("body")]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("or"), sym("ws"), sym("wh")], [sym("or"), sym("wq"), sym("wi")]], 7n],
            0n
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wb"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("suite"), sym("i64"), [sym("sar"), sym("ws"), 3n]],
            [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3n]],
            [sym("seq"), sym("i64"), [sym("sar"), sym("wq"), 3n]],
            [sym("ict"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
            [
              sym("plen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("suite"), 1n],
              [sym(">"), sym("suite"), 3n],
              [sym("<"), sym("seq"), 0n],
              [sym("<"), sym("ict"), 0n],
              [sym(">"), sym("ict"), 255n],
              [sym(">"), sym("plen"), 16384n]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("+"), 1n, [sym("shr"), [sym("+"), sym("plen"), 6n], 4n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 22n]]],
              [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("body")], 2n], 16n]],
              [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
              [sym("wlen"), sym("i64"), [sym("+"), sym("plen"), 17n]]
            ],
            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op")], 0n, [sym("trunc"), sym("i8"), 23n]],
            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op")], 1n, [sym("trunc"), sym("i8"), 3n]],
            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op")], 2n, [sym("trunc"), sym("i8"), 3n]],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("op")],
              3n,
              [sym("trunc"), sym("i8"), [sym("shr"), sym("wlen"), 8n]]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("op")],
              4n,
              [sym("trunc"), sym("i8"), [sym("and"), sym("wlen"), 255n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1d_sslot_tls13_exec",
                    sym("suite"),
                    sym("h"),
                    0n,
                    sym("seq"),
                    sym("op"),
                    5n,
                    sym("bp"),
                    sym("plen"),
                    [sym("+"), sym("op"), 5n],
                    [sym("+"), sym("op"), [sym("+"), 6n, sym("plen")]],
                    0n,
                    [sym("+"), 256n, sym("ict")]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("rc"), 1n],
                [
                  sym("progn"),
                  [
                    sym("call-void"),
                    "rt_w1d_sslot_zero_bytes",
                    [sym("i64->ptr"), sym("op")],
                    [sym("+"), sym("plen"), 22n]
                  ],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_tls13_open",
      [
        [sym("sv"), sym("val")],
        [sym("hv"), sym("val")],
        [sym("seqv"), sym("val")],
        [sym("rec"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("sv")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wq"), sym("i64"), [sym("val->i64"), sym("seqv")]],
          [sym("wr"), sym("i64"), [sym("val->i64"), sym("rec")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), [sym("or"), sym("ws"), sym("wh")], sym("wq")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wr"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("suite"), sym("i64"), [sym("sar"), sym("ws"), 3n]],
            [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3n]],
            [sym("seq"), sym("i64"), [sym("sar"), sym("wq"), 3n]],
            [
              sym("rlen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wr"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("suite"), 1n], [sym(">"), sym("suite"), 3n], [sym("<"), sym("seq"), 0n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("rlen"), 22n], [sym(">"), sym("rlen"), 16645n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [[sym("clen"), sym("i64"), [sym("-"), sym("rlen"), 21n]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [sym("+"), 1n, [sym("shr"), [sym("+"), 5n, sym("clen")], 4n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                [sym("rp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("rec")], 2n], 16n]],
                [sym("rpp"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                [sym("b0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 0n]]],
                [sym("b1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 1n]]],
                [sym("b2"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 2n]]],
                [
                  sym("wlen"),
                  sym("i64"),
                  [
                    sym("or"),
                    [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 3n]], 8n],
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rpp"), 4n]]
                  ]
                ],
                [
                  sym("hbad"),
                  sym("i64"),
                  [
                    sym("or"),
                    [sym("or"), [sym("xor"), sym("b0"), 23n], [sym("xor"), sym("b1"), 3n]],
                    [sym("or"), [sym("xor"), sym("b2"), 3n], [sym("xor"), sym("wlen"), [sym("-"), sym("rlen"), 5n]]]
                  ]
                ],
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1d_sslot_tls13_exec",
                    sym("suite"),
                    sym("h"),
                    1n,
                    sym("seq"),
                    sym("rp"),
                    5n,
                    [sym("+"), sym("rp"), 5n],
                    sym("clen"),
                    sym("op"),
                    [sym("+"), sym("rp"), [sym("+"), 5n, sym("clen")]],
                    1n,
                    0n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("rc"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("rc"), 1n], [sym("=="), sym("hbad"), 0n]],
                [
                  sym("let"),
                  [[sym("i"), sym("i64"), [sym("-"), sym("clen"), 1n]]],
                  [
                    sym("while"),
                    [
                      sym("and"),
                      [sym(">="), sym("i"), 0n],
                      [
                        sym("=="),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("op"), sym("i")]], 0n]
                        ],
                        0n
                      ]
                    ],
                    [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("i"), 0n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_w1d_sslot_zero_bytes", [sym("i64->ptr"), sym("op")], sym("clen")],
                      [sym("tailcall"), "rt_b_cons", [sym("fix-word"), 0n], [sym("data"), "rt_d_empty"]]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("ict"),
                          sym("i64"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("op"), sym("i")]], 0n]
                          ]
                        ],
                        [sym("j"), sym("i64"), sym("i")]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("j"), sym("clen")],
                        [
                          sym("store"),
                          sym("i8"),
                          [sym("i64->ptr"), [sym("+"), sym("op"), sym("j")]],
                          0n,
                          [sym("trunc"), sym("i8"), 0n]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("i"), 0n],
                        [
                          sym("tailcall"),
                          "rt_b_cons",
                          [sym("fix-word"), [sym("shl"), sym("ict"), 3n]],
                          [sym("data"), "rt_d_empty"]
                        ],
                        [
                          sym("progn"),
                          [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
                            8n,
                            sym("i")
                          ],
                          [sym("tailcall"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("ict"), 3n]], sym("out")]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("clen"), 0n],
                [sym("call-void"), "rt_w1d_sslot_zero_bytes", [sym("i64->ptr"), sym("op")], sym("clen")]
              ],
              [sym("ret"), [null]]
            ]
          ]
        ]
      ]
    ]
  ];
}

// local
function xaAirRtW1dSslotKdf(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_secret_slot_hmac_into",
      [[sym("algv"), sym("val")], [sym("hv"), sym("val")], [sym("msg"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa0"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wh"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3n]],
            [
              sym("mlen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("alg"), 1n], [sym(">"), sym("alg"), 3n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("mlen"), 6n]]]
          ],
          [
            sym("let*"),
            [
              [sym("kbuf"), sym("ptr"), [sym("alloca"), 96n]],
              [sym("obuf"), sym("ptr"), [sym("alloca"), 64n]],
              [
                sym("klen"),
                sym("i64"),
                [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("wh"), 3n], sym("kbuf")]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("klen"), 1n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("olen"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w1d_sslot_hmac_raw",
                    sym("alg"),
                    [sym("ptr->i64"), sym("kbuf")],
                    sym("klen"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("msg")], 2n], 16n],
                    sym("mlen"),
                    [sym("ptr->i64"), sym("obuf")]
                  ]
                ],
                [
                  sym("nh"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym(">"), sym("olen"), 0n],
                    [sym("call"), "rt_w1d_sslot_alloc_copy", [sym("ptr->i64"), sym("obuf")], sym("olen")],
                    0n
                  ]
                ]
              ],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 64n],
              [
                sym("if"),
                [sym("=="), sym("nh"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("nh"), 3n]]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_hkdf_expand",
      [
        [sym("algv"), sym("val")],
        [sym("hv"), sym("val")],
        [sym("info"), sym("val")],
        [sym("olenv"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("info")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("olenv")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa0"), 7n], 0n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wh"), 7n], 0n],
              [sym("!="), [sym("and"), sym("wo"), 7n], 0n]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3n]],
            [sym("olen"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [
              sym("ilen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wi"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("alg"), 1n],
              [sym(">"), sym("alg"), 3n],
              [sym("<"), sym("olen"), 1n],
              [sym(">"), sym("olen"), 96n],
              [sym(">"), sym("ilen"), 400n]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", 16n]
          ],
          [
            sym("let*"),
            [
              [sym("kbuf"), sym("ptr"), [sym("alloca"), 96n]],
              [
                sym("klen"),
                sym("i64"),
                [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("wh"), 3n], sym("kbuf")]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("klen"), 1n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("hlen"),
                  sym("i64"),
                  [sym("if"), [sym("=="), sym("alg"), 1n], 32n, [sym("if"), [sym("=="), sym("alg"), 2n], 48n, 64n]]
                ],
                [sym("tprev"), sym("ptr"), [sym("alloca"), 64n]],
                [sym("mbuf"), sym("ptr"), [sym("alloca"), 512n]],
                [sym("okm"), sym("ptr"), [sym("alloca"), 128n]],
                [sym("pos"), sym("i64"), 0n],
                [sym("ctr"), sym("i64"), 1n]
              ],
              [
                sym("while"),
                [sym("<"), sym("pos"), sym("olen")],
                [
                  sym("let"),
                  [[sym("ml"), sym("i64"), 0n]],
                  [
                    sym("if"),
                    [sym(">"), sym("ctr"), 1n],
                    [
                      sym("progn"),
                      [sym("memcpy"), sym("mbuf"), sym("tprev"), sym("hlen")],
                      [sym("set!"), sym("ml"), sym("hlen")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("ilen"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("memcpy"),
                        [sym("ptr+"), sym("mbuf"), sym("ml")],
                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("info")], 2n], 16n]],
                        sym("ilen")
                      ],
                      [sym("set!"), sym("ml"), [sym("+"), sym("ml"), sym("ilen")]]
                    ]
                  ],
                  [sym("store"), sym("i8"), sym("mbuf"), sym("ml"), [sym("trunc"), sym("i8"), sym("ctr")]],
                  [sym("set!"), sym("ml"), [sym("+"), sym("ml"), 1n]],
                  [
                    sym("call"),
                    "rt_w1d_sslot_hmac_raw",
                    sym("alg"),
                    [sym("ptr->i64"), sym("kbuf")],
                    sym("klen"),
                    [sym("ptr->i64"), sym("mbuf")],
                    sym("ml"),
                    [sym("ptr->i64"), sym("tprev")]
                  ],
                  [
                    sym("let"),
                    [[sym("take"), sym("i64"), [sym("-"), sym("olen"), sym("pos")]]],
                    [sym("if"), [sym(">"), sym("take"), sym("hlen")], [sym("set!"), sym("take"), sym("hlen")]],
                    [sym("memcpy"), [sym("ptr+"), sym("okm"), sym("pos")], sym("tprev"), sym("take")],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("take")]]
                  ],
                  [sym("set!"), sym("ctr"), [sym("+"), sym("ctr"), 1n]]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("nh"),
                    sym("i64"),
                    [sym("call"), "rt_w1d_sslot_alloc_copy", [sym("ptr->i64"), sym("okm")], sym("olen")]
                  ]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tprev"), 64n],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("mbuf"), 512n],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("okm"), 128n],
                [
                  sym("if"),
                  [sym("=="), sym("nh"), 0n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("nh"), 3n]]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_hkdf_iv12",
      [[sym("algv"), sym("val")], [sym("hv"), sym("val")], [sym("info"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wa0"), sym("i64"), [sym("val->i64"), sym("algv")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("info")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa0"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wh"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("alg"), sym("i64"), [sym("sar"), sym("wa0"), 3n]],
            [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3n]],
            [
              sym("ilen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wi"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("alg"), 1n], [sym(">"), sym("alg"), 3n], [sym(">"), sym("ilen"), 400n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", 8n]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 12n]],
              [sym("kbuf"), sym("ptr"), [sym("alloca"), 96n]],
              [sym("mbuf"), sym("ptr"), [sym("alloca"), 448n]],
              [sym("obuf"), sym("ptr"), [sym("alloca"), 64n]],
              [sym("klen"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")]]
            ],
            [
              sym("if"),
              [sym("<"), sym("klen"), 1n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("ilen"), 0n],
              [
                sym("memcpy"),
                sym("mbuf"),
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("info")], 2n], 16n]],
                sym("ilen")
              ]
            ],
            [sym("store"), sym("i8"), sym("mbuf"), sym("ilen"), [sym("trunc"), sym("i8"), 1n]],
            [
              sym("call"),
              "rt_w1d_sslot_hmac_raw",
              sym("alg"),
              [sym("ptr->i64"), sym("kbuf")],
              sym("klen"),
              [sym("ptr->i64"), sym("mbuf")],
              [sym("+"), sym("ilen"), 1n],
              [sym("ptr->i64"), sym("obuf")]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
              sym("obuf"),
              12n
            ],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("mbuf"), 448n],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 64n],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_aes128_ecb",
      [[sym("hv"), sym("val")], [sym("blk"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("blk")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wh"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wb"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n], 16n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", 4n]
        ],
        [
          sym("let*"),
          [
            [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3n]],
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 16n]],
            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
            [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("blk")], 2n], 16n]],
            [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
            [sym("kbuf"), sym("ptr"), [sym("alloca"), 96n]],
            [sym("info"), sym("ptr"), [sym("alloca"), 16n]],
            [sym("c5"), sym("i64"), 0n]
          ],
          [
            sym("impl"),
            [sym("x86-64"), [sym("set!"), sym("c5"), 1n]],
            [sym("portable"), [sym("set!"), sym("c5"), 0n]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), [sym("and"), sym("fl"), 2n], 0n], [sym("!="), sym("c5"), 0n]],
            [
              sym("let"),
              [
                [
                  sym("klen"),
                  sym("i64"),
                  [sym("call"), "rt_w1d_sslot_gcm_acquire", sym("h"), 5n, sym("fl"), sym("kbuf"), sym("info")]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("klen"), 16n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96n],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("cep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0n]],
                  [sym("cmode"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 8n]],
                  [sym("ctx"), sym("ptr"), [sym("alloca"), 40n]],
                  [sym("mc"), sym("i64"), 0n]
                ],
                [sym("store"), sym("i64"), sym("ctx"), 0n, [sym("ptr->i64"), sym("kbuf")]],
                [sym("store"), sym("i64"), sym("ctx"), 8n, sym("bp")],
                [sym("store"), sym("i64"), sym("ctx"), 16n, sym("op")],
                [sym("store"), sym("i64"), sym("ctx"), 24n, sym("cep")],
                [sym("store"), sym("i64"), sym("ctx"), 32n, sym("cmode")],
                [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ctx")]],
                [
                  sym("impl"),
                  [sym("wasm32"), [sym("progn")]],
                  [
                    sym("portable"),
                    [
                      sym("set!"),
                      sym("mc"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("cep"), 0n],
                    [sym("or"), [sym("!="), sym("cmode"), 2n], [sym("!="), sym("mc"), 0n]]
                  ],
                  [sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("cmode"), 2n],
                  [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 16n]
                ],
                [sym("ret"), sym("out")]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("kp"), sym("i64"), [sym("call"), "rt_w1d_sslot_borrow", sym("h"), 16n, sym("kbuf")]]],
            [
              sym("if"),
              [sym("=="), sym("kp"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("fl"), 2n], 0n],
              [
                sym("let"),
                [[sym("ctx"), sym("ptr"), [sym("alloca"), 40n]]],
                [sym("store"), sym("i64"), sym("ctx"), 0n, sym("kp")],
                [sym("store"), sym("i64"), sym("ctx"), 8n, sym("bp")],
                [sym("store"), sym("i64"), sym("ctx"), 16n, sym("op")],
                [sym("store"), sym("i64"), sym("ctx"), 24n, 0n],
                [sym("store"), sym("i64"), sym("ctx"), 32n, 0n],
                [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ctx")]]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1d_aes_ecb_enc_sw_run", sym("kp"), 10n, sym("bp"), sym("op")],
                [sym("call-void"), "rt_w1d_aes_scrub_stack"]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("kp"), [sym("ptr->i64"), sym("kbuf")]],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 16n]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_secret_slot_ct_eq",
      [[sym("h1v"), sym("val")], [sym("h2v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("w1"), sym("i64"), [sym("val->i64"), sym("h1v")]],
          [sym("w2"), sym("i64"), [sym("val->i64"), sym("h2v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w1"), 7n], 0n],
            [sym("!="), [sym("and"), sym("w2"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("b1"), sym("ptr"), [sym("alloca"), 96n]],
            [sym("b2"), sym("ptr"), [sym("alloca"), 96n]],
            [sym("n1"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("w1"), 3n], sym("b1")]],
            [sym("n2"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", [sym("sar"), sym("w2"), 3n], sym("b2")]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("n1"), 0n], [sym("<"), sym("n2"), 0n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96n],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96n],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [[sym("diff"), sym("i64"), [sym("xor"), sym("n1"), sym("n2")]], [sym("i"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym("=="), sym("n1"), sym("n2")],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("n1")],
                [
                  sym("set!"),
                  sym("diff"),
                  [
                    sym("or"),
                    sym("diff"),
                    [
                      sym("xor"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b1"), sym("i")]],
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b2"), sym("i")]]
                    ]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96n],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96n],
            [sym("if"), [sym("=="), sym("diff"), 0n], [sym("ret"), [sym("true")]], [sym("ret"), [null]]]
          ]
        ]
      ]
    ]
  ];
}

/** AVX-512VL Keccak-f[1600] dispatch helpers (kept here to preserve the file-size cap on `xa_air_rt_w1_data_aead.aln`). */
// local
function xaAirRtW1dKeccakAvx512(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_keccak_p_hw",
      [[sym("stp"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_pqc_hw_flags"]],
          [sym("rcp"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_keccak_rc"]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("fl"), 8n], 0n],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_keccak1x_avx512", sym("stp"), sym("rcp")], 1n],
            [sym("ret"), 1n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("fl"), 4n], 0n],
          [sym("ret"), [sym("call"), "rt_keccak1x_hw", sym("stp"), sym("rcp")]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_keccak_absorb_hw",
      [
        [sym("stp"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("rate"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<"), sym("n"), sym("rate")],
          [sym("=="), [sym("and"), [sym("call"), "rt_w1d_pqc_hw_flags"], 8n], 0n]
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [[sym("nblk"), sym("i64"), [sym("udiv"), sym("n"), sym("rate")]]],
        [
          sym("if"),
          [
            sym("=="),
            [
              sym("call"),
              "rt_keccak1x_absorb_avx512",
              sym("stp"),
              sym("mp"),
              sym("nblk"),
              sym("rate"),
              [sym("val->i64"), [sym("data"), "rt_d_keccak_rc"]]
            ],
            1n
          ],
          [sym("ret"), [sym("*"), sym("nblk"), sym("rate")]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p256_comb",
      [[sym("sb"), sym("i64")], [sym("tp"), sym("i64")], [sym("kp"), sym("i64")], [sym("hw"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("k"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
          [sym("k0"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 0n]],
          [sym("k1"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 8n]],
          [sym("k2"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 16n]],
          [sym("k3"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 24n]],
          [sym("k4"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 32n]],
          [sym("w0"), sym("i64"), [sym("or"), sym("k0"), [sym("shl"), sym("k1"), 52n]]],
          [sym("w1"), sym("i64"), [sym("or"), [sym("shr"), sym("k1"), 12n], [sym("shl"), sym("k2"), 40n]]],
          [sym("w2"), sym("i64"), [sym("or"), [sym("shr"), sym("k2"), 24n], [sym("shl"), sym("k3"), 28n]]],
          [sym("w3"), sym("i64"), [sym("or"), [sym("shr"), sym("k3"), 36n], [sym("shl"), sym("k4"), 16n]]],
          [sym("u"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("z0"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("ny"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("z0i"), sym("i64"), [sym("ptr->i64"), sym("z0")]],
          [sym("nyi"), sym("i64"), [sym("ptr->i64"), sym("ny")]]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("u"),
          0n,
          [sym("or"), [sym("shr"), sym("w0"), 1n], [sym("shl"), sym("w1"), 63n]]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("u"),
          8n,
          [sym("or"), [sym("shr"), sym("w1"), 1n], [sym("shl"), sym("w2"), 63n]]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("u"),
          16n,
          [sym("or"), [sym("shr"), sym("w2"), 1n], [sym("shl"), sym("w3"), 63n]]
        ],
        [sym("store"), sym("i64"), sym("u"), 24n, [sym("shr"), sym("w3"), 1n]],
        [sym("memset"), sym("z0"), 0n, 32n],
        [
          sym("let*"),
          [
            [sym("v0"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("u"), 0n], 15n]],
            [sym("neg0"), sym("i64"), [sym("xor"), [sym("shr"), sym("v0"), 3n], 1n]],
            [sym("idx0"), sym("i64"), [sym("and"), [sym("xor"), sym("v0"), [sym("-"), 0n, sym("neg0")]], 7n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("hw"), 0n],
            [sym("call-void"), "rt_ecc_lookup_hw", sym("sb"), sym("tp"), 2n, 8n, sym("idx0")],
            [sym("call-void"), "rt_w1d_ecc_lookup", sym("sb"), sym("tp"), 8n, 8n, sym("idx0")]
          ],
          [
            sym("if"),
            [sym("!="), sym("hw"), 0n],
            [sym("call-void"), "rt_p256_sub_hw", sym("nyi"), sym("z0i"), [sym("+"), sym("sb"), 32n]],
            [sym("call-void"), "rt_w1d_ecc_sub", sym("nyi"), sym("z0i"), [sym("+"), sym("sb"), 32n], 1n]
          ],
          [
            sym("call-void"),
            "rt_w1d_ecc_cmov",
            [sym("+"), sym("sb"), 32n],
            sym("nyi"),
            4n,
            [sym("-"), 0n, sym("neg0")]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("sb"), 64n]],
            [sym("i64->ptr"), [sym("+"), sym("sb"), 672n]],
            32n
          ]
        ],
        [
          sym("let"),
          [[sym("j"), sym("i64"), 1n]],
          [
            sym("while"),
            [sym("<"), sym("j"), 63n],
            [
              sym("let*"),
              [
                [
                  sym("wj"),
                  sym("i64"),
                  [sym("load"), sym("i64"), sym("u"), [sym("shl"), [sym("shr"), sym("j"), 4n], 3n]]
                ],
                [
                  sym("vj"),
                  sym("i64"),
                  [sym("and"), [sym("shr"), sym("wj"), [sym("shl"), [sym("and"), sym("j"), 15n], 2n]], 15n]
                ],
                [sym("neg"), sym("i64"), [sym("xor"), [sym("shr"), sym("vj"), 3n], 1n]],
                [sym("idx"), sym("i64"), [sym("and"), [sym("xor"), sym("vj"), [sym("-"), 0n, sym("neg")]], 7n]],
                [sym("tj"), sym("i64"), [sym("+"), sym("tp"), [sym("shl"), sym("j"), 9n]]]
              ],
              [
                sym("if"),
                [sym("!="), sym("hw"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_ecc_lookup_hw", [sym("+"), sym("sb"), 96n], sym("tj"), 2n, 8n, sym("idx")],
                  [
                    sym("call-void"),
                    "rt_p256_madd_hw",
                    sym("sb"),
                    [sym("+"), sym("sb"), 96n],
                    sym("neg"),
                    [sym("+"), sym("sb"), 320n]
                  ]
                ],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1d_ecc_lookup", [sym("+"), sym("sb"), 96n], sym("tj"), 8n, 8n, sym("idx")],
                  [
                    sym("call-void"),
                    "rt_w1d_ecc_p256_madd_sw",
                    sym("sb"),
                    [sym("+"), sym("sb"), 96n],
                    sym("neg"),
                    [sym("+"), sym("sb"), 320n]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("idx63"),
              sym("i64"),
              [sym("and"), [sym("shr"), [sym("load"), sym("i64"), sym("u"), 24n], 60n], 7n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("hw"), 0n],
            [
              sym("call-void"),
              "rt_ecc_lookup_hw",
              [sym("+"), sym("sb"), 192n],
              [sym("+"), sym("tp"), 32256n],
              2n,
              8n,
              sym("idx63")
            ],
            [
              sym("call-void"),
              "rt_w1d_ecc_lookup",
              [sym("+"), sym("sb"), 192n],
              [sym("+"), sym("tp"), 32256n],
              8n,
              8n,
              sym("idx63")
            ]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("sb"), 256n]],
            [sym("i64->ptr"), [sym("+"), sym("sb"), 672n]],
            32n
          ]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("u"), 32n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ny"), 32n]
      ]
    ]
  ];
}

/** Portable fallback stubs for the seven x86-64 SIMD leaves (return -1 / 0 -> callers take AVX2/A64/SW paths). */
export function xaAirRtW1dSimdX64Stubs(): unknown {
  return [
    [
      sym("routine"),
      "rt_aead_chacha20_avx512",
      [[sym("ctx"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), -1n]
    ],
    [
      sym("routine"),
      "rt_sha512_blocks_avx512",
      [[sym("st"), sym("i64")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")], [sym("kp"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_aead_aes256_gcm_siv_hw",
      [[sym("ctx"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), -1n]
    ],
    [
      sym("routine"),
      "rt_keccak1x_avx512",
      [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_keccak1x_absorb_avx512",
      [
        [sym("stp"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("nblk"), sym("i64")],
        [sym("rate"), sym("i64")],
        [sym("rcp"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_argon2_fill_block_avx512",
      [
        [sym("dstp"), sym("i64")],
        [sym("prevp"), sym("i64")],
        [sym("refp"), sym("i64")],
        [sym("xorp"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_argon2_fill_block_avx2",
      [
        [sym("dstp"), sym("i64")],
        [sym("prevp"), sym("i64")],
        [sym("refp"), sym("i64")],
        [sym("xorp"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 0n]
    ]
  ];
}

/** R2 ext-bytes core resolver, predicate, constructors, and scalar/word accessors. */
// local
function xaAirRtW1dExtBytesCore(): unknown {
  return [
    [
      sym("routine"),
      "rt_ext_bytes_resolve",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0n, 0n]]
        ],
        [
          sym("let*"),
          [
            [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]],
            [sym("sub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("op"), 0n], 248n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("sub"), 64n],
            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0n, 0n]]
          ],
          [
            sym("let"),
            [
              [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
              [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]],
              [sym("blen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("bk"), 7n],
              [sym("ret"), [sym("+"), [sym("+"), [sym("-"), sym("bk"), 2n], 16n], sym("bo")], sym("blen")]
            ],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                  [sym("ret"), 0n, 0n]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("let"),
                  [
                    [sym("oid"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 40n]],
                    [sym("tc_oid"), sym("i64"), [sym("tc-load"), sym("ext-bytes-owner-id")]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("oid"), sym("tc_oid")],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_wrong_thr"]],
                      [sym("ret"), 0n, 0n]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("sg"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 32n]],
                      [sym("sidx"), sym("i64"), [sym("and"), sym("sg"), 4095n]],
                      [sym("egen"), sym("i64"), [sym("shr"), sym("sg"), 12n]],
                      [sym("tptr"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                      [sym("tcap"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-cap")]]
                    ],
                    [
                      sym("if"),
                      [sym("or"), [sym("=="), sym("tptr"), 0n], [sym("u>="), sym("sidx"), sym("tcap")]],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                        [sym("ret"), 0n, 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("!="),
                        [
                          sym("load"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6n]]],
                          0n
                        ],
                        [sym("or"), [sym("shl"), sym("egen"), 8n], 1n]
                      ],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                        [sym("ret"), 0n, 0n]
                      ]
                    ],
                    [sym("ret"), sym("bo"), sym("blen")]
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
      "rt_ext_bytes_p",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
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
              64n
            ]
          ],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]],
          [sym("ret"), [null]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_from_str",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("sw"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), sym("slen"), 1073741824n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_len_max"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 48n]],
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
            ],
            [sym("store"), sym("i64"), sym("pp"), 0n, 12352n],
            [sym("store"), sym("i64"), sym("pp"), 8n, 7n],
            [sym("store"), sym("i64"), sym("pp"), 16n, 0n],
            [sym("store"), sym("i64"), sym("pp"), 24n, sym("slen")],
            [sym("store"), sym("i64"), sym("pp"), 32n, 0n],
            [sym("store"), sym("i64"), sym("pp"), 40n, 0n],
            [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), 8n], [sym("val->i64"), sym("s")]],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
        [sym("call"), "rt_ext_bytes_resolve", sym("v")],
        [sym("ret"), [sym("i64->val"), [sym("shl"), sym("blen"), 3n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_u8_at",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [[sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("blen"), 1n],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 1n]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("ret"),
              [
                sym("i64->val"),
                [
                  sym("shl"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0n]
                  ],
                  3n
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_u16_at",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [[sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("blen"), 2n],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 2n]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("ret"),
              [
                sym("i64->val"),
                [
                  sym("shl"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0n]
                  ],
                  3n
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_u32_at",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [[sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("blen"), 4n],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 4n]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("ret"),
              [
                sym("i64->val"),
                [
                  sym("shl"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0n]
                  ],
                  3n
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_i64_at",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [[sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("blen"), 8n],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 8n]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [
                [
                  sym("raw"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0n]
                ]
              ],
              [sym("tailcall"), "rt_w1d_i64_to_val", sym("raw")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_u64_at",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [[sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("blen"), 8n],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 8n]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [
                [
                  sym("raw"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("u<"), sym("raw"), 1152921504606846976n],
                [sym("ret"), [sym("i64->val"), [sym("shl"), sym("raw"), 3n]]]
              ],
              [sym("tailcall"), "rt_w1d_u64_to_val", sym("raw")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** R2 ext-bytes slice, materialize, crc32c, comparison, and !ffi wrap leaves. */
// local
function xaAirRtW1dExtBytesOps(): unknown {
  return [
    [
      sym("routine"),
      "rt_ext_bytes_slice",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("n_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("nw"), sym("i64"), [sym("val->i64"), sym("n_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
            [sym("!="), [sym("and"), sym("nw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("n"), sym("i64"), [sym("sar"), sym("nw"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("n"), 0n],
                [sym("u>"), sym("n"), sym("blen")],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("n")]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("let*"),
              [
                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 48n]],
                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]],
                [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8n]],
                [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 16n]],
                [sym("sg"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 32n]],
                [sym("oid"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 40n]]
              ],
              [sym("store"), sym("i64"), sym("pp"), 0n, 12352n],
              [sym("store"), sym("i64"), sym("pp"), 8n, 7n],
              [sym("store"), sym("i64"), sym("pp"), 16n, [sym("+"), sym("bo"), sym("off")]],
              [sym("store"), sym("i64"), sym("pp"), 24n, sym("n")],
              [sym("store"), sym("i64"), sym("pp"), 32n, sym("sg")],
              [sym("store"), sym("i64"), sym("pp"), 40n, sym("oid")],
              [
                sym("if"),
                [sym("!="), sym("bk"), 7n],
                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), 8n], sym("bk")]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_to_str",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("n_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("nw"), sym("i64"), [sym("val->i64"), sym("n_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
            [sym("!="), [sym("and"), sym("nw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("n"), sym("i64"), [sym("sar"), sym("nw"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("n"), 0n],
                [sym("u>"), sym("n"), sym("blen")],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("n")]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 12n], 1n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("n"), 0n],
              [
                sym("ret"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]], 0n]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("n")]],
                [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]],
                [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8n]],
                [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 16n]],
                [
                  sym("src"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("bk"), 7n],
                    [sym("+"), sym("bo"), sym("off")],
                    [sym("+"), [sym("+"), [sym("-"), sym("bk"), 2n], 16n], [sym("+"), sym("bo"), sym("off")]]
                  ]
                ]
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                [sym("i64->ptr"), sym("src")],
                sym("n")
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_crc32c",
      [
        [sym("seed_v"), sym("val")],
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("n_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("sw"), sym("i64"), [sym("val->i64"), sym("seed_v")]],
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("nw"), sym("i64"), [sym("val->i64"), sym("n_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("sw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
            [sym("!="), [sym("and"), sym("nw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("n"), sym("i64"), [sym("sar"), sym("nw"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("n"), 0n],
                [sym("u>"), sym("n"), sym("blen")],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("n")]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 12n], 1n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("c"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_crc32c_raw",
                    [sym("and"), [sym("sar"), sym("sw"), 3n], 4294967295n],
                    [sym("+"), sym("base"), sym("off")],
                    sym("n")
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), [sym("shl"), [sym("and"), sym("c"), 4294967295n], 3n]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** R2 ext-bytes comparison and !ffi wrap leaves. */
// local
function xaAirRtW1dExtBytesOpsB(): unknown {
  return [
    [
      sym("routine"),
      "rt_ext_bytes_eq",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("aw"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("bw"), sym("i64"), [sym("val->i64"), sym("b")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("aw"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("aw"), 5n]], 0n], 248n],
              64n
            ],
            [sym("!="), [sym("and"), sym("bw"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("bw"), 5n]], 0n], 248n],
              64n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("ba"), sym("i64")], [sym("la"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("a")],
          [
            sym("let-mv"),
            [[sym("bb"), sym("i64")], [sym("lb"), sym("i64")]],
            [sym("call"), "rt_ext_bytes_resolve", sym("b")],
            [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), [null]]],
            [
              sym("if"),
              [sym("=="), sym("la"), 0n],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("la"), 12n], 1n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_eq_bytes_raw", sym("ba"), sym("la"), sym("bb"), sym("lb")], 0n],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]],
              [sym("ret"), [null]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_eq_str_at",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("sw"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [
                sym("slen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2n]], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("off"), 0n],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>"), sym("off"), sym("blen")],
                [sym("u>"), sym("slen"), [sym("-"), sym("blen"), sym("off")]]
              ],
              [sym("ret"), [null]]
            ],
            [
              sym("if"),
              [sym("=="), sym("slen"), 0n],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("slen"), 12n], 1n]]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("call"),
                  "rt_w1d_eq_bytes_raw",
                  [sym("+"), sym("base"), sym("off")],
                  sym("slen"),
                  [sym("+"), [sym("-"), sym("sw"), 2n], 16n],
                  sym("slen")
                ],
                0n
              ],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]],
              [sym("ret"), [null]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_cmp_str_range",
      [
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("n_v"), sym("val")],
        [sym("key"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("nw"), sym("i64"), [sym("val->i64"), sym("n_v")]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("key")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
            [sym("!="), [sym("and"), sym("nw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("kw"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("n"), sym("i64"), [sym("sar"), sym("nw"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("n"), 0n],
                [sym("u>"), sym("n"), sym("blen")],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("n")]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("let*"),
              [
                [
                  sym("klen"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("kw"), 2n]], 8n]
                ],
                [sym("mlen"), sym("i64"), [sym("if"), [sym("<"), sym("n"), sym("klen")], sym("n"), sym("klen")]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("mlen"), 12n], 1n]]
              ],
              [
                sym("let"),
                [
                  [sym("p1"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]]],
                  [
                    sym("p2"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n]]
                  ],
                  [sym("i"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("mlen")],
                  [
                    sym("let"),
                    [
                      [
                        sym("b1"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("p1"), sym("i"), 1n, 0n]]
                      ],
                      [
                        sym("b2"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("p2"), sym("i"), 1n, 0n]]
                      ]
                    ],
                    [sym("if"), [sym("<"), sym("b1"), sym("b2")], [sym("ret"), [sym("i64->val"), -8n]]],
                    [sym("if"), [sym(">"), sym("b1"), sym("b2")], [sym("ret"), [sym("i64->val"), 8n]]]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("if"), [sym("<"), sym("n"), sym("klen")], [sym("ret"), [sym("i64->val"), -8n]]],
                [sym("if"), [sym(">"), sym("n"), sym("klen")], [sym("ret"), [sym("i64->val"), 8n]]],
                [sym("ret"), [sym("i64->val"), 0n]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_ext_bytes_wrap",
      [[sym("tok_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_bad_thr"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [sym("tw"), sym("i64"), [sym("val->i64"), sym("tok_v")]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072n]], 0n], 0n]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_bad_thr"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("tw"), 7n], 0n],
              [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
            ],
            [
              sym("let*"),
              [
                [sym("tok"), sym("i64"), [sym("sar"), sym("tw"), 3n]],
                [sym("sidx"), sym("i64"), [sym("and"), sym("tok"), 4095n]],
                [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 12n]],
                [sym("oid"), sym("i64"), [sym("tc-load"), sym("ext-bytes-owner-id")]],
                [sym("tptr"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                [sym("tcap"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-cap")]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<="), sym("tok"), 0n],
                  [sym("=="), sym("gen"), 0n],
                  [sym("u>="), sym("gen"), 281474976710656n],
                  [sym("=="), sym("oid"), 0n],
                  [sym("=="), sym("tptr"), 0n],
                  [sym("u>="), sym("sidx"), sym("tcap")]
                ],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6n]]]]],
                [
                  sym("if"),
                  [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0n], [sym("or"), [sym("shl"), sym("gen"), 8n], 1n]],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("bptr"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]],
                    [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 48n]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                  ],
                  [sym("store"), sym("i64"), sym("pp"), 0n, 12352n],
                  [sym("store"), sym("i64"), sym("pp"), 8n, 7n],
                  [sym("store"), sym("i64"), sym("pp"), 16n, sym("bptr")],
                  [sym("store"), sym("i64"), sym("pp"), 24n, sym("mlen")],
                  [sym("store"), sym("i64"), sym("pp"), 32n, sym("tok")],
                  [sym("store"), sym("i64"), sym("pp"), 40n, sym("oid")],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** R2 sticky-gated deep transitive pre-scan (off-heap worklist + off-heap visited hash set, zero header writes). */
// local
function xaAirRtW1dExtBytesPrescan(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_eb_vis_add",
      [
        [sym("obj"), sym("i64")],
        [sym("vp_slot"), sym("i64")],
        [sym("vc_slot"), sym("i64")],
        [sym("vn_slot"), sym("i64")],
        [sym("vm_slot"), sym("i64")]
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
            sym("let*"),
            [
              [sym("vptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vp_slot")], 0n]],
              [sym("vcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vc_slot")], 0n]],
              [sym("vcnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vn_slot")], 0n]],
              [sym("mask"), sym("i64"), [sym("-"), sym("vcap"), 1n]],
              [
                sym("j"),
                sym("i64"),
                [
                  sym("and"),
                  [sym("shr"), [sym("*"), [sym("shr"), sym("obj"), 3n], -7046029254386353131n], 32n],
                  sym("mask")
                ]
              ],
              [sym("k"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("j"), 8n, 0n]]
            ],
            [
              sym("while"),
              [sym("and"), [sym("!="), sym("k"), 0n], [sym("!="), sym("k"), sym("obj")]],
              [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1n], sym("mask")]],
              [
                sym("set!"),
                sym("k"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("j"), 8n, 0n]
              ]
            ],
            [sym("if"), [sym("=="), sym("k"), sym("obj")], [sym("ret"), 1n]],
            [
              sym("if"),
              [sym("u>="), [sym("shl"), [sym("+"), sym("vcnt"), 1n], 1n], sym("vcap")],
              [
                sym("let*"),
                [
                  [sym("ncap"), sym("i64"), [sym("shl"), sym("vcap"), 1n]],
                  [sym("nbuf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", [sym("shl"), sym("ncap"), 3n]]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("nbuf"), 0n], [sym("u>"), sym("nbuf"), -4096n]],
                  [sym("ret"), -1n]
                ],
                [
                  sym("let"),
                  [[sym("nmask"), sym("i64"), [sym("-"), sym("ncap"), 1n]], [sym("i"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [sym("<"), sym("i"), sym("vcap")],
                    [
                      sym("let"),
                      [
                        [
                          sym("ok"),
                          sym("i64"),
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("i"), 8n, 0n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("ok"), 0n],
                        [
                          sym("let"),
                          [
                            [
                              sym("nj"),
                              sym("i64"),
                              [
                                sym("and"),
                                [sym("shr"), [sym("*"), [sym("shr"), sym("ok"), 3n], -7046029254386353131n], 32n],
                                sym("nmask")
                              ]
                            ]
                          ],
                          [
                            sym("while"),
                            [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("nbuf")], sym("nj"), 8n, 0n], 0n],
                            [sym("set!"), sym("nj"), [sym("and"), [sym("+"), sym("nj"), 1n], sym("nmask")]]
                          ],
                          [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("nbuf")], sym("nj"), 8n, 0n, sym("ok")]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vm_slot")], 0n], 0n],
                  [
                    sym("let"),
                    [[sym("_u"), sym("i64"), [sym("call"), "rt_pal_munmap", sym("vptr"), [sym("shl"), sym("vcap"), 3n]]]],
                    [sym("progn")]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vp_slot")], 0n, sym("nbuf")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vc_slot")], 0n, sym("ncap")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vm_slot")], 0n, 1n],
                [sym("set!"), sym("vptr"), sym("nbuf")],
                [sym("set!"), sym("mask"), [sym("-"), sym("ncap"), 1n]],
                [
                  sym("set!"),
                  sym("j"),
                  [
                    sym("and"),
                    [sym("shr"), [sym("*"), [sym("shr"), sym("obj"), 3n], -7046029254386353131n], 32n],
                    sym("mask")
                  ]
                ],
                [
                  sym("while"),
                  [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("j"), 8n, 0n], 0n],
                  [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1n], sym("mask")]]
                ]
              ]
            ],
            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("vptr")], sym("j"), 8n, 0n, sym("obj")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vn_slot")], 0n, [sym("+"), sym("vcnt"), 1n]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_prescan_no_host_chk",
      [[sym("root_i"), sym("i64")]],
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
            [
              sym("=="),
              [
                sym("and"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0n],
                2n
              ],
              0n
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("let"),
            [[sym("rtg"), sym("i64"), [sym("and"), sym("root_i"), 7n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("rtg"), 0n],
                [sym("=="), sym("root_i"), 7n],
                [sym("=="), sym("rtg"), 3n]
              ],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("wl_stk"), sym("ptr"), [sym("alloca"), 512n]],
              [sym("vis_stk"), sym("ptr"), [sym("alloca"), 1024n]],
              [sym("vp_slot"), sym("ptr"), [sym("alloca"), 8n]],
              [sym("vc_slot"), sym("ptr"), [sym("alloca"), 8n]],
              [sym("vn_slot"), sym("ptr"), [sym("alloca"), 8n]],
              [sym("vm_slot"), sym("ptr"), [sym("alloca"), 8n]],
              [sym("wl_ptr"), sym("i64"), [sym("ptr->i64"), sym("wl_stk")]],
              [sym("wl_cap"), sym("i64"), 64n],
              [sym("wl_len"), sym("i64"), 1n],
              [sym("wl_mmap"), sym("i64"), 0n],
              [sym("found"), sym("i64"), 0n]
            ],
            [sym("memset"), sym("vis_stk"), [sym("trunc"), sym("i8"), 0n], 1024n],
            [sym("store"), sym("i64"), sym("vp_slot"), 0n, [sym("ptr->i64"), sym("vis_stk")]],
            [sym("store"), sym("i64"), sym("vc_slot"), 0n, 128n],
            [sym("store"), sym("i64"), sym("vn_slot"), 0n, 0n],
            [sym("store"), sym("i64"), sym("vm_slot"), 0n, 0n],
            [sym("store"), sym("i64"), sym("wl_stk"), 0n, sym("root_i")],
            [
              sym("while"),
              [sym("and"), [sym("=="), sym("found"), 0n], [sym(">"), sym("wl_len"), 0n]],
              [sym("set!"), sym("wl_len"), [sym("-"), sym("wl_len"), 1n]],
              [
                sym("let*"),
                [
                  [
                    sym("w"),
                    sym("i64"),
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("wl_ptr")], sym("wl_len"), 8n, 0n]
                  ],
                  [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("w"), 7n], [sym("=="), sym("tg"), 3n]],
                  [sym("continue")]
                ],
                [
                  sym("let*"),
                  [
                    [sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]],
                    [
                      sym("seen"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_w1d_eb_vis_add",
                        sym("obj"),
                        [sym("ptr->i64"), sym("vp_slot")],
                        [sym("ptr->i64"), sym("vc_slot")],
                        [sym("ptr->i64"), sym("vn_slot")],
                        [sym("ptr->i64"), sym("vm_slot")]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("seen"), 0n],
                    [sym("progn"), [sym("set!"), sym("found"), 1n], [sym("break")]]
                  ],
                  [sym("if"), [sym("!="), sym("seen"), 0n], [sym("continue")]],
                  [
                    sym("let*"),
                    [
                      [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
                      [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
                      [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
                      [sym("sb"), sym("i64"), 0n],
                      [sym("se"), sym("i64"), 0n]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("=="), sym("sub"), 96n],
                        [
                          sym("and"),
                          [sym("=="), sym("sub"), 64n],
                          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n], 7n]
                        ]
                      ],
                      [sym("progn"), [sym("set!"), sym("found"), 1n], [sym("break")]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("sub"), 8n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 8n]],
                        [sym("set!"), sym("se"), [sym("+"), sym("obj"), 24n]]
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
                          sym("progn"),
                          [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 8n]],
                          [sym("set!"), sym("se"), [sym("+"), sym("obj"), 16n]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("sub"), 168n],
                          [
                            sym("progn"),
                            [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 16n]],
                            [sym("set!"), sym("se"), [sym("+"), sym("obj"), 24n]]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("sub"), 32n],
                            [
                              sym("progn"),
                              [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 32n]],
                              [sym("set!"), sym("se"), [sym("+"), sym("obj"), sym("totb")]]
                            ],
                            [
                              sym("if"),
                              [sym("=="), sym("sub"), 104n],
                              [
                                sym("progn"),
                                [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 16n]],
                                [
                                  sym("set!"),
                                  sym("se"),
                                  [
                                    sym("+"),
                                    [sym("+"), sym("obj"), 16n],
                                    [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n], 3n]
                                  ]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("=="), sym("sub"), 232n],
                                [
                                  sym("progn"),
                                  [sym("set!"), sym("sb"), [sym("+"), sym("obj"), 16n]],
                                  [sym("set!"), sym("se"), [sym("+"), sym("obj"), sym("totb")]]
                                ]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("while"),
                      [sym("u<"), sym("sb"), sym("se")],
                      [
                        sym("let*"),
                        [
                          [sym("cw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n]],
                          [sym("ctg"), sym("i64"), [sym("and"), sym("cw"), 7n]]
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym("!="), sym("ctg"), 0n], [sym("!="), sym("cw"), 7n], [sym("!="), sym("ctg"), 3n]],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym(">="), sym("wl_len"), sym("wl_cap")],
                              [
                                sym("let*"),
                                [
                                  [sym("ncap"), sym("i64"), [sym("shl"), sym("wl_cap"), 1n]],
                                  [sym("nbuf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", [sym("shl"), sym("ncap"), 3n]]]
                                ],
                                [
                                  sym("if"),
                                  [sym("or"), [sym("<="), sym("nbuf"), 0n], [sym("u>"), sym("nbuf"), -4096n]],
                                  [sym("progn"), [sym("set!"), sym("found"), 1n], [sym("break")]]
                                ],
                                [
                                  sym("memcpy"),
                                  [sym("i64->ptr"), sym("nbuf")],
                                  [sym("i64->ptr"), sym("wl_ptr")],
                                  [sym("shl"), sym("wl_len"), 3n]
                                ],
                                [
                                  sym("if"),
                                  [sym("!="), sym("wl_mmap"), 0n],
                                  [
                                    sym("let"),
                                    [
                                      [
                                        sym("_u1"),
                                        sym("i64"),
                                        [sym("call"), "rt_pal_munmap", sym("wl_ptr"), [sym("shl"), sym("wl_cap"), 3n]]
                                      ]
                                    ],
                                    [sym("progn")]
                                  ]
                                ],
                                [sym("set!"), sym("wl_ptr"), sym("nbuf")],
                                [sym("set!"), sym("wl_cap"), sym("ncap")],
                                [sym("set!"), sym("wl_mmap"), 1n]
                              ]
                            ],
                            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("wl_ptr")], sym("wl_len"), 8n, 0n, sym("cw")],
                            [sym("set!"), sym("wl_len"), [sym("+"), sym("wl_len"), 1n]]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("sb"), [sym("+"), sym("sb"), 8n]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("wl_mmap"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("_u2"),
                    sym("i64"),
                    [sym("call"), "rt_pal_munmap", sym("wl_ptr"), [sym("shl"), sym("wl_cap"), 3n]]
                  ]
                ],
                [sym("progn")]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), sym("vm_slot"), 0n], 0n],
              [
                sym("let"),
                [
                  [
                    sym("_u3"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_pal_munmap",
                      [sym("load"), sym("i64"), sym("vp_slot"), 0n],
                      [sym("shl"), [sym("load"), sym("i64"), sym("vc_slot"), 0n], 3n]
                    ]
                  ]
                ],
                [sym("progn")]
              ]
            ],
            [sym("ret"), sym("found")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_prescan_no_host",
      [[sym("root_i"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("wasm32"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("and"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0n],
                2n
              ],
              0n
            ],
            [sym("ret")]
          ],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_ext_bytes_prescan_no_host_chk", sym("root_i")], 0n],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_escape"]]
          ],
          [sym("ret")]
        ]
      ]
    ]
  ];
}

/** Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_dot_ext_simd` (stays within Win64's 6 volatile xmm0..xmm5). */
// local
function xaAirRtW1dExtBytesF32DotWin(): unknown {
  return [
    sym("windows"),
    [
      sym("let"),
      [
        [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
        [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
        [sym("k"), sym("i64"), 0n],
        [sym("acc"), sym("f64"), [sym("f"), 0.0]]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
            0n
          ],
          [sym(">="), sym("dim"), 8n]
        ],
        [
          sym("let"),
          [
            [sym("y0"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
            [sym("y1"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
            [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("lim16")],
            [
              sym("set!"),
              sym("y0"),
              [
                sym("vfma"),
                [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                sym("y0")
              ]
            ],
            [
              sym("set!"),
              sym("y1"),
              [
                sym("vfma"),
                [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n],
                [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 32n],
                sym("y1")
              ]
            ],
            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64n]],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
          ],
          [
            sym("if"),
            [sym("<="), [sym("+"), sym("k"), 8n], sym("dim")],
            [
              sym("progn"),
              [
                sym("set!"),
                sym("y0"),
                [
                  sym("vfma"),
                  [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                  [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                  sym("y0")
                ]
              ],
              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
              [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32n]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("sv"), [sym("vec"), sym("f32"), 8n], [sym("vadd"), sym("y0"), sym("y1")]],
              [
                sym("wv"),
                [sym("vec"), sym("f64"), 4n],
                [
                  sym("vadd"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("f64"), 4n],
                    [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 0n]
                  ],
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("f64"), 4n],
                    [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 1n]
                  ]
                ]
              ],
              [
                sym("hv"),
                [sym("vec"), sym("f64"), 2n],
                [
                  sym("vadd"),
                  [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n],
                  [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]
                ]
              ]
            ],
            [sym("vzeroupper")],
            [
              sym("set!"),
              sym("acc"),
              [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0n], [sym("vget"), sym("f64"), sym("hv"), 1n]]
            ]
          ]
        ]
      ],
      [
        sym("while"),
        [sym("<"), sym("k"), sym("dim")],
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
      [sym("ret"), sym("acc")]
    ]
  ];
}

/** Wave P2-1b SIMD f32 dot kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`). */
// local
function xaAirRtW1dExtBytesF32DotSimd(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1x_f32_dot_ext_simd",
      [[sym("pa_i"), sym("i64")], [sym("pb_i"), sym("i64")], [sym("dim"), sym("i64")]],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        xaAirRtW1dExtBytesF32DotWin(),
        [
          sym("x86-64"),
          [
            sym("let"),
            [
              [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
              [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
              [sym("k"), sym("i64"), 0n],
              [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [
                  sym("!="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                  0n
                ],
                [sym(">="), sym("dim"), 8n]
              ],
              [
                sym("let"),
                [
                  [sym("y0"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                  [sym("y1"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                  [sym("y2"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                  [sym("y3"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]]
                ],
                [
                  sym("let"),
                  [[sym("lim64"), sym("i64"), [sym("and"), sym("dim"), -64n]]],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), sym("lim64")],
                    [
                      sym("set!"),
                      sym("y0"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                        sym("y0")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y1"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 32n],
                        sym("y1")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y2"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 64n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 64n],
                        sym("y2")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y3"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 96n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 96n],
                        sym("y3")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y0"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 128n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 128n],
                        sym("y0")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y1"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 160n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 160n],
                        sym("y1")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y2"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 192n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 192n],
                        sym("y2")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y3"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 224n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 224n],
                        sym("y3")
                      ]
                    ],
                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 256n]],
                    [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 256n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 64n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<="), [sym("+"), sym("k"), 32n], sym("dim")],
                  [
                    sym("progn"),
                    [
                      sym("set!"),
                      sym("y0"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                        sym("y0")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y1"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 32n],
                        sym("y1")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y2"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 64n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 64n],
                        sym("y2")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y3"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 96n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 96n],
                        sym("y3")
                      ]
                    ],
                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 128n]],
                    [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 128n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 32n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<="), [sym("+"), sym("k"), 16n], sym("dim")],
                  [
                    sym("progn"),
                    [
                      sym("set!"),
                      sym("y0"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                        sym("y0")
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("y1"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 32n],
                        sym("y1")
                      ]
                    ],
                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
                    [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<="), [sym("+"), sym("k"), 8n], sym("dim")],
                  [
                    sym("progn"),
                    [
                      sym("set!"),
                      sym("y0"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                        sym("y0")
                      ]
                    ],
                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
                    [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("sv"),
                      [sym("vec"), sym("f32"), 8n],
                      [sym("vadd"), [sym("vadd"), sym("y0"), sym("y2")], [sym("vadd"), sym("y1"), sym("y3")]]
                    ],
                    [
                      sym("wv"),
                      [sym("vec"), sym("f64"), 4n],
                      [
                        sym("vadd"),
                        [
                          sym("vwiden"),
                          [sym("vec"), sym("f64"), 4n],
                          [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 0n]
                        ],
                        [
                          sym("vwiden"),
                          [sym("vec"), sym("f64"), 4n],
                          [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 1n]
                        ]
                      ]
                    ],
                    [
                      sym("hv"),
                      [sym("vec"), sym("f64"), 2n],
                      [
                        sym("vadd"),
                        [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n],
                        [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]
                      ]
                    ]
                  ],
                  [sym("vzeroupper")],
                  [
                    sym("set!"),
                    sym("acc"),
                    [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0n], [sym("vget"), sym("f64"), sym("hv"), 1n]]
                  ]
                ]
              ]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("dim")],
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
            [sym("ret"), sym("acc")]
          ]
        ],
        [
          sym("aarch64"),
          [
            sym("let"),
            [
              [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
              [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
              [sym("n0"), [sym("vec"), sym("f32"), 4n], [sym("vzero"), [sym("vec"), sym("f32"), 4n]]],
              [sym("n1"), [sym("vec"), sym("f32"), 4n], [sym("vzero"), [sym("vec"), sym("f32"), 4n]]],
              [sym("n2"), [sym("vec"), sym("f32"), 4n], [sym("vzero"), [sym("vec"), sym("f32"), 4n]]],
              [sym("n3"), [sym("vec"), sym("f32"), 4n], [sym("vzero"), [sym("vec"), sym("f32"), 4n]]],
              [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16n]],
              [sym("k"), sym("i64"), 0n],
              [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("lim16")],
              [
                sym("set!"),
                sym("n0"),
                [
                  sym("vfma"),
                  [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 0n],
                  [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 0n],
                  sym("n0")
                ]
              ],
              [
                sym("set!"),
                sym("n1"),
                [
                  sym("vfma"),
                  [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 16n],
                  [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 16n],
                  sym("n1")
                ]
              ],
              [
                sym("set!"),
                sym("n2"),
                [
                  sym("vfma"),
                  [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 32n],
                  [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 32n],
                  sym("n2")
                ]
              ],
              [
                sym("set!"),
                sym("n3"),
                [
                  sym("vfma"),
                  [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 48n],
                  [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 48n],
                  sym("n3")
                ]
              ],
              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
              [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64n]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
            ],
            [
              sym("if"),
              [sym("<="), [sym("+"), sym("k"), 8n], sym("dim")],
              [
                sym("progn"),
                [
                  sym("set!"),
                  sym("n0"),
                  [
                    sym("vfma"),
                    [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 0n],
                    [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 0n],
                    sym("n0")
                  ]
                ],
                [
                  sym("set!"),
                  sym("n1"),
                  [
                    sym("vfma"),
                    [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 16n],
                    [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 16n],
                    sym("n1")
                  ]
                ],
                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
                [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32n]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
              ]
            ],
            [
              sym("if"),
              [sym("<="), [sym("+"), sym("k"), 4n], sym("dim")],
              [
                sym("progn"),
                [
                  sym("set!"),
                  sym("n0"),
                  [
                    sym("vfma"),
                    [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 0n],
                    [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 0n],
                    sym("n0")
                  ]
                ],
                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16n]],
                [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 16n]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 4n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("lo"), [sym("vec"), sym("f32"), 4n], [sym("vadd"), sym("n0"), sym("n2")]],
                [sym("hi"), [sym("vec"), sym("f32"), 4n], [sym("vadd"), sym("n1"), sym("n3")]],
                [
                  sym("w01"),
                  [sym("vec"), sym("f64"), 2n],
                  [
                    sym("vadd"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f32"), 2n], sym("lo"), 0n]
                    ],
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f32"), 2n], sym("hi"), 0n]
                    ]
                  ]
                ],
                [
                  sym("w23"),
                  [sym("vec"), sym("f64"), 2n],
                  [
                    sym("vadd"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f32"), 2n], sym("lo"), 1n]
                    ],
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f32"), 2n], sym("hi"), 1n]
                    ]
                  ]
                ],
                [sym("h"), [sym("vec"), sym("f64"), 2n], [sym("vadd"), sym("w01"), sym("w23")]]
              ],
              [
                sym("set!"),
                sym("acc"),
                [sym("fadd"), [sym("vget"), sym("f64"), sym("h"), 0n], [sym("vget"), sym("f64"), sym("h"), 1n]]
              ]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("dim")],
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
            [sym("ret"), sym("acc")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
              [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
              [sym("k"), sym("i64"), 0n],
              [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("dim")],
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
            [sym("ret"), sym("acc")]
          ]
        ]
      ]
    ]
  ];
}

/** Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_l2_ext_simd` (peak 5 YMMs, fits Win64 xmm0..xmm5). */
// local
function xaAirRtW1dExtBytesF32L2Win(): unknown {
  return [
    sym("windows"),
    [
      sym("let"),
      [
        [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
        [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
        [sym("k"), sym("i64"), 0n],
        [sym("acc"), sym("f64"), [sym("f"), 0.0]]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
            0n
          ],
          [sym(">="), sym("dim"), 8n]
        ],
        [
          sym("let"),
          [
            [sym("y0"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
            [sym("y1"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
            [
              sym("neg1"),
              [sym("vec"), sym("f32"), 8n],
              [sym("vbcast"), [sym("vec"), sym("f32"), 8n], [sym("f64->f32"), [sym("f"), -1.0]]]
            ],
            [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("lim16")],
            [
              sym("let"),
              [
                [
                  sym("d0"),
                  [sym("vec"), sym("f32"), 8n],
                  [
                    sym("vfma"),
                    sym("neg1"),
                    [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                    [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n]
                  ]
                ]
              ],
              [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]]
            ],
            [
              sym("let"),
              [
                [
                  sym("d1"),
                  [sym("vec"), sym("f32"), 8n],
                  [
                    sym("vfma"),
                    sym("neg1"),
                    [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 32n],
                    [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n]
                  ]
                ]
              ],
              [sym("set!"), sym("y1"), [sym("vfma"), sym("d1"), sym("d1"), sym("y1")]]
            ],
            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
            [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64n]],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
          ],
          [
            sym("if"),
            [sym("<="), [sym("+"), sym("k"), 8n], sym("dim")],
            [
              sym("progn"),
              [
                sym("let"),
                [
                  [
                    sym("d0"),
                    [sym("vec"), sym("f32"), 8n],
                    [
                      sym("vfma"),
                      sym("neg1"),
                      [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                      [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n]
                    ]
                  ]
                ],
                [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]]
              ],
              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
              [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32n]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("sv"), [sym("vec"), sym("f32"), 8n], [sym("vadd"), sym("y0"), sym("y1")]],
              [
                sym("wv"),
                [sym("vec"), sym("f64"), 4n],
                [
                  sym("vadd"),
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("f64"), 4n],
                    [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 0n]
                  ],
                  [
                    sym("vwiden"),
                    [sym("vec"), sym("f64"), 4n],
                    [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 1n]
                  ]
                ]
              ],
              [
                sym("hv"),
                [sym("vec"), sym("f64"), 2n],
                [
                  sym("vadd"),
                  [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n],
                  [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]
                ]
              ]
            ],
            [sym("vzeroupper")],
            [
              sym("set!"),
              sym("acc"),
              [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0n], [sym("vget"), sym("f64"), sym("hv"), 1n]]
            ]
          ]
        ]
      ],
      [
        sym("while"),
        [sym("<"), sym("k"), sym("dim")],
        [
          sym("let"),
          [
            [
              sym("df"),
              sym("f64"),
              [
                sym("fsub"),
                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]]
              ]
            ]
          ],
          [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("df"), sym("df")]]]
        ],
        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
        [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4n]],
        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
      ],
      [sym("ret"), sym("acc")]
    ]
  ];
}

/** Wave P2-1b SIMD f32 squared L2 kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`). */
// local
function xaAirRtW1dExtBytesF32L2Simd(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1x_f32_l2_ext_simd",
      [[sym("pa_i"), sym("i64")], [sym("pb_i"), sym("i64")], [sym("dim"), sym("i64")]],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        xaAirRtW1dExtBytesF32L2Win(),
        [
          sym("x86-64"),
          [
            sym("let"),
            [
              [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
              [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
              [sym("k"), sym("i64"), 0n],
              [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [
                  sym("!="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                  0n
                ],
                [sym(">="), sym("dim"), 8n]
              ],
              [
                sym("let"),
                [
                  [sym("y0"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                  [sym("y1"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                  [sym("y2"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                  [sym("y3"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                  [
                    sym("neg1"),
                    [sym("vec"), sym("f32"), 8n],
                    [sym("vbcast"), [sym("vec"), sym("f32"), 8n], [sym("f64->f32"), [sym("f"), -1.0]]]
                  ],
                  [sym("lim32"), sym("i64"), [sym("and"), sym("dim"), -32n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("lim32")],
                  [
                    sym("let"),
                    [
                      [
                        sym("d0"),
                        [sym("vec"), sym("f32"), 8n],
                        [
                          sym("vfma"),
                          sym("neg1"),
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n]
                        ]
                      ],
                      [
                        sym("d1"),
                        [sym("vec"), sym("f32"), 8n],
                        [
                          sym("vfma"),
                          sym("neg1"),
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 32n],
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n]
                        ]
                      ],
                      [
                        sym("d2"),
                        [sym("vec"), sym("f32"), 8n],
                        [
                          sym("vfma"),
                          sym("neg1"),
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 64n],
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 64n]
                        ]
                      ],
                      [
                        sym("d3"),
                        [sym("vec"), sym("f32"), 8n],
                        [
                          sym("vfma"),
                          sym("neg1"),
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 96n],
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 96n]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]],
                    [sym("set!"), sym("y1"), [sym("vfma"), sym("d1"), sym("d1"), sym("y1")]],
                    [sym("set!"), sym("y2"), [sym("vfma"), sym("d2"), sym("d2"), sym("y2")]],
                    [sym("set!"), sym("y3"), [sym("vfma"), sym("d3"), sym("d3"), sym("y3")]]
                  ],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 128n]],
                  [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 128n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 32n]]
                ],
                [
                  sym("if"),
                  [sym("<="), [sym("+"), sym("k"), 16n], sym("dim")],
                  [
                    sym("let"),
                    [
                      [
                        sym("d0"),
                        [sym("vec"), sym("f32"), 8n],
                        [
                          sym("vfma"),
                          sym("neg1"),
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n]
                        ]
                      ],
                      [
                        sym("d1"),
                        [sym("vec"), sym("f32"), 8n],
                        [
                          sym("vfma"),
                          sym("neg1"),
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 32n],
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]],
                    [sym("set!"), sym("y1"), [sym("vfma"), sym("d1"), sym("d1"), sym("y1")]],
                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
                    [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<="), [sym("+"), sym("k"), 8n], sym("dim")],
                  [
                    sym("let"),
                    [
                      [
                        sym("d0"),
                        [sym("vec"), sym("f32"), 8n],
                        [
                          sym("vfma"),
                          sym("neg1"),
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pb"), 0n],
                          [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("y0"), [sym("vfma"), sym("d0"), sym("d0"), sym("y0")]],
                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
                    [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("sv"),
                      [sym("vec"), sym("f32"), 8n],
                      [sym("vadd"), [sym("vadd"), sym("y0"), sym("y2")], [sym("vadd"), sym("y1"), sym("y3")]]
                    ],
                    [
                      sym("wv"),
                      [sym("vec"), sym("f64"), 4n],
                      [
                        sym("vadd"),
                        [
                          sym("vwiden"),
                          [sym("vec"), sym("f64"), 4n],
                          [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 0n]
                        ],
                        [
                          sym("vwiden"),
                          [sym("vec"), sym("f64"), 4n],
                          [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 1n]
                        ]
                      ]
                    ],
                    [
                      sym("hv"),
                      [sym("vec"), sym("f64"), 2n],
                      [
                        sym("vadd"),
                        [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n],
                        [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]
                      ]
                    ]
                  ],
                  [sym("vzeroupper")],
                  [
                    sym("set!"),
                    sym("acc"),
                    [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0n], [sym("vget"), sym("f64"), sym("hv"), 1n]]
                  ]
                ]
              ]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("dim")],
              [
                sym("let"),
                [
                  [
                    sym("df"),
                    sym("f64"),
                    [
                      sym("fsub"),
                      [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                      [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]]
                    ]
                  ]
                ],
                [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("df"), sym("df")]]]
              ],
              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
              [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4n]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("acc")]
          ]
        ],
        [
          sym("aarch64"),
          [
            sym("let"),
            [
              [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
              [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
              [sym("n0"), [sym("vec"), sym("f32"), 4n], [sym("vzero"), [sym("vec"), sym("f32"), 4n]]],
              [sym("n1"), [sym("vec"), sym("f32"), 4n], [sym("vzero"), [sym("vec"), sym("f32"), 4n]]],
              [sym("n2"), [sym("vec"), sym("f32"), 4n], [sym("vzero"), [sym("vec"), sym("f32"), 4n]]],
              [sym("n3"), [sym("vec"), sym("f32"), 4n], [sym("vzero"), [sym("vec"), sym("f32"), 4n]]],
              [
                sym("neg1"),
                [sym("vec"), sym("f32"), 4n],
                [sym("vbcast"), [sym("vec"), sym("f32"), 4n], [sym("f64->f32"), [sym("f"), -1.0]]]
              ],
              [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16n]],
              [sym("k"), sym("i64"), 0n],
              [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("lim16")],
              [
                sym("let"),
                [
                  [
                    sym("d0"),
                    [sym("vec"), sym("f32"), 4n],
                    [
                      sym("vfma"),
                      sym("neg1"),
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 0n],
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 0n]
                    ]
                  ],
                  [
                    sym("d1"),
                    [sym("vec"), sym("f32"), 4n],
                    [
                      sym("vfma"),
                      sym("neg1"),
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 16n],
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 16n]
                    ]
                  ],
                  [
                    sym("d2"),
                    [sym("vec"), sym("f32"), 4n],
                    [
                      sym("vfma"),
                      sym("neg1"),
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 32n],
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 32n]
                    ]
                  ],
                  [
                    sym("d3"),
                    [sym("vec"), sym("f32"), 4n],
                    [
                      sym("vfma"),
                      sym("neg1"),
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 48n],
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 48n]
                    ]
                  ]
                ],
                [sym("set!"), sym("n0"), [sym("vfma"), sym("d0"), sym("d0"), sym("n0")]],
                [sym("set!"), sym("n1"), [sym("vfma"), sym("d1"), sym("d1"), sym("n1")]],
                [sym("set!"), sym("n2"), [sym("vfma"), sym("d2"), sym("d2"), sym("n2")]],
                [sym("set!"), sym("n3"), [sym("vfma"), sym("d3"), sym("d3"), sym("n3")]]
              ],
              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
              [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 64n]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
            ],
            [
              sym("if"),
              [sym("<="), [sym("+"), sym("k"), 8n], sym("dim")],
              [
                sym("let"),
                [
                  [
                    sym("d0"),
                    [sym("vec"), sym("f32"), 4n],
                    [
                      sym("vfma"),
                      sym("neg1"),
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 0n],
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 0n]
                    ]
                  ],
                  [
                    sym("d1"),
                    [sym("vec"), sym("f32"), 4n],
                    [
                      sym("vfma"),
                      sym("neg1"),
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 16n],
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 16n]
                    ]
                  ]
                ],
                [sym("set!"), sym("n0"), [sym("vfma"), sym("d0"), sym("d0"), sym("n0")]],
                [sym("set!"), sym("n1"), [sym("vfma"), sym("d1"), sym("d1"), sym("n1")]],
                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
                [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 32n]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
              ]
            ],
            [
              sym("if"),
              [sym("<="), [sym("+"), sym("k"), 4n], sym("dim")],
              [
                sym("let"),
                [
                  [
                    sym("d0"),
                    [sym("vec"), sym("f32"), 4n],
                    [
                      sym("vfma"),
                      sym("neg1"),
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pb"), 0n],
                      [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("pa"), 0n]
                    ]
                  ]
                ],
                [sym("set!"), sym("n0"), [sym("vfma"), sym("d0"), sym("d0"), sym("n0")]],
                [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16n]],
                [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 16n]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 4n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("lo"), [sym("vec"), sym("f32"), 4n], [sym("vadd"), sym("n0"), sym("n2")]],
                [sym("hi"), [sym("vec"), sym("f32"), 4n], [sym("vadd"), sym("n1"), sym("n3")]],
                [
                  sym("w01"),
                  [sym("vec"), sym("f64"), 2n],
                  [
                    sym("vadd"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f32"), 2n], sym("lo"), 0n]
                    ],
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f32"), 2n], sym("hi"), 0n]
                    ]
                  ]
                ],
                [
                  sym("w23"),
                  [sym("vec"), sym("f64"), 2n],
                  [
                    sym("vadd"),
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f32"), 2n], sym("lo"), 1n]
                    ],
                    [
                      sym("vwiden"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f32"), 2n], sym("hi"), 1n]
                    ]
                  ]
                ],
                [sym("h"), [sym("vec"), sym("f64"), 2n], [sym("vadd"), sym("w01"), sym("w23")]]
              ],
              [
                sym("set!"),
                sym("acc"),
                [sym("fadd"), [sym("vget"), sym("f64"), sym("h"), 0n], [sym("vget"), sym("f64"), sym("h"), 1n]]
              ]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("dim")],
              [
                sym("let"),
                [
                  [
                    sym("df"),
                    sym("f64"),
                    [
                      sym("fsub"),
                      [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                      [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]]
                    ]
                  ]
                ],
                [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("df"), sym("df")]]]
              ],
              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
              [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4n]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("acc")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("pa_i")]],
              [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("pb_i")]],
              [sym("k"), sym("i64"), 0n],
              [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("dim")],
              [
                sym("let"),
                [
                  [
                    sym("df"),
                    sym("f64"),
                    [
                      sym("fsub"),
                      [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                      [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]]
                    ]
                  ]
                ],
                [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("df"), sym("df")]]]
              ],
              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
              [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4n]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("acc")]
          ]
        ]
      ]
    ]
  ];
}

/** Wave P2-1b `ext-bytes-f32-{dot,l2}-at` boxed and unboxed (`nogc`) entry points. */
// local
function xaAirRtW1dExtBytesF32Api(): unknown {
  return [
    [
      sym("routine"),
      "rt_ext_bytes_f32_dot_at_u",
      [
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("dim_v"), sym("val")]
      ],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("qw"), sym("i64"), [sym("val->i64"), sym("q")]],
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("dim_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("vw"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5n]], 0n], 248n],
              64n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [sym("f"), 0.0]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("f"), 0.0]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("qw"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("qw"), 5n]], 0n], 248n],
              88n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [sym("f"), 0.0]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("f"), 0.0]]]
        ],
        [
          sym("let*"),
          [
            [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5n]]],
            [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
            [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]],
            [sym("blen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24n]],
            [sym("base"), sym("i64"), [sym("+"), [sym("+"), [sym("-"), sym("bk"), 2n], 16n], sym("bo")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("bk"), 7n],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                  [sym("ret"), [sym("f"), 0.0]]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("let*"),
                  [
                    [sym("oid"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 40n]],
                    [sym("sg"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 32n]],
                    [sym("sidx"), sym("i64"), [sym("and"), sym("sg"), 4095n]],
                    [sym("egen"), sym("i64"), [sym("shr"), sym("sg"), 12n]],
                    [sym("tptr"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                    [sym("tcap"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-cap")]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("oid"), [sym("tc-load"), sym("ext-bytes-owner-id")]],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_wrong_thr"]],
                      [sym("ret"), [sym("f"), 0.0]]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("tptr"), 0n],
                      [sym("u>="), sym("sidx"), sym("tcap")],
                      [
                        sym("!="),
                        [
                          sym("load"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6n]]],
                          0n
                        ],
                        [sym("or"), [sym("shl"), sym("egen"), 8n], 1n]
                      ]
                    ],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                      [sym("ret"), [sym("f"), 0.0]]
                    ]
                  ],
                  [sym("set!"), sym("base"), sym("bo")]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("dim"), sym("i64"), [sym("sar"), sym("dw"), 3n]],
              [
                sym("qlen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("qw"), 5n]], 8n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("dim"), 0n],
                [sym(">"), sym("dim"), sym("qlen")],
                [sym(">"), sym("dim"), 268435456n]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [sym("f"), 0.0]]]
            ],
            [
              sym("let"),
              [[sym("nbytes"), sym("i64"), [sym("shl"), sym("dim"), 2n]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u>"), sym("nbytes"), sym("blen")],
                  [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("nbytes")]]
                ],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [sym("f"), 0.0]]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("dim"), 8n], 1n]]
            ],
            [sym("if"), [sym("=="), sym("dim"), 0n], [sym("ret"), [sym("f"), 0.0]]],
            [
              sym("tailcall"),
              "rt_w1x_f32_dot_ext_simd",
              [sym("+"), sym("base"), sym("off")],
              [sym("+"), sym("qw"), 11n],
              sym("dim")
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_f32_l2_at_u",
      [
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("dim_v"), sym("val")]
      ],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("qw"), sym("i64"), [sym("val->i64"), sym("q")]],
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("dim_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("vw"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5n]], 0n], 248n],
              64n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [sym("f"), 0.0]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ow"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("f"), 0.0]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("qw"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("qw"), 5n]], 0n], 248n],
              88n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [sym("f"), 0.0]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("f"), 0.0]]]
        ],
        [
          sym("let*"),
          [
            [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5n]]],
            [sym("bk"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
            [sym("bo"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]],
            [sym("blen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24n]],
            [sym("base"), sym("i64"), [sym("+"), [sym("+"), [sym("-"), sym("bk"), 2n], 16n], sym("bo")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("bk"), 7n],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                  [sym("ret"), [sym("f"), 0.0]]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("let*"),
                  [
                    [sym("oid"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 40n]],
                    [sym("sg"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 32n]],
                    [sym("sidx"), sym("i64"), [sym("and"), sym("sg"), 4095n]],
                    [sym("egen"), sym("i64"), [sym("shr"), sym("sg"), 12n]],
                    [sym("tptr"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                    [sym("tcap"), sym("i64"), [sym("tc-load"), sym("ext-bytes-tab-cap")]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("oid"), [sym("tc-load"), sym("ext-bytes-owner-id")]],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_wrong_thr"]],
                      [sym("ret"), [sym("f"), 0.0]]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("tptr"), 0n],
                      [sym("u>="), sym("sidx"), sym("tcap")],
                      [
                        sym("!="),
                        [
                          sym("load"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6n]]],
                          0n
                        ],
                        [sym("or"), [sym("shl"), sym("egen"), 8n], 1n]
                      ]
                    ],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_eb_revoked"]],
                      [sym("ret"), [sym("f"), 0.0]]
                    ]
                  ],
                  [sym("set!"), sym("base"), sym("bo")]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("dim"), sym("i64"), [sym("sar"), sym("dw"), 3n]],
              [
                sym("qlen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("qw"), 5n]], 8n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("dim"), 0n],
                [sym(">"), sym("dim"), sym("qlen")],
                [sym(">"), sym("dim"), 268435456n]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [sym("f"), 0.0]]]
            ],
            [
              sym("let"),
              [[sym("nbytes"), sym("i64"), [sym("shl"), sym("dim"), 2n]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u>"), sym("nbytes"), sym("blen")],
                  [sym("u>"), sym("off"), [sym("-"), sym("blen"), sym("nbytes")]]
                ],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [sym("f"), 0.0]]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("dim"), 8n], 1n]]
            ],
            [sym("if"), [sym("=="), sym("dim"), 0n], [sym("ret"), [sym("f"), 0.0]]],
            [
              sym("tailcall"),
              "rt_w1x_f32_l2_ext_simd",
              [sym("+"), sym("base"), sym("off")],
              [sym("+"), sym("qw"), 11n],
              sym("dim")
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_f32_dot_at",
      [
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("dim_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("s"),
            sym("f64"),
            [sym("call"), "rt_ext_bytes_f32_dot_at_u", sym("v"), sym("off_v"), sym("q"), sym("dim_v")]
          ]
        ],
        [sym("tailcall"), "rt_f64_box", sym("s")]
      ]
    ],
    [
      sym("routine"),
      "rt_ext_bytes_f32_l2_at",
      [
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("dim_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("s"),
            sym("f64"),
            [sym("call"), "rt_ext_bytes_f32_l2_at_u", sym("v"), sym("off_v"), sym("q"), sym("dim_v")]
          ]
        ],
        [sym("tailcall"), "rt_f64_box", sym("s")]
      ]
    ]
  ];
}

/** Wave P2-1b batched gather-dot API (`ext-bytes-f32-dot-batch`) reusing 4-row AVX2+FMA / NEON `rt_w1d_f32_dots`. */
// local
function xaAirRtW1dExtBytesF32BatchApi(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_eb_f32_dots_chk",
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
      [sym("i64")],
      [
        sym("let"),
        [
          [sym("wq"), sym("i64"), [sym("val->i64"), sym("q")]],
          [sym("we"), sym("i64"), [sym("val->i64"), sym("eb")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("bo_v")]],
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("dim_v")]],
          [sym("wr"), sym("i64"), [sym("val->i64"), sym("rs_v")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("ids")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("cnt_v")]],
          [sym("wt"), sym("i64"), [sym("val->i64"), sym("out")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wq"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5n], 248n], 88n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wq")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("we"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], -5n], 248n], 64n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wi"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], -5n], 248n], 184n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wi")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wt"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wt")], -5n], 248n], 56n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("wt")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                sym("wb"),
                [sym("or"), sym("wd"), [sym("or"), sym("wr"), [sym("or"), sym("wo"), sym("wc")]]]
              ],
              7n
            ],
            0n
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0n]]
        ],
        [
          sym("let-mv"),
          [[sym("_base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
          [
            sym("let"),
            [
              [sym("bo"), sym("i64"), [sym("sar"), sym("wb"), 3n]],
              [sym("dim"), sym("i64"), [sym("sar"), sym("wd"), 3n]],
              [sym("rs"), sym("i64"), [sym("sar"), sym("wr"), 3n]],
              [sym("off"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
              [sym("cnt"), sym("i64"), [sym("sar"), sym("wc"), 3n]],
              [sym("qlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], 3n]],
              [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3n]],
              [sym("olen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wt")], 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("bo"), 0n],
                [sym(">"), sym("bo"), sym("blen")],
                [sym("<"), sym("dim"), 0n],
                [sym(">"), sym("dim"), sym("qlen")],
                [sym(">"), sym("dim"), 268435456n],
                [sym("<"), sym("rs"), 0n],
                [sym(">"), sym("rs"), 268435456n],
                [sym("<"), sym("cnt"), 0n],
                [sym(">"), sym("cnt"), sym("olen")],
                [sym("<"), sym("off"), 0n],
                [sym(">"), sym("off"), sym("ilen")],
                [sym(">"), sym("cnt"), [sym("-"), sym("ilen"), sym("off")]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("cnt"), 0n],
              [
                sym("let"),
                [
                  [sym("avail"), sym("i64"), [sym("-"), sym("blen"), sym("bo")]],
                  [sym("dbytes"), sym("i64"), [sym("shl"), sym("dim"), 2n]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("dbytes"), sym("avail")],
                  [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
                ],
                [
                  sym("let*"),
                  [
                    [sym("max_off"), sym("i64"), [sym("-"), sym("avail"), sym("dbytes")]],
                    [sym("sbytes"), sym("i64"), [sym("shl"), sym("rs"), 2n]],
                    [
                      sym("max_id"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("=="), sym("sbytes"), 0n],
                        2147483647n,
                        [sym("udiv"), sym("max_off"), sym("sbytes")]
                      ]
                    ],
                    [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wi"), 11n]]],
                    [sym("i"), sym("i64"), 0n]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                      sym("let"),
                      [
                        [
                          sym("id"),
                          sym("i64"),
                          [
                            sym("sext"),
                            sym("i64"),
                            [sym("loadx"), sym("i32"), sym("ip"), [sym("+"), sym("off"), sym("i")], 4n, 0n]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("id"), 0n], [sym(">"), sym("id"), sym("max_id")]],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
                      ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [sym("+"), 1n, [sym("*"), sym("cnt"), [sym("+"), [sym("shr"), sym("dim"), 4n], 1n]]]
              ]
            ],
            [sym("ret"), 1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_ext_bytes_f32_dot_batch",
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
        sym("let*"),
        [
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]], 3n]
          ],
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), sym("p")],
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("out")], 5n]],
          sym("totb")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("p")],
          0n,
          [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n], -5n]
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
            [sym("+"), sym("p"), 16n]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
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
        [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0n],
        [
          sym("tailcall"),
          "rt_b_ext_bytes_f32_dot_batch",
          sym("q"),
          sym("eb"),
          sym("bo_v"),
          sym("dim_v"),
          sym("rs_v"),
          sym("ids"),
          sym("off_v"),
          sym("cnt_v"),
          sym("out")
        ]
      ],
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
          [sym("+"), [sym("val->i64"), sym("out")], 11n]
        ]
      ],
      [sym("ret"), sym("out")]
    ]
  ];
}

/**
 * Contiguous 1-row sequential AVX2+FMA driver for `rt_w1d_f32_dots` (`idp == 0`): processes rows strictly one-by-one
 * to saturate L3/DRAM hardware stream prefetchers while batching 4 sequential rows per `vzeroupper` (zero AVX-SSE
 * transitions, 4x fewer `vzeroupper`s, incremental pointer stride, and 100% canonical 16-lane reduction order).
 */
// local
function xaAirRtW1dF32DotsSeqX64(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f32_dots_seq_x64",
      [
        [sym("qp"), sym("i64")],
        [sym("fp"), sym("i64")],
        [sym("dim"), sym("i64")],
        [sym("rb4"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("op"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("windows"), [sym("ret")]],
        [
          sym("x86-64"),
          [
            sym("let"),
            [
              [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16n]],
              [sym("lim8"), sym("i64"), [sym("and"), sym("dim"), -8n]],
              [sym("rem"), sym("i64"), [sym("-"), sym("dim"), [sym("and"), sym("dim"), -8n]]],
              [sym("i"), sym("i64"), 0n],
              [sym("rowp"), sym("i64"), sym("fp")]
            ],
            [
              sym("while"),
              [sym("<="), [sym("+"), sym("i"), 4n], sym("cnt")],
              [
                sym("let"),
                [
                  [sym("pa0"), sym("ptr"), [sym("i64->ptr"), sym("rowp")]],
                  [sym("pa1"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rowp"), sym("rb4")]]],
                  [sym("pa2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rowp"), [sym("shl"), sym("rb4"), 1n]]]],
                  [sym("pa3"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rowp"), [sym("*"), 3n, sym("rb4")]]]],
                  [sym("l0"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]],
                  [sym("h0"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]],
                  [sym("l1"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]],
                  [sym("h1"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]],
                  [sym("l2"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]],
                  [sym("h2"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]],
                  [sym("l3"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]],
                  [sym("h3"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]]
                ],
                [
                  sym("let"),
                  [[sym("r"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [sym("<"), sym("r"), 4n],
                    [
                      sym("let"),
                      [
                        [
                          sym("pa"),
                          sym("ptr"),
                          [sym("i64->ptr"), [sym("+"), sym("rowp"), [sym("*"), sym("r"), sym("rb4")]]]
                        ],
                        [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
                        [sym("a0"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                        [sym("a1"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                        [sym("k"), sym("i64"), 0n]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("k"), sym("lim16")],
                        [
                          sym("set!"),
                          sym("a0"),
                          [
                            sym("vfma"),
                            [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                            [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pq"), 0n],
                            sym("a0")
                          ]
                        ],
                        [
                          sym("set!"),
                          sym("a1"),
                          [
                            sym("vfma"),
                            [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n],
                            [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pq"), 32n],
                            sym("a1")
                          ]
                        ],
                        [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64n]],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
                      ],
                      [
                        sym("if"),
                        [sym("<"), sym("k"), sym("lim8")],
                        [
                          sym("set!"),
                          sym("a0"),
                          [
                            sym("vfma"),
                            [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                            [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pq"), 0n],
                            sym("a0")
                          ]
                        ]
                      ],
                      [
                        sym("let*"),
                        [
                          [sym("sv"), [sym("vec"), sym("f32"), 8n], [sym("vadd"), sym("a0"), sym("a1")]],
                          [
                            sym("wv"),
                            [sym("vec"), sym("f64"), 4n],
                            [
                              sym("vadd"),
                              [
                                sym("vwiden"),
                                [sym("vec"), sym("f64"), 4n],
                                [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 0n]
                              ],
                              [
                                sym("vwiden"),
                                [sym("vec"), sym("f64"), 4n],
                                [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 1n]
                              ]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("r"), 0n],
                          [
                            sym("progn"),
                            [sym("set!"), sym("l0"), [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n]],
                            [sym("set!"), sym("h0"), [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("r"), 1n],
                            [
                              sym("progn"),
                              [sym("set!"), sym("l1"), [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n]],
                              [sym("set!"), sym("h1"), [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]]
                            ],
                            [
                              sym("if"),
                              [sym("=="), sym("r"), 2n],
                              [
                                sym("progn"),
                                [sym("set!"), sym("l2"), [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n]],
                                [sym("set!"), sym("h2"), [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]]
                              ],
                              [
                                sym("progn"),
                                [sym("set!"), sym("l3"), [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n]],
                                [sym("set!"), sym("h3"), [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
                  ]
                ],
                [sym("vzeroupper")],
                [
                  sym("let*"),
                  [
                    [sym("s0"), [sym("vec"), sym("f64"), 2n], [sym("vadd"), sym("l0"), sym("h0")]],
                    [
                      sym("d0"),
                      sym("f64"),
                      [sym("fadd"), [sym("vget"), sym("f64"), sym("s0"), 0n], [sym("vget"), sym("f64"), sym("s0"), 1n]]
                    ],
                    [sym("s1"), [sym("vec"), sym("f64"), 2n], [sym("vadd"), sym("l1"), sym("h1")]],
                    [
                      sym("d1"),
                      sym("f64"),
                      [sym("fadd"), [sym("vget"), sym("f64"), sym("s1"), 0n], [sym("vget"), sym("f64"), sym("s1"), 1n]]
                    ],
                    [sym("s2"), [sym("vec"), sym("f64"), 2n], [sym("vadd"), sym("l2"), sym("h2")]],
                    [
                      sym("d2"),
                      sym("f64"),
                      [sym("fadd"), [sym("vget"), sym("f64"), sym("s2"), 0n], [sym("vget"), sym("f64"), sym("s2"), 1n]]
                    ],
                    [sym("s3"), [sym("vec"), sym("f64"), 2n], [sym("vadd"), sym("l3"), sym("h3")]],
                    [
                      sym("d3"),
                      sym("f64"),
                      [sym("fadd"), [sym("vget"), sym("f64"), sym("s3"), 0n], [sym("vget"), sym("f64"), sym("s3"), 1n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("rem"), 0n],
                    [
                      sym("let"),
                      [
                        [sym("k"), sym("i64"), sym("lim8")],
                        [sym("pq"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("qp"), [sym("shl"), sym("lim8"), 2n]]]],
                        [sym("t0"), sym("ptr"), [sym("ptr+"), sym("pa0"), [sym("shl"), sym("lim8"), 2n]]],
                        [sym("t1"), sym("ptr"), [sym("ptr+"), sym("pa1"), [sym("shl"), sym("lim8"), 2n]]],
                        [sym("t2"), sym("ptr"), [sym("ptr+"), sym("pa2"), [sym("shl"), sym("lim8"), 2n]]],
                        [sym("t3"), sym("ptr"), [sym("ptr+"), sym("pa3"), [sym("shl"), sym("lim8"), 2n]]]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("k"), sym("dim")],
                        [
                          sym("let"),
                          [[sym("qv"), sym("f64"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pq"), 0n]]]],
                          [
                            sym("set!"),
                            sym("d0"),
                            [
                              sym("fadd"),
                              sym("d0"),
                              [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("t0"), 0n]]]
                            ]
                          ],
                          [
                            sym("set!"),
                            sym("d1"),
                            [
                              sym("fadd"),
                              sym("d1"),
                              [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("t1"), 0n]]]
                            ]
                          ],
                          [
                            sym("set!"),
                            sym("d2"),
                            [
                              sym("fadd"),
                              sym("d2"),
                              [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("t2"), 0n]]]
                            ]
                          ],
                          [
                            sym("set!"),
                            sym("d3"),
                            [
                              sym("fadd"),
                              sym("d3"),
                              [sym("fmul"), sym("qv"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("t3"), 0n]]]
                            ]
                          ]
                        ],
                        [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 4n]],
                        [sym("set!"), sym("t0"), [sym("ptr+"), sym("t0"), 4n]],
                        [sym("set!"), sym("t1"), [sym("ptr+"), sym("t1"), 4n]],
                        [sym("set!"), sym("t2"), [sym("ptr+"), sym("t2"), 4n]],
                        [sym("set!"), sym("t3"), [sym("ptr+"), sym("t3"), 4n]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                      ]
                    ]
                  ],
                  [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i"), 8n, 0n, sym("d0")],
                  [
                    sym("storex"),
                    sym("f64"),
                    [sym("i64->ptr"), sym("op")],
                    [sym("+"), sym("i"), 1n],
                    8n,
                    0n,
                    sym("d1")
                  ],
                  [
                    sym("storex"),
                    sym("f64"),
                    [sym("i64->ptr"), sym("op")],
                    [sym("+"), sym("i"), 2n],
                    8n,
                    0n,
                    sym("d2")
                  ],
                  [
                    sym("storex"),
                    sym("f64"),
                    [sym("i64->ptr"), sym("op")],
                    [sym("+"), sym("i"), 3n],
                    8n,
                    0n,
                    sym("d3")
                  ]
                ]
              ],
              [sym("set!"), sym("rowp"), [sym("+"), sym("rowp"), [sym("shl"), sym("rb4"), 2n]]],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 4n]]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("cnt")],
              [
                sym("let"),
                [
                  [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("rowp")]],
                  [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
                  [sym("a0"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                  [sym("a1"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
                  [sym("k"), sym("i64"), 0n],
                  [sym("da"), sym("f64"), [sym("f"), 0.0]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("lim16")],
                  [
                    sym("set!"),
                    sym("a0"),
                    [
                      sym("vfma"),
                      [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                      [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pq"), 0n],
                      sym("a0")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("a1"),
                    [
                      sym("vfma"),
                      [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n],
                      [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pq"), 32n],
                      sym("a1")
                    ]
                  ],
                  [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64n]],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("k"), sym("lim8")],
                  [
                    sym("progn"),
                    [
                      sym("set!"),
                      sym("a0"),
                      [
                        sym("vfma"),
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                        [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pq"), 0n],
                        sym("a0")
                      ]
                    ],
                    [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 32n]],
                    [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("sv"), [sym("vec"), sym("f32"), 8n], [sym("vadd"), sym("a0"), sym("a1")]],
                    [
                      sym("wv"),
                      [sym("vec"), sym("f64"), 4n],
                      [
                        sym("vadd"),
                        [
                          sym("vwiden"),
                          [sym("vec"), sym("f64"), 4n],
                          [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 0n]
                        ],
                        [
                          sym("vwiden"),
                          [sym("vec"), sym("f64"), 4n],
                          [sym("vget"), [sym("vec"), sym("f32"), 4n], sym("sv"), 1n]
                        ]
                      ]
                    ],
                    [
                      sym("lo2"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n]
                    ],
                    [
                      sym("hi2"),
                      [sym("vec"), sym("f64"), 2n],
                      [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]
                    ]
                  ],
                  [sym("vzeroupper")],
                  [
                    sym("let"),
                    [[sym("hv"), [sym("vec"), sym("f64"), 2n], [sym("vadd"), sym("lo2"), sym("hi2")]]],
                    [
                      sym("set!"),
                      sym("da"),
                      [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0n], [sym("vget"), sym("f64"), sym("hv"), 1n]]
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("dim")],
                  [
                    sym("set!"),
                    sym("da"),
                    [
                      sym("fadd"),
                      sym("da"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pq"), 0n]],
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 4n]],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i"), 8n, 0n, sym("da")]
              ],
              [sym("set!"), sym("rowp"), [sym("+"), sym("rowp"), sym("rb4")]],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret")]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ]
  ];
}

/** Portable scalar + exact norm2 helpers for `ext-bytes-f32-certify-slab`. */
// local
function xaAirRtW1dExtBytesF32CertifySc(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f32_row_norm2_exact",
      [[sym("pr"), sym("i64")], [sym("dim"), sym("i64")]],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("pr")]],
          [sym("k"), sym("i64"), 0n],
          [sym("acc"), sym("f64"), [sym("f"), 0.0]]
        ],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("dim")],
          [
            sym("let"),
            [[sym("x"), sym("f64"), [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("p"), sym("k"), 4n, 0n]]]],
            [sym("set!"), sym("acc"), [sym("fadd"), sym("acc"), [sym("fmul"), sym("x"), sym("x")]]]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_certify_slab_sc",
      [
        [sym("fp"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("dim"), sym("i64")],
        [sym("chk_cos"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("rbytes"), sym("i64"), [sym("shl"), sym("dim"), 2n]], [sym("u"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("u"), sym("n")],
          [
            sym("let"),
            [
              [
                sym("p"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]]
              ],
              [sym("k"), sym("i64"), 0n],
              [sym("n2"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("dim")],
              [
                sym("let*"),
                [
                  [
                    sym("b"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("p"), sym("k"), 4n, 0n]]
                  ],
                  [sym("ab"), sym("i64"), [sym("and"), sym("b"), 2147483647n]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym(">"), sym("ab"), 1317011456n], [sym("=="), sym("b"), 2147483648n]],
                  [sym("ret"), 0n]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("chk_cos"), 0n],
                  [
                    sym("let"),
                    [[sym("x"), sym("f64"), [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("p"), sym("k"), 4n, 0n]]]],
                    [sym("set!"), sym("n2"), [sym("fadd"), sym("n2"), [sym("fmul"), sym("x"), sym("x")]]]
                  ]
                ]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("chk_cos"), 0n],
              [
                sym("if"),
                [sym("=="), sym("dim"), 1n],
                [sym("if"), [sym("f!="), sym("n2"), [sym("f"), 1.0]], [sym("ret"), 0n]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("f!="), sym("n2"), sym("n2")],
                    [sym("f<"), sym("n2"), [sym("f"), 0.999999]],
                    [sym("f>"), sym("n2"), [sym("f"), 1.000001]]
                  ],
                  [sym("ret"), 0n]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("u"), [sym("+"), sym("u"), 1n]]
        ],
        [sym("ret"), 1n]
      ]
    ]
  ];
}

/** Target-dispatched SIMD f32 vector-slab certifier (`rt_w1d_f32_certify_slab`, AVX2+FMA / NEON / scalar). */
// local
function xaAirRtW1dExtBytesF32CertifySimd(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f32_certify_slab",
      [
        [sym("fp"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("dim"), sym("i64")],
        [sym("chk_cos"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("windows"),
          [sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
        ],
        [
          sym("x86-64"),
          [
            sym("let"),
            [
              [
                sym("has"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("has"), 0n], [sym("<"), sym("dim"), 8n]],
              [sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
            ],
            [
              sym("let"),
              [
                [sym("rbytes"), sym("i64"), [sym("shl"), sym("dim"), 2n]],
                [sym("lim8"), sym("i64"), [sym("and"), sym("dim"), -8n]],
                [sym("u"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("u"), sym("n")],
                [
                  sym("let"),
                  [
                    [sym("row_addr"), sym("i64"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]],
                    [
                      sym("p"),
                      sym("ptr"),
                      [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]]
                    ],
                    [
                      sym("pos_lim"),
                      [sym("vec"), sym("i32"), 8n],
                      [sym("vbcast"), [sym("vec"), sym("i32"), 8n], 1317011456n]
                    ],
                    [
                      sym("sign_bit"),
                      [sym("vec"), sym("i32"), 8n],
                      [sym("vbcast"), [sym("vec"), sym("i32"), 8n], -2147483648n]
                    ],
                    [
                      sym("min_p1"),
                      [sym("vec"), sym("i32"), 8n],
                      [sym("vbcast"), [sym("vec"), sym("i32"), 8n], -2147483647n]
                    ],
                    [sym("bad"), [sym("vec"), sym("i32"), 8n], [sym("vzero"), [sym("vec"), sym("i32"), 8n]]],
                    [sym("a0"), [sym("vec"), sym("f64"), 4n], [sym("vzero"), [sym("vec"), sym("f64"), 4n]]],
                    [sym("a1"), [sym("vec"), sym("f64"), 4n], [sym("vzero"), [sym("vec"), sym("f64"), 4n]]],
                    [sym("k"), sym("i64"), 0n],
                    [sym("n2"), sym("f64"), [sym("f"), 0.0]]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), sym("lim8")],
                    [
                      sym("let"),
                      [
                        [
                          sym("vi"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("p"), 0n]
                        ]
                      ],
                      [
                        sym("set!"),
                        sym("bad"),
                        [
                          sym("vor"),
                          sym("bad"),
                          [
                            sym("vor"),
                            [
                              sym("vor"),
                              [sym("vgt"), sym("vi"), sym("pos_lim")],
                              [sym("vgt"), [sym("vxor"), sym("vi"), sym("sign_bit")], sym("pos_lim")]
                            ],
                            [sym("vgt"), sym("min_p1"), sym("vi")]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("chk_cos"), 0n],
                        [
                          sym("let"),
                          [
                            [
                              sym("vf0"),
                              [sym("vec"), sym("f64"), 4n],
                              [
                                sym("vwiden"),
                                [sym("vec"), sym("f64"), 4n],
                                [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("p"), 0n]
                              ]
                            ],
                            [
                              sym("vf1"),
                              [sym("vec"), sym("f64"), 4n],
                              [
                                sym("vwiden"),
                                [sym("vec"), sym("f64"), 4n],
                                [sym("vload"), [sym("vec"), sym("f32"), 4n], sym("p"), 16n]
                              ]
                            ]
                          ],
                          [sym("set!"), sym("a0"), [sym("vfma"), sym("vf0"), sym("vf0"), sym("a0")]],
                          [sym("set!"), sym("a1"), [sym("vfma"), sym("vf1"), sym("vf1"), sym("a1")]]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 32n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("vmask"), sym("bad")], 0n],
                    [sym("progn"), [sym("vzeroupper")], [sym("ret"), 0n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("chk_cos"), 0n],
                    [
                      sym("let*"),
                      [
                        [sym("wv"), [sym("vec"), sym("f64"), 4n], [sym("vadd"), sym("a0"), sym("a1")]],
                        [
                          sym("lo2"),
                          [sym("vec"), sym("f64"), 2n],
                          [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 0n]
                        ],
                        [
                          sym("hi2"),
                          [sym("vec"), sym("f64"), 2n],
                          [sym("vget"), [sym("vec"), sym("f64"), 2n], sym("wv"), 1n]
                        ]
                      ],
                      [sym("vzeroupper")],
                      [
                        sym("let"),
                        [[sym("hv"), [sym("vec"), sym("f64"), 2n], [sym("vadd"), sym("lo2"), sym("hi2")]]],
                        [
                          sym("set!"),
                          sym("n2"),
                          [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0n], [sym("vget"), sym("f64"), sym("hv"), 1n]]
                        ]
                      ]
                    ],
                    [sym("vzeroupper")]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), sym("dim")],
                    [
                      sym("let*"),
                      [
                        [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 0n]]],
                        [sym("ab"), sym("i64"), [sym("and"), sym("b"), 2147483647n]]
                      ],
                      [
                        sym("if"),
                        [sym("or"), [sym(">"), sym("ab"), 1317011456n], [sym("=="), sym("b"), 2147483648n]],
                        [sym("ret"), 0n]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("chk_cos"), 0n],
                        [
                          sym("let"),
                          [[sym("x"), sym("f64"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("p"), 0n]]]],
                          [sym("set!"), sym("n2"), [sym("fadd"), sym("n2"), [sym("fmul"), sym("x"), sym("x")]]]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 4n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("chk_cos"), 0n],
                    [
                      sym("let"),
                      [
                        [
                          sym("eps"),
                          sym("f64"),
                          [sym("fadd"), [sym("f"), 1.0e-9], [sym("fmul"), [sym("i64->f64"), sym("dim")], [sym("f"), 1.0e-13]]]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("f!="), sym("n2"), sym("n2")],
                          [sym("f<"), sym("n2"), [sym("fsub"), [sym("f"), 0.999999], sym("eps")]],
                          [sym("f>"), sym("n2"), [sym("fadd"), [sym("f"), 1.000001], sym("eps")]]
                        ],
                        [sym("ret"), 0n]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("f<"), sym("n2"), [sym("fadd"), [sym("f"), 0.999999], sym("eps")]],
                          [sym("f>"), sym("n2"), [sym("fsub"), [sym("f"), 1.000001], sym("eps")]]
                        ],
                        [
                          sym("let"),
                          [[sym("en2"), sym("f64"), [sym("call"), "rt_w1d_f32_row_norm2_exact", sym("row_addr"), sym("dim")]]],
                          [
                            sym("if"),
                            [
                              sym("or"),
                              [sym("f!="), sym("en2"), sym("en2")],
                              [sym("f<"), sym("en2"), [sym("f"), 0.999999]],
                              [sym("f>"), sym("en2"), [sym("f"), 1.000001]]
                            ],
                            [sym("ret"), 0n]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("u"), [sym("+"), sym("u"), 1n]]
              ],
              [sym("ret"), 1n]
            ]
          ]
        ],
        [
          sym("aarch64"),
          [
            sym("if"),
            [sym("<"), sym("dim"), 4n],
            [sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
          ],
          [
            sym("let"),
            [
              [sym("rbytes"), sym("i64"), [sym("shl"), sym("dim"), 2n]],
              [sym("lim4"), sym("i64"), [sym("and"), sym("dim"), -4n]],
              [sym("u"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("u"), sym("n")],
              [
                sym("let"),
                [
                  [sym("row_addr"), sym("i64"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]],
                  [
                    sym("p"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("u"), sym("rbytes")]]]
                  ],
                  [
                    sym("pos_lim"),
                    [sym("vec"), sym("i32"), 4n],
                    [sym("vbcast"), [sym("vec"), sym("i32"), 4n], 1317011456n]
                  ],
                  [
                    sym("sign_bit"),
                    [sym("vec"), sym("i32"), 4n],
                    [sym("vbcast"), [sym("vec"), sym("i32"), 4n], -2147483648n]
                  ],
                  [
                    sym("min_p1"),
                    [sym("vec"), sym("i32"), 4n],
                    [sym("vbcast"), [sym("vec"), sym("i32"), 4n], -2147483647n]
                  ],
                  [sym("bad"), [sym("vec"), sym("i32"), 4n], [sym("vzero"), [sym("vec"), sym("i32"), 4n]]],
                  [sym("a0"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]],
                  [sym("a1"), [sym("vec"), sym("f64"), 2n], [sym("vzero"), [sym("vec"), sym("f64"), 2n]]],
                  [sym("k"), sym("i64"), 0n],
                  [sym("n2"), sym("f64"), [sym("f"), 0.0]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("lim4")],
                  [
                    sym("let"),
                    [
                      [
                        sym("vi"),
                        [sym("vec"), sym("i32"), 4n],
                        [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("p"), 0n]
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("bad"),
                      [
                        sym("vor"),
                        sym("bad"),
                        [
                          sym("vor"),
                          [
                            sym("vor"),
                            [sym("vgt"), sym("vi"), sym("pos_lim")],
                            [sym("vgt"), [sym("vxor"), sym("vi"), sym("sign_bit")], sym("pos_lim")]
                          ],
                          [sym("vgt"), sym("min_p1"), sym("vi")]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("chk_cos"), 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("vf0"),
                            [sym("vec"), sym("f64"), 2n],
                            [
                              sym("vwiden"),
                              [sym("vec"), sym("f64"), 2n],
                              [sym("vload"), [sym("vec"), sym("f32"), 2n], sym("p"), 0n]
                            ]
                          ],
                          [
                            sym("vf1"),
                            [sym("vec"), sym("f64"), 2n],
                            [
                              sym("vwiden"),
                              [sym("vec"), sym("f64"), 2n],
                              [sym("vload"), [sym("vec"), sym("f32"), 2n], sym("p"), 8n]
                            ]
                          ]
                        ],
                        [sym("set!"), sym("a0"), [sym("vfma"), sym("vf0"), sym("vf0"), sym("a0")]],
                        [sym("set!"), sym("a1"), [sym("vfma"), sym("vf1"), sym("vf1"), sym("a1")]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 16n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 4n]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("zext"), sym("i64"), [sym("vred"), sym("or"), sym("bad")]], 0n],
                  [sym("ret"), 0n]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("chk_cos"), 0n],
                  [
                    sym("let"),
                    [[sym("hv"), [sym("vec"), sym("f64"), 2n], [sym("vadd"), sym("a0"), sym("a1")]]],
                    [
                      sym("set!"),
                      sym("n2"),
                      [sym("fadd"), [sym("vget"), sym("f64"), sym("hv"), 0n], [sym("vget"), sym("f64"), sym("hv"), 1n]]
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("dim")],
                  [
                    sym("let*"),
                    [
                      [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 0n]]],
                      [sym("ab"), sym("i64"), [sym("and"), sym("b"), 2147483647n]]
                    ],
                    [
                      sym("if"),
                      [sym("or"), [sym(">"), sym("ab"), 1317011456n], [sym("=="), sym("b"), 2147483648n]],
                      [sym("ret"), 0n]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("chk_cos"), 0n],
                      [
                        sym("let"),
                        [[sym("x"), sym("f64"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("p"), 0n]]]],
                        [sym("set!"), sym("n2"), [sym("fadd"), sym("n2"), [sym("fmul"), sym("x"), sym("x")]]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 4n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("chk_cos"), 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("eps"),
                        sym("f64"),
                        [sym("fadd"), [sym("f"), 1.0e-9], [sym("fmul"), [sym("i64->f64"), sym("dim")], [sym("f"), 1.0e-13]]]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("f!="), sym("n2"), sym("n2")],
                        [sym("f<"), sym("n2"), [sym("fsub"), [sym("f"), 0.999999], sym("eps")]],
                        [sym("f>"), sym("n2"), [sym("fadd"), [sym("f"), 1.000001], sym("eps")]]
                      ],
                      [sym("ret"), 0n]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("f<"), sym("n2"), [sym("fadd"), [sym("f"), 0.999999], sym("eps")]],
                        [sym("f>"), sym("n2"), [sym("fsub"), [sym("f"), 1.000001], sym("eps")]]
                      ],
                      [
                        sym("let"),
                        [[sym("en2"), sym("f64"), [sym("call"), "rt_w1d_f32_row_norm2_exact", sym("row_addr"), sym("dim")]]],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("f!="), sym("en2"), sym("en2")],
                            [sym("f<"), sym("en2"), [sym("f"), 0.999999]],
                            [sym("f>"), sym("en2"), [sym("f"), 1.000001]]
                          ],
                          [sym("ret"), 0n]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("u"), [sym("+"), sym("u"), 1n]]
            ],
            [sym("ret"), 1n]
          ]
        ],
        [
          sym("portable"),
          [sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
        ]
      ]
    ]
  ];
}

/** Pure 5-arg builtin entrypoint `(ext-bytes-f32-certify-slab eb byte-off n-nodes dim check-cosine) -> bool`. */
// local
function xaAirRtW1dExtBytesF32CertifyApi(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_ext_bytes_f32_certify_slab",
      [
        [sym("eb"), sym("val")],
        [sym("bo_v"), sym("val")],
        [sym("n_v"), sym("val")],
        [sym("dim_v"), sym("val")],
        [sym("cos_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("we"), sym("i64"), [sym("val->i64"), sym("eb")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("bo_v")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("n_v")]],
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("dim_v")]],
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("cos_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("we"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], -5n], 248n], 64n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), sym("wb"), [sym("or"), sym("wn"), [sym("or"), sym("wd"), sym("wc")]]], 7n],
            0n
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
          [
            sym("let"),
            [
              [sym("bo"), sym("i64"), [sym("sar"), sym("wb"), 3n]],
              [sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3n]],
              [sym("dim"), sym("i64"), [sym("sar"), sym("wd"), 3n]],
              [sym("chk_cos"), sym("i64"), [sym("sar"), sym("wc"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("bo"), 0n],
                [sym(">"), sym("bo"), sym("blen")],
                [sym("<"), sym("n"), 0n],
                [sym("<"), sym("dim"), 0n],
                [sym(">"), sym("dim"), 268435456n]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("n"), 0n], [sym(">"), sym("dim"), 0n]],
              [
                sym("let"),
                [
                  [sym("avail"), sym("i64"), [sym("-"), sym("blen"), sym("bo")]],
                  [sym("rbytes"), sym("i64"), [sym("shl"), sym("dim"), 2n]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("n"), [sym("udiv"), sym("avail"), sym("rbytes")]],
                  [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [sym("+"), 1n, [sym("*"), sym("n"), [sym("+"), [sym("shr"), sym("dim"), 3n], 1n]]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("n"), 0n],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("dim"), 0n],
              [
                sym("ret"),
                [
                  sym("if"),
                  [sym("!="), sym("chk_cos"), 0n],
                  [null],
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("call"),
                  "rt_w1d_f32_certify_slab",
                  [sym("+"), sym("base"), sym("bo")],
                  sym("n"),
                  sym("dim"),
                  sym("chk_cos")
                ],
                0n
              ],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]],
              [sym("ret"), [null]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Heap sift helpers for native zero-alloc `ext-bytes-f32-beam-search` (deterministic `(dist ASC, pk ASC)` order). */
// local
function xaAirRtW1dExtBytesF32BeamHeaps(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_eb_res_up",
      [
        [sym("rp"), sym("i64")],
        [sym("pkb"), sym("i64")],
        [sym("j0"), sym("i64")],
        [sym("d"), sym("f64")],
        [sym("u"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
          [sym("pkp"), sym("ptr"), [sym("i64->ptr"), sym("pkb")]],
          [sym("upk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("u"), 24n]]],
          [sym("j"), sym("i64"), sym("j0")],
          [sym("go"), sym("i64"), 1n]
        ],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("go"), 0n], [sym(">"), sym("j"), 0n]],
          [
            sym("let*"),
            [
              [sym("par"), sym("i64"), [sym("shr"), [sym("-"), sym("j"), 1n], 1n]],
              [sym("pd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("par"), 16n, 0n]],
              [
                sym("pu"),
                sym("i64"),
                [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("par"), 16n, 8n]]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("f>"), sym("d"), sym("pd")],
                [
                  sym("and"),
                  [sym("f=="), sym("d"), sym("pd")],
                  [sym(">"), sym("upk"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("pu"), 24n]]]
                ]
              ],
              [
                sym("progn"),
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 0n, sym("pd")],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 8n, [sym("i64->f64"), sym("pu")]],
                [sym("set!"), sym("j"), sym("par")]
              ],
              [sym("set!"), sym("go"), 0n]
            ]
          ]
        ],
        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 0n, sym("d")],
        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 8n, [sym("i64->f64"), sym("u")]],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_eb_res_down",
      [
        [sym("rp"), sym("i64")],
        [sym("pkb"), sym("i64")],
        [sym("rn"), sym("i64")],
        [sym("j0"), sym("i64")],
        [sym("d"), sym("f64")],
        [sym("u"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
          [sym("pkp"), sym("ptr"), [sym("i64->ptr"), sym("pkb")]],
          [sym("upk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("u"), 24n]]],
          [sym("j"), sym("i64"), sym("j0")],
          [sym("go"), sym("i64"), 1n]
        ],
        [
          sym("while"),
          [sym("!="), sym("go"), 0n],
          [
            sym("let"),
            [[sym("l"), sym("i64"), [sym("+"), [sym("shl"), sym("j"), 1n], 1n]]],
            [
              sym("if"),
              [sym(">="), sym("l"), sym("rn")],
              [sym("set!"), sym("go"), 0n],
              [
                sym("let*"),
                [
                  [sym("r"), sym("i64"), [sym("+"), sym("l"), 1n]],
                  [sym("bd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("l"), 16n, 0n]],
                  [sym("bu"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("l"), 16n, 8n]]],
                  [sym("bpk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("bu"), 24n]]],
                  [sym("bi"), sym("i64"), sym("l")]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("r"), sym("rn")],
                  [
                    sym("let*"),
                    [
                      [sym("rd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("r"), 16n, 0n]],
                      [sym("ru"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("r"), 16n, 8n]]],
                      [sym("rpk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("ru"), 24n]]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("f>"), sym("rd"), sym("bd")],
                        [sym("and"), [sym("f=="), sym("rd"), sym("bd")], [sym(">"), sym("rpk"), sym("bpk")]]
                      ],
                      [
                        sym("progn"),
                        [sym("set!"), sym("bd"), sym("rd")],
                        [sym("set!"), sym("bu"), sym("ru")],
                        [sym("set!"), sym("bpk"), sym("rpk")],
                        [sym("set!"), sym("bi"), sym("r")]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("f>"), sym("bd"), sym("d")],
                    [sym("and"), [sym("f=="), sym("bd"), sym("d")], [sym(">"), sym("bpk"), sym("upk")]]
                  ],
                  [
                    sym("progn"),
                    [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 0n, sym("bd")],
                    [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 8n, [sym("i64->f64"), sym("bu")]],
                    [sym("set!"), sym("j"), sym("bi")]
                  ],
                  [sym("set!"), sym("go"), 0n]
                ]
              ]
            ]
          ]
        ],
        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 0n, sym("d")],
        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 8n, [sym("i64->f64"), sym("u")]],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_eb_cand_up",
      [
        [sym("cp"), sym("i64")],
        [sym("pkb"), sym("i64")],
        [sym("j0"), sym("i64")],
        [sym("d"), sym("f64")],
        [sym("u"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("cp")]],
          [sym("pkp"), sym("ptr"), [sym("i64->ptr"), sym("pkb")]],
          [sym("upk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("u"), 24n]]],
          [sym("j"), sym("i64"), sym("j0")],
          [sym("go"), sym("i64"), 1n]
        ],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("go"), 0n], [sym(">"), sym("j"), 0n]],
          [
            sym("let*"),
            [
              [sym("par"), sym("i64"), [sym("shr"), [sym("-"), sym("j"), 1n], 1n]],
              [sym("pd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("par"), 16n, 0n]],
              [
                sym("pu"),
                sym("i64"),
                [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("par"), 16n, 8n]]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("f<"), sym("d"), sym("pd")],
                [
                  sym("and"),
                  [sym("f=="), sym("d"), sym("pd")],
                  [sym("<"), sym("upk"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("pu"), 24n]]]
                ]
              ],
              [
                sym("progn"),
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 0n, sym("pd")],
                [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 8n, [sym("i64->f64"), sym("pu")]],
                [sym("set!"), sym("j"), sym("par")]
              ],
              [sym("set!"), sym("go"), 0n]
            ]
          ]
        ],
        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 0n, sym("d")],
        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 8n, [sym("i64->f64"), sym("u")]],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_eb_cand_down",
      [
        [sym("cp"), sym("i64")],
        [sym("pkb"), sym("i64")],
        [sym("cn"), sym("i64")],
        [sym("j0"), sym("i64")],
        [sym("d"), sym("f64")],
        [sym("u"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("cp")]],
          [sym("pkp"), sym("ptr"), [sym("i64->ptr"), sym("pkb")]],
          [sym("upk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("u"), 24n]]],
          [sym("j"), sym("i64"), sym("j0")],
          [sym("go"), sym("i64"), 1n]
        ],
        [
          sym("while"),
          [sym("!="), sym("go"), 0n],
          [
            sym("let"),
            [[sym("l"), sym("i64"), [sym("+"), [sym("shl"), sym("j"), 1n], 1n]]],
            [
              sym("if"),
              [sym(">="), sym("l"), sym("cn")],
              [sym("set!"), sym("go"), 0n],
              [
                sym("let*"),
                [
                  [sym("r"), sym("i64"), [sym("+"), sym("l"), 1n]],
                  [sym("bd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("l"), 16n, 0n]],
                  [sym("bu"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("l"), 16n, 8n]]],
                  [sym("bpk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("bu"), 24n]]],
                  [sym("bi"), sym("i64"), sym("l")]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("r"), sym("cn")],
                  [
                    sym("let*"),
                    [
                      [sym("rd"), sym("f64"), [sym("loadx"), sym("f64"), sym("p"), sym("r"), 16n, 0n]],
                      [sym("ru"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("p"), sym("r"), 16n, 8n]]],
                      [sym("rpk"), sym("i64"), [sym("load"), sym("i64"), sym("pkp"), [sym("*"), sym("ru"), 24n]]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("f<"), sym("rd"), sym("bd")],
                        [sym("and"), [sym("f=="), sym("rd"), sym("bd")], [sym("<"), sym("rpk"), sym("bpk")]]
                      ],
                      [
                        sym("progn"),
                        [sym("set!"), sym("bd"), sym("rd")],
                        [sym("set!"), sym("bu"), sym("ru")],
                        [sym("set!"), sym("bpk"), sym("rpk")],
                        [sym("set!"), sym("bi"), sym("r")]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("f<"), sym("bd"), sym("d")],
                    [sym("and"), [sym("f=="), sym("bd"), sym("d")], [sym("<"), sym("bpk"), sym("upk")]]
                  ],
                  [
                    sym("progn"),
                    [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 0n, sym("bd")],
                    [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 8n, [sym("i64->f64"), sym("bu")]],
                    [sym("set!"), sym("j"), sym("bi")]
                  ],
                  [sym("set!"), sym("go"), 0n]
                ]
              ]
            ]
          ]
        ],
        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 0n, sym("d")],
        [sym("storex"), sym("f64"), sym("p"), sym("j"), 16n, 8n, [sym("i64->f64"), sym("u")]],
        [sym("ret")]
      ]
    ]
  ];
}

/** Native zero-alloc layer-0 CSR beam driver for `ext-bytes-f32-beam-search` (reusing `rt_w1d_f32_dots`). */
// local
function xaAirRtW1dExtBytesF32BeamRun(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_eb_beam_stamp",
      [
        [sym("nbrp"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("visp"), sym("i64")],
        [sym("idp"), sym("i64")],
        [sym("n"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("nbrp")]],
          [sym("vp"), sym("ptr"), [sym("i64->ptr"), sym("visp")]],
          [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("idp")]],
          [sym("w"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let"),
            [
              [
                sym("v"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("np"), sym("i"), 4n, 0n]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("v"), 0n], [sym(">="), sym("v"), sym("n")]],
              [sym("ret"), -1n]
            ],
            [
              sym("let*"),
              [
                [sym("wi"), sym("i64"), [sym("shr"), sym("v"), 6n]],
                [sym("bit"), sym("i64"), [sym("shl"), 1n, [sym("and"), sym("v"), 63n]]],
                [sym("old"), sym("i64"), [sym("loadx"), sym("i64"), sym("vp"), sym("wi"), 8n, 0n]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("old"), sym("bit")], 0n],
                [
                  sym("progn"),
                  [sym("storex"), sym("i64"), sym("vp"), sym("wi"), 8n, 0n, [sym("or"), sym("old"), sym("bit")]],
                  [sym("storex"), sym("i32"), sym("ip"), sym("w"), 4n, 0n, [sym("trunc"), sym("i32"), sym("v")]],
                  [sym("set!"), sym("w"), [sym("+"), sym("w"), 1n]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("w")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_eb_beam_merge",
      [
        [sym("rp"), sym("i64")],
        [sym("cp"), sym("i64")],
        [sym("pkb"), sym("i64")],
        [sym("ef"), sym("i64")],
        [sym("ccap"), sym("i64")],
        [sym("rn0"), sym("i64")],
        [sym("cn0"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("idp"), sym("i64")],
        [sym("w"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("rn"), sym("i64"), sym("rn0")],
          [sym("cn"), sym("i64"), sym("cn0")],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("w")],
          [
            sym("let*"),
            [
              [sym("dv"), sym("f64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("bp")], sym("i"), 8n, 0n]],
              [
                sym("v"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4n, 0n]
                ]
              ],
              [
                sym("wd"),
                sym("f64"),
                [
                  sym("if"),
                  [sym(">"), sym("rn"), 0n],
                  [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 0n],
                  [sym("f"), 1.0e+300]
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("f=="), sym("dv"), sym("dv")],
                [sym("or"), [sym("<"), sym("rn"), sym("ef")], [sym("f<="), sym("dv"), sym("wd")]]
              ],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("<"), sym("cn"), sym("ccap")],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w1d_eb_cand_up", sym("cp"), sym("pkb"), sym("cn"), sym("dv"), sym("v")],
                    [sym("set!"), sym("cn"), [sym("+"), sym("cn"), 1n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("rn"), sym("ef")],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w1d_eb_res_up", sym("rp"), sym("pkb"), sym("rn"), sym("dv"), sym("v")],
                    [sym("set!"), sym("rn"), [sym("+"), sym("rn"), 1n]]
                  ],
                  [
                    sym("let*"),
                    [
                      [
                        sym("wu"),
                        sym("i64"),
                        [sym("f64->i64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 8n]]
                      ],
                      [
                        sym("wpk"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkb")], [sym("*"), sym("wu"), 24n]]
                      ],
                      [
                        sym("vpk"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkb")], [sym("*"), sym("v"), 24n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("f<"), sym("dv"), sym("wd")],
                        [sym("and"), [sym("f=="), sym("dv"), sym("wd")], [sym("<"), sym("vpk"), sym("wpk")]]
                      ],
                      [sym("call-void"), "rt_w1d_eb_res_down", sym("rp"), sym("pkb"), sym("rn"), 0n, sym("dv"), sym("v")]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), [sym("or"), [sym("shl"), sym("rn"), 32n], sym("cn")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_eb_beam_run",
      [
        [sym("wq"), sym("i64")],
        [sym("base"), sym("i64")],
        [sym("wm"), sym("i64")],
        [sym("ws"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let*"),
        [
          [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("ids"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048n]]],
          [sym("ma"), sym("i64"), [sym("+"), sym("wm"), 11n]],
          [sym("sa"), sym("i64"), [sym("+"), sym("ws"), 11n]],
          [
            sym("vecb"),
            sym("i64"),
            [sym("+"), sym("base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 0n]]
          ],
          [sym("dim"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 8n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 16n]],
          [
            sym("opos"),
            sym("i64"),
            [sym("+"), sym("base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 24n]]
          ],
          [
            sym("npos"),
            sym("i64"),
            [sym("+"), sym("base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 32n]]
          ],
          [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 40n]],
          [
            sym("pkb"),
            sym("i64"),
            [sym("+"), sym("base"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 48n]]
          ],
          [sym("su"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 56n]],
          [sym("ef"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ma")], 64n]],
          [
            sym("ccap"),
            sym("i64"),
            [sym("f64->i64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("sa")], 16n]]
          ],
          [sym("rp"), sym("i64"), [sym("+"), sym("sa"), 32n]],
          [sym("cp"), sym("i64"), [sym("+"), sym("rp"), [sym("shl"), sym("ef"), 4n]]],
          [sym("vp"), sym("i64"), [sym("+"), sym("cp"), [sym("shl"), sym("ccap"), 4n]]],
          [sym("vw"), sym("i64"), [sym("shr"), [sym("+"), sym("n"), 63n], 6n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("z"), sym("i64"), 0n],
          [sym("rn"), sym("i64"), 1n],
          [sym("cn"), sym("i64"), 1n],
          [sym("go"), sym("i64"), 1n]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [sym("+"), 1n, [sym("+"), sym("vw"), [sym("+"), [sym("shr"), sym("dim"), 4n], 1n]]]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("z"), sym("vw")],
          [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("vp")], sym("z"), 8n, 0n, 0n],
          [sym("set!"), sym("z"), [sym("+"), sym("z"), 1n]]
        ],
        [
          sym("storex"),
          sym("i64"),
          [sym("i64->ptr"), sym("vp")],
          [sym("shr"), sym("su"), 6n],
          8n,
          0n,
          [sym("shl"), 1n, [sym("and"), sym("su"), 63n]]
        ],
        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("ids")], 0n, [sym("trunc"), sym("i32"), sym("su")]],
        [
          sym("call-void"),
          "rt_w1d_f32_dots",
          [sym("+"), sym("wq"), 11n],
          sym("vecb"),
          sym("dim"),
          sym("dim"),
          sym("ids"),
          0n,
          1n,
          sym("buf")
        ],
        [
          sym("let"),
          [[sym("sd"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("buf")], 0n]]],
          [sym("store"), sym("f64"), [sym("i64->ptr"), sym("rp")], 0n, sym("sd")],
          [sym("store"), sym("f64"), [sym("i64->ptr"), sym("rp")], 8n, [sym("i64->f64"), sym("su")]],
          [sym("store"), sym("f64"), [sym("i64->ptr"), sym("cp")], 0n, sym("sd")],
          [sym("store"), sym("f64"), [sym("i64->ptr"), sym("cp")], 8n, [sym("i64->f64"), sym("su")]]
        ],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("go"), 0n], [sym(">"), sym("cn"), 0n]],
          [
            sym("let"),
            [
              [sym("cd"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("cp")], 0n]],
              [
                sym("cu"),
                sym("i64"),
                [sym("f64->i64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("cp")], 8n]]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">="), sym("rn"), sym("ef")],
                [sym("f>"), sym("cd"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 0n]]
              ],
              [sym("set!"), sym("go"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("cn"), [sym("-"), sym("cn"), 1n]],
                [
                  sym("if"),
                  [sym(">"), sym("cn"), 0n],
                  [
                    sym("call-void"),
                    "rt_w1d_eb_cand_down",
                    sym("cp"),
                    sym("pkb"),
                    sym("cn"),
                    0n,
                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("cp")], sym("cn"), 16n, 0n],
                    [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("cp")], sym("cn"), 16n, 8n]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("o0"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("opos")], sym("cu"), 4n, 0n]
                      ]
                    ],
                    [
                      sym("o1"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("opos")], [sym("+"), sym("cu"), 1n], 4n, 0n]
                      ]
                    ],
                    [sym("pos"), sym("i64"), sym("o0")]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym(">"), sym("o0"), sym("o1")], [sym(">"), sym("o1"), sym("e0")]],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("pos"), sym("o1")],
                    [
                      sym("let*"),
                      [
                        [sym("rem"), sym("i64"), [sym("-"), sym("o1"), sym("pos")]],
                        [sym("ck"), sym("i64"), [sym("select"), [sym(">"), sym("rem"), 512n], 512n, sym("rem")]],
                        [
                          sym("w"),
                          sym("i64"),
                          [
                            sym("call"),
                            "rt_w1d_eb_beam_stamp",
                            [sym("+"), sym("npos"), [sym("shl"), sym("pos"), 2n]],
                            sym("ck"),
                            sym("vp"),
                            sym("ids"),
                            sym("n")
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("<"), sym("w"), 0n],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("sb"), 2n],
                        [
                          sym("call-void"),
                          "rt_w1d_sb_charge",
                          [sym("+"), 1n, [sym("*"), sym("ck"), [sym("+"), [sym("shr"), sym("dim"), 4n], 1n]]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym(">"), sym("w"), 0n],
                        [
                          sym("let"),
                          [[sym("rc"), sym("i64"), 0n]],
                          [
                            sym("call-void"),
                            "rt_w1d_f32_dots",
                            [sym("+"), sym("wq"), 11n],
                            sym("vecb"),
                            sym("dim"),
                            sym("dim"),
                            sym("ids"),
                            0n,
                            sym("w"),
                            sym("buf")
                          ],
                          [
                            sym("set!"),
                            sym("rc"),
                            [
                              sym("call"),
                              "rt_w1d_eb_beam_merge",
                              sym("rp"),
                              sym("cp"),
                              sym("pkb"),
                              sym("ef"),
                              sym("ccap"),
                              sym("rn"),
                              sym("cn"),
                              sym("buf"),
                              sym("ids"),
                              sym("w")
                            ]
                          ],
                          [sym("set!"), sym("rn"), [sym("shr"), sym("rc"), 32n]],
                          [sym("set!"), sym("cn"), [sym("and"), sym("rc"), 4294967295n]]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 512n]]
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("m"), sym("i64"), [sym("-"), sym("rn"), 1n]]],
          [
            sym("while"),
            [sym(">"), sym("m"), 0n],
            [
              sym("let"),
              [
                [sym("td"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 0n]],
                [sym("tu"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rp")], 8n]],
                [sym("md"), sym("f64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rp")], sym("m"), 16n, 0n]],
                [
                  sym("mu"),
                  sym("i64"),
                  [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rp")], sym("m"), 16n, 8n]]
                ]
              ],
              [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("rp")], sym("m"), 16n, 0n, sym("td")],
              [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("rp")], sym("m"), 16n, 8n, sym("tu")],
              [sym("call-void"), "rt_w1d_eb_res_down", sym("rp"), sym("pkb"), sym("m"), 0n, sym("md"), sym("mu")]
            ],
            [sym("set!"), sym("m"), [sym("-"), sym("m"), 1n]]
          ]
        ],
        [sym("store"), sym("f64"), [sym("i64->ptr"), sym("sa")], 0n, [sym("i64->f64"), sym("rn")]],
        [sym("store"), sym("f64"), [sym("i64->ptr"), sym("sa")], 8n, [sym("f"), 0.0]],
        [sym("ret"), 1n]
      ]
    ]
  ];
}

/** Complete routine list merged into `xa-air-rt-w1d-routines`. */
export function xaAirRtW1dSivRoutines(): unknown {
  return xaAirRtFlattenData(
    [
      xaAirRtW1dSivCore(),
      xaAirRtW1dSivDrivers(),
      xaAirRtW1dSslotCore(),
      xaAirRtW1dSslotRead(),
      xaAirRtW1dSslotHmacCore(),
      xaAirRtW1dSslotBuiltins(),
      xaAirRtW1dSslotGcmSync(),
      xaAirRtW1dSslotGcmCache(),
      xaAirRtW1dSslotGcmAcq(),
      xaAirRtW1dSslotAead(),
      xaAirRtW1dSslotAeadInto(),
      xaAirRtW1dSslotTls13Core(),
      xaAirRtW1dSslotTls13Ops(),
      xaAirRtW1dSslotKdf(),
      xaAirRtW1dKeccakAvx512(),
      xaAirRtW1dExtBytesCore(),
      xaAirRtW1dExtBytesOps(),
      xaAirRtW1dExtBytesOpsB(),
      xaAirRtW1dExtBytesF32DotSimd(),
      xaAirRtW1dExtBytesF32L2Simd(),
      xaAirRtW1dExtBytesF32Api(),
      xaAirRtW1dExtBytesF32BatchApi(),
      xaAirRtW1dF32DotsSeqX64(),
      xaAirRtW1dExtBytesF32CertifySc(),
      xaAirRtW1dExtBytesF32CertifySimd(),
      xaAirRtW1dExtBytesF32CertifyApi(),
      xaAirRtW1dExtBytesF32BeamHeaps(),
      xaAirRtW1dExtBytesF32BeamRun(),
      xaAirRtW1dExtBytesF32BeamApi(),
      xaAirRtW1dExtBytesPrescan()
    ],
    null
  );
}

