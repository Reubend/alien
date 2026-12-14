// [Alien pure view (ts) | 97 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v: any, i: any): any { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Returns static data forms: fd/adler error messages, 4 KiB CRC32C table, 1 KiB wasm32 IEEE CRC-32 table,
 * and 8 KiB native slicing-by-8 IEEE CRC-32 table.
 */
export function xaAirRtW1fData(): unknown {
  return [
    [sym("data"), "rt_d_w1f_bad_u8v", "string", "fd-*: expected u8-vec"],
    [
      sym("data"),
      "rt_d_w1f_bad_adler_state",
      "string",
      "adler32-*: non-canonical state (expected a, b in 0..65520)"
    ],
    [sym("data"), "rt_d_w1f_bad_adler_len", "string", "adler32-combine: len2 must be non-negative"],
    [sym("data"), "rt_d_w1f_no_hw_media", "string", "ALIEN_NO_HW_MEDIA"],
    [sym("data"), "rt_d_w1f_a64_crc32", "string", "ALIEN_A64_CRC32"],
    [sym("data"), "rt_d_w1f_crc32c_tab", "raw", xaAirRtW1fCrcTableBytes()],
    [sym("data"), "rt_d_w1f_crc32_ieee_t0", "raw", xaAirRtW1fCrcIeeeT0Bytes()],
    [sym("data"), "rt_d_w1f_crc32_ieee_s8", "raw", xaAirRtW1fCrcIeeeS8Bytes()],
    [sym("data"), "rt_d_w1r5_qrecip", "raw", xaAirRtW1r5QrecipBytes()]
  ];
}

/**
 * Translate portable Alien open-flags bitmask to Linux kernel flags, always OR-ing O_CLOEXEC.
 * Portable: 0=RDONLY 1=WRONLY 2=RDWR 4=CREAT 8=EXCL 16=TRUNC 32=APPEND 64=NOFOLLOW 128=NONBLOCK 256=REGONLY.
 * When NONBLOCK or REGONLY is set, also OR O_NOCTTY (256) so opening a tty device never acquires a controlling terminal.
 */
export function xaAirRtW1fOpenFlagsRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_flags",
    [[sym("af"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [[sym("mode"), sym("i64"), [sym("and"), sym("af"), 3n]], [sym("kf"), sym("i64"), sym("mode")]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("af"), 4n], 0n],
        [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 64n]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("af"), 8n], 0n],
        [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 128n]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("af"), 16n], 0n],
        [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 512n]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("af"), 32n], 0n],
        [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 1024n]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("af"), 64n], 0n],
        [
          sym("set!"),
          sym("kf"),
          [sym("or"), sym("kf"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 131072n, 32768n]]
        ]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("af"), 128n], 0n],
        [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 2048n]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("af"), 384n], 0n],
        [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 256n]]
      ],
      [
        sym("ret"),
        [sym("or"), sym("kf"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 524288n, 524288n]]
      ]
    ]
  ];
}

/**
 * Returns the fd-open builtin routine: opens a file by path with portable flags, returns fd or -errno.
 * When portable flag 256 (REGONLY) is set, verifies S_IFREG on the open fd via kernel rt_w1s_stat_fd (zero /proc dep).
 */
export function xaAirRtW1fFdOpenRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_open",
    [[sym("path"), sym("val")], [sym("flags"), sym("val")], [sym("mode"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("path")], 7n], 2n],
      [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
    ],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("flags")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("mode")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
    [
      sym("let*"),
      [
        [sym("af"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flags")], 3n]],
        [sym("am"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("mode")], 3n]],
        [sym("kf"), sym("i64"), [sym("call"), "rt_w1f_flags", sym("af")]],
        [sym("cpath"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n]],
        [sym("rc"), sym("i64"), -4n]
      ],
      [
        sym("while"),
        [sym("=="), sym("rc"), -4n],
        [sym("set!"), sym("rc"), [sym("sys"), sym("openat"), -100n, sym("cpath"), sym("kf"), sym("am")]]
      ],
      [
        sym("if"),
        [sym("and"), [sym(">="), sym("rc"), 0n], [sym("!="), [sym("and"), sym("af"), 256n], 0n]],
        [
          sym("let*"),
          [
            [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
            [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("rc"), sym("st")]],
            [
              sym("fmode"),
              sym("i64"),
              [sym("if"), [sym("<"), sym("src"), 0n], 0n, [sym("load"), sym("i64"), sym("st"), 0n]]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("src"), 0n], [sym("!="), [sym("and"), sym("fmode"), 61440n], 32768n]],
            [sym("progn"), [sym("sys-void"), sym("close"), sym("rc")], [sym("set!"), sym("rc"), -22n]]
          ]
        ]
      ],
      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
    ]
  ];
}

/** Returns fd-close routine: closes an open fd, returns 0 or -errno. */
export function xaAirRtW1fFdCloseRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_close",
    [[sym("fd_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let"),
      [[sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]]],
      [
        sym("if"),
        [sym("u>"), sym("fd"), 2147483647n],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
      ],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), [sym("sys"), sym("close"), sym("fd")]]],
        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
      ]
    ]
  ];
}

/** Returns fd-size routine: fstat on open fd to get st_size, returns size or -errno. */
export function xaAirRtW1fFdSizeRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_size",
    [[sym("fd_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 2n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let"),
      [[sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]]],
      [
        sym("if"),
        [sym("u>"), sym("fd"), 2147483647n],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
      ],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
          [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]]
        ],
        [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]],
        [
          sym("let"),
          [[sym("fsize"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8n]]],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">="), sym("fsize"), -1152921504606846976n],
              [sym("<="), sym("fsize"), 1152921504606846975n]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("fsize"), 3n]]],
            [sym("tailcall"), "rt_i64_to_val", sym("fsize")]
          ]
        ]
      ]
    ]
  ];
}

/** Returns fd-pread routine: positional read of up to len bytes, returns string. */
export function xaAirRtW1fFdPreadRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_pread",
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
        [sym("rlen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3n]],
        [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]]
      ],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("off"), 0n], [sym("u>"), sym("fd"), 2147483647n]],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [sym("<"), sym("rlen"), 0n],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [sym("if"), [sym("=="), sym("rlen"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
      [
        sym("if"),
        [sym("u>"), sym("rlen"), 67108864n],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("rlen")]],
          [sym("buf"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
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
                  [sym("+"), sym("off"), sym("done")]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [
              sym("if"),
              [sym("<"), sym("rc"), 0n],
              [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
            ],
            [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
            [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("done"), sym("rlen")],
          [
            sym("if"),
            [sym("=="), sym("done"), 0n],
            [sym("ret"), [sym("data"), "rt_d_empty"]],
            [
              sym("let"),
              [[sym("shrunk"), sym("val"), [sym("call"), "rt_str_alloc", sym("done")]]],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("shrunk")], 2n], 16n]],
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                sym("done")
              ],
              [sym("ret"), sym("shrunk")]
            ]
          ]
        ],
        [sym("ret"), sym("out")]
      ]
    ]
  ];
}

/** Returns fd-pwrite routine: positional write of string data, returns bytes written or -errno. */
export function xaAirRtW1fFdPwriteRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_pwrite",
    [[sym("fd_v"), sym("val")], [sym("data_v"), sym("val")], [sym("off_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("data_v")], 7n], 2n],
      [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
    ],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
        [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
        [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data_v")], 2n]],
        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8n]],
        [sym("buf"), sym("i64"), [sym("+"), sym("co"), 16n]],
        [sym("done"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [sym("u>"), sym("fd"), 2147483647n],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
      ],
      [sym("if"), [sym("<"), sym("off"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]],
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
                [sym("+"), sym("off"), sym("done")]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]],
          [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
          [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
        ]
      ],
      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("done"), 3n]]]
    ]
  ];
}

/** Returns fd-write-append routine: appends data via write(2) on O_APPEND fd, returns bytes or -errno. */
export function xaAirRtW1fFdWriteAppendRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_write_append",
    [[sym("fd_v"), sym("val")], [sym("data_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("data_v")], 7n], 2n],
      [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
    ],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
        [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data_v")], 2n]],
        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8n]],
        [sym("buf"), sym("i64"), [sym("+"), sym("co"), 16n]],
        [sym("done"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [sym("u>"), sym("fd"), 2147483647n],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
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
                sym("write"),
                sym("fd"),
                [sym("+"), sym("buf"), sym("done")],
                [sym("-"), sym("slen"), sym("done")]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]],
          [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
          [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
        ]
      ],
      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("done"), 3n]]]
    ]
  ];
}

/** Returns fd-pread-u8 routine: positional read into a fresh u8-vec. */
export function xaAirRtW1fFdPreadU8Routine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_pread_u8",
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
        [sym("rlen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3n]],
        [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<"), sym("off"), 0n],
          [sym("<"), sym("rlen"), 0n],
          [sym("u>"), sym("fd"), 2147483647n]
        ],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [sym("=="), sym("rlen"), 0n],
        [sym("ret"), [sym("call"), "rt_b_u8_vec_make", [sym("fix-word"), 0n], [sym("fix-word"), 0n]]]
      ],
      [
        sym("if"),
        [sym("u>"), sym("rlen"), 67108864n],
        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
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
          ],
          [sym("base"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("u8v")], 5n], 16n]],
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
                  [sym("+"), sym("base"), sym("done")],
                  [sym("-"), sym("rlen"), sym("done")],
                  [sym("+"), sym("off"), sym("done")]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [
              sym("if"),
              [sym("<"), sym("rc"), 0n],
              [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
            ],
            [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
            [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("obj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("u8v")], 5n]],
            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("done")], 7n], -8n]]
          ],
          [
            sym("if"),
            [
              sym("!="),
              sym("totb"),
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 0n], 8n]
            ],
            [
              sym("let*"),
              [
                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
              ],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 248n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("done")],
              [
                sym("if"),
                [sym(">"), sym("done"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
                    [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("u8v")], 5n], 16n]],
                    sym("done")
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 8n, sym("done")],
          [sym("ret"), sym("u8v")]
        ]
      ]
    ]
  ];
}

/** Returns fd-pwrite-u8 routine: writes len bytes from u8-vec at buf-off to file at file-off. */
export function xaAirRtW1fFdPwriteU8Routine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_pwrite_u8",
    [
      [sym("fd_v"), sym("val")],
      [sym("buf_v"), sym("val")],
      [sym("boff_v"), sym("val")],
      [sym("blen_v"), sym("val")],
      [sym("foff_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("let"),
      [[sym("bw"), sym("i64"), [sym("val->i64"), sym("buf_v")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("bw"), 7n], 5n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("boff_v")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("blen_v")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("foff_v")], 7n], 0n]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("bw"), 5n]]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n], 248n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8n]],
            [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
            [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3n]],
            [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("blen_v")], 3n]],
            [sym("foff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("foff_v")], 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("boff"), 0n],
              [sym("<"), sym("blen"), 0n],
              [sym("u>"), [sym("+"), sym("boff"), sym("blen")], sym("vlen")]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("if"),
            [sym("u>"), sym("fd"), 2147483647n],
            [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
          ],
          [sym("if"), [sym("<"), sym("foff"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]],
          [
            sym("let*"),
            [
              [sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("bw"), 5n], 16n, sym("boff")]],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("done"), sym("blen")],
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
                      [sym("+"), sym("base"), sym("done")],
                      [sym("-"), sym("blen"), sym("done")],
                      [sym("+"), sym("foff"), sym("done")]
                    ]
                  ]
                ],
                [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]],
                [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
                [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
              ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("done"), 3n]]]
          ]
        ]
      ]
    ]
  ];
}

/** Returns fd-fdatasync routine: fdatasync syscall with EINTR retry, returns 0 or -errno. */
export function xaAirRtW1fFdFdatasyncRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_fdatasync",
    [[sym("fd_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
        [sym("rc"), sym("i64"), -4n]
      ],
      [
        sym("if"),
        [sym("u>"), sym("fd"), 2147483647n],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
      ],
      [
        sym("while"),
        [sym("=="), sym("rc"), -4n],
        [sym("set!"), sym("rc"), [sym("sys"), sym("fdatasync"), sym("fd")]]
      ],
      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
    ]
  ];
}

/** Returns fd-ftruncate routine: ftruncate syscall, returns 0 or -errno. */
export function xaAirRtW1fFdFtruncateRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_ftruncate",
    [[sym("fd_v"), sym("val")], [sym("sz_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("sz_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
        [sym("sz"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sz_v")], 3n]],
        [sym("rc"), sym("i64"), -4n]
      ],
      [
        sym("if"),
        [sym("u>"), sym("fd"), 2147483647n],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
      ],
      [
        sym("while"),
        [sym("=="), sym("rc"), -4n],
        [sym("set!"), sym("rc"), [sym("sys"), sym("ftruncate"), sym("fd"), sym("sz")]]
      ],
      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
    ]
  ];
}

/**
 * Shared fd-fallocate body: Linux fallocate(fd, mode, off, len) with EINTR retry, returning 0 or -errno (-EBADF for
 * an fd outside 0..2^31-1, -EINVAL for off < 0 or len <= 0, -ENOSYS on the Apple/Windows PAL).
 */
export function xaAirRtW1fFallocateRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_fallocate",
    [
      [sym("fd_v"), sym("val")],
      [sym("off_v"), sym("val")],
      [sym("len_v"), sym("val")],
      [sym("mode"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
        [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
        [sym("n"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3n]],
        [sym("rc"), sym("i64"), -4n]
      ],
      [
        sym("if"),
        [sym("u>"), sym("fd"), 2147483647n],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
      ],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("off"), 0n], [sym("<="), sym("n"), 0n]],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
      ],
      [
        sym("while"),
        [sym("=="), sym("rc"), -4n],
        [
          sym("set!"),
          sym("rc"),
          [sym("sys"), sym("fallocate"), sym("fd"), sym("mode"), sym("off"), sym("n")]
        ]
      ],
      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
    ]
  ];
}

/** Returns fd-fallocate routine: mode 0 reserves the range and zero-extends the file size past it. */
export function xaAirRtW1fFdFallocateRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_fallocate",
    [[sym("fd_v"), sym("val")], [sym("off_v"), sym("val")], [sym("len_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("tailcall"), "rt_w1f_fallocate", sym("fd_v"), sym("off_v"), sym("len_v"), 0n]
  ];
}

/** Returns fd-fallocate-keep-size routine: FALLOC_FL_KEEP_SIZE (1) reserves blocks without moving EOF. */
export function xaAirRtW1fFdFallocateKeepRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_fallocate_keep_size",
    [[sym("fd_v"), sym("val")], [sym("off_v"), sym("val")], [sym("len_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("tailcall"), "rt_w1f_fallocate", sym("fd_v"), sym("off_v"), sym("len_v"), 1n]
  ];
}

/** Returns fd-fsync-dir routine: opens dir O_RDONLY|O_DIRECTORY|O_CLOEXEC, fsync, close. */
export function xaAirRtW1fFdFsyncDirRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_fsync_dir",
    [[sym("path"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("path")], 7n], 2n],
      [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
    ],
    [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
    [
      sym("let*"),
      [
        [sym("cpath"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n]],
        [sym("oflags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 589824n, 540672n]],
        [sym("fd"), sym("i64"), -4n]
      ],
      [
        sym("while"),
        [sym("=="), sym("fd"), -4n],
        [sym("set!"), sym("fd"), [sym("sys"), sym("openat"), -100n, sym("cpath"), sym("oflags"), 0n]]
      ],
      [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("fd"), 3n]]]],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), -4n]],
        [
          sym("while"),
          [sym("=="), sym("rc"), -4n],
          [sym("set!"), sym("rc"), [sym("sys"), sym("fsync"), sym("fd")]]
        ],
        [sym("sys-void"), sym("close"), sym("fd")],
        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
      ]
    ]
  ];
}

/**
 * Returns fd-flock routine: flock syscall with portable op mapping, EINTR retry, returns 0 or -errno.
 * Portable ops: 1=LOCK_SH 2=LOCK_EX 4=LOCK_NB 8=LOCK_UN.
 */
export function xaAirRtW1fFdFlockRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_fd_flock",
    [[sym("fd_v"), sym("val")], [sym("op_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 4n],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("op_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3n]],
        [sym("op"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("op_v")], 3n]]
      ],
      [
        sym("if"),
        [sym("u>"), sym("fd"), 2147483647n],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("op"), 0n], [sym("!="), [sym("and"), sym("op"), -16n], 0n]],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
      ],
      [
        sym("let*"),
        [[sym("kop"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("op"), 1n], 0n],
          [sym("set!"), sym("kop"), [sym("or"), sym("kop"), 1n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("op"), 2n], 0n],
          [sym("set!"), sym("kop"), [sym("or"), sym("kop"), 2n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("op"), 4n], 0n],
          [sym("set!"), sym("kop"), [sym("or"), sym("kop"), 4n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("op"), 8n], 0n],
          [sym("set!"), sym("kop"), [sym("or"), sym("kop"), 8n]]
        ],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), -4n]],
          [
            sym("while"),
            [sym("=="), sym("rc"), -4n],
            [sym("set!"), sym("rc"), [sym("sys"), sym("flock"), sym("fd"), sym("kop")]]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
        ]
      ]
    ]
  ];
}

/** Fold 8 reflected CRC32C (polynomial 0x82F63B78) shift steps into c, for the build-time slicing table. */
export function xaAirRtW1fCrcSteps(c: unknown, k: unknown): unknown {
  if ((k >= 8n)) {
    return c;
  } else {
    return xaAirRtW1fCrcSteps((((c & 1n) === 1n) ? ((c >> 1n) ^ 2197175160n) : (c >> 1n)), al_wrap((k + 1n)));
  }
}

/** Build the 256-entry base CRC32C table T0 (byte -> CRC) as a list, accumulating in reverse. */
export function xaAirRtW1fCrcT0(i: unknown, acc: unknown): unknown {
  if ((i >= 256n)) {
    return reverse(acc);
  } else {
    return xaAirRtW1fCrcT0(al_wrap((i + 1n)), cons(xaAirRtW1fCrcSteps(i, 0n), acc));
  }
}

/** Derive the next slicing table Tk[i] = (Tk-1[i] >> 8) ^ T0[Tk-1[i] & 255] from the previous table list. */
export function xaAirRtW1fCrcNext(prev: unknown, t0v: unknown, acc: unknown): unknown {
  if ((prev === null)) {
    return reverse(acc);
  } else {
    const x = head(prev);
    return xaAirRtW1fCrcNext(tail(prev), t0v, cons(((x >> 8n) ^ al_at(t0v, (x & 255n))), acc));
  }
}

/** Append the little-endian bytes of each u32 in ws onto acc (reversed), for the raw slicing-table data. */
export function xaAirRtW1fCrcLeBytes(ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    const w = head(ws);
    return xaAirRtW1fCrcLeBytes(tail(ws), cons(
      ((w >> 24n) & 255n),
      cons(((w >> 16n) & 255n), cons(((w >> 8n) & 255n), cons((w & 255n), acc)))
    ));
  }
}

/** Return the 4 KiB slicing-by-4 CRC32C table (T0..T3, 256 LE u32 each) as a raw byte list for the portable loop. */
export function xaAirRtW1fCrcTableBytes(): unknown {
  const t0 = xaAirRtW1fCrcT0(0n, null);
  const t0v = vec(...t0);
  const t1 = xaAirRtW1fCrcNext(t0, t0v, null);
  const t2 = xaAirRtW1fCrcNext(t1, t0v, null);
  const t3 = xaAirRtW1fCrcNext(t2, t0v, null);
  return reverse(xaAirRtW1fCrcLeBytes(t3, xaAirRtW1fCrcLeBytes(t2, xaAirRtW1fCrcLeBytes(t1, xaAirRtW1fCrcLeBytes(t0, null)))));
}

/**
 * Portable CRC32C over raw bytes, chaining a finished CRC like dbt/crc32c-update: slicing-by-4 over the
 * `rt_d_w1f_crc32c_tab` table, then a byte loop. The fallback on AArch64 and on x86-64 without SSE4.2.
 */
export function xaAirRtW1fCrc32cSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_crc32c_sw",
    [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("crc"), sym("i64"), [sym("xor"), [sym("and"), sym("seed"), 4294967295n], 4294967295n]],
        [sym("tab"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1f_crc32c_tab"]]],
        [sym("pos"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<="), [sym("+"), sym("pos"), 4n], sym("len")],
        [
          sym("let"),
          [
            [
              sym("x"),
              sym("i64"),
              [
                sym("xor"),
                sym("crc"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("pos")]], 0n]
                ]
              ]
            ]
          ],
          [
            sym("set!"),
            sym("crc"),
            [
              sym("xor"),
              [
                sym("xor"),
                [
                  sym("zext"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i32"),
                    [sym("i64->ptr"), [sym("+"), sym("tab"), 3072n]],
                    [sym("shl"), [sym("and"), sym("x"), 255n], 2n]
                  ]
                ],
                [
                  sym("zext"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i32"),
                    [sym("i64->ptr"), [sym("+"), sym("tab"), 2048n]],
                    [sym("shl"), [sym("and"), [sym("shr"), sym("x"), 8n], 255n], 2n]
                  ]
                ]
              ],
              [
                sym("xor"),
                [
                  sym("zext"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i32"),
                    [sym("i64->ptr"), [sym("+"), sym("tab"), 1024n]],
                    [sym("shl"), [sym("and"), [sym("shr"), sym("x"), 16n], 255n], 2n]
                  ]
                ],
                [
                  sym("zext"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("tab")],
                    [sym("shl"), [sym("and"), [sym("shr"), sym("x"), 24n], 255n], 2n]
                  ]
                ]
              ]
            ]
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
              [
                sym("zext"),
                sym("i64"),
                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("pos")]], 0n]
              ]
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
  ];
}

/**
 * CRC32C dispatcher over raw bytes: the SSE4.2 `rt_crc32c_hw` leaf when `rt_has_sse42` is 1, else the portable
 * `rt_crc32c_sw` loop (bit-identical, neither allocates). A flag still 0 (no static-ELF startup probe) is settled
 * first by the leaf's probe mode; the AArch64 stub returns its first argument, 0, so it keeps the portable loop.
 */
export function xaAirRtW1fCrc32cRawRoutine(): unknown {
  return [
    sym("routine"),
    "rt_crc32c_raw",
    [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("impl"),
      [
        sym("static"),
        [
          sym("let"),
          [
            [
              sym("f"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("f"), 3n], 0n],
            [sym("set!"), sym("f"), [sym("call"), "rt_crc32c_hw", 0n, 0n, -1n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("f"), 1n], 0n],
            [sym("tailcall"), "rt_crc32c_hw", [sym("and"), sym("seed"), 4294967295n], sym("base"), sym("len")]
          ],
          [sym("tailcall"), "rt_crc32c_sw", sym("seed"), sym("base"), sym("len")]
        ]
      ],
      [
        sym("apple"),
        [
          sym("let"),
          [
            [
              sym("f"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("f"), 3n], 0n],
            [sym("set!"), sym("f"), [sym("call"), "rt_crc32c_hw", 0n, 0n, -1n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("f"), 1n], 0n],
            [sym("tailcall"), "rt_crc32c_hw", [sym("and"), sym("seed"), 4294967295n], sym("base"), sym("len")]
          ],
          [sym("tailcall"), "rt_crc32c_sw", sym("seed"), sym("base"), sym("len")]
        ]
      ],
      [
        sym("aarch64"),
        [
          sym("let*"),
          [
            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]]],
            [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("f"), 3n], 0n],
            [
              sym("let*"),
              [
                [
                  sym("p_ov"),
                  sym("i64"),
                  [
                    sym("call-ext-raw"),
                    "getenv",
                    0n,
                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1f_a64_crc32"]], 14n]
                  ]
                ],
                [
                  sym("dis"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("p_ov"), 0n],
                      [
                        sym("=="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ov")], 0n]],
                        48n
                      ],
                      [
                        sym("=="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ov")], 1n]],
                        0n
                      ]
                    ],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("hw"),
                  sym("i64"),
                  [sym("if"), [sym("=="), sym("dis"), 0n], [sym("call-ext-raw"), "getauxval", 0n, 16n], 0n]
                ]
              ],
              [
                sym("set!"),
                sym("f"),
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("dis"), 0n], [sym("!="), [sym("and"), sym("hw"), 128n], 0n]],
                  1n,
                  2n
                ]
              ],
              [sym("store-rel"), sym("i64"), sym("p"), 0n, sym("f")]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("f"), 1n], 0n],
            [sym("tailcall"), "rt_crc32c_hw", [sym("and"), sym("seed"), 4294967295n], sym("base"), sym("len")]
          ],
          [sym("tailcall"), "rt_crc32c_sw", sym("seed"), sym("base"), sym("len")]
        ]
      ],
      [
        sym("portable"),
        [
          sym("let"),
          [
            [
              sym("f"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("f"), 3n], 0n],
            [sym("set!"), sym("f"), [sym("call"), "rt_crc32c_hw", 0n, 0n, -1n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("f"), 1n], 0n],
            [sym("tailcall"), "rt_crc32c_hw", [sym("and"), sym("seed"), 4294967295n], sym("base"), sym("len")]
          ],
          [sym("tailcall"), "rt_crc32c_sw", sym("seed"), sym("base"), sym("len")]
        ]
      ]
    ]
  ];
}

/** Pure CRC32C builtin for u8-vec: (crc32c-u8-vec seed buf off len) -> i64. */
export function xaAirRtW1fCrc32cU8VecRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_crc32c_u8_vec",
    [
      [sym("seed_v"), sym("val")],
      [sym("buf_v"), sym("val")],
      [sym("off_v"), sym("val")],
      [sym("len_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("bw"), sym("i64"), [sym("val->i64"), sym("buf_v")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("bw"), 7n], 5n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("seed_v")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7n], 0n]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("bw"), 5n]]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n], 248n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8n]],
            [sym("seed"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("seed_v")], 3n]],
            [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
            [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("off"), 0n],
              [sym("<"), sym("blen"), 0n],
              [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("vlen")]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [[sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("bw"), 5n], 16n, sym("off")]]],
            [
              sym("if"),
              [sym("=="), sym("blen"), 0n],
              [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("seed"), 4294967295n], 3n]]]
            ],
            [
              sym("let"),
              [[sym("crc"), sym("i64"), [sym("call"), "rt_crc32c_raw", sym("seed"), sym("base"), sym("blen")]]],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("crc"), 3n]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Pure CRC32C builtin for str: (crc32c-str seed s off len) -> i64. */
export function xaAirRtW1fCrc32cStrRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_crc32c_str",
    [
      [sym("seed_v"), sym("val")],
      [sym("s_v"), sym("val")],
      [sym("off_v"), sym("val")],
      [sym("len_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("sw"), sym("i64"), [sym("val->i64"), sym("s_v")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("sw"), 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("seed_v")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7n], 0n]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2n]]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]],
          [sym("seed"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("seed_v")], 3n]],
          [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
          [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("off"), 0n],
            [sym("<"), sym("blen"), 0n],
            [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("slen")]
          ],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("sw"), 2n], 16n, sym("off")]]],
          [
            sym("if"),
            [sym("=="), sym("blen"), 0n],
            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("seed"), 4294967295n], 3n]]]
          ],
          [
            sym("let"),
            [[sym("crc"), sym("i64"), [sym("call"), "rt_crc32c_raw", sym("seed"), sym("base"), sym("blen")]]],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("crc"), 3n]]]
          ]
        ]
      ]
    ]
  ];
}

/** Fold 8 reflected IEEE 802.3 CRC-32 (polynomial 0xEDB88320) shift steps into c, for build-time tables. */
export function xaAirRtW1fCrcIeeeSteps(c: unknown, k: unknown): unknown {
  if ((k >= 8n)) {
    return c;
  } else {
    return xaAirRtW1fCrcIeeeSteps((((c & 1n) === 1n) ? ((c >> 1n) ^ 3988292384n) : (c >> 1n)), al_wrap((k + 1n)));
  }
}

/** Build the 256-entry base IEEE CRC-32 table T0 (byte -> CRC) as a list, accumulating in reverse. */
export function xaAirRtW1fCrcIeeeT0(i: unknown, acc: unknown): unknown {
  if ((i >= 256n)) {
    return reverse(acc);
  } else {
    return xaAirRtW1fCrcIeeeT0(al_wrap((i + 1n)), cons(xaAirRtW1fCrcIeeeSteps(i, 0n), acc));
  }
}

/** Return the compact 1 KiB IEEE CRC-32 table T0 (256 LE u32s) for wasm32 so web/WASI bundles stay lean. */
export function xaAirRtW1fCrcIeeeT0Bytes(): unknown {
  return reverse(xaAirRtW1fCrcLeBytes(xaAirRtW1fCrcIeeeT0(0n, null), null));
}

/** Return the 8 KiB slicing-by-8 IEEE CRC-32 table (T0..T7, 256 LE u32 each) for the native portable fallback. */
export function xaAirRtW1fCrcIeeeS8Bytes(): unknown {
  const t0 = xaAirRtW1fCrcIeeeT0(0n, null);
  const t0v = vec(...t0);
  const t1 = xaAirRtW1fCrcNext(t0, t0v, null);
  const t2 = xaAirRtW1fCrcNext(t1, t0v, null);
  const t3 = xaAirRtW1fCrcNext(t2, t0v, null);
  const t4 = xaAirRtW1fCrcNext(t3, t0v, null);
  const t5 = xaAirRtW1fCrcNext(t4, t0v, null);
  const t6 = xaAirRtW1fCrcNext(t5, t0v, null);
  const t7 = xaAirRtW1fCrcNext(t6, t0v, null);
  const __th_1 = null;
  const __th_2 = xaAirRtW1fCrcLeBytes(t0, __th_1);
  const __th_3 = xaAirRtW1fCrcLeBytes(t1, __th_2);
  const __th_4 = xaAirRtW1fCrcLeBytes(t2, __th_3);
  const __th_5 = xaAirRtW1fCrcLeBytes(t3, __th_4);
  const __th_6 = xaAirRtW1fCrcLeBytes(t4, __th_5);
  const __th_7 = xaAirRtW1fCrcLeBytes(t5, __th_6);
  const __th_8 = xaAirRtW1fCrcLeBytes(t6, __th_7);
  const __th_9 = xaAirRtW1fCrcLeBytes(t7, __th_8);
  return reverse(__th_9);
}

/**
 * Hardware leaf stubs for IEEE CRC-32 and Adler-32: replaced by hand-assembled PCLMULQDQ / AVX2 / SSSE3 leaves on
 * x86-64 SysV (`x64-hw-leaf`) and PMULL / NEON leaves on AArch64 (`a64-media-hw`); portable stubs elsewhere.
 */
export function xaAirRtW1fMediaHwProbeRoutine(): unknown {
  return [
    sym("routine"),
    "rt_media_hw_probe",
    [[sym("envp"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
    [sym("ret"), 1n]
  ];
}

/** Hardware IEEE CRC-32 leaf stub (len >= 16): PCLMULQDQ / VPCLMULQDQ on x86-64 SysV, PMULL on AArch64. */
export function xaAirRtW1fCrc32IeeeHwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_crc32_ieee_hw",
    [
      [sym("seed"), sym("i64")],
      [sym("base"), sym("i64")],
      [sym("len"), sym("i64")],
      [sym("mode"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
    [sym("ret"), 0n]
  ];
}

/** Hardware Adler-32 leaf stub (len % 32 == 0 for AVX2 mode 2; len % 16 == 0 for SSSE3/NEON mode 1). */
export function xaAirRtW1fAdler32HwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_adler32_hw",
    [
      [sym("state"), sym("i64")],
      [sym("base"), sym("i64")],
      [sym("len"), sym("i64")],
      [sym("mode"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
    [sym("ret"), 0n]
  ];
}

/**
 * Lazy cached media hardware feature flags: on native targets bit 0 = probed, bit 1 = PCLMULQDQ/PMULL CRC-32,
 * bit 2 = AVX2/NEON Adler-32/R4, bit 3 = SSSE3 Adler-32/R4/CRC-32 tail, bit 4 = VPCLMULQDQ+AVX2 CRC-32
 * (honors ALIEN_NO_HW_MEDIA=1/2/3; uses acquire/release for thread-safe --lib init). On wasm32 returns
 * rt_media_hw_probe(0): 1 when SIMD128 R4 leaves are enabled (default), 0 under --wasm-no-simd.
 */
export function xaAirRtW1fMediaHwFlagsRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_media_hw_flags",
    null,
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("impl"),
      [sym("wasm32"), [sym("ret"), [sym("call"), "rt_media_hw_probe", 0n]]],
      [sym("windows"), [sym("ret"), 1n]],
      [sym("freestanding"), [sym("ret"), 1n]],
      [
        sym("apple"),
        [
          sym("let*"),
          [
            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]]],
            [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]]
          ],
          [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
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
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1f_no_hw_media"]], 14n]
                ]
              ],
              [
                sym("dis"),
                sym("i64"),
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
                  1n,
                  0n
                ]
              ],
              [
                sym("v"),
                sym("i64"),
                [sym("if"), [sym("=="), sym("dis"), 1n], 1n, [sym("if"), [sym("=="), [sym("arch-id")], 1n], 7n, 1n]]
              ]
            ],
            [sym("store-rel"), sym("i64"), sym("p"), 0n, sym("v")],
            [sym("ret"), sym("v")]
          ]
        ]
      ],
      [
        sym("static"),
        [
          sym("let*"),
          [
            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]]],
            [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]]
          ],
          [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
          [
            sym("let"),
            [
              [
                sym("v"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_media_hw_probe",
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
                ]
              ]
            ],
            [sym("store-rel"), sym("i64"), sym("p"), 0n, sym("v")],
            [sym("ret"), sym("v")]
          ]
        ]
      ],
      [
        sym("aarch64"),
        [
          sym("let*"),
          [
            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]]],
            [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]]
          ],
          [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
          [
            sym("let*"),
            [
              [
                sym("envp"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
              ],
              [sym("v"), sym("i64"), 1n]
            ],
            [
              sym("if"),
              [sym("!="), sym("envp"), 0n],
              [sym("set!"), sym("v"), [sym("call"), "rt_media_hw_probe", sym("envp")]],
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
                      [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1f_no_hw_media"]], 14n]
                    ]
                  ],
                  [
                    sym("dis"),
                    sym("i64"),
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
                      1n,
                      0n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("dis"), 0n],
                  [
                    sym("let"),
                    [[sym("hw"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0n, 16n]]],
                    [
                      sym("if"),
                      [sym("or"), [sym("=="), sym("hw"), 0n], [sym("!="), [sym("and"), sym("hw"), 2n], 0n]],
                      [sym("set!"), sym("v"), [sym("if"), [sym("!="), [sym("and"), sym("hw"), 16n], 0n], 7n, 5n]]
                    ]
                  ]
                ]
              ]
            ],
            [sym("store-rel"), sym("i64"), sym("p"), 0n, sym("v")],
            [sym("ret"), sym("v")]
          ]
        ]
      ],
      [
        sym("portable"),
        [
          sym("let*"),
          [
            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]]],
            [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]]
          ],
          [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
          [
            sym("let*"),
            [
              [
                sym("envp"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
              ],
              [sym("v"), sym("i64"), 1n]
            ],
            [
              sym("if"),
              [sym("!="), sym("envp"), 0n],
              [sym("set!"), sym("v"), [sym("call"), "rt_media_hw_probe", sym("envp")]],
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
                      [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1f_no_hw_media"]], 14n]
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
                      [sym("and"), [sym(">="), sym("c0"), 49n], [sym("<="), sym("c0"), 51n]],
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
                    [[sym("hw"), sym("i64"), [sym("call"), "rt_media_hw_probe", 0n]]],
                    [
                      sym("if"),
                      [sym("and"), [sym("=="), sym("c0"), 50n], [sym("=="), sym("c1"), 0n]],
                      [sym("set!"), sym("v"), [sym("and"), sym("hw"), -21n]],
                      [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("c0"), 51n], [sym("=="), sym("c1"), 0n]],
                        [sym("set!"), sym("v"), [sym("and"), sym("hw"), -17n]],
                        [sym("set!"), sym("v"), sym("hw")]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("store-rel"), sym("i64"), sym("p"), 0n, sym("v")],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Portable IEEE 802.3 CRC-32 over raw bytes: compact 1 KiB T0 table on wasm32 (4-byte unrolled Sarwate loop),
 * 8 KiB slicing-by-8 table on native targets, followed by a byte tail loop.
 */
export function xaAirRtW1fCrc32IeeeSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_crc32_ieee_sw",
    [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("impl"),
      [
        sym("wasm32"),
        [
          sym("let*"),
          [
            [sym("crc"), sym("i64"), [sym("xor"), [sym("and"), sym("seed"), 4294967295n], 4294967295n]],
            [sym("tab"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1f_crc32_ieee_t0"]]],
            [sym("p"), sym("i64"), sym("base")],
            [sym("end"), sym("i64"), [sym("+"), sym("base"), sym("len")]],
            [sym("lim4"), sym("i64"), [sym("-"), sym("end"), 3n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("p"), sym("lim4")],
            [
              sym("set!"),
              sym("crc"),
              [
                sym("xor"),
                sym("crc"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 0n]]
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
                    [sym("shl"), [sym("and"), sym("crc"), 255n], 2n]
                  ]
                ]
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
                    [sym("shl"), [sym("and"), sym("crc"), 255n], 2n]
                  ]
                ]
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
                    [sym("shl"), [sym("and"), sym("crc"), 255n], 2n]
                  ]
                ]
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
                    [sym("shl"), [sym("and"), sym("crc"), 255n], 2n]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("p"), [sym("+"), sym("p"), 4n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("p"), sym("end")],
            [
              sym("let"),
              [
                [
                  sym("b"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]]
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
              [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]
            ]
          ],
          [sym("ret"), [sym("xor"), [sym("and"), sym("crc"), 4294967295n], 4294967295n]]
        ]
      ],
      [
        sym("portable"),
        [
          sym("let*"),
          [
            [sym("crc"), sym("i64"), [sym("xor"), [sym("and"), sym("seed"), 4294967295n], 4294967295n]],
            [sym("tbase"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1f_crc32_ieee_s8"]]],
            [sym("p"), sym("i64"), sym("base")],
            [sym("end"), sym("i64"), [sym("+"), sym("base"), sym("len")]],
            [sym("lim8"), sym("i64"), [sym("-"), sym("end"), 7n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("p"), sym("lim8")],
            [
              sym("let*"),
              [
                [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]],
                [sym("lo"), sym("i64"), [sym("xor"), sym("crc"), [sym("and"), sym("w"), 4294967295n]]],
                [sym("hi"), sym("i64"), [sym("shr"), sym("w"), 32n]],
                [
                  sym("c7"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [sym("i64->ptr"), [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), sym("lo"), 255n], 2n]]],
                      7168n
                    ]
                  ]
                ],
                [
                  sym("c6"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [
                        sym("i64->ptr"),
                        [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("lo"), 8n], 255n], 2n]]
                      ],
                      6144n
                    ]
                  ]
                ],
                [
                  sym("c5"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [
                        sym("i64->ptr"),
                        [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("lo"), 16n], 255n], 2n]]
                      ],
                      5120n
                    ]
                  ]
                ],
                [
                  sym("c4"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [
                        sym("i64->ptr"),
                        [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("lo"), 24n], 255n], 2n]]
                      ],
                      4096n
                    ]
                  ]
                ],
                [
                  sym("c3"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [sym("i64->ptr"), [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), sym("hi"), 255n], 2n]]],
                      3072n
                    ]
                  ]
                ],
                [
                  sym("c2"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [
                        sym("i64->ptr"),
                        [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("hi"), 8n], 255n], 2n]]
                      ],
                      2048n
                    ]
                  ]
                ],
                [
                  sym("c1"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [
                        sym("i64->ptr"),
                        [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("hi"), 16n], 255n], 2n]]
                      ],
                      1024n
                    ]
                  ]
                ],
                [
                  sym("c0"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [
                        sym("i64->ptr"),
                        [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("hi"), 24n], 255n], 2n]]
                      ],
                      0n
                    ]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("crc"),
                [
                  sym("xor"),
                  [sym("xor"), [sym("xor"), sym("c7"), sym("c6")], [sym("xor"), sym("c5"), sym("c4")]],
                  [sym("xor"), [sym("xor"), sym("c3"), sym("c2")], [sym("xor"), sym("c1"), sym("c0")]]
                ]
              ],
              [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("p"), sym("end")],
            [
              sym("let"),
              [
                [
                  sym("b"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]]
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
                      [
                        sym("i64->ptr"),
                        [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("xor"), sym("crc"), sym("b")], 255n], 2n]]
                      ],
                      0n
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]
            ]
          ],
          [sym("ret"), [sym("xor"), [sym("and"), sym("crc"), 4294967295n], 4294967295n]]
        ]
      ]
    ]
  ];
}

/**
 * Cold slow-path dispatcher for IEEE CRC-32: initializes shared `rt_media_hw_flags` on first call,
 * handles AArch64 PMULL / PCLMULQDQ-without-SSSE3 (`n16` + SW remainder), or falls back to SW.
 */
export function xaAirRtW1fCrc32IeeeRawSlowRoutine(): unknown {
  return [
    sym("routine"),
    "rt_crc32_ieee_raw_slow",
    [
      [sym("seed"), sym("i64")],
      [sym("base"), sym("i64")],
      [sym("len"), sym("i64")],
      [sym("f"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard"), sym("noinline")],
    [
      sym("if"),
      [sym("=="), sym("f"), 0n],
      [sym("set!"), sym("f"), [sym("call"), "rt_w1f_media_hw_flags"]]
    ],
    [
      sym("if"),
      [sym("=="), [sym("and"), sym("f"), 10n], 10n],
      [
        sym("tailcall"),
        "rt_crc32_ieee_hw",
        [sym("and"), sym("seed"), 4294967295n],
        sym("base"),
        sym("len"),
        sym("f")
      ]
    ],
    [
      sym("if"),
      [sym("!="), [sym("and"), sym("f"), 2n], 0n],
      [
        sym("let*"),
        [
          [sym("n16"), sym("i64"), [sym("and"), sym("len"), -16n]],
          [
            sym("crc"),
            sym("i64"),
            [
              sym("call"),
              "rt_crc32_ieee_hw",
              [sym("and"), sym("seed"), 4294967295n],
              sym("base"),
              sym("n16"),
              sym("f")
            ]
          ],
          [sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("n16")]]
        ],
        [sym("if"), [sym("=="), sym("rem"), 0n], [sym("ret"), sym("crc")]],
        [sym("tailcall"), "rt_crc32_ieee_sw", sym("crc"), [sym("+"), sym("base"), sym("n16")], sym("rem")]
      ]
    ],
    [sym("tailcall"), "rt_crc32_ieee_sw", sym("seed"), sym("base"), sym("len")]
  ];
}

/**
 * IEEE CRC-32 dispatcher over raw bytes: hardware PCLMULQDQ/VPCLMULQDQ or PMULL leaf for >= 16 B spans.
 * Pure tailcall-only hot path reads shared `rt_media_hw_flags` directly with zero frame or spills when
 * PCLMULQDQ+SSSE3 are cached; cold init, AArch64 PMULL, and SW fallback tailcall `rt_crc32_ieee_raw_slow`.
 */
export function xaAirRtW1fCrc32IeeeRawRoutine(): unknown {
  return [
    sym("routine"),
    "rt_crc32_ieee_raw",
    [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("impl"),
      [sym("wasm32"), [sym("tailcall"), "rt_crc32_ieee_sw", sym("seed"), sym("base"), sym("len")]],
      [sym("windows"), [sym("tailcall"), "rt_crc32_ieee_sw", sym("seed"), sym("base"), sym("len")]],
      [
        sym("portable"),
        [
          sym("if"),
          [sym("<"), sym("len"), 16n],
          [sym("tailcall"), "rt_crc32_ieee_sw", sym("seed"), sym("base"), sym("len")]
        ],
        [
          sym("let"),
          [
            [
              sym("f"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("f"), 10n], 10n],
            [
              sym("tailcall"),
              "rt_crc32_ieee_hw",
              [sym("and"), sym("seed"), 4294967295n],
              sym("base"),
              sym("len"),
              sym("f")
            ]
          ],
          [sym("tailcall"), "rt_crc32_ieee_raw_slow", sym("seed"), sym("base"), sym("len"), sym("f")]
        ]
      ]
    ]
  ];
}

/** Cold sandbox-budget helper for IEEE CRC-32 builtins (keeps the normal hot path frameless / zero-spill). */
export function xaAirRtW1fCrc32IeeeSbRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_crc32_ieee_sb",
    [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard"), sym("noinline")],
    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("blen"), 6n]]],
    [
      sym("ret"),
      [
        sym("fix-word"),
        [sym("shl"), [sym("call"), "rt_crc32_ieee_raw", sym("seed"), sym("base"), sym("blen")], 3n]
      ]
    ]
  ];
}

/** Pure IEEE 802.3 CRC-32 builtin for u8-vec: (crc32-ieee-u8-vec seed buf off len) -> i64. */
export function xaAirRtW1fCrc32IeeeU8VecRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_crc32_ieee_u8_vec",
    [
      [sym("seed_v"), sym("val")],
      [sym("buf_v"), sym("val")],
      [sym("off_v"), sym("val")],
      [sym("len_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("bw"), sym("i64"), [sym("val->i64"), sym("buf_v")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("bw"), 7n], 5n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let"),
        [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("bw"), 5n]]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n], 248n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("or"), [sym("val->i64"), sym("seed_v")], [sym("val->i64"), sym("off_v")]],
                [sym("val->i64"), sym("len_v")]
              ],
              7n
            ],
            0n
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8n]],
            [sym("seed"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("seed_v")], 3n]],
            [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
            [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), [sym("or"), sym("off"), sym("blen")], 0n],
              [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("vlen")]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("if"),
            [sym("=="), sym("blen"), 0n],
            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("seed"), 4294967295n], 3n]]]
          ],
          [
            sym("let"),
            [[sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("bw"), 5n], 16n, sym("off")]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("tailcall"), "rt_w1f_crc32_ieee_sb", sym("seed"), sym("base"), sym("blen")]
            ],
            [
              sym("ret"),
              [
                sym("fix-word"),
                [sym("shl"), [sym("call"), "rt_crc32_ieee_raw", sym("seed"), sym("base"), sym("blen")], 3n]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Pure IEEE 802.3 CRC-32 builtin for str: (crc32-ieee-str seed s off len) -> i64. */
export function xaAirRtW1fCrc32IeeeStrRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_crc32_ieee_str",
    [
      [sym("seed_v"), sym("val")],
      [sym("s_v"), sym("val")],
      [sym("off_v"), sym("val")],
      [sym("len_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("sw"), sym("i64"), [sym("val->i64"), sym("s_v")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("sw"), 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("or"), [sym("val->i64"), sym("seed_v")], [sym("val->i64"), sym("off_v")]],
              [sym("val->i64"), sym("len_v")]
            ],
            7n
          ],
          0n
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2n]]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]],
          [sym("seed"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("seed_v")], 3n]],
          [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
          [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), [sym("or"), sym("off"), sym("blen")], 0n],
            [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("slen")]
          ],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("blen"), 0n],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("seed"), 4294967295n], 3n]]]
        ],
        [
          sym("let"),
          [[sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("sw"), 2n], 16n, sym("off")]]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("tailcall"), "rt_w1f_crc32_ieee_sb", sym("seed"), sym("base"), sym("blen")]
          ],
          [
            sym("ret"),
            [
              sym("fix-word"),
              [sym("shl"), [sym("call"), "rt_crc32_ieee_raw", sym("seed"), sym("base"), sym("blen")], 3n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Portable RFC 1950 Adler-32 over raw bytes with NMAX=5552 deferred modulo and 16-byte unrolled inner loop. */
export function xaAirRtW1fAdler32SwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_adler32_sw",
    [[sym("state"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("a"), sym("i64"), [sym("and"), sym("state"), 65535n]],
        [sym("b"), sym("i64"), [sym("shr"), sym("state"), 16n]],
        [sym("p"), sym("i64"), sym("base")],
        [sym("rem"), sym("i64"), sym("len")]
      ],
      [
        sym("while"),
        [sym(">"), sym("rem"), 0n],
        [
          sym("let"),
          [[sym("k"), sym("i64"), [sym("if"), [sym("<"), sym("rem"), 5552n], sym("rem"), 5552n]]],
          [sym("set!"), sym("rem"), [sym("-"), sym("rem"), sym("k")]],
          [
            sym("while"),
            [sym(">="), sym("k"), 16n],
            [
              sym("let"),
              [[sym("q"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 0n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 1n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 2n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 3n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 4n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 5n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 6n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 7n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 8n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 9n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 10n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 11n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 12n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 13n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 14n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
              [
                sym("set!"),
                sym("a"),
                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 15n]]]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]]
            ],
            [sym("set!"), sym("p"), [sym("+"), sym("p"), 16n]],
            [sym("set!"), sym("k"), [sym("-"), sym("k"), 16n]]
          ],
          [
            sym("while"),
            [sym(">"), sym("k"), 0n],
            [
              sym("set!"),
              sym("a"),
              [
                sym("+"),
                sym("a"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]]
              ]
            ],
            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
            [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]],
            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
          ],
          [sym("set!"), sym("a"), [sym("urem"), sym("a"), 65521n]],
          [sym("set!"), sym("b"), [sym("urem"), sym("b"), 65521n]]
        ]
      ],
      [sym("ret"), [sym("or"), [sym("shl"), sym("b"), 16n], sym("a")]]
    ]
  ];
}

/**
 * Adler-32 dispatcher over raw bytes: AVX2 32B/iter or SSSE3 16B/iter on x86-64 SysV, NEON 16B/iter on AArch64,
 * and portable 16-unrolled NMAX=5552 loop for tails and other targets.
 */
export function xaAirRtW1fAdler32RawRoutine(): unknown {
  return [
    sym("routine"),
    "rt_adler32_raw",
    [[sym("state"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("impl"),
      [sym("wasm32"), [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]],
      [sym("windows"), [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]],
      [
        sym("aarch64"),
        [
          sym("if"),
          [sym("<"), sym("len"), 16n],
          [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]
        ],
        [
          sym("let"),
          [[sym("f"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("f"), 4n], 0n],
            [
              sym("let*"),
              [
                [sym("n16"), sym("i64"), [sym("and"), sym("len"), -16n]],
                [sym("st"), sym("i64"), [sym("call"), "rt_adler32_hw", sym("state"), sym("base"), sym("n16"), 1n]],
                [sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("n16")]]
              ],
              [sym("if"), [sym("=="), sym("rem"), 0n], [sym("ret"), sym("st")]],
              [sym("tailcall"), "rt_adler32_sw", sym("st"), [sym("+"), sym("base"), sym("n16")], sym("rem")]
            ]
          ],
          [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]
        ]
      ],
      [
        sym("portable"),
        [
          sym("if"),
          [sym("<"), sym("len"), 16n],
          [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]
        ],
        [
          sym("let"),
          [[sym("f"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
          [
            sym("if"),
            [sym("and"), [sym("!="), [sym("and"), sym("f"), 4n], 0n], [sym(">="), sym("len"), 32n]],
            [
              sym("let*"),
              [
                [sym("n32"), sym("i64"), [sym("and"), sym("len"), -32n]],
                [sym("st"), sym("i64"), [sym("call"), "rt_adler32_hw", sym("state"), sym("base"), sym("n32"), 2n]],
                [sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("n32")]]
              ],
              [sym("if"), [sym("=="), sym("rem"), 0n], [sym("ret"), sym("st")]],
              [sym("tailcall"), "rt_adler32_sw", sym("st"), [sym("+"), sym("base"), sym("n32")], sym("rem")]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("f"), 8n], 0n],
            [
              sym("let*"),
              [
                [sym("n16"), sym("i64"), [sym("and"), sym("len"), -16n]],
                [sym("st"), sym("i64"), [sym("call"), "rt_adler32_hw", sym("state"), sym("base"), sym("n16"), 1n]],
                [sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("n16")]]
              ],
              [sym("if"), [sym("=="), sym("rem"), 0n], [sym("ret"), sym("st")]],
              [sym("tailcall"), "rt_adler32_sw", sym("st"), [sym("+"), sym("base"), sym("n16")], sym("rem")]
            ]
          ],
          [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]
        ]
      ]
    ]
  ];
}

/**
 * Pure RFC 1950 Adler-32 update builtin for str and u8-vec slices: (adler32-update adler s off len) -> i64.
 * Validates canonical state (a, b in 0..65520, no stray high bits) and bounds even when len == 0.
 */
export function xaAirRtW1fAdler32UpdateRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_adler32_update",
    [
      [sym("adler_v"), sym("val")],
      [sym("s_v"), sym("val")],
      [sym("off_v"), sym("val")],
      [sym("len_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("s_v")]],
        [sym("tg"), sym("i64"), [sym("and"), sym("sw"), 7n]],
        [sym("slen"), sym("i64"), 0n],
        [sym("poff"), sym("i64"), 14n]
      ],
      [
        sym("if"),
        [sym("=="), sym("tg"), 2n],
        [
          sym("set!"),
          sym("slen"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2n]], 8n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("tg"), 5n],
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 5n]], 0n], 248n],
              248n
            ]
          ],
          [
            sym("progn"),
            [
              sym("set!"),
              sym("slen"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 5n]], 8n]
            ],
            [sym("set!"), sym("poff"), 11n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("adler_v")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7n], 0n],
          [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7n], 0n]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("state"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("adler_v")], 3n]],
          [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
          [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u>"), sym("state"), 4294967295n],
            [sym(">="), [sym("and"), sym("state"), 65535n], 65521n],
            [sym(">="), [sym("shr"), sym("state"), 16n], 65521n]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_adler_state"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("off"), 0n],
            [sym("<"), sym("blen"), 0n],
            [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("slen")]
          ],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [sym("if"), [sym("=="), sym("blen"), 0n], [sym("ret"), sym("adler_v")]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("blen"), 6n]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("base"),
              sym("i64"),
              [sym("+"), [sym("+"), [sym("val->i64"), sym("s_v")], sym("poff")], sym("off")]
            ],
            [sym("res"), sym("i64"), [sym("call"), "rt_adler32_raw", sym("state"), sym("base"), sym("blen")]]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("res"), 3n]]]
        ]
      ]
    ]
  ];
}

/**
 * Pure RFC 1950 Adler-32 combine builtin: (adler32-combine adler1 adler2 len2) -> i64.
 * Requires canonical adler1/adler2 (a, b in 0..65520) and non-negative fixnum len2 (no 0xffffffff sentinel).
 */
export function xaAirRtW1fAdler32CombineRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_adler32_combine",
    [[sym("a1_v"), sym("val")], [sym("a2_v"), sym("val")], [sym("len2_v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("a1_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("a2_v")], 7n], 0n],
        [sym("!="), [sym("and"), [sym("val->i64"), sym("len2_v")], 7n], 0n]
      ],
      [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
    ],
    [
      sym("let*"),
      [
        [sym("s1"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("a1_v")], 3n]],
        [sym("s2"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("a2_v")], 3n]],
        [sym("len2"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len2_v")], 3n]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("u>"), sym("s1"), 4294967295n],
          [sym(">="), [sym("and"), sym("s1"), 65535n], 65521n],
          [sym(">="), [sym("shr"), sym("s1"), 16n], 65521n],
          [sym("u>"), sym("s2"), 4294967295n],
          [sym(">="), [sym("and"), sym("s2"), 65535n], 65521n],
          [sym(">="), [sym("shr"), sym("s2"), 16n], 65521n]
        ],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_adler_state"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("if"),
        [sym("<"), sym("len2"), 0n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_adler_len"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("rem"), sym("i64"), [sym("urem"), sym("len2"), 65521n]],
          [sym("a1"), sym("i64"), [sym("and"), sym("s1"), 65535n]],
          [sym("sum2"), sym("i64"), [sym("urem"), [sym("*"), sym("rem"), sym("a1")], 65521n]],
          [
            sym("sum1"),
            sym("i64"),
            [sym("+"), [sym("+"), sym("a1"), [sym("and"), sym("s2"), 65535n]], 65520n]
          ]
        ],
        [
          sym("set!"),
          sym("sum2"),
          [
            sym("-"),
            [
              sym("+"),
              [sym("+"), [sym("+"), sym("sum2"), [sym("shr"), sym("s1"), 16n]], [sym("shr"), sym("s2"), 16n]],
              65521n
            ],
            sym("rem")
          ]
        ],
        [
          sym("if"),
          [sym(">="), sym("sum1"), 131042n],
          [sym("set!"), sym("sum1"), [sym("-"), sym("sum1"), 131042n]]
        ],
        [
          sym("if"),
          [sym(">="), sym("sum1"), 65521n],
          [sym("set!"), sym("sum1"), [sym("-"), sym("sum1"), 65521n]]
        ],
        [
          sym("if"),
          [sym(">="), sym("sum2"), 131042n],
          [sym("set!"), sym("sum2"), [sym("-"), sym("sum2"), 131042n]]
        ],
        [
          sym("if"),
          [sym(">="), sym("sum2"), 65521n],
          [sym("set!"), sym("sum2"), [sym("-"), sym("sum2"), 65521n]]
        ],
        [
          sym("ret"),
          [sym("fix-word"), [sym("shl"), [sym("or"), [sym("shl"), sym("sum2"), 16n], sym("sum1")], 3n]]
        ]
      ]
    ]
  ];
}

/** Pure little-endian unsigned 16-bit load from a u8-vec: (u8-vec-u16-at v off) -> i64. */
export function xaAirRtW1fU8VecU16AtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_u8_vec_u16_at",
    [[sym("v"), sym("val")], [sym("off"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("w"), 7n], 5n],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 248n], 248n],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
      ],
      [
        sym("let"),
        [[sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("let"),
          [
            [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("u>"), sym("o"), sym("n")], [sym("u>"), 2n, [sym("-"), sym("n"), sym("o")]]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("ret"),
            [
              sym("fix-word"),
              [
                sym("shl"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("o")]], 11n]
                ],
                3n
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Pure little-endian unsigned 32-bit load from a u8-vec: (u8-vec-u32-at v off) -> i64. */
export function xaAirRtW1fU8VecU32AtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_u8_vec_u32_at",
    [[sym("v"), sym("val")], [sym("off"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("w"), 7n], 5n],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 248n], 248n],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
      ],
      [
        sym("let"),
        [[sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("let"),
          [
            [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("u>"), sym("o"), sym("n")], [sym("u>"), 4n, [sym("-"), sym("n"), sym("o")]]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("ret"),
            [
              sym("fix-word"),
              [
                sym("shl"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("o")]], 11n]
                ],
                3n
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Pure little-endian unsigned 56-bit load from a u8-vec: exact 4+2+1 composition so byte off+7 is never read. */
export function xaAirRtW1fU8VecU56AtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_u8_vec_u56_at",
    [[sym("v"), sym("val")], [sym("off"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("w"), 7n], 5n],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 248n], 248n],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
      ],
      [
        sym("let"),
        [[sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("let"),
          [
            [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("u>"), sym("o"), sym("n")], [sym("u>"), 7n, [sym("-"), sym("n"), sym("o")]]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let*"),
            [
              [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("o")]]],
              [sym("lo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 11n]]],
              [sym("mid"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("p"), 15n]]],
              [sym("hi"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 17n]]]
            ],
            [
              sym("ret"),
              [
                sym("fix-word"),
                [
                  sym("shl"),
                  [sym("or"), [sym("or"), sym("lo"), [sym("shl"), sym("mid"), 32n]], [sym("shl"), sym("hi"), 48n]],
                  3n
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Checked little-endian word store (width 2, 4, or 7) into a u8-vec; validates receiver, bounds, and fixnum val
 * before any copy or write. Width 7 uses exact 4+2+1 stores so byte off+7 is never touched.
 */
export function xaAirRtW1fU8SetWordRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_set_word",
    [
      [sym("v"), sym("val")],
      [sym("off"), sym("val")],
      [sym("val_v"), sym("val")],
      [sym("width"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("w"), 7n], 5n],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 248n], 248n],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
      ],
      [
        sym("let"),
        [[sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("let"),
          [
            [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("o"), sym("n")],
              [sym("u>"), sym("width"), [sym("-"), sym("n"), sym("o")]]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let"),
            [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("wv"), 7n], 0n],
              [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
              sym("let"),
              [
                [sym("raw"), sym("i64"), [sym("sar"), sym("wv"), 3n]],
                [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                [sym("obj"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("affine"), 0n],
                  [sym("!="), sym("sb"), 2n],
                  [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("v")], 5n]], 1n]
                ],
                [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                [
                  sym("let"),
                  [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("n"), 23n], -8n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("sb"), 2n],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("total"), 6n]]]
                  ],
                  [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
                  [
                    sym("let"),
                    [[sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]],
                    [
                      sym("memcpy"),
                      [sym("i64->ptr"), [sym("+"), sym("obj"), 8n]],
                      [sym("i64->ptr"), [sym("+"), sym("src"), 8n]],
                      [sym("-"), sym("total"), 8n]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("obj")],
                      0n,
                      [sym("or"), [sym("shl"), sym("total"), 8n], 248n]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("obj"), 16n], sym("o")]]]],
                [
                  sym("if"),
                  [sym("=="), sym("width"), 2n],
                  [sym("store"), sym("i16"), sym("dp"), 0n, [sym("trunc"), sym("i16"), sym("raw")]],
                  [
                    sym("if"),
                    [sym("=="), sym("width"), 4n],
                    [sym("store"), sym("i32"), sym("dp"), 0n, [sym("trunc"), sym("i32"), sym("raw")]],
                    [
                      sym("progn"),
                      [sym("store"), sym("i32"), sym("dp"), 0n, [sym("trunc"), sym("i32"), sym("raw")]],
                      [sym("store"), sym("i16"), sym("dp"), 4n, [sym("trunc"), sym("i16"), [sym("shr"), sym("raw"), 32n]]],
                      [sym("store"), sym("i8"), sym("dp"), 6n, [sym("trunc"), sym("i8"), [sym("shr"), sym("raw"), 48n]]]
                    ]
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Shared copy-first entry for (u8-vec-set-u16 v off val). */
export function xaAirRtW1fU8VecSetU16Routine(): unknown {
  return [
    sym("routine"),
    "rt_b_u8_vec_set_u16",
    [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 2n, 0n]
  ];
}

/** Affine in-place FBIP entry for (u8-vec-set-u16 v off val). */
export function xaAirRtW1fFbipU8VecSetU16Routine(): unknown {
  return [
    sym("routine"),
    "rt_fbip_u8_vec_set_u16",
    [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 2n, 1n]
  ];
}

/** Shared copy-first entry for (u8-vec-set-u32 v off val). */
export function xaAirRtW1fU8VecSetU32Routine(): unknown {
  return [
    sym("routine"),
    "rt_b_u8_vec_set_u32",
    [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 4n, 0n]
  ];
}

/** Affine in-place FBIP entry for (u8-vec-set-u32 v off val). */
export function xaAirRtW1fFbipU8VecSetU32Routine(): unknown {
  return [
    sym("routine"),
    "rt_fbip_u8_vec_set_u32",
    [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 4n, 1n]
  ];
}

/** Shared copy-first entry for (u8-vec-set-u56 v off val). */
export function xaAirRtW1fU8VecSetU56Routine(): unknown {
  return [
    sym("routine"),
    "rt_b_u8_vec_set_u56",
    [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 7n, 0n]
  ];
}

/** Affine in-place FBIP entry for (u8-vec-set-u56 v off val). */
export function xaAirRtW1fFbipU8VecSetU56Routine(): unknown {
  return [
    sym("routine"),
    "rt_fbip_u8_vec_set_u56",
    [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 7n, 1n]
  ];
}

/**
 * SIMD non-overlapping byte copy for `u8-vec-copy` (`n >= 32`): AVX2 256B/iter on x86-64 (fallback memcpy if no AVX2)
 * and 64B-unrolled NEON `(vec i32 4)` on AArch64 (`Apple Silicon`, Linux/Android ARM64).
 */
export function xaAirRtW1fU8CopyAvxRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_copy_avx",
    [[sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard"), sym("noinline")],
    [
      sym("impl"),
      [
        sym("x86-64"),
        [
          sym("if"),
          [
            sym("=="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
            0n
          ],
          [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("n")],
          [
            sym("progn"),
            [
              sym("let"),
              [
                [sym("dp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("n"), 32n]]]],
                [sym("sp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("s"), [sym("-"), sym("n"), 32n]]]]
              ],
              [
                sym("if"),
                [sym("u<"), sym("n"), 128n],
                [
                  sym("let"),
                  [
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]],
                    [sym("rem"), sym("i64"), sym("n")]
                  ],
                  [
                    sym("if"),
                    [sym("u>="), sym("rem"), 64n],
                    [
                      sym("let"),
                      [
                        [
                          sym("v0"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 0n]
                        ],
                        [
                          sym("v1"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 32n]
                        ]
                      ],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 0n, sym("v0")],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 32n, sym("v1")],
                      [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
                      [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 64n]],
                      [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 64n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u>="), sym("rem"), 32n],
                    [
                      sym("progn"),
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i32"), 8n],
                        sym("dp"),
                        0n,
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 0n]
                      ],
                      [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("rem"), 0n],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i32"), 8n],
                      sym("dp_end"),
                      0n,
                      [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp_end"), 0n]
                    ]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("adv"), sym("i64"), [sym("-"), 32n, [sym("and"), sym("d"), 31n]]],
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), sym("adv")]]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("adv")]]],
                    [sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("adv")]]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i32"), 8n],
                    [sym("i64->ptr"), sym("d")],
                    0n,
                    [sym("vload"), [sym("vec"), sym("i32"), 8n], [sym("i64->ptr"), sym("s")], 0n]
                  ],
                  [
                    sym("while"),
                    [sym("u>="), sym("rem"), 256n],
                    [
                      sym("let"),
                      [
                        [
                          sym("v0"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 0n]
                        ],
                        [
                          sym("v1"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 32n]
                        ],
                        [
                          sym("v2"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 64n]
                        ],
                        [
                          sym("v3"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 96n]
                        ]
                      ],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 0n, sym("v0")],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 32n, sym("v1")],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 64n, sym("v2")],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 96n, sym("v3")]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("v4"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 128n]
                        ],
                        [
                          sym("v5"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 160n]
                        ],
                        [
                          sym("v6"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 192n]
                        ],
                        [
                          sym("v7"),
                          [sym("vec"), sym("i32"), 8n],
                          [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 224n]
                        ]
                      ],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 128n, sym("v4")],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 160n, sym("v5")],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 192n, sym("v6")],
                      [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp"), 224n, sym("v7")]
                    ],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 256n]],
                    [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 256n]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 256n]]
                  ],
                  [
                    sym("while"),
                    [sym("u>="), sym("rem"), 32n],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i32"), 8n],
                      sym("dp"),
                      0n,
                      [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp"), 0n]
                    ],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                    [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 32n]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i32"), 8n],
                    sym("dp_end"),
                    0n,
                    [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp_end"), 0n]
                  ]
                ]
              ],
              [sym("vzeroupper")]
            ]
          ]
        ]
      ],
      [
        sym("aarch64"),
        [
          sym("let"),
          [
            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
            [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]],
            [sym("rem"), sym("i64"), sym("n")],
            [sym("dp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("n"), 16n]]]],
            [sym("sp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("s"), [sym("-"), sym("n"), 16n]]]]
          ],
          [
            sym("while"),
            [sym("u>="), sym("rem"), 64n],
            [
              sym("let"),
              [
                [
                  sym("v0"),
                  [sym("vec"), sym("i32"), 4n],
                  [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sp"), 0n]
                ],
                [
                  sym("v1"),
                  [sym("vec"), sym("i32"), 4n],
                  [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sp"), 16n]
                ],
                [
                  sym("v2"),
                  [sym("vec"), sym("i32"), 4n],
                  [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sp"), 32n]
                ],
                [
                  sym("v3"),
                  [sym("vec"), sym("i32"), 4n],
                  [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sp"), 48n]
                ]
              ],
              [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dp"), 0n, sym("v0")],
              [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dp"), 16n, sym("v1")],
              [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dp"), 32n, sym("v2")],
              [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dp"), 48n, sym("v3")]
            ],
            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
            [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 64n]],
            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 64n]]
          ],
          [
            sym("while"),
            [sym("u>="), sym("rem"), 16n],
            [
              sym("vstore"),
              [sym("vec"), sym("i32"), 4n],
              sym("dp"),
              0n,
              [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sp"), 0n]
            ],
            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 16n]],
            [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 16n]],
            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 16n]]
          ],
          [
            sym("if"),
            [sym(">"), sym("rem"), 0n],
            [
              sym("vstore"),
              [sym("vec"), sym("i32"), 4n],
              sym("dp_end"),
              0n,
              [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sp_end"), 0n]
            ]
          ]
        ]
      ],
      [
        sym("portable"),
        [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("n")]
      ]
    ]
  ];
}

/** Tail-call wrapper around `rt_w1f_u8_copy_avx` returning `dst` so `rt_fbip_u8_vec_copy` stays a frameless leaf. */
// local
function xaAirRtW1fU8CopyAvxRetRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_copy_avx_ret",
    [[sym("dst"), sym("val")], [sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard"), sym("noinline")],
    [sym("call-void"), "rt_w1f_u8_copy_avx", sym("d"), sym("s"), sym("n")],
    [sym("ret"), sym("dst")]
  ];
}

/**
 * Frameless x86-64 1..64-byte copy returning `dst` (the x86-64 in-place `u8-vec-copy-str` tail): overlapping 16, 8,
 * 4, 2 and 1-byte copies, so every load stays in [s, s + n) and every store in [d, d + n); each size class loads all
 * its words before its first store, and the ranges must not overlap.
 */
// local
function xaAirRtW1fU8CopyShortRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_copy_short",
    [[sym("dst"), sym("val")], [sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]]
      ],
      [
        sym("if"),
        [sym("u>="), sym("n"), 16n],
        [
          sym("let"),
          [
            [
              sym("v0"),
              [sym("vec"), sym("i8"), 16n],
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 0n]
            ],
            [
              sym("v1"),
              [sym("vec"), sym("i8"), 16n],
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("n"), 16n]]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), sym("n"), 32n],
            [
              sym("let"),
              [
                [
                  sym("v2"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 16n]
                ],
                [
                  sym("v3"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("n"), 32n]]
                ]
              ],
              [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("dp"), 16n, sym("v2")],
              [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("dp"), [sym("-"), sym("n"), 32n], sym("v3")]
            ]
          ],
          [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("dp"), 0n, sym("v0")],
          [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("dp"), [sym("-"), sym("n"), 16n], sym("v1")],
          [sym("ret"), sym("dst")]
        ]
      ],
      [
        sym("if"),
        [sym("u>="), sym("n"), 8n],
        [
          sym("let"),
          [
            [sym("w0"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0n]],
            [sym("w1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 8n]]]
          ],
          [sym("store"), sym("i64"), sym("dp"), 0n, sym("w0")],
          [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 8n], sym("w1")],
          [sym("ret"), sym("dst")]
        ]
      ],
      [
        sym("if"),
        [sym("u>="), sym("n"), 4n],
        [
          sym("let"),
          [
            [sym("w0"), sym("i32"), [sym("load"), sym("i32"), sym("sp"), 0n]],
            [sym("w1"), sym("i32"), [sym("load"), sym("i32"), sym("sp"), [sym("-"), sym("n"), 4n]]]
          ],
          [sym("store"), sym("i32"), sym("dp"), 0n, sym("w0")],
          [sym("store"), sym("i32"), sym("dp"), [sym("-"), sym("n"), 4n], sym("w1")],
          [sym("ret"), sym("dst")]
        ]
      ],
      [
        sym("if"),
        [sym("u>="), sym("n"), 2n],
        [
          sym("let"),
          [
            [sym("w0"), sym("i16"), [sym("load"), sym("i16"), sym("sp"), 0n]],
            [sym("w1"), sym("i16"), [sym("load"), sym("i16"), sym("sp"), [sym("-"), sym("n"), 2n]]]
          ],
          [sym("store"), sym("i16"), sym("dp"), 0n, sym("w0")],
          [sym("store"), sym("i16"), sym("dp"), [sym("-"), sym("n"), 2n], sym("w1")],
          [sym("ret"), sym("dst")]
        ]
      ],
      [sym("store"), sym("i8"), sym("dp"), 0n, [sym("load"), sym("i8"), sym("sp"), 0n]],
      [sym("ret"), sym("dst")]
    ]
  ];
}

/**
 * AVX2 32B-destination-aligned 256B/iter 2D row blit for `rt_w1d_blit2d_rows` (`dst != 0`, `min(dst, w) >= 32`,
 * `rows >= 1`): amortizes `vzeroupper` and call overhead across all rows; portable arm uses rowwise `memcpy`.
 */
// local
function xaAirRtW1fBlit2dRowsAvxRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_blit2d_rows_avx",
    [
      [sym("dp"), sym("i64")],
      [sym("dst"), sym("i64")],
      [sym("sp"), sym("i64")],
      [sym("sst"), sym("i64")],
      [sym("w"), sym("i64")],
      [sym("rows"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard"), sym("noinline")],
    [
      sym("impl"),
      [
        sym("x86-64"),
        [sym("if"), [sym("<="), sym("rows"), 0n], [sym("ret")]],
        [
          sym("let*"),
          [
            [sym("k"), sym("i64"), [sym("if"), [sym("u<"), sym("dst"), sym("w")], sym("dst"), sym("w")]],
            [
              sym("nmain"),
              sym("i64"),
              [sym("if"), [sym("=="), sym("k"), sym("w")], sym("rows"), [sym("-"), sym("rows"), 1n]]
            ],
            [sym("r"), sym("i64"), sym("nmain")],
            [sym("d"), sym("i64"), sym("dp")],
            [sym("s"), sym("i64"), sym("sp")]
          ],
          [
            sym("if"),
            [sym("u<"), sym("k"), 128n],
            [
              sym("while"),
              [sym(">"), sym("r"), 0n],
              [
                sym("let"),
                [
                  [sym("dp0"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                  [sym("sp0"), sym("ptr"), [sym("i64->ptr"), sym("s")]],
                  [sym("rem"), sym("i64"), sym("k")]
                ],
                [
                  sym("if"),
                  [sym("u>="), sym("rem"), 64n],
                  [
                    sym("let"),
                    [
                      [
                        sym("v0"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 0n]
                      ],
                      [
                        sym("v1"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 32n]
                      ]
                    ],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 0n, sym("v0")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 32n, sym("v1")],
                    [sym("set!"), sym("dp0"), [sym("ptr+"), sym("dp0"), 64n]],
                    [sym("set!"), sym("sp0"), [sym("ptr+"), sym("sp0"), 64n]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 64n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("u>="), sym("rem"), 32n],
                  [
                    sym("progn"),
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i32"), 8n],
                      sym("dp0"),
                      0n,
                      [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 0n]
                    ],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("rem"), 0n],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i32"), 8n],
                    [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("k"), 32n]]],
                    0n,
                    [
                      sym("vload"),
                      [sym("vec"), sym("i32"), 8n],
                      [sym("i64->ptr"), [sym("+"), sym("s"), [sym("-"), sym("k"), 32n]]],
                      0n
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("d"), [sym("+"), sym("d"), sym("dst")]],
              [sym("set!"), sym("s"), [sym("+"), sym("s"), sym("sst")]],
              [sym("set!"), sym("r"), [sym("-"), sym("r"), 1n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("r"), 0n],
              [
                sym("let*"),
                [
                  [sym("adv"), sym("i64"), [sym("-"), 32n, [sym("and"), sym("d"), 31n]]],
                  [sym("dp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), sym("adv")]]],
                  [sym("sp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("adv")]]],
                  [sym("rem"), sym("i64"), [sym("-"), sym("k"), sym("adv")]]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i32"), 8n],
                  [sym("i64->ptr"), sym("d")],
                  0n,
                  [sym("vload"), [sym("vec"), sym("i32"), 8n], [sym("i64->ptr"), sym("s")], 0n]
                ],
                [
                  sym("while"),
                  [sym("u>="), sym("rem"), 256n],
                  [
                    sym("let"),
                    [
                      [
                        sym("v0"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 0n]
                      ],
                      [
                        sym("v1"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 32n]
                      ],
                      [
                        sym("v2"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 64n]
                      ],
                      [
                        sym("v3"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 96n]
                      ]
                    ],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 0n, sym("v0")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 32n, sym("v1")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 64n, sym("v2")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 96n, sym("v3")]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("v4"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 128n]
                      ],
                      [
                        sym("v5"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 160n]
                      ],
                      [
                        sym("v6"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 192n]
                      ],
                      [
                        sym("v7"),
                        [sym("vec"), sym("i32"), 8n],
                        [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 224n]
                      ]
                    ],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 128n, sym("v4")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 160n, sym("v5")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 192n, sym("v6")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 8n], sym("dp0"), 224n, sym("v7")]
                  ],
                  [sym("set!"), sym("dp0"), [sym("ptr+"), sym("dp0"), 256n]],
                  [sym("set!"), sym("sp0"), [sym("ptr+"), sym("sp0"), 256n]],
                  [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 256n]]
                ],
                [
                  sym("while"),
                  [sym("u>="), sym("rem"), 32n],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i32"), 8n],
                    sym("dp0"),
                    0n,
                    [sym("vload"), [sym("vec"), sym("i32"), 8n], sym("sp0"), 0n]
                  ],
                  [sym("set!"), sym("dp0"), [sym("ptr+"), sym("dp0"), 32n]],
                  [sym("set!"), sym("sp0"), [sym("ptr+"), sym("sp0"), 32n]],
                  [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i32"), 8n],
                  [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("k"), 32n]]],
                  0n,
                  [
                    sym("vload"),
                    [sym("vec"), sym("i32"), 8n],
                    [sym("i64->ptr"), [sym("+"), sym("s"), [sym("-"), sym("k"), 32n]]],
                    0n
                  ]
                ]
              ],
              [sym("set!"), sym("d"), [sym("+"), sym("d"), sym("dst")]],
              [sym("set!"), sym("s"), [sym("+"), sym("s"), sym("sst")]],
              [sym("set!"), sym("r"), [sym("-"), sym("r"), 1n]]
            ]
          ],
          [sym("vzeroupper")],
          [
            sym("if"),
            [sym("!="), sym("k"), sym("w")],
            [sym("tailcall"), "rt_w1f_u8_copy_avx", sym("d"), sym("s"), sym("w")]
          ]
        ]
      ],
      [
        sym("portable"),
        [
          sym("let"),
          [
            [sym("k"), sym("i64"), [sym("if"), [sym("u<"), sym("dst"), sym("w")], sym("dst"), sym("w")]],
            [sym("r"), sym("i64"), sym("rows")],
            [sym("d"), sym("i64"), sym("dp")],
            [sym("s"), sym("i64"), sym("sp")]
          ],
          [
            sym("while"),
            [sym(">"), sym("r"), 1n],
            [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("k")],
            [sym("set!"), sym("d"), [sym("+"), sym("d"), sym("dst")]],
            [sym("set!"), sym("s"), [sym("+"), sym("s"), sym("sst")]],
            [sym("set!"), sym("r"), [sym("-"), sym("r"), 1n]]
          ],
          [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("w")]
        ]
      ]
    ]
  ];
}

/**
 * SIMD byte fill for `u8-vec-fill` (`n >= 128`): AVX2 256B/iter on x86-64 (fallback memset if no AVX2)
 * and 64B-unrolled NEON `(vec i64 2)` on AArch64.
 */
// local
function xaAirRtW1fU8FillAvxRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_fill_avx",
    [[sym("d"), sym("i64")], [sym("bv"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard"), sym("noinline")],
    [
      sym("impl"),
      [
        sym("x86-64"),
        [
          sym("if"),
          [
            sym("=="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
            0n
          ],
          [sym("memset"), [sym("i64->ptr"), sym("d")], [sym("trunc"), sym("i8"), sym("bv")], sym("n")],
          [
            sym("let*"),
            [
              [sym("w64"), sym("i64"), [sym("*"), [sym("and"), sym("bv"), 255n], 72340172838076673n]],
              [sym("v"), [sym("vec"), sym("i64"), 4n], [sym("vbcast"), [sym("vec"), sym("i64"), 4n], sym("w64")]],
              [sym("dp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("n"), 32n]]]],
              [sym("adv"), sym("i64"), [sym("-"), 32n, [sym("and"), sym("d"), 31n]]],
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), sym("adv")]]],
              [sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("adv")]]
            ],
            [sym("vstore"), [sym("vec"), sym("i64"), 4n], [sym("i64->ptr"), sym("d")], 0n, sym("v")],
            [
              sym("while"),
              [sym("u>="), sym("rem"), 256n],
              [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 0n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 32n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 64n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 96n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 128n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 160n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 192n, sym("v")],
              [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 224n, sym("v")],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 256n]],
              [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 256n]]
            ],
            [
              sym("while"),
              [sym("u>="), sym("rem"), 32n],
              [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp"), 0n, sym("v")],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
              [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
            ],
            [sym("vstore"), [sym("vec"), sym("i64"), 4n], sym("dp_end"), 0n, sym("v")],
            [sym("vzeroupper")]
          ]
        ]
      ],
      [
        sym("aarch64"),
        [
          sym("let*"),
          [
            [sym("w64"), sym("i64"), [sym("*"), [sym("and"), sym("bv"), 255n], 72340172838076673n]],
            [sym("v"), [sym("vec"), sym("i64"), 2n], [sym("vbcast"), [sym("vec"), sym("i64"), 2n], sym("w64")]],
            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
            [sym("rem"), sym("i64"), sym("n")],
            [sym("dp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("n"), 16n]]]]
          ],
          [
            sym("while"),
            [sym("u>="), sym("rem"), 64n],
            [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 0n, sym("v")],
            [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 16n, sym("v")],
            [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 32n, sym("v")],
            [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 48n, sym("v")],
            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 64n]]
          ],
          [
            sym("while"),
            [sym("u>="), sym("rem"), 16n],
            [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp"), 0n, sym("v")],
            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 16n]],
            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 16n]]
          ],
          [
            sym("if"),
            [sym(">"), sym("rem"), 0n],
            [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("dp_end"), 0n, sym("v")]
          ]
        ]
      ],
      [
        sym("portable"),
        [sym("memset"), [sym("i64->ptr"), sym("d")], [sym("trunc"), sym("i8"), sym("bv")], sym("n")]
      ]
    ]
  ];
}

/**
 * Cold overlap helper for `rt_w1f_u8_copy`: dispatches forward-safe gaps (`dp < sp && sp - dp >= 128 && cnt >= 32`)
 * to 256B/iter AVX2 / 64B/iter NEON copy, falling back to `rt_w1d_u8_move` for tight or backward overlaps.
 */
// local
function xaAirRtW1fU8CopyOverlapRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_copy_overlap",
    [
      [sym("dst"), sym("val")],
      [sym("dp"), sym("i64")],
      [sym("sp"), sym("i64")],
      [sym("cnt"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard"), sym("noinline")],
    [
      sym("impl"),
      [
        sym("x86-64"),
        [
          sym("if"),
          [
            sym("and"),
            [sym("u<"), sym("dp"), sym("sp")],
            [sym("u>="), [sym("-"), sym("sp"), sym("dp")], 128n],
            [sym("u>="), sym("cnt"), 32n],
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ]
          ],
          [sym("tailcall"), "rt_w1f_u8_copy_avx_ret", sym("dst"), sym("dp"), sym("sp"), sym("cnt")]
        ]
      ],
      [
        sym("aarch64"),
        [
          sym("if"),
          [
            sym("and"),
            [sym("u<"), sym("dp"), sym("sp")],
            [sym("u>="), [sym("-"), sym("sp"), sym("dp")], 128n],
            [sym("u>="), sym("cnt"), 32n]
          ],
          [sym("tailcall"), "rt_w1f_u8_copy_avx_ret", sym("dst"), sym("dp"), sym("sp"), sym("cnt")]
        ]
      ],
      [sym("portable"), [sym("progn")]]
    ],
    [sym("call-void"), "rt_w1d_u8_move", sym("dp"), sym("sp"), sym("cnt")],
    [sym("ret"), sym("dst")]
  ];
}

/**
 * Cold non-nursery / CoW slow path for `rt_w1f_u8_copy`: checks `rt_w1d_vec_writable` for writable old-gen buffers
 * before allocating a fresh copy (preserving GC rooting of `dst` and `src` across `rt_alloc`).
 */
// local
function xaAirRtW1fU8CopySlowRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_copy",
    [
      [sym("dst"), sym("val")],
      [sym("doff"), sym("i64")],
      [sym("src"), sym("val")],
      [sym("soff"), sym("i64")],
      [sym("cnt"), sym("i64")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard"), sym("noinline")],
    [
      sym("let"),
      [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("affine"), 0n],
          [sym("!="), sym("sb"), 2n],
          [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst")], 5n]], 1n]
        ],
        [
          sym("let"),
          [
            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("dst")], 11n], sym("doff")]],
            [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11n], sym("soff")]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("val->i64"), sym("dst")], [sym("val->i64"), sym("src")]],
              [
                sym("if"),
                [sym("u<"), sym("doff"), sym("soff")],
                [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("cnt")],
                [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("cnt")]
              ]
            ],
            [sym("tailcall"), "rt_w1f_u8_copy_overlap", sym("dst"), sym("dp"), sym("sp"), sym("cnt")]
          ],
          [
            sym("if"),
            [sym("u>="), sym("cnt"), 32n],
            [sym("tailcall"), "rt_w1f_u8_copy_avx_ret", sym("dst"), sym("dp"), sym("sp"), sym("cnt")]
          ],
          [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("sp")], sym("cnt")],
          [sym("ret"), sym("dst")]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("dlen"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("dst")]], 3n]
          ],
          [sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23n], -8n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [sym("+"), 1n, [sym("+"), [sym("shr"), sym("total"), 6n], [sym("shr"), sym("cnt"), 6n]]]
          ]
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
            [sym("or"), [sym("shl"), sym("total"), 8n], 248n]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("obj"), 16n], sym("doff")]],
            [sym("i64->ptr"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11n], sym("soff")]],
            sym("cnt")
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]
        ]
      ]
    ]
  ];
}

/**
 * Baseline 16-byte SIMD (SSE2 on x86-64, NEON on AArch64) inline copy for 16 <= cnt <= 192 bytes.
 * Zero CPUID checks, zero vzeroupper, and zero nested call overhead.
 */
// local
function xaAirRtW1fU8CopyV16Body(): unknown {
  return [
    sym("if"),
    [sym("u>="), sym("cnt"), 128n],
    [
      sym("let*"),
      [
        [sym("de"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("-"), sym("cnt"), 64n]]]],
        [sym("se"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("-"), sym("cnt"), 64n]]]],
        [
          sym("v0"),
          [sym("vec"), sym("i32"), 4n],
          [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 0n]
        ],
        [
          sym("v1"),
          [sym("vec"), sym("i32"), 4n],
          [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 16n]
        ],
        [
          sym("v2"),
          [sym("vec"), sym("i32"), 4n],
          [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 32n]
        ],
        [
          sym("v3"),
          [sym("vec"), sym("i32"), 4n],
          [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 48n]
        ],
        [
          sym("v4"),
          [sym("vec"), sym("i32"), 4n],
          [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 64n]
        ],
        [
          sym("v5"),
          [sym("vec"), sym("i32"), 4n],
          [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 80n]
        ],
        [
          sym("v6"),
          [sym("vec"), sym("i32"), 4n],
          [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 96n]
        ],
        [
          sym("v7"),
          [sym("vec"), sym("i32"), 4n],
          [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 112n]
        ]
      ],
      [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 0n, sym("v0")],
      [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 16n, sym("v1")],
      [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 32n, sym("v2")],
      [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 48n, sym("v3")],
      [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 64n, sym("v4")],
      [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 80n, sym("v5")],
      [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 96n, sym("v6")],
      [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 112n, sym("v7")],
      [
        sym("let*"),
        [
          [
            sym("t0"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 0n]
          ],
          [
            sym("t1"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 16n]
          ],
          [
            sym("t2"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 32n]
          ],
          [
            sym("t3"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 48n]
          ]
        ],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 0n, sym("t0")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 16n, sym("t1")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 32n, sym("t2")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 48n, sym("t3")]
      ]
    ],
    [
      sym("if"),
      [sym("u>="), sym("cnt"), 64n],
      [
        sym("let*"),
        [
          [sym("de"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("-"), sym("cnt"), 64n]]]],
          [sym("se"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("-"), sym("cnt"), 64n]]]],
          [
            sym("v0"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 0n]
          ],
          [
            sym("v1"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 16n]
          ],
          [
            sym("v2"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 32n]
          ],
          [
            sym("v3"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 48n]
          ],
          [
            sym("v4"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 0n]
          ],
          [
            sym("v5"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 16n]
          ],
          [
            sym("v6"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 32n]
          ],
          [
            sym("v7"),
            [sym("vec"), sym("i32"), 4n],
            [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 48n]
          ]
        ],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 0n, sym("v0")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 16n, sym("v1")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 32n, sym("v2")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 48n, sym("v3")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 0n, sym("v4")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 16n, sym("v5")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 32n, sym("v6")],
        [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 48n, sym("v7")]
      ],
      [
        sym("if"),
        [sym("u>="), sym("cnt"), 32n],
        [
          sym("let*"),
          [
            [sym("de"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("-"), sym("cnt"), 32n]]]],
            [sym("se"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("-"), sym("cnt"), 32n]]]],
            [
              sym("v0"),
              [sym("vec"), sym("i32"), 4n],
              [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 0n]
            ],
            [
              sym("v1"),
              [sym("vec"), sym("i32"), 4n],
              [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 16n]
            ],
            [
              sym("v2"),
              [sym("vec"), sym("i32"), 4n],
              [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 0n]
            ],
            [
              sym("v3"),
              [sym("vec"), sym("i32"), 4n],
              [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 16n]
            ]
          ],
          [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 0n, sym("v0")],
          [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 16n, sym("v1")],
          [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 0n, sym("v2")],
          [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 16n, sym("v3")]
        ],
        [
          sym("let*"),
          [
            [sym("de"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("-"), sym("cnt"), 16n]]]],
            [sym("se"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("-"), sym("cnt"), 16n]]]],
            [
              sym("v0"),
              [sym("vec"), sym("i32"), 4n],
              [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("sptr"), 0n]
            ],
            [
              sym("v1"),
              [sym("vec"), sym("i32"), 4n],
              [sym("vload"), [sym("vec"), sym("i32"), 4n], sym("se"), 0n]
            ]
          ],
          [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("dptr"), 0n, sym("v0")],
          [sym("vstore"), [sym("vec"), sym("i32"), 4n], sym("de"), 0n, sym("v1")]
        ]
      ]
    ]
  ];
}

/**
 * Affine in-place FBIP entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
 * True frameless zero-spill leaf on the nursery fast path (uses only dw/sw so zero callee-saved regs are needed).
 */
export function xaAirRtW1fFbipU8VecCopyRoutine(): unknown {
  const v16 = xaAirRtW1fU8CopyV16Body();
  return [
    sym("routine"),
    "rt_fbip_u8_vec_copy",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("src"), sym("val")],
      [sym("soff_v"), sym("val")],
      [sym("cnt_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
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
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("doff_v")],
              [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let"),
        [
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
          [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]]
        ],
        [
          sym("let"),
          [[sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("doff"), sym("dlen")],
              [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ]
        ],
        [
          sym("let"),
          [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("soff"), sym("slen")],
              [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("cnt"), 0n],
            [sym("and"), [sym("=="), sym("dw"), sym("sw")], [sym("=="), sym("doff"), sym("soff")]]
          ],
          [sym("ret"), [sym("i64->val"), sym("dw")]]
        ],
        [
          sym("let"),
          [[sym("obj0"), sym("i64"), [sym("-"), sym("dw"), 5n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("u<"), sym("obj0"), [sym("tc-load"), sym("nursery-start")]],
              [sym("u<"), sym("obj0"), [sym("tc-load"), sym("arena-base")]],
              [sym("u>="), sym("obj0"), [sym("tc-load"), sym("nursery-end")]]
            ],
            [
              sym("tailcall"),
              "rt_w1f_u8_copy",
              [sym("i64->val"), sym("dw")],
              sym("doff"),
              [sym("i64->val"), sym("sw")],
              sym("soff"),
              sym("cnt"),
              1n
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), sym("dw"), 11n], sym("doff")]],
            [sym("sp"), sym("i64"), [sym("+"), [sym("+"), sym("sw"), 11n], sym("soff")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("dw"), sym("sw")],
            [
              sym("if"),
              [
                sym("if"),
                [sym("u<"), sym("doff"), sym("soff")],
                [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("cnt")],
                [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("cnt")]
              ],
              [
                sym("tailcall"),
                "rt_w1f_u8_copy_overlap",
                [sym("i64->val"), sym("dw")],
                sym("dp"),
                sym("sp"),
                sym("cnt")
              ]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), sym("cnt"), 192n],
            [
              sym("tailcall"),
              "rt_w1f_u8_copy_avx_ret",
              [sym("i64->val"), sym("dw")],
              sym("dp"),
              sym("sp"),
              sym("cnt")
            ]
          ],
          [
            sym("let"),
            [
              [sym("dptr"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
              [sym("sptr"), sym("ptr"), [sym("i64->ptr"), sym("sp")]]
            ],
            [
              sym("if"),
              [sym("u>="), sym("cnt"), 16n],
              [
                sym("impl"),
                [sym("x86-64"), v16],
                [sym("aarch64"), v16],
                [sym("portable"), [sym("memcpy"), sym("dptr"), sym("sptr"), sym("cnt")]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("cnt"), 8n],
                [
                  sym("let"),
                  [[sym("t1"), sym("i64"), [sym("-"), sym("cnt"), 8n]]],
                  [sym("store"), sym("i64"), sym("dptr"), 0n, [sym("load"), sym("i64"), sym("sptr"), 0n]],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("dptr"),
                    sym("t1"),
                    [sym("load"), sym("i64"), sym("sptr"), sym("t1")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("u>="), sym("cnt"), 4n],
                  [
                    sym("let"),
                    [[sym("t1"), sym("i64"), [sym("-"), sym("cnt"), 4n]]],
                    [sym("store"), sym("i32"), sym("dptr"), 0n, [sym("load"), sym("i32"), sym("sptr"), 0n]],
                    [
                      sym("store"),
                      sym("i32"),
                      sym("dptr"),
                      sym("t1"),
                      [sym("load"), sym("i32"), sym("sptr"), sym("t1")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u>="), sym("cnt"), 2n],
                    [
                      sym("let"),
                      [[sym("t1"), sym("i64"), [sym("-"), sym("cnt"), 2n]]],
                      [sym("store"), sym("i16"), sym("dptr"), 0n, [sym("load"), sym("i16"), sym("sptr"), 0n]],
                      [
                        sym("store"),
                        sym("i16"),
                        sym("dptr"),
                        sym("t1"),
                        [sym("load"), sym("i16"), sym("sptr"), sym("t1")]
                      ]
                    ],
                    [sym("store"), sym("i8"), sym("dptr"), 0n, [sym("load"), sym("i8"), sym("sptr"), 0n]]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), [sym("i64->val"), sym("dw")]]
        ]
      ]
    ]
  ];
}

/**
 * Shared copy-first entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
 * Validates arguments, returns dst on empty/self-identity spans, otherwise tail-calls `rt_w1f_u8_copy`.
 */
export function xaAirRtW1fU8VecCopyRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_u8_vec_copy",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("src"), sym("val")],
      [sym("soff_v"), sym("val")],
      [sym("cnt_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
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
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("doff_v")],
              [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let"),
        [
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
          [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]]
        ],
        [
          sym("let"),
          [[sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("doff"), sym("dlen")],
              [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ]
        ],
        [
          sym("let"),
          [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("soff"), sym("slen")],
              [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), sym("dst")]],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("dw"), sym("sw")], [sym("=="), sym("doff"), sym("soff")]],
          [sym("ret"), sym("dst")]
        ],
        [
          sym("tailcall"),
          "rt_w1f_u8_copy",
          sym("dst"),
          sym("doff"),
          sym("src"),
          sym("soff"),
          sym("cnt"),
          0n
        ]
      ]
    ]
  ];
}

/**
 * Checked byte-span fill on a u8-vec: (u8-vec-fill dst off count byte) -> u8-vec.
 * Validates receiver, bounds, and fixnum byte before empty-span return, copy, or memset.
 */
export function xaAirRtW1fU8FillRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_fill",
    [
      [sym("dst"), sym("val")],
      [sym("off_v"), sym("val")],
      [sym("cnt_v"), sym("val")],
      [sym("byte_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]]],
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
        [
          sym("!="),
          [sym("and"), [sym("or"), [sym("val->i64"), sym("off_v")], [sym("val->i64"), sym("cnt_v")]], 7n],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let"),
        [
          [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
          [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u>"), sym("off"), sym("dlen")],
            [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("off")]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("byte_v")], 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), sym("dst")]],
        [
          sym("let"),
          [
            [
              sym("bv"),
              sym("i8"),
              [sym("trunc"), sym("i8"), [sym("sar"), [sym("val->i64"), sym("byte_v")], 3n]]
            ],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
            [sym("obj"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("affine"), 0n],
              [sym("!="), sym("sb"), 2n],
              [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst")], 5n]], 1n]
            ],
            [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]],
            [
              sym("let"),
              [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23n], -8n]]],
              [
                sym("if"),
                [sym("=="), sym("sb"), 2n],
                [
                  sym("call-void"),
                  "rt_w1d_sb_charge",
                  [sym("+"), 1n, [sym("+"), [sym("shr"), sym("total"), 6n], [sym("shr"), sym("cnt"), 6n]]]
                ]
              ],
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
                  [sym("or"), [sym("shl"), sym("total"), 8n], 248n]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("dp"), sym("i64"), [sym("+"), [sym("+"), sym("obj"), 16n], sym("off")]]],
            [
              sym("if"),
              [sym("u>="), sym("cnt"), 128n],
              [
                sym("call-void"),
                "rt_w1f_u8_fill_avx",
                sym("dp"),
                [sym("zext"), sym("i64"), sym("bv")],
                sym("cnt")
              ],
              [sym("memset"), [sym("i64->ptr"), sym("dp")], sym("bv"), sym("cnt")]
            ]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]
        ]
      ]
    ]
  ];
}

/** Shared copy-first entry for (u8-vec-fill dst off count byte). */
export function xaAirRtW1fU8VecFillRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_u8_vec_fill",
    [
      [sym("dst"), sym("val")],
      [sym("off"), sym("val")],
      [sym("cnt"), sym("val")],
      [sym("b"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [sym("tailcall"), "rt_w1f_u8_fill", sym("dst"), sym("off"), sym("cnt"), sym("b"), 0n]
  ];
}

/** Affine in-place FBIP entry for (u8-vec-fill dst off count byte). */
export function xaAirRtW1fFbipU8VecFillRoutine(): unknown {
  return [
    sym("routine"),
    "rt_fbip_u8_vec_fill",
    [
      [sym("dst"), sym("val")],
      [sym("off"), sym("val")],
      [sym("cnt"), sym("val")],
      [sym("b"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [sym("tailcall"), "rt_w1f_u8_fill", sym("dst"), sym("off"), sym("cnt"), sym("b"), 1n]
  ];
}

/** Cold Tier-1 sandbox fuel-charging path for `rt_b_u8_vec_eq_range` so the hot path stays a zero-spill leaf. */
// local
function xaAirRtW1fU8EqRangeSbRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_eq_range_sb",
    [
      [sym("a"), sym("val")],
      [sym("aoff"), sym("i64")],
      [sym("b"), sym("val")],
      [sym("boff"), sym("i64")],
      [sym("cnt"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("cnt"), 6n]]],
    [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), [sym("true")]]],
    [
      sym("let"),
      [
        [sym("aw"), sym("i64"), [sym("val->i64"), sym("a")]],
        [sym("bw"), sym("i64"), [sym("val->i64"), sym("b")]]
      ],
      [
        sym("if"),
        [sym("and"), [sym("=="), sym("aw"), sym("bw")], [sym("=="), sym("aoff"), sym("boff")]],
        [sym("ret"), [sym("true")]]
      ],
      [
        sym("tailcall"),
        "rt_w1d_eq_bytes_val",
        [sym("+"), [sym("+"), sym("aw"), 11n], sym("aoff")],
        sym("cnt"),
        [sym("+"), [sym("+"), sym("bw"), 11n], sym("boff")],
        sym("cnt")
      ]
    ]
  ];
}

/**
 * Checked byte-range equality between two u8-vecs: (u8-vec-eq-range a a-off b b-off count) -> bool.
 * Validates both u8-vec receivers and unsigned bounds, delegates Tier-1 sandbox fuel to the cold tail helper, and
 * tailcalls AVX2 (`rt_w1x_eq_bytes_avx_val`) directly for >= 64B on AVX2 x86-64 hosts with zero prologue/spills.
 */
export function xaAirRtW1fU8VecEqRangeRoutine(): unknown {
  return [
    sym("routine"),
    "rt_b_u8_vec_eq_range",
    [
      [sym("a"), sym("val")],
      [sym("aoff_v"), sym("val")],
      [sym("b"), sym("val")],
      [sym("boff_v"), sym("val")],
      [sym("cnt_v"), sym("val")]
    ],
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
          sym("!="),
          [sym("or"), [sym("and"), sym("aw"), 7n], [sym("shl"), [sym("and"), sym("bw"), 7n], 3n]],
          45n
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("aw"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], -5n], 248n], 248n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("aw")],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("bw")]
        ]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("or"),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], -5n], 248n],
            [sym("shl"), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], -5n], 248n], 8n]
          ],
          63736n
        ],
        [
          sym("tailcall"),
          "rt_w1d_err_not_u8v_val",
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], -5n], 248n], 248n],
            sym("aw"),
            sym("bw")
          ]
        ]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("or"),
              [sym("val->i64"), sym("aoff_v")],
              [sym("or"), [sym("val->i64"), sym("boff_v")], [sym("val->i64"), sym("cnt_v")]]
            ],
            7n
          ],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let"),
        [
          [sym("aoff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("aoff_v")], 3n]],
          [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3n]],
          [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
          [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], 3n]],
          [sym("blen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], 3n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u>"), sym("aoff"), sym("alen")],
            [sym("u>"), sym("boff"), sym("blen")],
            [sym("u>"), sym("cnt"), [sym("-"), sym("alen"), sym("aoff")]],
            [sym("u>"), sym("cnt"), [sym("-"), sym("blen"), sym("boff")]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("tailcall"), "rt_w1f_u8_eq_range_sb", sym("a"), sym("aoff"), sym("b"), sym("boff"), sym("cnt")]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), [sym("true")]]],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("aw"), sym("bw")], [sym("=="), sym("aoff"), sym("boff")]],
          [sym("ret"), [sym("true")]]
        ],
        [
          sym("let"),
          [
            [sym("pa"), sym("i64"), [sym("+"), [sym("+"), sym("aw"), 11n], sym("aoff")]],
            [sym("pb"), sym("i64"), [sym("+"), [sym("+"), sym("bw"), 11n], sym("boff")]]
          ],
          [
            sym("impl"),
            [
              sym("x86-64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("cnt"), 64n],
                  [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                    0n
                  ]
                ],
                [
                  sym("tailcall"),
                  "rt_w1x_eq_bytes_avx_val",
                  [sym("i64->ptr"), sym("pa")],
                  [sym("i64->ptr"), sym("pb")],
                  sym("cnt")
                ]
              ],
              [sym("tailcall"), "rt_w1d_eq_bytes_val", sym("pa"), sym("cnt"), sym("pb"), sym("cnt")]
            ],
            [
              sym("portable"),
              [sym("tailcall"), "rt_w1d_eq_bytes_val", sym("pa"), sym("cnt"), sym("pb"), sym("cnt")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Clone a u8-vec (charging sandbox copy fuel when sb == 2) and return the fresh val. */
// local
function xaAirRtW1fCloneU8vRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_clone_u8v",
    [[sym("dst"), sym("val")], [sym("dlen"), sym("i64")], [sym("sb"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23n], -8n]]],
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
          [sym("or"), [sym("shl"), sym("total"), 8n], 248n]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]
      ]
    ]
  ];
}

/** Clone an i32-vec (charging sandbox copy fuel when sb == 2) and return the fresh val. */
// local
function xaAirRtW1fCloneI32vRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_clone_i32v",
    [[sym("dst"), sym("val")], [sym("dlen"), sym("i64")], [sym("sb"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("total"), sym("i64"), [sym("and"), [sym("+"), [sym("shl"), sym("dlen"), 2n], 23n], -8n]]],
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
          [sym("or"), [sym("shl"), sym("total"), 8n], 184n]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]
      ]
    ]
  ];
}

/** Hardware leaf stubs for R4 byte-lane builtins (replaced by hand-assembled AVX2/SSSE3 or NEON leaves). */
// local
function xaAirRtW1fR4HwStubs(): unknown {
  return [
    [
      sym("routine"),
      "rt_r4_byte_op_hw",
      [
        [sym("op"), sym("i64")],
        [sym("dst"), sym("i64")],
        [sym("a"), sym("i64")],
        [sym("b"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("mode"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r4_swizzle4_hw",
      [
        [sym("dst"), sym("i64")],
        [sym("src"), sym("i64")],
        [sym("perm"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("mode"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r4_deinterleave_hw",
      [
        [sym("dst"), sym("i64")],
        [sym("dstr"), sym("i64")],
        [sym("src"), sym("i64")],
        [sym("ch"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("mode"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r4_interleave_hw",
      [
        [sym("dst"), sym("i64")],
        [sym("src"), sym("i64")],
        [sym("sstr"), sym("i64")],
        [sym("ch"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("mode"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r4_macc_u8_hw",
      [
        [sym("dst"), sym("i64")],
        [sym("ptrs"), sym("i64")],
        [sym("spec"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("mode"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r4_resample_h_hw",
      [
        [sym("dst16"), sym("i64")],
        [sym("src"), sym("i64")],
        [sym("tidx"), sym("i64")],
        [sym("tw"), sym("i64")],
        [sym("toff"), sym("i64")],
        [sym("params"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_r4_resample_v16_hw",
      [
        [sym("dst"), sym("i64")],
        [sym("hbuf"), sym("i64")],
        [sym("hstr"), sym("i64")],
        [sym("tidx"), sym("i64")],
        [sym("tw"), sym("i64")],
        [sym("desc"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
      [sym("ret"), 0n]
    ]
  ];
}

/** Portable scalar loop for u8-vec-byte-op (ops 0..5, forward when bwd == 0 else backward). */
// local
function xaAirRtW1fU8ByteOpSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_byte_op_sw",
    [
      [sym("op"), sym("i64")],
      [sym("dp"), sym("i64")],
      [sym("ap"), sym("i64")],
      [sym("bp"), sym("i64")],
      [sym("cnt"), sym("i64")],
      [sym("bwd"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("i"), sym("i64"), [sym("if"), [sym("!="), sym("bwd"), 0n], [sym("-"), sym("cnt"), 1n], 0n]],
        [sym("step"), sym("i64"), [sym("if"), [sym("!="), sym("bwd"), 0n], -1n, 1n]],
        [sym("rem"), sym("i64"), sym("cnt")]
      ],
      [
        sym("while"),
        [sym(">"), sym("rem"), 0n],
        [
          sym("let*"),
          [
            [
              sym("x"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ap")], sym("i")]]
            ],
            [
              sym("y"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("bp")], sym("i")]]
            ],
            [
              sym("r"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("op"), 0n],
                [sym("+"), sym("x"), sym("y")],
                [
                  sym("if"),
                  [sym("=="), sym("op"), 1n],
                  [sym("-"), sym("x"), sym("y")],
                  [
                    sym("if"),
                    [sym("=="), sym("op"), 2n],
                    [sym("shr"), [sym("+"), sym("x"), sym("y")], 1n],
                    [
                      sym("if"),
                      [sym("=="), sym("op"), 3n],
                      [
                        sym("if"),
                        [sym(">="), sym("x"), sym("y")],
                        [sym("-"), sym("x"), sym("y")],
                        [sym("-"), sym("y"), sym("x")]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("op"), 4n],
                        [sym("if"), [sym("<"), sym("x"), sym("y")], sym("x"), sym("y")],
                        [sym("if"), [sym(">"), sym("x"), sym("y")], sym("x"), sym("y")]
                      ]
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
        [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("step")]],
        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1n]]
      ]
    ]
  ];
}

/**
 * Checked byte-lane binary op: (u8-vec-byte-op op dst doff a aoff b boff count) -> u8-vec.
 * Validates tags/bounds/op, handles two-source aliasing snapshots, charges sandbox fuel, and dispatches to SIMD.
 */
// local
function xaAirRtW1fU8ByteOpRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_byte_op",
    [
      [sym("op_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("a"), sym("val")],
      [sym("aoff_v"), sym("val")],
      [sym("b"), sym("val")],
      [sym("boff_v"), sym("val")],
      [sym("cnt_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("aw"), sym("i64"), [sym("val->i64"), sym("a")]],
        [sym("bw"), sym("i64"), [sym("val->i64"), sym("b")]]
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
        [
          [sym("atg"), sym("i64"), [sym("and"), sym("aw"), 7n]],
          [sym("btg"), sym("i64"), [sym("and"), sym("bw"), 7n]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("atg"), 2n],
            [
              sym("or"),
              [sym("!="), sym("atg"), 5n],
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], -5n], 248n], 248n]
            ]
          ],
          [sym("tailcall"), "rt_err_type_val"]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("btg"), 2n],
            [
              sym("or"),
              [sym("!="), sym("btg"), 5n],
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], -5n], 248n], 248n]
            ]
          ],
          [sym("tailcall"), "rt_err_type_val"]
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
                [
                  sym("or"),
                  [sym("val->i64"), sym("aoff_v")],
                  [sym("or"), [sym("val->i64"), sym("boff_v")], [sym("val->i64"), sym("cnt_v")]]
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
            [sym("op"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("op_v")], 3n]],
            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
            [sym("aoff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("aoff_v")], 3n]],
            [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3n]],
            [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
            [
              sym("alen"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("atg"), 2n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], 6n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], 3n]
              ]
            ],
            [
              sym("blen"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("btg"), 2n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], 6n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], 3n]
              ]
            ],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("op"), 5n],
              [sym("u>"), sym("doff"), sym("dlen")],
              [sym("u>"), sym("aoff"), sym("alen")],
              [sym("u>"), sym("boff"), sym("blen")],
              [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]],
              [sym("u>"), sym("cnt"), [sym("-"), sym("alen"), sym("aoff")]],
              [sym("u>"), sym("cnt"), [sym("-"), sym("blen"), sym("boff")]]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), sym("dst")]],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("cnt"), 6n]]]
          ],
          [
            sym("let*"),
            [
              [
                sym("bwd_a"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("dw"), sym("aw")],
                    [sym("u<"), sym("aoff"), sym("doff")],
                    [sym("u<"), [sym("-"), sym("doff"), sym("aoff")], sym("cnt")]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("fwd_a"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("dw"), sym("aw")],
                    [sym("u<"), sym("doff"), sym("aoff")],
                    [sym("u<"), [sym("-"), sym("aoff"), sym("doff")], sym("cnt")]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("bwd_b"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("dw"), sym("bw")],
                    [sym("u<"), sym("boff"), sym("doff")],
                    [sym("u<"), [sym("-"), sym("doff"), sym("boff")], sym("cnt")]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("fwd_b"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("dw"), sym("bw")],
                    [sym("u<"), sym("doff"), sym("boff")],
                    [sym("u<"), [sym("-"), sym("boff"), sym("doff")], sym("cnt")]
                  ],
                  1n,
                  0n
                ]
              ],
              [sym("any_bwd"), sym("i64"), [sym("or"), sym("bwd_a"), sym("bwd_b")]],
              [sym("any_fwd"), sym("i64"), [sym("or"), sym("fwd_a"), sym("fwd_b")]],
              [sym("conflict"), sym("i64"), [sym("and"), sym("any_bwd"), sym("any_fwd")]],
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("=="), sym("conflict"), 0n],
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
                sym("ap"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("val->i64"), sym("a")], [sym("if"), [sym("=="), sym("atg"), 2n], 14n, 11n]],
                  sym("aoff")
                ]
              ],
              [
                sym("bp"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("val->i64"), sym("b")], [sym("if"), [sym("=="), sym("btg"), 2n], 14n, 11n]],
                  sym("boff")
                ]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("in_p"), 0n], [sym("!="), sym("any_bwd"), 0n]],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1f_u8_byte_op_sw",
                  sym("op"),
                  sym("dp"),
                  sym("ap"),
                  sym("bp"),
                  sym("cnt"),
                  1n
                ],
                [sym("ret"), sym("out")]
              ]
            ],
            [
              sym("let"),
              [[sym("done"), sym("i64"), 0n]],
              [
                sym("impl"),
                [
                  sym("wasm32"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">="), sym("cnt"), 16n],
                      [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n]
                    ],
                    [
                      sym("progn"),
                      [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16n]],
                      [sym("call"), "rt_r4_byte_op_hw", sym("op"), sym("dp"), sym("ap"), sym("bp"), sym("done"), 1n]
                    ]
                  ]
                ],
                [sym("windows"), [sym("progn")]],
                [
                  sym("aarch64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">="), sym("cnt"), 16n],
                      [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n]
                    ],
                    [
                      sym("progn"),
                      [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16n]],
                      [sym("call"), "rt_r4_byte_op_hw", sym("op"), sym("dp"), sym("ap"), sym("bp"), sym("done"), 1n]
                    ]
                  ]
                ],
                [
                  sym("portable"),
                  [
                    sym("if"),
                    [sym(">="), sym("cnt"), 16n],
                    [
                      sym("let"),
                      [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                      [
                        sym("if"),
                        [sym("and"), [sym("!="), [sym("and"), sym("fl"), 4n], 0n], [sym(">="), sym("cnt"), 32n]],
                        [
                          sym("progn"),
                          [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -32n]],
                          [sym("call"), "rt_r4_byte_op_hw", sym("op"), sym("dp"), sym("ap"), sym("bp"), sym("done"), 2n]
                        ],
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), sym("fl"), 8n], 0n],
                          [
                            sym("progn"),
                            [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16n]],
                            [sym("call"), "rt_r4_byte_op_hw", sym("op"), sym("dp"), sym("ap"), sym("bp"), sym("done"), 1n]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("done"), sym("cnt")],
                [
                  sym("call-void"),
                  "rt_w1f_u8_byte_op_sw",
                  sym("op"),
                  [sym("+"), sym("dp"), sym("done")],
                  [sym("+"), sym("ap"), sym("done")],
                  [sym("+"), sym("bp"), sym("done")],
                  [sym("-"), sym("cnt"), sym("done")],
                  0n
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
 * Checked 256-entry byte LUT lookup: (u8-vec-lut256 dst doff src soff lut count) -> u8-vec.
 * Uses an 8x-unrolled byte lookup loop after validating tags, bounds, overlap, and sandbox fuel.
 */
// local
function xaAirRtW1fU8Lut256Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_lut256",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("src"), sym("val")],
      [sym("soff_v"), sym("val")],
      [sym("lut"), sym("val")],
      [sym("cnt_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
        [sym("lw"), sym("i64"), [sym("val->i64"), sym("lut")]]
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
          [sym("!="), [sym("and"), sym("sw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("lw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("lw")]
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
              [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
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
          [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
          [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]],
          [sym("llen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("llen"), 256n],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("u>"), sym("soff"), sym("slen")],
            [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]],
            [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), sym("dst")]],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("cnt"), 6n]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("ov_lut"),
              sym("i64"),
              [sym("if"), [sym("and"), [sym("=="), sym("dw"), sym("lw")], [sym("u<"), sym("doff"), 256n]], 1n, 0n]
            ],
            [
              sym("ov_src"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("dw"), sym("sw")],
                  [sym("u<"), sym("soff"), sym("doff")],
                  [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("cnt")]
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
                  [sym("=="), sym("ov_lut"), 0n],
                  [sym("=="), sym("ov_src"), 0n],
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
            [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11n], sym("soff")]],
            [sym("lp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("lut")], 11n]],
            [sym("i"), sym("i64"), 0n],
            [sym("lim8"), sym("i64"), [sym("and"), sym("cnt"), -8n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("lim8")],
            [
              sym("let"),
              [
                [sym("sptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), sym("i")]]],
                [sym("dptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), sym("i")]]],
                [sym("lptr"), sym("ptr"), [sym("i64->ptr"), sym("lp")]]
              ],
              [
                sym("store"),
                sym("i8"),
                sym("dptr"),
                0n,
                [
                  sym("load"),
                  sym("i8"),
                  sym("lptr"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 0n]]
                ]
              ],
              [
                sym("store"),
                sym("i8"),
                sym("dptr"),
                1n,
                [
                  sym("load"),
                  sym("i8"),
                  sym("lptr"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 1n]]
                ]
              ],
              [
                sym("store"),
                sym("i8"),
                sym("dptr"),
                2n,
                [
                  sym("load"),
                  sym("i8"),
                  sym("lptr"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 2n]]
                ]
              ],
              [
                sym("store"),
                sym("i8"),
                sym("dptr"),
                3n,
                [
                  sym("load"),
                  sym("i8"),
                  sym("lptr"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 3n]]
                ]
              ],
              [
                sym("store"),
                sym("i8"),
                sym("dptr"),
                4n,
                [
                  sym("load"),
                  sym("i8"),
                  sym("lptr"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 4n]]
                ]
              ],
              [
                sym("store"),
                sym("i8"),
                sym("dptr"),
                5n,
                [
                  sym("load"),
                  sym("i8"),
                  sym("lptr"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 5n]]
                ]
              ],
              [
                sym("store"),
                sym("i8"),
                sym("dptr"),
                6n,
                [
                  sym("load"),
                  sym("i8"),
                  sym("lptr"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 6n]]
                ]
              ],
              [
                sym("store"),
                sym("i8"),
                sym("dptr"),
                7n,
                [
                  sym("load"),
                  sym("i8"),
                  sym("lptr"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 7n]]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("cnt")],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              sym("i"),
              [
                sym("load"),
                sym("i8"),
                [sym("i64->ptr"), sym("lp")],
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp")], sym("i")]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Portable scalar loop for u8-vec-swizzle4 (4-byte pixel lane permutation with 0x00 / 0xff constants). */
// local
function xaAirRtW1fU8Swizzle4SwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_swizzle4_sw",
    [
      [sym("dp"), sym("i64")],
      [sym("sp"), sym("i64")],
      [sym("perm"), sym("i64")],
      [sym("cnt"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("s0"), sym("i64"), [sym("and"), sym("perm"), 7n]],
        [sym("s1"), sym("i64"), [sym("and"), [sym("shr"), sym("perm"), 3n], 7n]],
        [sym("s2"), sym("i64"), [sym("and"), [sym("shr"), sym("perm"), 6n], 7n]],
        [sym("s3"), sym("i64"), [sym("and"), [sym("shr"), sym("perm"), 9n], 7n]],
        [sym("i"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("cnt")],
        [
          sym("let*"),
          [
            [sym("off"), sym("i64"), [sym("shl"), sym("i"), 2n]],
            [sym("sptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), sym("off")]]],
            [sym("dptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), sym("off")]]],
            [
              sym("b0"),
              sym("i8"),
              [
                sym("if"),
                [sym("<"), sym("s0"), 4n],
                [sym("load"), sym("i8"), sym("sptr"), sym("s0")],
                [sym("trunc"), sym("i8"), [sym("if"), [sym("=="), sym("s0"), 4n], 0n, 255n]]
              ]
            ],
            [
              sym("b1"),
              sym("i8"),
              [
                sym("if"),
                [sym("<"), sym("s1"), 4n],
                [sym("load"), sym("i8"), sym("sptr"), sym("s1")],
                [sym("trunc"), sym("i8"), [sym("if"), [sym("=="), sym("s1"), 4n], 0n, 255n]]
              ]
            ],
            [
              sym("b2"),
              sym("i8"),
              [
                sym("if"),
                [sym("<"), sym("s2"), 4n],
                [sym("load"), sym("i8"), sym("sptr"), sym("s2")],
                [sym("trunc"), sym("i8"), [sym("if"), [sym("=="), sym("s2"), 4n], 0n, 255n]]
              ]
            ],
            [
              sym("b3"),
              sym("i8"),
              [
                sym("if"),
                [sym("<"), sym("s3"), 4n],
                [sym("load"), sym("i8"), sym("sptr"), sym("s3")],
                [sym("trunc"), sym("i8"), [sym("if"), [sym("=="), sym("s3"), 4n], 0n, 255n]]
              ]
            ]
          ],
          [sym("store"), sym("i8"), sym("dptr"), 0n, sym("b0")],
          [sym("store"), sym("i8"), sym("dptr"), 1n, sym("b1")],
          [sym("store"), sym("i8"), sym("dptr"), 2n, sym("b2")],
          [sym("store"), sym("i8"), sym("dptr"), 3n, sym("b3")]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ]
    ]
  ];
}

/** Checked 4-byte pixel swizzle: (u8-vec-swizzle4 dst doff src soff perm count-px) -> u8-vec. */
// local
function xaAirRtW1fU8Swizzle4Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_swizzle4",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("src"), sym("val")],
      [sym("soff_v"), sym("val")],
      [sym("perm_v"), sym("val")],
      [sym("cnt_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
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
          [sym("!="), [sym("and"), sym("sw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("perm_v")], 7n], 0n],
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
              [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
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
          [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
          [sym("perm"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("perm_v")], 3n]],
          [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("shr"), sym("perm"), 12n], 0n],
            [sym("u>"), [sym("and"), sym("perm"), 7n], 5n],
            [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 3n], 7n], 5n],
            [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 6n], 7n], 5n],
            [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 9n], 7n], 5n],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("u>"), sym("soff"), sym("slen")],
            [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("dlen"), sym("doff")], 2n]],
            [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("slen"), sym("soff")], 2n]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), sym("dst")]],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [sym("+"), 1n, [sym("shr"), [sym("shl"), sym("cnt"), 2n], 6n]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("nb"), sym("i64"), [sym("shl"), sym("cnt"), 2n]],
            [
              sym("ov"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("dw"), sym("sw")],
                  [sym("!="), sym("doff"), sym("soff")],
                  [
                    sym("if"),
                    [sym("u<"), sym("doff"), sym("soff")],
                    [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("nb")],
                    [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("nb")]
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
                  [sym("=="), sym("ov"), 0n],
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
            [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11n], sym("soff")]],
            [sym("done"), sym("i64"), 0n]
          ],
          [
            sym("impl"),
            [
              sym("wasm32"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("cnt"), 4n],
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4n]],
                  [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1n]
                ]
              ]
            ],
            [sym("windows"), [sym("progn")]],
            [
              sym("aarch64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("cnt"), 4n],
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4n]],
                  [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1n]
                ]
              ]
            ],
            [
              sym("portable"),
              [
                sym("if"),
                [sym(">="), sym("cnt"), 4n],
                [
                  sym("let"),
                  [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), [sym("and"), sym("fl"), 4n], 0n], [sym(">="), sym("cnt"), 8n]],
                    [
                      sym("progn"),
                      [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -8n]],
                      [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 2n]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("fl"), 8n], 0n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4n]],
                        [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1n]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("done"), sym("cnt")],
            [
              sym("call-void"),
              "rt_w1f_u8_swizzle4_sw",
              [sym("+"), sym("dp"), [sym("shl"), sym("done"), 2n]],
              [sym("+"), sym("sp"), [sym("shl"), sym("done"), 2n]],
              sym("perm"),
              [sym("-"), sym("cnt"), sym("done")]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Portable scalar deinterleave/interleave loops for ch in {2, 3, 4}. */
// local
function xaAirRtW1fU8InterleaveSwRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1f_u8_deinterleave_sw",
      [
        [sym("dp"), sym("i64")],
        [sym("dstr"), sym("i64")],
        [sym("sp"), sym("i64")],
        [sym("ch"), sym("i64")],
        [sym("cnt"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let"),
            [
              [sym("c"), sym("i64"), 0n],
              [sym("sb"), sym("i64"), [sym("+"), sym("sp"), [sym("*"), sym("i"), sym("ch")]]]
            ],
            [
              sym("while"),
              [sym("<"), sym("c"), sym("ch")],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("*"), sym("c"), sym("dstr")]]],
                sym("i"),
                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sb")], sym("c")]
              ],
              [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1f_u8_interleave_sw",
      [
        [sym("dp"), sym("i64")],
        [sym("sp"), sym("i64")],
        [sym("sstr"), sym("i64")],
        [sym("ch"), sym("i64")],
        [sym("cnt"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let"),
            [
              [sym("c"), sym("i64"), 0n],
              [sym("db"), sym("i64"), [sym("+"), sym("dp"), [sym("*"), sym("i"), sym("ch")]]]
            ],
            [
              sym("while"),
              [sym("<"), sym("c"), sym("ch")],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("db")],
                sym("c"),
                [
                  sym("load"),
                  sym("i8"),
                  [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("*"), sym("c"), sym("sstr")]]],
                  sym("i")
                ]
              ],
              [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ]
  ];
}

/** Checked deinterleave: (u8-vec-deinterleave dst doff dstride src soff ch count-px) -> u8-vec. */
// local
function xaAirRtW1fU8DeinterleaveRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_deinterleave",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("dstr_v"), sym("val")],
      [sym("src"), sym("val")],
      [sym("soff_v"), sym("val")],
      [sym("ch_v"), sym("val")],
      [sym("cnt_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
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
          [sym("!="), [sym("and"), sym("sw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("ch_v")], 7n], 0n],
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
                [sym("val->i64"), sym("dstr_v")],
                [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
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
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("dstr"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("dstr_v")], 3n]],
          [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
          [sym("ch"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("ch_v")], 3n]],
          [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("ch"), 2n],
            [sym(">"), sym("ch"), 4n],
            [sym("<"), sym("cnt"), 0n],
            [sym("<"), sym("dstr"), sym("cnt")],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("u>"), sym("soff"), sym("slen")],
            [sym("u>"), sym("cnt"), [sym("udiv"), [sym("-"), sym("slen"), sym("soff")], sym("ch")]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("if"),
          [sym(">"), sym("cnt"), 0n],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]],
              [
                sym("u>"),
                [sym("-"), sym("ch"), 1n],
                [sym("udiv"), [sym("-"), [sym("-"), sym("dlen"), sym("doff")], sym("cnt")], sym("dstr")]
              ]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), sym("dst")]],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [sym("+"), 1n, [sym("shr"), [sym("*"), sym("ch"), sym("cnt")], 6n]]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("dspan"),
              sym("i64"),
              [sym("+"), [sym("*"), [sym("-"), sym("ch"), 1n], sym("dstr")], sym("cnt")]
            ],
            [sym("sspan"), sym("i64"), [sym("*"), sym("ch"), sym("cnt")]],
            [
              sym("ov"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("dw"), sym("sw")],
                  [
                    sym("if"),
                    [sym("u<"), sym("doff"), sym("soff")],
                    [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("dspan")],
                    [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("sspan")]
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
                  [sym("=="), sym("ov"), 0n],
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
            [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11n], sym("soff")]],
            [sym("done"), sym("i64"), 0n]
          ],
          [
            sym("impl"),
            [
              sym("wasm32"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("cnt"), 16n],
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16n]],
                  [
                    sym("call"),
                    "rt_r4_deinterleave_hw",
                    sym("dp"),
                    sym("dstr"),
                    sym("sp"),
                    sym("ch"),
                    sym("done"),
                    1n
                  ]
                ]
              ]
            ],
            [sym("windows"), [sym("progn")]],
            [
              sym("aarch64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("cnt"), 16n],
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16n]],
                  [
                    sym("call"),
                    "rt_r4_deinterleave_hw",
                    sym("dp"),
                    sym("dstr"),
                    sym("sp"),
                    sym("ch"),
                    sym("done"),
                    1n
                  ]
                ]
              ]
            ],
            [
              sym("portable"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("cnt"), 16n],
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 12n], 0n]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16n]],
                  [
                    sym("call"),
                    "rt_r4_deinterleave_hw",
                    sym("dp"),
                    sym("dstr"),
                    sym("sp"),
                    sym("ch"),
                    sym("done"),
                    1n
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("done"), sym("cnt")],
            [
              sym("call-void"),
              "rt_w1f_u8_deinterleave_sw",
              [sym("+"), sym("dp"), sym("done")],
              sym("dstr"),
              [sym("+"), sym("sp"), [sym("*"), sym("done"), sym("ch")]],
              sym("ch"),
              [sym("-"), sym("cnt"), sym("done")]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Checked interleave: (u8-vec-interleave dst doff src soff sstride ch count-px) -> u8-vec. */
// local
function xaAirRtW1fU8InterleaveRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_interleave",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("src"), sym("val")],
      [sym("soff_v"), sym("val")],
      [sym("sstr_v"), sym("val")],
      [sym("ch_v"), sym("val")],
      [sym("cnt_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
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
          [sym("!="), [sym("and"), sym("sw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("ch_v")], 7n], 0n],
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
                [sym("val->i64"), sym("soff_v")],
                [sym("or"), [sym("val->i64"), sym("sstr_v")], [sym("val->i64"), sym("cnt_v")]]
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
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
          [sym("sstr"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sstr_v")], 3n]],
          [sym("ch"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("ch_v")], 3n]],
          [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("ch"), 2n],
            [sym(">"), sym("ch"), 4n],
            [sym("<"), sym("cnt"), 0n],
            [sym("<"), sym("sstr"), sym("cnt")],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("u>"), sym("soff"), sym("slen")],
            [sym("u>"), sym("cnt"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("ch")]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("if"),
          [sym(">"), sym("cnt"), 0n],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]],
              [
                sym("u>"),
                [sym("-"), sym("ch"), 1n],
                [sym("udiv"), [sym("-"), [sym("-"), sym("slen"), sym("soff")], sym("cnt")], sym("sstr")]
              ]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), sym("dst")]],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [sym("+"), 1n, [sym("shr"), [sym("*"), sym("ch"), sym("cnt")], 6n]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("dspan"), sym("i64"), [sym("*"), sym("ch"), sym("cnt")]],
            [
              sym("sspan"),
              sym("i64"),
              [sym("+"), [sym("*"), [sym("-"), sym("ch"), 1n], sym("sstr")], sym("cnt")]
            ],
            [
              sym("ov"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("dw"), sym("sw")],
                  [
                    sym("if"),
                    [sym("u<"), sym("doff"), sym("soff")],
                    [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("dspan")],
                    [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("sspan")]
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
                  [sym("=="), sym("ov"), 0n],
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
            [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11n], sym("soff")]],
            [sym("done"), sym("i64"), 0n]
          ],
          [
            sym("impl"),
            [
              sym("wasm32"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("cnt"), 16n],
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16n]],
                  [sym("call"), "rt_r4_interleave_hw", sym("dp"), sym("sp"), sym("sstr"), sym("ch"), sym("done"), 1n]
                ]
              ]
            ],
            [sym("windows"), [sym("progn")]],
            [
              sym("aarch64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("cnt"), 16n],
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16n]],
                  [sym("call"), "rt_r4_interleave_hw", sym("dp"), sym("sp"), sym("sstr"), sym("ch"), sym("done"), 1n]
                ]
              ]
            ],
            [
              sym("portable"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("cnt"), 16n],
                  [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 12n], 0n]
                ],
                [
                  sym("progn"),
                  [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16n]],
                  [sym("call"), "rt_r4_interleave_hw", sym("dp"), sym("sp"), sym("sstr"), sym("ch"), sym("done"), 1n]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("done"), sym("cnt")],
            [
              sym("call-void"),
              "rt_w1f_u8_interleave_sw",
              [sym("+"), sym("dp"), [sym("*"), sym("done"), sym("ch")]],
              [sym("+"), sym("sp"), sym("done")],
              sym("sstr"),
              sym("ch"),
              [sym("-"), sym("cnt"), sym("done")]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Portable scalar loop for u8-vec-macc-u8: exact signed 32-bit multiply-accumulate over 1..4 u8 lanes. */
// local
function xaAirRtW1fU8MaccSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_macc_sw",
    [
      [sym("dp"), sym("i64")],
      [sym("ptrs"), sym("i64")],
      [sym("spec"), sym("i64")],
      [sym("start"), sym("i64")],
      [sym("cnt"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("spec")], 0n]],
        [sym("bias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("spec")], 80n]],
        [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("spec")], 88n]],
        [sym("i"), sym("i64"), sym("start")],
        [sym("end"), sym("i64"), [sym("+"), sym("start"), sym("cnt")]]
      ],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("end")],
        [
          sym("let"),
          [[sym("acc"), sym("i64"), sym("bias")], [sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("nl")],
            [
              sym("let*"),
              [
                [
                  sym("sp"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ptrs")], [sym("shl"), sym("k"), 3n]]
                ],
                [
                  sym("ck"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("spec")],
                    [sym("shl"), [sym("+"), 2n, sym("k")], 3n]
                  ]
                ],
                [
                  sym("stk"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("spec")],
                    [sym("shl"), [sym("+"), 6n, sym("k")], 3n]
                  ]
                ],
                [
                  sym("idx"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("stk"), 0n],
                    0n,
                    [
                      sym("if"),
                      [sym(">"), sym("stk"), 0n],
                      [sym("*"), sym("stk"), sym("i")],
                      [
                        sym("if"),
                        [sym("=="), sym("stk"), -2n],
                        [sym("shr"), sym("i"), 1n],
                        [sym("shl"), [sym("shr"), sym("i"), 1n], 1n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("bv"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp")], sym("idx")]]
                ]
              ],
              [sym("set!"), sym("acc"), [sym("+"), sym("acc"), [sym("*"), sym("ck"), sym("bv")]]]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [
            sym("let*"),
            [
              [sym("v"), sym("i64"), [sym("sar"), sym("acc"), sym("sh")]],
              [
                sym("cl"),
                sym("i64"),
                [sym("if"), [sym("<"), sym("v"), 0n], 0n, [sym("if"), [sym(">"), sym("v"), 255n], 255n, sym("v")]]
              ]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              sym("i"),
              [sym("trunc"), sym("i8"), sym("cl")]
            ]
          ]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ]
    ]
  ];
}

/** Validate one lane of u8-vec-macc-u8; returns required source span (>= 0) or -1 on error. */
// local
function xaAirRtW1fU8MaccLaneChkRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_macc_lane_chk",
    [
      [sym("ck"), sym("i64")],
      [sym("stk"), sym("i64")],
      [sym("ok"), sym("i64")],
      [sym("slen"), sym("i64")],
      [sym("cnt"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [
        sym("or"),
        [sym("<"), sym("ck"), -65535n],
        [sym(">"), sym("ck"), 65535n],
        [sym("u>"), sym("ok"), sym("slen")]
      ],
      [sym("ret"), -1n]
    ],
    [
      sym("if"),
      [
        sym("and"),
        [sym("!="), sym("stk"), 0n],
        [sym("!="), sym("stk"), 1n],
        [sym("!="), sym("stk"), 2n],
        [sym("!="), sym("stk"), 3n],
        [sym("!="), sym("stk"), 4n],
        [sym("!="), sym("stk"), -2n],
        [sym("!="), sym("stk"), -4n]
      ],
      [sym("ret"), -1n]
    ],
    [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), 0n]],
    [
      sym("let"),
      [[sym("rem"), sym("i64"), [sym("-"), sym("slen"), sym("ok")]]],
      [
        sym("if"),
        [sym("=="), sym("stk"), 0n],
        [sym("ret"), [sym("if"), [sym("u>="), sym("rem"), 1n], 1n, -1n]]
      ],
      [
        sym("if"),
        [sym(">"), sym("stk"), 0n],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("rem"), 0n],
            [sym("u>"), [sym("-"), sym("cnt"), 1n], [sym("udiv"), [sym("-"), sym("rem"), 1n], sym("stk")]]
          ],
          [sym("ret"), -1n],
          [sym("ret"), [sym("+"), [sym("*"), [sym("-"), sym("cnt"), 1n], sym("stk")], 1n]]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("req"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("stk"), -2n],
              [sym("+"), [sym("shr"), [sym("-"), sym("cnt"), 1n], 1n], 1n],
              [sym("+"), [sym("shl"), [sym("shr"), [sym("-"), sym("cnt"), 1n], 1n], 1n], 1n]
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("u<="), sym("req"), sym("rem")], sym("req"), -1n]]
      ]
    ]
  ];
}

/** Checked 1..4 lane u8 multiply-accumulate: (u8-vec-macc-u8 dst doff s0 s1 s2 s3 offs spec) -> u8-vec. */
// local
function xaAirRtW1fU8MaccRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_u8_macc",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("s0"), sym("val")],
      [sym("s1"), sym("val")],
      [sym("s2"), sym("val")],
      [sym("s3"), sym("val")],
      [sym("offs"), sym("val")],
      [sym("spec"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("w0"), sym("i64"), [sym("val->i64"), sym("s0")]],
        [sym("w1"), sym("i64"), [sym("val->i64"), sym("s1")]],
        [sym("w2"), sym("i64"), [sym("val->i64"), sym("s2")]],
        [sym("w3"), sym("i64"), [sym("val->i64"), sym("s3")]],
        [sym("ow"), sym("i64"), [sym("val->i64"), sym("offs")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("spec")]]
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
          [sym("!="), [sym("and"), sym("w0"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w0")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w0")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("w1"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w1")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w1")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("w2"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w2")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w2")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("w3"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w3")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w3")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("ow"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], -5n], 248n], 136n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 136n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("doff_v")], 7n], 0n],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 3n], 4n],
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n], 12n]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("sp_p"), sym("i64"), [sym("+"), sym("pw"), 11n]],
          [sym("op_p"), sym("i64"), [sym("+"), sym("ow"), 11n]],
          [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], 0n]],
          [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], 8n]],
          [sym("bias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], 80n]],
          [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], 88n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("nl"), 1n],
            [sym(">"), sym("nl"), 4n],
            [sym("<"), sym("cnt"), 0n],
            [sym("<"), sym("bias"), -536870912n],
            [sym(">"), sym("bias"), 536870912n],
            [sym("<"), sym("sh"), 0n],
            [sym(">"), sym("sh"), 31n],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let"),
          [
            [sym("ov"), sym("i64"), 0n],
            [sym("wide"), sym("i64"), 0n],
            [sym("hw_done"), sym("i64"), [sym("and"), sym("cnt"), -16n]],
            [sym("k"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("nl")],
            [
              sym("let*"),
              [
                [
                  sym("skw"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("k"), 0n],
                    sym("w0"),
                    [
                      sym("if"),
                      [sym("=="), sym("k"), 1n],
                      sym("w1"),
                      [sym("if"), [sym("=="), sym("k"), 2n], sym("w2"), sym("w3")]
                    ]
                  ]
                ],
                [
                  sym("ck"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("sp_p")],
                    [sym("shl"), [sym("+"), 2n, sym("k")], 3n]
                  ]
                ],
                [
                  sym("stk"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("sp_p")],
                    [sym("shl"), [sym("+"), 6n, sym("k")], 3n]
                  ]
                ],
                [
                  sym("ok"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_p")], [sym("shl"), sym("k"), 3n]]
                ],
                [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("skw")], 3n]],
                [
                  sym("req"),
                  sym("i64"),
                  [sym("call"), "rt_w1f_u8_macc_lane_chk", sym("ck"), sym("stk"), sym("ok"), sym("slen"), sym("cnt")]
                ]
              ],
              [sym("if"), [sym("<"), sym("req"), 0n], [sym("tailcall"), "rt_prim_oob_val"]],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("ck"), -32767n], [sym(">"), sym("ck"), 32767n]],
                [sym("set!"), sym("wide"), 1n]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">"), sym("hw_done"), 0n],
                  [sym("or"), [sym("=="), sym("stk"), -4n], [sym(">="), sym("stk"), 2n]]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("need"),
                      sym("i64"),
                      [sym("if"), [sym("=="), sym("stk"), -4n], sym("hw_done"), [sym("*"), sym("hw_done"), sym("stk")]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), [sym("-"), sym("slen"), sym("ok")], sym("need")],
                    [sym("set!"), sym("hw_done"), [sym("and"), [sym("-"), sym("cnt"), 1n], -16n]]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("dw"), sym("skw")],
                  [sym(">"), sym("cnt"), 0n],
                  [sym("or"), [sym("!="), sym("stk"), 1n], [sym("!="), sym("doff"), sym("ok")]]
                ],
                [
                  sym("if"),
                  [
                    sym("if"),
                    [sym("u<"), sym("doff"), sym("ok")],
                    [sym("u<"), [sym("-"), sym("ok"), sym("doff")], sym("cnt")],
                    [sym("u<"), [sym("-"), sym("doff"), sym("ok")], sym("req")]
                  ],
                  [sym("set!"), sym("ov"), 1n]
                ]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), sym("dst")]],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("+"), 1n, [sym("shr"), [sym("*"), sym("nl"), sym("cnt")], 6n]]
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
                    [sym("=="), sym("ov"), 0n],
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
              [sym("o2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("offs")], 11n]],
              [sym("p2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("spec")], 11n]],
              [sym("ptrs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("ptrs")],
              0n,
              [
                sym("+"),
                [sym("+"), [sym("val->i64"), sym("s0")], 11n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o2")], 0n]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("ptrs")],
              8n,
              [
                sym("+"),
                [sym("+"), [sym("val->i64"), sym("s1")], 11n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o2")], 8n]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("ptrs")],
              16n,
              [
                sym("+"),
                [sym("+"), [sym("val->i64"), sym("s2")], 11n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o2")], 16n]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("ptrs")],
              24n,
              [
                sym("+"),
                [sym("+"), [sym("val->i64"), sym("s3")], 11n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o2")], 24n]
              ]
            ],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">="), sym("hw_done"), 16n],
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("done"), sym("hw_done")],
                    [sym("call"), "rt_r4_macc_u8_hw", sym("dp"), sym("ptrs"), sym("p2"), sym("done"), 1n]
                  ]
                ]
              ],
              [sym("windows"), [sym("progn")]],
              [
                sym("aarch64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">="), sym("hw_done"), 16n],
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("done"), sym("hw_done")],
                    [sym("call"), "rt_r4_macc_u8_hw", sym("dp"), sym("ptrs"), sym("p2"), sym("done"), 1n]
                  ]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("if"),
                  [sym(">="), sym("hw_done"), 16n],
                  [
                    sym("let"),
                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("fl"), 4n], 0n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("done"), sym("hw_done")],
                        [sym("call"), "rt_r4_macc_u8_hw", sym("dp"), sym("ptrs"), sym("p2"), sym("done"), 2n]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("!="), [sym("and"), sym("fl"), 8n], 0n], [sym("=="), sym("wide"), 0n]],
                        [
                          sym("progn"),
                          [sym("set!"), sym("done"), sym("hw_done")],
                          [sym("call"), "rt_r4_macc_u8_hw", sym("dp"), sym("ptrs"), sym("p2"), sym("done"), 1n]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("done"), sym("cnt")],
              [
                sym("call-void"),
                "rt_w1f_u8_macc_sw",
                sym("dp"),
                sym("ptrs"),
                sym("p2"),
                sym("done"),
                [sym("-"), sym("cnt"), sym("done")]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Portable scalar horizontal resampler (64-bit exact accumulators, deterministic clamp_i32 store). */
// local
function xaAirRtW1fResampleHSwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_resample_h_sw",
    [
      [sym("dp"), sym("i64")],
      [sym("sp"), sym("i64")],
      [sym("tidx"), sym("i64")],
      [sym("tw"), sym("i64")],
      [sym("toff"), sym("i64")],
      [sym("pp"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("ocnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0n]],
        [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 8n]],
        [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 16n]],
        [sym("rbias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 24n]],
        [sym("sdiv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 32n]],
        [sym("d"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<"), sym("d"), sym("ocnt")],
        [
          sym("let"),
          [
            [
              sym("t0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], [sym("shl"), sym("d"), 3n]]
            ],
            [
              sym("t1"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), sym("toff")],
                [sym("shl"), [sym("+"), sym("d"), 1n], 3n]
              ]
            ],
            [sym("c"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("c"), sym("ch")],
            [
              sym("let"),
              [[sym("sum"), sym("i64"), 0n], [true, sym("i64"), sym("t0")]],
              [
                sym("while"),
                [sym("<"), true, sym("t1")],
                [
                  sym("let*"),
                  [
                    [
                      sym("ti"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tidx")], [sym("shl"), true, 3n]]
                    ],
                    [
                      sym("w"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tw")], [sym("shl"), true, 3n]]
                    ],
                    [
                      sym("px"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("load"),
                          sym("i8"),
                          [sym("i64->ptr"), sym("sp")],
                          [sym("+"), [sym("*"), sym("ti"), sym("ch")], sym("c")]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("sum"), [sym("+"), sym("sum"), [sym("*"), sym("w"), sym("px")]]]
                ],
                [sym("set!"), true, [sym("+"), true, 1n]]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("res"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("mode"), 0n],
                      [sym("sar"), [sym("+"), sym("sum"), sym("rbias")], sym("sdiv")],
                      [sym("udiv"), [sym("+"), [sym("shl"), sym("sum"), 8n], sym("rbias")], sym("sdiv")]
                    ]
                  ],
                  [
                    sym("cl"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("<"), sym("res"), -2147483648n],
                      -2147483648n,
                      [sym("if"), [sym(">"), sym("res"), 2147483647n], 2147483647n, sym("res")]
                    ]
                  ]
                ],
                [
                  sym("store"),
                  sym("i32"),
                  [sym("i64->ptr"), sym("dp")],
                  [sym("shl"), [sym("+"), [sym("*"), sym("d"), sym("ch")], sym("c")], 2n],
                  [sym("trunc"), sym("i32"), sym("cl")]
                ]
              ]
            ],
            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
          ]
        ],
        [sym("set!"), sym("d"), [sym("+"), sym("d"), 1n]]
      ]
    ]
  ];
}

/** Metered tap-table validator for u8-vec-resample-h; returns saturated total_taps (>= 0) or -1 on error. */
// local
function xaAirRtW1fResampleHChkRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_resample_h_chk",
    [
      [sym("ocnt"), sym("i64")],
      [sym("mode"), sym("i64")],
      [sym("max_px"), sym("i64")],
      [sym("tidx"), sym("i64")],
      [sym("tw"), sym("i64")],
      [sym("toff"), sym("i64")],
      [sym("min_t"), sym("i64")],
      [sym("sb"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [
      sym("if"),
      [sym("=="), sym("sb"), 2n],
      [
        sym("call-void"),
        "rt_w1d_sb_charge",
        [sym("+"), 1n, [sym("shr"), [sym("+"), sym("ocnt"), 1n], 6n]]
      ]
    ],
    [
      sym("let"),
      [
        [sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], 0n]],
        [sym("tot"), sym("i64"), 0n],
        [sym("d"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("prev"), 0n], [sym("u>"), sym("prev"), sym("min_t")]],
        [sym("ret"), -1n]
      ],
      [
        sym("while"),
        [sym("<"), sym("d"), sym("ocnt")],
        [
          sym("let"),
          [
            [
              sym("nxt"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), sym("toff")],
                [sym("shl"), [sym("+"), sym("d"), 1n], 3n]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("nxt"), sym("prev")],
              [sym("u>"), sym("nxt"), sym("min_t")],
              [sym("u>"), [sym("-"), sym("nxt"), sym("prev")], 65536n]
            ],
            [sym("ret"), -1n]
          ],
          [
            sym("let"),
            [[sym("nt"), sym("i64"), [sym("-"), sym("nxt"), sym("prev")]]],
            [
              sym("if"),
              [sym("u>"), [sym("-"), 4611686018427387903n, sym("tot")], sym("nt")],
              [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("nt")]],
              [sym("set!"), sym("tot"), 4611686018427387903n]
            ]
          ],
          [sym("set!"), sym("prev"), sym("nxt")]
        ],
        [sym("set!"), sym("d"), [sym("+"), sym("d"), 1n]]
      ],
      [
        sym("if"),
        [sym("=="), sym("sb"), 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("tot"), 6n]]]
      ],
      [sym("set!"), sym("d"), 0n],
      [
        sym("while"),
        [sym("<"), sym("d"), sym("ocnt")],
        [
          sym("let"),
          [
            [
              true,
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], [sym("shl"), sym("d"), 3n]]
            ],
            [
              sym("t1"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), sym("toff")],
                [sym("shl"), [sym("+"), sym("d"), 1n], 3n]
              ]
            ],
            [sym("saw"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), true, sym("t1")],
            [
              sym("let*"),
              [
                [
                  sym("ti"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tidx")], [sym("shl"), true, 3n]]
                ],
                [
                  sym("w"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tw")], [sym("shl"), true, 3n]]
                ],
                [sym("aw"), sym("i64"), [sym("if"), [sym("<"), sym("w"), 0n], [sym("-"), 0n, sym("w")], sym("w")]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("ti"), 0n],
                  [sym("u>="), sym("ti"), sym("max_px")],
                  [sym("u>"), sym("aw"), 1048576n],
                  [sym("and"), [sym("=="), sym("mode"), 1n], [sym("<"), sym("w"), 0n]]
                ],
                [sym("ret"), -1n]
              ],
              [sym("set!"), sym("saw"), [sym("+"), sym("saw"), sym("aw")]],
              [sym("if"), [sym("u>"), sym("saw"), 1073741824n], [sym("ret"), -1n]]
            ],
            [sym("set!"), true, [sym("+"), true, 1n]]
          ]
        ],
        [sym("set!"), sym("d"), [sym("+"), sym("d"), 1n]]
      ],
      [sym("ret"), sym("tot")]
    ]
  ];
}

/** Checked horizontal resampler: (u8-vec-resample-h dst16 doff16 src soff taps-idx taps-w taps-off params) -> i32-vec. */
// local
function xaAirRtW1fResampleHRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_resample_h",
    [
      [sym("dst16"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("src"), sym("val")],
      [sym("soff_v"), sym("val")],
      [sym("tidx"), sym("val")],
      [sym("tw"), sym("val")],
      [sym("toff"), sym("val")],
      [sym("params"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst16")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
        [sym("iw"), sym("i64"), [sym("val->i64"), sym("tidx")]],
        [sym("ww"), sym("i64"), [sym("val->i64"), sym("tw")]],
        [sym("ow"), sym("i64"), [sym("val->i64"), sym("toff")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("params")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 184n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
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
          [sym("!="), [sym("and"), sym("iw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("iw")], -5n], 248n], 136n],
          [sym("!="), [sym("and"), sym("ww"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], -5n], 248n], 136n],
          [sym("!="), [sym("and"), sym("ow"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], -5n], 248n], 136n],
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 136n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [sym("and"), [sym("or"), [sym("val->i64"), sym("doff_v")], [sym("val->i64"), sym("soff_v")]], 7n],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("if"),
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n], 5n],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]],
          [sym("pp"), sym("i64"), [sym("+"), sym("pw"), 11n]],
          [sym("ocnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0n]],
          [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 8n]],
          [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 16n]],
          [sym("rbias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 24n]],
          [sym("sdiv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 32n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("ch"), 1n],
            [sym(">"), sym("ch"), 4n],
            [sym("<"), sym("ocnt"), 0n],
            [sym("<"), sym("mode"), 0n],
            [sym(">"), sym("mode"), 1n],
            [sym("u>"), sym("soff"), sym("slen")],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("u>"), sym("ocnt"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("ch")]],
            [sym("<"), sym("rbias"), -536870912n],
            [sym(">"), sym("rbias"), 536870912n],
            [
              sym("if"),
              [sym("=="), sym("mode"), 0n],
              [sym("or"), [sym("<"), sym("sdiv"), 0n], [sym(">"), sym("sdiv"), 30n]],
              [sym("or"), [sym("<"), sym("sdiv"), 1n], [sym("<"), sym("rbias"), 0n]]
            ],
            [sym("u>="), sym("ocnt"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 3n]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("il"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("iw")], 3n]],
            [sym("wl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], 3n]],
            [sym("min_t"), sym("i64"), [sym("if"), [sym("<"), sym("il"), sym("wl")], sym("il"), sym("wl")]],
            [
              sym("tot"),
              sym("i64"),
              [
                sym("call"),
                "rt_w1f_resample_h_chk",
                sym("ocnt"),
                sym("mode"),
                [sym("udiv"), [sym("-"), sym("slen"), sym("soff")], sym("ch")],
                [sym("+"), sym("iw"), 11n],
                [sym("+"), sym("ww"), 11n],
                [sym("+"), sym("ow"), 11n],
                sym("min_t"),
                sym("sb")
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("tot"), 0n], [sym("tailcall"), "rt_prim_oob_val"]],
          [sym("if"), [sym("=="), sym("ocnt"), 0n], [sym("ret"), sym("dst16")]],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [
              sym("let"),
              [[sym("m"), sym("i64"), [sym("if"), [sym("u>"), sym("tot"), sym("ocnt")], sym("tot"), sym("ocnt")]]],
              [
                sym("if"),
                [sym("u>"), sym("m"), [sym("udiv"), 72057594037927935n, sym("ch")]],
                [sym("call-void"), "rt_w1d_sb_charge", 72057594037927935n],
                [
                  sym("call-void"),
                  "rt_w1d_sb_charge",
                  [sym("+"), 1n, [sym("shr"), [sym("*"), sym("ch"), sym("m")], 6n]]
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
                    [
                      sym("=="),
                      [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst16")], 5n]],
                      1n
                    ]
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
                  sym("dst16"),
                  [sym("call"), "rt_w1f_clone_i32v", sym("dst16"), sym("dlen"), sym("sb")]
                ]
              ],
              [
                sym("dp"),
                sym("i64"),
                [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], [sym("shl"), sym("doff"), 2n]]
              ],
              [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11n], sym("soff")]],
              [sym("ip2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("tidx")], 11n]],
              [sym("wp2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("tw")], 11n]],
              [sym("op2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("toff")], 11n]],
              [sym("pp2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("params")], 11n]],
              [sym("ran_hw"), sym("i64"), 0n]
            ],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("ch"), 4n],
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("call"),
                      "rt_r4_resample_h_hw",
                      sym("dp"),
                      sym("sp"),
                      sym("ip2"),
                      sym("wp2"),
                      sym("op2"),
                      sym("pp2")
                    ],
                    [sym("set!"), sym("ran_hw"), 1n]
                  ]
                ]
              ],
              [sym("windows"), [sym("progn")]],
              [
                sym("portable"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("ch"), 4n],
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("call"),
                      "rt_r4_resample_h_hw",
                      sym("dp"),
                      sym("sp"),
                      sym("ip2"),
                      sym("wp2"),
                      sym("op2"),
                      sym("pp2")
                    ],
                    [sym("set!"), sym("ran_hw"), 1n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("ran_hw"), 0n],
              [
                sym("call-void"),
                "rt_w1f_resample_h_sw",
                sym("dp"),
                sym("sp"),
                sym("ip2"),
                sym("wp2"),
                sym("op2"),
                sym("pp2")
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Portable scalar vertical resampler row loop (exact signed 64-bit accumulators for all i32 hbuf values). */
// local
function xaAirRtW1fResampleV16SwRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_resample_v16_sw",
    [
      [sym("dp"), sym("i64")],
      [sym("hp"), sym("i64")],
      [sym("hstr"), sym("i64")],
      [sym("tidx"), sym("i64")],
      [sym("tw"), sym("i64")],
      [sym("desc"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("k0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 0n]],
        [sym("re"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 8n]],
        [sym("t0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 16n]],
        [sym("t1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 24n]],
        [sym("sy0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 32n]],
        [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 40n]],
        [sym("rbias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 48n]],
        [sym("sdiv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 56n]],
        [sym("k"), sym("i64"), sym("k0")]
      ],
      [
        sym("while"),
        [sym("<"), sym("k"), sym("re")],
        [
          sym("let"),
          [[sym("sum"), sym("i64"), 0n], [true, sym("i64"), sym("t0")]],
          [
            sym("while"),
            [sym("<"), true, sym("t1")],
            [
              sym("let*"),
              [
                [
                  sym("ty"),
                  sym("i64"),
                  [
                    sym("-"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tidx")], [sym("shl"), true, 3n]],
                    sym("sy0")
                  ]
                ],
                [
                  sym("w"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tw")], [sym("shl"), true, 3n]]
                ],
                [
                  sym("hv"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("hp")],
                      [sym("shl"), [sym("+"), [sym("*"), sym("ty"), sym("hstr")], sym("k")], 2n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("sum"), [sym("+"), sym("sum"), [sym("*"), sym("w"), sym("hv")]]]
            ],
            [sym("set!"), true, [sym("+"), true, 1n]]
          ],
          [
            sym("let*"),
            [
              [sym("num"), sym("i64"), [sym("+"), sym("sum"), sym("rbias")]],
              [
                sym("v"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("mode"), 0n],
                  [sym("sar"), sym("num"), sym("sdiv")],
                  [sym("if"), [sym("<="), sym("num"), 0n], 0n, [sym("udiv"), sym("num"), sym("sdiv")]]
                ]
              ],
              [
                sym("cl"),
                sym("i64"),
                [sym("if"), [sym("<"), sym("v"), 0n], 0n, [sym("if"), [sym(">"), sym("v"), 255n], 255n, sym("v")]]
              ]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("dp")],
              sym("k"),
              [sym("trunc"), sym("i8"), sym("cl")]
            ]
          ]
        ],
        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
      ]
    ]
  ];
}

/** Metered tap-table validator for u8-vec-resample-v16; returns saturated total_taps (>= 0) or -1 on error. */
// local
function xaAirRtW1fResampleV16ChkRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_resample_v16_chk",
    [
      [sym("dh"), sym("i64")],
      [sym("dw_pos"), sym("i64")],
      [sym("sy0"), sym("i64")],
      [sym("y0"), sym("i64")],
      [sym("h_rows"), sym("i64")],
      [sym("tidx"), sym("i64")],
      [sym("tw"), sym("i64")],
      [sym("toff"), sym("i64")],
      [sym("min_t"), sym("i64")],
      [sym("sb"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [
      sym("if"),
      [sym("=="), sym("sb"), 2n],
      [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), [sym("+"), sym("dh"), 1n], 6n]]]
    ],
    [
      sym("let"),
      [
        [
          sym("prev"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], [sym("shl"), sym("y0"), 3n]]
        ],
        [sym("tot"), sym("i64"), 0n],
        [sym("r"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("prev"), 0n], [sym("u>"), sym("prev"), sym("min_t")]],
        [sym("ret"), -1n]
      ],
      [
        sym("while"),
        [sym("<"), sym("r"), sym("dh")],
        [
          sym("let"),
          [
            [
              sym("nxt"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), sym("toff")],
                [sym("shl"), [sym("+"), [sym("+"), sym("y0"), sym("r")], 1n], 3n]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("nxt"), sym("prev")],
              [sym("u>"), sym("nxt"), sym("min_t")],
              [sym("u>"), [sym("-"), sym("nxt"), sym("prev")], 65536n]
            ],
            [sym("ret"), -1n]
          ],
          [
            sym("let"),
            [[sym("nt"), sym("i64"), [sym("-"), sym("nxt"), sym("prev")]]],
            [
              sym("if"),
              [sym("u>"), [sym("-"), 4611686018427387903n, sym("tot")], sym("nt")],
              [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("nt")]],
              [sym("set!"), sym("tot"), 4611686018427387903n]
            ]
          ],
          [sym("set!"), sym("prev"), sym("nxt")]
        ],
        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
      ],
      [
        sym("if"),
        [sym("=="), sym("sb"), 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("tot"), 6n]]]
      ],
      [sym("set!"), sym("r"), 0n],
      [
        sym("while"),
        [sym("<"), sym("r"), sym("dh")],
        [
          sym("let"),
          [
            [
              true,
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), sym("toff")],
                [sym("shl"), [sym("+"), sym("y0"), sym("r")], 3n]
              ]
            ],
            [
              sym("t1"),
              sym("i64"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), sym("toff")],
                [sym("shl"), [sym("+"), [sym("+"), sym("y0"), sym("r")], 1n], 3n]
              ]
            ],
            [sym("saw"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), true, sym("t1")],
            [
              sym("let*"),
              [
                [
                  sym("ti"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tidx")], [sym("shl"), true, 3n]]
                ],
                [
                  sym("w"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tw")], [sym("shl"), true, 3n]]
                ],
                [sym("aw"), sym("i64"), [sym("if"), [sym("<"), sym("w"), 0n], [sym("-"), 0n, sym("w")], sym("w")]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("dw_pos"), 0n],
                  [
                    sym("or"),
                    [sym("<"), sym("ti"), sym("sy0")],
                    [sym("u>="), [sym("-"), sym("ti"), sym("sy0")], sym("h_rows")]
                  ]
                ],
                [sym("ret"), -1n]
              ],
              [sym("if"), [sym("u>"), sym("aw"), 1048576n], [sym("ret"), -1n]],
              [sym("set!"), sym("saw"), [sym("+"), sym("saw"), sym("aw")]],
              [sym("if"), [sym("u>"), sym("saw"), 1073741824n], [sym("ret"), -1n]]
            ],
            [sym("set!"), true, [sym("+"), true, 1n]]
          ]
        ],
        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
      ],
      [sym("ret"), sym("tot")]
    ]
  ];
}

/** Checked vertical resampler: (u8-vec-resample-v16 dst doff hbuf hstride taps-idx taps-w taps-off params) -> u8-vec. */
// local
function xaAirRtW1fResampleV16Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1f_resample_v16",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("hbuf"), sym("val")],
      [sym("hstr_v"), sym("val")],
      [sym("tidx"), sym("val")],
      [sym("tw"), sym("val")],
      [sym("toff"), sym("val")],
      [sym("params"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("hw"), sym("i64"), [sym("val->i64"), sym("hbuf")]],
        [sym("iw"), sym("i64"), [sym("val->i64"), sym("tidx")]],
        [sym("ww"), sym("i64"), [sym("val->i64"), sym("tw")]],
        [sym("ow"), sym("i64"), [sym("val->i64"), sym("toff")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("params")]]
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
          [sym("!="), [sym("and"), sym("hw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hw")], -5n], 248n], 184n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("iw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("iw")], -5n], 248n], 136n],
          [sym("!="), [sym("and"), sym("ww"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], -5n], 248n], 136n],
          [sym("!="), [sym("and"), sym("ow"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], -5n], 248n], 136n],
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 136n]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [sym("and"), [sym("or"), [sym("val->i64"), sym("doff_v")], [sym("val->i64"), sym("hstr_v")]], 7n],
          0n
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("if"),
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n], 9n],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
          [sym("hstr"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hstr_v")], 3n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
          [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hw")], 3n]],
          [sym("olen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 3n]],
          [sym("pp"), sym("i64"), [sym("+"), sym("pw"), 11n]],
          [sym("dst_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0n]],
          [sym("dst_h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 8n]],
          [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 16n]],
          [sym("sy0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 24n]],
          [sym("y0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 32n]],
          [sym("dstr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 40n]],
          [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 48n]],
          [sym("rbias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 56n]],
          [sym("sdiv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 64n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("ch"), 1n],
            [sym(">"), sym("ch"), 4n],
            [sym("<"), sym("dst_w"), 0n],
            [sym("<"), sym("dst_h"), 0n],
            [sym("<"), sym("sy0"), 0n],
            [sym("<"), sym("y0"), 0n],
            [sym("<"), sym("mode"), 0n],
            [sym(">"), sym("mode"), 1n],
            [sym("u>"), sym("doff"), sym("dlen")],
            [sym("<"), sym("rbias"), -536870912n],
            [sym(">"), sym("rbias"), 536870912n],
            [
              sym("if"),
              [sym("=="), sym("mode"), 0n],
              [sym("or"), [sym("<"), sym("sdiv"), 0n], [sym(">"), sym("sdiv"), 30n]],
              [sym("<"), sym("sdiv"), 1n]
            ],
            [
              sym("and"),
              [sym(">"), sym("dst_w"), 0n],
              [sym("u>"), sym("dst_w"), [sym("udiv"), 268435456n, sym("ch")]]
            ],
            [sym("u>="), sym("y0"), sym("olen")],
            [sym("u>"), sym("dst_h"), [sym("-"), [sym("-"), sym("olen"), 1n], sym("y0")]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let"),
          [[sym("re"), sym("i64"), [sym("*"), sym("dst_w"), sym("ch")]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("hstr"), sym("re")], [sym("<"), sym("dstr"), sym("re")]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("and"), [sym(">"), sym("dst_h"), 0n], [sym(">"), sym("dst_w"), 0n]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>"), sym("re"), [sym("-"), sym("dlen"), sym("doff")]],
                [
                  sym("u>"),
                  [sym("-"), sym("dst_h"), 1n],
                  [sym("udiv"), [sym("-"), [sym("-"), sym("dlen"), sym("doff")], sym("re")], sym("dstr")]
                ]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ]
          ],
          [
            sym("let*"),
            [
              [
                sym("h_rows"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("dst_w"), 0n], [sym("u<"), sym("hlen"), sym("re")]],
                  0n,
                  [
                    sym("+"),
                    1n,
                    [
                      sym("if"),
                      [sym("=="), sym("hstr"), 0n],
                      0n,
                      [sym("udiv"), [sym("-"), sym("hlen"), sym("re")], sym("hstr")]
                    ]
                  ]
                ]
              ],
              [sym("il"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("iw")], 3n]],
              [sym("wl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], 3n]],
              [sym("min_t"), sym("i64"), [sym("if"), [sym("<"), sym("il"), sym("wl")], sym("il"), sym("wl")]],
              [
                sym("tot"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1f_resample_v16_chk",
                  sym("dst_h"),
                  [sym("if"), [sym(">"), sym("dst_w"), 0n], 1n, 0n],
                  sym("sy0"),
                  sym("y0"),
                  sym("h_rows"),
                  [sym("+"), sym("iw"), 11n],
                  [sym("+"), sym("ww"), 11n],
                  [sym("+"), sym("ow"), 11n],
                  sym("min_t"),
                  sym("sb")
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("tot"), 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("dst_h"), 0n], [sym("=="), sym("dst_w"), 0n]],
              [sym("ret"), sym("dst")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sb"), 2n],
              [
                sym("let"),
                [[sym("m"), sym("i64"), [sym("if"), [sym("u>"), sym("tot"), sym("dst_h")], sym("tot"), sym("dst_h")]]],
                [
                  sym("if"),
                  [sym("u>"), sym("m"), [sym("udiv"), 72057594037927935n, sym("re")]],
                  [sym("call-void"), "rt_w1d_sb_charge", 72057594037927935n],
                  [
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    [sym("+"), 1n, [sym("shr"), [sym("*"), sym("re"), sym("m")], 6n]]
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
                      [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst")], 5n]], 1n]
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
                [sym("hp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("hbuf")], 11n]],
                [sym("ip2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("tidx")], 11n]],
                [sym("wp2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("tw")], 11n]],
                [sym("op2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("toff")], 11n]],
                [sym("desc"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
                [sym("use_hw"), sym("i64"), 0n],
                [sym("r"), sym("i64"), 0n]
              ],
              [
                sym("impl"),
                [
                  sym("wasm32"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">="), sym("re"), 4n],
                      [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n]
                    ],
                    [sym("set!"), sym("use_hw"), 1n]
                  ]
                ],
                [sym("windows"), [sym("progn")]],
                [
                  sym("portable"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">="), sym("re"), 4n],
                      [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n]
                    ],
                    [sym("set!"), sym("use_hw"), 1n]
                  ]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 32n, sym("sy0")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 40n, sym("mode")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 48n, sym("rbias")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 56n, sym("sdiv")],
              [
                sym("while"),
                [sym("<"), sym("r"), sym("dst_h")],
                [
                  sym("let"),
                  [
                    [
                      sym("t0"),
                      sym("i64"),
                      [
                        sym("load"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("op2")],
                        [sym("shl"), [sym("+"), sym("y0"), sym("r")], 3n]
                      ]
                    ],
                    [
                      sym("t1"),
                      sym("i64"),
                      [
                        sym("load"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("op2")],
                        [sym("shl"), [sym("+"), [sym("+"), sym("y0"), sym("r")], 1n], 3n]
                      ]
                    ],
                    [sym("rdp"), sym("i64"), [sym("+"), sym("dp"), [sym("*"), sym("r"), sym("dstr")]]],
                    [sym("done"), sym("i64"), 0n]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 16n, sym("t0")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 24n, sym("t1")],
                  [
                    sym("if"),
                    [sym("!="), sym("use_hw"), 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("done"), [sym("and"), sym("re"), -4n]],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 0n, 0n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 8n, sym("done")],
                      [
                        sym("call"),
                        "rt_r4_resample_v16_hw",
                        sym("rdp"),
                        sym("hp"),
                        sym("hstr"),
                        sym("ip2"),
                        sym("wp2"),
                        sym("desc")
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("done"), sym("re")],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 0n, sym("done")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 8n, sym("re")],
                      [
                        sym("call-void"),
                        "rt_w1f_resample_v16_sw",
                        sym("rdp"),
                        sym("hp"),
                        sym("hstr"),
                        sym("ip2"),
                        sym("wp2"),
                        sym("desc")
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Shared and affine FBIP entrypoints for all 8 R4 byte-lane builtins. */
// local
function xaAirRtW1fR4Entries(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_u8_vec_byte_op",
      [
        [sym("op"), sym("val")],
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("a"), sym("val")],
        [sym("aoff"), sym("val")],
        [sym("b"), sym("val")],
        [sym("boff"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_byte_op",
        sym("op"),
        sym("dst"),
        sym("doff"),
        sym("a"),
        sym("aoff"),
        sym("b"),
        sym("boff"),
        sym("cnt"),
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_byte_op",
      [
        [sym("op"), sym("val")],
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("a"), sym("val")],
        [sym("aoff"), sym("val")],
        [sym("b"), sym("val")],
        [sym("boff"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_byte_op",
        sym("op"),
        sym("dst"),
        sym("doff"),
        sym("a"),
        sym("aoff"),
        sym("b"),
        sym("boff"),
        sym("cnt"),
        1n
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_lut256",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("lut"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_lut256",
        sym("dst"),
        sym("doff"),
        sym("src"),
        sym("soff"),
        sym("lut"),
        sym("cnt"),
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_lut256",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("lut"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_lut256",
        sym("dst"),
        sym("doff"),
        sym("src"),
        sym("soff"),
        sym("lut"),
        sym("cnt"),
        1n
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_swizzle4",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("perm"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_swizzle4",
        sym("dst"),
        sym("doff"),
        sym("src"),
        sym("soff"),
        sym("perm"),
        sym("cnt"),
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_swizzle4",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("perm"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_swizzle4",
        sym("dst"),
        sym("doff"),
        sym("src"),
        sym("soff"),
        sym("perm"),
        sym("cnt"),
        1n
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_deinterleave",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("dstr"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("ch"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_deinterleave",
        sym("dst"),
        sym("doff"),
        sym("dstr"),
        sym("src"),
        sym("soff"),
        sym("ch"),
        sym("cnt"),
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_deinterleave",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("dstr"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("ch"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_deinterleave",
        sym("dst"),
        sym("doff"),
        sym("dstr"),
        sym("src"),
        sym("soff"),
        sym("ch"),
        sym("cnt"),
        1n
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_interleave",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("sstr"), sym("val")],
        [sym("ch"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_interleave",
        sym("dst"),
        sym("doff"),
        sym("src"),
        sym("soff"),
        sym("sstr"),
        sym("ch"),
        sym("cnt"),
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_interleave",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("sstr"), sym("val")],
        [sym("ch"), sym("val")],
        [sym("cnt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_interleave",
        sym("dst"),
        sym("doff"),
        sym("src"),
        sym("soff"),
        sym("sstr"),
        sym("ch"),
        sym("cnt"),
        1n
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_macc_u8",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("s0"), sym("val")],
        [sym("s1"), sym("val")],
        [sym("s2"), sym("val")],
        [sym("s3"), sym("val")],
        [sym("offs"), sym("val")],
        [sym("spec"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_macc",
        sym("dst"),
        sym("doff"),
        sym("s0"),
        sym("s1"),
        sym("s2"),
        sym("s3"),
        sym("offs"),
        sym("spec"),
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_macc_u8",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("s0"), sym("val")],
        [sym("s1"), sym("val")],
        [sym("s2"), sym("val")],
        [sym("s3"), sym("val")],
        [sym("offs"), sym("val")],
        [sym("spec"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_u8_macc",
        sym("dst"),
        sym("doff"),
        sym("s0"),
        sym("s1"),
        sym("s2"),
        sym("s3"),
        sym("offs"),
        sym("spec"),
        1n
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_resample_h",
      [
        [sym("dst16"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("tidx"), sym("val")],
        [sym("tw"), sym("val")],
        [sym("toff"), sym("val")],
        [sym("params"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_resample_h",
        sym("dst16"),
        sym("doff"),
        sym("src"),
        sym("soff"),
        sym("tidx"),
        sym("tw"),
        sym("toff"),
        sym("params"),
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_resample_h",
      [
        [sym("dst16"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("src"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("tidx"), sym("val")],
        [sym("tw"), sym("val")],
        [sym("toff"), sym("val")],
        [sym("params"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_resample_h",
        sym("dst16"),
        sym("doff"),
        sym("src"),
        sym("soff"),
        sym("tidx"),
        sym("tw"),
        sym("toff"),
        sym("params"),
        1n
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_resample_v16",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("hbuf"), sym("val")],
        [sym("hstr"), sym("val")],
        [sym("tidx"), sym("val")],
        [sym("tw"), sym("val")],
        [sym("toff"), sym("val")],
        [sym("params"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_resample_v16",
        sym("dst"),
        sym("doff"),
        sym("hbuf"),
        sym("hstr"),
        sym("tidx"),
        sym("tw"),
        sym("toff"),
        sym("params"),
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_resample_v16",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("hbuf"), sym("val")],
        [sym("hstr"), sym("val")],
        [sym("tidx"), sym("val")],
        [sym("tw"), sym("val")],
        [sym("toff"), sym("val")],
        [sym("params"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1f_resample_v16",
        sym("dst"),
        sym("doff"),
        sym("hbuf"),
        sym("hstr"),
        sym("tidx"),
        sym("tw"),
        sym("toff"),
        sym("params"),
        1n
      ]
    ]
  ];
}

/**
 * Zero-copy SIMD pixel/codec output directly into borrowed `mut-bytes` (caller-owned C output slice).
 * Reuses the exact R4/R5 AVX2/SSSE3/NEON/SIMD128 + SW engines on raw `(dp, rp, pp)` with wrap-free bounds & overlap checks.
 */
// local
function xaAirRtW1fMbSwizzle4Routine(): unknown {
  return [
    sym("routine"),
    "rt_mut_bytes_swizzle4",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("src"), sym("val")],
      [sym("soff_v"), sym("val")],
      [sym("perm_v"), sym("val")],
      [sym("cnt_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("perm_v")], 7n], 0n],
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
            [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
          ],
          7n
        ],
        0n
      ],
      [sym("tailcall"), "rt_prim_oob_val"]
    ],
    [
      sym("let-mv"),
      [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
      [sym("call"), "rt_mut_bytes_resolve", sym("dst")],
      [
        sym("let-mv"),
        [[sym("sbase"), sym("i64")], [sym("slen"), sym("i64")]],
        [sym("call"), "rt_mut_bytes_src_resolve", sym("src")],
        [
          sym("let*"),
          [
            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
            [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
            [sym("perm"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("perm_v")], 3n]],
            [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
            [sym("nb"), sym("i64"), [sym("shl"), sym("cnt"), 2n]],
            [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
            [sym("sp"), sym("i64"), [sym("+"), sym("sbase"), sym("soff")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("shr"), sym("perm"), 12n], 0n],
              [sym("u>"), [sym("and"), sym("perm"), 7n], 5n],
              [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 3n], 7n], 5n],
              [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 6n], 7n], 5n],
              [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 9n], 7n], 5n],
              [sym("u>"), sym("doff"), sym("dlen")],
              [sym("u>"), sym("soff"), sym("slen")],
              [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("dlen"), sym("doff")], 2n]],
              [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("slen"), sym("soff")], 2n]],
              [
                sym("and"),
                [sym("!="), sym("dp"), sym("sp")],
                [
                  sym("if"),
                  [sym("u<"), sym("dp"), sym("sp")],
                  [sym("u<"), [sym("-"), sym("sp"), sym("dp")], sym("nb")],
                  [sym("u<"), [sym("-"), sym("dp"), sym("sp")], sym("nb")]
                ]
              ]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), sym("dst")]],
          [
            sym("let"),
            [[sym("done"), sym("i64"), 0n]],
            [
              sym("impl"),
              [
                sym("wasm32"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">="), sym("cnt"), 4n],
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4n]],
                    [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1n]
                  ]
                ]
              ],
              [sym("windows"), [sym("progn")]],
              [
                sym("aarch64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">="), sym("cnt"), 4n],
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4n]],
                    [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1n]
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
                    [sym("and"), [sym(">="), sym("cnt"), 8n], [sym("!="), [sym("and"), sym("fl"), 4n], 0n]],
                    [
                      sym("progn"),
                      [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -8n]],
                      [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 2n]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym(">="), sym("cnt"), 4n], [sym("!="), [sym("and"), sym("fl"), 8n], 0n]],
                      [
                        sym("progn"),
                        [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4n]],
                        [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1n]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("done"), sym("cnt")],
              [
                sym("call-void"),
                "rt_w1f_u8_swizzle4_sw",
                [sym("+"), sym("dp"), [sym("shl"), sym("done"), 2n]],
                [sym("+"), sym("sp"), [sym("shl"), sym("done"), 2n]],
                sym("perm"),
                [sym("-"), sym("cnt"), sym("done")]
              ]
            ],
            [sym("ret"), sym("dst")]
          ]
        ]
      ]
    ]
  ];
}

/** Zero-copy 16-row VP8 fancy/nearest YUV420->RGBA8 strip into `mut-bytes` (`flt=10, bpp=15`, bit 18 = no_fancy). */
// local
function xaAirRtW1fMbVp8FancyRoutine(): unknown {
  return [
    sym("routine"),
    "rt_mut_bytes_vp8_fancy_strip",
    [
      [sym("dst"), sym("val")],
      [sym("dbase"), sym("i64")],
      [sym("dlen"), sym("i64")],
      [sym("doff"), sym("i64")],
      [sym("rbase"), sym("i64")],
      [sym("rlen"), sym("i64")],
      [sym("roff"), sym("i64")],
      [sym("pbase"), sym("i64")],
      [sym("plen"), sym("i64")],
      [sym("poff"), sym("i64")],
      [sym("rb"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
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
          [sym("<"), sym("roff"), 0n],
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
          [sym("u>"), sym("doff"), sym("dlen")]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("dreq"), sym("i64"), [sym("*"), sym("rend"), [sym("shl"), sym("rb"), 2n]]],
          [
            sym("rreq"),
            sym("i64"),
            [sym("*"), [sym("+"), [sym("shl"), sym("slot"), 4n], sym("rend")], sym("yst")]
          ],
          [sym("preq"), sym("i64"), [sym("*"), 20n, sym("uvst")]],
          [sym("dp_b"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
          [
            sym("yp_b"),
            sym("i64"),
            [sym("+"), sym("rbase"), [sym("*"), [sym("shl"), sym("slot"), 4n], sym("yst")]]
          ],
          [sym("uv_b"), sym("i64"), sym("pbase")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u>"), sym("dreq"), [sym("-"), sym("dlen"), sym("doff")]],
            [sym("u>"), sym("rreq"), sym("rlen")],
            [sym("u>"), sym("preq"), sym("plen")],
            [
              sym("if"),
              [sym("u<"), sym("dp_b"), sym("rbase")],
              [sym("u<"), [sym("-"), sym("rbase"), sym("dp_b")], sym("dreq")],
              [sym("u<"), [sym("-"), sym("dp_b"), sym("rbase")], sym("rreq")]
            ],
            [
              sym("if"),
              [sym("u<"), sym("dp_b"), sym("uv_b")],
              [sym("u<"), [sym("-"), sym("uv_b"), sym("dp_b")], sym("dreq")],
              [sym("u<"), [sym("-"), sym("dp_b"), sym("uv_b")], sym("preq")]
            ]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let"),
          [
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
                [
                  sym("u0p"),
                  sym("i64"),
                  [sym("+"), sym("uv_b"), [sym("*"), [sym("+"), 1n, [sym("shr"), sym("r"), 1n]], sym("uvst")]]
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
          [sym("ret"), sym("dst")]
        ]
      ]
    ]
  ];
}

/** Zero-copy 16-row JPEG 4:2:0 YCbCr->RGB24 strip into `mut-bytes` (`flt=10, bpp=11`). */
// local
function xaAirRtW1fMbStrip420Routine(): unknown {
  return [
    sym("routine"),
    "rt_mut_bytes_color_strip420",
    [
      [sym("dst"), sym("val")],
      [sym("dbase"), sym("i64")],
      [sym("dlen"), sym("i64")],
      [sym("doff"), sym("i64")],
      [sym("rbase"), sym("i64")],
      [sym("rlen"), sym("i64")],
      [sym("roff"), sym("i64")],
      [sym("pbase"), sym("i64")],
      [sym("plen"), sym("i64")],
      [sym("poff"), sym("i64")],
      [sym("rb"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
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
          [sym("<"), sym("roff"), 0n],
          [sym("<"), sym("rb"), 1n],
          [sym(">"), sym("rb"), 65536n],
          [sym("<"), sym("pw_s"), sym("rb")],
          [sym(">"), sym("pw_s"), 65536n],
          [sym("<"), sym("cw_s"), [sym("shr"), [sym("+"), sym("rb"), 1n], 1n]],
          [sym(">"), sym("cw_s"), 32768n],
          [sym("<"), sym("r0"), 0n],
          [sym(">"), sym("r1"), 16n],
          [sym("<"), sym("nr"), 0n],
          [sym("u>"), sym("doff"), sym("dlen")]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("dreq"), sym("i64"), [sym("*"), sym("nr"), [sym("*"), sym("rb"), 3n]]],
          [sym("rreq"), sym("i64"), [sym("+"), [sym("shl"), sym("pw_s"), 4n], [sym("shl"), sym("cw_s"), 4n]]],
          [sym("preq"), sym("i64"), [sym("+"), sym("pw_s"), [sym("shl"), sym("cw_s"), 1n]]],
          [sym("dp_b"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u>"), sym("dreq"), [sym("-"), sym("dlen"), sym("doff")]],
            [sym("u>"), sym("rreq"), sym("rlen")],
            [sym("and"), [sym("!="), sym("hprev"), 0n], [sym("u>"), sym("preq"), sym("plen")]],
            [
              sym("and"),
              [sym(">"), sym("nr"), 0n],
              [
                sym("if"),
                [sym("u<"), sym("dp_b"), sym("rbase")],
                [sym("u<"), [sym("-"), sym("rbase"), sym("dp_b")], sym("dreq")],
                [sym("u<"), [sym("-"), sym("dp_b"), sym("rbase")], sym("rreq")]
              ]
            ],
            [
              sym("and"),
              [sym(">"), sym("nr"), 0n],
              [sym("!="), sym("hprev"), 0n],
              [
                sym("if"),
                [sym("u<"), sym("dp_b"), sym("pbase")],
                [sym("u<"), [sym("-"), sym("pbase"), sym("dp_b")], sym("dreq")],
                [sym("u<"), [sym("-"), sym("dp_b"), sym("pbase")], sym("preq")]
              ]
            ]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [sym("if"), [sym("=="), sym("nr"), 0n], [sym("ret"), sym("dst")]],
        [
          sym("let"),
          [
            [sym("cb_b"), sym("i64"), [sym("+"), sym("rbase"), [sym("shl"), sym("pw_s"), 4n]]],
            [
              sym("cr_b"),
              sym("i64"),
              [sym("+"), [sym("+"), sym("rbase"), [sym("shl"), sym("pw_s"), 4n]], [sym("shl"), sym("cw_s"), 3n]]
            ],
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
                [sym("yp_r"), sym("i64"), [sym("+"), sym("rbase"), [sym("*"), sym("r"), sym("pw_s")]]],
                [
                  sym("cb0p"),
                  sym("i64"),
                  [sym("+"), sym("cb_b"), [sym("*"), [sym("shr"), sym("r"), 1n], sym("cw_s")]]
                ],
                [
                  sym("cr0p"),
                  sym("i64"),
                  [sym("+"), sym("cr_b"), [sym("*"), [sym("shr"), sym("r"), 1n], sym("cw_s")]]
                ],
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
                    [sym("+"), sym("pbase"), sym("pw_s")],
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
                    [sym("+"), [sym("+"), sym("pbase"), sym("pw_s")], sym("cw_s")],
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
          [sym("ret"), sym("dst")]
        ]
      ]
    ]
  ];
}

/** Zero-copy color conversion directly into `mut-bytes` (`flt` 9/10/11 row modes + strip420 + vp8_fancy_strip). */
// local
function xaAirRtW1fMbColorConvRoutine(): unknown {
  return [
    sym("routine"),
    "rt_mut_bytes_color_conv",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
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
      sym("let-mv"),
      [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
      [sym("call"), "rt_mut_bytes_resolve", sym("dst")],
      [
        sym("let-mv"),
        [[sym("rbase"), sym("i64")], [sym("rlen"), sym("i64")]],
        [sym("call"), "rt_mut_bytes_src_resolve", sym("raw")],
        [
          sym("let-mv"),
          [[sym("pbase"), sym("i64")], [sym("plen"), sym("i64")]],
          [sym("call"), "rt_mut_bytes_src_resolve", sym("prev")],
          [
            sym("let*"),
            [
              [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]],
              [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
              [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
              [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
              [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
              [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("flt"), 10n], [sym("=="), sym("bpp"), 11n]],
              [
                sym("tailcall"),
                "rt_mut_bytes_color_strip420",
                sym("dst"),
                sym("dbase"),
                sym("dlen"),
                sym("doff"),
                sym("rbase"),
                sym("rlen"),
                sym("roff"),
                sym("pbase"),
                sym("plen"),
                sym("poff"),
                sym("rb")
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("flt"), 10n], [sym("=="), sym("bpp"), 15n]],
              [
                sym("tailcall"),
                "rt_mut_bytes_vp8_fancy_strip",
                sym("dst"),
                sym("dbase"),
                sym("dlen"),
                sym("doff"),
                sym("rbase"),
                sym("rlen"),
                sym("roff"),
                sym("pbase"),
                sym("plen"),
                sym("poff"),
                sym("rb")
              ]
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
                sym("let"),
                [
                  [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                  [sym("rp"), sym("i64"), [sym("+"), sym("rbase"), sym("roff")]],
                  [sym("pp"), sym("i64"), [sym("+"), sym("pbase"), sym("poff")]],
                  [sym("done"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [
                      sym("if"),
                      [sym("u<"), sym("dp"), sym("rp")],
                      [sym("u<"), [sym("-"), sym("rp"), sym("dp")], sym("dreq")],
                      [sym("u<"), [sym("-"), sym("dp"), sym("rp")], sym("rreq")]
                    ],
                    [
                      sym("if"),
                      [sym("u<"), sym("dp"), sym("pp")],
                      [sym("u<"), [sym("-"), sym("pp"), sym("dp")], sym("dreq")],
                      [sym("u<"), [sym("-"), sym("dp"), sym("pp")], sym("preq")]
                    ]
                  ],
                  [sym("tailcall"), "rt_prim_oob_val"]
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
                [sym("ret"), sym("dst")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Zero-copy PNG row unfilter (`flt` 0..6) directly into `mut-bytes` (`prev` may alias non-overlapping row of `dst`). */
// local
function xaAirRtW1fMbPngUnfilterRoutine(): unknown {
  return [
    sym("routine"),
    "rt_mut_bytes_png_unfilter",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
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
      sym("let-mv"),
      [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
      [sym("call"), "rt_mut_bytes_resolve", sym("dst")],
      [
        sym("let-mv"),
        [[sym("rbase"), sym("i64")], [sym("rlen"), sym("i64")]],
        [sym("call"), "rt_mut_bytes_src_resolve", sym("raw")],
        [
          sym("let-mv"),
          [[sym("pbase"), sym("i64")], [sym("plen"), sym("i64")]],
          [sym("call"), "rt_mut_bytes_src_resolve", sym("prev")],
          [
            sym("let*"),
            [
              [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]],
              [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
              [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
              [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
              [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
              [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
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
              sym("let"),
              [
                [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                [sym("rp"), sym("i64"), [sym("+"), sym("rbase"), sym("roff")]],
                [sym("pp"), sym("i64"), [sym("+"), sym("pbase"), sym("poff")]],
                [sym("done"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [
                    sym("and"),
                    [sym("!="), sym("uprev"), 0n],
                    [
                      sym("if"),
                      [sym("u<"), sym("dp"), sym("pp")],
                      [sym("u<"), [sym("-"), sym("pp"), sym("dp")], sym("rb")],
                      [sym("u<"), [sym("-"), sym("dp"), sym("pp")], sym("rb")]
                    ]
                  ],
                  [
                    sym("and"),
                    [sym("!="), sym("dp"), sym("rp")],
                    [
                      sym("if"),
                      [sym("u<"), sym("dp"), sym("rp")],
                      [sym("u<"), [sym("-"), sym("rp"), sym("dp")], sym("rb")],
                      [sym("u<"), [sym("-"), sym("dp"), sym("rp")], sym("rb")]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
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
                      [sym("u<="), [sym("+"), sym("dp"), sym("rb")], sym("rp")],
                      [sym("u<="), [sym("+"), sym("rp"), sym("rb")], sym("dp")]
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
                          [sym("u<="), [sym("+"), sym("dp"), sym("rb")], sym("rp")],
                          [sym("u<="), [sym("+"), sym("rp"), sym("rb")], sym("dp")]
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
              [sym("ret"), sym("dst")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Whole-frame zero-copy strided planar I420 -> RGBA32 (mode 0, VP8 fancy) or RGB24 (mode 1, JPEG fancy) into `mut-bytes`.
 * yost = y_off | (y_stride << 30), uost = u_off | (uv_stride << 30), vods = v_off | (dst_stride << 30),
 * whm = w | (h << 16) | (mode << 32). Zero sub/pack copies, zero GC alloc, full NEON st4/st3 + AVX2 + SW parity!
 */
// local
function xaAirRtW1fMbYuv420Routine(): unknown {
  return [
    sym("routine"),
    "rt_mut_bytes_yuv420_to_rgba",
    [
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("y_v"), sym("val")],
      [sym("u_v"), sym("val")],
      [sym("v_v"), sym("val")],
      [sym("yost_v"), sym("val")],
      [sym("uost_v"), sym("val")],
      [sym("vods_v"), sym("val")],
      [sym("whm_v"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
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
              [sym("val->i64"), sym("yost_v")],
              [
                sym("or"),
                [sym("val->i64"), sym("uost_v")],
                [sym("or"), [sym("val->i64"), sym("vods_v")], [sym("val->i64"), sym("whm_v")]]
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
        [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
        [sym("yost"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("yost_v")], 3n]],
        [sym("uost"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("uost_v")], 3n]],
        [sym("vods"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("vods_v")], 3n]],
        [sym("whm"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("whm_v")], 3n]],
        [sym("w"), sym("i64"), [sym("and"), sym("whm"), 65535n]],
        [sym("h"), sym("i64"), [sym("and"), [sym("shr"), sym("whm"), 16n], 65535n]],
        [sym("mode"), sym("i64"), [sym("shr"), sym("whm"), 32n]],
        [sym("yoff"), sym("i64"), [sym("and"), sym("yost"), 1073741823n]],
        [sym("yst0"), sym("i64"), [sym("shr"), sym("yost"), 30n]],
        [sym("uoff"), sym("i64"), [sym("and"), sym("uost"), 1073741823n]],
        [sym("uvst0"), sym("i64"), [sym("shr"), sym("uost"), 30n]],
        [sym("voff"), sym("i64"), [sym("and"), sym("vods"), 1073741823n]],
        [sym("dst_st0"), sym("i64"), [sym("shr"), sym("vods"), 30n]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<"), sym("doff"), 0n],
          [sym("<"), sym("yost"), 0n],
          [sym("<"), sym("uost"), 0n],
          [sym("<"), sym("vods"), 0n],
          [sym("<"), sym("whm"), 0n],
          [sym("u>"), sym("mode"), 1n],
          [sym("<"), sym("w"), 1n],
          [sym(">"), sym("w"), 16384n],
          [sym("<"), sym("h"), 1n],
          [sym(">"), sym("h"), 16384n]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let*"),
        [
          [sym("dbpp"), sym("i64"), [sym("if"), [sym("=="), sym("mode"), 0n], 4n, 3n]],
          [sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("w"), 1n], 1n]],
          [sym("ch"), sym("i64"), [sym("shr"), [sym("+"), sym("h"), 1n], 1n]],
          [sym("yst"), sym("i64"), [sym("if"), [sym("=="), sym("yst0"), 0n], sym("w"), sym("yst0")]],
          [sym("uvst"), sym("i64"), [sym("if"), [sym("=="), sym("uvst0"), 0n], sym("cw"), sym("uvst0")]],
          [
            sym("dst_st"),
            sym("i64"),
            [sym("if"), [sym("=="), sym("dst_st0"), 0n], [sym("*"), sym("w"), sym("dbpp")], sym("dst_st0")]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("yst"), sym("w")],
            [sym(">"), sym("yst"), 65536n],
            [sym("<"), sym("uvst"), sym("cw")],
            [sym(">"), sym("uvst"), 32768n],
            [sym("<"), sym("dst_st"), [sym("*"), sym("w"), sym("dbpp")]],
            [sym(">"), sym("dst_st"), 262144n]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let-mv"),
          [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
          [sym("call"), "rt_mut_bytes_resolve", sym("dst")],
          [
            sym("let-mv"),
            [[sym("ybase"), sym("i64")], [sym("ylen"), sym("i64")]],
            [sym("call"), "rt_mut_bytes_src_resolve", sym("y_v")],
            [
              sym("let-mv"),
              [[sym("ubase"), sym("i64")], [sym("ulen"), sym("i64")]],
              [sym("call"), "rt_mut_bytes_src_resolve", sym("u_v")],
              [
                sym("let-mv"),
                [[sym("vbase"), sym("i64")], [sym("vlen"), sym("i64")]],
                [sym("call"), "rt_mut_bytes_src_resolve", sym("v_v")],
                [
                  sym("let*"),
                  [
                    [
                      sym("dreq"),
                      sym("i64"),
                      [sym("+"), [sym("*"), [sym("-"), sym("h"), 1n], sym("dst_st")], [sym("*"), sym("w"), sym("dbpp")]]
                    ],
                    [sym("yreq"), sym("i64"), [sym("+"), [sym("*"), [sym("-"), sym("h"), 1n], sym("yst")], sym("w")]],
                    [
                      sym("uvreq"),
                      sym("i64"),
                      [sym("+"), [sym("*"), [sym("-"), sym("ch"), 1n], sym("uvst")], sym("cw")]
                    ],
                    [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                    [sym("yp"), sym("i64"), [sym("+"), sym("ybase"), sym("yoff")]],
                    [sym("up"), sym("i64"), [sym("+"), sym("ubase"), sym("uoff")]],
                    [sym("vp"), sym("i64"), [sym("+"), sym("vbase"), sym("voff")]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("u>"), sym("doff"), sym("dlen")],
                      [sym("u>"), sym("dreq"), [sym("-"), sym("dlen"), sym("doff")]],
                      [sym("u>"), sym("yoff"), sym("ylen")],
                      [sym("u>"), sym("yreq"), [sym("-"), sym("ylen"), sym("yoff")]],
                      [sym("u>"), sym("uoff"), sym("ulen")],
                      [sym("u>"), sym("uvreq"), [sym("-"), sym("ulen"), sym("uoff")]],
                      [sym("u>"), sym("voff"), sym("vlen")],
                      [sym("u>"), sym("uvreq"), [sym("-"), sym("vlen"), sym("voff")]],
                      [
                        sym("if"),
                        [sym("u<"), sym("dp"), sym("yp")],
                        [sym("u<"), [sym("-"), sym("yp"), sym("dp")], sym("dreq")],
                        [sym("u<"), [sym("-"), sym("dp"), sym("yp")], sym("yreq")]
                      ],
                      [
                        sym("if"),
                        [sym("u<"), sym("dp"), sym("up")],
                        [sym("u<"), [sym("-"), sym("up"), sym("dp")], sym("dreq")],
                        [sym("u<"), [sym("-"), sym("dp"), sym("up")], sym("uvreq")]
                      ],
                      [
                        sym("if"),
                        [sym("u<"), sym("dp"), sym("vp")],
                        [sym("u<"), [sym("-"), sym("vp"), sym("dp")], sym("dreq")],
                        [sym("u<"), [sym("-"), sym("dp"), sym("vp")], sym("uvreq")]
                      ]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("ptrs"), sym("ptr"), [sym("alloca"), 32n]],
                      [sym("use_hw"), sym("i64"), 0n],
                      [
                        sym("fbm"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("=="), sym("mode"), 0n],
                          [sym("or"), 10n, [sym("or"), [sym("shl"), 14n, 4n], 512n]],
                          [sym("or"), 10n, [sym("or"), [sym("shl"), 12n, 4n], 512n]]
                        ]
                      ],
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
                          [sym("set!"), sym("use_hw"), 1n]
                        ]
                      ],
                      [
                        sym("portable"),
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4n], 0n],
                          [sym("set!"), sym("use_hw"), 1n]
                        ]
                      ]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("r"), sym("h")],
                      [
                        sym("let*"),
                        [
                          [sym("cy"), sym("i64"), [sym("shr"), sym("r"), 1n]],
                          [
                            sym("cy1"),
                            sym("i64"),
                            [
                              sym("if"),
                              [sym("=="), [sym("and"), sym("r"), 1n], 0n],
                              [sym("if"), [sym(">"), sym("cy"), 0n], [sym("-"), sym("cy"), 1n], 0n],
                              [sym("if"), [sym("<"), [sym("+"), sym("cy"), 1n], sym("ch")], [sym("+"), sym("cy"), 1n], sym("cy")]
                            ]
                          ],
                          [sym("dp_r"), sym("i64"), [sym("+"), sym("dp"), [sym("*"), sym("r"), sym("dst_st")]]],
                          [sym("yp_r"), sym("i64"), [sym("+"), sym("yp"), [sym("*"), sym("r"), sym("yst")]]],
                          [sym("u0p"), sym("i64"), [sym("+"), sym("up"), [sym("*"), sym("cy"), sym("uvst")]]],
                          [sym("u1p"), sym("i64"), [sym("+"), sym("up"), [sym("*"), sym("cy1"), sym("uvst")]]],
                          [sym("v0p"), sym("i64"), [sym("+"), sym("vp"), [sym("*"), sym("cy"), sym("uvst")]]],
                          [sym("v1p"), sym("i64"), [sym("+"), sym("vp"), [sym("*"), sym("cy1"), sym("uvst")]]],
                          [sym("done"), sym("i64"), 0n]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("use_hw"), 1n],
                          [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("ptrs"), 0n, sym("u0p")],
                            [sym("store"), sym("i64"), sym("ptrs"), 8n, sym("u1p")],
                            [sym("store"), sym("i64"), sym("ptrs"), 16n, sym("v0p")],
                            [sym("store"), sym("i64"), sym("ptrs"), 24n, sym("v1p")],
                            [
                              sym("impl"),
                              [sym("wasm32"), [sym("progn")]],
                              [sym("windows"), [sym("progn")]],
                              [
                                sym("aarch64"),
                                [
                                  sym("let"),
                                  [
                                    [
                                      sym("hd"),
                                      sym("i64"),
                                      [
                                        sym("call"),
                                        "rt_r5_color_hw",
                                        sym("fbm"),
                                        sym("dp_r"),
                                        sym("yp_r"),
                                        [sym("ptr->i64"), sym("ptrs")],
                                        sym("w")
                                      ]
                                    ]
                                  ],
                                  [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                                ]
                              ],
                              [
                                sym("portable"),
                                [
                                  sym("let"),
                                  [
                                    [
                                      sym("hd"),
                                      sym("i64"),
                                      [
                                        sym("call"),
                                        "rt_r5_png_unfilter_hw",
                                        sym("fbm"),
                                        sym("dp_r"),
                                        sym("yp_r"),
                                        [sym("ptr->i64"), sym("ptrs")],
                                        sym("w")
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
                          [sym(">"), sym("done"), 0n],
                          [
                            sym("let"),
                            [
                              [
                                sym("d2"),
                                sym("i64"),
                                [
                                  sym("if"),
                                  [sym(">"), [sym("+"), sym("done"), 2n], sym("w")],
                                  [sym("-"), sym("w"), 2n],
                                  sym("done")
                                ]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("=="), sym("mode"), 0n],
                              [
                                sym("progn"),
                                [
                                  sym("call-void"),
                                  "rt_w1r5_vp8_fancy_dir_sw",
                                  sym("dp_r"),
                                  sym("yp_r"),
                                  sym("u0p"),
                                  sym("u1p"),
                                  sym("v0p"),
                                  sym("v1p"),
                                  sym("w"),
                                  0n,
                                  2n,
                                  0n
                                ],
                                [
                                  sym("if"),
                                  [sym("<"), [sym("+"), sym("d2"), 2n], sym("w")],
                                  [
                                    sym("call-void"),
                                    "rt_w1r5_vp8_fancy_dir_sw",
                                    sym("dp_r"),
                                    sym("yp_r"),
                                    sym("u0p"),
                                    sym("u1p"),
                                    sym("v0p"),
                                    sym("v1p"),
                                    sym("w"),
                                    [sym("+"), sym("d2"), 2n],
                                    sym("w"),
                                    0n
                                  ]
                                ]
                              ],
                              [
                                sym("progn"),
                                [
                                  sym("call-void"),
                                  "rt_w1r5_color420_dir_sw",
                                  sym("dp_r"),
                                  sym("yp_r"),
                                  sym("u0p"),
                                  sym("u1p"),
                                  sym("v0p"),
                                  sym("v1p"),
                                  sym("w"),
                                  0n,
                                  2n
                                ],
                                [
                                  sym("if"),
                                  [sym("<"), [sym("+"), sym("d2"), 2n], sym("w")],
                                  [
                                    sym("call-void"),
                                    "rt_w1r5_color420_dir_sw",
                                    sym("dp_r"),
                                    sym("yp_r"),
                                    sym("u0p"),
                                    sym("u1p"),
                                    sym("v0p"),
                                    sym("v1p"),
                                    sym("w"),
                                    [sym("+"), sym("d2"), 2n],
                                    sym("w")
                                  ]
                                ]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("mode"), 0n],
                            [
                              sym("call-void"),
                              "rt_w1r5_vp8_fancy_dir_sw",
                              sym("dp_r"),
                              sym("yp_r"),
                              sym("u0p"),
                              sym("u1p"),
                              sym("v0p"),
                              sym("v1p"),
                              sym("w"),
                              0n,
                              sym("w"),
                              0n
                            ],
                            [
                              sym("call-void"),
                              "rt_w1r5_color420_dir_sw",
                              sym("dp_r"),
                              sym("yp_r"),
                              sym("u0p"),
                              sym("u1p"),
                              sym("v0p"),
                              sym("v1p"),
                              sym("w"),
                              0n,
                              sym("w")
                            ]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
                    ],
                    [sym("ret"), sym("dst")]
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

/** Assembles all fd I/O, CRC32C, IEEE CRC-32, Adler-32, u8-vec word/copy/fill, and R4 byte-lane routines into one flat list. */
export function xaAirRtW1fRoutines(): unknown {
  return append(
    [
      xaAirRtW1fOpenFlagsRoutine(),
      xaAirRtW1fFdOpenRoutine(),
      xaAirRtW1fFdCloseRoutine(),
      xaAirRtW1fFdSizeRoutine(),
      xaAirRtW1fFdPreadRoutine(),
      xaAirRtW1fFdPwriteRoutine(),
      xaAirRtW1fFdWriteAppendRoutine(),
      xaAirRtW1fFdPreadU8Routine(),
      xaAirRtW1fFdPwriteU8Routine(),
      xaAirRtW1fFdFdatasyncRoutine(),
      xaAirRtW1fFdFtruncateRoutine(),
      xaAirRtW1fFdFsyncDirRoutine(),
      xaAirRtW1fFdFlockRoutine(),
      xaAirRtW1fFallocateRoutine(),
      xaAirRtW1fFdFallocateRoutine(),
      xaAirRtW1fFdFallocateKeepRoutine(),
      xaAirRtW1fCrc32cSwRoutine(),
      xaAirRtW1fCrc32cRawRoutine(),
      xaAirRtW1fCrc32cU8VecRoutine(),
      xaAirRtW1fCrc32cStrRoutine(),
      xaAirRtW1fMediaHwProbeRoutine(),
      xaAirRtW1fCrc32IeeeHwRoutine(),
      xaAirRtW1fAdler32HwRoutine(),
      xaAirRtW1fMediaHwFlagsRoutine(),
      xaAirRtW1fCrc32IeeeSwRoutine(),
      xaAirRtW1fCrc32IeeeRawSlowRoutine(),
      xaAirRtW1fCrc32IeeeRawRoutine(),
      xaAirRtW1fCrc32IeeeSbRoutine(),
      xaAirRtW1fCrc32IeeeU8VecRoutine(),
      xaAirRtW1fCrc32IeeeStrRoutine(),
      xaAirRtW1fAdler32SwRoutine(),
      xaAirRtW1fAdler32RawRoutine(),
      xaAirRtW1fAdler32UpdateRoutine(),
      xaAirRtW1fAdler32CombineRoutine(),
      xaAirRtW1fU8VecU16AtRoutine(),
      xaAirRtW1fU8VecU32AtRoutine(),
      xaAirRtW1fU8VecU56AtRoutine(),
      xaAirRtW1fU8SetWordRoutine(),
      xaAirRtW1fU8VecSetU16Routine(),
      xaAirRtW1fFbipU8VecSetU16Routine(),
      xaAirRtW1fU8VecSetU32Routine(),
      xaAirRtW1fFbipU8VecSetU32Routine(),
      xaAirRtW1fU8VecSetU56Routine(),
      xaAirRtW1fFbipU8VecSetU56Routine(),
      xaAirRtW1fU8CopyAvxRoutine(),
      xaAirRtW1fU8CopyAvxRetRoutine(),
      xaAirRtW1fU8CopyShortRoutine(),
      xaAirRtW1fBlit2dRowsAvxRoutine(),
      xaAirRtW1fU8FillAvxRoutine(),
      xaAirRtW1fU8CopyOverlapRoutine(),
      xaAirRtW1fU8CopySlowRoutine(),
      xaAirRtW1fU8VecCopyRoutine(),
      xaAirRtW1fFbipU8VecCopyRoutine(),
      xaAirRtW1fU8FillRoutine(),
      xaAirRtW1fU8VecFillRoutine(),
      xaAirRtW1fFbipU8VecFillRoutine(),
      xaAirRtW1fU8EqRangeSbRoutine(),
      xaAirRtW1fU8VecEqRangeRoutine(),
      xaAirRtW1fCloneU8vRoutine(),
      xaAirRtW1fCloneI32vRoutine(),
      xaAirRtW1fU8ByteOpSwRoutine(),
      xaAirRtW1fU8ByteOpRoutine(),
      xaAirRtW1fU8Lut256Routine(),
      xaAirRtW1fU8Swizzle4SwRoutine(),
      xaAirRtW1fU8Swizzle4Routine(),
      xaAirRtW1fMbSwizzle4Routine(),
      xaAirRtW1fMbVp8FancyRoutine(),
      xaAirRtW1fMbStrip420Routine(),
      xaAirRtW1fMbColorConvRoutine(),
      xaAirRtW1fMbPngUnfilterRoutine(),
      xaAirRtW1fMbYuv420Routine(),
      xaAirRtW1fU8DeinterleaveRoutine(),
      xaAirRtW1fU8InterleaveRoutine(),
      xaAirRtW1fU8MaccSwRoutine(),
      xaAirRtW1fU8MaccLaneChkRoutine(),
      xaAirRtW1fU8MaccRoutine(),
      xaAirRtW1fResampleHSwRoutine(),
      xaAirRtW1fResampleHChkRoutine(),
      xaAirRtW1fResampleHRoutine(),
      xaAirRtW1fResampleV16SwRoutine(),
      xaAirRtW1fResampleV16ChkRoutine(),
      xaAirRtW1fResampleV16Routine()
    ],
    append(
      xaAirRtW1fR4HwStubs(),
      append(xaAirRtW1fU8InterleaveSwRoutines(), append(xaAirRtW1fR4Entries(), xaAirRtW1r5Routines()))
    )
  );
}

