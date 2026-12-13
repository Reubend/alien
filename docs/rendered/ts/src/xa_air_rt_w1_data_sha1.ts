// [Alien pure view (ts) | 13 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)

/** Serialize a list of unsigned 32-bit integers into little-endian bytes for static .rodata. */
// local
function xaAirRtW1dSha1U32Bytes(ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return reverse(acc);
  } else {
    const w = head(ws);
    return xaAirRtW1dSha1U32Bytes(tail(ws), cons(
      ((w >> 24n) & 255n),
      cons(((w >> 16n) & 255n), cons(((w >> 8n) & 255n), cons((w & 255n), acc)))
    ));
  }
}

/** Static FIPS 180-4 Section 5.3.1 SHA-1 initial hash values H0..H4 in native little-endian u32 order. */
export function xaAirRtW1dSha1Data(): unknown {
  return [
    [
      sym("data"),
      "rt_d_sha1_iv",
      "raw",
      xaAirRtW1dSha1U32Bytes([1732584193n, 4023233417n, 2562383102n, 271733878n, 3285377520n], null)
    ]
  ];
}

/** Emit the core state-update pair for one SHA-1 round `rnd` using current schedule word `w`. */
// local
function xaAirRtW1dSha1Step(rnd: unknown, va: unknown, vb: unknown, vc: unknown, vd: unknown, ve: unknown): unknown {
  const fexpr = ((rnd < 20n) ? [sym("xor"), vd, [sym("and"), vb, [sym("xor"), vc, vd]]] : ((rnd < 40n) ? [sym("xor"), vb, [sym("xor"), vc, vd]] : ((rnd < 60n) ? [sym("or"), [sym("and"), vb, vc], [sym("and"), vd, [sym("or"), vb, vc]]] : [sym("xor"), vb, [sym("xor"), vc, vd]])));
  const kconst = ((rnd < 20n) ? 1518500249n : ((rnd < 40n) ? 1859775393n : ((rnd < 60n) ? -1894007588n : -899497514n)));
  return [
    [
      sym("set!"),
      ve,
      [
        sym("+"),
        [sym("+"), [sym("+"), ve, [sym("rotr32"), va, 27n]], [sym("+"), fexpr, kconst]],
        sym("w")
      ]
    ],
    [sym("set!"), vb, [sym("rotr32"), vb, 2n]]
  ];
}

/** Emit cyclic 16-word message-schedule expansion and state update for SHA-1 round `rnd` in 16..79. */
// local
function xaAirRtW1dSha1SchedStep(rnd: unknown, va: unknown, vb: unknown, vc: unknown, vd: unknown, ve: unknown): unknown {
  const s = (rnd & 15n);
  const i2 = ((s + 2n) & 15n);
  const i8 = ((s + 8n) & 15n);
  const i13 = ((s + 13n) & 15n);
  const wload = [
    sym("set!"),
    sym("w"),
    [
      sym("rotr32"),
      [
        sym("xor"),
        [
          sym("xor"),
          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), (i13 * 4n)]],
          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), (i8 * 4n)]]
        ],
        [
          sym("xor"),
          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), (i2 * 4n)]],
          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), (s * 4n)]]
        ]
      ],
      31n
    ]
  ];
  const step = xaAirRtW1dSha1Step(rnd, va, vb, vc, vd, ve);
  if ((rnd < 77n)) {
    return cons(
      wload,
      cons([sym("store"), sym("i32"), sym("wp"), (s * 4n), [sym("trunc"), sym("i32"), sym("w")]], step)
    );
  } else {
    return cons(wload, step);
  }
}

/** Flatten all 80 unrolled SHA-1 rounds while rotating the five working variable names each step. */
// local
function xaAirRtW1dSha1Rounds(rnd: unknown, stvars: unknown, acc: unknown): unknown {
  if ((rnd >= 80n)) {
    return acc;
  } else {
    const va = nth(0n, stvars);
    const vb = nth(1n, stvars);
    const vc = nth(2n, stvars);
    const vd = nth(3n, stvars);
    const ve = nth(4n, stvars);
    const nst = [ve, va, vb, vc, vd];
    const stmts = ((rnd < 16n) ? (() => {
      const step = xaAirRtW1dSha1Step(rnd, va, vb, vc, vd, ve);
      if (((rnd & 1n) === 0n)) {
        return cons(
          [sym("set!"), sym("qw"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), (rnd * 4n)]]],
          cons(
            [sym("set!"), sym("w"), [sym("shr"), sym("qw"), 32n]],
            cons([sym("store"), sym("i32"), sym("wp"), (rnd * 4n), [sym("trunc"), sym("i32"), sym("w")]], step)
          )
        );
      } else {
        return cons(
          [sym("set!"), sym("w"), sym("qw")],
          cons([sym("store"), sym("i32"), sym("wp"), (rnd * 4n), [sym("trunc"), sym("i32"), sym("w")]], step)
        );
      }
    })() : xaAirRtW1dSha1SchedStep(rnd, va, vb, vc, vd, ve));
    return xaAirRtW1dSha1Rounds((rnd + 1n), nst, xaAppendFast(acc, stmts));
  }
}

/** Fully unrolled constant-time 80-round FIPS 180-4 SHA-1 multi-block compressor `rt_w1d_sha1_compress`. */
// local
function xaAirRtW1dSha1CompressRoutine(): unknown {
  const rounds = xaAirRtW1dSha1Rounds(0n, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e")], null);
  return [
    sym("routine"),
    "rt_w1d_sha1_compress",
    [
      [sym("st"), sym("ptr")],
      [sym("blk"), sym("i64")],
      [sym("nblks"), sym("i64")],
      [sym("wp"), sym("ptr")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
        [sym("rem"), sym("i64"), sym("nblks")],
        [sym("qw"), sym("i64"), 0n],
        [sym("w"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym(">"), sym("rem"), 0n],
        [
          sym("let"),
          [
            [sym("a"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 0n]]],
            [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 4n]]],
            [sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 8n]]],
            [sym("d"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 12n]]],
            [sym("e"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 16n]]]
          ],
          cons(sym("progn"), rounds),
          [
            sym("store"),
            sym("i32"),
            sym("st"),
            0n,
            [
              sym("trunc"),
              sym("i32"),
              [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 0n]], sym("a")]
            ]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("st"),
            4n,
            [
              sym("trunc"),
              sym("i32"),
              [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 4n]], sym("b")]
            ]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("st"),
            8n,
            [
              sym("trunc"),
              sym("i32"),
              [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 8n]], sym("c")]
            ]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("st"),
            12n,
            [
              sym("trunc"),
              sym("i32"),
              [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 12n]], sym("d")]
            ]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("st"),
            16n,
            [
              sym("trunc"),
              sym("i32"),
              [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 16n]], sym("e")]
            ]
          ],
          [sym("set!"), sym("bp"), [sym("ptr+"), sym("bp"), 64n]],
          [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1n]]
        ]
      ]
    ]
  ];
}

/** SHA-1 block-zero helper, HW leaf stub, raw driver and `bytes-sha1` builtin entrypoint. */
// local
function xaAirRtW1dSha1HashRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_sha1_blocks_shani",
      [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")], [sym("nblks"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("hw-sha1")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1d_sha1_zero64",
      [[sym("p"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), sym("p"), 0n, 0n],
      [sym("store"), sym("i64"), sym("p"), 8n, 0n],
      [sym("store"), sym("i64"), sym("p"), 16n, 0n],
      [sym("store"), sym("i64"), sym("p"), 24n, 0n],
      [sym("store"), sym("i64"), sym("p"), 32n, 0n],
      [sym("store"), sym("i64"), sym("p"), 40n, 0n],
      [sym("store"), sym("i64"), sym("p"), 48n, 0n],
      [sym("store"), sym("i64"), sym("p"), 56n, 0n]
    ],
    [
      sym("routine"),
      "rt_w1d_sha1_raw",
      [[sym("mp"), sym("i64")], [sym("mlen"), sym("i64")], [sym("op"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("iv"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha1_iv"]]]],
          [
            sym("shani"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n]
          ],
          [sym("scr"), sym("ptr"), [sym("alloca"), 224n]],
          [sym("st"), sym("ptr"), sym("scr")],
          [sym("wp"), sym("ptr"), [sym("ptr+"), sym("scr"), 24n]],
          [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scr"), 88n]],
          [sym("nfull"), sym("i64"), [sym("shr"), sym("mlen"), 6n]],
          [sym("rem"), sym("i64"), [sym("and"), sym("mlen"), 63n]]
        ],
        [sym("store"), sym("i64"), sym("st"), 0n, [sym("load"), sym("i64"), sym("iv"), 0n]],
        [sym("store"), sym("i64"), sym("st"), 8n, [sym("load"), sym("i64"), sym("iv"), 8n]],
        [sym("store"), sym("i32"), sym("st"), 16n, [sym("load"), sym("i32"), sym("iv"), 16n]],
        [
          sym("if"),
          [sym(">"), sym("nfull"), 0n],
          [
            sym("if"),
            [sym("=="), sym("shani"), 1n],
            [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), sym("mp"), sym("nfull")],
            [sym("call-void"), "rt_w1d_sha1_compress", sym("st"), sym("mp"), sym("nfull"), sym("wp")]
          ]
        ],
        [sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
        [
          sym("if"),
          [sym(">="), sym("rem"), 56n],
          [sym("call-void"), "rt_w1d_sha1_zero64", [sym("ptr+"), sym("blk"), 64n]]
        ],
        [
          sym("if"),
          [sym(">"), sym("rem"), 0n],
          [
            sym("memcpy"),
            sym("blk"),
            [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("shl"), sym("nfull"), 6n]]],
            sym("rem")
          ]
        ],
        [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128n]],
        [
          sym("let"),
          [[sym("nb"), sym("i64"), [sym("if"), [sym(">="), sym("rem"), 56n], 2n, 1n]]],
          [
            sym("store"),
            sym("i64"),
            sym("blk"),
            [sym("-"), [sym("shl"), sym("nb"), 6n], 8n],
            [sym("bswap64"), [sym("shl"), sym("mlen"), 3n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("shani"), 1n],
            [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), [sym("ptr->i64"), sym("blk")], sym("nb")],
            [
              sym("call-void"),
              "rt_w1d_sha1_compress",
              sym("st"),
              [sym("ptr->i64"), sym("blk")],
              sym("nb"),
              sym("wp")
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]]],
          [sym("store"), sym("i32"), sym("o"), 0n, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0n]]],
          [sym("store"), sym("i32"), sym("o"), 4n, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4n]]],
          [sym("store"), sym("i32"), sym("o"), 8n, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8n]]],
          [
            sym("store"),
            sym("i32"),
            sym("o"),
            12n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("o"),
            16n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("shani"), 1n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("st"), 0n, 0n],
            [sym("store"), sym("i64"), sym("st"), 8n, 0n],
            [sym("store"), sym("i64"), sym("st"), 16n, 0n],
            [sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
            [
              sym("if"),
              [sym(">="), sym("rem"), 56n],
              [sym("call-void"), "rt_w1d_sha1_zero64", [sym("ptr+"), sym("blk"), 64n]]
            ]
          ],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 224n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_sha1",
      [[sym("data"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("wd"), sym("i64"), [sym("val->i64"), sym("data")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wd"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [
              sym("+"),
              1n,
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wd"), 2n]], 8n], 6n]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 20n]],
            [sym("od"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data")], 2n]],
            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
          ],
          [
            sym("call-void"),
            "rt_w1d_sha1_raw",
            [sym("+"), sym("od"), 16n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("od")], 8n],
            [sym("+"), sym("oo"), 16n]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** RFC 2104 HMAC-SHA1 raw driver and `bytes-hmac-sha1` builtin entrypoint. */
// local
function xaAirRtW1dHmacSha1Routines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hmac_sha1_raw",
      [
        [sym("kp"), sym("i64")],
        [sym("klen"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("mlen"), sym("i64")],
        [sym("op"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("iv"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha1_iv"]]]],
          [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]],
          [
            sym("shani"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n]
          ],
          [sym("ip_c"), sym("i64"), [sym("load"), sym("i64"), sym("hcp"), 0n]],
          [sym("op_c"), sym("i64"), [sym("load"), sym("i64"), sym("hcp"), 16n]],
          [sym("scr"), sym("ptr"), [sym("alloca"), 408n]],
          [sym("st"), sym("ptr"), sym("scr")],
          [sym("wp"), sym("ptr"), [sym("ptr+"), sym("scr"), 24n]],
          [sym("ipad"), sym("ptr"), [sym("ptr+"), sym("scr"), 88n]],
          [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scr"), 152n]],
          [sym("opad"), sym("ptr"), [sym("ptr+"), sym("scr"), 280n]],
          [sym("oblk"), sym("ptr"), [sym("ptr+"), sym("scr"), 344n]],
          [sym("nfull"), sym("i64"), [sym("shr"), sym("mlen"), 6n]],
          [sym("rem"), sym("i64"), [sym("and"), sym("mlen"), 63n]],
          [sym("j"), sym("i64"), 0n]
        ],
        [sym("call-void"), "rt_w1d_sha1_zero64", sym("ipad")],
        [
          sym("if"),
          [sym(">"), sym("klen"), 64n],
          [sym("call-void"), "rt_w1d_sha1_raw", sym("kp"), sym("klen"), [sym("ptr->i64"), sym("ipad")]],
          [
            sym("if"),
            [sym(">"), sym("klen"), 0n],
            [sym("memcpy"), sym("ipad"), [sym("i64->ptr"), sym("kp")], sym("klen")]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), 64n],
          [
            sym("let"),
            [[sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("ipad"), sym("j")]]],
            [sym("store"), sym("i64"), sym("opad"), sym("j"), [sym("xor"), sym("kw"), sym("op_c")]],
            [sym("store"), sym("i64"), sym("ipad"), sym("j"), [sym("xor"), sym("kw"), sym("ip_c")]]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
        ],
        [sym("store"), sym("i64"), sym("st"), 0n, [sym("load"), sym("i64"), sym("iv"), 0n]],
        [sym("store"), sym("i64"), sym("st"), 8n, [sym("load"), sym("i64"), sym("iv"), 8n]],
        [sym("store"), sym("i32"), sym("st"), 16n, [sym("load"), sym("i32"), sym("iv"), 16n]],
        [sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
        [
          sym("if"),
          [sym(">="), sym("rem"), 56n],
          [sym("call-void"), "rt_w1d_sha1_zero64", [sym("ptr+"), sym("blk"), 64n]]
        ],
        [
          sym("if"),
          [sym(">"), sym("rem"), 0n],
          [
            sym("memcpy"),
            sym("blk"),
            [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("shl"), sym("nfull"), 6n]]],
            sym("rem")
          ]
        ],
        [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128n]],
        [
          sym("let"),
          [[sym("nb"), sym("i64"), [sym("if"), [sym(">="), sym("rem"), 56n], 2n, 1n]]],
          [
            sym("store"),
            sym("i64"),
            sym("blk"),
            [sym("-"), [sym("shl"), sym("nb"), 6n], 8n],
            [sym("bswap64"), [sym("shl"), [sym("+"), sym("mlen"), 64n], 3n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("shani"), 1n],
            [
              sym("if"),
              [sym("=="), sym("nfull"), 0n],
              [
                sym("call-void"),
                "rt_sha1_blocks_shani",
                sym("st"),
                [sym("ptr->i64"), sym("ipad")],
                [sym("+"), sym("nb"), 1n]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), [sym("ptr->i64"), sym("ipad")], 1n],
                [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), sym("mp"), sym("nfull")],
                [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), [sym("ptr->i64"), sym("blk")], sym("nb")]
              ]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_sha1_compress", sym("st"), [sym("ptr->i64"), sym("ipad")], 1n, sym("wp")],
              [
                sym("if"),
                [sym(">"), sym("nfull"), 0n],
                [sym("call-void"), "rt_w1d_sha1_compress", sym("st"), sym("mp"), sym("nfull"), sym("wp")]
              ],
              [
                sym("call-void"),
                "rt_w1d_sha1_compress",
                sym("st"),
                [sym("ptr->i64"), sym("blk")],
                sym("nb"),
                sym("wp")
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_w1d_sha1_zero64", sym("oblk")],
        [
          sym("store"),
          sym("i32"),
          sym("oblk"),
          0n,
          [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0n]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("oblk"),
          4n,
          [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4n]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("oblk"),
          8n,
          [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8n]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("oblk"),
          12n,
          [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12n]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("oblk"),
          16n,
          [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16n]]
        ],
        [sym("store"), sym("i8"), sym("oblk"), 20n, [sym("trunc"), sym("i8"), 128n]],
        [sym("store"), sym("i64"), sym("oblk"), 56n, [sym("bswap64"), 672n]],
        [sym("store"), sym("i64"), sym("st"), 0n, [sym("load"), sym("i64"), sym("iv"), 0n]],
        [sym("store"), sym("i64"), sym("st"), 8n, [sym("load"), sym("i64"), sym("iv"), 8n]],
        [sym("store"), sym("i32"), sym("st"), 16n, [sym("load"), sym("i32"), sym("iv"), 16n]],
        [
          sym("if"),
          [sym("=="), sym("shani"), 1n],
          [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), [sym("ptr->i64"), sym("opad")], 2n],
          [sym("call-void"), "rt_w1d_sha1_compress", sym("st"), [sym("ptr->i64"), sym("opad")], 2n, sym("wp")]
        ],
        [
          sym("let"),
          [[sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]]],
          [sym("store"), sym("i32"), sym("o"), 0n, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0n]]],
          [sym("store"), sym("i32"), sym("o"), 4n, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4n]]],
          [sym("store"), sym("i32"), sym("o"), 8n, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8n]]],
          [
            sym("store"),
            sym("i32"),
            sym("o"),
            12n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("o"),
            16n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("shani"), 1n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("st"), 0n, 0n],
            [sym("store"), sym("i64"), sym("st"), 8n, 0n],
            [sym("store"), sym("i64"), sym("st"), 16n, 0n],
            [sym("call-void"), "rt_w1d_sha1_zero64", sym("ipad")],
            [sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
            [
              sym("if"),
              [sym(">="), sym("rem"), 56n],
              [sym("call-void"), "rt_w1d_sha1_zero64", [sym("ptr+"), sym("blk"), 64n]]
            ],
            [sym("call-void"), "rt_w1d_sha1_zero64", sym("opad")],
            [sym("call-void"), "rt_w1d_sha1_zero64", sym("oblk")]
          ],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 408n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_hmac_sha1",
      [[sym("key"), sym("val")], [sym("msg"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wm"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("let*"),
            [
              [
                sym("klen0"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n]
              ],
              [
                sym("mlen0"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2n]], 8n]
              ],
              [sym("kcost"), sym("i64"), [sym("select"), [sym(">"), sym("klen0"), 64n], sym("klen0"), 0n]]
            ],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("+"), 2n, [sym("shr"), [sym("+"), sym("kcost"), sym("mlen0")], 6n]]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 20n]],
            [sym("ok"), sym("i64"), [sym("-"), [sym("val->i64"), sym("key")], 2n]],
            [sym("om"), sym("i64"), [sym("-"), [sym("val->i64"), sym("msg")], 2n]],
            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
          ],
          [
            sym("call-void"),
            "rt_w1d_hmac_sha1_raw",
            [sym("+"), sym("ok"), 16n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8n],
            [sym("+"), sym("om"), 16n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8n],
            [sym("+"), sym("oo"), 16n]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Portable constant-time AES-128/256 inverse block cipher, AES-128 CBC-MAC, and AES-128 CTR32BE routines. */
// local
function xaAirRtW1dAesBlkSw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_aes_inv_aff",
      [[sym("x"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("r1"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("x"), 1n, -72340172838076674n]],
          [sym("r3"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("x"), 3n, -506381209866536712n]],
          [sym("r6"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("x"), 6n, -4557430888798830400n]]
        ],
        [
          sym("ret"),
          [sym("xor"), [sym("xor"), sym("r1"), sym("r3")], [sym("xor"), sym("r6"), 361700864190383365n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes_inv_sub_bytes",
      [[sym("x"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("a"), sym("i64"), [sym("call"), "rt_w1d_aes_inv_aff", sym("x")]],
          [sym("s"), sym("i64"), [sym("call"), "rt_w1d_aes_sub_bytes", sym("a")]]
        ],
        [sym("ret"), [sym("call"), "rt_w1d_aes_inv_aff", sym("s")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes_dec_sw",
      [
        [sym("rk"), sym("ptr")],
        [sym("nr"), sym("i64")],
        [sym("inp"), sym("i64")],
        [sym("outp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("inp")]],
          [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("outp")]],
          [sym("top"), sym("i64"), [sym("*"), sym("nr"), 16n]]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("st"),
          0n,
          [
            sym("xor"),
            [sym("load"), sym("i64"), sym("ip"), 0n],
            [sym("load"), sym("i64"), sym("rk"), sym("top")]
          ]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("st"),
          8n,
          [
            sym("xor"),
            [sym("load"), sym("i64"), sym("ip"), 8n],
            [sym("load"), sym("i64"), sym("rk"), [sym("+"), sym("top"), 8n]]
          ]
        ],
        [
          sym("let"),
          [[sym("r"), sym("i64"), [sym("-"), sym("nr"), 1n]]],
          [
            sym("while"),
            [sym(">="), sym("r"), 0n],
            [
              sym("let"),
              [[sym("ro"), sym("i64"), [sym("*"), sym("r"), 16n]]],
              [sym("store"), sym("i8"), sym("st"), 16n, [sym("load"), sym("i8"), sym("st"), 0n]],
              [sym("store"), sym("i8"), sym("st"), 17n, [sym("load"), sym("i8"), sym("st"), 13n]],
              [sym("store"), sym("i8"), sym("st"), 18n, [sym("load"), sym("i8"), sym("st"), 10n]],
              [sym("store"), sym("i8"), sym("st"), 19n, [sym("load"), sym("i8"), sym("st"), 7n]],
              [sym("store"), sym("i8"), sym("st"), 20n, [sym("load"), sym("i8"), sym("st"), 4n]],
              [sym("store"), sym("i8"), sym("st"), 21n, [sym("load"), sym("i8"), sym("st"), 1n]],
              [sym("store"), sym("i8"), sym("st"), 22n, [sym("load"), sym("i8"), sym("st"), 14n]],
              [sym("store"), sym("i8"), sym("st"), 23n, [sym("load"), sym("i8"), sym("st"), 11n]],
              [sym("store"), sym("i8"), sym("st"), 24n, [sym("load"), sym("i8"), sym("st"), 8n]],
              [sym("store"), sym("i8"), sym("st"), 25n, [sym("load"), sym("i8"), sym("st"), 5n]],
              [sym("store"), sym("i8"), sym("st"), 26n, [sym("load"), sym("i8"), sym("st"), 2n]],
              [sym("store"), sym("i8"), sym("st"), 27n, [sym("load"), sym("i8"), sym("st"), 15n]],
              [sym("store"), sym("i8"), sym("st"), 28n, [sym("load"), sym("i8"), sym("st"), 12n]],
              [sym("store"), sym("i8"), sym("st"), 29n, [sym("load"), sym("i8"), sym("st"), 9n]],
              [sym("store"), sym("i8"), sym("st"), 30n, [sym("load"), sym("i8"), sym("st"), 6n]],
              [sym("store"), sym("i8"), sym("st"), 31n, [sym("load"), sym("i8"), sym("st"), 3n]],
              [
                sym("store"),
                sym("i64"),
                sym("st"),
                16n,
                [
                  sym("xor"),
                  [sym("call"), "rt_w1d_aes_inv_sub_bytes", [sym("load"), sym("i64"), sym("st"), 16n]],
                  [sym("load"), sym("i64"), sym("rk"), sym("ro")]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("st"),
                24n,
                [
                  sym("xor"),
                  [sym("call"), "rt_w1d_aes_inv_sub_bytes", [sym("load"), sym("i64"), sym("st"), 24n]],
                  [sym("load"), sym("i64"), sym("rk"), [sym("+"), sym("ro"), 8n]]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("r"), 0n],
                [
                  sym("let"),
                  [[sym("c"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [sym("<"), sym("c"), 16n],
                    [
                      sym("let*"),
                      [
                        [
                          sym("a0"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 16n, sym("c")]]]
                        ],
                        [
                          sym("a1"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 17n, sym("c")]]]
                        ],
                        [
                          sym("a2"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 18n, sym("c")]]]
                        ],
                        [
                          sym("a3"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 19n, sym("c")]]]
                        ],
                        [
                          sym("u"),
                          sym("i64"),
                          [
                            sym("call"),
                            "rt_w1d_aes_xtime",
                            [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a0"), sym("a2")]]
                          ]
                        ],
                        [
                          sym("v"),
                          sym("i64"),
                          [
                            sym("call"),
                            "rt_w1d_aes_xtime",
                            [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a1"), sym("a3")]]
                          ]
                        ],
                        [sym("b0"), sym("i64"), [sym("xor"), sym("a0"), sym("u")]],
                        [sym("b1"), sym("i64"), [sym("xor"), sym("a1"), sym("v")]],
                        [sym("b2"), sym("i64"), [sym("xor"), sym("a2"), sym("u")]],
                        [sym("b3"), sym("i64"), [sym("xor"), sym("a3"), sym("v")]],
                        [
                          sym("t0"),
                          sym("i64"),
                          [sym("xor"), [sym("xor"), sym("b0"), sym("b1")], [sym("xor"), sym("b2"), sym("b3")]]
                        ],
                        [sym("x0"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("b0"), sym("b1")]]],
                        [sym("x1"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("b1"), sym("b2")]]],
                        [sym("x2"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("b2"), sym("b3")]]],
                        [sym("x3"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("b3"), sym("b0")]]]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        sym("c"),
                        [sym("trunc"), sym("i8"), [sym("xor"), sym("b0"), [sym("xor"), sym("t0"), sym("x0")]]]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        [sym("+"), sym("c"), 1n],
                        [sym("trunc"), sym("i8"), [sym("xor"), sym("b1"), [sym("xor"), sym("t0"), sym("x1")]]]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        [sym("+"), sym("c"), 2n],
                        [sym("trunc"), sym("i8"), [sym("xor"), sym("b2"), [sym("xor"), sym("t0"), sym("x2")]]]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        [sym("+"), sym("c"), 3n],
                        [sym("trunc"), sym("i8"), [sym("xor"), sym("b3"), [sym("xor"), sym("t0"), sym("x3")]]]
                      ]
                    ],
                    [sym("set!"), sym("c"), [sym("+"), sym("c"), 4n]]
                  ]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("op"), 0n, [sym("load"), sym("i64"), sym("st"), 16n]],
                  [sym("store"), sym("i64"), sym("op"), 8n, [sym("load"), sym("i64"), sym("st"), 24n]]
                ]
              ]
            ],
            [sym("set!"), sym("r"), [sym("-"), sym("r"), 1n]]
          ]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 32n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes_ecb_op",
      [
        [sym("key"), sym("val")],
        [sym("blk"), sym("val")],
        [sym("klen"), sym("i64")],
        [sym("isdec"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("blk")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wb"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n],
            sym("klen")
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n], 16n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_blk"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", 1n]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 16n]],
            [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n]],
            [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("blk")], 2n], 16n]],
            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
            [sym("nr"), sym("i64"), [sym("if"), [sym("=="), sym("klen"), 32n], 14n, 10n]],
            [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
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
              [sym("store"), sym("i64"), sym("ctx"), 24n, sym("nr")],
              [sym("store"), sym("i64"), sym("ctx"), 32n, sym("isdec")],
              [sym("call"), "rt_aead_aes_ecb_hw", [sym("ptr->i64"), sym("ctx")]]
            ],
            [
              sym("let"),
              [[sym("rk"), sym("ptr"), [sym("alloca"), 240n]]],
              [
                sym("if"),
                [sym("=="), sym("nr"), 14n],
                [sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
                [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")]
              ],
              [
                sym("if"),
                [sym("!="), sym("isdec"), 0n],
                [sym("call-void"), "rt_w1d_aes_dec_sw", sym("rk"), sym("nr"), sym("bp"), sym("op")],
                [sym("call-void"), "rt_w1d_aes_enc_sw", sym("rk"), sym("nr"), sym("bp"), sym("op")]
              ],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240n]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes256_ecb_block",
      [[sym("key"), sym("val")], [sym("blk"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_ecb_op", sym("key"), sym("blk"), 32n, 0n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes128_ecb_decrypt_block",
      [[sym("key"), sym("val")], [sym("blk"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_ecb_op", sym("key"), sym("blk"), 16n, 1n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes256_ecb_decrypt_block",
      [[sym("key"), sym("val")], [sym("blk"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_ecb_op", sym("key"), sym("blk"), 32n, 1n]
    ]
  ];
}

/** AES-128 CBC-MAC and AES-128 CTR32BE runtime builtins (`bytes-aes128-cbc-mac`, `bytes-aes128-ctr32be`). */
// local
function xaAirRtW1dAesModeBuiltins(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_bytes_aes128_cbc_mac",
      [[sym("key"), sym("val")], [sym("iv"), sym("val")], [sym("blks"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("iv")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("blks")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wi"), 7n], 2n],
              [sym("!="), [sym("and"), sym("wb"), 7n], 2n]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n], 16n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("ilen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wi"), 2n]], 8n]
            ],
            [
              sym("blen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("!="), sym("ilen"), 16n], [sym("!="), [sym("and"), sym("blen"), 15n], 0n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_blk"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [[sym("nblks"), sym("i64"), [sym("shr"), sym("blen"), 4n]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, sym("nblks")]]
            ],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 16n]],
                [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n]],
                [sym("ivp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("iv")], 2n], 16n]],
                [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("blks")], 2n], 16n]],
                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("fl"), 2n], 0n],
                [
                  sym("let"),
                  [[sym("ctx"), sym("ptr"), [sym("alloca"), 40n]]],
                  [sym("store"), sym("i64"), sym("ctx"), 0n, sym("kp")],
                  [sym("store"), sym("i64"), sym("ctx"), 8n, sym("ivp")],
                  [sym("store"), sym("i64"), sym("ctx"), 16n, sym("bp")],
                  [sym("store"), sym("i64"), sym("ctx"), 24n, sym("nblks")],
                  [sym("store"), sym("i64"), sym("ctx"), 32n, sym("op")],
                  [sym("call"), "rt_aead_aes128_cbcmac_hw", [sym("ptr->i64"), sym("ctx")]]
                ],
                [
                  sym("let"),
                  [[sym("optr"), sym("ptr"), [sym("i64->ptr"), sym("op")]]],
                  [sym("memcpy"), sym("optr"), [sym("i64->ptr"), sym("ivp")], 16n],
                  [
                    sym("if"),
                    [sym(">"), sym("nblks"), 0n],
                    [
                      sym("let"),
                      [
                        [sym("rk"), sym("ptr"), [sym("alloca"), 176n]],
                        [sym("tmp"), sym("ptr"), [sym("alloca"), 16n]],
                        [sym("pos"), sym("i64"), 0n]
                      ],
                      [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")],
                      [
                        sym("while"),
                        [sym("<"), sym("pos"), sym("blen")],
                        [
                          sym("let"),
                          [[sym("cur"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), sym("pos")]]]],
                          [
                            sym("store"),
                            sym("i64"),
                            sym("tmp"),
                            0n,
                            [sym("xor"), [sym("load"), sym("i64"), sym("optr"), 0n], [sym("load"), sym("i64"), sym("cur"), 0n]]
                          ],
                          [
                            sym("store"),
                            sym("i64"),
                            sym("tmp"),
                            8n,
                            [sym("xor"), [sym("load"), sym("i64"), sym("optr"), 8n], [sym("load"), sym("i64"), sym("cur"), 8n]]
                          ],
                          [sym("call-void"), "rt_w1d_aes_enc_sw", sym("rk"), 10n, [sym("ptr->i64"), sym("tmp")], sym("op")]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16n]]
                      ],
                      [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 16n],
                      [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 176n]
                    ]
                  ]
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
      "rt_b_bytes_aes128_ctr32be",
      [[sym("key"), sym("val")], [sym("iv"), sym("val")], [sym("data"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("iv")]],
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("data")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wi"), 7n], 2n],
              [sym("!="), [sym("and"), sym("wd"), 7n], 2n]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n], 16n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wi"), 2n]], 8n], 16n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_blk"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("dlen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wd"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("dlen"), 4n]]]
          ],
          [sym("if"), [sym("=="), sym("dlen"), 0n], [sym("ret"), [sym("call"), "rt_str_alloc", 0n]]],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("dlen")]],
              [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n]],
              [sym("ivp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("iv")], 2n], 16n]],
              [sym("dp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("data")], 2n], 16n]],
              [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
              [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("fl"), 2n], 0n],
              [
                sym("let"),
                [[sym("ctx"), sym("ptr"), [sym("alloca"), 40n]]],
                [sym("store"), sym("i64"), sym("ctx"), 0n, sym("kp")],
                [sym("store"), sym("i64"), sym("ctx"), 8n, sym("ivp")],
                [sym("store"), sym("i64"), sym("ctx"), 16n, sym("dp")],
                [sym("store"), sym("i64"), sym("ctx"), 24n, sym("dlen")],
                [sym("store"), sym("i64"), sym("ctx"), 32n, sym("op")],
                [sym("call"), "rt_aead_aes128_ctr_hw", [sym("ptr->i64"), sym("ctx")]]
              ],
              [
                sym("let"),
                [
                  [sym("rk"), sym("ptr"), [sym("alloca"), 176n]],
                  [sym("ctr"), sym("ptr"), [sym("alloca"), 16n]],
                  [sym("ks"), sym("ptr"), [sym("alloca"), 16n]],
                  [sym("pos"), sym("i64"), 0n]
                ],
                [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")],
                [sym("memcpy"), sym("ctr"), [sym("i64->ptr"), sym("ivp")], 16n],
                [
                  sym("while"),
                  [sym("<"), sym("pos"), sym("dlen")],
                  [
                    sym("call-void"),
                    "rt_w1d_aes_enc_sw",
                    sym("rk"),
                    10n,
                    [sym("ptr->i64"), sym("ctr")],
                    [sym("ptr->i64"), sym("ks")]
                  ],
                  [
                    sym("let"),
                    [[sym("rem"), sym("i64"), [sym("-"), sym("dlen"), sym("pos")]], [sym("j"), sym("i64"), 0n]],
                    [
                      sym("if"),
                      [sym(">="), sym("rem"), 16n],
                      [
                        sym("let"),
                        [
                          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), sym("pos")]]],
                          [sym("tp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("op"), sym("pos")]]]
                        ],
                        [
                          sym("store"),
                          sym("i64"),
                          sym("tp"),
                          0n,
                          [sym("xor"), [sym("load"), sym("i64"), sym("sp"), 0n], [sym("load"), sym("i64"), sym("ks"), 0n]]
                        ],
                        [
                          sym("store"),
                          sym("i64"),
                          sym("tp"),
                          8n,
                          [sym("xor"), [sym("load"), sym("i64"), sym("sp"), 8n], [sym("load"), sym("i64"), sym("ks"), 8n]]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16n]]
                      ],
                      [
                        sym("progn"),
                        [
                          sym("while"),
                          [sym("<"), sym("j"), sym("rem")],
                          [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("+"), sym("op"), [sym("+"), sym("pos"), sym("j")]]],
                            0n,
                            [
                              sym("trunc"),
                              sym("i8"),
                              [
                                sym("xor"),
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [
                                    sym("load"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("+"), sym("pos"), sym("j")]]],
                                    0n
                                  ]
                                ],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ks"), sym("j")]]
                              ]
                            ]
                          ],
                          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                        ],
                        [sym("set!"), sym("pos"), sym("dlen")]
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i32"),
                    sym("ctr"),
                    12n,
                    [
                      sym("bswap32"),
                      [
                        sym("trunc"),
                        sym("i32"),
                        [
                          sym("+"),
                          [sym("zext"), sym("i64"), [sym("bswap32"), [sym("load"), sym("i32"), sym("ctr"), 12n]]],
                          1n
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ctr"), 16n],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 16n],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 176n]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Variable-base 4-bit odd-signed-window P-256 scalar multiplication helper for `i64-vec-ecc` op 16 (e=1). */
// local
function xaAirRtW1dEccVmulRoutine(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_p256_vmul",
      [[sym("sb"), sym("i64")], [sym("kp"), sym("i64")], [sym("hw"), sym("i64")]],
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
          [sym("qt"), sym("ptr"), [sym("alloca"), 512n]],
          [sym("qti"), sym("i64"), [sym("ptr->i64"), sym("qt")]],
          [sym("u"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("z0"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("ny"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("z0i"), sym("i64"), [sym("ptr->i64"), sym("z0")]],
          [sym("nyi"), sym("i64"), [sym("ptr->i64"), sym("ny")]],
          [sym("m"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("m"), 8n],
          [
            sym("memcpy"),
            [sym("ptr+"), sym("qt"), [sym("shl"), sym("m"), 6n]],
            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("sb"), 800n], [sym("*"), sym("m"), 96n]]],
            64n
          ],
          [sym("set!"), sym("m"), [sym("+"), sym("m"), 1n]]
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
            [sym("call-void"), "rt_ecc_lookup_hw", sym("sb"), sym("qti"), 2n, 8n, sym("idx63")],
            [sym("call-void"), "rt_w1d_ecc_lookup", sym("sb"), sym("qti"), 8n, 8n, sym("idx63")]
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
          [[sym("j"), sym("i64"), 62n]],
          [
            sym("while"),
            [sym(">="), sym("j"), 1n],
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
                [sym("idx"), sym("i64"), [sym("and"), [sym("xor"), sym("vj"), [sym("-"), 0n, sym("neg")]], 7n]]
              ],
              [
                sym("if"),
                [sym("!="), sym("hw"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 4n],
                  [sym("call-void"), "rt_ecc_lookup_hw", [sym("+"), sym("sb"), 96n], sym("qti"), 2n, 8n, sym("idx")],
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
                  [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 4n],
                  [sym("call-void"), "rt_w1d_ecc_lookup", [sym("+"), sym("sb"), 96n], sym("qti"), 8n, 8n, sym("idx")],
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
            [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
          ]
        ],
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
            [
              sym("progn"),
              [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 4n],
              [sym("call-void"), "rt_ecc_lookup_hw", [sym("+"), sym("sb"), 192n], sym("qti"), 2n, 8n, sym("idx0")],
              [sym("call-void"), "rt_p256_sub_hw", sym("nyi"), sym("z0i"), [sym("+"), sym("sb"), 224n]]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 4n],
              [
                sym("call-void"),
                "rt_w1d_ecc_lookup",
                [sym("+"), sym("sb"), 192n],
                sym("qti"),
                8n,
                8n,
                sym("idx0")
              ],
              [sym("call-void"), "rt_w1d_ecc_sub", sym("nyi"), sym("z0i"), [sym("+"), sym("sb"), 224n], 1n]
            ]
          ],
          [
            sym("call-void"),
            "rt_w1d_ecc_cmov",
            [sym("+"), sym("sb"), 224n],
            sym("nyi"),
            4n,
            [sym("-"), 0n, sym("neg0")]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("sb"), 256n]],
            [sym("i64->ptr"), [sym("+"), sym("sb"), 672n]],
            32n
          ]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("qt"), 512n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("u"), 32n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ny"), 32n]
      ]
    ]
  ];
}

/** Target stubs for the AES ECB/CBC-MAC/CTR leaves (`a64-p` selects `a64-aead-hw` replacement on Linux AArch64). */
export function xaAirRtW1dAesBlkStubs(a64P: unknown): unknown {
  if (al_truthy(a64P)) {
    return [
      [
        sym("routine"),
        "rt_aead_aes_ecb_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_cbcmac_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_ctr_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ]
    ];
  } else {
    return [
      [
        sym("routine"),
        "rt_aead_aes_ecb_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_cbcmac_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_ctr_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ]
    ];
  }
}

/** Complete SHA-1, HMAC-SHA1, and AES block-mode routine list merged into `xa-air-rt-w1d-routines`. */
export function xaAirRtW1dSha1Routines(): unknown {
  return cons(
    xaAirRtW1dSha1CompressRoutine(),
    xaAppendFast(
      xaAirRtW1dSha1HashRoutines(),
      xaAppendFast(
        xaAirRtW1dHmacSha1Routines(),
        xaAppendFast(
          xaAirRtW1dAesBlkSw(),
          xaAppendFast(xaAirRtW1dAesModeBuiltins(), xaAirRtW1dEccVmulRoutine())
        )
      )
    )
  );
}

