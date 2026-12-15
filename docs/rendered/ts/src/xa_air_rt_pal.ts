// [Alien pure view (ts) | 41 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}

/** Return the canonical PAL open-flag bit for the named flag (for cross-target translation). */
export function xaPalOpenFlagBit(name: unknown): unknown {
  if (al_equal(name, "rdonly")) {
    return 0n;
  } else if (al_equal(name, "wronly")) {
    return 1n;
  } else if (al_equal(name, "rdwr")) {
    return 2n;
  } else if (al_equal(name, "creat")) {
    return 4n;
  } else if (al_equal(name, "trunc")) {
    return 8n;
  } else if (al_equal(name, "append")) {
    return 16n;
  } else if (al_equal(name, "nonblock")) {
    return 32n;
  } else if (al_equal(name, "cloexec")) {
    return 64n;
  } else if (al_equal(name, "nofollow")) {
    return 128n;
  } else if (al_equal(name, "directory")) {
    return 256n;
  } else if (al_equal(name, "excl")) {
    return 512n;
  } else {
    return -1n;
  }
}

/** Build a list of n zero bytes tail-recursively for static zero-initialized AIR data buffers. */
export function xaAirRtPalZeros(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaAirRtPalZeros((n - 1n), cons(0n, acc));
  }
}

/** Tail-recursively flatten a list of routine lists into one list in declaration order. */
export function xaAirRtPalConcatRev(groups: unknown, acc: unknown): unknown {
  if ((groups === null)) {
    return acc;
  } else {
    return xaAirRtPalConcatRev(tail(groups), xaRevPrepend(head(groups), acc));
  }
}

/** Flatten PAL routine groups preserving declaration order. */
export function xaAirRtPalConcat(groups: unknown): unknown {
  return reverse(xaAirRtPalConcatRev(groups, null));
}

/** Extract k little-endian bytes from an unsigned 64-bit integer for static table emission. */
export function xaAirRtPalU64Bytes(v: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return reverse(acc);
  } else {
    const q = al_div(v, 256n);
    return xaAirRtPalU64Bytes(q, (k - 1n), cons((v - (q * 256n)), acc));
  }
}

/** Flatten a list of 64-bit unsigned words into contiguous little-endian raw bytes. */
export function xaAirRtPalU64sBytes(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const bs = xaAirRtPalU64Bytes(head(xs), 8n, null);
    return xaAirRtPalU64sBytes(tail(xs), xaRevPrepend(bs, acc));
  }
}

/**
 * Return static AIR data declarations for tracked perm slabs, --lib lifecycle and library-thread state, the Darwin
 * futex table, and FFI errors. Static zero-libc ELF builds never reference (or emit) the non-string PAL globals.
 */
export function xaAirRtPalData(): unknown {
  return [
    [sym("data"), "rt_perm_chunk_head", "raw", 0n],
    [sym("data"), "rt_lib_lifecycle_lock", "raw", 0n],
    [sym("data"), "rt_lib_init_state", "raw", 0n],
    [sym("data"), "rt_lib_err_active", "raw", 0n],
    [sym("data"), "rt_lib_init_owner", "raw", 0n],
    [sym("data"), "rt_lib_tc_count", "raw", 0n],
    [sym("data"), "rt_mut_bytes_gen", "raw", 0n],
    [sym("data"), "rt_lib_tc_key", "raw", 0n],
    [sym("data"), "rt_lib_thr_live", "raw", 0n],
    [sym("data"), "rt_lib_stopping", "raw", 0n],
    [sym("data"), "rt_pool_stop", "raw", 0n],
    [sym("data"), "rt_lib_orphan_msgs", "raw", 0n],
    [sym("data"), "rt_has_fsgsbase", "raw", 0n],
    [sym("data"), "rt_lib_pool_thr", "bytes", xaAirRtPalZeros(128n, null)],
    [sym("data"), "rt_lib_init_errbuf", "bytes", xaAirRtPalZeros(256n, null)],
    [sym("data"), "rt_pal_futex_table", "bytes", xaAirRtPalZeros(8192n, null)],
    [sym("data"), "rt_d_sym_t", "string", "t"],
    [sym("data"), "rt_d_pal_no_avx2", "string", "ALIEN_NO_AVX2"],
    [sym("data"), "rt_d_pal_no_fma3", "string", "ALIEN_FORCE_NO_FMA3"],
    [sym("data"), "rt_d_pal_no_sse42", "string", "ALIEN_NO_SSE42"],
    [sym("data"), "rt_d_pal_no_sse41", "string", "ALIEN_NO_SSE41"],
    [sym("data"), "rt_d_pal_no_avx512", "string", "ALIEN_NO_AVX512"],
    [sym("data"), "rt_d_pal_no_sha_ni", "string", "ALIEN_NO_SHA_NI"],
    [sym("data"), "rt_d_ffi_generic_err", "string", "Alien runtime error"],
    [sym("data"), "rt_d_ffi_null_ptr", "string", "FFI: null pointer\n"],
    [sym("data"), "rt_d_ffi_int_ovf", "string", "FFI: integer out of range\n"],
    [sym("data"), "rt_d_ffi_cstr_nul", "string", "FFI: string contains interior NUL byte\n"],
    [sym("data"), "rt_d_ffi_cstr_term", "string", "FFI: unterminated C string\n"],
    [sym("data"), "rt_d_ffi_oob", "string", "FFI: length or capacity out of bounds\n"],
    [sym("data"), "rt_d_ffi_not_u8v_or_str", "string", "FFI: expected u8-vec or str\n"],
    [sym("data"), "rt_d_ffi_ptr_ovf", "string", "FFI: pointer arithmetic overflow\n"],
    [sym("data"), "rt_d_ffi_state_thread", "string", "FFI: ffi-state-get/set requires main thread\n"],
    [
      sym("data"),
      "rt_d_ffi_handle_thread",
      "string",
      "FFI: ffi-handle-* is not supported on ACR green actors or par-pool workers\n"
    ],
    [sym("data"), "rt_d_mb_revoked", "string", "mut-bytes: slice revoked after export-c return\n"],
    [sym("data"), "rt_d_mb_wrong_thr", "string", "mut-bytes: wrong thread\n"],
    [sym("data"), "rt_d_mb_cap", "string", "c-mut-bytes: too many active borrowed slices (max 64)\n"],
    [sym("data"), "rt_d_ffi_bmi2_flags", "raw", [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]],
    [sym("data"), "rt_d_lib_pagesz", "raw", [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]],
    [sym("data"), "rt_d_pal_main_stk_top", "raw", [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]],
    [
      sym("data"),
      "rt_d_pal_auxv_cache",
      "raw",
      [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]
    ],
    [
      sym("data"),
      "rt_d_pow10_16",
      "raw",
      xaAirRtPalU64sBytes([
        4607182418800017408n,
        4621819117588971520n,
        4636737291354636288n,
        4652007308841189376n,
        4666723172467343360n,
        4681608360884174848n,
        4696837146684686336n,
        4711630319722168320n,
        4726483295884279808n,
        4741671816366391296n,
        4756540486875873280n,
        4771362005757984768n,
        4786511204640096256n,
        4801453603149578240n,
        4816244402031689728n,
        4831355200913801216n
      ], null)
    ],
    [sym("data"), "rt_d_lib_init_fail", "string", "alien_lib_init: initialization failed"],
    [
      sym("data"),
      "rt_d_lib_init_reent",
      "string",
      "alien_lib_init: re-entrant call during library initialization"
    ],
    [sym("data"), "rt_d_lib_attach_fail", "string", "alien_lib: thread TC attach failed"],
    [sym("data"), "rt_d_lib_stopping_msg", "string", "alien_lib: library is shutting down"],
    [sym("data"), "rt_d_lib_shutdown_msg", "string", "alien_lib: library has been shut down"]
  ];
}

/**
 * Fast explicit-stack walk collecting deduplicated `call-ext*` C symbol names via direct pointer `eq` and a `!map`
 * seen set (zero `(str ...)`/`(sub ...)` allocations and zero O(N^2) list scans), preserving exact order.
 */
// local
/** @unique seen: !map */
function xaAirRtPalExtWalk(cur: unknown, stk: unknown, seen: ReadonlyMap<unknown, unknown>, acc: unknown): unknown {
  if ((!pairp(cur))) {
    if ((stk === null)) {
      return acc;
    } else {
      return xaAirRtPalExtWalk(head(stk), tail(stk), seen, acc);
    }
  } else if (pairp(head(cur))) {
    const f = head(cur);
    const h = head(f);
    const extP = (
      pairp(tail(f)) &&
      (
        al_eq(h, sym("call-ext-raw")) ||
        (
          al_eq(h, sym("call-ext-raw-void")) ||
          (
            al_eq(h, sym("call-ext")) ||
            (
              al_eq(h, sym("call-ext-void")) ||
              (al_eq(h, sym("call-ext-ty")) || al_eq(h, sym("call-ext-raw-ty")))
            )
          )
        )
      )
    );
    const nm = ((!al_truthy(extP)) ? null : (stringp(nth(1n, f)) ? nth(1n, f) : ((pairp(tail(tail(f))) && stringp(nth(2n, f))) ? nth(2n, f) : null)));
    const nstk = (pairp(tail(cur)) ? cons(tail(cur), stk) : stk);
    if ((stringp(nm) && (!seen.has(nm)))) {
      return xaAirRtPalExtWalk(tail(f), nstk, mapPut(seen, nm, true), cons(nm, acc));
    } else {
      return xaAirRtPalExtWalk((symbolp(h) ? tail(f) : f), nstk, seen, acc);
    }
  } else {
    return xaAirRtPalExtWalk(tail(cur), stk, seen, acc);
  }
}

/** Seed `!map` seen-set from any pre-existing entries in `acc` for `xa-air-rt-pal-ext-names-loop`. */
// local
/** @unique m: !map, -> !map */
function xaAirRtPalSeedSeen(xs: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((xs === null)) {
    return m;
  } else {
    return xaAirRtPalSeedSeen(tail(xs), mapPut(m, head(xs), true));
  }
}

/**
 * Collect every C symbol named by a call-ext form inside one PAL form tree (explicit worklist, zero recursion).
 * Untyped forms carry the symbol at index 1, the `-ty` variants at index 2 after the return type.
 */
export function xaAirRtPalExtNamesLoop(stk: unknown, acc: unknown): unknown {
  return xaAirRtPalExtWalk(stk, null, xaAirRtPalSeedSeen(acc, new Map()), acc);
}

/**
 * Return the deduplicated libc/libSystem symbols the runtime itself imports (every PAL call-ext target): the
 * complete set of legitimate non-user external references of a relocatable object, also reserved from export-c.
 * Pure foreign-memory FFI/scan routines contain no `call-ext` forms and are omitted here to avoid redundant expansion.
 */
export function xaAirRtPalImportNames(): unknown {
  return xaAirRtPalExtNamesLoop(xaAirRtPalConcat([
    xaAirRtPalVdsoResolver(),
    xaAirRtPalVdsoClock(),
    xaAirRtPalCoreRoutines(),
    xaAirRtPalFsRoutines(),
    xaAirRtPalSyncNetRoutines(),
    xaAirRtPalCompatRoutines(),
    xaAirRtPalMutBytesCore(),
    xaAirRtPalMutBytesWrite(),
    xaAirRtPalLibTrimRoutines(),
    xaAirRtPalLibRoutines()
  ]), null);
}

/** Probe FSGSBASE and translate PAL open flags to native flag bits. */
// local
function xaAirRtPalCoreOpenFlags(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_init_fsgsbase",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("x86-64-linux"),
          [
            sym("let*"),
            [
              [sym("hw2"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0n, 26n]],
              [
                sym("p_no_avx"),
                sym("i64"),
                [
                  sym("call-ext-raw"),
                  "getenv",
                  0n,
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx2"]], 14n]
                ]
              ],
              [
                sym("p_no_fma"),
                sym("i64"),
                [
                  sym("call-ext-raw"),
                  "getenv",
                  0n,
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_fma3"]], 14n]
                ]
              ],
              [
                sym("p_no_sse"),
                sym("i64"),
                [
                  sym("call-ext-raw"),
                  "getenv",
                  0n,
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse42"]], 14n]
                ]
              ],
              [
                sym("no_avx"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("p_no_avx"), 0n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_avx")], 0n]],
                      49n
                    ],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_avx")], 1n]],
                      0n
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("no_fma"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("p_no_fma"), 0n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_fma")], 0n]],
                      49n
                    ],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_fma")], 1n]],
                      0n
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("no_sse"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("p_no_sse"), 0n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sse")], 0n]],
                      49n
                    ],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sse")], 1n]],
                      0n
                    ]
                  ],
                  1n,
                  0n
                ]
              ]
            ],
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_has_fsgsbase"]],
              0n,
              [sym("if"), [sym("!="), [sym("and"), sym("hw2"), 2n], 0n], 1n, 0n]
            ],
            [
              sym("if"),
              [sym("!="), sym("no_sse"), 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0n, 2n],
              [
                sym("if"),
                [sym("!="), sym("no_avx"), 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0n, 8n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("no_avx"), 0n], [sym("=="), sym("no_fma"), 0n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_x64_detect_avx2_fma"],
                [
                  sym("let"),
                  [
                    [
                      sym("p_no_512"),
                      sym("i64"),
                      [
                        sym("call-ext-raw"),
                        "getenv",
                        0n,
                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx512"]], 14n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("p_no_512"), 0n],
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_512")], 0n]],
                        49n
                      ],
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_512")], 1n]],
                        0n
                      ]
                    ],
                    [sym("call-void"), "rt_x64_detect_avx512vl_dq"]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("p_no_s41"),
                  sym("i64"),
                  [
                    sym("call-ext-raw"),
                    "getenv",
                    0n,
                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse41"]], 14n]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("p_no_s41"), 0n],
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_s41")], 0n]],
                    49n
                  ],
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_s41")], 1n]],
                    0n
                  ]
                ],
                [sym("call-void"), "rt_x64_detect_sse41"]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n, 0n],
            [
              sym("let"),
              [
                [
                  sym("p_no_sha"),
                  sym("i64"),
                  [
                    sym("call-ext-raw"),
                    "getenv",
                    0n,
                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sha_ni"]], 14n]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("p_no_sha"), 0n],
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sha")], 0n]],
                    49n
                  ],
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sha")], 1n]],
                    0n
                  ]
                ],
                [sym("call-void"), "rt_x64_detect_sha_ni"]
              ]
            ],
            [sym("ret")]
          ]
        ],
        [
          sym("x86-64-linux-android"),
          [
            sym("let*"),
            [
              [
                sym("p_no_avx"),
                sym("i64"),
                [
                  sym("call-ext-raw"),
                  "getenv",
                  0n,
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx2"]], 14n]
                ]
              ],
              [
                sym("p_no_fma"),
                sym("i64"),
                [
                  sym("call-ext-raw"),
                  "getenv",
                  0n,
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_fma3"]], 14n]
                ]
              ],
              [
                sym("p_no_sse"),
                sym("i64"),
                [
                  sym("call-ext-raw"),
                  "getenv",
                  0n,
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse42"]], 14n]
                ]
              ],
              [
                sym("no_avx"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("p_no_avx"), 0n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_avx")], 0n]],
                      49n
                    ],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_avx")], 1n]],
                      0n
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("no_fma"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("p_no_fma"), 0n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_fma")], 0n]],
                      49n
                    ],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_fma")], 1n]],
                      0n
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("no_sse"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("p_no_sse"), 0n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sse")], 0n]],
                      49n
                    ],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sse")], 1n]],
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
              [sym("!="), sym("no_sse"), 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0n, 2n],
              [
                sym("if"),
                [sym("!="), sym("no_avx"), 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0n, 8n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("no_avx"), 0n], [sym("=="), sym("no_fma"), 0n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_x64_detect_avx2_fma"],
                [
                  sym("let"),
                  [
                    [
                      sym("p_no_512"),
                      sym("i64"),
                      [
                        sym("call-ext-raw"),
                        "getenv",
                        0n,
                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx512"]], 14n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("p_no_512"), 0n],
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_512")], 0n]],
                        49n
                      ],
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_512")], 1n]],
                        0n
                      ]
                    ],
                    [sym("call-void"), "rt_x64_detect_avx512vl_dq"]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("p_no_s41"),
                  sym("i64"),
                  [
                    sym("call-ext-raw"),
                    "getenv",
                    0n,
                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse41"]], 14n]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("p_no_s41"), 0n],
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_s41")], 0n]],
                    49n
                  ],
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_s41")], 1n]],
                    0n
                  ]
                ],
                [sym("call-void"), "rt_x64_detect_sse41"]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n, 0n],
            [
              sym("let"),
              [
                [
                  sym("p_no_sha"),
                  sym("i64"),
                  [
                    sym("call-ext-raw"),
                    "getenv",
                    0n,
                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sha_ni"]], 14n]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("p_no_sha"), 0n],
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sha")], 0n]],
                    49n
                  ],
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no_sha")], 1n]],
                    0n
                  ]
                ],
                [sym("call-void"), "rt_x64_detect_sha_ni"]
              ]
            ],
            [sym("ret")]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_map_open_flags",
      [[sym("pal_flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("out"), sym("i64"), [sym("and"), sym("pal_flags"), 3n]]],
        [
          sym("impl"),
          [
            sym("apple"),
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 4n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 512n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 8n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 1024n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 16n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 8n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 32n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 4n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 64n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 16777216n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 128n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 256n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 256n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 1048576n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 512n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 2048n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 1024n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 131072n]]
            ]
          ],
          [
            sym("aarch64"),
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 4n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 64n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 8n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 512n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 16n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 1024n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 32n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 2048n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 64n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 524288n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 128n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 32768n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 256n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 16384n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 512n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 128n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 1024n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 256n]]
            ]
          ],
          [
            sym("portable"),
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 4n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 64n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 8n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 512n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 16n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 1024n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 32n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 2048n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 64n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 524288n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 128n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 131072n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 256n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 65536n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 512n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 128n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pal_flags"), 1024n], 0n],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), 256n]]
            ]
          ]
        ],
        [sym("ret"), sym("out")]
      ]
    ]
  ];
}

/** Normalize host errno values for guarded and raw callers. */
// local
function xaAirRtPalCoreErrno(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_map_os_errno",
      [[sym("e"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("apple"),
          [sym("if"), [sym("<="), sym("e"), 0n], [sym("ret"), 22n]],
          [sym("if"), [sym("=="), sym("e"), 11n], [sym("ret"), 35n]],
          [sym("if"), [sym("<"), sym("e"), 35n], [sym("ret"), sym("e")]],
          [sym("if"), [sym("=="), sym("e"), 35n], [sym("ret"), 11n]],
          [sym("if"), [sym("=="), sym("e"), 36n], [sym("ret"), 115n]],
          [sym("if"), [sym("=="), sym("e"), 37n], [sym("ret"), 114n]],
          [sym("if"), [sym("=="), sym("e"), 38n], [sym("ret"), 88n]],
          [sym("if"), [sym("=="), sym("e"), 39n], [sym("ret"), 89n]],
          [sym("if"), [sym("=="), sym("e"), 40n], [sym("ret"), 90n]],
          [sym("if"), [sym("=="), sym("e"), 41n], [sym("ret"), 91n]],
          [sym("if"), [sym("=="), sym("e"), 42n], [sym("ret"), 92n]],
          [sym("if"), [sym("=="), sym("e"), 43n], [sym("ret"), 93n]],
          [sym("if"), [sym("=="), sym("e"), 44n], [sym("ret"), 94n]],
          [sym("if"), [sym("=="), sym("e"), 45n], [sym("ret"), 95n]],
          [sym("if"), [sym("=="), sym("e"), 47n], [sym("ret"), 97n]],
          [sym("if"), [sym("=="), sym("e"), 48n], [sym("ret"), 98n]],
          [sym("if"), [sym("=="), sym("e"), 49n], [sym("ret"), 99n]],
          [sym("if"), [sym("=="), sym("e"), 50n], [sym("ret"), 100n]],
          [sym("if"), [sym("=="), sym("e"), 51n], [sym("ret"), 101n]],
          [sym("if"), [sym("=="), sym("e"), 52n], [sym("ret"), 102n]],
          [sym("if"), [sym("=="), sym("e"), 53n], [sym("ret"), 103n]],
          [sym("if"), [sym("=="), sym("e"), 54n], [sym("ret"), 104n]],
          [sym("if"), [sym("=="), sym("e"), 55n], [sym("ret"), 105n]],
          [sym("if"), [sym("=="), sym("e"), 56n], [sym("ret"), 106n]],
          [sym("if"), [sym("=="), sym("e"), 57n], [sym("ret"), 107n]],
          [sym("if"), [sym("=="), sym("e"), 58n], [sym("ret"), 108n]],
          [sym("if"), [sym("=="), sym("e"), 59n], [sym("ret"), 109n]],
          [sym("if"), [sym("=="), sym("e"), 60n], [sym("ret"), 110n]],
          [sym("if"), [sym("=="), sym("e"), 61n], [sym("ret"), 111n]],
          [sym("if"), [sym("=="), sym("e"), 62n], [sym("ret"), 40n]],
          [sym("if"), [sym("=="), sym("e"), 63n], [sym("ret"), 36n]],
          [sym("if"), [sym("=="), sym("e"), 64n], [sym("ret"), 112n]],
          [sym("if"), [sym("=="), sym("e"), 65n], [sym("ret"), 113n]],
          [sym("if"), [sym("=="), sym("e"), 66n], [sym("ret"), 39n]],
          [sym("if"), [sym("=="), sym("e"), 69n], [sym("ret"), 122n]],
          [sym("if"), [sym("=="), sym("e"), 70n], [sym("ret"), 116n]],
          [sym("if"), [sym("=="), sym("e"), 77n], [sym("ret"), 37n]],
          [sym("if"), [sym("=="), sym("e"), 78n], [sym("ret"), 38n]],
          [sym("if"), [sym("=="), sym("e"), 84n], [sym("ret"), 75n]],
          [sym("if"), [sym("=="), sym("e"), 89n], [sym("ret"), 125n]],
          [sym("if"), [sym("=="), sym("e"), 90n], [sym("ret"), 43n]],
          [sym("if"), [sym("=="), sym("e"), 91n], [sym("ret"), 42n]],
          [sym("if"), [sym("=="), sym("e"), 92n], [sym("ret"), 84n]],
          [sym("if"), [sym("=="), sym("e"), 94n], [sym("ret"), 74n]],
          [sym("if"), [sym("=="), sym("e"), 96n], [sym("ret"), 61n]],
          [sym("if"), [sym("=="), sym("e"), 100n], [sym("ret"), 71n]],
          [sym("if"), [sym("=="), sym("e"), 101n], [sym("ret"), 62n]],
          [sym("if"), [sym("=="), sym("e"), 102n], [sym("ret"), 95n]],
          [sym("ret"), 5n]
        ],
        [sym("portable"), [sym("ret"), [sym("if"), [sym("<="), sym("e"), 0n], 22n, sym("e")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_neg_errno",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("ep"), sym("i64"), [sym("call-ext-raw"), "__error", 0n]]],
            [sym("if"), [sym("=="), sym("ep"), 0n], [sym("ret"), -22n]],
            [
              sym("let"),
              [
                [
                  sym("e"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0n]]
                ]
              ],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
            ]
          ]
        ],
        [
          sym("android"),
          [
            sym("let"),
            [[sym("ep"), sym("i64"), [sym("call-ext-raw"), "__errno", 0n]]],
            [sym("if"), [sym("=="), sym("ep"), 0n], [sym("ret"), -22n]],
            [
              sym("let"),
              [
                [
                  sym("e"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0n]]
                ]
              ],
              [sym("ret"), [sym("-"), 0n, [sym("if"), [sym("<="), sym("e"), 0n], 22n, sym("e")]]]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), -22n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_neg_errno_raw",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("ep"), sym("i64"), [sym("call-ext-raw"), "__error", 0n]]],
            [sym("if"), [sym("=="), sym("ep"), 0n], [sym("ret"), -22n]],
            [
              sym("let"),
              [
                [
                  sym("e"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0n]]
                ]
              ],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
            ]
          ]
        ],
        [
          sym("android"),
          [
            sym("let"),
            [[sym("ep"), sym("i64"), [sym("call-ext-raw"), "__errno", 0n]]],
            [sym("if"), [sym("=="), sym("ep"), 0n], [sym("ret"), -22n]],
            [
              sym("let"),
              [
                [
                  sym("e"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0n]]
                ]
              ],
              [sym("ret"), [sym("-"), 0n, [sym("if"), [sym("<="), sym("e"), 0n], 22n, sym("e")]]]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), -22n]]
      ]
    ]
  ];
}

/** Provide PAL mappings, page advice, protection, and JIT memory primitives. */
// local
function xaAirRtPalCoreMemory(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_mmap_anon",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("call-ext-raw"), "mmap", 0n, 0n, sym("sz"), 3n, 4098n, -1n, 0n]]],
            [sym("if"), [sym("=="), sym("m"), -1n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("m")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("sz"), 3n, 34n, -1n, 0n]]],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_mmap_anon_raw",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("call-ext-raw"), "mmap", 0n, 0n, sym("sz"), 3n, 4098n, -1n, 0n]]],
            [sym("if"), [sym("=="), sym("m"), -1n], [sym("tailcall"), "rt_pal_neg_errno_raw"]],
            [sym("ret"), sym("m")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("sz"), 3n, 34n, -1n, 0n]]],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_munmap",
      [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "munmap", 0n, sym("addr"), sym("sz")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("munmap"), sym("addr"), sym("sz")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_munmap_raw",
      [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "munmap", 0n, sym("addr"), sym("sz")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno_raw"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("munmap"), sym("addr"), sym("sz")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_mprotect",
      [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")], [sym("prot"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "mprotect", 0n, sym("addr"), sym("sz"), sym("prot")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("mprotect"), sym("addr"), sym("sz"), sym("prot")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_madvise",
      [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")], [sym("advice"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("ret"), 0n]],
        [sym("windows"), [sym("ret"), 0n]],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("madvise"), sym("addr"), sym("sz"), sym("advice")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_mlock",
      [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("ret"), -38n]],
        [sym("windows"), [sym("ret"), -38n]],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("mlock"), sym("addr"), sym("sz")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_mmap_file_ro",
      [[sym("fd"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("call-ext-raw"), "mmap", 0n, 0n, sym("sz"), 1n, 2n, sym("fd"), 0n]]],
            [sym("if"), [sym("=="), sym("m"), -1n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("m")]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("mmap"), 0n, sym("sz"), 1n, 2n, sym("fd"), 0n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_jit_wx",
      [[sym("write_p"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("darwin"),
          [
            sym("let"),
            [[sym("prot_on"), sym("i64"), [sym("if"), [sym("!="), sym("write_p"), 0n], 0n, 1n]]],
            [sym("call-ext-raw-void"), "pthread_jit_write_protect_np", 0n, sym("prot_on")]
          ]
        ],
        [sym("ios"), [sym("ret")]],
        [sym("ios-sim"), [sym("ret")]],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_jit_alloc",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("darwin"),
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("call-ext-raw"), "mmap", 0n, 0n, sym("sz"), 7n, 6146n, -1n, 0n]]],
            [sym("if"), [sym("=="), sym("m"), -1n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("m")]
          ]
        ],
        [sym("ios"), [sym("ret"), -38n]],
        [sym("ios-sim"), [sym("ret"), -38n]],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("mmap"), 0n, sym("sz"), 7n, 34n, -1n, 0n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_jit_write_protect",
      [[sym("write_p"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("darwin"),
          [
            sym("let"),
            [[sym("prot_on"), sym("i64"), [sym("if"), [sym("!="), sym("write_p"), 0n], 0n, 1n]]],
            [sym("call-ext-raw-void"), "pthread_jit_write_protect_np", 0n, sym("prot_on")]
          ]
        ],
        [sym("ios"), [sym("ret")]],
        [sym("ios-sim"), [sym("ret")]],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_jit_icache_invalidate",
      [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("darwin"), [sym("call-ext-raw-void"), "sys_icache_invalidate", 0n, sym("addr"), sym("sz")]],
        [sym("ios"), [sym("ret")]],
        [sym("ios-sim"), [sym("ret")]],
        [sym("portable"), [sym("ret")]]
      ]
    ]
  ];
}

/** Return PAL flag translation, 4-class error normalization, and memory management routines. */
export function xaAirRtPalCoreRoutines(): unknown {
  const __th_1 = xaAirRtPalCoreMemory();
  const __th_2 = xaAppendFast(xaAirRtPalCoreErrno(), __th_1);
  return xaAppendFast(xaAirRtPalCoreOpenFlags(), __th_2);
}

/** Provide basic thread creation, handle lookup, and joins. */
// local
function xaAirRtPalSyncNetThreads(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_thread_spawn",
      [[sym("fn_ptr"), sym("i64")], [sym("arg"), sym("i64")], [sym("out_tid"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "pthread_create", 0n, sym("out_tid"), 0n, sym("fn_ptr"), sym("arg")]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("rc"), 0n],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc")]]]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [sym("call"), "rt_clone_thread", sym("fn_ptr"), sym("arg"), sym("out_tid"), 0n]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), sym("rc")]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_spawn_thread",
      [
        [sym("entry"), sym("i64")],
        [sym("arg"), sym("i64")],
        [sym("sbase"), sym("i64")],
        [sym("ssz"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("counted"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("static"),
          [
            sym("tailcall"),
            "rt_clone_thread",
            sym("entry"),
            sym("arg"),
            [sym("+"), sym("sbase"), [sym("-"), sym("ssz"), 16n]],
            sym("tc")
          ]
        ],
        [
          sym("linux"),
          [
            sym("let*"),
            [
              [sym("desc"), sym("i64"), [sym("+"), sym("sbase"), [sym("-"), sym("ssz"), 64n]]],
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("desc")]],
              [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]],
              [sym("hout_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
            ],
            [sym("store"), sym("i64"), sym("dp"), 0n, sym("entry")],
            [sym("store"), sym("i64"), sym("dp"), 8n, sym("arg")],
            [sym("store"), sym("i64"), sym("dp"), 16n, sym("tc")],
            [sym("store"), sym("i64"), sym("dp"), 24n, [sym("tc-load"), sym("ffi-host-gs")]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hout_i")], 0n, 0n],
            [
              sym("let"),
              [
                [
                  sym("arc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_attr_init", 0n, sym("attr_i")]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("arc"), 0n],
                [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("arc")]]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("src"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [
                        sym("call-ext-raw"),
                        "pthread_attr_setstack",
                        0n,
                        sym("attr_i"),
                        [sym("+"), sym("sbase"), 4096n],
                        [sym("-"), sym("ssz"), 4160n]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("src"), 0n],
                [
                  sym("progn"),
                  [sym("call-ext-raw-void"), "pthread_attr_destroy", 0n, sym("attr_i")],
                  [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("src")]]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("counted"), 0n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n, 1n]
            ],
            [
              sym("let"),
              [
                [
                  sym("crc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [
                        sym("call-ext-raw"),
                        "pthread_create",
                        0n,
                        sym("hout_i"),
                        sym("attr_i"),
                        [sym("sym-addr"), "rt_thr_pthread_start"],
                        sym("desc")
                      ]
                    ]
                  ]
                ]
              ],
              [sym("call-ext-raw-void"), "pthread_attr_destroy", 0n, sym("attr_i")],
              [
                sym("if"),
                [sym("!="), sym("crc"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("!="), sym("counted"), 0n],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n, -1n]
                  ],
                  [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("crc")]]]
                ]
              ],
              [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout_i")], 0n]]
            ]
          ]
        ],
        [
          sym("android"),
          [
            sym("let*"),
            [
              [sym("hout_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
              [
                sym("lib_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("counted"), 0n],
                    [
                      sym("!="),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
                      0n
                    ]
                  ],
                  1n,
                  0n
                ]
              ],
              [sym("rc"), sym("i64"), 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hout_i")], 0n, 0n],
            [
              sym("set!"),
              sym("rc"),
              [
                sym("call"),
                "rt_pal_thread_spawn_tc_opts",
                sym("entry"),
                sym("arg"),
                sym("tc"),
                sym("hout_i"),
                sym("lib_p"),
                sym("lib_p")
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), sym("rc")]],
            [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout_i")], 0n]]
          ]
        ],
        [
          sym("portable"),
          [
            sym("tailcall"),
            "rt_clone_thread",
            sym("entry"),
            sym("arg"),
            [sym("+"), sym("sbase"), [sym("-"), sym("ssz"), 16n]],
            sym("tc")
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_thread_handle",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), [sym("sys"), sym("gettid")]]],
        [sym("linux"), [sym("ret"), [sym("call-ext-raw"), "pthread_self", 0n]]],
        [
          sym("apple"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              0n
            ],
            [sym("ret"), [sym("or"), [sym("call-ext-raw"), "pthread_self", 0n], [sym("shl"), 1n, 63n]]]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("android"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              0n
            ],
            [sym("ret"), [sym("or"), [sym("call-ext-raw"), "pthread_self", 0n], [sym("shl"), 1n, 63n]]]
          ],
          [sym("ret"), 0n]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("gettid")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_thread_tryjoin",
      [[sym("h"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [
          sym("linux"),
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("sext"),
                sym("i64"),
                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_tryjoin_np", 0n, sym("h"), 0n]]
              ],
              0n
            ],
            [sym("ret"), 1n]
          ],
          [sym("ret"), 0n]
        ],
        [sym("portable"), [sym("ret"), 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_thread_join",
      [[sym("h"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("linux"),
          [sym("if"), [sym("!="), sym("h"), 0n], [sym("call-ext-raw-void"), "pthread_join", 0n, sym("h"), 0n]],
          [sym("ret")]
        ],
        [
          sym("android"),
          [
            sym("if"),
            [sym("<"), sym("h"), 0n],
            [
              sym("progn"),
              [sym("call-ext-raw-void"), "pthread_join", 0n, [sym("and"), sym("h"), 9223372036854775807n], 0n],
              [sym("ret")]
            ]
          ],
          [sym("if"), [sym("!="), sym("h"), 0n], [sym("call-ext-raw-void"), "pthread_join", 0n, sym("h"), 0n]],
          [sym("ret")]
        ],
        [
          sym("apple"),
          [
            sym("if"),
            [sym("<"), sym("h"), 0n],
            [sym("call-ext-raw-void"), "pthread_join", 0n, [sym("and"), sym("h"), 9223372036854775807n], 0n]
          ],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ]
  ];
}

/** Provide pthread trampoline setup, teardown, and the fail-closed fallback. */
// local
function xaAirRtPalSyncNetTrampoline(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_pthread_trampoline_prep",
      [[sym("pkt"), sym("i64")], [sym("out_buf"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("pkt")]],
              [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out_buf")]],
              [sym("entry_fn"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 0n]],
              [sym("arg"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]],
              [sym("tc"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16n]]
            ],
            [sym("call-ext-raw-void"), "free", 0n, sym("pkt")],
            [sym("store"), sym("i64"), sym("op"), 0n, sym("entry_fn")],
            [sym("store"), sym("i64"), sym("op"), 8n, sym("arg")],
            [sym("store"), sym("i64"), sym("op"), 16n, sym("tc")],
            [sym("store"), sym("i64"), sym("op"), 24n, 0n],
            [
              sym("let"),
              [[sym("slim"), sym("i64"), [sym("call"), "rt_pal_stack_limit_raw"]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504n]], 0n, sym("slim")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072n]], 0n, 1n],
            [
              sym("if"),
              [
                sym("=="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
                1n
              ],
              [
                sym("let"),
                [
                  [
                    sym("key"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
                  ]
                ],
                [sym("call-ext-raw-void"), "pthread_setspecific", 0n, sym("key"), sym("tc")],
                [sym("store"), sym("i64"), sym("op"), 24n, 1n]
              ]
            ],
            [sym("ret")]
          ]
        ],
        [
          sym("android"),
          [
            sym("let*"),
            [
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("pkt")]],
              [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out_buf")]],
              [sym("entry_fn"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 0n]],
              [sym("arg"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]],
              [sym("tc"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16n]]
            ],
            [sym("call-ext-raw-void"), "free", 0n, sym("pkt")],
            [sym("store"), sym("i64"), sym("op"), 0n, sym("entry_fn")],
            [sym("store"), sym("i64"), sym("op"), 8n, sym("arg")],
            [sym("store"), sym("i64"), sym("op"), 16n, sym("tc")],
            [sym("store"), sym("i64"), sym("op"), 24n, 0n],
            [
              sym("let"),
              [[sym("slim"), sym("i64"), [sym("call"), "rt_pal_stack_limit_raw"]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504n]], 0n, sym("slim")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072n]], 0n, 1n],
            [
              sym("if"),
              [
                sym("=="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
                1n
              ],
              [
                sym("let"),
                [
                  [
                    sym("key"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
                  ]
                ],
                [sym("call-ext-raw-void"), "pthread_setspecific", 0n, sym("key"), sym("tc")],
                [sym("store"), sym("i64"), sym("op"), 24n, 1n]
              ]
            ],
            [sym("ret")]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_pthread_trampoline_fini",
      [[sym("tls_bound"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("if"),
            [sym("!="), sym("tls_bound"), 0n],
            [
              sym("let"),
              [
                [
                  sym("key"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
                ]
              ],
              [sym("call-ext-raw-void"), "pthread_setspecific", 0n, sym("key"), 0n]
            ]
          ],
          [sym("ret")]
        ],
        [
          sym("android"),
          [
            sym("if"),
            [sym("!="), sym("tls_bound"), 0n],
            [
              sym("let"),
              [
                [
                  sym("key"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
                ]
              ],
              [sym("call-ext-raw-void"), "pthread_setspecific", 0n, sym("key"), 0n]
            ]
          ],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_pthread_trampoline",
      [[sym("pkt"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("apple"), [sym("call-ext-raw-void"), "abort", 0n], [sym("ret"), 0n]],
        [sym("android"), [sym("call-ext-raw-void"), "abort", 0n], [sym("ret"), 0n]],
        [sym("portable"), [sym("ret"), 0n]]
      ]
    ]
  ];
}

/** Start runtime threads with a thread context and optional join handle. */
// local
function xaAirRtPalSyncNetSpawnTc(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_thread_spawn_tc_opts",
      [
        [sym("entry_fn"), sym("i64")],
        [sym("arg"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("out_tid"), sym("i64")],
        [sym("joinable"), sym("i64")],
        [sym("counted"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("entry_fn"), [sym("sym-addr"), "rt_pal_pthread_trampoline_prep"]],
              [sym("=="), sym("entry_fn"), [sym("sym-addr"), "rt_pal_pthread_trampoline_fini"]]
            ],
            [sym("ret"), -22n]
          ],
          [
            sym("let"),
            [[sym("pkt"), sym("i64"), [sym("call-ext-raw"), "malloc", 0n, 32n]]],
            [sym("if"), [sym("=="), sym("pkt"), 0n], [sym("ret"), -12n]],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("pkt")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, sym("entry_fn")],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("arg")],
              [sym("store"), sym("i64"), sym("pp"), 16n, sym("tc")],
              [sym("store"), sym("i64"), sym("pp"), 24n, 0n]
            ],
            [
              sym("let*"),
              [
                [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
                [
                  sym("rc1"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_attr_init", 0n, sym("attr_i")]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("rc1"), 0n],
                [
                  sym("progn"),
                  [sym("call-ext-raw-void"), "free", 0n, sym("pkt")],
                  [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("joinable"), 0n],
                [sym("call-ext-raw-void"), "pthread_attr_setdetachstate", 0n, sym("attr_i"), 2n]
              ],
              [
                sym("let"),
                [
                  [
                    sym("rc2"),
                    sym("i64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [
                        sym("trunc"),
                        sym("i32"),
                        [sym("call-ext-raw"), "pthread_attr_setstacksize", 0n, sym("attr_i"), 8388608n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("rc2"), 0n],
                  [
                    sym("progn"),
                    [sym("call-ext-raw-void"), "pthread_attr_destroy", 0n, sym("attr_i")],
                    [sym("call-ext-raw-void"), "free", 0n, sym("pkt")],
                    [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("counted"), 0n],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n, 1n]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("rc3"),
                      sym("i64"),
                      [
                        sym("sext"),
                        sym("i64"),
                        [
                          sym("trunc"),
                          sym("i32"),
                          [
                            sym("call-ext-raw"),
                            "pthread_create",
                            0n,
                            sym("out_tid"),
                            sym("attr_i"),
                            [sym("sym-addr"), "rt_pal_pthread_trampoline"],
                            sym("pkt")
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("call-ext-raw-void"), "pthread_attr_destroy", 0n, sym("attr_i")],
                  [
                    sym("if"),
                    [sym("!="), sym("rc3"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("!="), sym("counted"), 0n],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n, -1n]
                      ],
                      [sym("call-ext-raw-void"), "free", 0n, sym("pkt")],
                      [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc3")]]]
                    ]
                  ],
                  [sym("ret"), 0n]
                ]
              ]
            ]
          ]
        ],
        [
          sym("android"),
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("entry_fn"), [sym("sym-addr"), "rt_pal_pthread_trampoline_prep"]],
              [sym("=="), sym("entry_fn"), [sym("sym-addr"), "rt_pal_pthread_trampoline_fini"]]
            ],
            [sym("ret"), -22n]
          ],
          [
            sym("let"),
            [[sym("pkt"), sym("i64"), [sym("call-ext-raw"), "malloc", 0n, 32n]]],
            [sym("if"), [sym("=="), sym("pkt"), 0n], [sym("ret"), -12n]],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("pkt")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, sym("entry_fn")],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("arg")],
              [sym("store"), sym("i64"), sym("pp"), 16n, sym("tc")],
              [sym("store"), sym("i64"), sym("pp"), 24n, 0n]
            ],
            [
              sym("let*"),
              [
                [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
                [
                  sym("rc1"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_attr_init", 0n, sym("attr_i")]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("rc1"), 0n],
                [
                  sym("progn"),
                  [sym("call-ext-raw-void"), "free", 0n, sym("pkt")],
                  [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("joinable"), 0n],
                  [sym("!="), sym("entry_fn"), [sym("sym-addr"), "rt_pool_worker_entry"]]
                ],
                [sym("call-ext-raw-void"), "pthread_attr_setdetachstate", 0n, sym("attr_i"), 1n]
              ],
              [
                sym("let"),
                [
                  [
                    sym("rc2"),
                    sym("i64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [
                        sym("trunc"),
                        sym("i32"),
                        [sym("call-ext-raw"), "pthread_attr_setstacksize", 0n, sym("attr_i"), 8388608n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("rc2"), 0n],
                  [
                    sym("progn"),
                    [sym("call-ext-raw-void"), "pthread_attr_destroy", 0n, sym("attr_i")],
                    [sym("call-ext-raw-void"), "free", 0n, sym("pkt")],
                    [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("counted"), 0n],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n, 1n]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("rc3"),
                      sym("i64"),
                      [
                        sym("sext"),
                        sym("i64"),
                        [
                          sym("trunc"),
                          sym("i32"),
                          [
                            sym("call-ext-raw"),
                            "pthread_create",
                            0n,
                            sym("out_tid"),
                            sym("attr_i"),
                            [sym("sym-addr"), "rt_pal_pthread_trampoline"],
                            sym("pkt")
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("call-ext-raw-void"), "pthread_attr_destroy", 0n, sym("attr_i")],
                  [
                    sym("if"),
                    [sym("!="), sym("rc3"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("!="), sym("counted"), 0n],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n, -1n]
                      ],
                      [sym("call-ext-raw-void"), "free", 0n, sym("pkt")],
                      [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc3")]]]
                    ]
                  ],
                  [sym("ret"), 0n]
                ]
              ]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), -38n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_thread_spawn_tc",
      [
        [sym("entry_fn"), sym("i64")],
        [sym("arg"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("out_tid"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_pal_thread_spawn_tc_opts",
        sym("entry_fn"),
        sym("arg"),
        sym("tc"),
        sym("out_tid"),
        0n,
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_pal_thread_spawn_tc_lib",
      [
        [sym("entry_fn"), sym("i64")],
        [sym("arg"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("out_tid"), sym("i64")],
        [sym("counted"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              0n
            ],
            [
              sym("tailcall"),
              "rt_pal_thread_spawn_tc_opts",
              sym("entry_fn"),
              sym("arg"),
              sym("tc"),
              sym("out_tid"),
              1n,
              sym("counted")
            ]
          ],
          [
            sym("tailcall"),
            "rt_pal_thread_spawn_tc_opts",
            sym("entry_fn"),
            sym("arg"),
            sym("tc"),
            sym("out_tid"),
            0n,
            0n
          ]
        ],
        [sym("portable"), [sym("ret"), -38n]]
      ]
    ]
  ];
}

/** Cache OS page size and initial main-stack VMA end from auxv once per process (never reset on shutdown). */
// local
function xaAirRtPalSyncNetAuxv(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_auxv_query",
      [[sym("want_top"), sym("i64")], [sym("fp"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [sym("apple"), [sym("ret"), 0n]],
        [sym("windows"), [sym("ret"), 0n]],
        [
          sym("x86-64-linux"),
          [sym("if"), [sym("=="), sym("want_top"), 0n], [sym("ret"), 4096n]],
          [
            sym("let*"),
            [
              [
                sym("tp"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_pal_main_stk_top"]]]
              ],
              [sym("ctop"), sym("i64"), [sym("load-acq"), sym("i64"), sym("tp"), 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("!="), sym("ctop"), 0n], [sym("=="), sym("want_top"), 2n]],
              [sym("ret"), sym("ctop")]
            ],
            [
              sym("let"),
              [[sym("execfn"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0n, 31n]]],
              [
                sym("if"),
                [sym("=="), sym("execfn"), 0n],
                [sym("progn"), [sym("store-rel"), sym("i64"), sym("tp"), 0n, 1n], [sym("ret"), 1n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u>"), sym("execfn"), sym("fp")],
                  [sym("u<"), [sym("-"), sym("execfn"), sym("fp")], 67108864n]
                ],
                [
                  sym("let"),
                  [[sym("p"), sym("i64"), sym("execfn")], [sym("n"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [
                      sym("and"),
                      [sym("<"), sym("n"), 4096n],
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]],
                        0n
                      ]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("n"), 4096n],
                    [
                      sym("let"),
                      [[sym("end"), sym("i64"), [sym("+"), sym("p"), 1n]]],
                      [
                        sym("if"),
                        [sym("u<="), sym("end"), -4096n],
                        [
                          sym("let"),
                          [[sym("top"), sym("i64"), [sym("and"), [sym("+"), sym("end"), 4095n], -4096n]]],
                          [
                            sym("if"),
                            [sym("u>"), sym("top"), sym("fp")],
                            [sym("progn"), [sym("store-rel"), sym("i64"), sym("tp"), 0n, sym("top")], [sym("ret"), sym("top")]]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_pal_auxv_cache"]]]]],
            [
              sym("if"),
              [sym("=="), sym("want_top"), 0n],
              [
                sym("let"),
                [[sym("cpg"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 0n]]],
                [sym("if"), [sym("!="), sym("cpg"), 0n], [sym("ret"), sym("cpg")]]
              ],
              [
                sym("let"),
                [[sym("ctop"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 8n]]],
                [
                  sym("if"),
                  [sym("or"), [sym("!="), sym("ctop"), 0n], [sym("=="), sym("want_top"), 2n]],
                  [sym("ret"), sym("ctop")]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [sym("pth"), sym("ptr"), [sym("alloca"), 16n]],
                [sym("buf"), sym("ptr"), [sym("alloca"), 512n]],
                [sym("afd"), sym("i64"), -4n],
                [sym("have"), sym("i64"), 0n],
                [sym("pg"), sym("i64"), 4096n],
                [sym("execfn"), sym("i64"), 0n],
                [sym("done"), sym("i64"), 0n]
              ],
              [sym("store"), sym("i32"), sym("pth"), 0n, [sym("trunc"), sym("i32"), 1869770799n]],
              [sym("store"), sym("i32"), sym("pth"), 4n, [sym("trunc"), sym("i32"), 1702047587n]],
              [sym("store"), sym("i32"), sym("pth"), 8n, [sym("trunc"), sym("i32"), 1630496364n]],
              [sym("store"), sym("i32"), sym("pth"), 12n, [sym("trunc"), sym("i32"), 7764085n]],
              [
                sym("while"),
                [sym("=="), sym("afd"), -4n],
                [
                  sym("set!"),
                  sym("afd"),
                  [sym("sys"), sym("openat"), -100n, [sym("ptr->i64"), sym("pth")], 524288n, 0n]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("afd"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("afd"), -24n],
                      [sym("!="), sym("afd"), -23n],
                      [sym("!="), sym("afd"), -12n]
                    ],
                    [
                      sym("progn"),
                      [sym("store-rel"), sym("i64"), sym("cp"), 0n, 4096n],
                      [sym("if"), [sym("!="), sym("want_top"), 0n], [sym("store-rel"), sym("i64"), sym("cp"), 8n, 1n]]
                    ]
                  ],
                  [sym("ret"), [sym("if"), [sym("=="), sym("want_top"), 0n], 4096n, 0n]]
                ]
              ],
              [
                sym("while"),
                [sym("=="), sym("done"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("nr"),
                      sym("i64"),
                      [
                        sym("sys"),
                        sym("read"),
                        sym("afd"),
                        [sym("+"), [sym("ptr->i64"), sym("buf")], sym("have")],
                        [sym("-"), 512n, sym("have")]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("nr"), -4n], [sym("continue")]],
                  [sym("if"), [sym("<="), sym("nr"), 0n], [sym("break")]],
                  [sym("set!"), sym("have"), [sym("+"), sym("have"), sym("nr")]],
                  [
                    sym("let"),
                    [[sym("off"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("<="), [sym("+"), sym("off"), 16n], sym("have")],
                      [
                        sym("let*"),
                        [
                          [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("buf")], sym("off")]]],
                          [sym("at"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
                          [sym("av"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]]
                        ],
                        [sym("if"), [sym("=="), sym("at"), 6n], [sym("set!"), sym("pg"), sym("av")]],
                        [sym("if"), [sym("=="), sym("at"), 31n], [sym("set!"), sym("execfn"), sym("av")]],
                        [
                          sym("if"),
                          [sym("=="), sym("at"), 0n],
                          [sym("progn"), [sym("set!"), sym("done"), 1n], [sym("break")]]
                        ]
                      ],
                      [sym("set!"), sym("off"), [sym("+"), sym("off"), 16n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("done"), 0n],
                      [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("have"), sym("off")]]],
                        [
                          sym("if"),
                          [sym("and"), [sym(">"), sym("rem"), 0n], [sym(">"), sym("off"), 0n]],
                          [
                            sym("memcpy"),
                            sym("buf"),
                            [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("buf")], sym("off")]],
                            sym("rem")
                          ]
                        ],
                        [sym("set!"), sym("have"), sym("rem")]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("sys-void"), sym("close"), sym("afd")],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("pg"), 4096n],
                  [sym(">"), sym("pg"), 65536n],
                  [sym("!="), [sym("and"), sym("pg"), [sym("-"), sym("pg"), 1n]], 0n]
                ],
                [sym("set!"), sym("pg"), 4096n]
              ],
              [sym("store-rel"), sym("i64"), sym("cp"), 0n, sym("pg")],
              [sym("if"), [sym("=="), sym("want_top"), 0n], [sym("ret"), sym("pg")]],
              [
                sym("if"),
                [sym("=="), sym("execfn"), 0n],
                [sym("progn"), [sym("store-rel"), sym("i64"), sym("cp"), 8n, 1n], [sym("ret"), 1n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u>"), sym("execfn"), sym("fp")],
                  [sym("u<"), [sym("-"), sym("execfn"), sym("fp")], 67108864n]
                ],
                [
                  sym("let"),
                  [[sym("p"), sym("i64"), sym("execfn")], [sym("n"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [
                      sym("and"),
                      [sym("<"), sym("n"), 4096n],
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]],
                        0n
                      ]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("n"), 4096n],
                    [
                      sym("let*"),
                      [
                        [sym("end"), sym("i64"), [sym("+"), sym("p"), 1n]],
                        [sym("pm"), sym("i64"), [sym("-"), sym("pg"), 1n]]
                      ],
                      [
                        sym("if"),
                        [sym("u<="), sym("end"), [sym("-"), -1n, sym("pm")]],
                        [
                          sym("let"),
                          [
                            [
                              sym("top"),
                              sym("i64"),
                              [sym("and"), [sym("+"), sym("end"), sym("pm")], [sym("xor"), sym("pm"), -1n]]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("u>"), sym("top"), sym("fp")],
                            [sym("progn"), [sym("store-rel"), sym("i64"), sym("cp"), 8n, sym("top")], [sym("ret"), sym("top")]]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Expose thread identity, stack bounds, and scheduler yield. */
// local
function xaAirRtPalSyncNetStackAndYield(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_tid",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("tid_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [
                sym("_rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_threadid_np", 0n, 0n, sym("tid_i")]]
                ]
              ]
            ],
            [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tid_i")], 0n]]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("gettid")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_stack_limit",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("self"), sym("i64"), [sym("call-ext-raw"), "pthread_self", 0n]],
              [sym("top"), sym("i64"), [sym("call-ext-raw"), "pthread_get_stackaddr_np", 0n, sym("self")]],
              [sym("sz"), sym("i64"), [sym("call-ext-raw"), "pthread_get_stacksize_np", 0n, sym("self")]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("u>"), sym("top"), sym("sz")], [sym("u>="), sym("sz"), 131072n]],
              [sym("ret"), [sym("+"), [sym("-"), sym("top"), sym("sz")], 65536n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("u>"), sym("top"), sym("sz")], [sym("u>="), sym("sz"), 32768n]],
              [sym("ret"), [sym("+"), [sym("-"), sym("top"), sym("sz")], [sym("shr"), sym("sz"), 1n]]]
            ],
            [sym("ret"), [sym("-"), [sym("fp-get")], 524288n]]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("lim"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_main_stk_limit"]], 0n]
              ]
            ],
            [sym("if"), [sym("!="), sym("lim"), 0n], [sym("ret"), sym("lim")]],
            [sym("ret"), [sym("-"), [sym("fp-get")], 6291456n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_stack_limit_raw",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("static"),
          [
            sym("let"),
            [
              [
                sym("lim"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_main_stk_limit"]], 0n]
              ]
            ],
            [sym("if"), [sym("!="), sym("lim"), 0n], [sym("ret"), sym("lim")]],
            [sym("ret"), [sym("-"), [sym("fp-get")], 524288n]]
          ]
        ],
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("fp"), sym("i64"), [sym("fp-get")]],
              [sym("self"), sym("i64"), [sym("call-ext-raw"), "pthread_self", 0n]],
              [sym("top"), sym("i64"), [sym("call-ext-raw"), "pthread_get_stackaddr_np", 0n, sym("self")]],
              [sym("sz"), sym("i64"), [sym("call-ext-raw"), "pthread_get_stacksize_np", 0n, sym("self")]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("u>"), sym("top"), sym("sz")], [sym("!="), sym("sz"), 0n]],
              [
                sym("let"),
                [[sym("base"), sym("i64"), [sym("-"), sym("top"), sym("sz")]]],
                [
                  sym("if"),
                  [sym("and"), [sym("u>"), sym("fp"), sym("base")], [sym("u<"), sym("fp"), sym("top")]],
                  [
                    sym("progn"),
                    [sym("if"), [sym("u>="), sym("sz"), 131072n], [sym("ret"), [sym("+"), sym("base"), 65536n]]],
                    [
                      sym("if"),
                      [sym("u>="), sym("sz"), 32768n],
                      [sym("ret"), [sym("+"), sym("base"), [sym("shr"), sym("sz"), 1n]]]
                    ]
                  ]
                ],
                [sym("ret"), -1n]
              ]
            ],
            [sym("ret"), [sym("-"), sym("fp"), 524288n]]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("fp"), sym("i64"), [sym("fp-get")]],
              [sym("ptop"), sym("i64"), [sym("call"), "rt_pal_auxv_query", 2n, 0n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("ptop"), 0n],
                [
                  sym("and"),
                  [sym("u>"), sym("ptop"), 1n],
                  [sym("u<"), sym("fp"), sym("ptop")],
                  [sym("u<"), [sym("-"), sym("ptop"), sym("fp")], 67108864n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("sys"), sym("gettid")], [sym("sys"), sym("getpid")]],
                [
                  sym("let*"),
                  [
                    [sym("rlim"), sym("ptr"), [sym("alloca"), 16n]],
                    [sym("rrc"), sym("i64"), [sym("sys"), sym("prlimit64"), 0n, 3n, 0n, [sym("ptr->i64"), sym("rlim")]]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("rrc"), 0n],
                    [
                      sym("let"),
                      [[sym("slim"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("rlim"), 0n], -4096n]]],
                      [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("slim"), 32768n], [sym("u<="), sym("slim"), 67108864n]],
                        [
                          sym("let"),
                          [
                            [
                              sym("top"),
                              sym("i64"),
                              [
                                sym("if"),
                                [sym("u>"), sym("ptop"), 1n],
                                sym("ptop"),
                                [sym("call"), "rt_pal_auxv_query", 1n, sym("fp")]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("and"), [sym("u>"), sym("top"), 1n], [sym("u>"), sym("top"), sym("slim")]],
                            [
                              sym("let"),
                              [[sym("bot"), sym("i64"), [sym("-"), sym("top"), sym("slim")]]],
                              [
                                sym("if"),
                                [sym("and"), [sym("u<"), sym("fp"), sym("top")], [sym("u>"), sym("fp"), sym("bot")]],
                                [
                                  sym("ret"),
                                  [
                                    sym("+"),
                                    sym("bot"),
                                    [sym("if"), [sym("u>="), sym("slim"), 131072n], 65536n, [sym("shr"), sym("slim"), 1n]]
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
              sym("let*"),
              [
                [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
                [sym("addr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                [sym("sz_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                [sym("self"), sym("i64"), [sym("call-ext-raw"), "pthread_self", 0n]],
                [
                  sym("rc1"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [sym("call-ext-raw"), "pthread_getattr_np", 0n, sym("self"), sym("attr_i")]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("rc1"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("rc2"),
                      sym("i64"),
                      [
                        sym("sext"),
                        sym("i64"),
                        [
                          sym("trunc"),
                          sym("i32"),
                          [sym("call-ext-raw"), "pthread_attr_getstack", 0n, sym("attr_i"), sym("addr_i"), sym("sz_i")]
                        ]
                      ]
                    ]
                  ],
                  [sym("call-ext-raw-void"), "pthread_attr_destroy", 0n, sym("attr_i")],
                  [
                    sym("if"),
                    [sym("=="), sym("rc2"), 0n],
                    [
                      sym("let"),
                      [
                        [sym("base"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("addr_i")], 0n]],
                        [sym("sz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sz_i")], 0n]]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("base"), 0n], [sym("u<="), sym("base"), [sym("-"), -1n, sym("sz")]]],
                        [
                          sym("let*"),
                          [
                            [sym("end"), sym("i64"), [sym("+"), sym("base"), sym("sz")]],
                            [
                              sym("hi"),
                              sym("i64"),
                              [sym("if"), [sym("u<="), sym("end"), -4097n], [sym("+"), sym("end"), 4096n], -1n]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("and"), [sym("u>"), sym("fp"), sym("base")], [sym("u<"), sym("fp"), sym("hi")]],
                            [
                              sym("progn"),
                              [sym("if"), [sym("u>="), sym("sz"), 131072n], [sym("ret"), [sym("+"), sym("base"), 65536n]]],
                              [
                                sym("if"),
                                [sym("u>="), sym("sz"), 32768n],
                                [sym("ret"), [sym("+"), sym("base"), [sym("shr"), sym("sz"), 1n]]]
                              ]
                            ]
                          ]
                        ]
                      ],
                      [sym("ret"), -1n]
                    ]
                  ]
                ]
              ],
              [sym("ret"), [sym("-"), sym("fp"), 524288n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sched_yield",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("call-ext-raw-void"), "sched_yield", 0n]],
        [sym("portable"), [sym("sys-void"), sym("sched_yield")]]
      ]
    ]
  ];
}

/** Provide futex setup, teardown, wait, and wake across native ABIs. */
// local
function xaAirRtPalSyncNetFutex(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_futex_table_init",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("base"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]], [sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), 64n],
              [
                sym("let*"),
                [
                  [sym("b"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 7n]]],
                  [
                    sym("rc1"),
                    sym("i64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_mutex_init", 0n, sym("b"), 0n]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("rc1"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("let"),
                      [[sym("j"), sym("i64"), [sym("-"), sym("i"), 1n]]],
                      [
                        sym("while"),
                        [sym(">="), sym("j"), 0n],
                        [
                          sym("let"),
                          [[sym("bj"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("j"), 7n]]]],
                          [sym("call-ext-raw-void"), "pthread_cond_destroy", 0n, [sym("+"), sym("bj"), 64n]],
                          [sym("call-ext-raw-void"), "pthread_mutex_destroy", 0n, sym("bj")],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("bj"), 112n]], 0n, 0n]
                        ],
                        [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
                      ]
                    ],
                    [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("rc2"),
                      sym("i64"),
                      [
                        sym("sext"),
                        sym("i64"),
                        [
                          sym("trunc"),
                          sym("i32"),
                          [sym("call-ext-raw"), "pthread_cond_init", 0n, [sym("+"), sym("b"), 64n], 0n]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("rc2"), 0n],
                    [
                      sym("progn"),
                      [sym("call-ext-raw-void"), "pthread_mutex_destroy", 0n, sym("b")],
                      [
                        sym("let"),
                        [[sym("j"), sym("i64"), [sym("-"), sym("i"), 1n]]],
                        [
                          sym("while"),
                          [sym(">="), sym("j"), 0n],
                          [
                            sym("let"),
                            [[sym("bj"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("j"), 7n]]]],
                            [sym("call-ext-raw-void"), "pthread_cond_destroy", 0n, [sym("+"), sym("bj"), 64n]],
                            [sym("call-ext-raw-void"), "pthread_mutex_destroy", 0n, sym("bj")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("bj"), 112n]], 0n, 0n]
                          ],
                          [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
                        ]
                      ],
                      [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                    ]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), 112n]], 0n, 1n]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_futex_table_destroy",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("base"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]], [sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), 64n],
              [
                sym("let"),
                [[sym("b"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 7n]]]],
                [
                  sym("if"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), 112n]], 0n], 0n],
                  [
                    sym("progn"),
                    [sym("call-ext-raw-void"), "pthread_cond_destroy", 0n, [sym("+"), sym("b"), 64n]],
                    [sym("call-ext-raw-void"), "pthread_mutex_destroy", 0n, sym("b")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), 112n]], 0n, 0n]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_futex_wait",
      [[sym("addr"), sym("i64")], [sym("expected"), sym("i64")], [sym("timeout_ns"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("idx"), sym("i64"), [sym("and"), [sym("shr"), sym("addr"), 3n], 63n]],
              [
                sym("b"),
                sym("i64"),
                [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], [sym("shl"), sym("idx"), 7n]]
              ],
              [
                sym("rc_lk"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_mutex_lock", 0n, sym("b")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("rc_lk"), 0n],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc_lk")]]]
            ],
            [
              sym("let"),
              [
                [
                  sym("cur"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("addr")], 0n]]
                ],
                [sym("exp32"), sym("i64"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("expected")]]]
              ],
              [
                sym("if"),
                [sym("!="), sym("cur"), sym("exp32")],
                [sym("progn"), [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0n, sym("b")], [sym("ret"), -11n]]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("timeout_ns"), -1n],
              [sym("progn"), [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0n, sym("b")], [sym("ret"), -22n]]
            ],
            [
              sym("let"),
              [[sym("rc_w"), sym("i64"), 0n]],
              [
                sym("if"),
                [sym("=="), sym("timeout_ns"), -1n],
                [
                  sym("set!"),
                  sym("rc_w"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [sym("call-ext-raw"), "pthread_cond_wait", 0n, [sym("+"), sym("b"), 64n], sym("b")]
                    ]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
                    [sym("ts"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
                  ],
                  [sym("store"), sym("i64"), sym("ts"), 0n, [sym("sdiv"), sym("timeout_ns"), 1000000000n]],
                  [sym("store"), sym("i64"), sym("ts"), 8n, [sym("srem"), sym("timeout_ns"), 1000000000n]],
                  [
                    sym("set!"),
                    sym("rc_w"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [
                        sym("trunc"),
                        sym("i32"),
                        [
                          sym("call-ext-raw"),
                          "pthread_cond_timedwait_relative_np",
                          0n,
                          [sym("+"), sym("b"), 64n],
                          sym("b"),
                          sym("ts_i")
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0n, sym("b")],
              [sym("if"), [sym("=="), sym("rc_w"), 0n], [sym("ret"), 0n]],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc_w")]]]
            ]
          ]
        ],
        [
          sym("portable"),
          [sym("if"), [sym("<"), sym("timeout_ns"), -1n], [sym("ret"), -22n]],
          [
            sym("if"),
            [sym("=="), sym("timeout_ns"), -1n],
            [sym("ret"), [sym("sys"), sym("futex"), sym("addr"), 128n, sym("expected"), 0n, 0n, 0n]],
            [
              sym("let*"),
              [[sym("ts"), sym("ptr"), [sym("alloca"), 16n]]],
              [sym("store"), sym("i64"), sym("ts"), 0n, [sym("sdiv"), sym("timeout_ns"), 1000000000n]],
              [sym("store"), sym("i64"), sym("ts"), 8n, [sym("srem"), sym("timeout_ns"), 1000000000n]],
              [
                sym("ret"),
                [sym("sys"), sym("futex"), sym("addr"), 128n, sym("expected"), [sym("ptr->i64"), sym("ts")], 0n, 0n]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_futex_wake",
      [[sym("addr"), sym("i64")], [sym("count"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("idx"), sym("i64"), [sym("and"), [sym("shr"), sym("addr"), 3n], 63n]],
              [
                sym("b"),
                sym("i64"),
                [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], [sym("shl"), sym("idx"), 7n]]
              ],
              [
                sym("rc_lk"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_mutex_lock", 0n, sym("b")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("rc_lk"), 0n],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc_lk")]]]
            ],
            [
              sym("let"),
              [
                [
                  sym("rc_w"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [sym("call-ext-raw"), "pthread_cond_broadcast", 0n, [sym("+"), sym("b"), 64n]]
                    ]
                  ]
                ]
              ],
              [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0n, sym("b")],
              [sym("if"), [sym("=="), sym("rc_w"), 0n], [sym("ret"), 0n]],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc_w")]]]
            ]
          ]
        ],
        [
          sym("portable"),
          [sym("ret"), [sym("sys"), sym("futex"), sym("addr"), 129n, sym("count"), 0n, 0n, 0n]]
        ]
      ]
    ]
  ];
}

/** Translate socket address buffers between the PAL and Darwin layouts. */
// local
function xaAirRtPalSyncNetSockaddr(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_sockaddr_to_darwin",
      [[sym("src"), sym("i64")], [sym("slen"), sym("i64")], [sym("dst"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("src"), 0n], [sym("<"), sym("slen"), 2n], [sym(">"), sym("slen"), 128n]],
        [sym("ret"), sym("src")]
      ],
      [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("src")], sym("slen")],
      [
        sym("let"),
        [
          [
            sym("b0"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dst")], 0n]]
          ],
          [
            sym("b1"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("dst")], 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("b1"), 0n],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("b0"), 1n], [sym("=="), sym("b0"), 2n]],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("dst")],
                0n,
                [
                  sym("trunc"),
                  sym("i8"),
                  [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("b0"), 1n], [sym(">"), sym("slen"), 106n]],
                    106n,
                    sym("slen")
                  ]
                ]
              ],
              [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dst")], 1n, [sym("trunc"), sym("i8"), sym("b0")]]
            ],
            [
              sym("if"),
              [sym("=="), sym("b0"), 10n],
              [
                sym("progn"),
                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dst")], 0n, [sym("trunc"), sym("i8"), sym("slen")]],
                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dst")], 1n, [sym("trunc"), sym("i8"), 30n]]
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), sym("dst")]
    ],
    [
      sym("routine"),
      "rt_pal_sun_path_too_long",
      [[sym("sa"), sym("i64")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("or"), [sym("=="), sym("sa"), 0n], [sym("<"), sym("slen"), 3n]], [sym("ret"), 0n]],
      [
        sym("if"),
        [
          sym("!="),
          [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa")], 0n]],
          1n
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [[sym("n"), sym("i64"), 0n], [sym("lim"), sym("i64"), [sym("-"), sym("slen"), 2n]]],
        [
          sym("while"),
          [sym("<"), sym("n"), sym("lim")],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("zext"),
                sym("i64"),
                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sa"), 2n]], sym("n")]
              ],
              0n
            ],
            [sym("break")]
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
        ],
        [sym("ret"), [sym("if"), [sym(">"), sym("n"), 103n], 1n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sockaddr_len_darwin",
      [[sym("sa"), sym("i64")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("sa"), 0n], [sym("<"), sym("slen"), 2n]],
        [sym("ret"), sym("slen")]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [
            sym("=="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 1n]],
            1n
          ],
          [sym(">"), sym("slen"), 106n]
        ],
        [sym("ret"), 106n]
      ],
      [sym("ret"), sym("slen")]
    ],
    [
      sym("routine"),
      "rt_pal_sockaddr_from_darwin",
      [[sym("addr"), sym("i64")], [sym("addrlen_ptr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("addr"), 0n], [sym("ret")]],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("addrlen_ptr"), 0n],
          [
            sym("<"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("addrlen_ptr")], 0n]],
            2n
          ]
        ],
        [sym("ret")]
      ],
      [
        sym("let"),
        [
          [
            sym("fam"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("addr")], 1n]]
          ]
        ],
        [sym("if"), [sym("=="), sym("fam"), 30n], [sym("set!"), sym("fam"), 10n]],
        [
          sym("store"),
          sym("i16"),
          [sym("i64->ptr"), sym("addr")],
          0n,
          [sym("trunc"), sym("i16"), sym("fam")]
        ]
      ],
      [sym("ret")]
    ]
  ];
}

/** Provide socket creation and connection setup on each native ABI. */
// local
function xaAirRtPalSyncNetConnections(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_socket",
      [[sym("domain"), sym("i64")], [sym("stype"), sym("i64")], [sym("proto"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("ddom"), sym("i64"), [sym("if"), [sym("=="), sym("domain"), 10n], 30n, sym("domain")]],
              [sym("base_ty"), sym("i64"), [sym("and"), sym("stype"), 255n]],
              [sym("want_nb"), sym("b1"), [sym("!="), [sym("and"), sym("stype"), 2048n], 0n]],
              [sym("want_ce"), sym("b1"), [sym("!="), [sym("and"), sym("stype"), 524288n], 0n]],
              [
                sym("fd"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "socket", 0n, sym("ddom"), sym("base_ty"), sym("proto")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("fd"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("let"),
              [[sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
              [sym("call-ext-raw-void"), "setsockopt", 0n, sym("fd"), 65535n, 4130n, sym("one_i"), 4n]
            ],
            [sym("if"), sym("want_ce"), [sym("call-void"), "rt_pal_fcntl_cloexec", sym("fd")]],
            [sym("if"), sym("want_nb"), [sym("call-void"), "rt_pal_fcntl_nonblock", sym("fd"), 1n]],
            [sym("ret"), sym("fd")]
          ]
        ],
        [
          sym("portable"),
          [sym("ret"), [sym("sys"), sym("socket"), sym("domain"), sym("stype"), sym("proto")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_bind",
      [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_pal_sun_path_too_long", sym("addr"), sym("addrlen")], 0n],
            [sym("ret"), -36n]
          ],
          [
            sym("let*"),
            [
              [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]],
              [
                sym("p"),
                sym("i64"),
                [sym("call"), "rt_pal_sockaddr_to_darwin", sym("addr"), sym("addrlen"), sym("sa_i")]
              ],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [
                      sym("call-ext-raw"),
                      "bind",
                      0n,
                      sym("fd"),
                      sym("p"),
                      [sym("call"), "rt_pal_sockaddr_len_darwin", sym("p"), sym("addrlen")]
                    ]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("bind"), sym("fd"), sym("addr"), sym("addrlen")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_listen",
      [[sym("fd"), sym("i64")], [sym("backlog"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "listen", 0n, sym("fd"), sym("backlog")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("listen"), sym("fd"), sym("backlog")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_accept",
      [
        [sym("fd"), sym("i64")],
        [sym("addr"), sym("i64")],
        [sym("addrlen_ptr"), sym("i64")],
        [sym("flags"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("cfd"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "accept", 0n, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("cfd"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
            [sym("call-void"), "rt_pal_fcntl_cloexec", sym("cfd")],
            [
              sym("call-void"),
              "rt_pal_fcntl_nonblock",
              sym("cfd"),
              [sym("if"), [sym("!="), [sym("and"), sym("flags"), 2048n], 0n], 1n, 0n]
            ],
            [sym("ret"), sym("cfd")]
          ]
        ],
        [
          sym("portable"),
          [sym("ret"), [sym("sys"), sym("accept4"), sym("fd"), sym("addr"), sym("addrlen_ptr"), sym("flags")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_connect",
      [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_pal_sun_path_too_long", sym("addr"), sym("addrlen")], 0n],
            [sym("ret"), -36n]
          ],
          [
            sym("let*"),
            [
              [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]],
              [
                sym("p"),
                sym("i64"),
                [sym("call"), "rt_pal_sockaddr_to_darwin", sym("addr"), sym("addrlen"), sym("sa_i")]
              ],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [
                      sym("call-ext-raw"),
                      "connect",
                      0n,
                      sym("fd"),
                      sym("p"),
                      [sym("call"), "rt_pal_sockaddr_len_darwin", sym("p"), sym("addrlen")]
                    ]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("portable"),
          [sym("ret"), [sym("sys"), sym("connect"), sym("fd"), sym("addr"), sym("addrlen")]]
        ]
      ]
    ]
  ];
}

/** Provide socket message I/O and map Darwin socket option numbers. */
// local
function xaAirRtPalSyncNetMessages(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_sendto",
      [
        [sym("fd"), sym("i64")],
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("flags"), sym("i64")],
        [sym("addr"), sym("i64")],
        [sym("addrlen"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_pal_sun_path_too_long", sym("addr"), sym("addrlen")], 0n],
            [sym("ret"), -36n]
          ],
          [
            sym("let*"),
            [
              [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]],
              [
                sym("p"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("addr"), 0n],
                  [sym("call"), "rt_pal_sockaddr_to_darwin", sym("addr"), sym("addrlen"), sym("sa_i")],
                  0n
                ]
              ],
              [sym("dfl0"), sym("i64"), [sym("and"), sym("flags"), -16449n]],
              [
                sym("dfl"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("flags"), 64n], 0n],
                  [sym("or"), sym("dfl0"), 128n],
                  sym("dfl0")
                ]
              ],
              [
                sym("dlen"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("p"), 0n],
                  [sym("call"), "rt_pal_sockaddr_len_darwin", sym("p"), sym("addrlen")],
                  0n
                ]
              ],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("call-ext-raw"),
                  "sendto",
                  0n,
                  sym("fd"),
                  sym("buf"),
                  sym("n"),
                  sym("dfl"),
                  sym("p"),
                  sym("dlen")
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("rc")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("ret"),
            [
              sym("sys"),
              sym("sendto"),
              sym("fd"),
              sym("buf"),
              sym("n"),
              sym("flags"),
              sym("addr"),
              sym("addrlen")
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sendmsg",
      [[sym("fd"), sym("i64")], [sym("mh"), sym("i64")], [sym("flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("dfl0"), sym("i64"), [sym("and"), sym("flags"), -16449n]],
              [
                sym("dfl"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("flags"), 64n], 0n],
                  [sym("or"), sym("dfl0"), 128n],
                  sym("dfl0")
                ]
              ],
              [sym("rc"), sym("i64"), [sym("call-ext-raw"), "sendmsg", 0n, sym("fd"), sym("mh"), sym("dfl")]]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("rc")]
          ]
        ],
        [sym("portable"), [sym("ret"), -38n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_recvfrom",
      [
        [sym("fd"), sym("i64")],
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("flags"), sym("i64")],
        [sym("addr"), sym("i64")],
        [sym("addrlen_ptr"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("dfl0"), sym("i64"), [sym("and"), sym("flags"), -65n]],
              [
                sym("dfl"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("flags"), 64n], 0n],
                  [sym("or"), sym("dfl0"), 128n],
                  sym("dfl0")
                ]
              ],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("call-ext-raw"),
                  "recvfrom",
                  0n,
                  sym("fd"),
                  sym("buf"),
                  sym("n"),
                  sym("dfl"),
                  sym("addr"),
                  sym("addrlen_ptr")
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
            [sym("ret"), sym("rc")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("ret"),
            [
              sym("sys"),
              sym("recvfrom"),
              sym("fd"),
              sym("buf"),
              sym("n"),
              sym("flags"),
              sym("addr"),
              sym("addrlen_ptr")
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_darwin_so_opt",
      [[sym("optname"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("optname"), 1n], [sym("ret"), 1n]],
      [sym("if"), [sym("=="), sym("optname"), 2n], [sym("ret"), 4n]],
      [sym("if"), [sym("=="), sym("optname"), 3n], [sym("ret"), 4104n]],
      [sym("if"), [sym("=="), sym("optname"), 4n], [sym("ret"), 4103n]],
      [sym("if"), [sym("=="), sym("optname"), 5n], [sym("ret"), 16n]],
      [sym("if"), [sym("=="), sym("optname"), 6n], [sym("ret"), 32n]],
      [sym("if"), [sym("=="), sym("optname"), 7n], [sym("ret"), 4097n]],
      [sym("if"), [sym("=="), sym("optname"), 8n], [sym("ret"), 4098n]],
      [sym("if"), [sym("=="), sym("optname"), 9n], [sym("ret"), 8n]],
      [sym("if"), [sym("=="), sym("optname"), 10n], [sym("ret"), 256n]],
      [sym("if"), [sym("=="), sym("optname"), 13n], [sym("ret"), 4224n]],
      [sym("if"), [sym("=="), sym("optname"), 15n], [sym("ret"), 512n]],
      [sym("if"), [sym("=="), sym("optname"), 18n], [sym("ret"), 4100n]],
      [sym("if"), [sym("=="), sym("optname"), 19n], [sym("ret"), 4099n]],
      [sym("if"), [sym("=="), sym("optname"), 20n], [sym("ret"), 4102n]],
      [sym("if"), [sym("=="), sym("optname"), 21n], [sym("ret"), 4101n]],
      [sym("ret"), -1n]
    ]
  ];
}

/** Provide socket option access, name queries, shutdown, and polling. */
// local
function xaAirRtPalSyncNetOptionsAndPoll(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_setsockopt",
      [
        [sym("fd"), sym("i64")],
        [sym("level"), sym("i64")],
        [sym("optname"), sym("i64")],
        [sym("optval"), sym("i64")],
        [sym("optlen"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [sym("dlvl"), sym("i64"), [sym("if"), [sym("=="), sym("level"), 1n], 65535n, sym("level")]],
              [
                sym("dopt"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("level"), 1n],
                  [sym("call"), "rt_pal_darwin_so_opt", sym("optname")],
                  sym("optname")
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("dopt"), 0n], [sym("ret"), -92n]],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("level"), 41n], [sym("=="), sym("optname"), 26n]],
              [sym("set!"), sym("dopt"), 27n]
            ],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [
                        sym("call-ext-raw"),
                        "setsockopt",
                        0n,
                        sym("fd"),
                        sym("dlvl"),
                        sym("dopt"),
                        sym("optval"),
                        sym("optlen")
                      ]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("ret"),
            [
              sym("sys"),
              sym("setsockopt"),
              sym("fd"),
              sym("level"),
              sym("optname"),
              sym("optval"),
              sym("optlen")
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_getsockopt",
      [
        [sym("fd"), sym("i64")],
        [sym("level"), sym("i64")],
        [sym("optname"), sym("i64")],
        [sym("optval"), sym("i64")],
        [sym("optlen_ptr"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [sym("dlvl"), sym("i64"), [sym("if"), [sym("=="), sym("level"), 1n], 65535n, sym("level")]],
              [
                sym("dopt"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("level"), 1n],
                  [sym("call"), "rt_pal_darwin_so_opt", sym("optname")],
                  sym("optname")
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("dopt"), 0n], [sym("ret"), -92n]],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("level"), 41n], [sym("=="), sym("optname"), 26n]],
              [sym("set!"), sym("dopt"), 27n]
            ],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [
                        sym("call-ext-raw"),
                        "getsockopt",
                        0n,
                        sym("fd"),
                        sym("dlvl"),
                        sym("dopt"),
                        sym("optval"),
                        sym("optlen_ptr")
                      ]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("ret"),
            [
              sym("sys"),
              sym("getsockopt"),
              sym("fd"),
              sym("level"),
              sym("optname"),
              sym("optval"),
              sym("optlen_ptr")
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_getsockname",
      [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen_ptr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), -38n]],
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "getsockname", 0n, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "getsockname", 0n, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_getpeername",
      [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen_ptr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), -38n]],
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "getpeername", 0n, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("call-void"), "rt_pal_sockaddr_from_darwin", sym("addr"), sym("addrlen_ptr")],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "getpeername", 0n, sym("fd"), sym("addr"), sym("addrlen_ptr")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_shutdown",
      [[sym("fd"), sym("i64")], [sym("how"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "shutdown", 0n, sym("fd"), sym("how")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("shutdown"), sym("fd"), sym("how")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_poll",
      [[sym("fds"), sym("i64")], [sym("nfds"), sym("i64")], [sym("timeout_ms"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "poll", 0n, sym("fds"), sym("nfds"), sym("timeout_ms")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("rc")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("if"),
            [sym("<"), sym("timeout_ms"), 0n],
            [sym("ret"), [sym("sys"), sym("ppoll"), sym("fds"), sym("nfds"), 0n, 0n, 8n]],
            [
              sym("let"),
              [[sym("ts"), sym("ptr"), [sym("alloca"), 16n]]],
              [sym("store"), sym("i64"), sym("ts"), 0n, [sym("sdiv"), sym("timeout_ms"), 1000n]],
              [
                sym("store"),
                sym("i64"),
                sym("ts"),
                8n,
                [sym("*"), [sym("srem"), sym("timeout_ms"), 1000n], 1000000n]
              ],
              [
                sym("ret"),
                [sym("sys"), sym("ppoll"), sym("fds"), sym("nfds"), [sym("ptr->i64"), sym("ts")], 0n, 8n]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Return PAL threading, stack bounds, Darwin 64-bucket futex parking table, and socket routines. */
export function xaAirRtPalSyncNetRoutines(): unknown {
  const __th_1 = xaAirRtPalSyncNetOptionsAndPoll();
  const __th_2 = xaAppendFast(xaAirRtPalSyncNetMessages(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtPalSyncNetConnections(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtPalSyncNetSockaddr(), __th_3);
  const __th_5 = xaAppendFast(xaAirRtPalSyncNetFutex(), __th_4);
  const __th_6 = xaAppendFast(xaAirRtPalSyncNetStackAndYield(), __th_5);
  const __th_7 = xaAppendFast(xaAirRtPalSyncNetAuxv(), __th_6);
  const __th_8 = xaAppendFast(xaAirRtPalSyncNetSpawnTc(), __th_7);
  const __th_9 = xaAppendFast(xaAirRtPalSyncNetTrampoline(), __th_8);
  return xaAppendFast(xaAirRtPalSyncNetThreads(), __th_9);
}

/** Emit the cold stock Linux ELF64 vDSO resolver. Other targets never call these helpers. */
// local
function xaAirRtPalVdsoResolver(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_vdso_ehdr",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("p"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("p"), 0n], [sym("ret"), 0n]],
        [
          sym("while"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n], 0n],
          [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]]
        ],
        [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), 64n],
            [
              sym("let"),
              [[sym("tag"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]]],
              [sym("if"), [sym("=="), sym("tag"), 0n], [sym("ret"), 0n]],
              [
                sym("if"),
                [sym("=="), sym("tag"), 33n],
                [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
            [sym("set!"), sym("p"), [sym("+"), sym("p"), 16n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_vdso_copy",
      [[sym("dst"), sym("i64")], [sym("src"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("fds"), sym("ptr"), [sym("alloca"), 8n]]],
        [
          sym("if"),
          [sym("!="), [sym("sys"), sym("pipe2"), [sym("ptr->i64"), sym("fds")], 524288n], 0n],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [sym("rd"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fds"), 0n]]],
            [sym("wr"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fds"), 4n]]],
            [sym("got"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), [sym("sys"), sym("write"), sym("wr"), sym("src"), sym("n")], sym("n")],
            [sym("set!"), sym("got"), [sym("sys"), sym("read"), sym("rd"), sym("dst"), sym("n")]]
          ],
          [sym("sys-void"), sym("close"), sym("wr")],
          [sym("sys-void"), sym("close"), sym("rd")],
          [sym("ret"), [sym("if"), [sym("=="), sym("got"), sym("n")], 1n, 0n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_vdso_symbol",
      [
        [sym("page"), sym("i64")],
        [sym("dyn"), sym("i64")],
        [sym("dynsz"), sym("i64")],
        [sym("loadva"), sym("i64")],
        [sym("filesz"), sym("i64")]
      ],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("hash"), sym("i64"), -1n],
          [sym("symtab"), sym("i64"), -1n],
          [sym("strtab"), sym("i64"), -1n],
          [sym("strsz"), sym("i64"), 0n],
          [sym("syment"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n],
          [sym("limit"), sym("i64"), [sym("if"), [sym("<"), sym("filesz"), 4096n], sym("filesz"), 4096n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("dynsz")],
          [
            sym("let*"),
            [
              [
                sym("ent"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("page"), sym("dyn")], sym("i")]]
              ],
              [sym("tag"), sym("i64"), [sym("load"), sym("i64"), sym("ent"), 0n]],
              [sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("ent"), 8n]],
              [
                sym("off"),
                sym("i64"),
                [sym("if"), [sym("u>="), sym("v"), sym("loadva")], [sym("-"), sym("v"), sym("loadva")], -1n]
              ]
            ],
            [sym("if"), [sym("=="), sym("tag"), 0n], [sym("break")]],
            [sym("if"), [sym("=="), sym("tag"), 4n], [sym("set!"), sym("hash"), sym("off")]],
            [sym("if"), [sym("=="), sym("tag"), 5n], [sym("set!"), sym("strtab"), sym("off")]],
            [sym("if"), [sym("=="), sym("tag"), 6n], [sym("set!"), sym("symtab"), sym("off")]],
            [sym("if"), [sym("=="), sym("tag"), 10n], [sym("set!"), sym("strsz"), sym("v")]],
            [sym("if"), [sym("=="), sym("tag"), 11n], [sym("set!"), sym("syment"), sym("v")]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 16n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("i"), sym("dynsz")],
            [sym("!="), sym("syment"), 24n],
            [sym("<"), sym("hash"), 0n],
            [sym(">"), sym("hash"), [sym("-"), sym("limit"), 8n]],
            [sym("<"), sym("symtab"), 0n],
            [sym(">"), sym("symtab"), sym("limit")],
            [sym("<"), sym("strtab"), 0n],
            [sym(">"), sym("strtab"), sym("limit")],
            [sym("<="), sym("strsz"), 0n],
            [sym(">"), sym("strsz"), [sym("-"), sym("limit"), sym("strtab")]]
          ],
          [sym("ret"), 0n, 0n]
        ],
        [
          sym("let*"),
          [
            [sym("h"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("page"), sym("hash")]]],
            [sym("buckets"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("h"), 0n]]],
            [sym("n"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("h"), 4n]]],
            [sym("arm"), sym("i64"), [sym("arch-id")]],
            [
              sym("name"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("arm"), 1n],
                [sym("val->i64"), [sym("data"), "rt_d_vdso_clock_a64"]],
                [sym("val->i64"), [sym("data"), "rt_d_vdso_clock_x64"]]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<="), sym("buckets"), 0n],
              [sym("<="), sym("n"), 1n],
              [
                sym(">"),
                [sym("*"), [sym("+"), sym("buckets"), sym("n")], 4n],
                [sym("-"), [sym("-"), sym("limit"), sym("hash")], 8n]
              ],
              [sym(">"), [sym("*"), sym("n"), 24n], [sym("-"), sym("limit"), sym("symtab")]]
            ],
            [sym("ret"), 0n, 0n]
          ],
          [sym("set!"), sym("i"), 1n],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [
                  sym("s"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), [sym("+"), sym("page"), sym("symtab")], [sym("*"), sym("i"), 24n]]]
                ],
                [sym("noff"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("s"), 0n]]],
                [sym("info"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("s"), 4n]]],
                [sym("shndx"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("s"), 6n]]],
                [sym("va"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 8n]],
                [sym("sz"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 16n]],
                [
                  sym("off"),
                  sym("i64"),
                  [sym("if"), [sym("u>="), sym("va"), sym("loadva")], [sym("-"), sym("va"), sym("loadva")], -1n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("or"), [sym("=="), sym("info"), 18n], [sym("=="), sym("info"), 34n]],
                  [sym(">"), sym("shndx"), 0n],
                  [sym("<"), sym("shndx"), 65280n],
                  [sym(">"), sym("off"), 0n],
                  [sym("<"), sym("off"), sym("filesz")],
                  [sym(">"), sym("sz"), 0n],
                  [sym("<="), sym("sz"), [sym("-"), sym("filesz"), sym("off")]],
                  [sym("or"), [sym("=="), sym("arm"), 0n], [sym("=="), [sym("and"), sym("off"), 3n], 0n]],
                  [sym("<"), sym("noff"), sym("strsz")]
                ],
                [
                  sym("let"),
                  [
                    [sym("ns"), sym("i64"), [sym("+"), [sym("+"), sym("page"), sym("strtab")], sym("noff")]],
                    [sym("j"), sym("i64"), 0n]
                  ],
                  [
                    sym("while"),
                    [sym("and"), [sym("<"), sym("j"), [sym("-"), sym("strsz"), sym("noff")]], [sym("<"), sym("j"), 24n]],
                    [
                      sym("let"),
                      [
                        [
                          sym("a"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ns")], sym("j")]]
                        ],
                        [
                          sym("b"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name")], sym("j")]]
                        ]
                      ],
                      [sym("if"), [sym("!="), sym("a"), sym("b")], [sym("break")]],
                      [sym("if"), [sym("=="), sym("a"), 0n], [sym("ret"), sym("off"), sym("sz")]]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret"), 0n, 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_vdso_lookup",
      [[sym("base"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<="), sym("base"), 0n],
          [sym(">"), sym("base"), 9223372036854710272n],
          [sym("!="), [sym("and"), sym("base"), 4095n], 0n]
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("let*"),
        [
          [sym("bp"), sym("ptr"), [sym("alloca"), 4096n]],
          [sym("page"), sym("i64"), [sym("ptr->i64"), sym("bp")]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_pal_vdso_copy", sym("page"), sym("base"), 4096n], 0n],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]], 1179403647n],
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 4n]], 258n],
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 6n]], 1n],
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 16n]], 3n],
            [
              sym("!="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 18n]],
              [sym("if"), [sym("=="), [sym("arch-id")], 1n], 183n, 62n]
            ],
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 20n]], 1n],
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 52n]], 64n],
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 54n]], 56n]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [sym("phoff"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 32n]],
            [sym("n"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 56n]]],
            [sym("loadva"), sym("i64"), 0n],
            [sym("filesz"), sym("i64"), 0n],
            [sym("dyn"), sym("i64"), -1n],
            [sym("dynva"), sym("i64"), 0n],
            [sym("dynsz"), sym("i64"), 0n],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("phoff"), 64n],
              [sym("<="), sym("n"), 0n],
              [sym(">"), sym("phoff"), [sym("-"), 4096n, [sym("*"), sym("n"), 56n]]]
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [
                  sym("p"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), [sym("+"), sym("page"), sym("phoff")], [sym("*"), sym("i"), 56n]]]
                ],
                [sym("tag"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 0n]]],
                [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 8n]],
                [sym("va"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 16n]],
                [sym("sz"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 32n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("tag"), 1n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("!="), sym("filesz"), 0n],
                      [sym("!="), sym("off"), 0n],
                      [sym("<"), sym("va"), 0n],
                      [sym("<"), sym("sz"), [sym("+"), sym("phoff"), [sym("*"), sym("n"), 56n]]],
                      [sym(">"), sym("sz"), 65536n],
                      [sym("<"), [sym("load"), sym("i64"), sym("p"), 40n], sym("sz")],
                      [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 4n]], 5n]
                    ],
                    [sym("ret"), 0n]
                  ],
                  [sym("set!"), sym("loadva"), sym("va")],
                  [sym("set!"), sym("filesz"), sym("sz")]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("tag"), 2n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("!="), sym("dyn"), -1n],
                      [sym("<"), sym("off"), 64n],
                      [sym("<="), sym("sz"), 0n],
                      [sym("!="), [sym("and"), sym("sz"), 15n], 0n]
                    ],
                    [sym("ret"), 0n]
                  ],
                  [sym("set!"), sym("dyn"), sym("off")],
                  [sym("set!"), sym("dynva"), sym("va")],
                  [sym("set!"), sym("dynsz"), sym("sz")]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("let"),
            [[sym("limit"), sym("i64"), [sym("if"), [sym("<"), sym("filesz"), 4096n], sym("filesz"), 4096n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("dyn"), 0n],
                [sym(">"), sym("dyn"), sym("limit")],
                [sym("u<"), sym("dynva"), sym("loadva")],
                [sym("!="), [sym("-"), sym("dynva"), sym("loadva")], sym("dyn")],
                [sym(">"), sym("dynsz"), [sym("-"), sym("limit"), sym("dyn")]]
              ],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("let-mv"),
            [[sym("off"), sym("i64")], [sym("size"), sym("i64")]],
            [
              sym("call"),
              "rt_pal_vdso_symbol",
              sym("page"),
              sym("dyn"),
              sym("dynsz"),
              sym("loadva"),
              sym("filesz")
            ],
            [sym("if"), [sym("=="), sym("off"), 0n], [sym("ret"), 0n]],
            [
              sym("let"),
              [
                [
                  sym("p"),
                  sym("i64"),
                  [sym("if"), [sym("<"), sym("off"), 4096n], 4096n, [sym("and"), sym("off"), -4096n]]
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("p"), [sym("+"), sym("off"), sym("size")]],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("call"), "rt_pal_vdso_copy", sym("page"), [sym("+"), sym("base"), sym("p")], 1n],
                    0n
                  ],
                  [sym("ret"), 0n]
                ],
                [sym("set!"), sym("p"), [sym("+"), sym("p"), 4096n]]
              ]
            ],
            [sym("ret"), [sym("+"), sym("base"), sym("off")]]
          ]
        ]
      ]
    ]
  ];
}

/** Emit stock clock dispatch and its compiler-visible builtin overrides. Keep all other targets on their old paths. */
// local
function xaAirRtPalVdsoClock(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_vdso_probe",
      [[sym("entry"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("ret"), 0n]],
      [
        sym("let-mv"),
        [[sym("old"), sym("i64")], [sym("won"), sym("b1")]],
        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("entry")], 0n, 0n, -1n],
        [sym("if"), [sym("not"), sym("won")], [sym("ret"), sym("old")]],
        [
          sym("let"),
          [[sym("fn"), sym("i64"), [sym("call"), "rt_pal_vdso_lookup", [sym("call"), "rt_pal_vdso_ehdr"]]]],
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), sym("entry")],
            0n,
            [sym("if"), [sym("=="), sym("fn"), 0n], -2n, sym("fn")]
          ],
          [sym("ret"), sym("fn")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_vdso_gettime",
      [[sym("clk"), sym("i64")], [sym("ts_i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("static"), [sym("tailcall"), "rt_pal_vdso_gettime_raw", sym("clk"), sym("ts_i")]],
        [
          sym("linux-glibc"),
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("sext"),
                sym("i64"),
                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "clock_gettime", 0n, sym("clk"), sym("ts_i")]]
              ],
              0n
            ],
            [sym("ret"), 0n]
          ],
          [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]
        ],
        [sym("linux"), [sym("tailcall"), "rt_pal_vdso_gettime_raw", sym("clk"), sym("ts_i")]],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_vdso_gettime_raw",
      [[sym("clk"), sym("i64")], [sym("ts_i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("linux"),
          [
            sym("let*"),
            [
              [sym("clo"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_vdso_clock_clo"]]],
              [sym("entry"), sym("i64"), [sym("+"), sym("clo"), 8n]],
              [sym("fn"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("entry")], 0n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("fn"), 0n],
              [sym("set!"), sym("fn"), [sym("call"), "rt_pal_vdso_probe", sym("entry")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">"), sym("fn"), 0n],
                [
                  sym("=="),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [
                        sym("val->i64"),
                        [
                          sym("call-clo"),
                          [sym("i64->val"), [sym("or"), sym("clo"), 4n]],
                          [sym("i64->val"), sym("clk")],
                          [sym("i64->val"), sym("ts_i")]
                        ]
                      ]
                    ]
                  ],
                  0n
                ]
              ],
              [sym("ret"), 0n]
            ],
            [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]]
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
        sym("let"),
        [[sym("tot"), sym("i64"), 0n]],
        [
          sym("impl"),
          [sym("apple"), [sym("set!"), sym("tot"), [sym("call"), "rt_pal_clock_ns"]]],
          [
            sym("linux"),
            [
              sym("let"),
              [[sym("ts-i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_pal_vdso_gettime", 1n, sym("ts-i")], 0n],
                [sym("ret"), [sym("fix-word"), 0n]]
              ],
              [
                sym("let"),
                [
                  [sym("sec"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 0n]],
                  [sym("ns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 8n]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u>"), sym("sec"), 9223372036n],
                    [sym("u>="), sym("ns"), 1000000000n],
                    [sym("and"), [sym("=="), sym("sec"), 9223372036n], [sym(">"), sym("ns"), 854775807n]]
                  ],
                  [sym("ret"), [sym("fix-word"), 0n]]
                ],
                [sym("set!"), sym("tot"), [sym("+"), [sym("*"), sym("sec"), 1000000000n], sym("ns")]]
              ]
            ]
          ],
          [
            sym("portable"),
            [
              sym("let*"),
              [
                [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
                [sym("rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 1n, [sym("ptr->i64"), sym("ts")]]]
              ],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("fix-word"), 0n]]],
              [
                sym("set!"),
                sym("tot"),
                [
                  sym("+"),
                  [sym("*"), [sym("load"), sym("i64"), sym("ts"), 0n], 1000000000n],
                  [sym("load"), sym("i64"), sym("ts"), 8n]
                ]
              ]
            ]
          ]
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
        [[sym("ts-i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 8n, 0n],
        [
          sym("if"),
          [sym("<"), [sym("call"), "rt_pal_vdso_gettime", 0n, sym("ts-i")], 0n],
          [sym("ret"), [sym("fix-word"), -8n]]
        ],
        [
          sym("let"),
          [[sym("sec"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ts-i")], 0n]]],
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
  ];
}

/** Bridge Linux memory, open, RNG, clock, and futex calls to native APIs. */
// local
function xaAirRtPalCompatMemoryAndTime(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_sys_mmap",
      [
        [sym("addr"), sym("i64")],
        [sym("sz"), sym("i64")],
        [sym("prot"), sym("i64")],
        [sym("flags"), sym("i64")],
        [sym("fd"), sym("i64")],
        [sym("off"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("dfl"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("flags"), 1n], 0n], 1n, 2n]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("flags"), 16n], 0n],
              [sym("set!"), sym("dfl"), [sym("or"), sym("dfl"), 16n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("flags"), 32n], 0n],
              [sym("set!"), sym("dfl"), [sym("or"), sym("dfl"), 4096n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("m"),
                  sym("i64"),
                  [
                    sym("call-ext-raw"),
                    "mmap",
                    0n,
                    sym("addr"),
                    sym("sz"),
                    sym("prot"),
                    sym("dfl"),
                    sym("fd"),
                    sym("off")
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("m"), -1n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [sym("ret"), sym("m")]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("ret"),
            [sym("sys"), sym("mmap"), sym("addr"), sym("sz"), sym("prot"), sym("flags"), sym("fd"), sym("off")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_openat",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("lfl"), sym("i64")],
        [sym("mode"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("pfl"), sym("i64"), [sym("and"), sym("lfl"), 3n]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("lfl"), 64n], 0n],
              [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 4n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("lfl"), 128n], 0n],
              [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 512n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("lfl"), 512n], 0n],
              [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 8n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("lfl"), 1024n], 0n],
              [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 16n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("lfl"), 2048n], 0n],
              [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 32n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("lfl"), 524288n], 0n],
              [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 64n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("lfl"), 32768n], 0n],
              [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 128n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("lfl"), 16384n], 0n],
              [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 256n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("lfl"), 256n], 0n],
              [sym("set!"), sym("pfl"), [sym("or"), sym("pfl"), 1024n]]
            ],
            [
              sym("let*"),
              [
                [sym("dfd"), sym("i64"), [sym("if"), [sym("=="), sym("dirfd"), -100n], -2n, sym("dirfd")]],
                [sym("os_fl"), sym("i64"), [sym("call"), "rt_pal_map_open_flags", sym("pfl")]],
                [
                  sym("fd"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [sym("call-ext-raw"), "openat", 3n, sym("dfd"), sym("path"), sym("os_fl"), sym("mode")]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("fd"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [sym("ret"), sym("fd")]
            ]
          ]
        ],
        [
          sym("portable"),
          [sym("ret"), [sym("sys"), sym("openat"), sym("dirfd"), sym("path"), sym("lfl"), sym("mode")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_getrandom",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_pal_getrandom", sym("buf"), sym("n")]
    ],
    [
      sym("routine"),
      "rt_pal_sys_clock_gettime",
      [[sym("clk"), sym("i64")], [sym("ts_i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("dclk"), sym("i64"), [sym("if"), [sym("=="), sym("clk"), 1n], 6n, sym("clk")]],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "clock_gettime", 0n, sym("dclk"), sym("ts_i")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("clock_gettime"), sym("clk"), sym("ts_i")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_nanosleep",
      [[sym("req"), sym("i64")], [sym("rem"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "nanosleep", 0n, sym("req"), sym("rem")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("nanosleep"), sym("req"), sym("rem")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_futex",
      [
        [sym("addr"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("val"), sym("i64")],
        [sym("ts_i"), sym("i64")],
        [sym("u2"), sym("i64")],
        [sym("v3"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cmd"), sym("i64"), [sym("and"), sym("op"), 127n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("cmd"), 0n], [sym("=="), sym("cmd"), 9n]],
          [
            sym("if"),
            [sym("=="), sym("ts_i"), 0n],
            [sym("tailcall"), "rt_pal_futex_wait", sym("addr"), sym("val"), -1n],
            [
              sym("let*"),
              [
                [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]],
                [sym("sec"), sym("i64"), [sym("load"), sym("i64"), sym("tp"), 0n]],
                [sym("nsec"), sym("i64"), [sym("load"), sym("i64"), sym("tp"), 8n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("sec"), 0n],
                  [sym("<"), sym("nsec"), 0n],
                  [sym(">="), sym("nsec"), 1000000000n]
                ],
                [sym("ret"), -22n]
              ],
              [
                sym("let"),
                [
                  [
                    sym("ns"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym(">"), sym("sec"), 9223372036n],
                        [sym("and"), [sym("=="), sym("sec"), 9223372036n], [sym(">"), sym("nsec"), 854775807n]]
                      ],
                      9223372036854775807n,
                      [sym("+"), [sym("*"), sym("sec"), 1000000000n], sym("nsec")]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("cmd"), 9n],
                  [
                    sym("let*"),
                    [
                      [sym("now_ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
                      [
                        sym("crc"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_pal_sys_clock_gettime",
                          [sym("if"), [sym("!="), [sym("and"), sym("op"), 256n], 0n], 0n, 1n],
                          sym("now_ts")
                        ]
                      ]
                    ],
                    [sym("if"), [sym("<"), sym("crc"), 0n], [sym("ret"), sym("crc")]],
                    [
                      sym("let"),
                      [
                        [
                          sym("now"),
                          sym("i64"),
                          [
                            sym("+"),
                            [sym("*"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("now_ts")], 0n], 1000000000n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("now_ts")], 8n]
                          ]
                        ]
                      ],
                      [
                        sym("set!"),
                        sym("ns"),
                        [sym("if"), [sym(">"), sym("ns"), sym("now")], [sym("-"), sym("ns"), sym("now")], 0n]
                      ]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_pal_futex_wait", sym("addr"), sym("val"), sym("ns")]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("cmd"), 1n], [sym("=="), sym("cmd"), 10n]],
          [sym("tailcall"), "rt_pal_futex_wake", sym("addr"), sym("val")]
        ],
        [sym("ret"), -38n]
      ]
    ]
  ];
}

/** Bridge legacy fd, polling, and path operations to native APIs. */
// local
function xaAirRtPalCompatFdAndPaths(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_sys_fcntl",
      [[sym("fd"), sym("i64")], [sym("cmd"), sym("i64")], [sym("arg"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("dcmd"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("cmd"), 1030n],
                  67n,
                  [sym("if"), [sym("or"), [sym("=="), sym("cmd"), 0n], [sym("=="), sym("cmd"), 1n]], sym("cmd"), -1n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("dcmd"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("rc"),
                    sym("i64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2n, sym("fd"), sym("dcmd"), sym("arg")]]
                    ]
                  ]
                ],
                [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
                [sym("ret"), sym("rc")]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("cmd"), 2n],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [sym("call-ext-raw"), "fcntl", 2n, sym("fd"), 2n, [sym("and"), sym("arg"), 1n]]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("cmd"), 3n], [sym("=="), sym("cmd"), 4n]],
            [
              sym("let"),
              [
                [
                  sym("fl"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2n, sym("fd"), 3n]]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("fl"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [
                sym("if"),
                [sym("=="), sym("cmd"), 3n],
                [
                  sym("ret"),
                  [
                    sym("or"),
                    [sym("and"), sym("fl"), 3n],
                    [
                      sym("or"),
                      [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4n], 0n], 2048n, 0n],
                      [sym("if"), [sym("!="), [sym("and"), sym("fl"), 8n], 0n], 1024n, 0n]
                    ]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("nfl"),
                    sym("i64"),
                    [
                      sym("or"),
                      [sym("and"), sym("fl"), -13n],
                      [
                        sym("or"),
                        [sym("if"), [sym("!="), [sym("and"), sym("arg"), 2048n], 0n], 4n, 0n],
                        [sym("if"), [sym("!="), [sym("and"), sym("arg"), 1024n], 0n], 8n, 0n]
                      ]
                    ]
                  ],
                  [
                    sym("rc"),
                    sym("i64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2n, sym("fd"), 4n, sym("nfl")]]
                    ]
                  ]
                ],
                [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
                [sym("ret"), 0n]
              ]
            ]
          ],
          [sym("ret"), -22n]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("fcntl"), sym("fd"), sym("cmd"), sym("arg")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_accept4",
      [
        [sym("fd"), sym("i64")],
        [sym("addr"), sym("i64")],
        [sym("addrlen"), sym("i64")],
        [sym("flags"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_pal_accept", sym("fd"), sym("addr"), sym("addrlen"), sym("flags")]
    ],
    [
      sym("routine"),
      "rt_pal_sys_ppoll",
      [
        [sym("fds"), sym("i64")],
        [sym("nfds"), sym("i64")],
        [sym("ts_i"), sym("i64")],
        [sym("sm"), sym("i64")],
        [sym("ssz"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), sym("ts_i"), 0n],
        [sym("tailcall"), "rt_pal_poll", sym("fds"), sym("nfds"), -1n],
        [
          sym("let*"),
          [
            [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]],
            [
              sym("ms"),
              sym("i64"),
              [
                sym("+"),
                [sym("*"), [sym("load"), sym("i64"), sym("tp"), 0n], 1000n],
                [sym("sdiv"), [sym("load"), sym("i64"), sym("tp"), 8n], 1000000n]
              ]
            ]
          ],
          [sym("tailcall"), "rt_pal_poll", sym("fds"), sym("nfds"), sym("ms")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_pipe2",
      [[sym("fds"), sym("i64")], [sym("flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pipe", 0n, sym("fds")]]]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("let"),
              [
                [
                  sym("rfd"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("fds")], 0n]]
                ],
                [
                  sym("wfd"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("fds")], 4n]]
                ],
                [sym("err"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("flags"), 524288n], 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("err"), [sym("call"), "rt_pal_fcntl_cloexec", sym("rfd")]],
                  [
                    sym("if"),
                    [sym("=="), sym("err"), 0n],
                    [sym("set!"), sym("err"), [sym("call"), "rt_pal_fcntl_cloexec", sym("wfd")]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("err"), 0n], [sym("!="), [sym("and"), sym("flags"), 2048n], 0n]],
                [
                  sym("progn"),
                  [sym("set!"), sym("err"), [sym("call"), "rt_pal_fcntl_nonblock", sym("rfd"), 1n]],
                  [
                    sym("if"),
                    [sym("=="), sym("err"), 0n],
                    [sym("set!"), sym("err"), [sym("call"), "rt_pal_fcntl_nonblock", sym("wfd"), 1n]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("err"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_pal_close", sym("rfd")],
                  [sym("call-void"), "rt_pal_close", sym("wfd")],
                  [sym("ret"), sym("err")]
                ]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("pipe2"), sym("fds"), sym("flags")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_mkdirat",
      [[sym("dirfd"), sym("i64")], [sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_pal_mkdir", sym("path"), sym("mode")]
    ],
    [
      sym("routine"),
      "rt_pal_sys_unlinkat",
      [[sym("dirfd"), sym("i64")], [sym("path"), sym("i64")], [sym("flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("dfd"), sym("i64"), [sym("if"), [sym("=="), sym("dirfd"), -100n], -2n, sym("dirfd")]],
              [sym("dfl"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("flags"), 512n], 0n], 128n, 0n]],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "unlinkat", 0n, sym("dfd"), sym("path"), sym("dfl")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("portable"),
          [sym("ret"), [sym("sys"), sym("unlinkat"), sym("dirfd"), sym("path"), sym("flags")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_renameat",
      [
        [sym("d1"), sym("i64")],
        [sym("src"), sym("i64")],
        [sym("d2"), sym("i64")],
        [sym("dst"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_pal_rename", sym("src"), sym("dst")]
    ],
    [
      sym("routine"),
      "rt_pal_sys_readlinkat",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("buf"), sym("i64")],
        [sym("buflen"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_pal_readlink", sym("path"), sym("buf"), sym("buflen")]
    ],
    [
      sym("routine"),
      "rt_pal_sys_fchmod",
      [[sym("fd"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fchmod", 0n, sym("fd"), sym("mode")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("fchmod"), sym("fd"), sym("mode")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_fchmodat",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("mode"), sym("i64")],
        [sym("flags"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_pal_chmod", sym("path"), sym("mode")]
    ]
  ];
}

/** Bridge wait, signal delivery, and descriptor calls; supply ENOSYS stubs. */
// local
function xaAirRtPalCompatProcess(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_sys_wait4",
      [
        [sym("pid"), sym("i64")],
        [sym("st_ptr"), sym("i64")],
        [sym("opts"), sym("i64")],
        [sym("ru"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "waitpid", 0n, sym("pid"), sym("st_ptr"), sym("opts")]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("rc"), 0n], [sym("!="), sym("st_ptr"), 0n]],
              [
                sym("let*"),
                [
                  [
                    sym("ws"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("st_ptr")], 0n]]
                  ],
                  [sym("lo"), sym("i64"), [sym("and"), sym("ws"), 127n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("lo"), 127n],
                  [
                    sym("let"),
                    [
                      [
                        sym("ls"),
                        sym("i64"),
                        [sym("call"), "rt_pal_unmap_sig", [sym("and"), [sym("shr"), sym("ws"), 8n], 255n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">"), sym("ls"), 0n],
                      [
                        sym("store"),
                        sym("i32"),
                        [sym("i64->ptr"), sym("st_ptr")],
                        0n,
                        [
                          sym("trunc"),
                          sym("i32"),
                          [sym("or"), [sym("and"), sym("ws"), -65281n], [sym("shl"), sym("ls"), 8n]]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("lo"), 0n],
                    [
                      sym("let"),
                      [[sym("ls"), sym("i64"), [sym("call"), "rt_pal_unmap_sig", sym("lo")]]],
                      [
                        sym("if"),
                        [sym(">"), sym("ls"), 0n],
                        [
                          sym("store"),
                          sym("i32"),
                          [sym("i64->ptr"), sym("st_ptr")],
                          0n,
                          [sym("trunc"), sym("i32"), [sym("or"), [sym("and"), sym("ws"), -128n], sym("ls")]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), sym("rc")]
          ]
        ],
        [
          sym("portable"),
          [sym("ret"), [sym("sys"), sym("wait4"), sym("pid"), sym("st_ptr"), sym("opts"), sym("ru")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_waitid_exited_nowait",
      [[sym("pid"), sym("i64")], [sym("si"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "waitid", 0n, 1n, sym("pid"), sym("si"), 36n]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), -38n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_waitid_exited_nowait_nohang",
      [[sym("pid"), sym("i64")], [sym("si"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "waitid", 0n, 1n, sym("pid"), sym("si"), 37n]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), -38n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_kill",
      [[sym("pid"), sym("i64")], [sym("sig"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("dsig"),
                sym("i64"),
                [sym("if"), [sym("=="), sym("sig"), 0n], 0n, [sym("call"), "rt_pal_map_sig", sym("sig")]]
              ]
            ],
            [sym("if"), [sym("<"), sym("dsig"), 0n], [sym("ret"), -22n]],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "kill", 0n, sym("pid"), sym("dsig")]]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("kill"), sym("pid"), sym("sig")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_dup3",
      [[sym("oldfd"), sym("i64")], [sym("newfd"), sym("i64")], [sym("flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "dup2", 0n, sym("oldfd"), sym("newfd")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("rc")]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("dup3"), sym("oldfd"), sym("newfd"), sym("flags")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_ioctl",
      [[sym("fd"), sym("i64")], [sym("req"), sym("i64")], [sym("arg"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "ioctl", 2n, sym("fd"), sym("req"), sym("arg")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("rc")]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("ioctl"), sym("fd"), sym("req"), sym("arg")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_enosys0",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_enosys1",
      [[sym("a0"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_enosys2",
      [[sym("a0"), sym("i64")], [sym("a1"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_enosys3",
      [[sym("a0"), sym("i64")], [sym("a1"), sym("i64")], [sym("a2"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_enosys4",
      [[sym("a0"), sym("i64")], [sym("a1"), sym("i64")], [sym("a2"), sym("i64")], [sym("a3"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_enosys5",
      [
        [sym("a0"), sym("i64")],
        [sym("a1"), sym("i64")],
        [sym("a2"), sym("i64")],
        [sym("a3"), sym("i64")],
        [sym("a4"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_enosys6",
      [
        [sym("a0"), sym("i64")],
        [sym("a1"), sym("i64")],
        [sym("a2"), sym("i64")],
        [sym("a3"), sym("i64")],
        [sym("a4"), sym("i64")],
        [sym("a5"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ]
  ];
}

/** Translate resource IDs, signals, masks, and sigaction layouts. */
// local
function xaAirRtPalCompatSignalLayout(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_map_rlimit_res",
      [[sym("res"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("res"), 0n], [sym("ret"), 0n]],
      [sym("if"), [sym("=="), sym("res"), 1n], [sym("ret"), 1n]],
      [sym("if"), [sym("=="), sym("res"), 2n], [sym("ret"), 2n]],
      [sym("if"), [sym("=="), sym("res"), 3n], [sym("ret"), 3n]],
      [sym("if"), [sym("=="), sym("res"), 4n], [sym("ret"), 4n]],
      [sym("if"), [sym("=="), sym("res"), 5n], [sym("ret"), 5n]],
      [sym("if"), [sym("=="), sym("res"), 6n], [sym("ret"), 7n]],
      [sym("if"), [sym("=="), sym("res"), 7n], [sym("ret"), 8n]],
      [sym("if"), [sym("=="), sym("res"), 8n], [sym("ret"), 6n]],
      [sym("if"), [sym("=="), sym("res"), 9n], [sym("ret"), 5n]],
      [sym("ret"), -1n]
    ],
    [
      sym("routine"),
      "rt_pal_map_sig",
      [[sym("sig"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("or"), [sym("<"), sym("sig"), 1n], [sym(">"), sym("sig"), 31n]], [sym("ret"), -1n]],
      [sym("if"), [sym("=="), sym("sig"), 7n], [sym("ret"), 10n]],
      [sym("if"), [sym("=="), sym("sig"), 10n], [sym("ret"), 30n]],
      [sym("if"), [sym("=="), sym("sig"), 12n], [sym("ret"), 31n]],
      [sym("if"), [sym("=="), sym("sig"), 16n], [sym("ret"), -1n]],
      [sym("if"), [sym("=="), sym("sig"), 17n], [sym("ret"), 20n]],
      [sym("if"), [sym("=="), sym("sig"), 18n], [sym("ret"), 19n]],
      [sym("if"), [sym("=="), sym("sig"), 19n], [sym("ret"), 17n]],
      [sym("if"), [sym("=="), sym("sig"), 20n], [sym("ret"), 18n]],
      [sym("if"), [sym("=="), sym("sig"), 23n], [sym("ret"), 16n]],
      [sym("if"), [sym("=="), sym("sig"), 29n], [sym("ret"), 23n]],
      [sym("if"), [sym("=="), sym("sig"), 30n], [sym("ret"), -1n]],
      [sym("if"), [sym("=="), sym("sig"), 31n], [sym("ret"), 12n]],
      [sym("ret"), sym("sig")]
    ],
    [
      sym("routine"),
      "rt_pal_unmap_sig",
      [[sym("dsig"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("dsig"), 1n], [sym(">"), sym("dsig"), 31n]],
        [sym("ret"), -1n]
      ],
      [sym("if"), [sym("=="), sym("dsig"), 7n], [sym("ret"), -1n]],
      [sym("if"), [sym("=="), sym("dsig"), 10n], [sym("ret"), 7n]],
      [sym("if"), [sym("=="), sym("dsig"), 12n], [sym("ret"), 31n]],
      [sym("if"), [sym("=="), sym("dsig"), 16n], [sym("ret"), 23n]],
      [sym("if"), [sym("=="), sym("dsig"), 17n], [sym("ret"), 19n]],
      [sym("if"), [sym("=="), sym("dsig"), 18n], [sym("ret"), 20n]],
      [sym("if"), [sym("=="), sym("dsig"), 19n], [sym("ret"), 18n]],
      [sym("if"), [sym("=="), sym("dsig"), 20n], [sym("ret"), 17n]],
      [sym("if"), [sym("=="), sym("dsig"), 23n], [sym("ret"), 29n]],
      [sym("if"), [sym("=="), sym("dsig"), 29n], [sym("ret"), -1n]],
      [sym("if"), [sym("=="), sym("dsig"), 30n], [sym("ret"), 10n]],
      [sym("if"), [sym("=="), sym("dsig"), 31n], [sym("ret"), 12n]],
      [sym("ret"), sym("dsig")]
    ],
    [
      sym("routine"),
      "rt_pal_xlate_sigmask",
      [[sym("m"), sym("i64")], [sym("dir"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("out"), sym("i64"), 0n], [sym("n"), sym("i64"), 1n]],
        [
          sym("while"),
          [sym("<="), sym("n"), 31n],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("m"), [sym("shl"), 1n, [sym("-"), sym("n"), 1n]]], 0n],
            [
              sym("let"),
              [
                [
                  sym("t2"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("dir"), 0n],
                    [sym("call"), "rt_pal_map_sig", sym("n")],
                    [sym("call"), "rt_pal_unmap_sig", sym("n")]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("t2"), 0n],
                [sym("set!"), sym("out"), [sym("or"), sym("out"), [sym("shl"), 1n, [sym("-"), sym("t2"), 1n]]]]
              ]
            ]
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_sigaction",
      [
        [sym("sig"), sym("i64")],
        [sym("act"), sym("i64")],
        [sym("oldact"), sym("i64")],
        [sym("sigsetsize"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("dsig"), sym("i64"), [sym("call"), "rt_pal_map_sig", sym("sig")]]],
            [sym("if"), [sym("<"), sym("dsig"), 0n], [sym("ret"), -22n]],
            [
              sym("let"),
              [
                [sym("dact_i"), sym("i64"), 0n],
                [sym("dold_i"), sym("i64"), 0n],
                [sym("dact_buf"), sym("ptr"), [sym("alloca"), 16n]],
                [sym("dold_buf"), sym("ptr"), [sym("alloca"), 16n]]
              ],
              [
                sym("if"),
                [sym("!="), sym("act"), 0n],
                [
                  sym("let*"),
                  [
                    [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 0n]],
                    [sym("lf"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 8n]],
                    [sym("lm"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 24n]],
                    [sym("df"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lf"), 1n], 0n],
                    [sym("set!"), sym("df"), [sym("or"), sym("df"), 8n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lf"), 2n], 0n],
                    [sym("set!"), sym("df"), [sym("or"), sym("df"), 32n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lf"), 4n], 0n],
                    [sym("set!"), sym("df"), [sym("or"), sym("df"), 64n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lf"), 134217728n], 0n],
                    [sym("set!"), sym("df"), [sym("or"), sym("df"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lf"), 268435456n], 0n],
                    [sym("set!"), sym("df"), [sym("or"), sym("df"), 2n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lf"), 2147483648n], 0n],
                    [sym("set!"), sym("df"), [sym("or"), sym("df"), 4n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lf"), 1073741824n], 0n],
                    [sym("set!"), sym("df"), [sym("or"), sym("df"), 16n]]
                  ],
                  [sym("store"), sym("i64"), sym("dact_buf"), 0n, sym("h")],
                  [
                    sym("store"),
                    sym("i32"),
                    sym("dact_buf"),
                    8n,
                    [sym("trunc"), sym("i32"), [sym("call"), "rt_pal_xlate_sigmask", sym("lm"), 0n]]
                  ],
                  [sym("store"), sym("i32"), sym("dact_buf"), 12n, [sym("trunc"), sym("i32"), sym("df")]],
                  [sym("set!"), sym("dact_i"), [sym("ptr->i64"), sym("dact_buf")]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("oldact"), 0n],
                [
                  sym("progn"),
                  [sym("memset"), sym("dold_buf"), [sym("trunc"), sym("i8"), 0n], 16n],
                  [sym("set!"), sym("dold_i"), [sym("ptr->i64"), sym("dold_buf")]]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("rc"),
                    sym("i64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [
                        sym("trunc"),
                        sym("i32"),
                        [sym("call-ext-raw"), "sigaction", 0n, sym("dsig"), sym("dact_i"), sym("dold_i")]
                      ]
                    ]
                  ]
                ],
                [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
                [
                  sym("if"),
                  [sym("!="), sym("oldact"), 0n],
                  [
                    sym("let*"),
                    [
                      [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("oldact")]],
                      [sym("df"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("dold_buf"), 12n]]],
                      [sym("lf"), sym("i64"), 0n]
                    ],
                    [sym("memset"), sym("op"), [sym("trunc"), sym("i8"), 0n], 32n],
                    [sym("store"), sym("i64"), sym("op"), 0n, [sym("load"), sym("i64"), sym("dold_buf"), 0n]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("df"), 8n], 0n],
                      [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 1n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("df"), 32n], 0n],
                      [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 2n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("df"), 64n], 0n],
                      [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 4n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("df"), 1n], 0n],
                      [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 134217728n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("df"), 2n], 0n],
                      [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 268435456n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("df"), 4n], 0n],
                      [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 2147483648n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("df"), 16n], 0n],
                      [sym("set!"), sym("lf"), [sym("or"), sym("lf"), 1073741824n]]
                    ],
                    [sym("store"), sym("i64"), sym("op"), 8n, sym("lf")],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("op"),
                      24n,
                      [
                        sym("call"),
                        "rt_pal_xlate_sigmask",
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("dold_buf"), 8n]],
                        1n
                      ]
                    ]
                  ]
                ],
                [sym("ret"), 0n]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("ret"),
            [sym("sys"), sym("rt_sigaction"), sym("sig"), sym("act"), sym("oldact"), sym("sigsetsize")]
          ]
        ]
      ]
    ]
  ];
}

/** Bridge resource limit queries and Linux stat layouts to native APIs. */
// local
function xaAirRtPalCompatLimitsAndStat(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_sys_getrlimit",
      [[sym("res"), sym("i64")], [sym("rlim"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("dres"), sym("i64"), [sym("call"), "rt_pal_map_rlimit_res", sym("res")]]],
            [sym("if"), [sym("<"), sym("dres"), 0n], [sym("ret"), -22n]],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "getrlimit", 0n, sym("dres"), sym("rlim")]]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [
                sym("let*"),
                [
                  [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("rlim")]],
                  [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 0n]],
                  [sym("mx"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 8n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("cur"), 9223372036854775807n],
                  [sym("store"), sym("i64"), sym("rp"), 0n, -1n]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("mx"), 9223372036854775807n],
                  [sym("store"), sym("i64"), sym("rp"), 8n, -1n]
                ]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("getrlimit"), sym("res"), sym("rlim")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_prlimit64",
      [
        [sym("pid"), sym("i64")],
        [sym("res"), sym("i64")],
        [sym("newlim"), sym("i64")],
        [sym("oldlim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [sym("if"), [sym("!="), sym("pid"), 0n], [sym("ret"), -38n]],
          [
            sym("let"),
            [[sym("dres"), sym("i64"), [sym("call"), "rt_pal_map_rlimit_res", sym("res")]]],
            [sym("if"), [sym("<"), sym("dres"), 0n], [sym("ret"), -22n]],
            [
              sym("if"),
              [sym("!="), sym("oldlim"), 0n],
              [
                sym("let"),
                [[sym("rc1"), sym("i64"), [sym("call"), "rt_pal_sys_getrlimit", sym("res"), sym("oldlim")]]],
                [sym("if"), [sym("<"), sym("rc1"), 0n], [sym("ret"), sym("rc1")]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("newlim"), 0n],
              [
                sym("let*"),
                [
                  [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("newlim")]],
                  [sym("dnew"), sym("ptr"), [sym("alloca"), 16n]],
                  [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("np"), 0n]],
                  [sym("mx"), sym("i64"), [sym("load"), sym("i64"), sym("np"), 8n]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("dnew"),
                  0n,
                  [sym("if"), [sym("=="), sym("cur"), -1n], 9223372036854775807n, sym("cur")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("dnew"),
                  8n,
                  [sym("if"), [sym("=="), sym("mx"), -1n], 9223372036854775807n, sym("mx")]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("rc2"),
                      sym("i64"),
                      [
                        sym("sext"),
                        sym("i64"),
                        [
                          sym("trunc"),
                          sym("i32"),
                          [sym("call-ext-raw"), "setrlimit", 0n, sym("dres"), [sym("ptr->i64"), sym("dnew")]]
                        ]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("<"), sym("rc2"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]]
                ]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("portable"),
          [sym("ret"), [sym("sys"), sym("prlimit64"), sym("pid"), sym("res"), sym("newlim"), sym("oldlim")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_fstatat",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("out_buf"), sym("i64")],
        [sym("flags"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("ddirfd"), sym("i64"), [sym("if"), [sym("=="), sym("dirfd"), -100n], -2n, sym("dirfd")]],
              [sym("dflags"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("flags"), 256n], 0n], 32n, 0n]],
              [sym("sb"), sym("ptr"), [sym("alloca"), 160n]],
              [sym("sb_i"), sym("i64"), [sym("ptr->i64"), sym("sb")]],
              [
                sym("use_fstat"),
                sym("b1"),
                [
                  sym("and"),
                  [sym("!="), [sym("and"), sym("flags"), 4096n], 0n],
                  [
                    sym("or"),
                    [sym("=="), sym("path"), 0n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("path")], 0n]],
                      0n
                    ]
                  ]
                ]
              ],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("if"),
                  sym("use_fstat"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fstat", 0n, sym("ddirfd"), sym("sb_i")]]
                  ],
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [sym("call-ext-raw"), "fstatat", 0n, sym("ddirfd"), sym("path"), sym("sb_i"), sym("dflags")]
                    ]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("let"),
              [[sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_buf")]]],
              [sym("memset"), sym("out"), [sym("trunc"), sym("i8"), 0n], 128n],
              [
                sym("store"),
                sym("i64"),
                sym("out"),
                0n,
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sb"), 0n]]
              ],
              [sym("store"), sym("i64"), sym("out"), 8n, [sym("load"), sym("i64"), sym("sb"), 8n]],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                16n,
                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sb"), 4n]]
              ],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                20n,
                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sb"), 6n]]
              ],
              [sym("store"), sym("i32"), sym("out"), 24n, [sym("load"), sym("i32"), sym("sb"), 16n]],
              [sym("store"), sym("i32"), sym("out"), 28n, [sym("load"), sym("i32"), sym("sb"), 20n]],
              [sym("store"), sym("i64"), sym("out"), 48n, [sym("load"), sym("i64"), sym("sb"), 96n]],
              [sym("store"), sym("i64"), sym("out"), 72n, [sym("load"), sym("i64"), sym("sb"), 32n]],
              [sym("store"), sym("i64"), sym("out"), 80n, [sym("load"), sym("i64"), sym("sb"), 40n]],
              [sym("store"), sym("i64"), sym("out"), 88n, [sym("load"), sym("i64"), sym("sb"), 48n]],
              [sym("store"), sym("i64"), sym("out"), 96n, [sym("load"), sym("i64"), sym("sb"), 56n]],
              [sym("store"), sym("i64"), sym("out"), 104n, [sym("load"), sym("i64"), sym("sb"), 64n]],
              [sym("store"), sym("i64"), sym("out"), 112n, [sym("load"), sym("i64"), sym("sb"), 72n]],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("ret"),
            [sym("sys"), sym("newfstatat"), sym("dirfd"), sym("path"), sym("out_buf"), sym("flags")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_statx",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("flags"), sym("i64")],
        [sym("mask"), sym("i64")],
        [sym("out_buf"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("ddirfd"), sym("i64"), [sym("if"), [sym("=="), sym("dirfd"), -100n], -2n, sym("dirfd")]],
              [sym("dflags"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("flags"), 256n], 0n], 32n, 0n]],
              [sym("sb"), sym("ptr"), [sym("alloca"), 160n]],
              [sym("sb_i"), sym("i64"), [sym("ptr->i64"), sym("sb")]],
              [
                sym("use_fstat"),
                sym("b1"),
                [
                  sym("and"),
                  [sym("!="), [sym("and"), sym("flags"), 4096n], 0n],
                  [
                    sym("or"),
                    [sym("=="), sym("path"), 0n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("path")], 0n]],
                      0n
                    ]
                  ]
                ]
              ],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("if"),
                  sym("use_fstat"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fstat", 0n, sym("ddirfd"), sym("sb_i")]]
                  ],
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [sym("call-ext-raw"), "fstatat", 0n, sym("ddirfd"), sym("path"), sym("sb_i"), sym("dflags")]
                    ]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("let*"),
              [
                [sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_buf")]],
                [sym("sdev"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sb"), 0n]]]
              ],
              [sym("memset"), sym("out"), [sym("trunc"), sym("i8"), 0n], 256n],
              [sym("store"), sym("i32"), sym("out"), 0n, [sym("trunc"), sym("i32"), 2047n]],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                16n,
                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sb"), 6n]]
              ],
              [sym("store"), sym("i32"), sym("out"), 20n, [sym("load"), sym("i32"), sym("sb"), 16n]],
              [sym("store"), sym("i32"), sym("out"), 24n, [sym("load"), sym("i32"), sym("sb"), 20n]],
              [sym("store"), sym("i16"), sym("out"), 28n, [sym("load"), sym("i16"), sym("sb"), 4n]],
              [sym("store"), sym("i64"), sym("out"), 32n, [sym("load"), sym("i64"), sym("sb"), 8n]],
              [sym("store"), sym("i64"), sym("out"), 40n, [sym("load"), sym("i64"), sym("sb"), 96n]],
              [sym("store"), sym("i64"), sym("out"), 64n, [sym("load"), sym("i64"), sym("sb"), 32n]],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                72n,
                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("sb"), 40n]]
              ],
              [sym("store"), sym("i64"), sym("out"), 80n, [sym("load"), sym("i64"), sym("sb"), 80n]],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                88n,
                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("sb"), 88n]]
              ],
              [sym("store"), sym("i64"), sym("out"), 96n, [sym("load"), sym("i64"), sym("sb"), 64n]],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                104n,
                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("sb"), 72n]]
              ],
              [sym("store"), sym("i64"), sym("out"), 112n, [sym("load"), sym("i64"), sym("sb"), 48n]],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                120n,
                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("sb"), 56n]]
              ],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                136n,
                [sym("trunc"), sym("i32"), [sym("and"), [sym("shr"), sym("sdev"), 24n], 255n]]
              ],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                140n,
                [sym("trunc"), sym("i32"), [sym("and"), sym("sdev"), 16777215n]]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("ret"),
            [sym("sys"), sym("statx"), sym("dirfd"), sym("path"), sym("flags"), sym("mask"), sym("out_buf")]
          ]
        ]
      ]
    ]
  ];
}

/** Return Apple syscall compatibility bridges used when legacy Linux (sys ...) forms lower on Darwin/iOS. */
export function xaAirRtPalCompatRoutines(): unknown {
  const __th_1 = xaAirRtPalCompatLimitsAndStat();
  const __th_2 = xaAppendFast(xaAirRtPalCompatSignalLayout(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtPalCompatProcess(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtPalCompatFdAndPaths(), __th_3);
  return xaAppendFast(xaAirRtPalCompatMemoryAndTime(), __th_4);
}

/**
 * Return the Apple AArch64 machine-level pthread start routine rt_pal_pthread_trampoline (C ABI, x0 = start
 * packet) as AArch64 ASM IR: saves x19..x30, unpacks the packet through rt_pal_pthread_trampoline_prep, sets
 * x28 = tc, x27 = [tc+16] (hp), x26 = [tc+24] (hl), x19..x22 = nil and a hard-terminated counted frame
 * ([x29] = 0, [x29-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
 * (store-release, last: a reaper or shutdown that sees it may free the TC and delete rt_lib_tc_key) and returns NULL.
 * Appended to Apple and Android objects only (never writes TPIDR_EL0, so Bionic's thread pointer stays intact).
 */
export function xaAirRtPalA64PthreadTrampIr(): unknown {
  return [
    [sym("lbl"), "rt_pal_pthread_trampoline"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("stp-pre"), 19n, 20n, 31n, -2n],
    [sym("stp-pre"), 21n, 22n, 31n, -2n],
    [sym("stp-pre"), 23n, 24n, 31n, -2n],
    [sym("stp-pre"), 25n, 26n, 31n, -2n],
    [sym("stp-pre"), 27n, 28n, 31n, -2n],
    [sym("sub-i"), 31n, 31n, 48n],
    [sym("add-i"), 1n, 31n, 0n],
    [sym("bl"), "rt_pal_pthread_trampoline_prep"],
    [sym("ldr-x"), 9n, 31n, 0n],
    [sym("ldr-x"), 0n, 31n, 8n],
    [sym("ldr-x"), 28n, 31n, 16n],
    [sym("str-x"), 28n, 28n, 0n],
    [sym("ldr-x"), 27n, 28n, 16n],
    [sym("ldr-x"), 26n, 28n, 24n],
    [sym("movz"), 19n, 7n, 0n],
    [sym("movz"), 20n, 7n, 0n],
    [sym("movz"), 21n, 7n, 0n],
    [sym("movz"), 22n, 7n, 0n],
    [sym("add-i"), 29n, 31n, 40n],
    [sym("str-x"), 31n, 29n, 0n],
    [sym("stur-x"), 31n, 29n, -8n],
    [sym("blr"), 9n],
    [sym("ldr-x"), 0n, 31n, 24n],
    [sym("bl"), "rt_pal_pthread_trampoline_fini"],
    [sym("ldr-x"), 16n, 31n, 16n],
    [sym("add-i"), 16n, 16n, 192n],
    [sym("movz"), 17n, 1n, 0n],
    [sym("stlr-x"), 17n, 16n],
    [sym("add-i"), 31n, 31n, 48n],
    [sym("ldp-post"), 27n, 28n, 31n, 2n],
    [sym("ldp-post"), 25n, 26n, 31n, 2n],
    [sym("ldp-post"), 23n, 24n, 31n, 2n],
    [sym("ldp-post"), 21n, 22n, 31n, 2n],
    [sym("ldp-post"), 19n, 20n, 31n, 2n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")]
  ];
}

/**
 * Return the x86-64 Android (tc-r15) machine-level pthread start routine rt_pal_pthread_trampoline (SysV C ABI, rdi =
 * start packet) as x86-64 IR: saves rbx/rbp/r12..r15, unpacks the packet through rt_pal_pthread_trampoline_prep,
 * sets r15 = tc ([tc] = tc), r12 = [tc+16] (hp), r13 = [tc+24] (hl), rbx/r14 = nil and a terminated counted frame
 * ([rbp] = 0, [rbp-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
 * (a plain x86-64 store is a release store; last, since a reaper or shutdown that sees it may free the TC and delete
 * rt_lib_tc_key), restores the callee-saved registers and returns NULL. Never touches %gs, FSGSBASE or arch_prctl (Bionic owns the thread's TLS).
 */
export function xaAirRtPalX64PthreadTrampIr(): unknown {
  return [
    [0n, "rt_pal_pthread_trampoline"],
    [18n, 3n],
    [18n, 5n],
    [18n, 12n],
    [18n, 13n],
    [18n, 14n],
    [18n, 15n],
    [12n, 4n, 40n],
    [1n, 6n, 4n],
    [9n, "rt_pal_pthread_trampoline_prep"],
    [2n, 15n, 4n, 16n],
    [3n, 15n, 0n, 15n],
    [2n, 12n, 15n, 16n],
    [2n, 13n, 15n, 24n],
    [4n, 3n, 7n],
    [4n, 14n, 7n],
    [2n, 0n, 4n, 0n],
    [2n, 7n, 4n, 8n],
    [20n, 0n],
    [1n, 5n, 4n],
    [20n, 0n],
    [59n, 0n],
    [11n, 4n, 16n],
    [2n, 7n, 4n, 24n],
    [9n, "rt_pal_pthread_trampoline_fini"],
    [2n, 10n, 4n, 16n],
    [4n, 11n, 1n],
    [3n, 10n, 192n, 11n],
    [11n, 4n, 40n],
    [19n, 15n],
    [19n, 14n],
    [19n, 13n],
    [19n, 12n],
    [19n, 5n],
    [19n, 3n],
    [163n, 0n, 0n],
    [21n]
  ];
}

/**
 * Drop the fail-closed AIR rt_pal_pthread_trampoline from a lowered runtime function list, for object writers
 * that append the machine-level trampoline (xa-air-rt-pal-a64-pthread-tramp-ir, xa-air-rt-pal-x64-pthread-tramp-ir)
 * under the same label.
 */
export function xaAirRtPalDropFallbackTramp(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else if (al_equal(xaAirFnName(head(fns)), "rt_pal_pthread_trampoline")) {
    return xaAirRtPalDropFallbackTramp(tail(fns), acc);
  } else {
    return xaAirRtPalDropFallbackTramp(tail(fns), cons(head(fns), acc));
  }
}

/**
 * Zero-copy borrowed mutable output slice (`c-mut-bytes` -> `mut-bytes`, subtag 96) with LIFO TC revocation.
 * Slot table at TC+74240..77311 (64 x 48B): {prev_cleanup @0, sz=1 @8, gen @16, base @24, len @32, idx @40};
 * current stack depth at TC+74224. Automatically revoked on export-c return/trap via TC[70064] (ffi-cleanup-top).
 */
// local
function xaAirRtPalMutBytesCore(): unknown {
  return [
    [
      sym("routine"),
      "rt_ffi_cmutbytes_to_val",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("n"), 0n], [sym(">"), sym("n"), 1073741824n]],
        [
          sym("progn"),
          [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_oob"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("if"),
        [sym(">"), sym("n"), 0n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("=="), sym("p"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_null_ptr"]],
              [sym("ret"), [null]]
            ]
          ],
          [sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("d0"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 74224n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("u>="), sym("d0"), 64n],
          [
            sym("progn"),
            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_mb_cap"]],
            [sym("ret"), [null]]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("call"), "rt_alloc", 32n]],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("depth"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 74224n]], 0n]
          ],
          [sym("gen"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("u>="), sym("depth"), 64n],
          [
            sym("progn"),
            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_mb_cap"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("impl"),
          [
            sym("wasm32"),
            [
              sym("let*"),
              [
                [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mut_bytes_gen"]]],
                [sym("g1"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("gp"), 0n], 1n]]
              ],
              [sym("if"), [sym("=="), sym("g1"), 0n], [sym("set!"), sym("g1"), 1n]],
              [sym("store"), sym("i64"), sym("gp"), 0n, sym("g1")],
              [sym("set!"), sym("gen"), sym("g1")]
            ]
          ],
          [
            sym("portable"),
            [
              sym("let"),
              [
                [
                  sym("g1"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mut_bytes_gen"]], 0n, 1n],
                    1n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("g1"), 0n],
                [
                  sym("set!"),
                  sym("g1"),
                  [
                    sym("+"),
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mut_bytes_gen"]], 0n, 1n],
                    1n
                  ]
                ]
              ],
              [sym("set!"), sym("gen"), sym("g1")]
            ],
            [
              sym("let"),
              [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]]]],
              [
                sym("while"),
                [sym("=="), [sym("and"), [sym("load-acq"), sym("i64"), sym("sp"), 0n], 2n], 0n],
                [
                  sym("let"),
                  [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("st"), 8n], 0n],
                    [
                      sym("let-mv"),
                      [[sym("_o"), sym("i64")], [sym("ok"), sym("b1")]],
                      [sym("cas"), sym("i64"), sym("sp"), 0n, sym("st"), [sym("or"), sym("st"), 2n]],
                      [sym("if"), sym("ok"), [sym("break")]]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("slot"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 74240n], [sym("*"), sym("depth"), 48n]]],
            [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("slot")]],
            [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]]
          ],
          [sym("store"), sym("i64"), sym("sp"), 0n, [sym("tc-load"), sym("ffi-cleanup-top")]],
          [sym("store"), sym("i64"), sym("sp"), 8n, 1n],
          [sym("store"), sym("i64"), sym("sp"), 16n, sym("gen")],
          [sym("store"), sym("i64"), sym("sp"), 24n, sym("p")],
          [sym("store"), sym("i64"), sym("sp"), 32n, sym("n")],
          [sym("store"), sym("i64"), sym("sp"), 40n, sym("depth")],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 74224n]],
            0n,
            [sym("+"), sym("depth"), 1n]
          ],
          [sym("tc-store"), sym("ffi-cleanup-top"), sym("slot")],
          [sym("store"), sym("i64"), sym("op"), 0n, 8288n],
          [sym("store"), sym("i64"), sym("op"), 8n, sym("depth")],
          [sym("store"), sym("i64"), sym("op"), 16n, sym("gen")],
          [sym("store"), sym("i64"), sym("op"), 24n, sym("tc")],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_resolve",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("progn"), [sym("call-void"), "rt_sb_cap_err"], [sym("ret"), 0n, 0n]]
      ],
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
            [sym("!="), sym("sub"), 96n],
            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0n, 0n]]
          ],
          [
            sym("let"),
            [
              [sym("sidx"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
              [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]],
              [sym("otc"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24n]],
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
            ],
            [
              sym("if"),
              [sym("!="), sym("otc"), sym("tc")],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_mb_wrong_thr"]],
                [sym("ret"), 0n, 0n]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("gen"), 0n], [sym("u>="), sym("sidx"), 64n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_mb_revoked"]],
                [sym("ret"), 0n, 0n]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("sp"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 74240n], [sym("*"), sym("sidx"), 48n]]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), sym("sp"), 16n], sym("gen")],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_mb_revoked"]],
                  [sym("ret"), 0n, 0n]
                ]
              ],
              [sym("ret"), [sym("load"), sym("i64"), sym("sp"), 24n], [sym("load"), sym("i64"), sym("sp"), 32n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_p",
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
              96n
            ]
          ],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]],
          [sym("ret"), [null]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
        [sym("call"), "rt_mut_bytes_resolve", sym("v")],
        [sym("ret"), [sym("i64->val"), [sym("shl"), sym("blen"), 3n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_u8_at",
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
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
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
      "rt_mut_bytes_u16_at",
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
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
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
      "rt_mut_bytes_u32_at",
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
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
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
      "rt_mut_bytes_i64_at",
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
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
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
              sym("tailcall"),
              "rt_i64_to_val",
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Checked LE byte/u16/u32/i64 writers and bulk fill/copy on `mut-bytes` (zero heap allocation, nogc). */
// local
function xaAirRtPalMutBytesWrite(): unknown {
  return [
    [
      sym("routine"),
      "rt_mut_bytes_set_u8",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("bv_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("bw"), sym("i64"), [sym("val->i64"), sym("bv_v")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("ow"), sym("bw")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("bv"), sym("i64"), [sym("sar"), sym("bw"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("blen"), 1n],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 1n]],
                [sym("u>"), sym("bv"), 255n]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]],
              0n,
              [sym("trunc"), sym("i8"), sym("bv")]
            ],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_set_u16",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("wv_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("ww"), sym("i64"), [sym("val->i64"), sym("wv_v")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("ow"), sym("ww")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("wv"), sym("i64"), [sym("sar"), sym("ww"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("blen"), 2n],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 2n]],
                [sym("u>"), sym("wv"), 65535n]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("store"),
              sym("i16"),
              [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]],
              0n,
              [sym("trunc"), sym("i16"), sym("wv")]
            ],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_set_u32",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("wv_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("ww"), sym("i64"), [sym("val->i64"), sym("wv_v")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("ow"), sym("ww")], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("wv"), sym("i64"), [sym("sar"), sym("ww"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("blen"), 4n],
                [sym("u>"), sym("off"), [sym("-"), sym("blen"), 4n]],
                [sym("u>"), sym("wv"), 4294967295n]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("store"),
              sym("i32"),
              [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]],
              0n,
              [sym("trunc"), sym("i32"), sym("wv")]
            ],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_set_i64",
      [[sym("v"), sym("val")], [sym("off_v"), sym("val")], [sym("wv_v"), sym("val")]],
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
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("raw"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("wv_v")]]
            ],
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
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]], 0n, sym("raw")],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_fill",
      [
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("bv_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ow"), sym("i64"), [sym("val->i64"), sym("off_v")]],
          [sym("cw"), sym("i64"), [sym("val->i64"), sym("cnt_v")]],
          [sym("bw"), sym("i64"), [sym("val->i64"), sym("bv_v")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("ow"), [sym("or"), sym("cw"), sym("bw")]], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
          [
            sym("let"),
            [
              [sym("off"), sym("i64"), [sym("sar"), sym("ow"), 3n]],
              [sym("cnt"), sym("i64"), [sym("sar"), sym("cw"), 3n]],
              [sym("bv"), sym("i64"), [sym("sar"), sym("bw"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("cnt"), 0n],
                [sym("u>"), sym("off"), sym("blen")],
                [sym("u>"), sym("cnt"), [sym("-"), sym("blen"), sym("off")]],
                [sym("u>"), sym("bv"), 255n]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("if"),
              [sym(">"), sym("cnt"), 0n],
              [
                sym("memset"),
                [sym("i64->ptr"), [sym("+"), sym("base"), sym("off")]],
                [sym("trunc"), sym("i8"), sym("bv")],
                sym("cnt")
              ]
            ],
            [sym("ret"), sym("v")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_src_resolve",
      [[sym("src"), sym("val")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("sw"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 2n],
          [
            sym("ret"),
            [sym("+"), [sym("-"), sym("sw"), 2n], 16n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2n]], 8n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("let"),
            [
              [
                sym("sub"),
                sym("i64"),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 5n]], 0n], 248n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 248n],
              [
                sym("ret"),
                [sym("+"), [sym("-"), sym("sw"), 5n], 16n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 5n]], 8n]
              ]
            ],
            [sym("if"), [sym("=="), sym("sub"), 96n], [sym("tailcall"), "rt_mut_bytes_resolve", sym("src")]],
            [sym("if"), [sym("=="), sym("sub"), 64n], [sym("tailcall"), "rt_ext_bytes_resolve", sym("src")]]
          ]
        ],
        [sym("call-void"), "rt_err_type"],
        [sym("ret"), 0n, 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_mut_bytes_copy_from",
      [
        [sym("v"), sym("val")],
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
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("doff_v")]],
          [sym("sw"), sym("i64"), [sym("val->i64"), sym("soff_v")]],
          [sym("cw"), sym("i64"), [sym("val->i64"), sym("cnt_v")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("dw"), [sym("or"), sym("sw"), sym("cw")]], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
          [sym("call"), "rt_mut_bytes_resolve", sym("v")],
          [
            sym("let-mv"),
            [[sym("sbase"), sym("i64")], [sym("slen"), sym("i64")]],
            [sym("call"), "rt_mut_bytes_src_resolve", sym("src")],
            [
              sym("let"),
              [
                [sym("doff"), sym("i64"), [sym("sar"), sym("dw"), 3n]],
                [sym("soff"), sym("i64"), [sym("sar"), sym("sw"), 3n]],
                [sym("cnt"), sym("i64"), [sym("sar"), sym("cw"), 3n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("doff"), 0n],
                  [sym("<"), sym("soff"), 0n],
                  [sym("<"), sym("cnt"), 0n],
                  [sym("u>"), sym("doff"), sym("dlen")],
                  [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]],
                  [sym("u>"), sym("soff"), sym("slen")],
                  [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]]
                ],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym(">"), sym("cnt"), 0n],
                [
                  sym("let"),
                  [
                    [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                    [sym("sp"), sym("i64"), [sym("+"), sym("sbase"), sym("soff")]]
                  ],
                  [sym("if"), [sym("=="), sym("dp"), sym("sp")], [sym("ret"), sym("v")]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("u>"), sym("dp"), sym("sp")],
                      [sym("u<"), [sym("-"), sym("dp"), sym("sp")], sym("cnt")]
                    ],
                    [
                      sym("let"),
                      [[sym("rem"), sym("i64"), sym("cnt")]],
                      [
                        sym("while"),
                        [sym(">="), sym("rem"), 8n],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 8n]],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("+"), sym("dp"), sym("rem")]],
                          0n,
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sp"), sym("rem")]], 0n]
                        ]
                      ],
                      [
                        sym("while"),
                        [sym(">"), sym("rem"), 0n],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1n]],
                        [
                          sym("store"),
                          sym("i8"),
                          [sym("i64->ptr"), [sym("+"), sym("dp"), sym("rem")]],
                          0n,
                          [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sp"), sym("rem")]], 0n]
                        ]
                      ]
                    ],
                    [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("sp")], sym("cnt")]
                  ]
                ]
              ],
              [sym("ret"), sym("v")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Pure-OSS C-FFI attached-thread RSS/VMA page trimming (`MADV_DONTNEED` / `MADV_FREE`) routines. */
// local
function xaAirRtPalLibTrimRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_madvise_dontneed_inward",
      [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [sym("win64"), [sym("ret"), 0n]],
        [sym("wasm32"), [sym("ret"), 0n]],
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("a"), sym("i64"), [sym("and"), [sym("+"), sym("lo"), 65535n], -65536n]],
              [sym("b"), sym("i64"), [sym("and"), sym("hi"), -65536n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("a"), sym("lo")], [sym("u<="), sym("b"), sym("a")]],
              [sym("ret"), 0n]
            ],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("-"), sym("b"), sym("a")]]],
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "madvise", 0n, sym("a"), sym("n"), 5n]],
                  0n
                ],
                [sym("ret"), sym("n")],
                [sym("ret"), 0n]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("a"), sym("i64"), [sym("and"), [sym("+"), sym("lo"), 65535n], -65536n]],
              [sym("b"), sym("i64"), [sym("and"), sym("hi"), -65536n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("a"), sym("lo")], [sym("u<="), sym("b"), sym("a")]],
              [sym("ret"), 0n]
            ],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("-"), sym("b"), sym("a")]]],
              [
                sym("if"),
                [sym("=="), [sym("sys"), sym("madvise"), sym("a"), sym("n"), 4n], 0n],
                [sym("ret"), sym("n")],
                [sym("ret"), 0n]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_trim_tc_unused",
      [[sym("tc"), sym("i64")], [sym("hp"), sym("i64")], [sym("keep_floor"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [
          [sym("tot"), sym("i64"), 0n],
          [
            sym("as0"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 64n]], 0n]
          ],
          [
            sym("ae"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 72n]], 0n]
          ],
          [
            sym("os"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 40n]], 0n]
          ],
          [
            sym("oe"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 48n]], 0n]
          ],
          [
            sym("ob"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 56n]], 0n]
          ],
          [
            sym("ns"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 16n]], 0n]
          ],
          [
            sym("ne"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 24n]], 0n]
          ]
        ],
        [
          sym("let"),
          [[sym("as"), sym("i64"), [sym("and"), sym("as0"), -2n]]],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("as"), 0n], [sym("u>"), sym("ae"), sym("as")]],
            [
              sym("set!"),
              sym("tot"),
              [sym("+"), sym("tot"), [sym("call"), "rt_pal_madvise_dontneed_inward", sym("as"), sym("ae")]]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("os"), 0n],
            [sym("u>="), sym("ob"), sym("os")],
            [sym("u<="), sym("ob"), sym("oe")]
          ],
          [
            sym("let*"),
            [
              [sym("ofl"), sym("i64"), [sym("+"), sym("os"), sym("keep_floor")]],
              [
                sym("olo"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("ofl"), sym("os")], [sym("u>"), sym("ofl"), sym("ob")]],
                  sym("ofl"),
                  sym("ob")
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u>"), sym("oe"), sym("olo")],
              [
                sym("set!"),
                sym("tot"),
                [sym("+"), sym("tot"), [sym("call"), "rt_pal_madvise_dontneed_inward", sym("olo"), sym("oe")]]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("ns"), 0n],
            [sym("u>="), sym("hp"), sym("ns")],
            [sym("u<="), sym("hp"), sym("ne")]
          ],
          [
            sym("let*"),
            [
              [sym("nfl"), sym("i64"), [sym("+"), sym("ns"), sym("keep_floor")]],
              [
                sym("nlo"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("nfl"), sym("ns")], [sym("u>"), sym("nfl"), sym("hp")]],
                  sym("nfl"),
                  sym("hp")
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u>"), sym("ne"), sym("nlo")],
              [
                sym("set!"),
                sym("tot"),
                [sym("+"), sym("tot"), [sym("call"), "rt_pal_madvise_dontneed_inward", sym("nlo"), sym("ne")]]
              ]
            ]
          ]
        ],
        [sym("ret"), sym("tot")]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_exit_maybe_trim",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [sym("win64"), [sym("ret")]],
        [sym("wasm32"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [sym("hp"), sym("i64"), [sym("hp-get")]],
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
              [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
              [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
              [sym("as"), sym("i64"), [sym("and"), [sym("tc-load"), sym("old-alt-start")], -2n]],
              [sym("ae"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
              [
                sym("u_nur"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("ns"), 0n],
                    [sym("u>="), sym("hp"), sym("ns")],
                    [sym("u<="), sym("hp"), sym("ne")]
                  ],
                  [sym("-"), sym("hp"), sym("ns")],
                  0n
                ]
              ],
              [
                sym("u_old"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("os"), 0n],
                    [sym("u>="), sym("ob"), sym("os")],
                    [sym("u<="), sym("ob"), sym("oe")]
                  ],
                  [sym("-"), sym("ob"), sym("os")],
                  0n
                ]
              ],
              [
                sym("f_nur"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("ns"), 0n],
                    [sym("u>="), sym("hp"), sym("ns")],
                    [sym("u<="), sym("hp"), sym("ne")]
                  ],
                  [sym("-"), sym("ne"), sym("hp")],
                  0n
                ]
              ],
              [
                sym("f_old"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("os"), 0n],
                    [sym("u>="), sym("ob"), sym("os")],
                    [sym("u<="), sym("ob"), sym("oe")]
                  ],
                  [sym("-"), sym("oe"), sym("ob")],
                  0n
                ]
              ],
              [
                sym("f_alt"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("as"), 0n], [sym("u>"), sym("ae"), sym("as")]],
                  [sym("-"), sym("ae"), sym("as")],
                  0n
                ]
              ],
              [sym("live0"), sym("i64"), [sym("tc-load"), sym("gc-bytes-live")]],
              [
                sym("thr0"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("u>"), sym("live0"), 4611686018427387903n],
                  4611686018427387903n,
                  [sym("shl"), sym("live0"), 1n]
                ]
              ],
              [sym("thr"), sym("i64"), [sym("if"), [sym("u>"), sym("thr0"), 8388608n], sym("thr0"), 8388608n]],
              [
                sym("delta_old"),
                sym("i64"),
                [sym("if"), [sym("u>"), sym("u_old"), sym("live0")], [sym("-"), sym("u_old"), sym("live0")], 0n]
              ],
              [
                sym("delta_tot"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("u>"), sym("u_nur"), [sym("-"), 9223372036854775807n, sym("delta_old")]],
                  9223372036854775807n,
                  [sym("+"), sym("u_nur"), sym("delta_old")]
                ]
              ],
              [
                sym("need_gc"),
                sym("b1"),
                [
                  sym("and"),
                  [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                  [sym("u>"), sym("delta_tot"), sym("thr")]
                ]
              ],
              [
                sym("ep"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                  1n
                ]
              ],
              [
                sym("need_trim"),
                sym("b1"),
                [
                  sym("and"),
                  [
                    sym("!="),
                    sym("ep"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70136n]], 0n]
                  ],
                  [
                    sym("or"),
                    [sym("u>"), sym("f_nur"), 8388608n],
                    [sym("u>"), sym("f_old"), 8388608n],
                    [sym("u>"), sym("f_alt"), 8388608n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("not"), sym("need_gc")], [sym("not"), sym("need_trim")]],
              [sym("ret")]
            ],
            [
              sym("if"),
              sym("need_gc"),
              [sym("progn"), [sym("tc-store"), sym("is-major"), 1n], [sym("call-void"), "rt_gc_run"]]
            ],
            [
              sym("let"),
              [
                [
                  sym("_n"),
                  sym("i64"),
                  [sym("call"), "rt_lib_trim_tc_unused", sym("tc"), [sym("hp-get")], 2097152n]
                ],
                [
                  sym("ep2"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                    1n
                  ]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70136n]], 0n, sym("ep2")],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_thread_trim",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [sym("win64"), [sym("ret"), 0n]],
        [sym("wasm32"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              1n
            ],
            [sym("ret"), -1n]
          ],
          [
            sym("let*"),
            [
              [
                sym("key"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
              ],
              [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0n, sym("key")]]
            ],
            [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), 0n]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040n]], 0n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072n]], 0n], 0n]
              ],
              [sym("ret"), -1n]
            ],
            [
              sym("let"),
              [
                [
                  sym("hp"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70016n]], 0n]
                ]
              ],
              [sym("ret"), [sym("call"), "rt_lib_trim_tc_unused", sym("tc"), sym("hp"), 1048576n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Return the complete list of Alien-S v2 PAL, FFI, and --lib lifecycle runtime routines. */
export function xaAirRtPalRoutines(): unknown {
  return xaAirRtPalConcat([
    xaAirRtPalVdsoResolver(),
    xaAirRtPalVdsoClock(),
    xaAirRtPalCoreRoutines(),
    xaAirRtPalFsRoutines(),
    xaAirRtPalSyncNetRoutines(),
    xaAirRtPalCompatRoutines(),
    xaAirRtPalFfiRoutines(),
    xaAirRtPalFfiScanRoutines(),
    xaAirRtPalMutBytesCore(),
    xaAirRtPalMutBytesWrite(),
    xaAirRtPalLibTrimRoutines(),
    xaAirRtPalLibRoutines()
  ]);
}

