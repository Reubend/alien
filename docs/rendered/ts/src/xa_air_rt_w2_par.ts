// [Alien pure view (ts) | 47 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}

/** Stage-0 tail-recursive list append preserving element order without stack growth. */
export function xaAirRtW2pAppend(xs: unknown, ys: unknown): unknown {
  return xaObjWasmBs(reverse(xs), ys);
}

/** Tail-recursively folds a list of routine groups into a single reversed accumulator. */
export function xaAirRtW2pConcatRev(groups: unknown, acc: unknown): unknown {
  if ((groups === null)) {
    return acc;
  } else {
    return xaAirRtW2pConcatRev(tail(groups), xaObjWasmBs(head(groups), acc));
  }
}

/** Flattens Wave 2 Parallel routine-group lists in declaration order. */
export function xaAirRtW2pConcat(groups: unknown): unknown {
  return reverse(xaAirRtW2pConcatRev(groups, null));
}

/**
 * Builds the 256-byte ASCII lowercase map rt_intern_buf_ptr folds 1..4-byte names through (A-Z -> a-z, every
 * other byte unchanged, matching rt_w2p_copy_lower) in reverse countdown order.
 */
export function xaAirRtW2pLc256Rev(i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaAirRtW2pLc256Rev((i - 1n), cons((((i < 65n) || (i > 90n)) ? i : (i + 32n)), acc));
  }
}

/** Appends 8 little-endian mask bytes for one entry of rt_d_w2p_mask8 (low k bytes 255, high 8-k bytes 0). */
export function xaAirRtW2pMask8EntryRev(k: unknown, b: unknown, acc: unknown): unknown {
  if ((b < 0n)) {
    return acc;
  } else {
    return xaAirRtW2pMask8EntryRev(k, (b - 1n), cons(((b < k) ? 255n : 0n), acc));
  }
}

/** Builds the 64-byte little-endian u64 mask table rt_d_w2p_mask8[0..7] = (1 << (8*k)) - 1 for branchless 1..7B loads. */
export function xaAirRtW2pMask8Rev(k: unknown, acc: unknown): unknown {
  if ((k < 0n)) {
    return acc;
  } else {
    return xaAirRtW2pMask8Rev((k - 1n), xaAirRtW2pMask8EntryRev(k, 7n, acc));
  }
}

/**
 * Public export returning Wave 2 Parallel static (data ...) forms: actor/future/network errors,
 * monitor/result symbols, ALNODE02 handshake tags, /proc or /sys paths, and the symbol-interning lowercase/mask maps.
 */
export function xaAirRtW2pData(): unknown {
  return cons(
    [sym("data"), "rt_d_w2p_lc256", "raw", xaAirRtW2pLc256Rev(255n, null)],
    cons(
      [sym("data"), "rt_d_w2p_mask8", "raw", xaAirRtW2pMask8Rev(7n, null)],
      [
        [sym("data"), "rt_d_w2p_msg_not_pid", "string", "Expected pid\n"],
        [
          sym("data"),
          "rt_d_w2p_msg_pid_rng",
          "string",
          "make-pid expects node and local ids in 0..4294967295\n"
        ],
        [sym("data"), "rt_d_w2p_msg_not_fut", "string", "Expected future\n"],
        [sym("data"), "rt_d_w2p_msg_msg_err", "string", "Message encoding/decoding error"],
        [sym("data"), "rt_d_w2p_msg_unser", "string", "Unserializable message value\n"],
        [sym("data"), "rt_d_w2p_msg_clone_err", "string", "Thread spawn/pool error"],
        [sym("data"), "rt_d_w2p_msg_jit_spawn", "string", "spawn is not allowed inside xa-jit-call"],
        [sym("data"), "rt_d_w2p_spawn_list", "string", "spawn: expected proper list, got "],
        [sym("data"), "rt_d_w2p_msg_net_err", "string", "Actor network error"],
        [sym("data"), "rt_d_w2p_msg_sb_fut", "string", "Cannot force pending future inside sandbox"],
        [
          sym("data"),
          "rt_d_w2p_msg_cookie",
          "string",
          "node-listen/node-connect require env ALIEN_NODE_COOKIE (shared secret, 16..256 bytes)\n"
        ],
        [
          sym("data"),
          "rt_d_w2p_msg_bind",
          "string",
          "ALIEN_NODE_BIND must be a dotted-quad IPv4 address (node-listen binds 127.0.0.1 by default)\n"
        ],
        [
          sym("data"),
          "rt_d_w2p_msg_nc_cap",
          "string",
          "node-connect: listener closed or refused the connection (listener at capacity, or not an Alien node); retry later\n"
        ],
        [
          sym("data"),
          "rt_d_w2p_msg_nc_to",
          "string",
          "node-connect: timed out waiting for the listener's handshake greeting (not an Alien node, or listener overloaded)\n"
        ],
        [
          sym("data"),
          "rt_d_w2p_msg_nc_sh",
          "string",
          "node-connect: truncated handshake greeting (listener closed the connection or timed out mid-greeting; not an Alien node?)\n"
        ],
        [
          sym("data"),
          "rt_d_w2p_msg_nc_rst",
          "string",
          "node-connect: network error while reading the listener's handshake greeting (connection reset)\n"
        ],
        [
          sym("data"),
          "rt_d_w2p_msg_auth",
          "string",
          "node-connect: peer failed ALIEN_NODE_COOKIE authentication (wrong cookie, not an Alien node, or handshake timeout)\n"
        ],
        [
          sym("data"),
          "rt_d_w2p_msg_id0",
          "string",
          "node-listen/node-connect: node ids 0 (the local alias of pids minted before node-listen) and 4294967295 (unroutable remote pids) are reserved; use 1..4294967294\n"
        ],
        [
          sym("data"),
          "rt_d_w2p_msg_xfer_big",
          "string",
          "Task value too large to transfer between threads (over 512 MiB)\n"
        ],
        [
          sym("data"),
          "rt_d_w2p_msg_xfer_cell",
          "string",
          "Task value holds a mutable cell and cannot be transferred between threads\n"
        ],
        [sym("data"), "rt_d_w2p_msg_xfer_bad", "string", "Task value has a corrupt object header\n"],
        [
          sym("data"),
          "rt_d_w2p_eb_escape",
          "string",
          "ext-bytes: cannot escape thread-local host-mapped view\n"
        ],
        [sym("data"), "rt_d_w2p_msg_intern_heap", "string", "rt_intern_buf: on-heap buffer > 512 bytes"],
        [sym("data"), "rt_d_w2p_sym_ok", "string", "ok"],
        [sym("data"), "rt_d_w2p_sym_err", "string", "err"],
        [sym("data"), "rt_d_w2p_sym_down", "string", "down"],
        [sym("data"), "rt_d_w2p_sym_normal", "string", "normal"],
        [sym("data"), "rt_d_w2p_sym_error", "string", "error"],
        [sym("data"), "rt_d_w2p_sym_noproc", "string", "noproc"],
        [sym("data"), "rt_d_w2p_nsec_magic", "raw", [65n, 76n, 78n, 79n, 68n, 69n, 48n, 50n]],
        [sym("data"), "rt_d_w2p_nsec_lbl_c", "raw", [65n, 76n, 78n, 79n, 68n, 69n, 45n, 67n]],
        [sym("data"), "rt_d_w2p_nsec_lbl_s", "raw", [65n, 76n, 78n, 79n, 68n, 69n, 45n, 83n]],
        [sym("data"), "rt_d_w2p_env_cookie", "raw", "ALIEN_NODE_COOKIE="],
        [sym("data"), "rt_d_w2p_env_bind", "raw", "ALIEN_NODE_BIND="],
        [sym("data"), "rt_d_w2p_env_max_workers", "raw", "ALIEN_POOL_MAX_WORKERS="],
        [sym("data"), "rt_d_w2p_thread_status", "raw", "/proc/thread-self/status"],
        [sym("data"), "rt_d_w2p_cpu_online", "raw", "/sys/devices/system/cpu/online"],
        [sym("data"), "rt_d_w2p_proc_task", "raw", "/proc/self/task/"],
        [sym("data"), "rt_d_w2p_localhost", "raw", "localhost"]
      ]
    )
  );
}

/**
 * Alien-S let* bindings for t = w & 0x7f.. and out = the i64 variable w with every ASCII A-Z byte lane folded to
 * a-z: the lane test ((t + 0x3f..) ^ (t + 0x25..)) & ~(w | 0x7f..) is branch-free and exact for all 256 byte
 * values (lanes >= 0x80 never fold), matching rt_w2p_copy_lower and rt_d_w2p_lc256.
 */
export function xaAirRtW2pLcBinds(w: unknown, tv: unknown, out: unknown): unknown {
  return [
    [tv, sym("i64"), [sym("and"), w, 9187201950435737471n]],
    [
      out,
      sym("i64"),
      [
        sym("or"),
        w,
        [
          sym("shr"),
          [
            sym("and"),
            [sym("xor"), [sym("+"), tv, 4557430888798830399n], [sym("+"), tv, 2676586395008836901n]],
            [sym("xor"), [sym("or"), w, 9187201950435737471n], -1n]
          ],
          2n
        ]
      ]
    ]
  ];
}

/**
 * Alien-S let* bindings of the 2..4-byte class word lw: without fold, raw little-endian bytes (using a masked i32
 * load for k=3 when str-safe guarantees an Alien string with NUL terminator); with fold, SWAR-lowercased in place.
 */
export function xaAirRtW2pClsBinds(fold: unknown, strSafe: unknown, k: unknown): unknown {
  const rawExpr = ((k === 2n) ? [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 0n]] : ((k === 3n) ? (
    al_truthy(strSafe)
      ? [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]], 16777215n]
      : [
        sym("or"),
        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 0n]],
        [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 2n]], 16n]
      ]
  ) : [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]]));
  if (al_truthy(fold)) {
    return cons([sym("w"), sym("i64"), rawExpr], xaAirRtW2pLcBinds(sym("w"), sym("t1"), sym("lw")));
  } else {
    return [[sym("lw"), sym("i64"), rawExpr]];
  }
}

/**
 * Alien-S statements probing the symbol table with hash h bound by the enclosing let*: load the bucket head (plain
 * indexed load on x86-64, whose loads already have acquire order; load-acq elsewhere), filter each node by its
 * inline 64-bit hash [cur+16] == h before chasing nvp = [cur+8] (eliminating name-string cache misses on collisions).
 * When `peel` is non-nil (hot raw paths), peel the head node so first-hit lookups fall straight through.
 */
export function xaAirRtW2pSymProbeOpt(peel: unknown, match: unknown, miss: unknown): unknown {
  const probe = [
    sym("if"),
    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n], sym("h")],
    [
      sym("let"),
      [
        [
          sym("nvp"),
          sym("ptr"),
          [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
        ]
      ],
      [sym("if"), match, [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 3n]]]]
    ]
  ];
  const next = [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]];
  return [
    [
      sym("impl"),
      [
        sym("x86-64"),
        [
          sym("set!"),
          sym("cur"),
          [
            sym("loadx"),
            sym("i64"),
            [
              sym("i64->ptr"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
            ],
            [sym("and"), sym("h"), 16383n],
            8n,
            0n
          ]
        ]
      ],
      [
        sym("portable"),
        [
          sym("set!"),
          sym("cur"),
          [
            sym("load-acq"),
            sym("i64"),
            [
              sym("i64->ptr"),
              [
                sym("+"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n],
                [sym("shl"), [sym("and"), sym("h"), 16383n], 3n]
              ]
            ],
            0n
          ]
        ]
      ]
    ],
    (
      al_truthy(peel)
        ? [
          sym("if"),
          [sym("!="), sym("cur"), 0n],
          [sym("progn"), probe, next, [sym("while"), [sym("!="), sym("cur"), 0n], probe, next]]
        ]
        : [sym("while"), [sym("!="), sym("cur"), 0n], probe, next]
    ),
    miss
  ];
}

/** Default hot symbol-table probe with peeled head node. */
export function xaAirRtW2pSymProbe(match: unknown, miss: unknown): unknown {
  return xaAirRtW2pSymProbeOpt(true, match, miss);
}

/** Alien-S let* bindings computing `out` = non-zero iff any byte lane of qword `w` is an ASCII uppercase letter A-Z. */
export function xaAirRtW2pUpBinds(w: unknown, tv: unknown, out: unknown): unknown {
  return [
    [tv, sym("i64"), [sym("and"), w, 9187201950435737471n]],
    [
      out,
      sym("i64"),
      [
        sym("and"),
        [sym("xor"), [sym("+"), tv, 4557430888798830399n], [sym("+"), tv, 2676586395008836901n]],
        [sym("xor"), [sym("or"), w, 9187201950435737471n], -1n]
      ]
    ]
  ];
}

/**
 * Miss statement of a class lookup: case-folding lookups insert directly through rt_intern_buf_miss; raw lookups
 * tailcall compact cold helpers (rt_w2p_short_miss / rt_w2p_long_miss) that check ASCII A-Z once instead of
 * duplicating SWAR uppercase checks into every length arm, keeping hot lookup routines compact for I-cache and ELF diet.
 */
export function xaAirRtW2pClsMiss(fold: unknown, nlen: unknown, twin: unknown, upKind: unknown): unknown {
  const ins = [
    sym("tailcall"),
    "rt_intern_buf_miss",
    [sym("ptr->i64"), sym("bp")],
    nlen,
    [sym("and"), sym("h"), 16383n],
    sym("h")
  ];
  const retry = [sym("tailcall"), twin, [sym("ptr->i64"), sym("bp")], sym("n")];
  if (al_truthy(fold)) {
    return ins;
  } else if (al_equal(upKind, sym("byte"))) {
    return [sym("if"), [sym("u<"), [sym("-"), sym("lw"), 65n], 26n], retry, ins];
  } else if (al_equal(upKind, sym("w1"))) {
    return [sym("tailcall"), "rt_w2p_short_miss", [sym("ptr->i64"), sym("bp")], nlen, sym("lw"), sym("h")];
  } else if (al_equal(upKind, sym("w2"))) {
    return [
      sym("tailcall"),
      "rt_w2p_long_miss",
      [sym("ptr->i64"), sym("bp")],
      sym("n"),
      sym("lw"),
      sym("b"),
      sym("h")
    ];
  } else {
    return retry;
  }
}

/**
 * One 1-imul keyed bijective lookup for 0..4B classes (where input fits in 32 bits and multiplier y is independent
 * of input bytes, so m = (x_expr ^ seed) * (y_expr | 1), h = m ^ (m >> 32) achieves full SAC avalanche across all
 * bucket/HAMT bits without 128-bit mul/umulh), then probes the bucket for `match` or runs `miss`.
 */
export function xaAirRtW2pSymLookupShort(peel: unknown, binds: unknown, xExpr: unknown, yExpr: unknown, match: unknown, miss: unknown): unknown {
  return cons(
    sym("let*"),
    cons(
      xaAirRtW2pAppend(binds, [
        [
          sym("seed"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
        ],
        [sym("hm"), sym("i64"), [sym("*"), [sym("xor"), xExpr, sym("seed")], [sym("or"), yExpr, 1n]]],
        [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32n]]],
        [sym("cur"), sym("i64"), 0n]
      ]),
      xaAirRtW2pSymProbeOpt(peel, match, miss)
    )
  );
}

/**
 * One 128-bit wymix lookup for 5..16B names (64-bit packed inputs needing full 128-bit product mixing):
 * m = wymix(lw ^ seed, y), h = m ^ (m >> 32), then probes the bucket for `match` or runs `miss`.
 */
export function xaAirRtW2pSymLookup(peel: unknown, binds: unknown, y: unknown, match: unknown, miss: unknown): unknown {
  return cons(
    sym("let*"),
    cons(
      xaAirRtW2pAppend(binds, [
        [
          sym("seed"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
        ],
        [sym("x"), sym("i64"), [sym("xor"), sym("lw"), sym("seed")]],
        [sym("y"), sym("i64"), y],
        [
          sym("hm"),
          sym("i64"),
          [sym("xor"), [sym("*"), sym("x"), sym("y")], [sym("umulh"), sym("x"), sym("y")]]
        ],
        [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32n]]],
        [sym("cur"), sym("i64"), 0n]
      ]),
      xaAirRtW2pSymProbeOpt(peel, match, miss)
    )
  );
}

/** Match test of the 1..4-byte classes: the stored name has length nlen and its word `sword` equals lw. */
export function xaAirRtW2pSymMatch(nlen: unknown, sword: unknown): unknown {
  return [
    sym("and"),
    [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6n], nlen],
    [sym("=="), sword, sym("lw")]
  ];
}

/**
 * Alien-S dispatch over length classes 0..7 for bp and n < 8 (when long-opt is non-nil, n >= 8 branches to long-opt).
 * 0..4B hashes lw with 1-imul keyed mix; 5..7B packs the overlapping u32 halves into 64-bit lw and hashes with
 * 128-bit wymix(lw ^ seed, seed + K + n) for unbiased SAC across all bits; fold=t SWAR-lowercases first.
 */
export function xaAirRtW2pInternShortClasses(fold: unknown, strSafe: unknown, longOpt: unknown): unknown {
  const peel = ((!al_truthy(fold)) ? strSafe : null);
  const cls47 = [
    sym("if"),
    [sym("=="), sym("n"), 4n],
    xaAirRtW2pSymLookupShort(peel, xaAirRtW2pClsBinds(fold, strSafe, 4n), sym("lw"), [sym("+"), sym("seed"), 2135587865n], xaAirRtW2pSymMatch(4n, [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nvp"), 14n]]), xaAirRtW2pClsMiss(fold, 4n, "rt_w2p_intern_fold", sym("w1"))),
    xaAirRtW2pSymLookup(peel, (
      al_truthy(fold)
        ? cons(
          [
            sym("w0"),
            sym("i64"),
            [
              sym("or"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]],
              [
                sym("shl"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("ptr+"), sym("bp"), sym("n")], -4n]],
                32n
              ]
            ]
          ],
          xaAirRtW2pLcBinds(sym("w0"), sym("t1"), sym("lw"))
        )
        : [
          [
            sym("lw"),
            sym("i64"),
            [
              sym("or"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]],
              [
                sym("shl"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("ptr+"), sym("bp"), sym("n")], -4n]],
                32n
              ]
            ]
          ]
        ]
    ), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861n], [
      sym("and"),
      [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6n], sym("n")],
      [
        sym("=="),
        [
          sym("or"),
          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nvp"), 14n]],
          [
            sym("shl"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("ptr+"), sym("nvp"), sym("n")], 10n]],
            32n
          ]
        ],
        sym("lw")
      ]
    ], xaAirRtW2pClsMiss(fold, sym("n"), "rt_w2p_intern_fold", sym("w1")))
  ];
  return [
    sym("if"),
    [sym("u<"), sym("n"), 4n],
    [
      sym("if"),
      [sym("=="), sym("n"), 3n],
      xaAirRtW2pSymLookupShort(peel, xaAirRtW2pClsBinds(fold, strSafe, 3n), sym("lw"), [sym("+"), sym("seed"), 2135587864n], xaAirRtW2pSymMatch(3n, [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nvp"), 14n]]), xaAirRtW2pClsMiss(fold, 3n, "rt_w2p_intern_fold", sym("w1"))),
      [
        sym("if"),
        [sym("=="), sym("n"), 2n],
        xaAirRtW2pSymLookupShort(peel, xaAirRtW2pClsBinds(fold, strSafe, 2n), sym("lw"), [sym("+"), sym("seed"), 2135587863n], xaAirRtW2pSymMatch(2n, [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nvp"), 14n]], 65535n]), xaAirRtW2pClsMiss(fold, 2n, "rt_w2p_intern_fold", sym("w1"))),
        [
          sym("if"),
          [sym("=="), sym("n"), 0n],
          [sym("tailcall"), "rt_w2p_intern_empty", [sym("ptr->i64"), sym("bp")]],
          [
            sym("let"),
            [
              [
                sym("lw"),
                sym("i64"),
                (
                  al_truthy(fold)
                    ? [
                      sym("zext"),
                      sym("i64"),
                      [
                        sym("loadx"),
                        sym("i8"),
                        [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w2p_lc256"]]],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 0n]],
                        1n,
                        0n
                      ]
                    ]
                    : [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 0n]]
                )
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("lw"), 116n],
              [
                sym("let"),
                [[sym("tv"), sym("i64"), [sym("val->i64"), [sym("true")]]]],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("tv"), 0n], [sym("!="), sym("tv"), 7n]],
                  [sym("ret"), [sym("i64->val"), sym("tv")]]
                ]
              ]
            ],
            xaAirRtW2pSymLookupShort(peel, null, sym("lw"), [sym("+"), sym("seed"), 2135587862n], xaAirRtW2pSymMatch(1n, [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("nvp"), 14n]]), xaAirRtW2pClsMiss(fold, 1n, "rt_w2p_intern_fold", sym("byte")))
          ]
        ]
      ]
    ],
    ((longOpt === null) ? cls47 : [sym("if"), [sym("u>="), sym("n"), 8n], longOpt, cls47])
  ];
}

/**
 * rt_w2p_intern_ptr_core (fold nil), the lock-free bucket-table lookup behind arbitrary-buffer interning, and its
 * case-folding twin rt_w2p_intern_fold (fold t): n >= 8 routes to rt_intern_buf_long / rt_w2p_intern_long_fold.
 */
export function xaAirRtW2pInternPtrRoutine(fold: unknown): unknown {
  return [
    sym("routine"),
    (al_truthy(fold) ? "rt_w2p_intern_fold" : "rt_w2p_intern_ptr_core"),
    [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]]],
      xaAirRtW2pInternShortClasses(fold, null, [
        sym("tailcall"),
        (al_truthy(fold) ? "rt_w2p_intern_long_fold" : "rt_intern_buf_long"),
        [sym("ptr->i64"), sym("bp")],
        sym("n")
      ])
    ]
  ];
}

/**
 * rt_w2p_intern_str_short: compact frameless 2-arg n < 8 bucket-table lookup for known Alien string buffers
 * (miss path of rt_str_range_to_sym); omits n >= 8 and uses a masked 32-bit load for n == 3.
 */
export function xaAirRtW2pInternStrShortRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w2p_intern_str_short",
    [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]]],
      xaAirRtW2pInternShortClasses(null, true, null)
    ]
  ];
}

/**
 * rt_str_range_to_sym, the fused (sym (slice s i j)) entry (overrides W1): frameless tag/bounds checks and
 * zero-taken-jump fall-through direct-mapped 1..7B cache hit (TC+81920, 1024x16B); 8..512B tailcalls
 * rt_intern_buf_long (probing C2 8..16B at TC+98304 and C3 17..32B at TC+106496).
 */
export function xaAirRtW2pSrsymRoutine(): unknown {
  return [
    sym("routine"),
    "rt_str_range_to_sym",
    [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("p"), sym("i64"), [sym("+"), [sym("val->i64"), sym("s")], 14n]],
        [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
        [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("or"), sym("p"), [sym("or"), sym("wi"), sym("wj")]], 7n], 0n],
        [
          sym("tailcall"),
          "rt_w2p_srsym_slow",
          [sym("i64->val"), [sym("-"), sym("p"), 14n]],
          [sym("i64->val"), sym("wi")],
          [sym("i64->val"), sym("wj")]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], -8n]],
          [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
          [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("u>"), sym("si"), sym("sj")], [sym("u>"), sym("sj"), sym("slen")]],
          [
            sym("tailcall"),
            "rt_w2p_srsym_slow",
            [sym("i64->val"), [sym("-"), sym("p"), 14n]],
            [sym("i64->val"), sym("wi")],
            [sym("i64->val"), sym("wj")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("n"), sym("i64"), [sym("-"), sym("sj"), sym("si")]],
            [sym("buf"), sym("i64"), [sym("+"), sym("p"), sym("si")]]
          ],
          [
            sym("if"),
            [sym("u>="), [sym("-"), sym("n"), 1n], 7n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("u<="), [sym("-"), sym("n"), 8n], 504n],
                [sym("tailcall"), "rt_intern_buf_long", sym("buf"), sym("n")]
              ],
              [sym("if"), [sym("=="), sym("n"), 0n], [sym("tailcall"), "rt_w2p_intern_empty", sym("buf")]],
              [
                sym("tailcall"),
                "rt_w2p_srsym_slow",
                [sym("i64->val"), [sym("-"), sym("p"), 14n]],
                [sym("i64->val"), sym("wi")],
                [sym("i64->val"), sym("wj")]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), [sym("+"), sym("si"), 8n], sym("slen")],
            [sym("tailcall"), "rt_w2p_intern_str_short", sym("buf"), sym("n")]
          ],
          [
            sym("let*"),
            [
              [sym("raw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("buf")], 0n]],
              [
                sym("mask"),
                sym("i64"),
                [
                  sym("loadx"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w2p_mask8"]]],
                  sym("n"),
                  8n,
                  0n
                ]
              ],
              [
                sym("key"),
                sym("i64"),
                [sym("or"), [sym("and"), sym("raw"), sym("mask")], [sym("shl"), sym("n"), 56n]]
              ],
              [
                sym("off"),
                sym("i64"),
                [sym("and"), [sym("shr"), [sym("*"), sym("key"), -7046029254386353131n], 50n], 16368n]
              ],
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [
                sym("ep"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                  1n
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712n]], 0n],
                sym("ep")
              ],
              [sym("tailcall"), "rt_w2p_sym_c1_miss", sym("buf"), sym("n"), sym("key"), sym("off")]
            ],
            [
              sym("let"),
              [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 81920n], sym("off")]]]],
              [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), sym("ent"), 0n], sym("key")],
                [sym("tailcall"), "rt_w2p_sym_c1_miss", sym("buf"), sym("n"), sym("key"), sym("off")]
              ],
              [sym("ret"), [sym("load"), sym("val"), sym("ent"), 8n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * rt_w2p_intern_long_core (fold nil) and its case-folding twin rt_w2p_intern_long_fold (fold t), frameless 2-arg
 * 8..16-byte bucket-table lookups hashing lw = q[0], b = q[n-8] with [cur+16]==h filter and lowercase skip-fold.
 */
export function xaAirRtW2pInternLongRoutine(fold: unknown): unknown {
  return [
    sym("routine"),
    (al_truthy(fold) ? "rt_w2p_intern_long_fold" : "rt_w2p_intern_long_core"),
    [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]]],
      [
        sym("if"),
        [sym("u>"), sym("n"), 16n],
        [
          sym("tailcall"),
          (al_truthy(fold) ? "rt_w2p_intern_xlong_fold" : "rt_w2p_intern_xlong"),
          [sym("ptr->i64"), sym("bp")],
          sym("n")
        ]
      ],
      xaAirRtW2pSymLookup(al_bool((!al_truthy(fold))), (
        al_truthy(fold)
          ? cons(
            [sym("wa"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0n]],
            xaAirRtW2pAppend(xaAirRtW2pLcBinds(sym("wa"), sym("ta"), sym("lw")), cons(
              [sym("wb"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8n]],
              xaAirRtW2pLcBinds(sym("wb"), sym("tb"), sym("b"))
            ))
          )
          : [
            [sym("lw"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0n]],
            [sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8n]]
          ]
      ), [sym("xor"), sym("b"), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861n]], [
        sym("and"),
        [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6n], sym("n")],
        [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 14n], sym("lw")],
        [sym("=="), [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6n], sym("b")]
      ], xaAirRtW2pClsMiss(fold, sym("n"), "rt_w2p_intern_long_fold", sym("w2")))
    ]
  ];
}

/** Final let* bindings of the n >= 17-byte hash, from the last two qwords la and lb and the absorbed acc. */
export function xaAirRtW2pSymHashTail(): unknown {
  return [
    [sym("xa"), sym("i64"), [sym("xor"), sym("la"), sym("seed")]],
    [sym("yb"), sym("i64"), [sym("xor"), sym("lb"), sym("acc")]],
    [
      sym("hm"),
      sym("i64"),
      [sym("xor"), [sym("*"), sym("xa"), sym("yb")], [sym("umulh"), sym("xa"), sym("yb")]]
    ],
    [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32n]]]
  ];
}

/**
 * Alien-S let* binding h, the keyed wymix hash of the n >= 17-byte name at buf, around `body`: acc = seed + K + n
 * absorbs each prefix qword before the last 16 bytes via keyed 128-bit wymix(acc, q ^ seed), then finishes with
 * 128-bit keyed wymix(q[n-16] ^ seed, q[n-8] ^ acc), h = m ^ (m >> 32).
 */
export function xaAirRtW2pSymHashLet(fold: unknown, body: unknown): unknown {
  return [
    sym("let*"),
    [
      [
        sym("seed"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
      ],
      [sym("acc"), sym("i64"), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861n]],
      [sym("p"), sym("i64"), sym("buf")],
      [sym("e"), sym("i64"), [sym("+"), sym("buf"), [sym("-"), sym("n"), 16n]]]
    ],
    [
      sym("while"),
      [sym("u<"), sym("p"), sym("e")],
      [
        sym("let*"),
        (
          al_truthy(fold)
            ? cons(
              [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]],
              xaAirRtW2pAppend(xaAirRtW2pLcBinds(sym("w"), sym("t1"), sym("lw")), [[sym("x"), sym("i64"), [sym("xor"), sym("lw"), sym("seed")]]])
            )
            : [
              [
                sym("x"),
                sym("i64"),
                [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n], sym("seed")]
              ]
            ]
        ),
        [
          sym("set!"),
          sym("acc"),
          [sym("xor"), [sym("*"), sym("acc"), sym("x")], [sym("umulh"), sym("acc"), sym("x")]]
        ],
        [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]]
      ]
    ],
    cons(
      sym("let*"),
      cons(
        (
          al_truthy(fold)
            ? cons(
              [sym("wa"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0n]],
              xaAirRtW2pAppend(xaAirRtW2pLcBinds(sym("wa"), sym("ta"), sym("la")), cons(
                [sym("wb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 8n]],
                xaAirRtW2pAppend(xaAirRtW2pLcBinds(sym("wb"), sym("tb"), sym("lb")), xaAirRtW2pSymHashTail())
              ))
            )
            : cons(
              [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0n]],
              cons(
                [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 8n]],
                xaAirRtW2pSymHashTail()
              )
            )
        ),
        body
      )
    )
  ];
}

/** rt_w2p_sym_hash, the case-folding n >= 17-byte name hash (rt_w2p_intern_xlong_fold and the cold string->symbol path). */
export function xaAirRtW2pSymHashRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w2p_sym_hash",
    [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    xaAirRtW2pSymHashLet(true, [[sym("ret"), sym("h")]])
  ];
}

/**
 * rt_w2p_intern_xlong_core: compact frameless 2-arg bucket lookup for 17..32B names (miss path of C3 cache).
 * Handles 17..24B (3 qwords, 0 loops) and 25..32B (4 qwords, 0 loops) with [cur+16]==h filtering and zero spills.
 */
export function xaAirRtW2pInternXlongCoreRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w2p_intern_xlong_core",
    [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("u<="), sym("n"), 24n],
      [
        sym("let*"),
        [
          [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
          [
            sym("seed"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
          ],
          [sym("acc0"), sym("i64"), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861n]],
          [sym("x0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("bp"), 0n], sym("seed")]],
          [
            sym("acc1"),
            sym("i64"),
            [sym("xor"), [sym("*"), sym("acc0"), sym("x0")], [sym("umulh"), sym("acc0"), sym("x0")]]
          ],
          [sym("e"), sym("ptr"), [sym("ptr+"), sym("bp"), [sym("-"), sym("n"), 16n]]],
          [sym("xa"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("e"), 0n], sym("seed")]],
          [sym("yb"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("e"), 8n], sym("acc1")]],
          [
            sym("hm"),
            sym("i64"),
            [sym("xor"), [sym("*"), sym("xa"), sym("yb")], [sym("umulh"), sym("xa"), sym("yb")]]
          ],
          [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32n]]],
          [sym("cur"), sym("i64"), 0n]
        ],
        cons(
          sym("progn"),
          xaAirRtW2pSymProbeOpt(null, [
            sym("and"),
            [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6n], sym("n")],
            [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 14n], [sym("load"), sym("i64"), sym("bp"), 0n]],
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], -2n],
              [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -16n]
            ],
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6n],
              [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8n]
            ]
          ], [sym("tailcall"), "rt_w2p_xlong_miss", [sym("ptr->i64"), sym("bp")], sym("n"), sym("h")])
        )
      ],
      [
        sym("let*"),
        [
          [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
          [
            sym("seed"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
          ],
          [sym("acc0"), sym("i64"), [sym("+"), [sym("+"), sym("seed"), sym("n")], 2135587861n]],
          [sym("x0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("bp"), 0n], sym("seed")]],
          [
            sym("acc1"),
            sym("i64"),
            [sym("xor"), [sym("*"), sym("acc0"), sym("x0")], [sym("umulh"), sym("acc0"), sym("x0")]]
          ],
          [sym("x1"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("bp"), 8n], sym("seed")]],
          [
            sym("acc2"),
            sym("i64"),
            [sym("xor"), [sym("*"), sym("acc1"), sym("x1")], [sym("umulh"), sym("acc1"), sym("x1")]]
          ],
          [sym("e"), sym("ptr"), [sym("ptr+"), sym("bp"), [sym("-"), sym("n"), 16n]]],
          [sym("xa"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("e"), 0n], sym("seed")]],
          [sym("yb"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("e"), 8n], sym("acc2")]],
          [
            sym("hm"),
            sym("i64"),
            [sym("xor"), [sym("*"), sym("xa"), sym("yb")], [sym("umulh"), sym("xa"), sym("yb")]]
          ],
          [sym("h"), sym("i64"), [sym("xor"), sym("hm"), [sym("shr"), sym("hm"), 32n]]],
          [sym("cur"), sym("i64"), 0n]
        ],
        cons(
          sym("progn"),
          xaAirRtW2pSymProbeOpt(null, [
            sym("and"),
            [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6n], sym("n")],
            [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 14n], [sym("load"), sym("i64"), sym("bp"), 0n]],
            [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 22n], [sym("load"), sym("i64"), sym("bp"), 8n]],
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], -2n],
              [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -16n]
            ],
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6n],
              [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8n]
            ]
          ], [sym("tailcall"), "rt_w2p_xlong_miss", [sym("ptr->i64"), sym("bp")], sym("n"), sym("h")])
        )
      ]
    ]
  ];
}

/**
 * Compact cold raw-miss helpers shared across 2..7B, 8..16B, and 17..32B symbol lookups: skip the redundant
 * case-folding bucket walk whenever the input bytes contain zero ASCII A-Z characters.
 */
export function xaAirRtW2pRawMissRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_short_miss",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("lw"), sym("i64")], [sym("h"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        xaAirRtW2pUpBinds(sym("lw"), sym("tu1"), sym("up1")),
        [
          sym("if"),
          [sym("=="), sym("up1"), 0n],
          [
            sym("tailcall"),
            "rt_intern_buf_miss",
            sym("buf"),
            sym("n"),
            [sym("and"), sym("h"), 16383n],
            sym("h")
          ],
          [sym("tailcall"), "rt_w2p_intern_fold", sym("buf"), sym("n")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_long_miss",
      [
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("lw"), sym("i64")],
        [sym("b"), sym("i64")],
        [sym("h"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        xaAirRtW2pAppend(xaAirRtW2pUpBinds(sym("lw"), sym("tu1"), sym("up1")), xaAirRtW2pUpBinds(sym("b"), sym("tu2"), sym("up2"))),
        [
          sym("if"),
          [sym("=="), [sym("or"), sym("up1"), sym("up2")], 0n],
          [
            sym("tailcall"),
            "rt_intern_buf_miss",
            sym("buf"),
            sym("n"),
            [sym("and"), sym("h"), 16383n],
            sym("h")
          ],
          [sym("tailcall"), "rt_w2p_intern_long_fold", sym("buf"), sym("n")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xlong_miss",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("h"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("p"), sym("i64"), sym("buf")],
          [sym("e"), sym("i64"), [sym("+"), sym("buf"), [sym("-"), sym("n"), 8n]]]
        ],
        [
          sym("while"),
          [sym("u<"), sym("p"), sym("e")],
          [
            sym("let*"),
            cons(
              [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]],
              xaAirRtW2pUpBinds(sym("w"), sym("tu"), sym("u"))
            ),
            [
              sym("if"),
              [sym("!="), sym("u"), 0n],
              [sym("tailcall"), "rt_w2p_intern_xlong_fold", sym("buf"), sym("n")]
            ]
          ],
          [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]]
        ],
        [
          sym("let*"),
          cons(
            [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0n]],
            xaAirRtW2pUpBinds(sym("w"), sym("tu"), sym("u"))
          ),
          [
            sym("if"),
            [sym("=="), sym("u"), 0n],
            [
              sym("tailcall"),
              "rt_intern_buf_miss",
              sym("buf"),
              sym("n"),
              [sym("and"), sym("h"), 16383n],
              sym("h")
            ],
            [sym("tailcall"), "rt_w2p_intern_xlong_fold", sym("buf"), sym("n")]
          ]
        ]
      ]
    ]
  ];
}

/** rt_w2p_intern_xlong, the frameless n >= 17 lookup: 17..32B tailcalls loop-free hash-filtered rt_w2p_intern_xlong_core. */
export function xaAirRtW2pInternXlongRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w2p_intern_xlong",
    [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("u<="), sym("n"), 32n],
      [sym("tailcall"), "rt_w2p_intern_xlong_core", sym("buf"), sym("n")]
    ],
    [
      sym("if"),
      [sym("u>"), sym("n"), 1024n],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_w2p_sb_sym_cap"]
      ]
    ],
    xaAirRtW2pSymHashLet(null, [
      [
        sym("let"),
        [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]], [sym("cur"), sym("i64"), 0n]],
        [
          sym("impl"),
          [
            sym("x86-64"),
            [
              sym("set!"),
              sym("cur"),
              [
                sym("loadx"),
                sym("i64"),
                [
                  sym("i64->ptr"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
                ],
                [sym("and"), sym("h"), 16383n],
                8n,
                0n
              ]
            ]
          ],
          [
            sym("portable"),
            [
              sym("set!"),
              sym("cur"),
              [
                sym("load-acq"),
                sym("i64"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n],
                    [sym("shl"), [sym("and"), sym("h"), 16383n], 3n]
                  ]
                ],
                0n
              ]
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
              sym("let"),
              [
                [
                  sym("nvp"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6n], sym("n")],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], -2n], sym("la")],
                    [sym("=="), [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6n], sym("lb")]
                  ],
                  [
                    sym("let"),
                    [[sym("j"), sym("i64"), 0n], [sym("jn"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), 9n], 3n]]],
                    [
                      sym("while"),
                      [sym("<"), sym("j"), sym("jn")],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [sym("loadx"), sym("i64"), sym("bp"), sym("j"), 8n, 0n],
                          [sym("loadx"), sym("i64"), sym("nvp"), sym("j"), 8n, 14n]
                        ],
                        [sym("tailcall"), "rt_w2p_intern_xlong_fold", [sym("ptr->i64"), sym("bp")], sym("n")]
                      ],
                      [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 3n]]]
                  ],
                  [sym("tailcall"), "rt_w2p_intern_xlong_fold", [sym("ptr->i64"), sym("bp")], sym("n")]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
        ],
        [sym("tailcall"), "rt_w2p_intern_xlong_fold", [sym("ptr->i64"), sym("bp")], sym("n")]
      ]
    ])
  ];
}

/**
 * Case-folding n >= 17 lookup (rt_w2p_intern_xlong's retry): hashes via rt_w2p_sym_hash, then compares each
 * qword SWAR-lowercased so mixed-case long symbols hit directly without deferring to rt_w2p_intern_ci.
 */
export function xaAirRtW2pInternXlongFoldRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w2p_intern_xlong_fold",
    [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("h"), sym("i64"), [sym("call"), "rt_w2p_sym_hash", sym("buf"), sym("n")]],
        [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
        [sym("cur"), sym("i64"), 0n]
      ],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("set!"),
            sym("cur"),
            [
              sym("loadx"),
              sym("i64"),
              [
                sym("i64->ptr"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
              ],
              [sym("and"), sym("h"), 16383n],
              8n,
              0n
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("set!"),
            sym("cur"),
            [
              sym("load-acq"),
              sym("i64"),
              [
                sym("i64->ptr"),
                [
                  sym("+"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n],
                  [sym("shl"), [sym("and"), sym("h"), 16383n], 3n]
                ]
              ],
              0n
            ]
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
            sym("let"),
            [
              [
                sym("nvp"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6n], sym("n")],
              [
                sym("let"),
                [[sym("j"), sym("i64"), 0n], [sym("jn"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), 1n], 3n]]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), sym("jn")],
                  [
                    sym("let*"),
                    cons(
                      [sym("w"), sym("i64"), [sym("loadx"), sym("i64"), sym("bp"), sym("j"), 8n, 0n]],
                      xaAirRtW2pLcBinds(sym("w"), sym("t1"), sym("lw"))
                    ),
                    [
                      sym("if"),
                      [sym("!="), sym("lw"), [sym("loadx"), sym("i64"), sym("nvp"), sym("j"), 8n, 14n]],
                      [sym("tailcall"), "rt_w2p_intern_ci", [sym("ptr->i64"), sym("bp")], sym("n"), sym("h")]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ],
                [
                  sym("let*"),
                  cons(
                    [sym("wt"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8n]],
                    xaAirRtW2pLcBinds(sym("wt"), sym("tt"), sym("lwt"))
                  ),
                  [
                    sym("if"),
                    [sym("=="), sym("lwt"), [sym("load"), sym("i64"), [sym("ptr+"), sym("nvp"), sym("n")], 6n]],
                    [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 3n]]]
                  ],
                  [sym("tailcall"), "rt_w2p_intern_ci", [sym("ptr->i64"), sym("bp")], sym("n"), sym("h")]
                ]
              ]
            ]
          ]
        ],
        [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
      ],
      [
        sym("tailcall"),
        "rt_intern_buf_miss",
        [sym("ptr->i64"), sym("bp")],
        sym("n"),
        [sym("and"), sym("h"), 16383n],
        sym("h")
      ]
    ]
  ];
}

/** Part 1 of the symbol interning tail bundle assembled by xa-air-rt-w2p-sym-tail-routines: rt_w2p_sym_c1_miss .. rt_w2p_sym_c2_miss (3 routines). */
// local
function xaAirRtW2pSymTailPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_sym_c1_miss",
      [
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("key"), sym("i64")],
        [sym("off"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("res"), sym("val"), [sym("call"), "rt_w2p_intern_str_short", sym("buf"), sym("n")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7n], 3n],
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("!="), [sym("tc-load"), sym("non-main")], 1n],
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n],
              0n
            ]
          ],
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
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
                sym("cur_ep"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("cur_ep"), sym("ep")],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("cur_ep"), 0n],
                  [
                    sym("memset"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 81920n]],
                    [sym("trunc"), sym("i8"), 0n],
                    16384n
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712n]], 0n, sym("ep")]
              ]
            ],
            [
              sym("let"),
              [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 81920n], sym("off")]]]],
              [sym("store"), sym("i64"), sym("ent"), 0n, sym("key")],
              [sym("store"), sym("val"), sym("ent"), 8n, sym("res")]
            ]
          ]
        ],
        [sym("ret"), sym("res")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sym_c1_ptr_miss",
      [
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("key"), sym("i64")],
        [sym("off"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("res"), sym("val"), [sym("call"), "rt_w2p_intern_ptr_core", sym("buf"), sym("n")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7n], 3n],
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("!="), [sym("tc-load"), sym("non-main")], 1n],
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n],
              0n
            ]
          ],
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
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
                sym("cur_ep"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("cur_ep"), sym("ep")],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("cur_ep"), 0n],
                  [
                    sym("memset"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 81920n]],
                    [sym("trunc"), sym("i8"), 0n],
                    16384n
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712n]], 0n, sym("ep")]
              ]
            ],
            [
              sym("let"),
              [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 81920n], sym("off")]]]],
              [sym("store"), sym("i64"), sym("ent"), 0n, sym("key")],
              [sym("store"), sym("val"), sym("ent"), 8n, sym("res")]
            ]
          ]
        ],
        [sym("ret"), sym("res")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sym_c2_miss",
      [
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("q0"), sym("i64")],
        [sym("q1"), sym("i64")],
        [sym("off"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("res"), sym("val"), [sym("call"), "rt_w2p_intern_long_core", sym("buf"), sym("n")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7n], 3n],
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("!="), [sym("tc-load"), sym("non-main")], 1n],
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n],
              0n
            ]
          ],
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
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
                sym("cur_ep"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("cur_ep"), sym("ep")],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("cur_ep"), 0n],
                  [
                    sym("memset"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 98304n]],
                    [sym("trunc"), sym("i8"), 0n],
                    16384n
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720n]], 0n, sym("ep")]
              ]
            ],
            [
              sym("let"),
              [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 98304n], sym("off")]]]],
              [sym("store"), sym("i64"), sym("ent"), 0n, sym("q0")],
              [sym("store"), sym("i64"), sym("ent"), 8n, sym("q1")],
              [sym("store"), sym("i64"), sym("ent"), 16n, sym("n")],
              [sym("store"), sym("val"), sym("ent"), 24n, sym("res")]
            ]
          ]
        ],
        [sym("ret"), sym("res")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sym_c3_miss",
      [
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("q0"), sym("i64")],
        [sym("q1"), sym("i64")],
        [sym("q2"), sym("i64")],
        [sym("q3"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("res"), sym("val"), [sym("call"), "rt_w2p_intern_xlong_core", sym("buf"), sym("n")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("res")], 7n], 3n],
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("!="), [sym("tc-load"), sym("non-main")], 1n],
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n],
              0n
            ]
          ],
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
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
                sym("cur_ep"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("cur_ep"), sym("ep")],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("cur_ep"), 0n],
                  [
                    sym("memset"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 98304n]],
                    [sym("trunc"), sym("i8"), 0n],
                    16384n
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720n]], 0n, sym("ep")]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("h"),
                  sym("i64"),
                  [
                    sym("*"),
                    [
                      sym("xor"),
                      [sym("xor"), sym("q0"), [sym("shl"), sym("q1"), 5n]],
                      [sym("xor"), [sym("shl"), sym("q2"), 11n], [sym("xor"), [sym("shl"), sym("q3"), 17n], sym("n")]]
                    ],
                    -7046029254386353131n
                  ]
                ],
                [sym("off"), sym("i64"), [sym("and"), [sym("shr"), sym("h"), 51n], 8128n]],
                [sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 106496n], sym("off")]]]
              ],
              [sym("store"), sym("i64"), sym("ent"), 0n, sym("q0")],
              [sym("store"), sym("i64"), sym("ent"), 8n, sym("q1")],
              [sym("store"), sym("i64"), sym("ent"), 16n, sym("q2")],
              [sym("store"), sym("i64"), sym("ent"), 24n, sym("q3")],
              [sym("store"), sym("i64"), sym("ent"), 32n, sym("n")],
              [sym("store"), sym("val"), sym("ent"), 40n, sym("res")]
            ]
          ]
        ],
        [sym("ret"), sym("res")]
      ]
    ]
  ];
}

/** Part 1b of the symbol interning tail bundle: rt_intern_buf_long, rt_intern_buf_ptr, and rt_intern_buf (3 routines). */
// local
function xaAirRtW2pSymTailPart01b(): unknown {
  return [
    [
      sym("routine"),
      "rt_intern_buf_long",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), sym("n"), 16n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("u>"), sym("n"), 32n],
            [sym("tailcall"), "rt_w2p_intern_xlong", sym("buf"), sym("n")]
          ],
          [
            sym("let*"),
            [
              [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
              [sym("q0"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0n]],
              [sym("q1"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8n]],
              [sym("q2"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -16n]],
              [sym("q3"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8n]],
              [
                sym("off"),
                sym("i64"),
                [
                  sym("and"),
                  [
                    sym("shr"),
                    [
                      sym("*"),
                      [
                        sym("xor"),
                        [sym("xor"), sym("q0"), [sym("shl"), sym("q1"), 5n]],
                        [sym("xor"), [sym("shl"), sym("q2"), 11n], [sym("xor"), [sym("shl"), sym("q3"), 17n], sym("n")]]
                      ],
                      -7046029254386353131n
                    ],
                    51n
                  ],
                  8128n
                ]
              ],
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [
                sym("ep"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                  1n
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720n]], 0n],
                sym("ep")
              ],
              [
                sym("tailcall"),
                "rt_w2p_sym_c3_miss",
                sym("buf"),
                sym("n"),
                sym("q0"),
                sym("q1"),
                sym("q2"),
                sym("q3")
              ]
            ],
            [
              sym("let"),
              [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 106496n], sym("off")]]]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), [sym("load"), sym("i64"), sym("ent"), 32n], sym("n")],
                  [sym("=="), [sym("load"), sym("i64"), sym("ent"), 0n], sym("q0")],
                  [sym("=="), [sym("load"), sym("i64"), sym("ent"), 8n], sym("q1")],
                  [sym("=="), [sym("load"), sym("i64"), sym("ent"), 16n], sym("q2")],
                  [sym("=="), [sym("load"), sym("i64"), sym("ent"), 24n], sym("q3")]
                ],
                [sym("ret"), [sym("load"), sym("val"), sym("ent"), 40n]]
              ],
              [
                sym("tailcall"),
                "rt_w2p_sym_c3_miss",
                sym("buf"),
                sym("n"),
                sym("q0"),
                sym("q1"),
                sym("q2"),
                sym("q3")
              ]
            ]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
          [sym("q0"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0n]],
          [sym("q1"), sym("i64"), [sym("load"), sym("i64"), [sym("ptr+"), sym("bp"), sym("n")], -8n]],
          [
            sym("off"),
            sym("i64"),
            [
              sym("and"),
              [
                sym("shr"),
                [
                  sym("*"),
                  [sym("xor"), [sym("xor"), sym("q0"), [sym("shl"), sym("q1"), 5n]], sym("n")],
                  -7046029254386353131n
                ],
                51n
              ],
              8160n
            ]
          ],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("ep"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
              1n
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73720n]], 0n],
            sym("ep")
          ],
          [sym("tailcall"), "rt_w2p_sym_c2_miss", sym("buf"), sym("n"), sym("q0"), sym("q1"), sym("off")]
        ],
        [
          sym("let"),
          [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 98304n], sym("off")]]]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("load"), sym("i64"), sym("ent"), 16n], sym("n")],
              [sym("=="), [sym("load"), sym("i64"), sym("ent"), 0n], sym("q0")],
              [sym("=="), [sym("load"), sym("i64"), sym("ent"), 8n], sym("q1")]
            ],
            [sym("ret"), [sym("load"), sym("val"), sym("ent"), 24n]]
          ],
          [sym("tailcall"), "rt_w2p_sym_c2_miss", sym("buf"), sym("n"), sym("q0"), sym("q1"), sym("off")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_intern_buf_ptr",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>="), sym("n"), 8n],
        [sym("tailcall"), "rt_intern_buf_long", sym("buf"), sym("n")]
      ],
      [sym("if"), [sym("=="), sym("n"), 0n], [sym("tailcall"), "rt_w2p_intern_empty", sym("buf")]],
      [
        sym("let"),
        [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]], [sym("raw"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("u<"), sym("n"), 4n],
          [
            sym("if"),
            [sym("=="), sym("n"), 3n],
            [
              sym("set!"),
              sym("raw"),
              [
                sym("or"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 0n]],
                [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 2n]], 16n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("n"), 2n],
              [sym("set!"), sym("raw"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("bp"), 0n]]],
              [sym("set!"), sym("raw"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 0n]]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("n"), 4n],
            [sym("set!"), sym("raw"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]]],
            [
              sym("set!"),
              sym("raw"),
              [
                sym("or"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]],
                [
                  sym("shl"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("ptr+"), sym("bp"), sym("n")], -4n]],
                  [sym("shl"), [sym("-"), sym("n"), 4n], 3n]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("key"), sym("i64"), [sym("or"), sym("raw"), [sym("shl"), sym("n"), 56n]]],
            [
              sym("off"),
              sym("i64"),
              [sym("and"), [sym("shr"), [sym("*"), sym("key"), -7046029254386353131n], 50n], 16368n]
            ],
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [
              sym("ep"),
              sym("i64"),
              [
                sym("+"),
                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                1n
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73712n]], 0n],
              sym("ep")
            ],
            [
              sym("let"),
              [[sym("ent"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 81920n], sym("off")]]]],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), sym("ent"), 0n], sym("key")],
                [sym("ret"), [sym("load"), sym("val"), sym("ent"), 8n]]
              ]
            ]
          ],
          [sym("tailcall"), "rt_w2p_sym_c1_ptr_miss", sym("buf"), sym("n"), sym("key"), sym("off")]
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

/** Part 2 of the symbol interning tail bundle assembled by xa-air-rt-w2p-sym-tail-routines: rt_b_string_to_symbol .. rt_w2p_srsym_slow (5 routines). */
// local
function xaAirRtW2pSymTailPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_string_to_symbol",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7n], 2n], [sym("tailcall"), "rt_w2p_s2sym_bad"]],
        [
          sym("let"),
          [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]],
          [
            sym("if"),
            [sym("u<"), sym("slen"), 8n],
            [sym("tailcall"), "rt_intern_buf_ptr", [sym("+"), sym("ws"), 14n], sym("slen")]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u<="), sym("slen"), 512n],
              [
                sym("!="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
                0n
              ],
              [sym(">"), [sym("tc-load"), sym("arena-depth")], 0n]
            ],
            [sym("tailcall"), "rt_intern_buf_long", [sym("+"), sym("ws"), 14n], sym("slen")]
          ],
          [sym("tailcall"), "rt_w2p_s2sym_cold", sym("s"), sym("slen")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_s2sym_bad",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_err_not_str"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_w2p_sb_sym_cap",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_sandbox_mem_err"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_w2p_s2sym_cold",
      [[sym("s"), sym("val")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("u>"), sym("slen"), 1024n],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("tailcall"), "rt_w2p_sb_sym_cap"]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("h"),
            sym("i64"),
            [sym("call"), "rt_w2p_sym_hash", [sym("+"), [sym("val->i64"), sym("s")], 14n], sym("slen")]
          ],
          [sym("bkt"), sym("i64"), [sym("and"), sym("h"), 16383n]],
          [
            sym("found"),
            sym("val"),
            [
              sym("call"),
              "rt_w2p_sym_find_bucket",
              sym("bkt"),
              [sym("+"), [sym("val->i64"), sym("s")], 14n],
              sym("slen"),
              sym("h"),
              1n
            ]
          ]
        ],
        [sym("if"), [sym("!="), [sym("val->i64"), sym("found")], 7n], [sym("ret"), sym("found")]],
        [
          sym("let*"),
          [
            [sym("nm"), sym("val"), [sym("call"), "rt_b_string_downcase", sym("s")]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32n]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
            [
              sym("slot_a"),
              sym("i64"),
              [
                sym("+"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n],
                [sym("shl"), sym("bkt"), 3n]
              ]
            ],
            [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n]]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, 8216n],
          [sym("store"), sym("val"), sym("pp"), 8n, sym("nm")],
          [sym("store"), sym("i64"), sym("pp"), 16n, sym("h")],
          [sym("store"), sym("i64"), sym("pp"), 24n, sym("head")],
          [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), 8n], [sym("val->i64"), sym("nm")]],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n, sym("p")],
          [sym("call-void"), "rt_w2p_sym_young", sym("bkt")],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_srsym_slow",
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
            [sym("slen"), sym("i64"), 0n],
            [sym("is_slice"), sym("i64"), 0n]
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
                sym("progn"),
                [
                  sym("set!"),
                  sym("slen"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 24n]
                ],
                [sym("set!"), sym("is_slice"), 1n]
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
                sym("let"),
                [[sym("src"), sym("i64"), 0n]],
                [
                  sym("if"),
                  [sym("=="), sym("is_slice"), 0n],
                  [
                    sym("set!"),
                    sym("src"),
                    [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n], sym("si")]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 5n]]],
                      [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]],
                      [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]]
                    ],
                    [
                      sym("set!"),
                      sym("src"),
                      [
                        sym("+"),
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], [sym("+"), 16n, sym("off")]],
                        sym("si")
                      ]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_intern_buf_ptr", sym("src"), sym("rlen")]
              ],
              [
                sym("let"),
                [[sym("tmp"), sym("val"), [sym("call"), "rt_str_range_to_str", sym("s"), sym("i"), sym("j")]]],
                [sym("tailcall"), "rt_b_string_to_symbol", sym("tmp")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Assembles the trailing symbol cache miss, intern-buf, and string->symbol routines. */
export function xaAirRtW2pSymTailRoutines(): unknown {
  return xaAirRtW2pConcat([xaAirRtW2pSymTailPart01(), xaAirRtW2pSymTailPart01b(), xaAirRtW2pSymTailPart02()]);
}

/**
 * Returns the symbol interning fast paths: rt_intern_buf_ptr, rt_w2p_intern_str_short, rt_intern_buf_long,
 * rt_w2p_intern_xlong with its 17..32B core and case-folding twins, rt_w2p_intern_empty, rt_intern_buf,
 * string->symbol, and the fused (sym (slice ...)) entry rt_str_range_to_sym with its slow path.
 */
export function xaAirRtW2pSymRoutines(): unknown {
  return cons(
    xaAirRtW2pSymHashRoutine(),
    xaAirRtW2pAppend([
      [
        sym("routine"),
        "rt_w2p_intern_ci",
        [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("h"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [
            [
              sym("found"),
              sym("val"),
              [
                sym("call"),
                "rt_w2p_sym_find_bucket",
                [sym("and"), sym("h"), 16383n],
                sym("buf"),
                sym("n"),
                sym("h"),
                1n
              ]
            ]
          ],
          [sym("if"), [sym("!="), [sym("val->i64"), sym("found")], 7n], [sym("ret"), sym("found")]],
          [
            sym("tailcall"),
            "rt_intern_buf_miss",
            sym("buf"),
            sym("n"),
            [sym("and"), sym("h"), 16383n],
            sym("h")
          ]
        ]
      ],
      xaAirRtW2pInternXlongFoldRoutine()
    ], cons(
      [
        sym("routine"),
        "rt_w2p_intern_empty",
        [[sym("buf"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("buf")]], [sym("lw"), sym("i64"), 0n]],
          xaAirRtW2pSymLookupShort(null, null, sym("lw"), [sym("+"), sym("seed"), 2135587861n], [sym("=="), [sym("load"), sym("i64"), sym("nvp"), 6n], 0n], xaAirRtW2pClsMiss(true, 0n, null, null))
        ]
      ],
      xaAirRtW2pAppend(xaAirRtW2pRawMissRoutines(), cons(
        xaAirRtW2pInternXlongCoreRoutine(),
        cons(
          xaAirRtW2pInternXlongRoutine(),
          cons(
            xaAirRtW2pInternLongRoutine(true),
            cons(
              xaAirRtW2pInternLongRoutine(null),
              cons(
                xaAirRtW2pInternStrShortRoutine(),
                cons(
                  xaAirRtW2pInternPtrRoutine(true),
                  cons(xaAirRtW2pInternPtrRoutine(null), cons(xaAirRtW2pSrsymRoutine(), xaAirRtW2pSymTailRoutines()))
                )
              )
            )
          )
        )
      ))
    ))
  );
}

/** Part 1 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_mon_alloc .. rt_w2p_actor_send_if_alive (7 routines). */
// local
function xaAirRtW2pActorPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_mon_alloc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_mon_fl_lock"]],
          [sym("fl"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mon_freelist"]]]
        ],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("fl"), 0n]]],
          [
            sym("if"),
            [sym("!="), sym("n"), 0n],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                sym("fl"),
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 8n]
              ],
              [sym("call-void"), "rt_spin_unlock", sym("lk")],
              [sym("ret"), sym("n")]
            ]
          ]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("lk")],
        [sym("ret"), [sym("call"), "rt_perm_alloc", 16n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_mon_free",
      [[sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret")]],
      [
        sym("let"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_mon_fl_lock"]],
          [sym("fl"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_mon_freelist"]]]
        ],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("n")],
          8n,
          [sym("load"), sym("i64"), sym("fl"), 0n]
        ],
        [sym("store"), sym("i64"), sym("fl"), 0n, sym("n")],
        [sym("call-void"), "rt_spin_unlock", sym("lk")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_actor_ensure_self",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("cur_act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264n]], 0n]
          ]
        ],
        [sym("if"), [sym("!="), sym("cur_act"), 0n], [sym("ret"), sym("cur_act")]],
        [
          sym("let"),
          [
            [sym("tk"), sym("i64"), [sym("tc-load"), sym("thread-kind")]],
            [
              sym("nid"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
            ],
            [sym("lid"), sym("i64"), 0n]
          ],
          [sym("set!"), sym("lid"), [sym("and"), sym("tk"), 4294967295n]],
          [
            sym("if"),
            [sym("=="), sym("lid"), 0n],
            [
              sym("progn"),
              [
                sym("set!"),
                sym("lid"),
                [
                  sym("if"),
                  [sym("!="), [sym("tc-load"), sym("non-main")], 0n],
                  [sym("call"), "rt_w2p_alloc_local_id"],
                  1n
                ]
              ],
              [sym("tc-store"), sym("thread-kind"), [sym("or"), [sym("shl"), sym("nid"), 32n], sym("lid")]]
            ]
          ],
          [
            sym("let"),
            [[sym("act"), sym("i64"), [sym("call"), "rt_perm_alloc", 120n]]],
            [
              sym("if"),
              [sym("=="), sym("act"), 0n],
              [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
            ],
            [sym("memset"), [sym("i64->ptr"), sym("act")], [sym("trunc"), sym("i8"), 0n], 120n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 0n, sym("lid")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n, 1n],
            [
              sym("let*"),
              [
                [sym("alk"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
                [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 1023n]],
                [
                  sym("slot"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), sym("bkt"), 3n]]]
                ]
              ],
              [sym("call-void"), "rt_spin_lock", sym("alk")],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("act")],
                8n,
                [sym("load"), sym("i64"), sym("slot"), 0n]
              ],
              [sym("store-rel"), sym("i64"), sym("slot"), 0n, sym("act")],
              [sym("call-void"), "rt_spin_unlock", sym("alk")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264n]], 0n, sym("act")],
            [sym("ret"), sym("act")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_actor_lookup",
      [[sym("local_id"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lid"), sym("i64"), [sym("and"), sym("local_id"), 4294967295n]], [sym("cur"), sym("i64"), 0n]],
        [
          sym("impl"),
          [
            sym("x86-64"),
            [
              sym("set!"),
              sym("cur"),
              [
                sym("loadx"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "rt_actor_buckets"]],
                [sym("and"), sym("lid"), 1023n],
                8n,
                0n
              ]
            ]
          ],
          [
            sym("portable"),
            [
              sym("set!"),
              sym("cur"),
              [
                sym("load-acq"),
                sym("i64"),
                [
                  sym("i64->ptr"),
                  [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), [sym("and"), sym("lid"), 1023n], 3n]]
                ],
                0n
              ]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], sym("lid")],
            [sym("ret"), sym("cur")]
          ],
          [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_actor_unlink",
      [[sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("lid"),
            sym("i64"),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0n], 4294967295n]
          ],
          [sym("alk"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
          [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 1023n]],
          [
            sym("slot"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), sym("bkt"), 3n]]]
          ]
        ],
        [sym("call-void"), "rt_spin_lock", sym("alk")],
        [
          sym("let"),
          [
            [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("slot"), 0n]],
            [sym("prev"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("!="), sym("cur"), 0n],
            [
              sym("let"),
              [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]],
              [
                sym("if"),
                [sym("=="), sym("cur"), sym("act")],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("=="), sym("prev"), 0n],
                    [sym("store-rel"), sym("i64"), sym("slot"), 0n, sym("nxt")],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 8n, sym("nxt")]
                  ],
                  [sym("break")]
                ]
              ],
              [sym("set!"), sym("prev"), sym("cur")],
              [sym("set!"), sym("cur"), sym("nxt")]
            ]
          ]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("alk")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_actor_push_msg",
      [[sym("act"), sym("i64")], [sym("msg"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
          [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("hd"), sym("i64"), [sym("load-acq"), sym("i64"), sym("ap"), 16n]]],
            [
              sym("if"),
              [sym("=="), sym("hd"), 1n],
              [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("ret")]]
            ],
            [sym("store"), sym("i64"), sym("mp"), 0n, sym("hd")],
            [
              sym("let-mv"),
              [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), sym("ap"), 16n, sym("hd"), sym("msg")],
              [sym("if"), sym("ok"), [sym("break")]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("xadd"), sym("i64"), sym("ap"), 32n, 2n], 1n], 0n],
          [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 32n], 129n, 1n, 0n, 0n, 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_actor_send_if_alive",
      [[sym("act"), sym("i64")], [sym("msg"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
          [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("hd"), sym("i64"), [sym("load-acq"), sym("i64"), sym("ap"), 16n]]],
            [sym("if"), [sym("=="), sym("hd"), 1n], [sym("ret"), 0n]],
            [sym("store"), sym("i64"), sym("mp"), 0n, sym("hd")],
            [
              sym("let-mv"),
              [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), sym("ap"), 16n, sym("hd"), sym("msg")],
              [sym("if"), sym("ok"), [sym("break")]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("xadd"), sym("i64"), sym("ap"), 32n, 2n], 1n], 0n],
          [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 32n], 129n, 1n, 0n, 0n, 0n]
        ],
        [sym("ret"), 1n]
      ]
    ]
  ];
}

/** Part 2 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_drain_lifo .. rt_w2p_cap_copy_one (2 routines). */
// local
function xaAirRtW2pActorPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_actor_drain_lifo",
      [[sym("act"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
          [sym("cur"), sym("i64"), [sym("xchg"), sym("i64"), sym("ap"), 16n, 0n]]
        ],
        [sym("if"), [sym("=="), sym("cur"), 0n], [sym("ret"), 0n]],
        [
          sym("let"),
          [[sym("rev"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("!="), sym("cur"), 0n],
            [
              sym("let"),
              [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("rev")],
              [sym("set!"), sym("rev"), sym("cur")],
              [sym("set!"), sym("cur"), sym("nxt")]
            ]
          ],
          [sym("store"), sym("i64"), sym("ap"), 24n, sym("rev")],
          [sym("ret"), sym("rev")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_cap_copy_one",
      [
        [sym("vw"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("hp"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("ob"), sym("i64")],
        [sym("n_used"), sym("i64")],
        [sym("memo_base"), sym("i64")],
        [sym("bump_slot"), sym("i64")],
        [sym("dst_tc"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("vw"), 7n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("vw"), 7n]],
          [sym("ret"), sym("vw")]
        ],
        [
          sym("let"),
          [[sym("obj"), sym("i64"), [sym("-"), sym("vw"), sym("tg")]], [sym("midx"), sym("i64"), -1n]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("ns"), 0n],
              [sym("u>="), sym("obj"), sym("ns")],
              [sym("u<"), sym("obj"), sym("hp")]
            ],
            [sym("set!"), sym("midx"), [sym("shr"), [sym("-"), sym("obj"), sym("ns")], 3n]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("os"), 0n],
                [sym("u>="), sym("obj"), sym("os")],
                [sym("u<"), sym("obj"), sym("ob")]
              ],
              [
                sym("set!"),
                sym("midx"),
                [sym("+"), [sym("shr"), sym("n_used"), 3n], [sym("shr"), [sym("-"), sym("obj"), sym("os")], 3n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("midx"), 0n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("tg"), 5n],
                  [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n], 248n], 40n]
                ],
                [sym("ret"), -1n]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 5n]],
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
                    [
                      sym("if"),
                      [
                        sym("=="),
                        [sym("call"), "rt_w2p_sbin_register_tc", sym("dst_tc"), [sym("-"), sym("obj"), 16n]],
                        0n
                      ],
                      [sym("ret"), -3n]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("tg"), 5n],
                  [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n], 248n], 176n]
                ],
                [
                  sym("let"),
                  [[sym("pend"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16n]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("pend"), 0n],
                      [sym("!="), sym("pend"), 1n],
                      [sym("!="), sym("pend"), 2n]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64n]], 0n, 1n]
                  ]
                ]
              ],
              [sym("ret"), sym("vw")]
            ]
          ],
          [
            sym("let*"),
            [
              [
                sym("mp"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), sym("memo_base"), [sym("shl"), sym("midx"), 3n]]]
              ],
              [sym("cached"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 0n]]
            ],
            [sym("if"), [sym("!="), sym("cached"), 0n], [sym("ret"), sym("cached")]],
            [
              sym("let*"),
              [
                [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
                [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]
              ],
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("tg"), 5n], [sym("=="), sym("sub"), 40n]],
                [sym("ret"), -1n]
              ],
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("tg"), 5n], [sym("=="), sym("sub"), 176n]],
                [
                  sym("let"),
                  [[sym("pend"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16n]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("pend"), 0n],
                      [sym("!="), sym("pend"), 1n],
                      [sym("!="), sym("pend"), 2n]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64n]], 0n, 1n]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("bump_slot")]],
                  [sym("dst"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0n]],
                  [sym("nv"), sym("i64"), [sym("or"), sym("dst"), sym("tg")]]
                ],
                [sym("store"), sym("i64"), sym("bp"), 0n, [sym("+"), sym("dst"), sym("totb")]],
                [sym("store"), sym("i64"), sym("mp"), 0n, sym("nv")],
                [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("obj")], sym("totb")],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("tg"), 5n], [sym("=="), sym("sub"), 176n]],
                  [
                    sym("let"),
                    [[sym("pend2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("dst")], 16n]]],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("pend2"), 0n],
                        [sym("!="), sym("pend2"), 1n],
                        [sym("!="), sym("pend2"), 2n]
                      ],
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [sym("call"), "rt_w1s_fut_weak_reg_tc", sym("dst_tc"), sym("dst"), sym("pend2"), 0n],
                          0n
                        ],
                        [sym("ret"), -3n],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend2"), 56n]], 0n, 1n]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), sym("nv")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 3 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_copy_capture .. rt_b_self (4 routines). */
// local
function xaAirRtW2pActorPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_copy_capture",
      [[sym("clo"), sym("val")], [sym("dst_tc"), sym("i64")]],
      sym("->"),
      [sym("val"), sym("i64"), sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cw"), sym("i64"), [sym("val->i64"), sym("clo")]],
          [sym("cobj"), sym("i64"), [sym("-"), sym("cw"), 4n]],
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("hp"), sym("i64"), [sym("hp-get")]],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
          [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
          [
            sym("in_n"),
            sym("b1"),
            [
              sym("and"),
              [sym("!="), sym("ns"), 0n],
              [sym("u>="), sym("cobj"), sym("ns")],
              [sym("u<"), sym("cobj"), sym("hp")]
            ]
          ],
          [
            sym("in_o"),
            sym("b1"),
            [
              sym("and"),
              [sym("!="), sym("os"), 0n],
              [sym("u>="), sym("cobj"), sym("os")],
              [sym("u<"), sym("cobj"), sym("ob")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("not"), [sym("or"), sym("in_n"), sym("in_o")]],
          [sym("ret"), sym("clo"), 0n, 0n, 0n]
        ],
        [
          sym("let*"),
          [
            [
              sym("n_used"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("hp"), sym("ns")]],
                [sym("and"), [sym("+"), [sym("-"), sym("hp"), sym("ns")], 7n], -8n],
                0n
              ]
            ],
            [
              sym("o_used"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("ob"), sym("os")]],
                [sym("and"), [sym("+"), [sym("-"), sym("ob"), sym("os")], 7n], -8n],
                0n
              ]
            ],
            [sym("pgz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
            [
              sym("cap_sz0"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), [sym("arch-id")], 1n],
                [sym("and"), [sym("+"), [sym("+"), sym("n_used"), sym("o_used")], 16383n], -16384n],
                [sym("and"), [sym("+"), [sym("+"), sym("n_used"), sym("o_used")], 4095n], -4096n]
              ]
            ],
            [
              sym("cap_sz"),
              sym("i64"),
              [sym("if"), [sym("u<"), sym("cap_sz0"), sym("pgz")], sym("pgz"), sym("cap_sz0")]
            ],
            [sym("tot_map"), sym("i64"), [sym("shl"), sym("cap_sz"), 1n]],
            [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("tot_map"), 3n, 34n, -1n, 0n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
            [sym("ret"), [null], -3n, 0n, 0n]
          ],
          [
            sym("let*"),
            [
              [sym("memo_base"), sym("i64"), [sym("+"), sym("m"), sym("cap_sz")]],
              [sym("bump_slot"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0n, sym("m")],
            [
              sym("let"),
              [
                [
                  sym("ncw"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w2p_cap_copy_one",
                    sym("cw"),
                    sym("ns"),
                    sym("hp"),
                    sym("os"),
                    sym("ob"),
                    sym("n_used"),
                    sym("memo_base"),
                    sym("bump_slot"),
                    sym("dst_tc")
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("ncw"), -1n], [sym("=="), sym("ncw"), -3n]],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("munmap"), sym("m"), sym("tot_map")],
                  [sym("ret"), [null], sym("ncw"), 0n, 0n]
                ]
              ],
              [
                sym("let"),
                [[sym("scan"), sym("i64"), sym("m")]],
                [
                  sym("while"),
                  [sym("u<"), sym("scan"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0n]],
                  [
                    sym("let*"),
                    [
                      [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0n]],
                      [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
                      [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
                      [sym("sbeg"), sym("i64"), 0n],
                      [sym("send"), sym("i64"), 0n]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("sub"), 8n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 8n]],
                        [sym("set!"), sym("send"), [sym("+"), sym("scan"), 24n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("=="), sym("sub"), 24n],
                          [sym("=="), sym("sub"), 64n],
                          [sym("=="), sym("sub"), 120n],
                          [sym("=="), sym("sub"), 152n],
                          [sym("=="), sym("sub"), 176n],
                          [sym("=="), sym("sub"), 200n]
                        ],
                        [
                          sym("progn"),
                          [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 8n]],
                          [sym("set!"), sym("send"), [sym("+"), sym("scan"), 16n]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("sub"), 168n],
                          [
                            sym("progn"),
                            [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 16n]],
                            [sym("set!"), sym("send"), [sym("+"), sym("scan"), 24n]]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("sub"), 32n],
                            [
                              sym("progn"),
                              [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 32n]],
                              [sym("set!"), sym("send"), [sym("+"), sym("scan"), sym("totb")]]
                            ],
                            [
                              sym("if"),
                              [sym("or"), [sym("=="), sym("sub"), 104n], [sym("=="), sym("sub"), 232n]],
                              [
                                sym("progn"),
                                [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 16n]],
                                [sym("set!"), sym("send"), [sym("+"), sym("scan"), sym("totb")]]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("let"),
                      [[sym("p"), sym("i64"), sym("sbeg")]],
                      [
                        sym("while"),
                        [sym("u<"), sym("p"), sym("send")],
                        [
                          sym("let*"),
                          [
                            [sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]],
                            [
                              sym("nv"),
                              sym("i64"),
                              [
                                sym("call"),
                                "rt_w2p_cap_copy_one",
                                sym("ov"),
                                sym("ns"),
                                sym("hp"),
                                sym("os"),
                                sym("ob"),
                                sym("n_used"),
                                sym("memo_base"),
                                sym("bump_slot"),
                                sym("dst_tc")
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("nv"), -1n], [sym("=="), sym("nv"), -3n]],
                            [
                              sym("progn"),
                              [sym("sys-void"), sym("munmap"), sym("m"), sym("tot_map")],
                              [sym("ret"), [null], sym("nv"), 0n, 0n]
                            ]
                          ],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, sym("nv")]
                        ],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]]
                      ]
                    ],
                    [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("final_bump"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0n]],
                  [
                    sym("keep_end"),
                    sym("i64"),
                    [
                      sym("+"),
                      sym("m"),
                      [
                        sym("if"),
                        [sym("=="), [sym("arch-id")], 1n],
                        [sym("and"), [sym("+"), [sym("-"), sym("final_bump"), sym("m")], 16383n], -16384n],
                        [sym("and"), [sym("+"), [sym("-"), sym("final_bump"), sym("m")], 4095n], -4096n]
                      ]
                    ]
                  ],
                  [sym("unmap_beg"), sym("i64"), sym("keep_end")],
                  [sym("unmap_sz"), sym("i64"), [sym("-"), [sym("+"), sym("m"), sym("tot_map")], sym("unmap_beg")]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("unmap_sz"), 0n],
                  [sym("sys-void"), sym("munmap"), sym("unmap_beg"), sym("unmap_sz")]
                ],
                [sym("ret"), [sym("i64->val"), sym("ncw")], sym("m"), sym("final_bump"), sym("keep_end")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_make_pid",
      [[sym("node"), sym("val")], [sym("local"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("node")]],
          [sym("wl"), sym("i64"), [sym("val->i64"), sym("local")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wn"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wl"), 7n], 0n]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_pid_rng"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3n]],
            [sym("li"), sym("i64"), [sym("sar"), sym("wl"), 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("ni"), 0n],
              [sym("u>"), sym("ni"), 4294967295n],
              [sym("<"), sym("li"), 0n],
              [sym("u>"), sym("li"), 4294967295n]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_pid_rng"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("raw"),
                sym("i64"),
                [sym("or"), [sym("shl"), sym("ni"), 32n], [sym("and"), sym("li"), 4294967295n]]
              ],
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16n]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, 4168n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n, sym("raw")],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_pidp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 5n], [sym("ret"), [null]]],
        [
          sym("if"),
          [
            sym("=="),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
            72n
          ],
          [sym("ret"), [sym("true")]]
        ],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_self",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 32n],
      [sym("call"), "rt_w2p_actor_ensure_self"],
      [
        sym("let*"),
        [
          [
            sym("nid"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
          ],
          [sym("lid"), sym("i64"), [sym("and"), [sym("tc-load"), sym("thread-kind")], 4294967295n]],
          [sym("raw"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32n], sym("lid")]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, 4168n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n, sym("raw")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ]
  ];
}

/** Part 4 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_exit_cleanup (1 routine). */
// local
function xaAirRtW2pActorPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_actor_exit_cleanup",
      [[sym("act"), sym("i64")], [sym("err_flag"), sym("i64")]],
      sym("->"),
      null,
      [sym("call-void"), "rt_w2p_actor_unlink", sym("act")],
      [
        sym("let"),
        [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 48n]], [sym("mons"), sym("i64"), 0n]],
        [sym("call-void"), "rt_spin_lock", sym("mlk")],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n, 0n],
        [sym("set!"), sym("mons"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 56n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 56n, 0n],
        [sym("call-void"), "rt_spin_unlock", sym("mlk")],
        [
          sym("let"),
          [[sym("pend_amsg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 88n]]],
          [
            sym("if"),
            [sym("!="), sym("pend_amsg"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 88n, 0n],
              [sym("call-void"), "rt_w2p_msg_free", sym("pend_amsg")]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("fcur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24n]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 24n, 0n],
          [
            sym("while"),
            [sym("!="), sym("fcur"), 0n],
            [
              sym("let"),
              [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fcur")], 0n]]],
              [sym("call-void"), "rt_w2p_msg_free", sym("fcur")],
              [sym("set!"), sym("fcur"), sym("nxt")]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("lcur"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 1n]]],
          [
            sym("while"),
            [sym("and"), [sym("!="), sym("lcur"), 0n], [sym("!="), sym("lcur"), 1n]],
            [
              sym("let"),
              [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lcur")], 0n]]],
              [sym("call-void"), "rt_w2p_msg_free", sym("lcur")],
              [sym("set!"), sym("lcur"), sym("nxt")]
            ]
          ]
        ],
        [sym("call-void"), "rt_w2p_sbin_release_all", 1n],
        [
          sym("let"),
          [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
          [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
          [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
          [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")]
        ],
        [
          sym("if"),
          [sym("!="), sym("mons"), 0n],
          [
            sym("let*"),
            [
              [
                sym("nid"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
              ],
              [
                sym("lid"),
                sym("i64"),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0n], 4294967295n]
              ],
              [sym("raw_pid"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32n], sym("lid")]],
              [sym("mc"), sym("i64"), sym("mons")]
            ],
            [
              sym("while"),
              [sym("!="), sym("mc"), 0n],
              [
                sym("let"),
                [
                  [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mc")], 0n]],
                  [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mc")], 8n]]
                ],
                [sym("call-void"), "rt_w2p_mon_free", sym("mc")],
                [
                  sym("let"),
                  [[sym("wact"), sym("i64"), [sym("call"), "rt_w2p_actor_lookup", sym("wid")]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("wact"), 0n],
                      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("wact")], 40n], 0n]
                    ],
                    [
                      sym("let"),
                      [[sym("enc"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", 0n]]],
                      [
                        sym("if"),
                        [sym("!="), sym("enc"), 0n],
                        [
                          sym("let"),
                          [
                            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("enc"), 24n]]],
                            [sym("plen"), sym("i64"), 33n]
                          ],
                          [sym("store"), sym("i8"), sym("p"), 0n, [sym("trunc"), sym("i8"), 5n]],
                          [sym("store"), sym("i8"), sym("p"), 1n, [sym("trunc"), sym("i8"), 4n]],
                          [sym("store"), sym("i32"), sym("p"), 2n, [sym("trunc"), sym("i32"), 4n]],
                          [sym("store"), sym("i8"), sym("p"), 6n, [sym("trunc"), sym("i8"), 100n]],
                          [sym("store"), sym("i8"), sym("p"), 7n, [sym("trunc"), sym("i8"), 111n]],
                          [sym("store"), sym("i8"), sym("p"), 8n, [sym("trunc"), sym("i8"), 119n]],
                          [sym("store"), sym("i8"), sym("p"), 9n, [sym("trunc"), sym("i8"), 110n]],
                          [sym("store"), sym("i8"), sym("p"), 10n, [sym("trunc"), sym("i8"), 5n]],
                          [sym("store"), sym("i8"), sym("p"), 11n, [sym("trunc"), sym("i8"), 8n]],
                          [sym("store"), sym("i64"), sym("p"), 12n, sym("raw_pid")],
                          [sym("store"), sym("i8"), sym("p"), 20n, [sym("trunc"), sym("i8"), 5n]],
                          [sym("store"), sym("i8"), sym("p"), 21n, [sym("trunc"), sym("i8"), 4n]],
                          [
                            sym("if"),
                            [sym("=="), sym("err_flag"), 0n],
                            [
                              sym("progn"),
                              [sym("store"), sym("i32"), sym("p"), 22n, [sym("trunc"), sym("i32"), 6n]],
                              [sym("store"), sym("i8"), sym("p"), 26n, [sym("trunc"), sym("i8"), 110n]],
                              [sym("store"), sym("i8"), sym("p"), 27n, [sym("trunc"), sym("i8"), 111n]],
                              [sym("store"), sym("i8"), sym("p"), 28n, [sym("trunc"), sym("i8"), 114n]],
                              [sym("store"), sym("i8"), sym("p"), 29n, [sym("trunc"), sym("i8"), 109n]],
                              [sym("store"), sym("i8"), sym("p"), 30n, [sym("trunc"), sym("i8"), 97n]],
                              [sym("store"), sym("i8"), sym("p"), 31n, [sym("trunc"), sym("i8"), 108n]],
                              [sym("store"), sym("i8"), sym("p"), 32n, [sym("trunc"), sym("i8"), 0n]],
                              [sym("set!"), sym("plen"), 33n]
                            ],
                            [
                              sym("progn"),
                              [sym("store"), sym("i32"), sym("p"), 22n, [sym("trunc"), sym("i32"), 5n]],
                              [sym("store"), sym("i8"), sym("p"), 26n, [sym("trunc"), sym("i8"), 101n]],
                              [sym("store"), sym("i8"), sym("p"), 27n, [sym("trunc"), sym("i8"), 114n]],
                              [sym("store"), sym("i8"), sym("p"), 28n, [sym("trunc"), sym("i8"), 114n]],
                              [sym("store"), sym("i8"), sym("p"), 29n, [sym("trunc"), sym("i8"), 111n]],
                              [sym("store"), sym("i8"), sym("p"), 30n, [sym("trunc"), sym("i8"), 114n]],
                              [sym("store"), sym("i8"), sym("p"), 31n, [sym("trunc"), sym("i8"), 0n]],
                              [sym("set!"), sym("plen"), 32n]
                            ]
                          ],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("enc")], 16n, sym("plen")],
                          [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_w2p_actor_send_if_alive", sym("wact"), sym("enc")], 0n],
                            [sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("mc"), sym("nxt")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 5 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_actor_child_entry (1 routine). */
// local
function xaAirRtW2pActorPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_actor_child_entry",
      [[sym("act"), sym("i64")]],
      sym("->"),
      null,
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264n]], 0n, sym("act")],
        [
          sym("impl"),
          [sym("static"), [sym("progn")]],
          [sym("linux"), [sym("call-void"), "rt_lib_thr_key_set", sym("tc")]]
        ],
        [
          sym("let*"),
          [
            [
              sym("wclo"),
              sym("val"),
              [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_apply_list_entry"], 0n, 0n, [null]]
            ],
            [sym("res"), sym("val"), [sym("call-rt"), "rt_b_xa_try", sym("wclo")]]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 63392n]],
            0n,
            0n
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 96n, 0n],
          [
            sym("let*"),
            [
              [
                sym("tag"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5n]], 16n]
              ],
              [
                sym("is_err"),
                sym("i64"),
                [sym("if"), [sym("!="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0n], 0n, 1n]
              ],
              [sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69632n]], 0n], 0n],
              [
                sym("let"),
                [
                  [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                  [sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
                  [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                  [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
                  [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
                  [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
                  [sym("rb"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
                  [sym("rc"), sym("i64"), [sym("tc-load"), sym("remset-cap")]]
                ],
                [sym("hp-set"), 0n],
                [sym("hl-set"), 0n],
                [sym("tc-store"), sym("nursery-start"), 0n],
                [sym("tc-store"), sym("nursery-end"), 0n],
                [sym("tc-store"), sym("nursery-size"), 0n],
                [sym("tc-store"), sym("old-start"), 0n],
                [sym("tc-store"), sym("old-end"), 0n],
                [sym("tc-store"), sym("old-bump"), 0n],
                [sym("tc-store"), sym("old-alt-start"), 0n],
                [sym("tc-store"), sym("old-alt-end"), 0n],
                [sym("tc-store"), sym("remset-buf"), 0n],
                [sym("tc-store"), sym("remset-count"), 0n],
                [sym("tc-store"), sym("remset-cap"), 0n],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("ns"), 0n], [sym(">"), sym("nsz"), 0n]],
                  [sym("sys-void"), sym("munmap"), sym("ns"), sym("nsz")]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
                  [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("alt_s"), 0n],
                    [sym("!="), sym("alt_s"), sym("os")],
                    [sym("!="), sym("alt_s"), sym("ns")],
                    [sym("u>"), sym("alt_e"), sym("alt_s")]
                  ],
                  [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("rb"), 0n], [sym(">"), sym("rc"), 0n]],
                  [sym("sys-void"), sym("munmap"), sym("rb"), [sym("shl"), sym("rc"), 3n]]
                ]
              ]
            ],
            [sym("call-void"), "rt_w2p_actor_exit_cleanup", sym("act"), sym("is_err")]
          ]
        ]
      ],
      [
        sym("impl"),
        [sym("static"), [sym("progn")]],
        [
          sym("linux"),
          [sym("call-void"), "rt_ffi_cleanup_unwind", 0n],
          [sym("call-void"), "rt_lib_thr_key_clear", [sym("tc-load"), sym("base")]]
        ],
        [sym("apple"), [sym("call-void"), "rt_ffi_cleanup_unwind", 0n]],
        [sym("android"), [sym("call-void"), "rt_ffi_cleanup_unwind", 0n]]
      ],
      [
        sym("let"),
        [
          [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 64n]],
          [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 72n]],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("tid"), sym("i64"), [sym("call"), "rt_pal_thread_handle"]]
        ],
        [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
      ]
    ]
  ];
}

/** Apple impl arm of rt_b_spawn: pthread_create thread launch and actor registration. */
// local
function xaAirRtW2pSpawnApplePiece(): unknown {
  return [
    [
      sym("apple"),
      [
        sym("let*"),
        [
          [sym("semi"), sym("i64"), [sym("call"), "rt_w2p_semi_sz"]],
          [sym("nsz"), sym("i64"), [sym("if"), [sym("u>"), sym("semi"), 2097152n], 2097152n, sym("semi")]],
          [
            sym("tc"),
            sym("i64"),
            [sym("call"), "rt_w2p_alloc_thread_tc", sym("lid"), 1n, sym("nsz"), 0n, 0n, 0n, 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tc"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let-mv"),
          [
            [sym("c_fn"), sym("val")],
            [sym("cap_b"), sym("i64")],
            [sym("cap_bump"), sym("i64")],
            [sym("cap_e"), sym("i64")]
          ],
          [sym("call"), "rt_w2p_copy_capture", sym("fn"), sym("tc")],
          [
            sym("if"),
            [sym("<"), sym("cap_b"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1n],
              [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
              [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
              [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
              [
                sym("let"),
                [
                  [sym("ns0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n]],
                  [sym("rb0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120n]],
                  [sym("rc0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136n]]
                ],
                [sym("if"), [sym("!="), sym("ns0"), 0n], [sym("sys-void"), sym("munmap"), sym("ns0"), sym("nsz")]],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("rb0"), 0n], [sym(">"), sym("rc0"), 0n]],
                  [sym("sys-void"), sym("munmap"), sym("rb0"), [sym("shl"), sym("rc0"), 3n]]
                ]
              ],
              [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
              [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
              [
                sym("if"),
                [sym("=="), sym("cap_b"), -3n],
                [sym("call-void"), "rt_gc_oom"],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_msg_err"]]
              ],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("cap_b"), 0n],
            [
              sym("let"),
              [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
              [sym("store"), sym("i64"), sym("tp"), 40n, sym("cap_b")],
              [sym("store"), sym("i64"), sym("tp"), 48n, sym("cap_e")],
              [sym("store"), sym("i64"), sym("tp"), 56n, sym("cap_bump")],
              [sym("store"), sym("i64"), sym("tp"), 64n, 0n],
              [sym("store"), sym("i64"), sym("tp"), 72n, 0n]
            ]
          ],
          [
            sym("let"),
            [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]],
            [sym("memset"), sym("ap"), [sym("trunc"), sym("i8"), 0n], 120n],
            [sym("store"), sym("i64"), sym("ap"), 0n, sym("lid")],
            [sym("store-rel"), sym("i64"), sym("ap"), 40n, 1n],
            [sym("store"), sym("i64"), sym("ap"), 64n, 0n],
            [sym("store"), sym("i64"), sym("ap"), 72n, 0n],
            [sym("store"), sym("val"), sym("ap"), 80n, sym("c_fn")],
            [sym("store"), sym("i64"), sym("ap"), 88n, sym("amsg")],
            [sym("store"), sym("i64"), sym("ap"), 96n, sym("cap_b")],
            [sym("store"), sym("i64"), sym("ap"), 104n, sym("cap_bump")],
            [sym("store"), sym("i64"), sym("ap"), 112n, sym("cap_e")]
          ],
          [
            sym("let*"),
            [
              [sym("alk"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
              [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 1023n]],
              [
                sym("slot"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), sym("bkt"), 3n]]]
              ]
            ],
            [sym("call-void"), "rt_spin_lock", sym("alk")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("act")],
              8n,
              [sym("load"), sym("i64"), sym("slot"), 0n]
            ],
            [sym("store-rel"), sym("i64"), sym("slot"), 0n, sym("act")],
            [sym("call-void"), "rt_spin_unlock", sym("alk")]
          ],
          [
            sym("let"),
            [
              [
                sym("tid"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_pal_thread_spawn_tc_lib",
                  [sym("sym-addr"), "rt_w2p_actor_child_entry"],
                  sym("act"),
                  sym("tc"),
                  [sym("ptr->i64"), [sym("alloca"), 8n]],
                  1n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("tid"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w2p_actor_unlink", sym("act")],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n, 0n],
                [
                  sym("let"),
                  [[sym("lcur"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 1n]]],
                  [
                    sym("while"),
                    [sym("and"), [sym("!="), sym("lcur"), 0n], [sym("!="), sym("lcur"), 1n]],
                    [
                      sym("let"),
                      [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lcur")], 0n]]],
                      [sym("call-void"), "rt_w2p_msg_free", sym("lcur")],
                      [sym("set!"), sym("lcur"), sym("nxt")]
                    ]
                  ]
                ],
                [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1n],
                [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
                [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                [
                  sym("let"),
                  [
                    [sym("ns0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n]],
                    [sym("rb0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120n]],
                    [sym("rc0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136n]]
                  ],
                  [sym("if"), [sym("!="), sym("ns0"), 0n], [sym("sys-void"), sym("munmap"), sym("ns0"), sym("nsz")]],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("rb0"), 0n], [sym(">"), sym("rc0"), 0n]],
                    [sym("sys-void"), sym("munmap"), sym("rb0"), [sym("shl"), sym("rc0"), 3n]]
                  ]
                ],
                [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                [
                  sym("if"),
                  [sym(">"), sym("cap_b"), 0n],
                  [sym("sys-void"), sym("munmap"), sym("cap_b"), [sym("-"), sym("cap_e"), sym("cap_b")]]
                ],
                [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("nid"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
                ],
                [
                  sym("raw"),
                  sym("i64"),
                  [sym("or"), [sym("shl"), sym("nid"), 32n], [sym("and"), sym("lid"), 4294967295n]]
                ],
                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16n]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, 4168n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n, sym("raw")],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Portable impl arm of rt_b_spawn: Linux clone thread launch and actor registration. */
// local
function xaAirRtW2pSpawnPortablePiece(): unknown {
  return [
    [
      sym("portable"),
      [
        sym("let"),
        [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 2097152n, 3n, 34n, -1n, 0n]]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("<"), [sym("sys"), sym("mprotect"), sym("stk"), 4096n, 0n], 0n],
          [
            sym("progn"),
            [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
            [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("semi"), sym("i64"), [sym("call"), "rt_w2p_semi_sz"]],
            [sym("nsz"), sym("i64"), [sym("if"), [sym("u>"), sym("semi"), 2097152n], 2097152n, sym("semi")]],
            [
              sym("tc"),
              sym("i64"),
              [
                sym("call"),
                "rt_w2p_alloc_thread_tc",
                sym("lid"),
                1n,
                sym("nsz"),
                [sym("+"), sym("stk"), 131072n],
                0n,
                0n,
                0n
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("tc"), 0n],
            [
              sym("progn"),
              [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
              [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let-mv"),
            [
              [sym("c_fn"), sym("val")],
              [sym("cap_b"), sym("i64")],
              [sym("cap_bump"), sym("i64")],
              [sym("cap_e"), sym("i64")]
            ],
            [sym("call"), "rt_w2p_copy_capture", sym("fn"), sym("tc")],
            [
              sym("if"),
              [sym("<"), sym("cap_b"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1n],
                [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
                [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                [
                  sym("let"),
                  [
                    [sym("ns0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n]],
                    [sym("rb0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120n]],
                    [sym("rc0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136n]]
                  ],
                  [sym("if"), [sym("!="), sym("ns0"), 0n], [sym("sys-void"), sym("munmap"), sym("ns0"), sym("nsz")]],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("rb0"), 0n], [sym(">"), sym("rc0"), 0n]],
                    [sym("sys-void"), sym("munmap"), sym("rb0"), [sym("shl"), sym("rc0"), 3n]]
                  ]
                ],
                [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
                [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                [
                  sym("if"),
                  [sym("=="), sym("cap_b"), -3n],
                  [sym("call-void"), "rt_gc_oom"],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_msg_err"]]
                ],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("cap_b"), 0n],
              [
                sym("let"),
                [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
                [sym("store"), sym("i64"), sym("tp"), 40n, sym("cap_b")],
                [sym("store"), sym("i64"), sym("tp"), 48n, sym("cap_e")],
                [sym("store"), sym("i64"), sym("tp"), 56n, sym("cap_bump")],
                [sym("store"), sym("i64"), sym("tp"), 64n, 0n],
                [sym("store"), sym("i64"), sym("tp"), 72n, 0n]
              ]
            ],
            [
              sym("let"),
              [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]],
              [sym("memset"), sym("ap"), [sym("trunc"), sym("i8"), 0n], 120n],
              [sym("store"), sym("i64"), sym("ap"), 0n, sym("lid")],
              [sym("store-rel"), sym("i64"), sym("ap"), 40n, 1n],
              [sym("store"), sym("i64"), sym("ap"), 64n, sym("stk")],
              [sym("store"), sym("i64"), sym("ap"), 72n, 2097152n],
              [sym("store"), sym("val"), sym("ap"), 80n, sym("c_fn")],
              [sym("store"), sym("i64"), sym("ap"), 88n, sym("amsg")],
              [sym("store"), sym("i64"), sym("ap"), 96n, sym("cap_b")],
              [sym("store"), sym("i64"), sym("ap"), 104n, sym("cap_bump")],
              [sym("store"), sym("i64"), sym("ap"), 112n, sym("cap_e")]
            ],
            [
              sym("let*"),
              [
                [sym("alk"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
                [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 1023n]],
                [
                  sym("slot"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), sym("bkt"), 3n]]]
                ]
              ],
              [sym("call-void"), "rt_spin_lock", sym("alk")],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("act")],
                8n,
                [sym("load"), sym("i64"), sym("slot"), 0n]
              ],
              [sym("store-rel"), sym("i64"), sym("slot"), 0n, sym("act")],
              [sym("call-void"), "rt_spin_unlock", sym("alk")]
            ],
            [
              sym("let"),
              [
                [
                  sym("tid"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_pal_spawn_thread",
                    [sym("sym-addr"), "rt_w2p_actor_child_entry"],
                    sym("act"),
                    sym("stk"),
                    2097152n,
                    sym("tc"),
                    1n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("u>"), sym("tid"), -4096n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w2p_actor_unlink", sym("act")],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n, 0n],
                  [
                    sym("let"),
                    [[sym("lcur"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 1n]]],
                    [
                      sym("while"),
                      [sym("and"), [sym("!="), sym("lcur"), 0n], [sym("!="), sym("lcur"), 1n]],
                      [
                        sym("let"),
                        [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lcur")], 0n]]],
                        [sym("call-void"), "rt_w2p_msg_free", sym("lcur")],
                        [sym("set!"), sym("lcur"), sym("nxt")]
                      ]
                    ]
                  ],
                  [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1n],
                  [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
                  [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                  [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                  [
                    sym("let"),
                    [
                      [sym("ns0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 16n]],
                      [sym("rb0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 120n]],
                      [sym("rc0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 136n]]
                    ],
                    [sym("if"), [sym("!="), sym("ns0"), 0n], [sym("sys-void"), sym("munmap"), sym("ns0"), sym("nsz")]],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("rb0"), 0n], [sym(">"), sym("rc0"), 0n]],
                      [sym("sys-void"), sym("munmap"), sym("rb0"), [sym("shl"), sym("rc0"), 3n]]
                    ]
                  ],
                  [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                  [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
                  [
                    sym("if"),
                    [sym(">"), sym("cap_b"), 0n],
                    [sym("sys-void"), sym("munmap"), sym("cap_b"), [sym("-"), sym("cap_e"), sym("cap_b")]]
                  ],
                  [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("nid"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
                  ],
                  [
                    sym("raw"),
                    sym("i64"),
                    [sym("or"), [sym("shl"), sym("nid"), 32n], [sym("and"), sym("lid"), 4294967295n]]
                  ],
                  [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16n]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, 4168n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n, sym("raw")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Rebuilds rt_b_spawn from platform impl pieces so every helper stays under the size cap. */
// local
function xaAirRtW2pSpawnForm(): unknown {
  return xaAirRtW2pConcat([
    [
      sym("routine"),
      "rt_b_spawn",
      [[sym("fn"), sym("val")], [sym("args"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_w2p_in_jit_call_p"], 0n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_jit_spawn"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7n], 4n],
        [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), [sym("val->i64"), sym("args")]]],
        [
          sym("while"),
          [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
          [
            sym("set!"),
            sym("cur"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("cur"), 7n],
          [
            sym("progn"),
            [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_w2p_spawn_list"], sym("cur")],
            [sym("ret"), [null]]
          ]
        ]
      ],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("args")]],
      [
        sym("impl"),
        [sym("static"), [sym("progn")]],
        [sym("linux"), [sym("call-void"), "rt_lib_stop_check"]],
        [sym("apple"), [sym("call-void"), "rt_lib_stop_check"]],
        [sym("android"), [sym("call-void"), "rt_lib_stop_check"]]
      ],
      [sym("call-void"), "rt_w2p_reap_dead_threads"],
      [sym("call-void"), "rt_w2p_enter_multicore"],
      [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_ok"]],
      [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_err"]],
      [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_down"]],
      [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_normal"]],
      [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_error"]],
      [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_noproc"]],
      [sym("call"), "rt_w2p_actor_ensure_self"]
    ],
    [
      xaAirRtW2pConcat([
        [sym("let"), [[sym("amsg"), sym("i64"), [sym("call"), "rt_wire_encode", sym("args"), 256n]]]],
        [
          xaAirRtW2pConcat([
            [
              sym("let"),
              [
                [sym("lid"), sym("i64"), [sym("call"), "rt_w2p_alloc_local_id"]],
                [sym("act"), sym("i64"), [sym("call"), "rt_perm_alloc_try", 120n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("act"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                  [sym("call-void"), "rt_gc_oom"],
                  [sym("ret"), [null]]
                ]
              ]
            ],
            [xaAirRtW2pConcat([[sym("impl")], xaAirRtW2pSpawnApplePiece(), xaAirRtW2pSpawnPortablePiece()])]
          ])
        ]
      ])
    ]
  ]);
}

/** Part 6 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_sb_cap_err_val .. rt_b_send (4 routines). */
// local
function xaAirRtW2pActorPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_sb_cap_err_val",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_sb_cap_err"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_w2p_err_type_val",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_err_type"],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_w2p_send_remote",
      [[sym("raw_pid"), sym("i64")], [sym("dst_node"), sym("i64")], [sym("msg"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("peer"), sym("i64"), [sym("call"), "rt_w2p_peer_lookup", sym("dst_node")]]],
        [
          sym("if"),
          [sym("=="), sym("peer"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("enc"), sym("i64"), [sym("call"), "rt_wire_encode", sym("msg"), 1n]],
            [
              sym("plen"),
              sym("i64"),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("enc")], 16n], 4294967295n]
            ],
            [sym("hdr"), sym("ptr"), [sym("alloca"), 16n]],
            [sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]
          ],
          [
            sym("if"),
            [sym("<"), sym("now"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("let"),
            [[sym("dl"), sym("i64"), [sym("+"), sym("now"), 999999999n]]],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w2p_tcp_lock_until", [sym("+"), sym("peer"), 16n], sym("dl")], 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [[sym("fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n]]],
              [
                sym("if"),
                [sym("<"), sym("fd"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]],
                  [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("store"), sym("i32"), sym("hdr"), 0n, [sym("trunc"), sym("i32"), sym("plen")]],
              [sym("store"), sym("i64"), sym("hdr"), 4n, sym("raw_pid")],
              [
                sym("let*"),
                [
                  [
                    sym("ok1"),
                    sym("i64"),
                    [sym("call"), "rt_w2p_tcp_write_until", sym("fd"), [sym("ptr->i64"), sym("hdr")], 12n, sym("dl")]
                  ],
                  [
                    sym("ok2"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("ok1"), 0n],
                      [
                        sym("call"),
                        "rt_w2p_tcp_write_until",
                        sym("fd"),
                        [sym("+"), sym("enc"), 24n],
                        sym("plen"),
                        sym("dl")
                      ],
                      -1n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("ok2"), 0n],
                  [
                    sym("progn"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n, -1n],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]],
                    [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]],
                [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                [sym("ret"), sym("msg")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_send",
      [[sym("pid"), sym("val")], [sym("msg"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("let"),
        [[sym("wp"), sym("i64"), [sym("val->i64"), sym("pid")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wp"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5n]], 0n], 248n],
              72n
            ]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_not_pid"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("raw_pid"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5n]], 8n]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
              0n
            ],
            [sym("call-void"), "rt_w2p_enter_multicore"]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 264n]], 0n],
              0n
            ],
            [sym("call"), "rt_w2p_actor_ensure_self"]
          ],
          [
            sym("let"),
            [
              [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32n]],
              [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295n]],
              [
                sym("my_node"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("dst_node"), sym("my_node")], [sym("!="), sym("dst_node"), 0n]],
              [sym("tailcall"), "rt_w2p_send_remote", sym("raw_pid"), sym("dst_node"), sym("msg")]
            ],
            [
              sym("let*"),
              [
                [sym("mw"), sym("i64"), [sym("val->i64"), sym("msg")]],
                [sym("is_fx"), sym("b1"), [sym("=="), [sym("and"), sym("mw"), 7n], 0n]],
                [sym("is_nil"), sym("b1"), [sym("=="), sym("mw"), 7n]],
                [sym("is_t"), sym("b1"), [sym("=="), sym("mw"), [sym("val->i64"), [sym("true")]]]],
                [sym("enc"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("or"), sym("is_fx"), sym("is_nil"), sym("is_t")],
                [
                  sym("progn"),
                  [sym("set!"), sym("enc"), [sym("call"), "rt_w2p_msg_alloc", 0n]],
                  [
                    sym("if"),
                    [sym("=="), sym("enc"), 0n],
                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("enc")],
                    16n,
                    [sym("if"), sym("is_t"), [sym("or"), [sym("shl"), 1n, 59n], 1n], [sym("shl"), 1n, 59n]]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("enc")],
                    24n,
                    [sym("if"), sym("is_t"), 0n, sym("mw")]
                  ]
                ],
                [sym("set!"), sym("enc"), [sym("call"), "rt_wire_encode", sym("msg"), 256n]]
              ],
              [
                sym("let"),
                [[sym("act"), sym("i64"), [sym("call"), "rt_w2p_actor_lookup", sym("dst_local")]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("act"), 0n],
                    [sym("=="), [sym("call"), "rt_w2p_actor_send_if_alive", sym("act"), sym("enc")], 0n]
                  ],
                  [sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                ]
              ],
              [sym("ret"), sym("msg")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 7 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_w2p_recv_mbox_impl .. rt_b_recv (2 routines). */
// local
function xaAirRtW2pActorPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_recv_mbox_impl",
      [[sym("dl_ns"), sym("i64")]],
      sym("->"),
      [sym("val"), sym("i64")],
      [
        sym("let"),
        [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69720n]], 0n], 0n],
          [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc0")]
        ],
        [
          sym("let"),
          [
            [
              sym("act"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 264n]], 0n]
            ],
            [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
          ],
          [
            sym("if"),
            [sym("=="), sym("act"), 0n],
            [sym("set!"), sym("act"), [sym("call"), "rt_w2p_actor_ensure_self"]]
          ],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let*"),
              [
                [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
                [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 24n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("m"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("!="), [sym("load-acq"), sym("i64"), sym("ap"), 16n], 0n],
                    [
                      sym("let"),
                      [[sym("raw"), sym("i64"), [sym("xchg"), sym("i64"), sym("ap"), 16n, 0n]]],
                      [
                        sym("if"),
                        [sym("!="), sym("raw"), 0n],
                        [
                          sym("if"),
                          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("raw")], 0n], 0n],
                          [sym("set!"), sym("m"), sym("raw")],
                          [
                            sym("let"),
                            [[sym("rev"), sym("i64"), 0n], [sym("c"), sym("i64"), sym("raw")]],
                            [
                              sym("while"),
                              [sym("!="), sym("c"), 0n],
                              [
                                sym("let"),
                                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 0n]]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 0n, sym("rev")],
                                [sym("set!"), sym("rev"), sym("c")],
                                [sym("set!"), sym("c"), sym("nx")]
                              ]
                            ],
                            [
                              sym("store"),
                              sym("i64"),
                              sym("ap"),
                              24n,
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rev")], 0n]
                            ],
                            [sym("set!"), sym("m"), sym("rev")]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("m"), 0n],
                    [
                      sym("progn"),
                      [sym("if"), [sym("=="), sym("dl_ns"), 0n], [sym("ret"), [null], 0n]],
                      [
                        sym("let"),
                        [[sym("s1"), sym("i64"), [sym("+"), [sym("xadd"), sym("i64"), sym("ap"), 32n, 1n], 1n]]],
                        [
                          sym("if"),
                          [sym("!="), [sym("load-acq"), sym("i64"), sym("ap"), 16n], 0n],
                          [sym("progn"), [sym("xadd"), sym("i64"), sym("ap"), 32n, -1n], [sym("continue")]]
                        ],
                        [
                          sym("impl"),
                          [sym("static"), [sym("progn")]],
                          [
                            sym("linux"),
                            [
                              sym("if"),
                              [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n],
                                0n
                              ],
                              [
                                sym("progn"),
                                [sym("xadd"), sym("i64"), sym("ap"), 32n, -1n],
                                [sym("call-void"), "rt_lib_stop_check"],
                                [sym("ret"), [null], 0n]
                              ]
                            ]
                          ],
                          [
                            sym("apple"),
                            [
                              sym("if"),
                              [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n],
                                0n
                              ],
                              [
                                sym("progn"),
                                [sym("xadd"), sym("i64"), sym("ap"), 32n, -1n],
                                [sym("call-void"), "rt_lib_stop_check"],
                                [sym("ret"), [null], 0n]
                              ]
                            ]
                          ],
                          [
                            sym("android"),
                            [
                              sym("if"),
                              [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n],
                                0n
                              ],
                              [
                                sym("progn"),
                                [sym("xadd"), sym("i64"), sym("ap"), 32n, -1n],
                                [sym("call-void"), "rt_lib_stop_check"],
                                [sym("ret"), [null], 0n]
                              ]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym(">"), sym("dl_ns"), 0n],
                          [
                            sym("let"),
                            [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                            [
                              sym("if"),
                              [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl_ns")]],
                              [sym("progn"), [sym("xadd"), sym("i64"), sym("ap"), 32n, -1n], [sym("ret"), [null], 0n]]
                            ],
                            [
                              sym("let*"),
                              [
                                [sym("rem"), sym("i64"), [sym("-"), sym("dl_ns"), sym("now")]],
                                [sym("sec"), sym("i64"), [sym("udiv"), sym("rem"), 1000000000n]],
                                [sym("nsec"), sym("i64"), [sym("-"), sym("rem"), [sym("*"), sym("sec"), 1000000000n]]],
                                [sym("tsp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
                              ],
                              [sym("store"), sym("i64"), sym("tsp"), 0n, sym("sec")],
                              [sym("store"), sym("i64"), sym("tsp"), 8n, sym("nsec")],
                              [
                                sym("sys-void"),
                                sym("futex"),
                                [sym("+"), sym("act"), 32n],
                                128n,
                                [sym("and"), sym("s1"), 4294967295n],
                                sym("ts_i"),
                                0n,
                                0n
                              ]
                            ]
                          ],
                          [
                            sym("sys-void"),
                            sym("futex"),
                            [sym("+"), sym("act"), 32n],
                            128n,
                            [sym("and"), sym("s1"), 4294967295n],
                            0n,
                            0n,
                            0n
                          ]
                        ],
                        [sym("xadd"), sym("i64"), sym("ap"), 32n, -1n]
                      ],
                      [sym("continue")]
                    ]
                  ]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ap"),
                  24n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 0n]
                ]
              ],
              [
                sym("let"),
                [[sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl"), [sym("shl"), 1n, 59n]], 0n],
                  [
                    sym("let"),
                    [[sym("imm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 24n]]],
                    [sym("call-void"), "rt_w2p_msg_free", sym("m")],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("fl"), 1n], 0n],
                      [sym("ret"), [sym("true")], 1n],
                      [sym("ret"), [sym("i64->val"), sym("imm")], 1n]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("tcr"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0n, [sym("or"), sym("m"), 1n]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69656n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69664n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69672n]], 0n, sym("ts_i")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69680n]], 0n, 1n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69688n]], 0n, 0n]
              ],
              [
                sym("let-mv"),
                [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
                [sym("call"), "rt_wire_decode", sym("m")],
                [sym("call"), "rt_w2p_pool_rec_clear"],
                [sym("call-void"), "rt_w2p_msg_free", sym("m")],
                [
                  sym("let"),
                  [[sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69720n]], 0n], 0n],
                    [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc1")]
                  ]
                ],
                [sym("if"), [sym("!="), sym("ok"), 0n], [sym("ret"), sym("mv"), 1n]]
              ]
            ]
          ],
          [sym("ret"), [null], 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_recv",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("let"),
        [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
        [
          sym("if"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("st")], 7n], 1n],
          [
            sym("let"),
            [
              [
                sym("hd"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1n]], 8n]
              ],
              [
                sym("tl"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1n]], 16n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("val->i64"), sym("hd")], 7n], 1n],
              [sym("tailcall"), "rt_w2p_err_type_val"]
            ],
            [sym("tc-store"), sym("root-stash"), sym("tl")],
            [
              sym("ret"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hd")], 1n]], 8n]
            ]
          ]
        ]
      ],
      [
        sym("let-mv"),
        [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
        [sym("call"), "rt_w2p_recv_mbox_impl", -1n],
        [sym("ret"), sym("mv")]
      ]
    ]
  ];
}

/** Part 8 of the actor routine bundle assembled by xa-air-rt-w2p-actor-routines: rt_b_recv_timeout .. rt_b_monitor (6 routines). */
// local
function xaAirRtW2pActorPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_recv_timeout",
      [[sym("ms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("let"),
        [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
          [
            sym("if"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("st")], 7n], 1n],
            [
              sym("let*"),
              [
                [
                  sym("env"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1n]], 8n]
                ],
                [
                  sym("tl"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 1n]], 16n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("env")], 7n], 1n],
                [sym("tailcall"), "rt_w2p_err_type_val"]
              ],
              [sym("tc-store"), sym("root-stash"), sym("tl")],
              [
                sym("let*"),
                [
                  [
                    sym("hd"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("env")], 1n]], 8n]
                  ],
                  [sym("ok_s"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_ok"]]]
                ],
                [sym("ret"), [sym("call"), "rt_b_cons", sym("ok_s"), sym("hd")]]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [[sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3n]], [sym("dl"), sym("i64"), 0n]],
          [
            sym("if"),
            [sym(">"), sym("m"), 0n],
            [
              sym("let"),
              [
                [sym("mc"), sym("i64"), [sym("if"), [sym(">"), sym("m"), 4611686018427n], 4611686018427n, sym("m")]],
                [sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]
              ],
              [
                sym("if"),
                [sym(">="), sym("now"), 0n],
                [sym("set!"), sym("dl"), [sym("+"), sym("now"), [sym("*"), sym("mc"), 1000000n]]]
              ]
            ]
          ],
          [
            sym("let-mv"),
            [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
            [sym("call"), "rt_w2p_recv_mbox_impl", sym("dl")],
            [sym("if"), [sym("=="), sym("ok"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [
                [sym("mv_keep"), sym("val"), sym("mv")],
                [sym("ok_s"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_ok"]]]
              ],
              [sym("ret"), [sym("call"), "rt_b_cons", sym("ok_s"), sym("mv_keep")]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_recv_stash_take",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("let"),
        [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
        [sym("tc-store"), sym("root-stash"), [null]],
        [sym("ret"), [sym("if"), [sym("=="), [sym("val->i64"), sym("st")], 0n], [null], sym("st")]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_recv_stash_put",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("if"),
        [sym("!="), [sym("val->i64"), sym("lst")], 7n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("lst")], 7n], 1n],
            [sym("tailcall"), "rt_w2p_err_type_val"]
          ],
          [
            sym("let"),
            [[sym("ad"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
            [
              sym("if"),
              [sym(">"), sym("ad"), 0n],
              [
                sym("let"),
                [
                  [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                  [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("lst")], 1n]],
                  [
                    sym("a0"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 63424n]], 0n]
                  ],
                  [sym("cur_hp"), sym("i64"), [sym("hp-get")]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("obj"), sym("a0")], [sym("u<"), sym("obj"), sym("cur_hp")]],
                  [
                    sym("let"),
                    [
                      [
                        sym("top"),
                        sym("ptr"),
                        [
                          sym("i64->ptr"),
                          [sym("+"), [sym("+"), sym("tc"), 63424n], [sym("shl"), [sym("-"), sym("ad"), 1n], 5n]]
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("top"),
                      16n,
                      [sym("or"), [sym("load"), sym("i64"), sym("top"), 16n], 1n]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("tc-store"), sym("root-stash"), sym("lst")],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_b_recv_deadline",
      [[sym("ms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("let"),
        [[sym("wm"), sym("i64"), [sym("val->i64"), sym("ms")]]],
        [sym("if"), [sym("=="), sym("wm"), 7n], [sym("ret"), [sym("i64->val"), -8n]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3n]]],
          [sym("if"), [sym("<="), sym("m"), 0n], [sym("ret"), [sym("i64->val"), 0n]]],
          [
            sym("let"),
            [
              [sym("mc"), sym("i64"), [sym("if"), [sym(">"), sym("m"), 1000000000n], 1000000000n, sym("m")]],
              [sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]
            ],
            [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), [sym("i64->val"), 0n]]],
            [
              sym("let*"),
              [
                [sym("dl"), sym("i64"), [sym("+"), sym("now"), [sym("*"), sym("mc"), 1000000n]]],
                [sym("mx"), sym("i64"), 1152921504606846975n],
                [sym("clamped"), sym("i64"), [sym("if"), [sym("u>"), sym("dl"), sym("mx")], sym("mx"), sym("dl")]]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("clamped"), 3n]]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_recv_mbox_raw",
      [[sym("dl"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("let"),
        [[sym("wd"), sym("i64"), [sym("val->i64"), sym("dl")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wd"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let-mv"),
          [[sym("mv"), sym("val")], [sym("ok"), sym("i64")]],
          [sym("call"), "rt_w2p_recv_mbox_impl", [sym("sar"), sym("wd"), 3n]],
          [sym("if"), [sym("=="), sym("ok"), 0n], [sym("ret"), [null]]],
          [
            sym("let"),
            [
              [sym("mv_keep"), sym("val"), sym("mv")],
              [sym("ok_s"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_ok"]]]
            ],
            [sym("ret"), [sym("call"), "rt_b_cons", sym("ok_s"), sym("mv_keep")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_monitor",
      [[sym("pid"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 32n],
      [
        sym("let"),
        [[sym("wp"), sym("i64"), [sym("val->i64"), sym("pid")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wp"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5n]], 0n], 248n],
              72n
            ]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_not_pid"]],
            [sym("ret"), [null]]
          ]
        ],
        [sym("call-void"), "rt_w2p_enter_multicore"],
        [
          sym("let*"),
          [
            [sym("self_act"), sym("i64"), [sym("call"), "rt_w2p_actor_ensure_self"]],
            [
              sym("raw_pid"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pid")], 5n]], 8n]
            ],
            [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32n]],
            [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295n]],
            [
              sym("my_node"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("dst_node"), sym("my_node")], [sym("=="), sym("dst_node"), 0n]],
            [
              sym("let"),
              [[sym("target"), sym("i64"), [sym("call"), "rt_w2p_actor_lookup", sym("dst_local")]]],
              [
                sym("if"),
                [sym("!="), sym("target"), 0n],
                [
                  sym("let"),
                  [
                    [sym("mn"), sym("i64"), [sym("call"), "rt_w2p_mon_alloc"]],
                    [sym("mlk"), sym("i64"), [sym("+"), sym("target"), 48n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("mn"), 0n],
                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
                  ],
                  [sym("call-void"), "rt_spin_lock", sym("mlk")],
                  [
                    sym("if"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 40n], 0n],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("mn")],
                        0n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 0n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("mn")],
                        8n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("target")], 56n]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("target")], 56n, sym("mn")],
                      [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                      [sym("ret"), [sym("true")]]
                    ]
                  ],
                  [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                  [sym("call-void"), "rt_w2p_mon_free", sym("mn")]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [
                sym("np"),
                sym("val"),
                [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_noproc"]]
              ],
              [sym("dn"), sym("val"), [sym("call"), "rt_b_string_to_symbol", [sym("data"), "rt_d_w2p_sym_down"]]],
              [
                sym("msg_val"),
                sym("val"),
                [
                  sym("call"),
                  "rt_b_cons",
                  sym("dn"),
                  [sym("call"), "rt_b_cons", sym("pid"), [sym("call"), "rt_b_cons", sym("np"), [null]]]
                ]
              ],
              [sym("enc"), sym("i64"), [sym("call"), "rt_wire_encode", sym("msg_val"), 0n]]
            ],
            [sym("call-void"), "rt_w2p_actor_push_msg", sym("self_act"), sym("enc")],
            [sym("ret"), [sym("true")]]
          ]
        ]
      ]
    ]
  ];
}

/** Returns Wave 2 Parallel actor mailbox, spawn, send, recv, and monitor routines. */
export function xaAirRtW2pActorRoutines(): unknown {
  return xaAirRtW2pConcat([
    xaAirRtW2pActorPart01(),
    xaAirRtW2pActorPart02(),
    xaAirRtW2pActorPart03(),
    xaAirRtW2pActorPart04(),
    xaAirRtW2pActorPart05(),
    [xaAirRtW2pSpawnForm()],
    xaAirRtW2pActorPart06(),
    xaAirRtW2pActorPart07(),
    xaAirRtW2pActorPart08()
  ]);
}

/**
 * Returns the young-symbol sweep routines: interning a nursery symbol marks its bucket in a bitmap that follows the
 * symbol table, so a single-core minor collection sweeps only the marked buckets instead of all 16384 chains.
 */
export function xaAirRtW2pSymSweepRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_sym_young",
      [[sym("bkt"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("wa"),
            sym("i64"),
            [
              sym("+"),
              [
                sym("+"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n],
                131072n
              ],
              [sym("shl"), [sym("shr"), sym("bkt"), 6n], 3n]
            ]
          ]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("wa")],
          0n,
          [
            sym("or"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 0n],
            [sym("shl"), 1n, [sym("and"), sym("bkt"), 63n]]
          ]
        ],
        [sym("tc-store"), sym("weak-sym-dirty"), [sym("or"), [sym("tc-load"), sym("weak-sym-dirty")], 1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sym_young_clear",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("tc-store"), sym("weak-sym-dirty"), 0n],
      [
        sym("let"),
        [
          [
            sym("bkts"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("bkts"), 0n],
          [
            sym("memset"),
            [sym("i64->ptr"), [sym("+"), sym("bkts"), 131072n]],
            [sym("trunc"), sym("i8"), 0n],
            2048n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sym_sweep_chain",
      [
        [sym("bp"), sym("i64")],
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
          [sym("scur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n]],
          [sym("pa"), sym("i64"), sym("bp")],
          [sym("any_surv"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("!="), sym("scur"), 0n],
          [
            sym("let"),
            [
              [
                sym("snxt"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("scur"), 24n]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u<"), [sym("-"), sym("scur"), sym("ns")], sym("nsz")],
                [sym("u<"), [sym("-"), sym("scur"), sym("os")], sym("osz")]
              ],
              [
                sym("let"),
                [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scur")], 0n]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
                  [
                    sym("let"),
                    [[sym("moved"), sym("i64"), [sym("-"), sym("hdr"), 1n]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0n, sym("moved")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("moved"), 24n]], 0n, sym("snxt")],
                    [sym("set!"), sym("pa"), [sym("+"), sym("moved"), 24n]],
                    [sym("set!"), sym("any_surv"), 1n]
                  ],
                  [
                    sym("let"),
                    [[sym("wsp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_weak_swept"]]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0n, sym("snxt")],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("wsp"),
                      0n,
                      [sym("+"), [sym("load"), sym("i64"), sym("wsp"), 0n], 1n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("pa"), [sym("+"), sym("scur"), 24n]]
            ],
            [sym("set!"), sym("scur"), sym("snxt")]
          ]
        ],
        [sym("ret"), sym("any_surv")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sym_sweep_table",
      [
        [sym("ns"), sym("i64")],
        [sym("nsz"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("osz"), sym("i64")],
        [sym("is_maj"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("bkts"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
          ],
          [sym("bm"), sym("i64"), [sym("+"), sym("bkts"), 131072n]],
          [sym("keep"), sym("i64"), [sym("if"), [sym("=="), [sym("tc-load"), sym("old-start")], 0n], 1n, 0n]],
          [sym("any_surv"), sym("i64"), 0n],
          [sym("w"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("is_maj"), 0n],
          [
            sym("progn"),
            [sym("memset"), [sym("i64->ptr"), sym("bm")], [sym("trunc"), sym("i8"), 0n], 2048n],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("w"), 256n],
          [
            sym("let*"),
            [
              [sym("wa"), sym("i64"), [sym("+"), sym("bm"), [sym("shl"), sym("w"), 3n]]],
              [sym("bits"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 0n]],
              [sym("left"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("!="), sym("bits"), 0n],
              [
                sym("progn"),
                [
                  sym("while"),
                  [sym("!="), sym("bits"), 0n],
                  [
                    sym("let"),
                    [[sym("b"), sym("i64"), [sym("ctz"), sym("bits")]]],
                    [
                      sym("if"),
                      [
                        sym("!="),
                        [
                          sym("call"),
                          "rt_w2p_sym_sweep_chain",
                          [sym("+"), sym("bkts"), [sym("shl"), [sym("+"), [sym("shl"), sym("w"), 6n], sym("b")], 3n]],
                          sym("ns"),
                          sym("nsz"),
                          sym("os"),
                          sym("osz")
                        ],
                        0n
                      ],
                      [
                        sym("progn"),
                        [sym("set!"), sym("any_surv"), 1n],
                        [
                          sym("if"),
                          [sym("!="), sym("keep"), 0n],
                          [sym("set!"), sym("left"), [sym("or"), sym("left"), [sym("shl"), 1n, sym("b")]]]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("bits"), [sym("and"), sym("bits"), [sym("-"), sym("bits"), 1n]]]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wa")], 0n, sym("left")]
              ]
            ]
          ],
          [sym("set!"), sym("w"), [sym("+"), sym("w"), 1n]]
        ],
        [sym("ret"), sym("any_surv")]
      ]
    ]
  ];
}

/**
 * Public export concatenating all Wave 2 Parallel Alien-S v2 routines across the 4 shards
 * in exact template order.
 */
export function xaAirRtW2pRoutines(): unknown {
  return xaAirRtW2pConcat([
    xaAirRtW2pLockCodecRoutines(),
    xaAirRtW2pXferRoutines(),
    xaAirRtW2pSymRoutines(),
    xaAirRtW2pPoolRoutines(),
    xaAirRtW2pActorRoutines(),
    xaAirRtW2pTcpRoutines(),
    xaAirRtW2pPoolGrowRoutines(),
    xaAirRtW2pSymSweepRoutines()
  ]);
}

