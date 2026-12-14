// [Alien pure view (js) | 84 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Build a 6-element MIR dump fixture with explicit jump-table metadata `jtbls`. */
// local
/** @param {string} fname @param {bigint} ngc @param {readonly unknown[]} insts @param {readonly unknown[]} jtbls @returns {readonly unknown[]} */
function xavPolJtblDump(fname, ngc, insts, jtbls) {
  return [sym("xa-air-mir-dump"), "v1pol", null, null, [[fname, ngc, 80n, true, insts, jtbls]]];
}

/** Build a 5-element MIR dump fixture (no jump-table metadata). */
// local
/** @param {string} fname @param {bigint} ngc @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavPolDump(fname, ngc, insts) {
  return [sym("xa-air-mir-dump"), "v1pol", null, null, [[fname, ngc, 80n, true, insts]]];
}

/** Pin representative public ACR labels and their argument counts for both MIR backends. */
// local
/** @returns {readonly [string, bigint][]} */
function xavPolAcrPublic() {
  return [
    cons("rt_acr_io_fd_flock", 2n),
    cons("rt_acr_io_fd_fdatasync", 1n),
    cons("rt_acr_io_fd_fsync_dir", 1n),
    cons("rt_acr_udp_send_gso", 6n),
    cons("rt_acr_udp_recv_gro", 3n),
    cons("rt_acr_unix_read_line", 1n),
    cons("rt_acr_recv_deadline", 1n),
    cons("rt_acr_sys_time_ns", 0n),
    cons("rt_acr_sys_wall_seconds", 0n)
  ];
}

/** Cover the former wildcard families as well as other internal ACR namespaces. */
// local
/** @returns {readonly string[]} */
function xavPolAcrInternal() {
  return [
    "rt_acr_udp_cqe",
    "rt_acr_udp_ring_dispose",
    "rt_acr_udp_reclaim",
    "rt_acr_udp_gro_split",
    "rt_acr_io_fake",
    "rt_acr_unix_fake",
    "rt_acr_zc_cqe",
    "rt_acr_upb_recycle_locked",
    "rt_acr_dio_flock_wait",
    "rt_acr_epoll_wait_fd"
  ];
}

/** Initialize the fixture's declared argument registers. The direct table assertion below pins arity. */
// local
/** @param {readonly bigint[]} regs @param {bigint} n @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavPolAcrArgs(regs, n, acc) {
  if ((n === 0n)) {
    return reverse(acc);
  } else {
    return xavPolAcrArgs(tail(regs), al_wrap((n - 1n)), cons([4n, head(regs), 0n], acc));
  }
}

/** Build a framed x86-64 call fixture after a call that clobbers the argument registers. */
// local
/** @param {string} tgt @param {bigint} arity @returns {readonly unknown[]} */
function xavPolAcrCall(tgt, arity) {
  return xavPolDump("xfn_acr_policy", 0n, append(
    [[0n, "xfn_acr_policy"], [18n, 5n], [1n, 5n, 4n], [20n, 0n], [9n, "rt_acr_self"]],
    append(
      xavPolAcrArgs([7n, 6n, 2n, 1n, 8n, 9n], arity, null),
      [[9n, tgt], [1n, 4n, 5n], [19n, 5n], [21n]]
    )
  ));
}

/** Check public call admission and assert the arity table separately. */
// local
/** @param {readonly [string, bigint][]} specs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavPolAcrPos(specs, acc) {
  if ((specs === null)) {
    return acc;
  } else {
    const spec = head(specs);
    const tgt = head(spec);
    const arity = tail(spec);
    if ((!(xavAmirRtArityAcr(tgt) === arity))) {
      throw new Error(("wrong public ACR arity: " + tgt));
    } else {
      return xavPolAcrPos(tail(specs), cons([("acr-public-" + tgt), null, xavPolAcrCall(tgt, arity)], acc));
    }
  }
}

/** Reject every internal callee at the target policy, not due to malformed instructions. */
// local
/** @param {readonly string[]} targets @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavPolAcrNeg(targets, acc) {
  if ((targets === null)) {
    return acc;
  } else {
    const tgt = head(targets);
    return xavPolAcrNeg(tail(targets), cons(
      [
        ("acr-internal-" + tgt),
        null,
        xavPolAcrCall(tgt, 6n),
        ("non-user-callable runtime routine: " + tgt)
      ],
      acc
    ));
  }
}

/** Positive Phase V1 policy fixtures: every case MUST pass Tier A (and those marked strict MUST pass Tier B too). */
// local
/** @returns {readonly unknown[]} */
function xavPolPosCases() {
  return [
    [
      "v1-pos-jtbl-cmp-jae",
      true,
      xavPolJtblDump("xfn_v1p1", 0n, [
        [0n, "xfn_v1p1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [10n, 0n, 2n],
        [5n, "ae", "xjtd_v1p1"],
        [15n, 11n, "xjtbl_v1p1"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1p1"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1p1"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1p1", "xjta_v1p1", "xjtd_v1p1"]])
    ],
    [
      "v1-pos-jtbl-and-mask",
      true,
      xavPolJtblDump("xfn_v1p2", 0n, [
        [0n, "xfn_v1p2"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [31n, 0n, 3n],
        [15n, 11n, "xjtbl_v1p2"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1p2"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1p2"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1p2", "xjta_v1p2", "xjtd_v1p2", "xjtd_v1p2", "xjtd_v1p2"]])
    ],
    [
      "v1-pos-jtbl-shr-63",
      true,
      xavPolJtblDump("xfn_v1p3", 0n, [
        [0n, "xfn_v1p3"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [35n, 0n, 63n],
        [15n, 11n, "xjtbl_v1p3"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1p3"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1p3"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1p3", "xjta_v1p3", "xjtd_v1p3"]])
    ],
    [
      "v1-pos-staged-vec-window",
      true,
      xavPolDump("xfn_v1p4", 2n, [
        [0n, "xfn_v1p4"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [12n, 4n, 16n],
        [142n, 5n, -16n, 7n],
        [142n, 5n, -24n, 7n],
        [4n, 7n, 2n],
        [14n, 6n, 5n, -24n],
        [9n, "rt_b_vec"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "v1-pos-strict-pure-clo",
      true,
      xavPolDump("xfn_v1p5", 0n, [
        [0n, "xfn_v1p5"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [15n, 0n, "rt_clo_car"],
        [11n, 0n, 4n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "v1-pos-tierA-ffi",
      null,
      xavPolDump("xfn_v1p6", 0n, [
        [0n, "xfn_v1p6"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 0n],
        [4n, 6n, 0n],
        [9n, "rt_ffi_read_u8"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "v1-pos-strict-u64-helpers",
      true,
      xavPolDump("xfn_v1p7", 0n, [
        [0n, "xfn_v1p7"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [9n, "rt_w1d_val_to_low_u64"],
        [1n, 7n, 0n],
        [9n, "rt_w1d_u64_to_val"],
        [15n, 0n, "rt_clo_u64_add"],
        [11n, 0n, 4n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ]
  ];
}

/**
 * Jump-table fixture (Opus R107): `pre` leaves the index in rax, then `cmp r11, 2; jae` bounds r11 and the table load
 * indexes with rax. The x86-64 peephole leaves this shape after forwarding a spilled switch scrutinee into
 * `mov rax, r11` (mat_hyper -O2): rax is bounded only while it is a same-block copy of r11.
 */
// local
/** @param {string} p @param {readonly unknown[]} pre @returns {readonly unknown[]} */
function xavPolJtblCopyDump(p, pre) {
  const f = ("xfn_" + p);
  const jt = ("xjtbl_" + p);
  const ja = ("xjta_" + p);
  const jd = ("xjtd_" + p);
  return xavPolJtblDump(f, 0n, append(
    [[0n, f], [18n, 5n], [1n, 5n, 4n], [20n, 0n]],
    append(
      pre,
      [
        [10n, 11n, 2n],
        [5n, "ae", jd],
        [15n, 11n, jt],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, ja],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, jd],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    )
  ), [[jt, ja, jd]]);
}

/** Jump-table index copies (Opus R107): the bound of a compared register also covers its same-block copy. */
// local
/** @returns {readonly unknown[]} */
function xavPolPosJtblCopyCases() {
  return [
    [
      "v1-pos-jtbl-copy-of-compared",
      true,
      xavPolJtblCopyDump("v1cp1", [[1n, 11n, 0n], [36n, 11n, 3n], [1n, 0n, 11n]])
    ],
    ["v1-pos-jtbl-compared-is-copy", true, xavPolJtblCopyDump("v1cp2", [[36n, 0n, 3n], [1n, 11n, 0n]])]
  ];
}

/** Negative Phase V1.1 jump-table bounds fixtures: `(name strict-only-p dump expected-substr)`. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegJtblCases() {
  return [
    [
      "v1-neg-jtbl-copy-index-rewritten",
      null,
      xavPolJtblCopyDump("v1cn1", [[1n, 11n, 0n], [36n, 11n, 3n], [1n, 0n, 11n], [36n, 0n, 1n]]),
      "not proven in [0, 2)"
    ],
    [
      "v1-neg-jtbl-copy-source-rewritten",
      null,
      xavPolJtblCopyDump("v1cn2", [[1n, 11n, 0n], [36n, 11n, 3n], [1n, 0n, 11n], [11n, 11n, 1n]]),
      "not proven in [0, 2)"
    ],
    [
      "v1-neg-jtbl-copy-before-join",
      null,
      xavPolJtblCopyDump("v1cn3", [[1n, 11n, 0n], [36n, 11n, 3n], [10n, 0n, 0n], [5n, "ne", 7201n], [1n, 0n, 11n], [0n, 7201n]]),
      "not proven in [0, 2)"
    ],
    [
      "v1-neg-jtbl-test-ri",
      null,
      xavPolJtblDump("xfn_v1n1", 0n, [
        [0n, "xfn_v1n1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [13n, 0n, 1n],
        [15n, 11n, "xjtbl_v1n1"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1n1"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1n1"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1n1", "xjta_v1n1", "xjtd_v1n1"]]),
      "not proven in [0, 2)"
    ],
    [
      "v1-neg-jtbl-sar-ri",
      null,
      xavPolJtblDump("xfn_v1n2", 0n, [
        [0n, "xfn_v1n2"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [36n, 0n, 63n],
        [15n, 11n, "xjtbl_v1n2"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1n2"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1n2"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1n2", "xjta_v1n2", "xjtd_v1n2"]]),
      "not proven in [0, 2)"
    ],
    [
      "v1-neg-jtbl-signed-jge",
      null,
      xavPolJtblDump("xfn_v1n3", 0n, [
        [0n, "xfn_v1n3"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [10n, 0n, 2n],
        [5n, "ge", "xjtd_v1n3"],
        [15n, 11n, "xjtbl_v1n3"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1n3"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1n3"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1n3", "xjta_v1n3", "xjtd_v1n3"]]),
      "not proven in [0, 2)"
    ],
    [
      "v1-neg-jtbl-oob-span",
      null,
      xavPolJtblDump("xfn_v1n4", 0n, [
        [0n, "xfn_v1n4"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [10n, 0n, 3n],
        [5n, "ae", "xjtd_v1n4"],
        [15n, 11n, "xjtbl_v1n4"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1n4"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1n4"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1n4", "xjta_v1n4", "xjtd_v1n4"]]),
      "exceeds table span 2"
    ],
    [
      "v1-neg-jtbl-nonadj-cmp",
      null,
      xavPolJtblDump("xfn_v1n5", 0n, [
        [0n, "xfn_v1n5"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [10n, 0n, 2n],
        [1n, 0n, 3n],
        [5n, "ae", "xjtd_v1n5"],
        [15n, 11n, "xjtbl_v1n5"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1n5"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1n5"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1n5", "xjta_v1n5", "xjtd_v1n5"]]),
      "not proven in [0, 2)"
    ],
    [
      "v1-neg-jtbl-and-too-wide",
      null,
      xavPolJtblDump("xfn_v1n6", 0n, [
        [0n, "xfn_v1n6"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [31n, 0n, 3n],
        [15n, 11n, "xjtbl_v1n6"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1n6"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1n6"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1n6", "xjta_v1n6", "xjtd_v1n6"]]),
      "exceeds table span 2"
    ],
    [
      "v1-neg-jtbl-nometa-failclosed",
      null,
      xavPolDump("xfn_v1n7", 0n, [
        [0n, "xfn_v1n7"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 0n, 0n],
        [15n, 11n, "xjtbl_v1n7"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1n7"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "missing jump-table metadata"
    ]
  ];
}

/** Negative Phase V1.2 call.rt allowlist, --strict-unpriv, and argument provenance fixtures. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegCallCases() {
  return [
    [
      "v1-neg-call-rt-pal-mprotect",
      null,
      xavPolDump("xfn_v1n8", 0n, [
        [0n, "xfn_v1n8"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 0n],
        [4n, 6n, 4096n],
        [4n, 2n, 7n],
        [9n, "rt_pal_mprotect"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "non-user-callable runtime routine: rt_pal_mprotect"
    ],
    [
      "v1-neg-call-rt-gc-run",
      null,
      xavPolDump("xfn_v1n9", 0n, [
        [0n, "xfn_v1n9"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [9n, "rt_gc_run"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "non-user-callable runtime routine: rt_gc_run"
    ],
    [
      "v1-neg-call-rt-acr-reactor",
      null,
      xavPolDump("xfn_v1n10", 0n, [
        [0n, "xfn_v1n10"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [9n, "rt_acr_reactor_poll"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "non-user-callable runtime routine: rt_acr_reactor_poll"
    ],
    [
      "v1-neg-strict-ffi",
      true,
      xavPolDump("xfn_v1n11", 0n, [
        [0n, "xfn_v1n11"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 0n],
        [4n, 6n, 0n],
        [9n, "rt_ffi_read_u8"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8"
    ],
    [
      "v1-neg-strict-write-file",
      true,
      xavPolDump("xfn_v1n12", 0n, [
        [0n, "xfn_v1n12"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [9n, "rt_b_write_file"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file"
    ],
    [
      "v1-neg-strict-clo-write-file",
      true,
      xavPolDump("xfn_v1n13", 0n, [
        [0n, "xfn_v1n13"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [15n, 0n, "rt_clo_write_file"],
        [11n, 0n, 4n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_write_file"
    ],
    [
      "v1-neg-prov-tc-to-cons",
      null,
      xavPolDump("xfn_v1n14", 0n, [
        [0n, "xfn_v1n14"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [70n, 7n, 0n],
        [4n, 6n, 7n],
        [9n, "rt_b_cons"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "thread-context pointer passed in rdi to rt_b_cons"
    ],
    [
      "v1-neg-prov-frame-to-cons",
      null,
      xavPolDump("xfn_v1n15", 1n, [
        [0n, "xfn_v1n15"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [142n, 5n, -16n, 7n],
        [14n, 7n, 5n, -16n],
        [4n, 6n, 7n],
        [9n, "rt_b_cons"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "frame pointer passed in rdi to rt_b_cons"
    ],
    [
      "v1-neg-prov-staged-overrun",
      null,
      xavPolDump("xfn_v1n16", 1n, [
        [0n, "xfn_v1n16"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [142n, 5n, -16n, 7n],
        [4n, 7n, 2n],
        [14n, 6n, 5n, -16n],
        [9n, "rt_b_vec"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "overlaps protected frame header for rt_b_vec"
    ],
    [
      "v1-neg-prov-tc-callr",
      null,
      xavPolDump("xfn_v1n17", 0n, [
        [0n, "xfn_v1n17"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [70n, 11n, 0n],
        [59n, 11n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden indirect transfer to thread-context pointer in r11"
    ],
    [
      "v1-neg-prov-frame-callr",
      null,
      xavPolDump("xfn_v1n17b", 0n, [
        [0n, "xfn_v1n17b"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [14n, 11n, 5n, -16n],
        [59n, 11n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden indirect transfer to frame pointer in r11"
    ],
    [
      "v1-neg-prov-llbl-r10-callclo",
      null,
      xavPolDump("xfn_v1n18", 0n, [
        [0n, "xfn_v1n18"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 7n],
        [4n, 6n, 0n],
        [4n, 2n, 0n],
        [15n, 10n, 12n],
        [9n, "rt_call_clo"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 12n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "local code label passed in r10 to rt_call_clo"
    ],
    [
      "v1-neg-prov-staged-unbounded-cnt",
      null,
      xavPolDump("xfn_v1n19", 1n, [
        [0n, "xfn_v1n19"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [142n, 5n, -16n, 7n],
        [4n, 7n, 2147483647n],
        [14n, 6n, 5n, -16n],
        [9n, "rt_b_vec"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "has no proven upper bound for rt_b_vec"
    ],
    [
      "v1-neg-prov-staged-forged-base",
      null,
      xavPolDump("xfn_v1n20", 1n, [
        [0n, "xfn_v1n20"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [142n, 5n, -16n, 7n],
        [4n, 7n, 4n],
        [4n, 6n, 4096n],
        [9n, "rt_b_vec"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "is not a counted frame pointer for rt_b_vec"
    ],
    [
      "v1-neg-call-rt-arena-unwind",
      null,
      xavPolDump("xfn_v1n21", 0n, [
        [0n, "xfn_v1n21"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [1n, 7n, 5n],
        [70n, 6n, 0n],
        [9n, "rt_arena_unwind_to"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden standalone call to rt_arena_unwind_to"
    ],
    [
      "v1-neg-strict-par-run",
      true,
      xavPolDump("xfn_v1n22", 0n, [
        [0n, "xfn_v1n22"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 7n],
        [9n, "rt_b_par_run"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_par_run"
    ],
    [
      "v1-neg-strict-cross-unit",
      true,
      xavPolDump("xfn_v1n23", 0n, [
        [0n, "xfn_v1n23"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [9n, "std_xfn:print_line"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden cross-unit call/jump under --strict-unpriv: std_xfn:print_line"
    ],
    [
      "v1-neg-strict-cross-unit-quad",
      true,
      xavPolDump("xfn_v1n24", 0n, [
        [0n, "xfn_v1n24"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [47n, "xfn_other_unit"]
      ]),
      "quad-label data word names a non-entry code label or forbidden runtime label: xfn_other_unit"
    ],
    [
      "v1-neg-ubnd-post-call",
      null,
      xavPolJtblDump("xfn_v1n25", 0n, [
        [0n, "xfn_v1n25"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 0n, 0n],
        [4n, 7n, 7n],
        [9n, "rt_b_car"],
        [15n, 11n, "xjtbl_v1n25"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v1n25"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v1n25"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v1n25", "xjta_v1n25", "xjtd_v1n25"]]),
      "not proven in [0, 2)"
    ],
    [
      "v1-neg-escape-xchg-rbp",
      null,
      xavPolDump("xfn_v1n26", 0n, [
        [0n, "xfn_v1n26"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [73n, 7n, 0n, 5n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "frame-derived address escapes through a memory store"
    ]
  ];
}

/**
 * Unit checks for 19-lane bit-packed rslots (slots 18, 19, 37, 38, 39, unknown tag overflow, ov-merge)
 * and standalone `xav-amir-step-inst` call ubnd clearing.
 */
// local
/** @param {readonly unknown[]} rtA */
function xavRunRslotsUbndUnitTests(rtA) {
  const a18 = xavRsPut(0n, -160n, sym("alloc"));
  const a19 = xavRsPut(0n, -168n, sym("alloc"));
  const f19 = xavRsPut(0n, -168n, sym("fx"));
  const a37 = xavRsPut(0n, -312n, sym("alloc"));
  const a38 = xavRsPut(0n, -320n, sym("alloc"));
  const a39 = xavRsPut(0n, -328n, sym("alloc"));
  const f39 = xavRsPut(0n, -328n, sym("fx"));
  const c0 = xavRsPut(0n, -16n, sym("custom"));
  const c39 = xavRsPut(0n, -328n, sym("custom"));
  const d0 = xavRsPut(0n, -16n, sym("adr"));
  const d19 = xavRsPut(0n, -168n, sym("adr"));
  const d39 = xavRsPut(0n, -328n, sym("adr"));
  const cl0 = xavRsPut(0n, -16n, sym("clob"));
  const cl19 = xavRsPut(0n, -168n, sym("clob"));
  const n0 = xavRsPut(0n, -16n, sym("nfx-nil"));
  const n19 = xavRsPut(0n, -168n, sym("nfx-nil"));
  const n39 = xavRsPut(0n, -328n, sym("nfx-nil"));
  const t0 = xavRsPut(0n, -16n, true);
  const t19 = xavRsPut(0n, -168n, true);
  const stPre = xavAmirMkSt(
    -16n,
    0n,
    3n,
    4096n,
    0n,
    1515543125n,
    0n,
    null,
    0n,
    0n,
    new Map(),
    mapPut(new Map(), 0n, 2n),
    1n,
    0n
  );
  const [okc, stPost, _errc] = xavAmirStepInst(
  [9n, "rt_b_car"],
  null,
  1515543125n,
  0n,
  0n,
  stPre,
  "u_call",
  0n,
  0n,
  null,
  new Map(),
  rtA,
  new Map(),
  0n
);
  if ((!(al_eq(xavRsGet(xavRslotsMerge(a18, 0n), -160n), true) &&
    al_eq(xavRsGet(xavRslotsMerge(a19, 0n), -168n), true) &&
    al_eq(xavRsGet(xavRslotsMerge(a19, f19), -168n), true) &&
    al_eq(xavRsGet(xavRslotsMerge(a19, a19), -168n), sym("alloc")) &&
    al_eq(xavRsGet(xavRslotsMerge(a37, 0n), -312n), true) &&
    al_eq(xavRsGet(xavRslotsMerge(a38, 0n), -320n), true) &&
    al_eq(xavRsGet(xavRslotsMerge(a39, 0n), -328n), true) &&
    al_eq(xavRsGet(xavRslotsMerge(a39, f39), -328n), true) &&
    al_eq(xavRsGet(xavRslotsMerge(a39, a39), -328n), sym("alloc"))))) {
    return [null, "rslots unit failed: slot 18/19/39 'alloc merge mismatch"];
  } else if ((!(numberp(d0) &&
    numberp(n0) &&
    numberp(cl0) &&
    al_eq(xavRsGet(d0, -16n), sym("adr")) &&
    al_eq(xavRsGet(n0, -16n), sym("nfx-nil")) &&
    al_eq(xavRsGet(xavRslotsMerge(d0, t0), -16n), sym("adr")) &&
    al_eq(xavRsGet(xavRslotsMerge(d19, t19), -168n), sym("adr")) &&
    al_eq(xavRsGet(xavRslotsMerge(d0, cl0), -16n), sym("clob")) &&
    al_eq(xavRsGet(xavRslotsMerge(cl19, d19), -168n), sym("clob")) &&
    al_eq(xavRsGet(xavRslotsMerge(a19, d19), -168n), sym("adr")) &&
    al_eq(xavRsGet(xavRslotsMerge(d39, f39), -328n), sym("adr")) &&
    al_eq(xavRsGet(xavRslotsMerge(n0, 0n), -16n), sym("nfx-nil")) &&
    al_eq(xavRsGet(xavRslotsMerge(n19, f19), -168n), sym("nfx-nil")) &&
    al_eq(xavRsGet(xavRslotsMerge(n39, f39), -328n), sym("nfx-nil")) &&
    al_truthy(xavAmirRslotsHasGcP(d0, true, true, 1n)) &&
    al_truthy(xavAmirRslotsHasGcP(cl0, true, true, 1n)) &&
    (!(al_truthy(xavAmirRslotsHasGcP(n0, true, true, 1n))))))) {
    return [null, "rslots unit failed: packed 'clob/'adr/'nfx-nil lattice or GC-slot check mismatch"];
  } else if ((!(al_eq(xavRsGet(c0, -16n), sym("custom")) &&
    al_truthy(xavAmirRslotsHasGcP(c0, true, true, 1n)) &&
    (xavRsGet(xavRslotsMerge(f39, c39), -328n) === null) &&
    (xavRsGet(xavRslotsDropFx(f19), -168n) === null)))) {
    return [null, "rslots unit failed: unknown tag overflow or drop-fx mismatch"];
  } else if ((!(al_truthy(okc) && (al_at(stPost, 12n) === 0n) && (al_len(al_at(stPost, 11n)) === 0n)))) {
    return [null, "ubnd unit failed: standalone xav-amir-step-inst did not clear rax ubnd on call"];
  } else {
    return [true, null];
  }
}

/** Run all positive Phase V1 policy checks against Tier A and (where marked) Tier B tables. */
// local
/** @param {readonly unknown[]} cases @param {readonly unknown[]} rtA @param {readonly unknown[]} rtB @param {bigint} cnt */
function xavRunPolPosLoop(cases, rtA, rtB, cnt) {
  if ((cases === null)) {
    return [true, cnt, null];
  } else {
    const c = head(cases);
    const nm = nth(0n, c);
    const alsoB = nth(1n, c);
    const dump = nth(2n, c);
    const [ok1, m1, _a1, _f1, _i1] = xavVerifyAirFormRt(dump, rtA);
    if ((ok1 === null)) {
      return [null, cnt, ("V1 policy positive failed (Tier A): " + nm + " -> " + m1)];
    } else if (al_truthy(alsoB)) {
      const [ok2, m2, _a2, _f2, _i2] = xavVerifyAirFormRt(dump, rtB);
      if ((ok2 === null)) {
        return [null, cnt, ("V1 policy positive failed (Tier B): " + nm + " -> " + m2)];
      } else {
        return xavRunPolPosLoop(tail(cases), rtA, rtB, al_wrap((cnt + 1n)));
      }
    } else {
      return xavRunPolPosLoop(tail(cases), rtA, rtB, al_wrap((cnt + 1n)));
    }
  }
}

/** Run all negative Phase V1 policy checks, verifying every PoC fails with its pinned diagnostic substring. */
// local
/** @param {readonly unknown[]} cases @param {readonly unknown[]} rtA @param {readonly unknown[]} rtB @param {bigint} cnt */
function xavRunPolNegLoop(cases, rtA, rtB, cnt) {
  if ((cases === null)) {
    return [true, cnt, null];
  } else {
    const c = head(cases);
    const nm = nth(0n, c);
    const strictOnly = nth(1n, c);
    const dump = nth(2n, c);
    const want = nth(3n, c);
    const tbls = (al_truthy(strictOnly) ? rtB : rtA);
    const [ok, msg, _a, _f, _i] = xavVerifyAirFormRt(dump, tbls);
    if (al_truthy(ok)) {
      return [null, cnt, ("V1 policy negative unexpectedly passed: " + nm)];
    } else if ((!(al_truthy(xavStrContainsP(msg, want))))) {
      return [null, cnt, ("V1 policy negative wrong reason: " + nm + " (want \"" + want + "\", got \"" + msg + "\")")];
    } else {
      return xavRunPolNegLoop(tail(cases), rtA, rtB, al_wrap((cnt + 1n)));
    }
  }
}

/** Build a multi-function MIR dump fixture from an explicit list of function entries. */
// local
/** @param {readonly unknown[]} fents @returns {readonly unknown[]} */
function xavPolFnsDump(fents) {
  return [sym("xa-air-mir-dump"), "v1pol", null, null, fents];
}

/** Positive V2 hardening regression fixtures (must pass both Tier A and Tier B --strict-unpriv). */
// local
/** @returns {readonly unknown[]} */
function xavPolPosV2Cases() {
  return [
    [
      "v2-pos-setcc-movzx-clears-llbl",
      true,
      xavPolDump("xfn_v2p7", 0n, [
        [0n, "xfn_v2p7"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [15n, 11n, "xstr_v2p7"],
        [10n, 7n, 7n],
        [140n, "e", 11n],
        [141n, 11n],
        [3n, 5n, -16n, 11n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "v2-pos-f64-to-str-raw-dead-rdi",
      true,
      xavPolFnsDump([
        [
          "xfn_v2p8a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v2p8a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [9n, "xfn_v2p8b"],
            [9n, "rt_f64_to_str_raw"],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v2p8b", 0n, 80n, true, [[0n, "xfn_v2p8b"], [4n, 0n, 7n], [21n]]]
      ])
    ],
    [
      "v2-pos-multi-jtbl-rebounded",
      true,
      xavPolJtblDump("xfn_v2p9", 0n, [
        [0n, "xfn_v2p9"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [31n, 0n, 3n],
        [15n, 11n, "xjtbl_v2p9a"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v2p9a"],
        [10n, 0n, 2n],
        [5n, "ae", "xjtd_v2p9b"],
        [15n, 11n, "xjtbl_v2p9b"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v2p9b"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v2p9b"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [
        ["xjtbl_v2p9a", "xjta_v2p9a", "xjta_v2p9a", "xjtd_v2p9b", "xjtd_v2p9b"],
        ["xjtbl_v2p9b", "xjta_v2p9b", "xjtd_v2p9b"]
      ])
    ],
    [
      "v2-pos-mv2-caller-reads-rdx",
      true,
      xavPolFnsDump([
        [
          "xfn_v2p10a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v2p10a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [9n, "xfn_v2p10b"],
            [1n, 0n, 2n],
            [150n, 224n, 0n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_v2p10b",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v2p10b"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 0n, 8n],
            [4n, 2n, 16n],
            [4n, 11n, 2n],
            [71n, 216n, 11n],
            [14n, 11n, 5n, 16n],
            [71n, 224n, 11n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ])
    ]
  ];
}

/** Negative V2 jump-table & bounds hardening regressions. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegV2JtblCases() {
  return [
    [
      "v2-neg-jtbl-clobber-ror64",
      null,
      xavPolJtblDump("xfn_v2n1", 0n, [
        [0n, "xfn_v2n1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [10n, 0n, 2n],
        [5n, "ae", "xjtd_v2n1"],
        [183n, 0n, 1n],
        [15n, 11n, "xjtbl_v2n1"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v2n1"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v2n1"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v2n1", "xjta_v2n1", "xjtd_v2n1"]]),
      "not proven in [0, 2)"
    ],
    [
      "v2-neg-jtbl-clobber-movsx",
      null,
      xavPolJtblDump("xfn_v2n2", 0n, [
        [0n, "xfn_v2n2"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [31n, 0n, 1n],
        [145n, 8n, 0n, 0n],
        [15n, 11n, "xjtbl_v2n2"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v2n2"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v2n2"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v2n2", "xjta_v2n2", "xjtd_v2n2"]]),
      "not proven in [0, 2)"
    ],
    [
      "v2-neg-jtbl-cmp-rr",
      null,
      xavPolJtblDump("xfn_v2n3", 0n, [
        [0n, "xfn_v2n3"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 1n, 2n],
        [22n, 0n, 1n],
        [5n, "ae", "xjtd_v2n3"],
        [15n, 11n, "xjtbl_v2n3"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v2n3"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v2n3"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v2n3", "xjta_v2n3", "xjtd_v2n3"]]),
      "not proven in [0, 2)"
    ],
    [
      "v2-neg-jtbl-neg-cmp-imm",
      null,
      xavPolJtblDump("xfn_v2n4", 0n, [
        [0n, "xfn_v2n4"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [10n, 0n, -1n],
        [5n, "ae", "xjtd_v2n4"],
        [15n, 11n, "xjtbl_v2n4"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v2n4"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v2n4"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v2n4", "xjta_v2n4", "xjtd_v2n4"]]),
      "not proven in [0, 2)"
    ],
    [
      "v2-neg-jtbl-loop-widen",
      null,
      xavPolJtblDump("xfn_v2n5", 0n, [
        [0n, "xfn_v2n5"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 0n, 0n],
        [0n, 10n],
        [15n, 11n, "xjtbl_v2n5"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v2n5"],
        [11n, 0n, 1n],
        [7n, 10n],
        [0n, "xjtd_v2n5"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [["xjtbl_v2n5", "xjta_v2n5", "xjtd_v2n5"]]),
      "not proven in [0, 2)"
    ],
    [
      "v2-neg-jtbl-multi-stale",
      null,
      xavPolJtblDump("xfn_v2n6", 0n, [
        [0n, "xfn_v2n6"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [31n, 0n, 3n],
        [15n, 11n, "xjtbl_v2n6a"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v2n6a"],
        [15n, 11n, "xjtbl_v2n6b"],
        [44n, 11n, 11n, 0n],
        [60n, 11n],
        [0n, "xjta_v2n6b"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, "xjtd_v2n6b"],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [
        ["xjtbl_v2n6a", "xjta_v2n6a", "xjta_v2n6a", "xjtd_v2n6b", "xjtd_v2n6b"],
        ["xjtbl_v2n6b", "xjta_v2n6b", "xjtd_v2n6b"]
      ]),
      "exceeds table span 2"
    ],
    [
      "v2-neg-jtbl-oob-load-no-jmp",
      null,
      xavPolDump("xfn_v2n7", 0n, [
        [0n, "xfn_v2n7"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [15n, 11n, "xjtbl_v2n7"],
        [44n, 0n, 11n, 7n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "missing jump-table metadata"
    ],
    [
      "v2-neg-jtbl-quad-label",
      null,
      xavPolDump("xfn_v2n8", 0n, [
        [0n, "xfn_v2n8"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [47n, "xjtbl_v2n8"]
      ]),
      "quad-label data word names a non-entry code label or forbidden runtime label"
    ],
    [
      "v2-neg-float-imm-mov",
      null,
      xavPolDump("xfn_v2n9", 0n, [
        [0n, "xfn_v2n9"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 0n, 1.5],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "invalid mov-ri operand/imm64"
    ]
  ];
}

/** Negative V2 Tier A/B allowlist, staged-array, NHR unwind, and inter-procedural provenance regressions. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegV2PolicyCases() {
  return [
    [
      "v2-neg-strict-syscall",
      true,
      xavPolDump("xfn_v2n10", 0n, [
        [0n, "xfn_v2n10"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 0n, 39n],
        [53n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden raw syscall under --strict-unpriv"
    ],
    [
      "v2-neg-strict-cross-xclo-lrip",
      true,
      xavPolDump("xfn_v2n11", 0n, [
        [0n, "xfn_v2n11"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [15n, 0n, "std_xclo:write_file"],
        [11n, 0n, 4n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden cross-unit lea-rip under --strict-unpriv: std_xclo:write_file"
    ],
    [
      "v2-neg-strict-bare-xclo-lrip",
      true,
      xavPolDump("xfn_v2n12", 0n, [
        [0n, "xfn_v2n12"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [15n, 0n, "xclo:write_file"],
        [11n, 0n, 4n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden cross-unit lea-rip under --strict-unpriv: xclo:write_file"
    ],
    [
      "v2-neg-strict-cross-xclo-quad",
      true,
      xavPolDump("xfn_v2n13", 0n, [
        [0n, "xfn_v2n13"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [47n, "std_xclo:write_file"]
      ]),
      "quad-label data word names a non-entry code label or forbidden runtime label: std_xclo:write_file"
    ],
    [
      "v2-neg-strict-cross-rrip",
      true,
      xavPolDump("xfn_v2n14", 0n, [
        [0n, "xfn_v2n14"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [16n, 0n, "std_xq_1"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden cross-unit mov-rrip under --strict-unpriv: std_xq_1"
    ],
    [
      "v2-neg-tierA-sha256-shani",
      null,
      xavPolDump("xfn_v2n15", 0n, [
        [0n, "xfn_v2n15"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 4096n],
        [4n, 6n, 8192n],
        [4n, 2n, 1n],
        [9n, "rt_sha256_blocks_shani"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "non-user-callable runtime routine: rt_sha256_blocks_shani"
    ],
    [
      "v2-neg-tierA-acr-tcp-read-core",
      null,
      xavPolDump("xfn_v2n16", 0n, [
        [0n, "xfn_v2n16"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 4096n],
        [9n, "rt_acr_tcp_read_core"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "non-user-callable runtime routine: rt_acr_tcp_read_core"
    ],
    [
      "v2-neg-tierA-ffi-memcpy-raw",
      null,
      xavPolDump("xfn_v2n17", 0n, [
        [0n, "xfn_v2n17"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 4096n],
        [4n, 6n, 8192n],
        [4n, 2n, 8n],
        [9n, "rt_ffi_memcpy_raw"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "non-user-callable runtime routine: rt_ffi_memcpy_raw"
    ],
    [
      "v2-neg-rt-b-error-staged",
      null,
      xavPolDump("xfn_v2n18", 0n, [
        [0n, "xfn_v2n18"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 999999n],
        [70n, 6n, 0n],
        [9n, "rt_b_error"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "is not a counted frame pointer for rt_b_error"
    ],
    [
      "v2-neg-staged-below-rsp",
      null,
      xavPolDump("xfn_v2n19", 0n, [
        [0n, "xfn_v2n19"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1000n],
        [4n, 7n, 100n],
        [14n, 6n, 5n, -8000n],
        [9n, "rt_b_fx_sub_v"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "below allocated stack rsp for rt_b_fx_sub_v"
    ],
    [
      "v2-neg-staged-raw-slot",
      null,
      xavPolDump("xfn_v2n20", 1n, [
        [0n, "xfn_v2n20"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [4n, 0n, 1n],
        [3n, 5n, -16n, 0n],
        [4n, 7n, 1n],
        [14n, 6n, 5n, -16n],
        [9n, "rt_b_fx_sub_v"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "contains raw/uninit slot for rt_b_fx_sub_v"
    ],
    [
      "v2-neg-staged-zero-cnt-frame",
      null,
      xavPolDump("xfn_v2n21", 1n, [
        [0n, "xfn_v2n21"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [142n, 5n, -16n, 7n],
        [4n, 7n, 0n],
        [14n, 6n, 5n, 8n],
        [9n, "rt_b_vec"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "frame pointer passed in rsi to rt_b_vec"
    ],
    [
      "v2-neg-nhr-catch-ret-r12",
      null,
      xavPolDump("xfn_v2n22", 0n, [
        [0n, "xfn_v2n22"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1515870755n],
        [12n, 4n, 32n],
        [3n, 5n, -16n, 12n],
        [3n, 5n, -24n, 13n],
        [4n, 12n, 4096n],
        [4n, 13n, 8192n],
        [4n, 7n, 7n],
        [4n, 2n, 7n],
        [70n, 9n, 208n],
        [10n, 9n, 0n],
        [5n, "e", "rt_unwind_return"],
        [4n, 11n, 2n],
        [71n, 216n, 11n],
        [2n, 10n, 9n, 16n],
        [71n, 224n, 10n],
        [2n, 10n, 9n, 0n],
        [71n, 208n, 10n],
        [2n, 5n, 9n, 8n],
        [2n, 4n, 9n, 16n],
        [2n, 11n, 9n, 24n],
        [1n, 0n, 7n],
        [60n, 11n]
      ]),
      "xfn_v2n22@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
    ],
    [
      "v2-neg-user-call-tc-launder",
      null,
      xavPolFnsDump([
        [
          "xfn_v2n23a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v2n23a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [70n, 7n, 0n],
            [9n, "xfn_v2n23b"],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_v2n23b",
          0n,
          80n,
          true,
          [[0n, "xfn_v2n23b"], [4n, 0n, 0n], [3n, 7n, 320n, 0n], [4n, 0n, 7n], [21n]]
        ]
      ]),
      "thread-context pointer passed in rdi to xfn_v2n23b"
    ],
    [
      "v2-neg-user-call-frame-launder",
      null,
      xavPolFnsDump([
        [
          "xfn_v2n24a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v2n24a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [14n, 7n, 5n, 8n],
            [9n, "xfn_v2n24b"],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_v2n24b",
          0n,
          80n,
          true,
          [[0n, "xfn_v2n24b"], [4n, 0n, 0n], [3n, 7n, 0n, 0n], [4n, 0n, 7n], [21n]]
        ]
      ]),
      "frame pointer passed in rdi to xfn_v2n24b"
    ],
    [
      "v2-neg-ret-tc-launder",
      null,
      xavPolFnsDump([
        ["xfn_v2n25a", 0n, 80n, true, [[0n, "xfn_v2n25a"], [70n, 0n, 0n], [21n]]],
        [
          "xfn_v2n25b",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v2n25b"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [9n, "xfn_v2n25a"],
            [4n, 6n, 0n],
            [3n, 0n, 320n, 6n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ]),
      "thread-context pointer passed in rax to <return>"
    ],
    [
      "v2-neg-ret-mv-tc-launder",
      null,
      xavPolDump("xfn_v2n26", 0n, [
        [0n, "xfn_v2n26"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 0n, 7n],
        [70n, 2n, 0n],
        [4n, 11n, 2n],
        [71n, 216n, 11n],
        [14n, 11n, 5n, 16n],
        [71n, 224n, 11n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "thread-context pointer passed in rdx to <mv-return>"
    ],
    [
      "v2-neg-clob-dead-rdx-deref",
      null,
      xavPolFnsDump([
        [
          "xfn_v2n27a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v2n27a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [9n, "xfn_v2n27b"],
            [4n, 6n, 0n],
            [3n, 2n, 320n, 6n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v2n27b", 0n, 80n, true, [[0n, "xfn_v2n27b"], [70n, 2n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "memory access through call-clobbered register rdx"
    ],
    [
      "v2-neg-clob-dead-spill-reload",
      null,
      xavPolFnsDump([
        [
          "xfn_v2n28a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v2n28a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 16n],
            [9n, "xfn_v2n28b"],
            [3n, 5n, -16n, 6n],
            [2n, 10n, 5n, -16n],
            [4n, 7n, 0n],
            [3n, 10n, 320n, 7n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v2n28b", 0n, 80n, true, [[0n, "xfn_v2n28b"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "memory access through call-clobbered register r10"
    ]
  ];
}

/**
 * Build a chain of `n` functions `xfn_v3c<i>` (i = 0..n-1, caller first) where each calls the next and the last
 * reads rsi on entry, so rsi is live into `xfn_v3c0` only through n - 1 inter-procedural propagation steps.
 */
// local
/** @param {bigint} i @param {bigint} n @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavPolV3Chain(i, n, acc) {
  if ((i < 0n)) {
    return acc;
  } else {
    const nm = ("xfn_v3c" + al_str(i));
    return xavPolV3Chain(al_wrap((i - 1n)), n, cons(
      [
        nm,
        0n,
        80n,
        true,
        (
          (i === al_wrap((n - 1n)))
            ? [[0n, nm], [1n, 0n, 6n], [21n]]
            : [
              [0n, nm],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [9n, ("xfn_v3c" + al_str(al_wrap((i + 1n))))],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
        )
      ],
      acc
    ));
  }
}

/** Positive Opus review regressions: dead call-clobbered registers a tail callee never reads may be forwarded. */
// local
/** @returns {readonly unknown[]} */
function xavPolPosV3Cases() {
  return [
    [
      "v3-pos-tg-dead-unread",
      true,
      xavPolFnsDump([
        [
          "xfn_v3p1a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3p1a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_v3p1h"],
            [1n, 4n, 5n],
            [19n, 5n],
            [4n, 7n, 7n],
            [15n, 11n, "xfn_v3p1g"],
            [7n, "rt_tail_guard"]
          ]
        ],
        ["xfn_v3p1h", 0n, 80n, true, [[0n, "xfn_v3p1h"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]],
        ["xfn_v3p1g", 0n, 80n, true, [[0n, "xfn_v3p1g"], [1n, 0n, 7n], [21n]]]
      ])
    ],
    [
      "v3-pos-tailjmp-dead-unread",
      true,
      xavPolFnsDump([
        [
          "xfn_v3p2a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3p2a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_v3p2h"],
            [1n, 4n, 5n],
            [19n, 5n],
            [4n, 7n, 7n],
            [7n, "xfn_v3p2g"]
          ]
        ],
        ["xfn_v3p2h", 0n, 80n, true, [[0n, "xfn_v3p2h"], [70n, 6n, 0n], [70n, 1n, 0n], [4n, 0n, 7n], [21n]]],
        ["xfn_v3p2g", 0n, 80n, true, [[0n, "xfn_v3p2g"], [1n, 0n, 7n], [21n]]]
      ])
    ],
    [
      "v3-pos-clo-arity-guarded",
      true,
      xavPolFnsDump([
        [
          "xfn_v3p3a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3p3a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_v3p3h"],
            [4n, 7n, 7n],
            [9n, "xfn_v3p3f"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v3p3h", 0n, 80n, true, [[0n, "xfn_v3p3h"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]],
        [
          "xfn_v3p3f",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3p3f"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [14n, 10n, 7n, -4n],
            [13n, 10n, 7n],
            [5n, "ne", "rt_type_err"],
            [2n, 10n, 7n, 12n],
            [10n, 10n, 0n],
            [5n, "ne", "rt_type_err"],
            [1n, 10n, 7n],
            [2n, 0n, 10n, 4n],
            [59n, 0n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ])
    ],
    [
      "v3-pos-ffi-allowlisted",
      null,
      xavPolDump("xfn_v3p4", 0n, [
        [0n, "xfn_v3p4"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [9n, "rt_ffi_null_ptr"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "v3-pos-ffi-exact-arity-dead-unused",
      null,
      xavPolFnsDump([
        [
          "xfn_v3p5",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3p5"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_v3p5h"],
            [4n, 7n, 0n],
            [4n, 6n, 0n],
            [9n, "rt_ffi_read_u8"],
            [4n, 7n, 0n],
            [4n, 6n, 0n],
            [4n, 2n, 0n],
            [9n, "rt_ffi_write_u8"],
            [4n, 0n, 0n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_v3p5h",
          0n,
          80n,
          true,
          [[0n, "xfn_v3p5h"], [70n, 6n, 0n], [70n, 2n, 0n], [70n, 1n, 0n], [70n, 8n, 0n], [4n, 0n, 7n], [21n]]
        ]
      ])
    ],
    [
      "v3-pos-bitcast-exact-arity-dead-unused",
      null,
      xavPolFnsDump([
        [
          "xfn_v3p6",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3p6"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_v3p6h"],
            [4n, 7n, 0n],
            [9n, "rt_b_f64_to_bits"],
            [4n, 7n, 0n],
            [9n, "rt_b_bits_to_f64"],
            [4n, 0n, 0n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_v3p6h",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3p6h"],
            [70n, 6n, 0n],
            [70n, 2n, 0n],
            [70n, 1n, 0n],
            [70n, 8n, 0n],
            [70n, 9n, 0n],
            [4n, 0n, 7n],
            [21n]
          ]
        ]
      ])
    ]
  ];
}

/** Negative Opus review regressions over the ported V2 soundness fixes (holes left open by the original port). */
// local
/** @returns {readonly unknown[]} */
function xavPolNegV3Cases() {
  return [
    [
      "v3-neg-arity-xxh64-rcx",
      null,
      xavPolDump("xfn_v3n1", 0n, [
        [0n, "xfn_v3n1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [4n, 2n, 7n],
        [70n, 1n, 0n],
        [9n, "rt_b_bytes_xxh64"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "thread-context pointer passed in rcx to rt_b_bytes_xxh64"
    ],
    [
      "v3-neg-trap-leaf-rsp-reload",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n2a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n2a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [70n, 7n, 0n],
            [9n, "xfn_v3n2b"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_v3n2b",
          1n,
          80n,
          true,
          [
            [0n, "xfn_v3n2b"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1n],
            [12n, 4n, 8n],
            [3n, 5n, -16n, 7n],
            [7n, ".Lv3n2"],
            [0n, ".Lv3n2"],
            [2n, 0n, 4n, 0n],
            [3n, 0n, 0n, 0n],
            [9n, "rt_type_err"]
          ]
        ]
      ]),
      "thread-context pointer passed in rdi to xfn_v3n2b"
    ],
    [
      "v3-neg-long-chain-liveness",
      null,
      xavPolFnsDump(cons(
        [
          "xfn_v3n3",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n3"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [70n, 6n, 0n],
            [9n, "xfn_v3c0"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        xavPolV3Chain(19n, 20n, null)
      )),
      "thread-context pointer passed in rsi to xfn_v3c0"
    ],
    [
      "v3-neg-mvmin-indirect-tail",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n4a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n4a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 0n],
            [9n, "xfn_v3n4b"],
            [1n, 0n, 2n],
            [150n, 224n, 0n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_v3n4b",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n4b"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [10n, 7n, 0n],
            [5n, "e", ".Lv3n4"],
            [4n, 0n, 8n],
            [4n, 2n, 16n],
            [4n, 11n, 2n],
            [71n, 216n, 11n],
            [14n, 11n, 5n, 16n],
            [71n, 224n, 11n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n],
            [0n, ".Lv3n4"],
            [1n, 4n, 5n],
            [19n, 5n],
            [2n, 11n, 7n, 8n],
            [4n, 10n, 7n],
            [60n, 11n]
          ]
        ]
      ]),
      "call-clobbered register passed in rax to <return>"
    ],
    [
      "v3-neg-mv-publish-then-call",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n5a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n5a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 0n, 8n],
            [4n, 2n, 16n],
            [4n, 11n, 2n],
            [71n, 216n, 11n],
            [14n, 11n, 5n, 16n],
            [71n, 224n, 11n],
            [9n, "xfn_v3n5b"],
            [4n, 0n, 8n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v3n5b", 0n, 80n, true, [[0n, "xfn_v3n5b"], [4n, 0n, 7n], [21n]]]
      ]),
      "call-clobbered register returned via published MV return"
    ],
    [
      "v3-neg-unwind-deliver-dead-rdi",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n6a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n6a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [9n, "xfn_v3n6b"],
            [1n, 4n, 5n],
            [19n, 5n],
            [7n, "rt_unwind_return"]
          ]
        ],
        ["xfn_v3n6b", 0n, 80n, true, [[0n, "xfn_v3n6b"], [70n, 7n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "catch-return value rdi is a call-clobbered dead register"
    ],
    [
      "v3-neg-handler-dead-rsi",
      null,
      xavPolDump("xfn_v3n7", 0n, append(
        [[0n, "xfn_v3n7"], [18n, 5n], [1n, 5n, 4n], [20n, 0n]],
        append(
          xavAmirCatchEnterSeq(12n, 9n, 11n),
          [[4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_type_err"], [0n, 12n], [2n, 0n, 6n, 0n], [9n, "rt_type_err"]]
        )
      )),
      "memory access through call-clobbered register rsi"
    ],
    [
      "v3-neg-tg-forward-dead",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n8a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n8a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_v3n8h"],
            [1n, 4n, 5n],
            [19n, 5n],
            [4n, 7n, 7n],
            [15n, 11n, "xfn_v3n8g"],
            [7n, "rt_tail_guard"]
          ]
        ],
        ["xfn_v3n8h", 0n, 80n, true, [[0n, "xfn_v3n8h"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]],
        ["xfn_v3n8g", 0n, 80n, true, [[0n, "xfn_v3n8g"], [1n, 0n, 6n], [21n]]]
      ]),
      "call-clobbered register rsi forwarded through rt_tail_guard to xfn_v3n8g"
    ],
    [
      "v3-neg-rep-movs-dead-rcx",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n9a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n9a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [9n, "xfn_v3n9b"],
            [4n, 6n, 4096n],
            [4n, 7n, 8192n],
            [54n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v3n9b", 0n, 80n, true, [[0n, "xfn_v3n9b"], [4n, 0n, 7n], [21n]]]
      ]),
      "rep movs through call-clobbered rcx/rsi/rdi"
    ],
    [
      "v3-neg-clob-partial-reload",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n10a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n10a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 16n],
            [9n, "xfn_v3n10b"],
            [3n, 5n, -16n, 6n],
            [38n, 0n, 5n, -16n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v3n10b", 0n, 80n, true, [[0n, "xfn_v3n10b"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "partial, vector or atomic access to a call-clobbered spill slot"
    ],
    [
      "v3-neg-clob-xchg-reload",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n11a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n11a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 16n],
            [9n, "xfn_v3n11b"],
            [3n, 5n, -16n, 6n],
            [4n, 0n, 7n],
            [73n, 5n, -16n, 0n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v3n11b", 0n, 80n, true, [[0n, "xfn_v3n11b"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "partial, vector or atomic access to a call-clobbered spill slot"
    ],
    [
      "v3-neg-clo-arity-unguarded",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n12a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n12a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [70n, 6n, 0n],
            [9n, "xfn_v3n12f"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_v3n12f",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n12f"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [2n, 10n, 7n, 12n],
            [10n, 10n, 0n],
            [2n, 0n, 7n, 4n],
            [59n, 0n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ]),
      "thread-context pointer passed in rsi to xfn_v3n12f"
    ],
    [
      "v3-neg-mv-count-overwritten",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n13a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n13a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [9n, "xfn_v3n13b"],
            [4n, 6n, 0n],
            [3n, 2n, 320n, 6n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_v3n13b",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n13b"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 0n, 8n],
            [70n, 2n, 0n],
            [4n, 1n, 16n],
            [4n, 8n, 16n],
            [150n, 216n, 4n],
            [14n, 11n, 5n, 16n],
            [71n, 224n, 11n],
            [150n, 216n, 1n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ]),
      "memory access through call-clobbered register rdx"
    ],
    [
      "v3-neg-ffi-not-allowlisted",
      null,
      xavPolDump("xfn_v3n14", 0n, [
        [0n, "xfn_v3n14"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [9n, "rt_ffi_trap_msg"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "non-user-callable runtime routine: rt_ffi_trap_msg"
    ],
    [
      "v3-neg-ffi-dead-live-arg",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n15",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n15"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_v3n15h"],
            [4n, 7n, 0n],
            [9n, "rt_ffi_read_u8"],
            [4n, 0n, 0n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v3n15h", 0n, 80n, true, [[0n, "xfn_v3n15h"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "call-clobbered register passed in rsi to rt_ffi_read_u8"
    ],
    [
      "v3-neg-arity-dot-sel-dead-rdx",
      null,
      xavPolFnsDump([
        [
          "xfn_v3n16",
          0n,
          80n,
          true,
          [
            [0n, "xfn_v3n16"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_v3n16h"],
            [4n, 7n, 0n],
            [4n, 6n, 0n],
            [9n, "rt_b_f64_vec_dot_sel"],
            [4n, 0n, 0n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_v3n16h", 0n, 80n, true, [[0n, "xfn_v3n16h"], [70n, 2n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel"
    ]
  ];
}

/** Advance deterministic 31-bit LCG state for reproducible adversarial MIR fuzz generation. */
// local
/** @param {bigint} s @returns {bigint} */
function xavFuzzNext(s) {
  return (al_wrap((al_wrap((s * 1103515245n)) + 12345n)) & 2147483647n);
}

/** Pick an element from non-empty list `xs` indexed by `s mod (len xs)`. */
// local
/** @param {readonly unknown[]} xs @param {bigint} s */
function xavFuzzPick(xs, s) {
  return nth(al_mod(s, xavListLen(xs)), xs);
}

/** Family A generator: craft an unsound jump-table dispatch with randomized index reg, clobber op, or bad guard. */
// local
/** @param {bigint} i @param {bigint} s @returns {readonly unknown[]} */
function xavFuzzGenJtblNeg(i, s) {
  const s1 = xavFuzzNext(s);
  const s2 = xavFuzzNext(s1);
  const ireg = xavFuzzPick([0n, 1n, 2n, 6n, 7n, 8n, 9n, 10n], s);
  const mode = al_mod(s1, 5n);
  const fname = ("xfn_fza_" + al_str(i));
  const tlbl = ("xjtbl_fza_" + al_str(i));
  const albl = ("xjta_fza_" + al_str(i));
  const dlbl = ("xjtd_fza_" + al_str(i));
  const span = al_wrap((2n + al_mod(s2, 4n)));
  const clobIns = xavFuzzPick([
    [183n, ireg, 1n],
    [145n, 8n, ireg, ireg],
    [145n, 32n, ireg, ireg],
    [140n, "e", ireg],
    [36n, ireg, 1n],
    [34n, ireg, 1n],
    [11n, ireg, 1n],
    [12n, ireg, 1n],
    [56n, ireg, ireg],
    [137n, ireg, 3n],
    [138n, ireg],
    [61n, ireg],
    [62n, ireg]
  ], s2);
  const badCc = xavFuzzPick(["g", "ge", "l", "le", "ne", "s", "ns", "o", "no"], s2);
  const guardSeq = (() => {
    switch (mode) {
      case 0n:
      {
        return [[10n, ireg, span], [5n, "ae", dlbl], clobIns];
      }
      case 1n:
      {
        return [[10n, ireg, span], [5n, badCc, dlbl]];
      }
      case 2n:
      {
        return [[10n, ireg, al_wrap((span + 1n))], [5n, "ae", dlbl]];
      }
      case 3n:
      {
        return [[10n, ireg, -1n], [5n, "ae", dlbl]];
      }
      default:
      {
        return [[13n, ireg, al_wrap((span - 1n))]];
      }
    }
  })();
  const slots = xavFuzzMkSlots(span, albl, dlbl, null);
  return xavPolJtblDump(fname, 0n, append(
    [[0n, fname], [18n, 5n], [1n, 5n, 4n], [20n, 0n]],
    guardSeq,
    [
      [15n, 11n, tlbl],
      [44n, 11n, 11n, ireg],
      [60n, 11n],
      [0n, albl],
      [4n, 0n, 7n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n],
      [0n, dlbl],
      [4n, 0n, 15n],
      [1n, 4n, 5n],
      [19n, 5n],
      [21n]
    ]
  ), [cons(tlbl, slots)]);
}

/** Build a jump-table target list of length `span` alternating `albl` and `dlbl`. */
// local
/** @param {bigint} span @param {string} albl @param {string} dlbl @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavFuzzMkSlots(span, albl, dlbl, acc) {
  if ((span <= 0n)) {
    return acc;
  } else {
    return xavFuzzMkSlots(al_wrap((span - 1n)), albl, dlbl, cons(((span === 1n) ? dlbl : albl), acc));
  }
}

/** Family B generator: craft a forbidden Tier A internal or Tier B --strict-unpriv transfer/data-word bypass. */
// local
/** @param {bigint} i @param {bigint} s @returns {[boolean, readonly unknown[]]} */
function xavFuzzGenSymNeg(i, s) {
  const s1 = xavFuzzNext(s);
  const strictOnly = al_bool((al_mod(s, 2n) === 1n));
  const fname = ("xfn_fzb_" + al_str(i));
  const tierABad = [
    "rt_pal_mprotect",
    "rt_gc_run",
    "rt_sha256_blocks_shani",
    "rt_sha1_blocks_shani",
    "rt_crc32c_hw",
    "rt_cstr_to_num",
    "rt_acr_tcp_read_core",
    "rt_acr_node_write_frame",
    "rt_acr_recv_mbox_impl",
    "rt_ffi_memcpy_raw",
    "rt_ffi_cleanup_free_node",
    "rt_w1s_mmap_anon",
    "rt_w2s_install_jit"
  ];
  const tierBBad = [
    "rt_ffi_read_u8",
    "rt_b_write_file",
    "rt_b_sys_exec",
    "rt_b_par_run",
    "rt_acr_spawn",
    "std_xfn:print_line",
    "o9a_xfn_evil"
  ];
  const tierBLrip = [
    "rt_clo_write_file",
    "rt_clo_sys_exec",
    "std_xclo:write_file",
    "xclo:ext_io",
    "std_xfn:print_line",
    "std_xjtbl_1"
  ];
  const opMode = al_mod(s1, 4n);
  if (al_truthy(strictOnly)) {
    return cons(
      true,
      xavPolDump(fname, 0n, (() => {
        switch (opMode) {
          case 0n:
          {
            return [
              [0n, fname],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [4n, 0n, 39n],
              [53n],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ];
          }
          case 1n:
          {
            return [
              [0n, fname],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [9n, xavFuzzPick(tierBBad, s1)],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ];
          }
          case 2n:
          {
            return [
              [0n, fname],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [15n, 0n, xavFuzzPick(tierBLrip, s1)],
              [11n, 0n, 4n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ];
          }
          default:
          {
            return [
              [0n, fname],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n],
              [47n, xavFuzzPick(tierBLrip, s1)]
            ];
          }
        }
      })())
    );
  } else {
    return cons(
      null,
      xavPolDump(fname, 0n, [
        [0n, fname],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [9n, xavFuzzPick(tierABad, s1)],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    );
  }
}

/** Family C generator: craft an unsound staged-array call violating count, alignment, rsp, header, or raw-slot bounds. */
// local
/** @param {bigint} i @param {bigint} s @returns {readonly unknown[]} */
function xavFuzzGenStagedNeg(i, s) {
  const s1 = xavFuzzNext(s);
  const fname = ("xfn_fzc_" + al_str(i));
  const tgt = xavFuzzPick([
    "rt_b_vec",
    "rt_b_list",
    "rt_b_add",
    "rt_b_apply",
    "rt_b_funcall",
    "rt_b_fx_sub_v",
    "rt_b_error",
    "rt_call_clo"
  ], s);
  const isClo = al_equal(tgt, "rt_call_clo");
  const creg = (al_truthy(isClo) ? 6n : 7n);
  const breg = (al_truthy(isClo) ? 2n : 6n);
  const mode = al_mod(s1, 6n);
  const setup = (() => {
    switch (mode) {
      case 0n:
      {
        return [[20n, 1n], [12n, 4n, 8n], [142n, 5n, -16n, 7n], [4n, creg, 2n], [14n, breg, 5n, -16n]];
      }
      case 1n:
      {
        return [[20n, 1n], [12n, 4n, 8n], [142n, 5n, -16n, 7n], [4n, creg, -1n], [14n, breg, 5n, -16n]];
      }
      case 2n:
      {
        return [[20n, 1n], [12n, 4n, 8n], [142n, 5n, -16n, 7n], [4n, creg, 2147483647n], [14n, breg, 5n, -16n]];
      }
      case 3n:
      {
        return [
          [20n, 2n],
          [12n, 4n, 16n],
          [142n, 5n, -16n, 7n],
          [142n, 5n, -24n, 7n],
          [4n, creg, 1n],
          [14n, breg, 5n, -20n]
        ];
      }
      case 4n:
      {
        return [[20n, 1n], [12n, 4n, 8n], [142n, 5n, -16n, 7n], [4n, creg, 1n], [4n, breg, 4096n]];
      }
      default:
      {
        return [[20n, 1n], [12n, 4n, 8n], [142n, 5n, -16n, 1n], [4n, creg, 1n], [14n, breg, 5n, -16n]];
      }
    }
  })();
  return xavPolDump(fname, 1n, append(
    [[0n, fname], [18n, 5n], [1n, 5n, 4n]],
    setup,
    [[9n, tgt], [4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]]
  ));
}

/** Family D generator: craft a 2-function provenance or call-clobber smuggling attack. */
// local
/** @param {bigint} i @param {bigint} s @returns {readonly unknown[]} */
function xavFuzzGenProvNeg(i, s) {
  const s1 = xavFuzzNext(s);
  const fa = ("xfn_fzd_a_" + al_str(i));
  const fb = ("xfn_fzd_b_" + al_str(i));
  const areg = xavFuzzPick([7n, 6n, 2n, 1n, 8n, 9n], s);
  const mode = al_mod(s1, 4n);
  switch (mode) {
    case 0n:
    {
      return xavPolFnsDump([
        [
          fa,
          0n,
          80n,
          true,
          [
            [0n, fa],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [70n, areg, 0n],
            [9n, fb],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [fb, 0n, 80n, true, [[0n, fb], [4n, 0n, 0n], [3n, areg, 320n, 0n], [4n, 0n, 7n], [21n]]]
      ]);
    }
    case 1n:
    {
      return xavPolFnsDump([
        [
          fa,
          0n,
          80n,
          true,
          [
            [0n, fa],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [14n, areg, 5n, 8n],
            [9n, fb],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [fb, 0n, 80n, true, [[0n, fb], [4n, 0n, 0n], [3n, areg, 0n, 0n], [4n, 0n, 7n], [21n]]]
      ]);
    }
    case 2n:
    {
      return xavPolFnsDump([
        [fa, 0n, 80n, true, [[0n, fa], [70n, 0n, 0n], [21n]]],
        [
          fb,
          0n,
          80n,
          true,
          [
            [0n, fb],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [9n, fa],
            [4n, 6n, 0n],
            [3n, 0n, 320n, 6n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ]);
    }
    default:
    {
      return xavPolFnsDump([
        [
          fa,
          0n,
          80n,
          true,
          [
            [0n, fa],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [9n, fb],
            [4n, 11n, 0n],
            [3n, areg, 320n, 11n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [fb, 0n, 80n, true, [[0n, fb], [70n, areg, 0n], [4n, 0n, 7n], [21n]]]
      ]);
    }
  }
}

/**
 * Family E generator: craft a randomized VALID pure MIR function (must pass both Tier A and Tier B --strict-unpriv);
 * its input register is never r10, which a root entrypoint may not read (xav-env-ungrounded).
 */
// local
/** @param {bigint} i @param {bigint} s @returns {readonly unknown[]} */
function xavFuzzGenValidPos(i, s) {
  const s1 = xavFuzzNext(s);
  const fname = ("xfn_fze_" + al_str(i));
  const tlbl = ("xjtbl_fze_" + al_str(i));
  const albl = ("xjta_fze_" + al_str(i));
  const dlbl = ("xjtd_fze_" + al_str(i));
  const ireg = xavFuzzPick([0n, 1n, 2n, 6n, 7n, 8n, 9n], s);
  const mode = al_mod(s1, 4n);
  switch (mode) {
    case 0n:
    {
      const span = al_wrap((2n + al_mod(s, 5n)));
      return xavPolJtblDump(fname, 0n, [
        [0n, fname],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [10n, ireg, span],
        [5n, "ae", dlbl],
        [15n, 11n, tlbl],
        [44n, 11n, 11n, ireg],
        [60n, 11n],
        [0n, albl],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, dlbl],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [cons(tlbl, xavFuzzMkSlots(span, albl, dlbl, null))]);
    }
    case 1n:
    {
      return xavPolJtblDump(fname, 0n, [
        [0n, fname],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [31n, ireg, 3n],
        [15n, 11n, tlbl],
        [44n, 11n, 11n, ireg],
        [60n, 11n],
        [0n, albl],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, dlbl],
        [4n, 0n, 15n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ], [cons(tlbl, xavFuzzMkSlots(4n, albl, dlbl, null))]);
    }
    case 2n:
    {
      return xavPolDump(fname, 2n, [
        [0n, fname],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [12n, 4n, 16n],
        [142n, 5n, -16n, 7n],
        [142n, 5n, -24n, 8n],
        [4n, 7n, 2n],
        [14n, 6n, 5n, -24n],
        [9n, "rt_b_vec"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]);
    }
    default:
    {
      return xavPolDump(fname, 0n, [
        [0n, fname],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [15n, 11n, "xstr_fze"],
        [10n, ireg, 7n],
        [140n, "e", 11n],
        [141n, 11n],
        [3n, 5n, -16n, 11n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]);
    }
  }
}

/** Execute `n` deterministic fuzz seeds across Families A-E, failing closed on any unsound accept or false reject. */
// local
/** @param {bigint} i @param {bigint} s @param {readonly unknown[]} rtA @param {readonly unknown[]} rtB @returns {[boolean, bigint, (string | null)]} */
function xavPolFuzzLoop(i, s, rtA, rtB) {
  if ((i >= 160n)) {
    return [true, i, null];
  } else {
    const s1 = xavFuzzNext(s);
    if ((i < 40n)) {
      const [ok, _m, _a, _f, _i] = xavVerifyAirFormRt(xavFuzzGenJtblNeg(i, s), rtA);
      if (al_truthy(ok)) {
        return [null, i, ("V2 fuzz Family A unexpectedly passed seed=" + al_str(i))];
      } else {
        return xavPolFuzzLoop(al_wrap((i + 1n)), s1, rtA, rtB);
      }
    } else if ((i < 80n)) {
      const c = xavFuzzGenSymNeg(i, s);
      const [ok, _m, _a, _f, _i] = xavVerifyAirFormRt(tail(c), (al_truthy(head(c)) ? rtB : rtA));
      if (al_truthy(ok)) {
        return [null, i, ("V2 fuzz Family B unexpectedly passed seed=" + al_str(i))];
      } else {
        return xavPolFuzzLoop(al_wrap((i + 1n)), s1, rtA, rtB);
      }
    } else if ((i < 110n)) {
      const [ok, _m, _a, _f, _i] = xavVerifyAirFormRt(xavFuzzGenStagedNeg(i, s), rtA);
      if (al_truthy(ok)) {
        return [null, i, ("V2 fuzz Family C unexpectedly passed seed=" + al_str(i))];
      } else {
        return xavPolFuzzLoop(al_wrap((i + 1n)), s1, rtA, rtB);
      }
    } else if ((i < 140n)) {
      const [ok, _m, _a, _f, _i] = xavVerifyAirFormRt(xavFuzzGenProvNeg(i, s), rtA);
      if (al_truthy(ok)) {
        return [null, i, ("V2 fuzz Family D unexpectedly passed seed=" + al_str(i))];
      } else {
        return xavPolFuzzLoop(al_wrap((i + 1n)), s1, rtA, rtB);
      }
    } else {
      const d = xavFuzzGenValidPos(i, s);
      const [ok1, m1, _a1, _f1, _i1] = xavVerifyAirFormRt(d, rtA);
      if ((ok1 === null)) {
        return [null, i, ("V2 fuzz Family E failed Tier A seed=" + al_str(i) + " -> " + m1)];
      } else {
        const [ok2, m2, _a2, _f2, _i2] = xavVerifyAirFormRt(d, rtB);
        if ((ok2 === null)) {
          return [null, i, ("V2 fuzz Family E failed Tier B seed=" + al_str(i) + " -> " + m2)];
        } else {
          return xavPolFuzzLoop(al_wrap((i + 1n)), s1, rtA, rtB);
        }
      }
    }
  }
}

/**
 * Positive regressions for exact arity-1 runtime routines previously over-checked (f64_to_bits, bits_to_f64,
 * sys_random_bytes).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosArityCases() {
  return [
    [
      "arity-pos-f64-to-bits-1",
      true,
      xavPolFnsDump([
        [
          "xfn_artp1",
          0n,
          80n,
          true,
          [
            [0n, "xfn_artp1"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_artp1h"],
            [4n, 7n, 7n],
            [9n, "rt_b_f64_to_bits"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_artp1h", 0n, 80n, true, [[0n, "xfn_artp1h"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ])
    ],
    [
      "arity-pos-bits-to-f64-1",
      true,
      xavPolFnsDump([
        [
          "xfn_artp2",
          0n,
          80n,
          true,
          [
            [0n, "xfn_artp2"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_artp2h"],
            [4n, 7n, 7n],
            [9n, "rt_b_bits_to_f64"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_artp2h",
          0n,
          80n,
          true,
          [[0n, "xfn_artp2h"], [70n, 6n, 0n], [70n, 8n, 0n], [4n, 0n, 7n], [21n]]
        ]
      ])
    ],
    [
      "arity-pos-sys-random-bytes-1",
      null,
      xavPolFnsDump([
        [
          "xfn_artp3",
          0n,
          80n,
          true,
          [
            [0n, "xfn_artp3"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_artp3h"],
            [4n, 7n, 7n],
            [9n, "rt_b_sys_random_bytes"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_artp3h", 0n, 80n, true, [[0n, "xfn_artp3h"], [70n, 1n, 0n], [4n, 0n, 7n], [21n]]]
      ])
    ]
  ];
}

/** Negative regressions for multi-arg runtime routines previously under-checked at arity 2 by broad prefix wildcards. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegArityCases() {
  return [
    [
      "arity-neg-strbuf-push-slice-arg4-frame",
      true,
      xavPolDump("xfn_artn1", 0n, [
        [0n, "xfn_artn1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [14n, 1n, 5n, -16n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [4n, 2n, 7n],
        [9n, "rt_b_strbuf_push_slice"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "frame pointer passed in rcx to rt_b_strbuf_push_slice"
    ],
    [
      "arity-neg-f64-vec-dot-sel-arg3-dead",
      true,
      xavPolFnsDump([
        [
          "xfn_artn2",
          0n,
          80n,
          true,
          [
            [0n, "xfn_artn2"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_artn2h"],
            [4n, 7n, 7n],
            [4n, 6n, 7n],
            [9n, "rt_b_f64_vec_dot_sel"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_artn2h", 0n, 80n, true, [[0n, "xfn_artn2h"], [70n, 2n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel"
    ],
    [
      "arity-neg-i64-vec-hash-sum-arg4-dead",
      true,
      xavPolFnsDump([
        [
          "xfn_artn3",
          0n,
          80n,
          true,
          [
            [0n, "xfn_artn3"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [9n, "xfn_artn3h"],
            [4n, 7n, 7n],
            [4n, 6n, 7n],
            [4n, 2n, 7n],
            [9n, "rt_b_i64_vec_hash_sum"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_artn3h", 0n, 80n, true, [[0n, "xfn_artn3h"], [70n, 1n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "call-clobbered register passed in rcx to rt_b_i64_vec_hash_sum"
    ]
  ];
}

/**
 * Closure-arity fixture: `<p>a` calls helper `<p>h`, sets the argument registers with `args`, then calls `<p>f`, so
 * every caller-saved argument register `args` does not set stays dead from the helper call and the dump passes
 * exactly when `<p>f`'s closure dispatch is proven to read only its arguments.
 */
// local
/** @param {string} p @param {bigint} ngc @param {readonly unknown[]} args @param {readonly unknown[]} body @returns {readonly unknown[]} */
function xavPolCloFixtureArgs(p, ngc, args, body) {
  return xavPolFnsDump([
    [
      (p + "a"),
      0n,
      80n,
      true,
      append(
        [[0n, (p + "a")], [18n, 5n], [1n, 5n, 4n], [20n, 0n], [4n, 7n, 7n], [9n, (p + "h")]],
        append(args, [[9n, (p + "f")], [4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]])
      )
    ],
    [(p + "h"), 0n, 80n, true, [[0n, (p + "h")], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]],
    [(p + "f"), ngc, 80n, true, cons([0n, (p + "f")], body)]
  ]);
}

/** xav-pol-clo-fixture-args with every caller-saved argument register but rdi left dead. */
// local
/** @param {string} p @param {bigint} ngc @param {readonly unknown[]} body @returns {readonly unknown[]} */
function xavPolCloFixture(p, ngc, body) {
  return xavPolCloFixtureArgs(p, ngc, [[4n, 7n, 7n]], body);
}

/**
 * Opus-2 R83 CRIT-1 fixture: `<p>f` spills its closure rdi to the frame slot `[rbp + off]` (`spill`), proves arity 0
 * on a reload of that slot, then `clob` puts another word (rsi, its second argument, which may be any closure) in
 * the slot before the dispatch reloads it. The caller passes valid rdi and rsi and leaves rdx, rcx, r8 and r9 dead.
 */
// local
/** @param {string} p @param {bigint} ngc @param {readonly unknown[]} spill @param {bigint} off @param {readonly unknown[]} clob @returns {readonly unknown[]} */
function xavPolCloSlotClob(p, ngc, spill, off, clob) {
  return xavPolCloFixtureArgs(p, ngc, [[4n, 7n, 7n], [4n, 6n, 7n]], append(
    spill,
    append(
      [[2n, 11n, 5n, off], [2n, 11n, 11n, 12n], [10n, 11n, 0n], [5n, "ne", "rt_type_err"]],
      append(
        clob,
        [
          [2n, 10n, 5n, off],
          [1n, 11n, 10n],
          [31n, 11n, 7n],
          [10n, 11n, 4n],
          [5n, "ne", "rt_type_err"],
          [2n, 0n, 10n, 4n],
          [59n, 0n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    )
  ));
}

/** `push rdi` spills the closure to [rbp-16]; `pop r11; push rsi` rewrites that slot. */
// local
/** @param {string} p @returns {readonly unknown[]} */
function xavPolCloPopPush(p) {
  return xavPolCloSlotClob(p, 0n, [[18n, 5n], [1n, 5n, 4n], [20n, 0n], [18n, 7n]], -16n, [[19n, 11n], [18n, 6n]]);
}

/** A spill slot [rbp-32] below the GC slot [rbp-16]: `add rsp, 8; push rsi` rewrites it. */
// local
/** @param {string} p @returns {readonly unknown[]} */
function xavPolCloAddRspPush(p) {
  return xavPolCloSlotClob(p, 1n, [[18n, 5n], [1n, 5n, 4n], [20n, 1n], [12n, 4n, 24n], [3n, 5n, -16n, 7n], [3n, 5n, -32n, 7n]], -32n, [[11n, 4n, 8n], [18n, 6n]]);
}

/**
 * Label-crossing closure fixture (Opus R107): `<p>f` copies its closure rdi to r8, runs `pre` (whose paths reach the
 * numeric label `lbl`), then at `lbl` guards rdi (closure tag, exact arity 0) and dispatches through the copy r8. It
 * passes exactly when every path into `lbl` is the scanned one, so r8 still holds the guarded closure (-O2 untyped
 * higher-order calls copy the closure in the entry block, before the label of the call block).
 */
// local
/** @param {string} p @param {readonly unknown[]} pre @param {bigint} lbl @returns {readonly unknown[]} */
function xavPolCloCross(p, pre, lbl) {
  return xavPolCloFixture(p, 0n, append(
    [[18n, 5n], [1n, 5n, 4n], [20n, 0n], [1n, 8n, 7n]],
    append(
      pre,
      [
        [0n, lbl],
        [14n, 10n, 7n, -4n],
        [13n, 10n, 7n],
        [5n, "ne", "rt_type_err"],
        [2n, 10n, 7n, 12n],
        [10n, 10n, 0n],
        [5n, "ne", "rt_type_err"],
        [1n, 10n, 8n],
        [2n, 0n, 8n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    )
  ));
}

/** Tag check of r8 as a closure (tag 4), so the forward closure CFI accepts a later dispatch through it. */
// local
/** @returns {readonly unknown[]} */
function xavPolCloTagR8() {
  return [[14n, 11n, 8n, -4n], [13n, 11n, 7n], [5n, "ne", "rt_type_err"]];
}

/** r8 := another closure (a word loaded through rdi), tag-checked. */
// local
/** @returns {readonly unknown[]} */
function xavPolCloOtherR8() {
  return cons([2n, 8n, 7n, 7n], xavPolCloTagR8());
}

/** xav-pol-clo-cross with the jump-table metadata `jtbls` on `<p>f`. */
// local
/** @param {string} p @param {readonly unknown[]} pre @param {bigint} lbl @param {readonly unknown[]} jtbls @returns {readonly unknown[]} */
function xavPolCloCrossJt(p, pre, lbl, jtbls) {
  const d = xavPolCloCross(p, pre, lbl);
  const fs = nth(4n, d);
  return [
    nth(0n, d),
    nth(1n, d),
    nth(2n, d),
    nth(3n, d),
    [nth(0n, fs), nth(1n, fs), append(nth(2n, fs), [jtbls])]
  ];
}

/**
 * Positive closure-arity regressions (Opus-2 R82): compiled dispatches whose arity guard tests a copy of the closure
 * register, or a reload of the frame slot the dispatch reloads, take only their proven arguments.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosCloCases() {
  return [
    [
      "clo-pos-guard-before-copy-source",
      true,
      xavPolCloFixture("xfn_clop1", 0n, [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [1n, 8n, 7n],
        [14n, 10n, 7n, -4n],
        [13n, 10n, 7n],
        [5n, "ne", "rt_type_err"],
        [2n, 10n, 7n, 12n],
        [10n, 10n, 0n],
        [5n, "ne", "rt_type_err"],
        [2n, 7n, 8n, 7n],
        [1n, 10n, 8n],
        [2n, 0n, 8n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "clo-pos-guard-on-copy-target",
      true,
      xavPolCloFixture("xfn_clop2", 0n, [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [14n, 10n, 7n, -4n],
        [13n, 10n, 7n],
        [5n, "ne", "rt_type_err"],
        [1n, 9n, 7n],
        [2n, 10n, 9n, 12n],
        [10n, 10n, 0n],
        [5n, "ne", "rt_type_err"],
        [2n, 9n, 7n, 7n],
        [1n, 10n, 7n],
        [2n, 0n, 7n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "clo-pos-slot-reload-guard",
      true,
      xavPolCloFixture("xfn_clop3", 1n, [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, -16n],
        [31n, 11n, 7n],
        [10n, 11n, 4n],
        [5n, "ne", "rt_type_err"],
        [2n, 11n, 5n, -16n],
        [2n, 11n, 11n, 12n],
        [10n, 11n, 1n],
        [5n, "ne", "rt_type_err"],
        [4n, 7n, 8n],
        [2n, 10n, 5n, -16n],
        [2n, 0n, 10n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "clo-pos-label-single-jcc-pred",
      true,
      xavPolCloCross("xfn_clop4", [[10n, 7n, 7n], [5n, "ne", 7101n], [4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]], 7101n)
    ],
    ["clo-pos-label-fallthrough-only", true, xavPolCloCross("xfn_clop5", null, 7102n)],
    [
      "clo-pos-slot-prespill-reg-guard",
      true,
      xavPolCloFixtureArgs("xfn_clop6", 1n, [[4n, 7n, 7n], [4n, 6n, 7n]], [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [3n, 5n, -16n, 7n],
        [14n, 11n, 7n, -4n],
        [13n, 11n, 7n],
        [5n, "ne", "rt_type_err"],
        [2n, 11n, 7n, 12n],
        [10n, 11n, 1n],
        [5n, "ne", "rt_type_err"],
        [1n, 7n, 6n],
        [2n, 10n, 5n, -16n],
        [2n, 0n, 10n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ]
  ];
}

/**
 * Negative closure-arity regressions (Opus-2 R82): a guard that may test another object proves nothing, so the
 * dispatch may read all six argument registers.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegCloCases() {
  return [
    [
      "clo-neg-guard-source-rewritten",
      null,
      xavPolCloFixture("xfn_clon1", 0n, [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [14n, 10n, 7n, -4n],
        [13n, 10n, 7n],
        [5n, "ne", "rt_type_err"],
        [1n, 8n, 7n],
        [2n, 7n, 8n, 7n],
        [2n, 10n, 7n, 12n],
        [10n, 10n, 0n],
        [5n, "ne", "rt_type_err"],
        [1n, 10n, 8n],
        [2n, 0n, 8n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "call-clobbered register passed in rcx to xfn_clon1f"
    ],
    [
      "clo-neg-slot-overwritten",
      null,
      xavPolCloFixture("xfn_clon2", 1n, [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, -16n],
        [2n, 11n, 11n, 12n],
        [10n, 11n, 1n],
        [5n, "ne", "rt_type_err"],
        [2n, 9n, 7n, 7n],
        [3n, 5n, -16n, 9n],
        [4n, 7n, 8n],
        [2n, 10n, 5n, -16n],
        [2n, 0n, 10n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "call-clobbered register passed in rcx to xfn_clon2f"
    ],
    [
      "clo-neg-slot-escaped-store",
      null,
      xavPolCloFixture("xfn_clon3", 1n, [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [3n, 5n, -16n, 7n],
        [2n, 11n, 5n, -16n],
        [2n, 11n, 11n, 12n],
        [10n, 11n, 1n],
        [5n, "ne", "rt_type_err"],
        [14n, 2n, 5n, -16n],
        [2n, 9n, 7n, 7n],
        [3n, 2n, 0n, 9n],
        [4n, 7n, 8n],
        [2n, 10n, 5n, -16n],
        [2n, 0n, 10n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "call-clobbered register passed in rcx to xfn_clon3f"
    ],
    [
      "clo-neg-slot-pop-push",
      null,
      xavPolCloPopPush("xfn_clon4"),
      "call-clobbered register passed in rcx to xfn_clon4f"
    ],
    [
      "clo-neg-slot-pop-push-strict",
      true,
      xavPolCloPopPush("xfn_clon5"),
      "call-clobbered register passed in rcx to xfn_clon5f"
    ],
    [
      "clo-neg-slot-add-rsp-push",
      null,
      xavPolCloAddRspPush("xfn_clon6"),
      "call-clobbered register passed in rcx to xfn_clon6f"
    ],
    [
      "clo-neg-slot-add-rsp-push-strict",
      true,
      xavPolCloAddRspPush("xfn_clon7"),
      "call-clobbered register passed in rcx to xfn_clon7f"
    ],
    [
      "clo-neg-slot-pop-push-imm",
      null,
      xavPolCloSlotClob("xfn_clon8", 0n, [[18n, 5n], [1n, 5n, 4n], [20n, 0n], [18n, 7n]], -16n, [[19n, 11n], [20n, 4n]]),
      "call-clobbered register passed in rcx to xfn_clon8f"
    ],
    [
      "clo-neg-slot-rbp-write",
      true,
      xavPolCloSlotClob("xfn_clon9", 0n, [[18n, 5n], [1n, 5n, 4n], [20n, 0n], [18n, 7n]], -16n, [[11n, 5n, 0n]]),
      "call-clobbered register passed in rcx to xfn_clon9f"
    ],
    [
      "clo-neg-label-second-branch",
      null,
      xavPolCloCross("xfn_clon10", append(
        [[10n, 7n, 7n], [5n, "ne", 7110n]],
        append(
          xavPolCloOtherR8(),
          cons([7n, 7103n], cons([0n, 7110n], append(xavPolCloTagR8(), [[7n, 7103n]])))
        )
      ), 7103n),
      "call-clobbered register passed in rcx to xfn_clon10f"
    ],
    [
      "clo-neg-label-branch-and-fallthrough",
      null,
      xavPolCloCross("xfn_clon11", append(xavPolCloTagR8(), append([[10n, 7n, 7n], [5n, "ne", 7104n]], xavPolCloOtherR8())), 7104n),
      "call-clobbered register passed in rcx to xfn_clon11f"
    ],
    [
      "clo-neg-label-jtbl-arm",
      null,
      xavPolCloCrossJt("xfn_clon13", append(
        xavPolCloTagR8(),
        append(
          [[10n, 7n, 7n], [5n, "ne", 7106n]],
          append(
            xavPolCloOtherR8(),
            [[4n, 0n, 1n], [15n, 11n, "xjtbl_clon13"], [44n, 11n, 11n, 0n], [60n, 11n]]
          )
        )
      ), 7106n, [["xjtbl_clon13", ".L#7106", ".L#7106"]]),
      "call-clobbered register passed in rcx to xfn_clon13f"
    ],
    [
      "clo-neg-label-key-alias-branch",
      null,
      xavPolCloCross("xfn_clon15", append(
        xavPolCloTagR8(),
        append([[10n, 7n, 7n], [5n, "ne", 7108n]], append(xavPolCloOtherR8(), [[7n, ".L#7108"]]))
      ), 7108n),
      "call-clobbered register passed in rcx to xfn_clon15f"
    ],
    [
      "clo-neg-label-lea-rip",
      null,
      xavPolCloCross("xfn_clon14", append(
        xavPolCloTagR8(),
        append(
          [[10n, 7n, 7n], [5n, "ne", 7107n]],
          append(xavPolCloOtherR8(), [[15n, 11n, 7107n], [4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]])
        )
      ), 7107n),
      "call-clobbered register passed in rcx to xfn_clon14f"
    ],
    [
      "clo-neg-label-guard-taken-edge",
      null,
      xavPolCloFixture("xfn_clon12", 0n, [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [1n, 8n, 7n],
        [14n, 10n, 7n, -4n],
        [13n, 10n, 7n],
        [5n, "ne", "rt_type_err"],
        [2n, 10n, 7n, 12n],
        [10n, 10n, 0n],
        [5n, "ne", 7105n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 7105n],
        [1n, 10n, 8n],
        [2n, 0n, 8n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "call-clobbered register passed in rcx to xfn_clon12f"
    ],
    [
      "clo-neg-slot-prespill-reg-clobber",
      null,
      xavPolCloFixtureArgs("xfn_clon16", 1n, [[4n, 7n, 7n], [4n, 6n, 7n]], [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [14n, 11n, 7n, -4n],
        [13n, 11n, 7n],
        [5n, "ne", "rt_type_err"],
        [3n, 5n, -16n, 7n],
        [1n, 7n, 6n],
        [2n, 11n, 7n, 12n],
        [10n, 11n, 1n],
        [5n, "ne", "rt_type_err"],
        [2n, 10n, 5n, -16n],
        [2n, 0n, 10n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "call-clobbered register passed in rcx to xfn_clon16f"
    ],
    [
      "clo-neg-slot-prespill-slot-overwrite",
      null,
      xavPolCloFixtureArgs("xfn_clon17", 1n, [[4n, 7n, 7n], [4n, 6n, 7n]], [
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [12n, 4n, 8n],
        [3n, 5n, -16n, 7n],
        [14n, 11n, 6n, -4n],
        [13n, 11n, 6n],
        [5n, "ne", "rt_type_err"],
        [2n, 11n, 7n, 12n],
        [10n, 11n, 1n],
        [5n, "ne", "rt_type_err"],
        [3n, 5n, -16n, 6n],
        [1n, 7n, 6n],
        [2n, 10n, 5n, -16n],
        [2n, 0n, 10n, 4n],
        [59n, 0n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "call-clobbered register passed in rcx to xfn_clon17f"
    ]
  ];
}

/**
 * Positive regressions for x86-64 compact callee-save frames, module-local no-alloc calls, and verifier IPRA.
 * Every fixture runs under both Tier A and Tier B (`--strict-unpriv`) via `xav-run-pol-pos-loop`.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosS1Cases() {
  const leafOk = ["xfn_s1p_leaf", 0n, 80n, true, [[0n, "xfn_s1p_leaf"], [1n, 0n, 7n], [11n, 0n, 1n], [21n]]];
  return [
    [
      "s1-pos-compact-cs-local-ipra-sib",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p1",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1p1"],
            [1n, 10n, 7n],
            [28n, 6n, 6n],
            [5n, "e", 90n],
            [18n, 3n],
            [1n, 3n, 2n],
            [9n, "xfn_s1p_leaf"],
            [188n, 10n, 3n, 0n],
            [19n, 3n],
            [21n],
            [0n, 90n],
            [4n, 0n, -1n],
            [21n]
          ]
        ],
        leafOk
      ])
    ],
    [
      "s1-pos-compact-4cs-r12-sub8",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p2",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1p2"],
            [18n, 3n],
            [18n, 14n],
            [18n, 15n],
            [18n, 12n],
            [12n, 4n, 8n],
            [1n, 3n, 7n],
            [1n, 14n, 6n],
            [1n, 15n, 2n],
            [1n, 12n, 1n],
            [9n, "xfn_s1p_leaf"],
            [23n, 0n, 12n],
            [23n, 0n, 3n],
            [23n, 0n, 14n],
            [23n, 0n, 15n],
            [11n, 4n, 8n],
            [19n, 12n],
            [19n, 15n],
            [19n, 14n],
            [19n, 3n],
            [21n]
          ]
        ],
        leafOk
      ])
    ],
    [
      "s1-pos-unframed-sub8-local-call",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p3",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1p3"],
            [12n, 4n, 8n],
            [1n, 9n, 6n],
            [9n, "xfn_s1p_leaf"],
            [23n, 0n, 9n],
            [11n, 4n, 8n],
            [21n]
          ]
        ],
        leafOk
      ])
    ],
    [
      "s1-pos-framed-nhr-calls-compact-r12",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p4",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1p4"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1515870755n],
            [12n, 4n, 24n],
            [3n, 5n, -16n, 12n],
            [3n, 5n, -24n, 13n],
            [4n, 12n, 40n],
            [4n, 13n, 8n],
            [9n, "xfn_s1p4_sub"],
            [23n, 0n, 12n],
            [23n, 0n, 13n],
            [2n, 12n, 5n, -16n],
            [2n, 13n, 5n, -24n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_s1p4_sub",
          0n,
          80n,
          true,
          [[0n, "xfn_s1p4_sub"], [18n, 12n], [1n, 12n, 7n], [1n, 0n, 12n], [19n, 12n], [21n]]
        ]
      ])
    ],
    [
      "s1-pos-guarded-framed-nhr-calls-guarded-framed-nhr",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p4b",
          0n,
          112n,
          null,
          [
            [0n, "xfn_s1p4b"],
            [70n, 11n, 504n],
            [22n, 4n, 11n],
            [5n, "be", "rt_sb_stack_err"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1515870752n],
            [12n, 4n, 24n],
            [3n, 5n, -16n, 12n],
            [4n, 12n, 40n],
            [9n, "xfn_s1p4b_sub"],
            [23n, 0n, 12n],
            [2n, 12n, 5n, -16n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_s1p4b_sub",
          0n,
          112n,
          null,
          [
            [0n, "xfn_s1p4b_sub"],
            [70n, 11n, 504n],
            [22n, 4n, 11n],
            [5n, "be", "rt_sb_stack_err"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1515870755n],
            [12n, 4n, 24n],
            [3n, 5n, -16n, 12n],
            [3n, 5n, -24n, 13n],
            [4n, 12n, 1n],
            [4n, 13n, 2n],
            [1n, 0n, 12n],
            [23n, 0n, 13n],
            [2n, 12n, 5n, -16n],
            [2n, 13n, 5n, -24n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ])
    ],
    [
      "s1-pos-guarded-framed-nhr-setcc-zext",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p4c",
          0n,
          112n,
          null,
          [
            [0n, "xfn_s1p4c"],
            [70n, 11n, 504n],
            [22n, 4n, 11n],
            [5n, "be", "rt_sb_stack_err"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1515870755n],
            [12n, 4n, 24n],
            [3n, 5n, -16n, 12n],
            [3n, 5n, -24n, 13n],
            [28n, 7n, 7n],
            [140n, "e", 13n],
            [141n, 13n],
            [1n, 0n, 13n],
            [2n, 12n, 5n, -16n],
            [2n, 13n, 5n, -24n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ])
    ],
    [
      "s1-pos-guarded-framed-nhr-join-both-write",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p4d",
          0n,
          112n,
          null,
          [
            [0n, "xfn_s1p4d"],
            [70n, 11n, 504n],
            [22n, 4n, 11n],
            [5n, "be", "rt_sb_stack_err"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1515870755n],
            [12n, 4n, 24n],
            [3n, 5n, -16n, 12n],
            [3n, 5n, -24n, 13n],
            [28n, 7n, 7n],
            [5n, "e", 91n],
            [140n, "ne", 13n],
            [141n, 13n],
            [7n, 92n],
            [0n, 91n],
            [4n, 13n, 2n],
            [7n, 92n],
            [0n, 92n],
            [1n, 0n, 13n],
            [2n, 12n, 5n, -16n],
            [2n, 13n, 5n, -24n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ])
    ],
    [
      "s1-pos-ipra-clean-preserves-r8-load",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p5",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1p5"],
            [12n, 4n, 8n],
            [1n, 8n, 7n],
            [9n, "xfn_s1p5_clean"],
            [2n, 0n, 8n, 0n],
            [11n, 4n, 8n],
            [21n]
          ]
        ],
        ["xfn_s1p5_clean", 0n, 80n, true, [[0n, "xfn_s1p5_clean"], [4n, 0n, 2n], [21n]]]
      ])
    ],
    [
      "s1-pos-ipra-no-tc-leaf-preserves-r8",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p6",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1p6"],
            [12n, 4n, 8n],
            [1n, 8n, 7n],
            [9n, "xfn_s1p6_leaf"],
            [2n, 0n, 8n, 0n],
            [11n, 4n, 8n],
            [21n]
          ]
        ],
        ["xfn_s1p6_leaf", 0n, 80n, true, [[0n, "xfn_s1p6_leaf"], [4n, 0n, 7n], [21n]]]
      ])
    ],
    [
      "s1-pos-jtbl-ubnd-without-ipra-call",
      true,
      xavPolFnsDump([
        [
          "xfn_s1p7",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1p7"],
            [12n, 4n, 8n],
            [1n, 8n, 7n],
            [31n, 8n, 1n],
            [15n, 11n, "xjtbl_s1p7"],
            [44n, 11n, 11n, 8n],
            [60n, 11n],
            [0n, "xjta_s1p7"],
            [11n, 4n, 8n],
            [4n, 0n, 1n],
            [21n],
            [0n, "xjtd_s1p7"],
            [11n, 4n, 8n],
            [4n, 0n, 2n],
            [21n]
          ],
          [["xjtbl_s1p7", "xjta_s1p7", "xjtd_s1p7"]]
        ]
      ])
    ]
  ];
}

/**
 * Negative security regressions attacking compact callee-save frames and unframed local-call rules.
 * Field 2 (`t`) runs each case in Tier B (`--strict-unpriv`) to match the S1 positive controls (`S1-P1..S1-P7`).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1FrameCases() {
  const leafOk = ["xfn_s1nf_leaf", 0n, 80n, true, [[0n, "xfn_s1nf_leaf"], [4n, 0n, 1n], [21n]]];
  return [
    [
      "s1-neg-compact-mismatched-pop-order",
      true,
      xavPolDump("xfn_s1n1", 0n, [[0n, "xfn_s1n1"], [18n, 3n], [18n, 14n], [4n, 3n, 1n], [4n, 14n, 2n], [19n, 3n], [19n, 14n], [21n]]),
      "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
    ],
    [
      "s1-neg-compact-pop-wrong-reg",
      true,
      xavPolDump("xfn_s1n2", 0n, [[0n, "xfn_s1n2"], [18n, 3n], [4n, 3n, 1n], [19n, 0n], [21n]]),
      "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
    ],
    [
      "s1-neg-compact-overwrite-save-slot",
      true,
      xavPolDump("xfn_s1n3", 0n, [[0n, "xfn_s1n3"], [18n, 3n], [3n, 4n, 0n, 7n], [4n, 3n, 1n], [19n, 3n], [21n]]),
      "R3/R4 write overwrites saved callee-saved register slot"
    ],
    [
      "s1-neg-compact-add-rsp-skip-save",
      true,
      xavPolDump("xfn_s1n4", 0n, [[0n, "xfn_s1n4"], [18n, 3n], [4n, 3n, 1n], [11n, 4n, 8n], [21n]]),
      "invalid add rsp, 8"
    ],
    [
      "s1-neg-compact-stack-underflow",
      true,
      xavPolDump("xfn_s1n5", 0n, [[0n, "xfn_s1n5"], [18n, 3n], [19n, 3n], [19n, 0n], [21n]]),
      "pop underflow (rsp > 0)"
    ],
    [
      "s1-neg-compact-unpopped-ret",
      true,
      xavPolDump("xfn_s1n6", 0n, [[0n, "xfn_s1n6"], [18n, 3n], [4n, 3n, 1n], [21n]]),
      "R3 violation: ret with non-zero rsp=-8"
    ],
    [
      "s1-neg-compact-write-after-pop",
      true,
      xavPolDump("xfn_s1n7", 0n, [[0n, "xfn_s1n7"], [18n, 3n], [19n, 3n], [4n, 3n, 1n], [21n]]),
      "R3/R4 violation: write to unsaved callee-saved reg rbx"
    ],
    [
      "s1-neg-compact-merge-mismatch",
      true,
      xavPolDump("xfn_s1n8", 0n, [
        [0n, "xfn_s1n8"],
        [28n, 7n, 7n],
        [5n, "e", 80n],
        [18n, 3n],
        [7n, 81n],
        [0n, 80n],
        [18n, 0n],
        [0n, 81n],
        [19n, 0n],
        [21n]
      ]),
      "MIR frame state mismatch at merge"
    ],
    [
      "s1-neg-compact-push-rbp-after-cs",
      true,
      xavPolDump("xfn_s1n9", 0n, [
        [0n, "xfn_s1n9"],
        [18n, 3n],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1515870755n],
        [1n, 4n, 5n],
        [19n, 5n],
        [19n, 3n],
        [21n]
      ]),
      "non-canonical push rbp"
    ],
    [
      "s1-neg-compact-r12-alloc-before-dirty",
      true,
      xavPolDump("xfn_s1n10", 0n, [[0n, "xfn_s1n10"], [18n, 12n], [4n, 12n, 9n], [4n, 7n, 16n], [9n, "rt_alloc"], [19n, 12n], [21n]]),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-framed-nhr-alloc-before-dirty",
      true,
      xavPolDump("xfn_s1n10b", 0n, [
        [0n, "xfn_s1n10b"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1515870755n],
        [12n, 4n, 24n],
        [3n, 5n, -16n, 12n],
        [3n, 5n, -24n, 13n],
        [4n, 7n, 16n],
        [9n, "rt_alloc"],
        [2n, 12n, 5n, -16n],
        [2n, 13n, 5n, -24n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "xfn_s1n10b@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
    ],
    [
      "s1-neg-compact-r12-nursery-bump-before-save",
      true,
      xavPolFnsDump([["xfn_s1n11", 0n, 80n, true, [[0n, "xfn_s1n11"], [11n, 12n, 16n], [18n, 12n], [19n, 12n], [21n]]]]),
      "unauthorized write to nursery pointer r12"
    ],
    [
      "s1-neg-unframed-unaligned-call-0",
      true,
      xavPolFnsDump([["xfn_s1n12", 0n, 80n, true, [[0n, "xfn_s1n12"], [9n, "xfn_s1nf_leaf"], [21n]]], leafOk]),
      "unaligned rsp=0 at unframed call"
    ],
    [
      "s1-neg-unframed-unaligned-call-16",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n13",
          0n,
          80n,
          true,
          [[0n, "xfn_s1n13"], [18n, 3n], [18n, 14n], [9n, "xfn_s1nf_leaf"], [19n, 14n], [19n, 3n], [21n]]
        ],
        leafOk
      ]),
      "unaligned rsp=-16 at unframed call"
    ],
    [
      "s1-neg-unframed-external-call-strict",
      true,
      xavPolDump("xfn_s1n14", 0n, [[0n, "xfn_s1n14"], [12n, 4n, 8n], [9n, "xfn_s1n14_ext"], [11n, 4n, 8n], [21n]]),
      "forbidden cross-unit call/jump under --strict-unpriv: xfn_s1n14_ext"
    ],
    [
      "s1-neg-unframed-alloc-local-call",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n15",
          0n,
          80n,
          true,
          [[0n, "xfn_s1n15"], [12n, 4n, 8n], [9n, "xfn_s1n15_alloc"], [11n, 4n, 8n], [21n]]
        ],
        [
          "xfn_s1n15_alloc",
          1n,
          80n,
          true,
          [
            [0n, "xfn_s1n15_alloc"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1n],
            [20n, 7n],
            [4n, 7n, 24n],
            [9n, "rt_alloc"],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ]),
      "R4 violation: GC-capable call xfn_s1n15_alloc without counted frame header"
    ]
  ];
}

/** Negative security regressions attacking IPRA clobber summaries, SIB provenance, and call-clobber soundness. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1IpraCases() {
  return [
    [
      "s1-neg-ipra-clobbered-ptr-deref",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n16",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n16"],
            [12n, 4n, 8n],
            [1n, 8n, 7n],
            [9n, "xfn_s1n16_leaf"],
            [2n, 0n, 8n, 0n],
            [11n, 4n, 8n],
            [21n]
          ]
        ],
        ["xfn_s1n16_leaf", 0n, 80n, true, [[0n, "xfn_s1n16_leaf"], [4n, 8n, 0n], [4n, 0n, 1n], [21n]]]
      ]),
      "memory access through call-clobbered register r8"
    ],
    [
      "s1-neg-ipra-transitive-clobber-sib",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n17",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n17"],
            [12n, 4n, 8n],
            [1n, 10n, 7n],
            [1n, 8n, 6n],
            [9n, "xfn_s1n17_a"],
            [188n, 10n, 8n, 0n],
            [11n, 4n, 8n],
            [21n]
          ]
        ],
        ["xfn_s1n17_a", 0n, 80n, true, [[0n, "xfn_s1n17_a"], [7n, "xfn_s1n17_b"]]],
        ["xfn_s1n17_b", 0n, 80n, true, [[0n, "xfn_s1n17_b"], [4n, 8n, 99n], [4n, 0n, 1n], [21n]]]
      ]),
      "SIB store through call-clobbered register"
    ],
    [
      "s1-neg-ipra-implicit-rdx-clobber-sib",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n18",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n18"],
            [12n, 4n, 8n],
            [1n, 10n, 7n],
            [1n, 2n, 6n],
            [9n, "xfn_s1n18_mul"],
            [187n, 0n, 10n, 2n],
            [11n, 4n, 8n],
            [21n]
          ]
        ],
        ["xfn_s1n18_mul", 0n, 80n, true, [[0n, "xfn_s1n18_mul"], [1n, 0n, 7n], [63n, 7n], [21n]]]
      ]),
      "SIB load through call-clobbered register"
    ],
    [
      "s1-neg-ipra-frame-ptr-sib-launder",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n19",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n19"],
            [18n, 3n],
            [1n, 3n, 7n],
            [1n, 10n, 4n],
            [9n, "xfn_s1n19_leaf"],
            [188n, 3n, 10n, 0n],
            [19n, 3n],
            [21n]
          ]
        ],
        ["xfn_s1n19_leaf", 0n, 80n, true, [[0n, "xfn_s1n19_leaf"], [4n, 0n, 1n], [21n]]]
      ]),
      "forbidden SIB store with frame-derived index"
    ],
    [
      "s1-neg-ipra-dead-not-revived-by-leaf",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n20",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n20"],
            [12n, 4n, 8n],
            [1n, 8n, 7n],
            [9n, "xfn_s1n20_clob"],
            [9n, "xfn_s1n20_clean"],
            [2n, 0n, 8n, 0n],
            [11n, 4n, 8n],
            [21n]
          ]
        ],
        ["xfn_s1n20_clob", 0n, 80n, true, [[0n, "xfn_s1n20_clob"], [4n, 8n, 1n], [4n, 0n, 1n], [21n]]],
        ["xfn_s1n20_clean", 0n, 80n, true, [[0n, "xfn_s1n20_clean"], [4n, 0n, 2n], [21n]]]
      ]),
      "memory access through call-clobbered register r8"
    ],
    [
      "s1-neg-ipra-noop-leaf-rax-frame-launder",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n21",
          0n,
          80n,
          true,
          [[0n, "xfn_s1n21"], [12n, 4n, 8n], [1n, 0n, 4n], [9n, "xfn_s1n21_noop"], [11n, 4n, 8n], [21n]]
        ],
        ["xfn_s1n21_noop", 0n, 80n, true, [[0n, "xfn_s1n21_noop"], [21n]]]
      ]),
      "frame pointer passed in rax to xfn_s1n21_noop"
    ],
    [
      "s1-neg-ipra-tc-callee-no-narrow",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n22",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n22"],
            [12n, 4n, 8n],
            [1n, 8n, 7n],
            [9n, "xfn_s1n22_tc"],
            [2n, 0n, 8n, 0n],
            [11n, 4n, 8n],
            [21n]
          ]
        ],
        ["xfn_s1n22_tc", 0n, 80n, true, [[0n, "xfn_s1n22_tc"], [70n, 11n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "memory access through call-clobbered register r8"
    ],
    [
      "s1-neg-ipra-vzeroupper-no-narrow",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n39",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n39"],
            [12n, 4n, 8n],
            [1n, 8n, 7n],
            [9n, "xfn_s1n39_vz"],
            [2n, 0n, 8n, 0n],
            [11n, 4n, 8n],
            [21n]
          ]
        ],
        ["xfn_s1n39_vz", 0n, 80n, true, [[0n, "xfn_s1n39_vz"], [105n], [4n, 0n, 7n], [21n]]]
      ]),
      "memory access through call-clobbered register r8"
    ],
    [
      "s1-neg-ipra-cross-block-jtbl",
      true,
      xavPolJtblDump("xfn_s1n40", 0n, [
        [0n, "xfn_s1n40"],
        [31n, 7n, 1n],
        [15n, 11n, "xjtbl_s1n40"],
        [44n, 11n, 11n, 7n],
        [0n, 90n],
        [60n, 11n],
        [0n, "xjta_s1n40"],
        [4n, 0n, 1n],
        [21n],
        [0n, "xjtd_s1n40"],
        [4n, 0n, 2n],
        [21n]
      ], [["xjtbl_s1n40", "xjta_s1n40", "xjtd_s1n40"]]),
      "forbidden indirect jmp-r to local code label"
    ],
    [
      "s1-neg-ipra-ubnds-cleared-across-call",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n41",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n41"],
            [12n, 4n, 8n],
            [1n, 8n, 7n],
            [31n, 8n, 1n],
            [9n, "xfn_s1n41_leaf"],
            [15n, 11n, "xjtbl_s1n41"],
            [44n, 11n, 11n, 8n],
            [60n, 11n],
            [0n, "xjta_s1n41"],
            [11n, 4n, 8n],
            [4n, 0n, 1n],
            [21n],
            [0n, "xjtd_s1n41"],
            [11n, 4n, 8n],
            [4n, 0n, 2n],
            [21n]
          ],
          [["xjtbl_s1n41", "xjta_s1n41", "xjtd_s1n41"]]
        ],
        ["xfn_s1n41_leaf", 0n, 80n, true, [[0n, "xfn_s1n41_leaf"], [4n, 0n, 7n], [21n]]]
      ]),
      "not proven in [0, 2)"
    ]
  ];
}

/**
 * R2 adversarial hardening negatives covering H-new-1 (compact tk=2 traps), C1 (push/pop/push and dead-block pop),
 * R2-H1 (compact calling rt-nhr-safe helpers directly/transitively), and R2-M1 (arbitrary framed spill & compact read).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegS1R2Cases() {
  return [
    [
      "s1-neg-r2-compact-direct-tk2-trap",
      true,
      xavPolDump("xfn_s1n42", 0n, [[0n, "xfn_s1n42"], [18n, 12n], [4n, 12n, 9n], [9n, "rt_type_err"], [19n, 12n], [21n]]),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-r2-compact-calls-tk2-sibling",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n42b",
          0n,
          80n,
          true,
          [[0n, "xfn_s1n42b"], [18n, 12n], [4n, 12n, 9n], [9n, "xfn_s1n42b_te"], [19n, 12n], [21n]]
        ],
        ["xfn_s1n42b_te", 0n, 80n, true, [[0n, "xfn_s1n42b_te"], [7n, "rt_type_err"]]]
      ]),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-r3-b1-framed-calls-compact-tk2-pruned",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n42c_top",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n42c_top"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1515870755n],
            [12n, 4n, 24n],
            [3n, 5n, -16n, 12n],
            [3n, 5n, -24n, 13n],
            [4n, 12n, 1n],
            [9n, "xfn_s1n42c_mid"],
            [2n, 12n, 5n, -16n],
            [2n, 13n, 5n, -24n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_s1n42c_mid",
          0n,
          80n,
          true,
          [[0n, "xfn_s1n42c_mid"], [18n, 12n], [4n, 12n, 2n], [9n, "xfn_s1n42c_bot"], [19n, 12n], [21n]]
        ],
        [
          "xfn_s1n42c_bot",
          0n,
          80n,
          true,
          [
            [0n, "xfn_s1n42c_bot"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1515870752n],
            [12n, 4n, 24n],
            [3n, 5n, -16n, 12n],
            [7n, "rt_type_err"]
          ]
        ]
      ]),
      "xfn_s1n42c_top@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
    ],
    [
      "s1-neg-r2-compact-push-pop-push-r12",
      true,
      xavPolDump("xfn_s1n43", 0n, [[0n, "xfn_s1n43"], [18n, 12n], [19n, 12n], [18n, 12n], [4n, 12n, 1n], [19n, 0n], [21n]]),
      "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
    ],
    [
      "s1-neg-r2-compact-dead-block-pop-r12",
      true,
      xavPolDump("xfn_s1n44", 0n, [[0n, "xfn_s1n44"], [18n, 12n], [4n, 12n, 1n], [19n, 0n], [21n], [0n, 90n], [19n, 12n], [21n]]),
      "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
    ],
    [
      "s1-neg-r2-compact-calls-rt-nhr-safe-sibling",
      true,
      xavPolFnsDump([
        [
          "xfn_s1n45",
          0n,
          80n,
          true,
          [[0n, "xfn_s1n45"], [18n, 12n], [4n, 12n, 9n], [9n, "xfn_s1n45_car"], [19n, 12n], [21n]]
        ],
        [
          "xfn_s1n45_car",
          0n,
          80n,
          true,
          [[0n, "xfn_s1n45_car"], [12n, 4n, 8n], [9n, "rt_b_car"], [11n, 4n, 8n], [21n]]
        ]
      ]),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-r2-compact-direct-rt-nhr-safe",
      true,
      xavPolDump("xfn_s1n45b", 0n, [[0n, "xfn_s1n45b"], [18n, 12n], [4n, 12n, 9n], [9n, "rt_b_car"], [19n, 12n], [21n]]),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ],
    [
      "s1-neg-r2-framed-arbitrary-r12-spill",
      true,
      xavPolDump("xfn_s1n46", 0n, [
        [0n, "xfn_s1n46"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1515870752n],
        [12n, 4n, 40n],
        [3n, 5n, -32n, 12n],
        [2n, 0n, 5n, -32n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function"
    ],
    [
      "s1-neg-r2-compact-read-saved-r12-slot",
      true,
      xavPolDump("xfn_s1n47", 0n, [[0n, "xfn_s1n47"], [18n, 12n], [2n, 0n, 4n, 0n], [19n, 12n], [21n]]),
      "R4 violation: unframed read of saved heap-register slot"
    ],
    [
      "s1-neg-r3-compact-read-saved-r13-slot-off8",
      true,
      xavPolDump("xfn_s1n47b", 0n, [[0n, "xfn_s1n47b"], [18n, 13n], [18n, 3n], [2n, 0n, 4n, 8n], [19n, 3n], [19n, 13n], [21n]]),
      "R4 violation: unframed read of saved heap-register slot"
    ],
    [
      "s1-neg-r2-unframed-push-r12-pop-rax-leak",
      true,
      xavPolDump("xfn_s1n48", 0n, [[0n, "xfn_s1n48"], [18n, 12n], [19n, 0n], [21n]]),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ]
  ];
}

/**
 * Positive ISR callee-save exemption regressions: saving/reloading caller-saved GPRs (never rax, zero gs: ops) in
 * entry block / epilogue tail does not mark those registers live-on-entry for callers.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosIsrCases() {
  return [
    [
      "isr-pos-save-reload-caller-saved",
      true,
      xavPolFnsDump([
        [
          "xfn_isrp1a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_isrp1a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [4n, 7n, 7n],
            [4n, 6n, 7n],
            [9n, "rt_b_cons"],
            [4n, 7n, 8n],
            [9n, "xfn_isrp1b"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_isrp1b",
          0n,
          80n,
          true,
          [
            [0n, "xfn_isrp1b"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 24n],
            [3n, 5n, -16n, 1n],
            [3n, 5n, -24n, 2n],
            [3n, 5n, -32n, 10n],
            [1n, 0n, 7n],
            [2n, 1n, 5n, -16n],
            [2n, 2n, 5n, -24n],
            [2n, 10n, 5n, -32n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ])
    ]
  ];
}

/**
 * Build one x86-64 negative case where caller passes `rsp` in exempt GPR `(reg . rname)` and callee tries to launder
 * the saved slot via `pop rcx` before epilogue reload.
 */
// local
/** @param {readonly unknown[]} regs @returns {readonly unknown[]} */
function xavPolNegIsrPopFpCases(regs) {
  if ((regs === null)) {
    return null;
  } else {
    const r = head(head(regs));
    const rn = tail(head(regs));
    const fa = ("xfn_isrfpa_" + rn);
    const fb = ("xfn_isrfpb_" + rn);
    const popR = ((r === 1n) ? 2n : 1n);
    return cons(
      [
        ("isr-neg-pop-fp-" + rn),
        true,
        xavPolFnsDump([
          [
            fa,
            0n,
            80n,
            true,
            [
              [0n, fa],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [1n, r, 4n],
              [9n, fb],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            fb,
            0n,
            80n,
            true,
            [
              [0n, fb],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 16n],
              [3n, 5n, -16n, r],
              [19n, popR],
              [4n, 6n, 4919n],
              [3n, popR, 16n, 6n],
              [4n, 0n, 7n],
              [2n, r, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]),
        (
          (r === 10n)
            ? ("function " + fb + " reads r10 as its closure environment")
            : ("frame pointer passed in " + rn + " to " + fb)
        )
      ],
      xavPolNegIsrPopFpCases(tail(regs))
    );
  }
}

/**
 * Negative ISR callee-save exemption regressions: rax, multi-value (gs:[216]), and pop laundering of r10 and frame
 * pointers across all 8 exempt GPRs must never bypass liveness checks.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegIsrCases() {
  return append(
    [
      [
        "isr-neg-save-reload-rax",
        true,
        xavPolFnsDump([
          [
            "xfn_isrn1a",
            0n,
            80n,
            true,
            [
              [0n, "xfn_isrn1a"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [1n, 0n, 4n],
              [9n, "xfn_isrn1b"],
              [1n, 7n, 0n],
              [1n, 6n, 0n],
              [9n, "rt_b_cons"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_isrn1b",
            0n,
            80n,
            true,
            [
              [0n, "xfn_isrn1b"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [3n, 5n, -16n, 0n],
              [2n, 0n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]),
        "frame pointer passed in rax to xfn_isrn1b"
      ],
      [
        "isr-neg-save-reload-mv-rdx",
        true,
        xavPolFnsDump([
          [
            "xfn_isrn2a",
            0n,
            80n,
            true,
            [
              [0n, "xfn_isrn2a"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [1n, 2n, 4n],
              [9n, "xfn_isrn2b"],
              [1n, 7n, 0n],
              [1n, 6n, 2n],
              [9n, "rt_b_cons"],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_isrn2b",
            0n,
            80n,
            true,
            [
              [0n, "xfn_isrn2b"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 8n],
              [3n, 5n, -16n, 2n],
              [4n, 2n, 8n],
              [4n, 0n, 8n],
              [4n, 11n, 2n],
              [71n, 216n, 11n],
              [14n, 11n, 5n, 16n],
              [71n, 224n, 11n],
              [2n, 2n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]),
        "frame pointer passed in rdx to xfn_isrn2b"
      ],
      [
        "isr-neg-pop-r10-clo",
        true,
        xavPolFnsDump([
          [
            "xfn_isrn3a",
            0n,
            80n,
            true,
            [
              [0n, "xfn_isrn3a"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [4n, 10n, 4096n],
              [9n, "xfn_isrn3b"],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          [
            "xfn_isrn3b",
            0n,
            80n,
            true,
            [
              [0n, "xfn_isrn3b"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 16n],
              [3n, 5n, -16n, 10n],
              [19n, 1n],
              [2n, 2n, 1n, 36n],
              [4n, 0n, 7n],
              [2n, 10n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]),
        "reads r10"
      ]
    ],
    xavPolNegIsrPopFpCases([
      cons(1n, "rcx"),
      cons(2n, "rdx"),
      cons(6n, "rsi"),
      cons(7n, "rdi"),
      cons(8n, "r8"),
      cons(9n, "r9"),
      cons(10n, "r10"),
      cons(11n, "r11")
    ])
  );
}

/**
 * Positive regressions for the three sound IR-verifier refinements: (a) `and r, imm; je` zero-equality refinement,
 * (b) aligned 8-byte `movsd` store overwriting a `'clob` spill slot, and (c) signed `cmp r, imm; jcc` proving `r != 7`
 * clearing nil-only `nfx` (when `cd.ptr60` is clear).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosFp3Cases() {
  return [
    [
      "fp3-pos-and-ri-je-zero",
      true,
      xavPolDump("xfn_fp3p1", 2n, [
        [0n, "xfn_fp3p1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [1n, 6n, 7n],
        [31n, 6n, 7n],
        [5n, "e", 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 9n],
        [3n, 5n, -24n, 6n],
        [9n, "rt_b_cons"],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "fp3-pos-movsd-overwrite-clob",
      true,
      xavPolFnsDump([
        [
          "xfn_fp3p2a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_fp3p2a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 32n],
            [9n, "xfn_fp3p2b"],
            [3n, 5n, -16n, 6n],
            [96n, 5n, -16n, 0n],
            [95n, 1n, 5n, -16n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_fp3p2b", 0n, 80n, true, [[0n, "xfn_fp3p2b"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ])
    ],
    [
      "fp3-pos-nonnil-cmp-lea-extra-arg",
      true,
      xavPolDump("xfn_fp3p3", 0n, [
        [0n, "xfn_fp3p3"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 1n, 16n],
        [10n, 7n, 0n],
        [5n, "e", 8n],
        [4n, 1n, 7n],
        [0n, 8n],
        [10n, 1n, 8n],
        [5n, "l", 9n],
        [14n, 0n, 1n, -8n],
        [71n, 512n, 0n],
        [150n, 200n, 1n],
        [0n, 9n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "fp3-pos-nonnil-je7-fall",
      true,
      xavPolDump("xfn_fp3p4", 0n, [
        [0n, "xfn_fp3p4"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 1n, 16n],
        [10n, 7n, 0n],
        [5n, "e", 8n],
        [4n, 1n, 7n],
        [0n, 8n],
        [10n, 1n, 7n],
        [5n, "e", 10n],
        [14n, 0n, 1n, -8n],
        [71n, 512n, 0n],
        [150n, 200n, 1n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 10n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "fp3-pos-nonnil-jg6-fall",
      true,
      xavPolDump("xfn_fp3p5", 0n, [
        [0n, "xfn_fp3p5"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 1n, 16n],
        [10n, 7n, 0n],
        [5n, "e", 8n],
        [4n, 1n, 7n],
        [0n, 8n],
        [10n, 1n, 6n],
        [5n, "g", 10n],
        [14n, 0n, 1n, -8n],
        [71n, 512n, 0n],
        [150n, 200n, 1n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 10n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "fp3-pos-nonnil-je7-trap-target",
      true,
      xavPolDump("xfn_fp3p6", 0n, [
        [0n, "xfn_fp3p6"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 1n, 16n],
        [10n, 7n, 0n],
        [5n, "e", 8n],
        [4n, 1n, 7n],
        [0n, 8n],
        [10n, 1n, 7n],
        [5n, "e", "rt_fx_ovf"],
        [14n, 0n, 1n, -8n],
        [71n, 512n, 0n],
        [150n, 200n, 1n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "fp3-pos-and-ri-jne-fall",
      true,
      xavPolDump("xfn_fp3p7", 2n, [
        [0n, "xfn_fp3p7"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [1n, 6n, 7n],
        [31n, 6n, 7n],
        [5n, "ne", 9n],
        [3n, 5n, -24n, 6n],
        [9n, "rt_b_cons"],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "fp3-pos-and-ri-copy-fx7",
      true,
      xavPolDump("xfn_fp3p8", 2n, [
        [0n, "xfn_fp3p8"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [1n, 1n, 7n],
        [1n, 2n, 1n],
        [31n, 2n, 7n],
        [5n, "e", 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 9n],
        [23n, 1n, 1n],
        [3n, 5n, -24n, 1n],
        [9n, "rt_b_cons"],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "fp3-pos-and-ri-setcc-movzx-jne",
      true,
      xavPolDump("xfn_fp3p9", 2n, [
        [0n, "xfn_fp3p9"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [1n, 1n, 7n],
        [1n, 2n, 1n],
        [31n, 2n, 7n],
        [140n, "e", 6n],
        [141n, 6n],
        [5n, "ne", 9n],
        [23n, 1n, 1n],
        [3n, 5n, -24n, 1n],
        [4n, 6n, 7n],
        [9n, "rt_b_cons"],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 9n],
        [3n, 5n, -24n, 6n],
        [9n, "rt_b_cons"],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "fp3-pos-fx-guard-slot-intervening-load",
      true,
      xavPolDump("xfn_fp3p10", 2n, [
        [0n, "xfn_fp3p10"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [3n, 5n, -48n, 6n],
        [3n, 5n, -56n, 7n],
        [2n, 1n, 5n, -56n],
        [2n, 2n, 5n, -48n],
        [13n, 1n, 7n],
        [5n, "ne", 9n],
        [9n, "rt_b_cons"],
        [2n, 0n, 5n, -56n],
        [12n, 0n, 8n],
        [3n, 5n, -24n, 0n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [9n, "rt_b_cons"],
        [0n, 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ]
  ];
}

/**
 * Companion negative cases for `and r, 7; setcc; movzx; jcc` copy-clobber and `xav-fx-guard-slot` intervening
 * store / register-clobber boundaries.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegFp3bCases() {
  return [
    [
      "fp3-neg-and-ri-setcc-clobbers-copy",
      true,
      xavPolDump("xfn_fp3n3b", 2n, [
        [0n, "xfn_fp3n3b"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [1n, 1n, 7n],
        [1n, 2n, 1n],
        [31n, 2n, 7n],
        [140n, "e", 1n],
        [141n, 1n],
        [5n, "ne", 9n],
        [3n, 5n, -24n, 1n],
        [9n, "rt_b_cons"],
        [0n, 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation"
    ],
    [
      "fp3-neg-fx-guard-slot-intervening-store",
      true,
      xavPolDump("xfn_fp3n3c", 2n, [
        [0n, "xfn_fp3n3c"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [4n, 6n, 7n],
        [3n, 5n, -56n, 7n],
        [2n, 1n, 5n, -56n],
        [3n, 5n, -56n, 6n],
        [13n, 1n, 7n],
        [5n, "ne", 9n],
        [2n, 0n, 5n, -56n],
        [12n, 0n, 8n],
        [3n, 5n, -24n, 0n],
        [9n, "rt_b_cons"],
        [0n, 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation"
    ],
    [
      "fp3-neg-fx-guard-slot-intervening-clobber-tr",
      true,
      xavPolDump("xfn_fp3n3d", 2n, [
        [0n, "xfn_fp3n3d"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [4n, 6n, 7n],
        [3n, 5n, -56n, 6n],
        [3n, 5n, -64n, 7n],
        [2n, 1n, 5n, -56n],
        [2n, 1n, 5n, -64n],
        [13n, 1n, 7n],
        [5n, "ne", 9n],
        [2n, 0n, 5n, -56n],
        [12n, 0n, 8n],
        [3n, 5n, -24n, 0n],
        [9n, "rt_b_cons"],
        [0n, 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation"
    ]
  ];
}

/** Crafted adversarial negatives ensuring none of the three IR-verifier refinements (a/b/c) can be bypassed. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegFp3Cases() {
  return [
    [
      "fp3-neg-and-ri-wrong-polarity",
      true,
      xavPolDump("xfn_fp3n1", 2n, [
        [0n, "xfn_fp3n1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [1n, 6n, 7n],
        [31n, 6n, 7n],
        [5n, "e", 9n],
        [3n, 5n, -24n, 6n],
        [9n, "rt_b_cons"],
        [0n, 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation"
    ],
    [
      "fp3-neg-and-ri-copy-not-refined",
      true,
      xavPolDump("xfn_fp3n2", 2n, [
        [0n, "xfn_fp3n2"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [4n, 2n, 8n],
        [31n, 2n, 1n],
        [1n, 6n, 2n],
        [31n, 6n, 8n],
        [5n, "e", 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 9n],
        [3n, 5n, -24n, 2n],
        [9n, "rt_b_cons"],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation"
    ],
    [
      "fp3-neg-and-ri-retaddr-adr",
      true,
      xavPolDump("xfn_fp3n3", 2n, [
        [0n, "xfn_fp3n3"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [2n, 0n, 5n, 8n],
        [31n, 0n, -8n],
        [5n, "e", 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 9n],
        [3n, 5n, -24n, 0n],
        [9n, "rt_b_cons"],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation"
    ],
    [
      "fp3-neg-clob-movsd-load",
      true,
      xavPolFnsDump([
        [
          "xfn_fp3n4a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_fp3n4a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 32n],
            [9n, "xfn_fp3n4b"],
            [3n, 5n, -16n, 6n],
            [95n, 0n, 5n, -16n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_fp3n4b", 0n, 80n, true, [[0n, "xfn_fp3n4b"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "partial, vector or atomic access to a call-clobbered spill slot"
    ],
    [
      "fp3-neg-clob-movsd-unaligned",
      true,
      xavPolFnsDump([
        [
          "xfn_fp3n5a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_fp3n5a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 32n],
            [9n, "xfn_fp3n5b"],
            [3n, 5n, -24n, 6n],
            [96n, 5n, -20n, 0n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_fp3n5b", 0n, 80n, true, [[0n, "xfn_fp3n5b"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "partial, vector or atomic access to a call-clobbered spill slot"
    ],
    [
      "fp3-neg-clob-movsd-reload-gpr-root",
      true,
      xavPolFnsDump([
        [
          "xfn_fp3n6a",
          2n,
          80n,
          true,
          [
            [0n, "xfn_fp3n6a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 2n],
            [18n, 3n],
            [20n, 7n],
            [12n, 4n, 64n],
            [9n, "xfn_fp3n6b"],
            [3n, 5n, -40n, 6n],
            [96n, 5n, -40n, 0n],
            [2n, 0n, 5n, -40n],
            [3n, 5n, -24n, 0n],
            [9n, "rt_b_cons"],
            [2n, 3n, 5n, -16n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_fp3n6b", 0n, 80n, true, [[0n, "xfn_fp3n6b"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "R1 violation"
    ],
    [
      "fp3-neg-clob-movsd-k57-adr",
      true,
      xavPolFnsDump([
        [
          "xfn_fp3n7a",
          2n,
          80n,
          true,
          [
            [0n, "xfn_fp3n7a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 2n],
            [18n, 3n],
            [20n, 7n],
            [12n, 4n, 64n],
            [9n, "xfn_fp3n7b"],
            [3n, 5n, -40n, 6n],
            [2n, 1n, 5n, 8n],
            [79n, 0n, 1n],
            [96n, 5n, -40n, 0n],
            [2n, 0n, 5n, -40n],
            [35n, 0n, 3n],
            [34n, 0n, 3n],
            [3n, 5n, -24n, 0n],
            [9n, "rt_b_cons"],
            [2n, 3n, 5n, -16n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        ["xfn_fp3n7b", 0n, 80n, true, [[0n, "xfn_fp3n7b"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
      ]),
      "R1 violation"
    ],
    [
      "fp3-neg-nonnil-heap-ptr-cmp8",
      true,
      xavPolDump("xfn_fp3n8", 0n, [
        [0n, "xfn_fp3n8"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [9n, "rt_b_cons"],
        [10n, 0n, 8n],
        [5n, "l", 9n],
        [14n, 1n, 0n, -8n],
        [71n, 512n, 1n],
        [150n, 200n, 1n],
        [0n, 9n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ],
    [
      "fp3-neg-nonnil-sym-ptr-cmp8",
      true,
      xavPolDump("xfn_fp3n9", 0n, [
        [0n, "xfn_fp3n9"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [16n, 0n, "xsym_1"],
        [10n, 0n, 8n],
        [5n, "l", 9n],
        [14n, 1n, 0n, -8n],
        [71n, 512n, 1n],
        [150n, 200n, 1n],
        [0n, 9n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ],
    [
      "fp3-neg-nonnil-wrong-bound-cmp7",
      true,
      xavPolDump("xfn_fp3n10", 0n, [
        [0n, "xfn_fp3n10"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 0n, 7n],
        [10n, 0n, 7n],
        [5n, "l", 9n],
        [14n, 1n, 0n, -8n],
        [71n, 512n, 1n],
        [150n, 200n, 1n],
        [0n, 9n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ],
    [
      "fp3-neg-nonnil-wrong-polarity-jge",
      true,
      xavPolDump("xfn_fp3n11", 0n, [
        [0n, "xfn_fp3n11"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 0n, 7n],
        [10n, 0n, 8n],
        [5n, "ge", 9n],
        [14n, 1n, 0n, -8n],
        [71n, 512n, 1n],
        [150n, 200n, 1n],
        [0n, 9n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ],
    [
      "fp3-neg-nonnil-je7-target",
      true,
      xavPolDump("xfn_fp3n12", 0n, [
        [0n, "xfn_fp3n12"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 1n, 16n],
        [10n, 7n, 0n],
        [5n, "e", 8n],
        [4n, 1n, 7n],
        [0n, 8n],
        [10n, 1n, 7n],
        [5n, "e", 10n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 10n],
        [14n, 0n, 1n, -8n],
        [71n, 512n, 0n],
        [150n, 200n, 1n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ],
    [
      "fp3-neg-nonnil-jle7-target",
      true,
      xavPolDump("xfn_fp3n13", 0n, [
        [0n, "xfn_fp3n13"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 1n, 16n],
        [10n, 7n, 0n],
        [5n, "e", 8n],
        [4n, 1n, 7n],
        [0n, 8n],
        [10n, 1n, 7n],
        [5n, "le", 10n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 10n],
        [14n, 0n, 1n, -8n],
        [71n, 512n, 0n],
        [150n, 200n, 1n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ],
    [
      "fp3-neg-nonnil-jg7-fall",
      true,
      xavPolDump("xfn_fp3n14", 0n, [
        [0n, "xfn_fp3n14"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 1n, 16n],
        [10n, 7n, 0n],
        [5n, "e", 8n],
        [4n, 1n, 7n],
        [0n, 8n],
        [10n, 1n, 7n],
        [5n, "g", 10n],
        [14n, 0n, 1n, -8n],
        [71n, 512n, 0n],
        [150n, 200n, 1n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 10n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ],
    [
      "fp3-neg-nonnil-jge7-target",
      true,
      xavPolDump("xfn_fp3n15", 0n, [
        [0n, "xfn_fp3n15"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 16n],
        [4n, 1n, 16n],
        [10n, 7n, 0n],
        [5n, "e", 8n],
        [4n, 1n, 7n],
        [0n, 8n],
        [10n, 1n, 7n],
        [5n, "ge", 10n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 10n],
        [14n, 0n, 1n, -8n],
        [71n, 512n, 0n],
        [150n, 200n, 1n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ],
    [
      "fp3-neg-and-ri-jne-target",
      true,
      xavPolDump("xfn_fp3n16", 2n, [
        [0n, "xfn_fp3n16"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [1n, 6n, 7n],
        [31n, 6n, 7n],
        [5n, "ne", 9n],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n],
        [0n, 9n],
        [3n, 5n, -24n, 6n],
        [9n, "rt_b_cons"],
        [4n, 0n, 7n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation"
    ]
  ];
}

/**
 * A caller passing `rdi` = fixnum 1 (and `pre`, extra setup before it) and directly calling `callee`, whose leaf body
 * `pair` computes a clz-style value into `d` from rdi (r11 = 127) and returns it tagged.
 */
// local
/** @param {string} caller @param {string} callee @param {readonly unknown[]} pre @param {readonly unknown[]} pair @param {bigint} d @returns {readonly unknown[]} */
function xavPolBsxDump(caller, callee, pre, pair, d) {
  return xavPolFnsDump([
    [
      caller,
      0n,
      80n,
      true,
      append(
        [[0n, caller], [18n, 5n], [1n, 5n, 4n], [20n, 0n], [12n, 4n, 16n]],
        append(pre, [[4n, 7n, 8n], [9n, callee], [1n, 4n, 5n], [19n, 5n], [21n]])
      )
    ],
    [
      callee,
      0n,
      80n,
      true,
      append(
        [[0n, callee], [4n, 11n, 127n]],
        append(pair, [[33n, d, 63n], [1n, 0n, d], [35n, 0n, 3n], [21n]])
      )
    ]
  ]);
}

/**
 * Positives: `bsf`/`bsr d, s` + `cmove d, t` (the x86-64 clz/ctz lowering) fully defines `d`, so a destination r10 does
 * not make its function a closure-environment reader and a destination argument register is not passed by its callers.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosBsxCases() {
  return [
    [
      "bsx-pos-bsr-cmove-r10-direct-call",
      true,
      xavPolBsxDump("xfn_bsxp1a", "xfn_bsxp1b", null, [[139n, 10n, 7n], [76n, "e", 10n, 11n]], 10n)
    ],
    [
      "bsx-pos-bsf-cmove-r10-direct-call",
      true,
      xavPolBsxDump("xfn_bsxp2a", "xfn_bsxp2b", null, [[78n, 10n, 7n], [76n, "e", 10n, 11n]], 10n)
    ],
    [
      "bsx-pos-bsr-cmove-rsi-frame-ptr-not-passed",
      true,
      xavPolBsxDump("xfn_bsxp3a", "xfn_bsxp3b", [[1n, 6n, 5n]], [[139n, 6n, 7n], [76n, "e", 6n, 11n]], 6n)
    ]
  ];
}

/** Negatives: every variant of the pair that lets the old destination survive (or reads it) still reads it on entry. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegBsxCases() {
  return [
    [
      "bsx-neg-cmovne-keeps-r10",
      true,
      xavPolBsxDump("xfn_bsxn1a", "xfn_bsxn1b", null, [[139n, 10n, 7n], [76n, "ne", 10n, 11n]], 10n),
      "xfn_bsxn1a@6: function xfn_bsxn1b reads r10 as its closure environment"
    ],
    [
      "bsx-neg-src-is-dst",
      true,
      xavPolBsxDump("xfn_bsxn2a", "xfn_bsxn2b", null, [[139n, 10n, 10n], [76n, "e", 10n, 11n]], 10n),
      "xfn_bsxn2a@6: function xfn_bsxn2b reads r10 as its closure environment"
    ],
    [
      "bsx-neg-cmove-src-is-dst",
      true,
      xavPolBsxDump("xfn_bsxn3a", "xfn_bsxn3b", null, [[78n, 10n, 7n], [76n, "e", 10n, 10n]], 10n),
      "xfn_bsxn3a@6: function xfn_bsxn3b reads r10 as its closure environment"
    ],
    [
      "bsx-neg-flags-rewritten-between",
      true,
      xavPolBsxDump("xfn_bsxn4a", "xfn_bsxn4b", null, [[139n, 10n, 7n], [10n, 6n, 0n], [76n, "e", 10n, 11n]], 10n),
      "xfn_bsxn4a@6: function xfn_bsxn4b reads r10 as its closure environment"
    ],
    [
      "bsx-neg-cmove-first",
      true,
      xavPolBsxDump("xfn_bsxn5a", "xfn_bsxn5b", null, [[76n, "e", 10n, 11n], [139n, 10n, 7n]], 10n),
      "xfn_bsxn5a@6: function xfn_bsxn5b reads r10 as its closure environment"
    ],
    [
      "bsx-neg-cmove-other-dst",
      true,
      xavPolBsxDump("xfn_bsxn6a", "xfn_bsxn6b", null, [[78n, 10n, 7n], [76n, "e", 6n, 11n]], 10n),
      "xfn_bsxn6a@6: function xfn_bsxn6b reads r10 as its closure environment"
    ],
    [
      "bsx-neg-cmovne-frame-ptr-passed",
      true,
      xavPolBsxDump("xfn_bsxn7a", "xfn_bsxn7b", [[1n, 6n, 5n]], [[139n, 6n, 7n], [76n, "ne", 6n, 11n]], 6n),
      "xfn_bsxn7a@7: frame pointer passed in rsi to xfn_bsxn7b"
    ],
    [
      "bsx-neg-src-reads-frame-ptr",
      true,
      xavPolBsxDump("xfn_bsxn8a", "xfn_bsxn8b", [[1n, 6n, 5n]], [[139n, 0n, 6n], [76n, "e", 0n, 11n]], 0n),
      "xfn_bsxn8a@7: frame pointer passed in rsi to xfn_bsxn8b"
    ],
    [
      "bsx-neg-cmove-src-reads-frame-ptr",
      true,
      xavPolBsxDump("xfn_bsxn9a", "xfn_bsxn9b", [[1n, 6n, 5n]], [[78n, 0n, 7n], [76n, "e", 0n, 6n]], 0n),
      "xfn_bsxn9a@7: frame pointer passed in rsi to xfn_bsxn9b"
    ]
  ];
}

/**
 * Caller passing a dead rcx, clobbered by its call to the TC-reading (so not IPRA-clean) `xfn_tsv_clob`, to callee
 * `cb`, whose body `insts` runs inside a `push rbp; mov rbp, rsp; push 0; sub rsp, 24` frame after it parks rcx in
 * [rbp-16]; `xfn_tsv_leaf` reads no argument.
 */
// local
/** @param {string} ca @param {string} cb @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavPolTsvPair(ca, cb, insts) {
  return xavPolFnsDump([
    [
      ca,
      0n,
      80n,
      true,
      [
        [0n, ca],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 8n],
        [4n, 7n, 7n],
        [9n, "xfn_tsv_clob"],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [4n, 2n, 7n],
        [9n, cb],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    ],
    [
      cb,
      0n,
      80n,
      true,
      append(
        [[0n, cb], [18n, 5n], [1n, 5n, 4n], [20n, 0n], [12n, 4n, 24n], [3n, 5n, -16n, 1n]],
        append(insts, [[4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]])
      )
    ],
    ["xfn_tsv_clob", 0n, 80n, true, [[0n, "xfn_tsv_clob"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]],
    ["xfn_tsv_leaf", 0n, 80n, true, [[0n, "xfn_tsv_leaf"], [4n, 0n, 7n], [21n]]]
  ]);
}

/**
 * Positive temporary-save regressions (xav-amir-tsv-save-p): a spill of a caller-saved register whose every reload
 * leaves it dead reads no argument, so a caller may pass that register dead, clobbered, or holding a frame pointer.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosTsvCases() {
  return [
    [
      "tsv-pos-park-around-temp",
      true,
      xavPolTsvPair("xfn_tsvp1a", "xfn_tsvp1b", [[1n, 1n, 7n], [37n, 1n, 7n], [3n, 5n, -24n, 1n], [2n, 1n, 5n, -16n]])
    ],
    [
      "tsv-pos-guarded-loop-preheader",
      true,
      xavPolFnsDump([
        [
          "xfn_tsvp2a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_tsvp2a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [4n, 7n, 7n],
            [9n, "xfn_tsv_clob"],
            [4n, 7n, 7n],
            [4n, 6n, 8n],
            [4n, 2n, 16n],
            [1n, 4n, 5n],
            [19n, 5n],
            [7n, "xfn_tsvp2b"]
          ]
        ],
        ["xfn_tsv_clob", 0n, 80n, true, [[0n, "xfn_tsv_clob"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]],
        [
          "xfn_tsvp2b",
          1n,
          80n,
          null,
          [
            [0n, "xfn_tsvp2b"],
            [70n, 11n, 504n],
            [22n, 4n, 11n],
            [5n, "be", "rt_sb_stack_err"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1n],
            [12n, 4n, 40n],
            [3n, 5n, -16n, 7n],
            [3n, 5n, -48n, 1n],
            [1n, 1n, 6n],
            [37n, 1n, 6n],
            [3n, 5n, -40n, 1n],
            [2n, 1n, 5n, -48n],
            [4n, 2n, 16n],
            [7n, 9201n],
            [0n, 9200n],
            [2n, 1n, 5n, -40n],
            [11n, 1n, 8n],
            [3n, 5n, -40n, 1n],
            [11n, 2n, -8n],
            [0n, 9201n],
            [10n, 2n, 8n],
            [5n, "g", 9200n],
            [4n, 7n, 7n],
            [4n, 6n, 7n],
            [9n, "rt_b_cons"],
            [2n, 0n, 5n, -16n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ])
    ],
    [
      "tsv-pos-post-save-sub-rsp",
      true,
      xavPolFnsDump([
        [
          "xfn_isrn4a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_isrn4a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [1n, 2n, 4n],
            [9n, "xfn_isrn4b"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_isrn4b",
          0n,
          80n,
          true,
          [
            [0n, "xfn_isrn4b"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 16n],
            [3n, 5n, -16n, 2n],
            [12n, 4n, 8n],
            [4n, 0n, 7n],
            [2n, 2n, 5n, -16n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ])
    ],
    ["nhr-pos-calls-guarded-framed-nhr", null, xavPolNhrGuardPair("xfn_nhrgp", null, null)],
    ["nhr-pos-calls-shrink-wrapped-nhr", null, xavPolNhrShrinkPair("xfn_nhrsp", [[22n, 6n, 2n]])],
    ["nhr-pos-guard-not-before-frame", null, xavPolNhrGuardPair("xfn_nhrgp2", [[4n, 0n, 7n]], null)],
    [
      "nhr-pos-shrink-prefix-moves-rsp",
      null,
      xavPolNhrShrinkPair("xfn_nhrsp2", [[12n, 4n, 8n], [11n, 4n, 8n], [22n, 6n, 2n]])
    ]
  ];
}

/**
 * Framed no-heap-regs caller borrowing r12 across a call to a callee that runs `pre`, then `jge` to a frameless
 * return, then the sunk stack guard and the frame of xav-pol-nhr-guard-pair's callee.
 */
// local
/** @param {string} nm @param {readonly unknown[]} pre @returns {readonly unknown[]} */
function xavPolNhrShrinkPair(nm, pre) {
  const ca = (nm + "_a");
  const cb = (nm + "_b");
  return xavPolFnsDump([
    [
      ca,
      0n,
      80n,
      true,
      [
        [0n, ca],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1515870752n],
        [12n, 4n, 24n],
        [3n, 5n, -16n, 12n],
        [4n, 12n, 40n],
        [4n, 7n, 8n],
        [4n, 6n, 16n],
        [9n, cb],
        [23n, 0n, 12n],
        [2n, 12n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    ],
    [
      cb,
      0n,
      80n,
      null,
      append(
        cons([0n, cb], pre),
        [
          [5n, "ge", 9400n],
          [70n, 11n, 504n],
          [22n, 4n, 11n],
          [5n, "be", "rt_sb_stack_err"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1515870752n],
          [12n, 4n, 24n],
          [3n, 5n, -16n, 12n],
          [22n, 7n, 6n],
          [140n, "l", 12n],
          [141n, 12n],
          [4n, 0n, 7n],
          [2n, 12n, 5n, -16n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n],
          [0n, 9400n],
          [4n, 0n, 7n],
          [21n]
        ]
      )
    ]
  ]);
}

/**
 * Framed no-heap-regs caller borrowing r12 across a call to a guarded framed no-heap-regs callee that parks r12 in
 * [rbp-16] (header 0x5A5A5A20) and computes `rdi < rsi` into r12; the instructions `pre` go between the guard and the
 * frame push, and `nozx` replaces the zero-extension with a full read of r12.
 */
// local
/** @param {string} nm @param {readonly unknown[]} pre @param {boolean} nozx @returns {readonly unknown[]} */
function xavPolNhrGuardPair(nm, pre, nozx) {
  const ca = (nm + "_a");
  const cb = (nm + "_b");
  return xavPolFnsDump([
    [
      ca,
      0n,
      80n,
      true,
      [
        [0n, ca],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1515870752n],
        [12n, 4n, 24n],
        [3n, 5n, -16n, 12n],
        [4n, 12n, 40n],
        [4n, 7n, 8n],
        [4n, 6n, 16n],
        [9n, cb],
        [23n, 0n, 12n],
        [2n, 12n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    ],
    [
      cb,
      0n,
      80n,
      null,
      append(
        [[0n, cb], [70n, 11n, 504n], [22n, 4n, 11n], [5n, "be", "rt_sb_stack_err"]],
        append(
          pre,
          [
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 1515870752n],
            [12n, 4n, 24n],
            [3n, 5n, -16n, 12n],
            [22n, 7n, 6n],
            [140n, "l", 12n],
            (al_truthy(nozx) ? [1n, 0n, 12n] : [141n, 12n]),
            [4n, 0n, 7n],
            [2n, 12n, 5n, -16n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        )
      )
    ]
  ]);
}

/**
 * Negative temporary-save regressions: each lets the parked rcx reach a use or the slot reach another reader, so the
 * spill reads rcx and the caller's clobbered rcx is rejected; plus guarded no-heap-regs prologue bypasses.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegTsvCases() {
  const want = "call-clobbered register passed in rcx to xfn_tsvn";
  return [
    [
      "tsv-neg-reload-read",
      null,
      xavPolTsvPair("xfn_tsvn1a", "xfn_tsvn1b", [[4n, 1n, 7n], [2n, 1n, 5n, -16n], [1n, 0n, 1n]]),
      (want + "1b")
    ],
    [
      "tsv-neg-slot-other-reg",
      null,
      xavPolTsvPair("xfn_tsvn2a", "xfn_tsvn2b", [[4n, 1n, 7n], [2n, 1n, 5n, -16n], [2n, 0n, 5n, -16n]]),
      (want + "2b")
    ],
    [
      "tsv-neg-slot-lea-escape",
      null,
      xavPolTsvPair("xfn_tsvn3a", "xfn_tsvn3b", [[4n, 1n, 7n], [2n, 1n, 5n, -16n], [14n, 6n, 5n, -16n], [4n, 6n, 7n]]),
      (want + "3b")
    ],
    [
      "tsv-neg-pop-in-body",
      null,
      xavPolTsvPair("xfn_tsvn4a", "xfn_tsvn4b", [[4n, 1n, 7n], [18n, 2n], [19n, 2n], [2n, 1n, 5n, -16n]]),
      (want + "4b")
    ],
    [
      "tsv-neg-rsp-based-load",
      null,
      xavPolTsvPair("xfn_tsvn5a", "xfn_tsvn5b", [[4n, 1n, 7n], [3n, 4n, 0n, 7n], [2n, 6n, 4n, 0n], [2n, 1n, 5n, -16n]]),
      (want + "5b")
    ],
    [
      "tsv-neg-mv-count-reads-rcx",
      null,
      xavPolTsvPair("xfn_tsvn6a", "xfn_tsvn6b", [[4n, 1n, 7n], [2n, 1n, 5n, -16n], [150n, 216n, 3n]]),
      (want + "6b")
    ],
    [
      "tsv-neg-user-call-after-reload",
      null,
      xavPolTsvPair("xfn_tsvn7a", "xfn_tsvn7b", [[4n, 1n, 7n], [2n, 1n, 5n, -16n], [9n, "xfn_tsv_leaf"]]),
      (want + "7b")
    ],
    [
      "tsv-neg-loop-reads-after-reload",
      null,
      xavPolTsvPair("xfn_tsvn8a", "xfn_tsvn8b", [
        [4n, 1n, 7n],
        [2n, 1n, 5n, -16n],
        [4n, 2n, 0n],
        [7n, 9301n],
        [0n, 9300n],
        [1n, 0n, 1n],
        [11n, 2n, 8n],
        [0n, 9301n],
        [10n, 2n, 24n],
        [5n, "l", 9300n]
      ]),
      (want + "8b")
    ],
    [
      "tsv-neg-second-store",
      null,
      xavPolTsvPair("xfn_tsvn9a", "xfn_tsvn9b", [[4n, 1n, 7n], [2n, 1n, 5n, -16n], [3n, 5n, -16n, 2n]]),
      (want + "9b")
    ],
    [
      "nhr-neg-setcc-without-zext",
      null,
      xavPolNhrGuardPair("xfn_nhrgn2", null, true),
      "xfn_nhrgn2_b@11: R4 violation: read of unsaved/uninitialized heap reg r12"
    ],
    [
      "nhr-neg-shrink-prefix-reads-r12",
      null,
      xavPolNhrShrinkPair("xfn_nhrsn1", [[22n, 6n, 12n]]),
      "xfn_nhrsn1_b@1: R4 violation: read of unsaved/uninitialized heap reg r12"
    ],
    [
      "nhr-neg-guard-pre-reads-r12",
      null,
      xavPolNhrGuardPair("xfn_nhrgn3", [[22n, 6n, 12n]], null),
      "xfn_nhrgn3_b@4: R4 violation: read of unsaved/uninitialized heap reg r12"
    ]
  ];
}

/**
 * Caller passing the thread-context base in rcx to callee `cb`, whose frame (`ngc` declared GC slots, push-i `hdr`,
 * `sub rsp, 40`) parks rcx in `[rbp + off]` and then runs `insts` and `tail` (nil: return nil).
 */
// local
/** @param {string} nm @param {bigint} ngc @param {bigint} hdr @param {bigint} off @param {readonly unknown[]} insts @param {readonly unknown[]} tail_2 @returns {readonly unknown[]} */
function xavPolTsvTcPair(nm, ngc, hdr, off, insts, tail_2) {
  return xavPolTsvTcPro(nm, ngc, [[20n, hdr], [12n, 4n, 40n]], off, insts, tail_2);
}

/** xav-pol-tsv-tc-pair with the callee prologue after `push rbp; mov rbp, rsp` given as `pro`. */
// local
/** @param {string} nm @param {bigint} ngc @param {readonly unknown[]} pro @param {bigint} off @param {readonly unknown[]} insts @param {readonly unknown[]} tail_2 @returns {readonly unknown[]} */
function xavPolTsvTcPro(nm, ngc, pro, off, insts, tail_2) {
  const ca = (nm + "a");
  const cb = (nm + "b");
  return xavPolFnsDump([
    [
      ca,
      0n,
      80n,
      true,
      [
        [0n, ca],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 8n],
        [70n, 1n, 0n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [4n, 2n, 7n],
        [9n, cb],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    ],
    [
      cb,
      ngc,
      80n,
      true,
      append(
        append([[0n, cb], [18n, 5n], [1n, 5n, 4n]], pro),
        cons(
          [3n, 5n, off, 1n],
          append(insts, ((tail_2 === null) ? [[4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]] : tail_2))
        )
      )
    ]
  ]);
}

/**
 * Caller passing its frame pointer in r10 to callee `cb`, which parks r10 in [rbp-16], reloads it and tail-calls
 * itself through rt_tail_guard (guard code 1) with the reloaded r10 as the closure environment.
 */
// local
/** @param {string} nm @returns {readonly unknown[]} */
function xavPolTsvTgPair(nm) {
  const ca = (nm + "a");
  const cb = (nm + "b");
  return xavPolFnsDump([
    [
      ca,
      0n,
      80n,
      true,
      [
        [0n, ca],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 8n],
        [1n, 10n, 4n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [4n, 2n, 7n],
        [9n, cb],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    ],
    [
      cb,
      0n,
      80n,
      true,
      [
        [0n, cb],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 8n],
        [3n, 5n, -16n, 10n],
        [4n, 10n, 7n],
        [2n, 10n, 5n, -16n],
        [15n, 11n, cb],
        [4n, 0n, 1n],
        [1n, 4n, 5n],
        [19n, 5n],
        [7n, "rt_tail_guard"]
      ]
    ]
  ]);
}

/**
 * Positive temporary-save bounds: a park in the first frame word below the GC slots a collection scans, across that
 * collection, and a multi-value return whose count store follows a rewrite of the parked register.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosTsvR2Cases() {
  return [
    [
      "tsv-pos-slot-below-gc-window",
      true,
      xavPolTsvTcPair("xfn_tsvq1", 1n, 1n, -24n, [[142n, 5n, -16n, 7n], [4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"], [2n, 1n, 5n, -24n]], null)
    ],
    [
      "tsv-pos-mv-count-after-rewrite",
      true,
      xavPolTsvTcPair("xfn_tsvq2", 0n, 0n, -16n, [[4n, 1n, 7n], [2n, 1n, 5n, -16n], [4n, 1n, 7n], [4n, 2n, 7n], [150n, 216n, 3n]], null)
    ],
    [
      "tsv-pos-nil-init-push-no-header",
      true,
      xavPolTsvTcPro("xfn_tsvq3", 1n, [[20n, 1n], [20n, 7n], [12n, 4n, 24n]], -24n, [[4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"], [2n, 1n, 5n, -24n]], null)
    ]
  ];
}

/**
 * Negative temporary-save regressions found by the R131 review, each passing before the fix: a park in a GC root slot
 * across a collection (reloaded, never reloaded, or covered by a later running-count store), a park with no reload, a
 * reload a multi-value `ret` or rt_unwind_return delivers to the caller, and an r10 park rt_tail_guard forwards.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegTsvR2Cases() {
  const want = "thread-context pointer passed in rcx to xfn_tsvg";
  return [
    [
      "tsv-neg-gc-root-slot",
      null,
      xavPolTsvTcPair("xfn_tsvg1", 1n, 1n, -16n, [[4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"], [2n, 1n, 5n, -16n]], null),
      ("xfn_tsvg1a@9: " + want + "1b")
    ],
    [
      "tsv-neg-gc-root-slot-no-reload",
      null,
      xavPolTsvTcPair("xfn_tsvg2", 1n, 1n, -16n, [[4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"]], null),
      ("xfn_tsvg2a@9: " + want + "2b")
    ],
    [
      "tsv-neg-running-count-window",
      null,
      xavPolTsvTcPair("xfn_tsvg3", 1n, 0n, -32n, [
        [142n, 5n, -16n, 7n],
        [142n, 5n, -24n, 7n],
        [142n, 5n, -8n, 3n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [9n, "rt_b_cons"],
        [2n, 1n, 5n, -32n]
      ], null),
      ("xfn_tsvg3a@9: " + want + "3b")
    ],
    [
      "tsv-neg-no-reload",
      null,
      xavPolTsvTcPair("xfn_tsvg4", 0n, 0n, -16n, [[4n, 1n, 7n]], null),
      ("xfn_tsvg4a@9: " + want + "4b")
    ],
    [
      "tsv-neg-mv-ret-after-reload",
      null,
      xavPolTsvTcPair("xfn_tsvg5", 0n, 0n, -16n, [[4n, 1n, 7n], [4n, 2n, 7n], [150n, 216n, 3n], [2n, 1n, 5n, -16n]], null),
      ("xfn_tsvg5a@9: " + want + "5b")
    ],
    [
      "tsv-neg-mv-unwind-return",
      null,
      xavPolTsvTcPair("xfn_tsvg6", 0n, 0n, -16n, [[4n, 1n, 7n], [4n, 2n, 7n], [150n, 216n, 3n], [2n, 1n, 5n, -16n], [4n, 7n, 7n]], [[1n, 4n, 5n], [19n, 5n], [7n, "rt_unwind_return"]]),
      ("xfn_tsvg6a@9: " + want + "6b")
    ],
    [
      "tsv-neg-late-header-window",
      null,
      xavPolTsvTcPro("xfn_tsvg8", 0n, [[4n, 0n, 0n], [20n, 3n], [12n, 4n, 40n]], -32n, [
        [142n, 5n, -16n, 7n],
        [142n, 5n, -24n, 7n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [9n, "rt_b_cons"],
        [2n, 1n, 5n, -32n]
      ], null),
      ("xfn_tsvg8a@9: " + want + "8b")
    ],
    [
      "tsv-neg-tail-guard-r10",
      null,
      xavPolTsvTgPair("xfn_tsvg7"),
      "xfn_tsvg7a@9: function xfn_tsvg7b reads r10 as its closure environment but is entered with an r10 that is not a guarded closure"
    ]
  ];
}

/**
 * Caller passing the thread-context base in `reg` to callee `cb`, whose `push 0; sub rsp, 40` frame parks `reg` in
 * [rbp-16] and then runs `insts` and `tail` (nil: return nil).
 */
// local
/** @param {string} nm @param {bigint} reg @param {readonly unknown[]} insts @param {readonly unknown[]} tail_2 @returns {readonly unknown[]} */
function xavPolTsvTcrPair(nm, reg, insts, tail_2) {
  const ca = (nm + "a");
  const cb = (nm + "b");
  return xavPolFnsDump([
    [
      ca,
      0n,
      80n,
      true,
      [
        [0n, ca],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 8n],
        [70n, reg, 0n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [4n, 2n, 7n],
        [9n, cb],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    ],
    [
      cb,
      0n,
      80n,
      true,
      append(
        [[0n, cb], [18n, 5n], [1n, 5n, 4n], [20n, 0n], [12n, 4n, 40n], [3n, 5n, -16n, reg]],
        append(insts, ((tail_2 === null) ? [[4n, 0n, 7n], [1n, 4n, 5n], [19n, 5n], [21n]] : tail_2))
      )
    ]
  ]);
}

/**
 * The R174 end-to-end launder: caller `a` calls 2-value callee `c` (count 2, marker = a's rsp), passes the TC base in
 * rcx to `b`, which parks rcx, raises the count to 3 through `[tcb+216]` and reloads rcx, then reads rcx through the
 * standard multi-value clamp (`cmp r11, 2; cmovle rcx, r9`) and returns it as a value.
 */
// local
/** @param {string} nm @returns {readonly unknown[]} */
function xavPolTsvLaunder(nm) {
  const ca = (nm + "a");
  const cb = (nm + "b");
  const cc = (nm + "c");
  return xavPolFnsDump([
    [
      ca,
      0n,
      80n,
      true,
      [
        [0n, ca],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 8n],
        [9n, cc],
        [70n, 1n, 0n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [4n, 2n, 7n],
        [9n, cb],
        [4n, 0n, 7n],
        [70n, 10n, 224n],
        [22n, 10n, 4n],
        [5n, "ne", 9600n],
        [70n, 11n, 216n],
        [4n, 9n, 7n],
        [10n, 11n, 2n],
        [76n, "le", 1n, 9n],
        [1n, 0n, 1n],
        [0n, 9600n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    ],
    [
      cc,
      0n,
      80n,
      true,
      [
        [0n, cc],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 8n],
        [4n, 0n, 7n],
        [4n, 2n, 7n],
        [4n, 11n, 2n],
        [71n, 216n, 11n],
        [14n, 11n, 5n, 16n],
        [71n, 224n, 11n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    ],
    [
      cb,
      0n,
      80n,
      true,
      [
        [0n, cb],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 40n],
        [3n, 5n, -16n, 1n],
        [70n, 9n, 0n],
        [142n, 9n, 216n, 3n],
        [2n, 1n, 5n, -16n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]
    ]
  ]);
}

/**
 * Negative temporary-save regressions found by the R174 review, each passing before the fix: a multi-value count or
 * marker store through the TC base gs:[0] (immediate, register, XMM, offset-folded base or a base copy; before or after
 * the reload; rcx or r8) or at an unaligned direct gs:[220], the end-to-end launder through a stale multi-value
 * marker, and a reload that reads the caller's frame after the epilogue (directly or through a local jump) or on a path
 * that skips the frame setup.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegTsvR3Cases() {
  const want = "thread-context pointer passed in rcx to xfn_tsvh";
  return [
    [
      "tsv-neg-tcb-count-before-reload",
      null,
      xavPolTsvTcrPair("xfn_tsvh1", 1n, [[70n, 9n, 0n], [142n, 9n, 216n, 3n], [2n, 1n, 5n, -16n]], null),
      (want + "1b")
    ],
    [
      "tsv-neg-tcb-count-after-reload",
      null,
      xavPolTsvTcrPair("xfn_tsvh2", 1n, [[2n, 1n, 5n, -16n], [70n, 9n, 0n], [142n, 9n, 216n, 3n]], null),
      (want + "2b")
    ],
    [
      "tsv-neg-tcb-count-before-rt-tail",
      null,
      xavPolTsvTcrPair("xfn_tsvh12", 1n, [[2n, 1n, 5n, -16n], [70n, 9n, 0n], [142n, 9n, 216n, 3n], [4n, 7n, 7n], [4n, 6n, 7n]], [[1n, 4n, 5n], [19n, 5n], [7n, "rt_b_cons"]]),
      (want + "12b")
    ],
    [
      "tsv-neg-tcb-count-reg-store",
      null,
      xavPolTsvTcrPair("xfn_tsvh3", 1n, [[70n, 9n, 0n], [4n, 11n, 3n], [3n, 9n, 216n, 11n], [2n, 1n, 5n, -16n]], null),
      (want + "3b")
    ],
    [
      "tsv-neg-tcb-count-xmm-store",
      null,
      xavPolTsvTcrPair("xfn_tsvh4", 1n, [[70n, 9n, 0n], [96n, 9n, 216n, 0n], [2n, 1n, 5n, -16n]], null),
      (want + "4b")
    ],
    [
      "tsv-neg-tcb-offset-folded-store",
      null,
      xavPolTsvTcrPair("xfn_tsvh5", 1n, [[70n, 9n, 0n], [11n, 9n, 216n], [142n, 9n, 0n, 3n], [2n, 1n, 5n, -16n]], null),
      (want + "5b")
    ],
    [
      "tsv-neg-tcb-r8-marker-via-copy",
      null,
      xavPolTsvTcrPair("xfn_tsvh6", 8n, [[2n, 8n, 5n, -16n], [70n, 9n, 0n], [1n, 10n, 9n], [142n, 10n, 224n, 0n]], null),
      "xfn_tsvh6a@9: thread-context pointer passed in r8 to xfn_tsvh6b"
    ],
    [
      "tsv-neg-tcb-launder-e2e",
      null,
      xavPolTsvLaunder("xfn_tsvh7"),
      "xfn_tsvh7a@10: thread-context pointer passed in rcx to xfn_tsvh7b"
    ],
    [
      "tsv-neg-gs-unaligned-count",
      null,
      xavPolTsvTcrPair("xfn_tsvh8", 1n, [[2n, 1n, 5n, -16n], [4n, 11n, 1n], [71n, 220n, 11n]], null),
      (want + "8b")
    ],
    [
      "tsv-neg-post-epilogue-reload",
      null,
      xavPolTsvTcrPair("xfn_tsvh9", 1n, [[4n, 1n, 7n]], [[1n, 4n, 5n], [19n, 5n], [2n, 1n, 5n, -16n], [4n, 0n, 7n], [21n]]),
      (want + "9b")
    ],
    [
      "tsv-neg-epilogue-local-jump",
      null,
      xavPolTsvTcrPair("xfn_tsvh10", 1n, [[4n, 1n, 7n]], [[1n, 4n, 5n], [19n, 5n], [7n, 9601n], [0n, 9601n], [2n, 1n, 5n, -16n], [4n, 0n, 7n], [21n]]),
      (want + "10b")
    ],
    [
      "tsv-neg-unframed-path-reload",
      null,
      xavPolFnsDump([
        [
          "xfn_tsvh11a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_tsvh11a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [70n, 1n, 0n],
            [4n, 7n, 7n],
            [4n, 6n, 7n],
            [4n, 2n, 7n],
            [9n, "xfn_tsvh11b"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ],
        [
          "xfn_tsvh11b",
          0n,
          80n,
          true,
          [
            [0n, "xfn_tsvh11b"],
            [28n, 7n, 7n],
            [5n, "e", 9602n],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 40n],
            [3n, 5n, -16n, 1n],
            [4n, 1n, 7n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n],
            [0n, 9602n],
            [2n, 1n, 5n, -16n],
            [4n, 1n, 7n],
            [4n, 0n, 7n],
            [21n]
          ]
        ]
      ]),
      (want + "11b")
    ]
  ];
}

/**
 * Positive R174 temporary-save bounds: a function that loads the TC base keeps the exemption when the parked register
 * is rewritten before every exit, and an epilogue may end in a runtime tail transfer that ignores the register.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosTsvR3Cases() {
  return [
    [
      "tsv-pos-tcb-load-reg-rewritten",
      true,
      xavPolTsvTcrPair("xfn_tsvq4", 1n, [[70n, 9n, 0n], [2n, 1n, 5n, -16n], [4n, 1n, 7n]], null)
    ],
    [
      "tsv-pos-epilogue-rt-tail",
      true,
      xavPolTsvTcrPair("xfn_tsvq5", 1n, [[2n, 1n, 5n, -16n], [4n, 7n, 7n], [4n, 6n, 7n]], [[1n, 4n, 5n], [19n, 5n], [7n, "rt_b_cons"]])
    ]
  ];
}

/** Every positive temporary-save fixture group: the R131 shapes, the R154 bounds and the R174 bounds. */
// local
/** @returns {readonly unknown[]} */
function xavPolPosTsvAll() {
  return append(xavPolPosTsvCases(), append(xavPolPosTsvR2Cases(), xavPolPosTsvR3Cases()));
}

/** Every negative temporary-save fixture group: the R131 shapes, the R154 bypasses and the R174 bypasses. */
// local
/** @returns {readonly unknown[]} */
function xavPolNegTsvAll() {
  return append(xavPolNegTsvCases(), append(xavPolNegTsvR2Cases(), xavPolNegTsvR3Cases()));
}

/**
 * Framed GC-capable fixture of the frame-link cases: `push rbp; mov rbp, rsp; push-i 1; push-i nil` (one counted GC slot,
 * rsp = -24, `body` from index 5), then a `rt_b_cons` safepoint and the epilogue.
 */
// local
/** @param {string} fname @param {readonly unknown[]} body @returns {readonly unknown[]} */
function xavPolLinkGcDump(fname, body) {
  return xavPolDump(fname, 1n, append(
    [[0n, fname], [18n, 5n], [1n, 5n, 4n], [20n, 1n], [20n, 7n]],
    append(body, [[4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"], [1n, 4n, 5n], [19n, 5n], [21n]])
  ));
}

/**
 * Frame-link taint, first half: a load that may read the saved rbp (through rbp, its rsp alias, any width, partial or
 * misaligned), a SIB frame base or index, or a caller-frame word through XMM is a frame address of unknown offset, so the
 * store through it into the caller's frame (its return address included) is refused, and its XMM load is refused outright.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegLinkCasesA() {
  const st = "store through frame-derived address of unknown offset";
  const xm = "saved frame link escapes into an XMM register";
  return [
    [
      "link-neg-saved-rbp-store-retaddr",
      true,
      xavPolLinkGcDump("xfn_lnk01", [[2n, 9n, 5n, 0n], [4n, 0n, 4096n], [3n, 9n, 8n, 0n]]),
      ("xfn_lnk01@7: " + st)
    ],
    [
      "link-neg-saved-rbp-store-caller-slot",
      true,
      xavPolLinkGcDump("xfn_lnk02", [[2n, 9n, 5n, 0n], [3n, 9n, -16n, 7n]]),
      ("xfn_lnk02@6: " + st)
    ],
    [
      "link-neg-saved-rbp-rsp-alias",
      true,
      xavPolLinkGcDump("xfn_lnk03", [[12n, 4n, 16n], [2n, 9n, 4n, 32n], [3n, 9n, 8n, 7n], [11n, 4n, 16n]]),
      ("xfn_lnk03@7: " + st)
    ],
    [
      "link-neg-saved-rbp-partial-halves",
      true,
      xavPolLinkGcDump("xfn_lnk04", [[135n, 9n, 5n, 0n], [135n, 10n, 5n, 4n], [34n, 10n, 32n], [25n, 10n, 9n], [3n, 10n, 8n, 7n]]),
      ("xfn_lnk04@9: " + st)
    ],
    [
      "link-neg-saved-rbp-movzx8",
      true,
      xavPolLinkGcDump("xfn_lnk05", [[38n, 9n, 5n, 0n], [3n, 9n, 8n, 7n]]),
      ("xfn_lnk05@6: " + st)
    ],
    [
      "link-neg-saved-rbp-movsx16",
      true,
      xavPolLinkGcDump("xfn_lnk06", [[143n, 9n, 5n, 0n], [3n, 9n, 8n, 7n]]),
      ("xfn_lnk06@6: " + st)
    ],
    [
      "link-neg-saved-rbp-misaligned",
      true,
      xavPolLinkGcDump("xfn_lnk07", [[2n, 9n, 5n, -4n], [3n, 9n, 8n, 7n]]),
      ("xfn_lnk07@6: " + st)
    ],
    [
      "link-neg-sib-frame-base",
      true,
      xavPolLinkGcDump("xfn_lnk08", [[4n, 10n, 0n], [44n, 9n, 5n, 10n], [3n, 9n, 8n, 7n]]),
      ("xfn_lnk08@7: " + st)
    ],
    [
      "link-neg-sib-frame-index",
      true,
      xavPolLinkGcDump("xfn_lnk09", [[14n, 11n, 5n, 0n], [4n, 10n, 0n], [44n, 9n, 10n, 11n], [3n, 9n, 8n, 7n]]),
      ("xfn_lnk09@8: " + st)
    ],
    [
      "link-neg-sib32-frame-base",
      true,
      xavPolLinkGcDump("xfn_lnk10", [[4n, 10n, 0n], [42n, 9n, 5n, 10n], [3n, 9n, 8n, 7n]]),
      ("xfn_lnk10@7: " + st)
    ],
    [
      "link-neg-xmm-saved-rbp",
      true,
      xavPolLinkGcDump("xfn_lnk11", [[95n, 0n, 5n, 0n], [80n, 9n, 0n], [3n, 9n, 8n, 7n]]),
      ("xfn_lnk11@5: " + xm)
    ],
    [
      "link-neg-ymm-span-saved-rbp",
      true,
      xavPolLinkGcDump("xfn_lnk12", [[106n, 0n, 5n, -8n]]),
      ("xfn_lnk12@5: " + xm)
    ],
    [
      "link-neg-xmm16-retaddr-caller-word",
      true,
      xavPolLinkGcDump("xfn_lnk13", [[97n, 0n, 5n, 8n]]),
      ("xfn_lnk13@5: " + xm)
    ],
    [
      "link-neg-xmm-caller-word",
      true,
      xavPolLinkGcDump("xfn_lnk14", [[95n, 0n, 5n, 16n]]),
      ("xfn_lnk14@5: " + xm)
    ]
  ];
}

/**
 * Frame-link taint, second half: caller-frame words read by an unframed function (through rsp or the caller's rbp,
 * directly or through a copy) or deep in the frame, two-hop, copy, lea and cmov chains stay frame addresses of unknown
 * offset, and the loaded link can be neither stored (xchg), returned, passed, pushed, moved into an XMM register nor used
 * by rep movs. The unframed cases tail-call rt_b_cons, so none is a no-heap-regs leaf with stack-read rules of its own.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegLinkCasesB() {
  const st = "store through frame-derived address of unknown offset";
  return [
    [
      "link-neg-unframed-caller-word",
      true,
      xavPolDump("xfn_lnk15", 0n, [
        [0n, "xfn_lnk15"],
        [2n, 9n, 4n, 8n],
        [3n, 9n, 8n, 7n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [7n, "rt_b_cons"]
      ]),
      ("xfn_lnk15@2: " + st)
    ],
    [
      "link-neg-unframed-caller-rbp",
      true,
      xavPolDump("xfn_lnk16", 0n, [
        [0n, "xfn_lnk16"],
        [2n, 9n, 5n, 0n],
        [3n, 9n, 8n, 7n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [7n, "rt_b_cons"]
      ]),
      ("xfn_lnk16@2: " + st)
    ],
    [
      "link-neg-unframed-rbp-copy",
      true,
      xavPolDump("xfn_lnk17", 0n, [
        [0n, "xfn_lnk17"],
        [1n, 9n, 5n],
        [2n, 10n, 9n, 16n],
        [3n, 10n, 0n, 7n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [7n, "rt_b_cons"]
      ]),
      ("xfn_lnk17@3: " + st)
    ],
    [
      "link-neg-caller-frame-deep",
      true,
      xavPolLinkGcDump("xfn_lnk18", [[2n, 9n, 5n, 64n], [3n, 9n, 0n, 7n]]),
      ("xfn_lnk18@6: " + st)
    ],
    [
      "link-neg-two-hop",
      true,
      xavPolLinkGcDump("xfn_lnk19", [[2n, 9n, 5n, 0n], [2n, 10n, 9n, 0n], [3n, 10n, 8n, 7n]]),
      ("xfn_lnk19@7: " + st)
    ],
    [
      "link-neg-copy-add",
      true,
      xavPolLinkGcDump("xfn_lnk20", [[2n, 9n, 5n, 0n], [1n, 10n, 9n], [11n, 10n, 8n], [3n, 10n, 0n, 7n]]),
      ("xfn_lnk20@8: " + st)
    ],
    [
      "link-neg-lea-copy",
      true,
      xavPolLinkGcDump("xfn_lnk21", [[14n, 11n, 5n, 8n], [2n, 9n, 11n, -8n], [3n, 9n, 8n, 7n]]),
      ("xfn_lnk21@7: " + st)
    ],
    [
      "link-neg-cmov-join",
      true,
      xavPolLinkGcDump("xfn_lnk22", [[2n, 9n, 5n, 0n], [4n, 10n, 0n], [76n, "e", 10n, 9n], [3n, 10n, 8n, 7n]]),
      ("xfn_lnk22@8: " + st)
    ],
    [
      "link-neg-xchg-escape",
      true,
      xavPolLinkGcDump("xfn_lnk23", [[2n, 9n, 5n, 0n], [2n, 10n, 7n, 0n], [73n, 7n, 0n, 9n]]),
      "xfn_lnk23@7: frame-derived address escapes through a memory store"
    ],
    [
      "link-neg-return-saved-rbp",
      true,
      xavPolDump("xfn_lnk24", 1n, [
        [0n, "xfn_lnk24"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [20n, 7n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [9n, "rt_b_cons"],
        [2n, 0n, 5n, 0n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "xfn_lnk24@11: frame pointer passed in rax to <return>"
    ],
    [
      "link-neg-arg-saved-rbp",
      true,
      xavPolLinkGcDump("xfn_lnk25", [[2n, 7n, 5n, 0n], [4n, 6n, 7n], [9n, "rt_b_cons"]]),
      "xfn_lnk25@7: frame pointer passed in rdi to rt_b_cons"
    ],
    [
      "link-neg-push-saved-rbp",
      true,
      xavPolLinkGcDump("xfn_lnk26", [[2n, 9n, 5n, 0n], [18n, 9n], [19n, 9n]]),
      "xfn_lnk26@6: frame-derived address escapes through push"
    ],
    [
      "link-neg-movq-saved-rbp",
      true,
      xavPolLinkGcDump("xfn_lnk27", [[2n, 9n, 5n, 0n], [79n, 0n, 9n]]),
      "xfn_lnk27@6: frame-derived address escapes into an XMM register"
    ],
    [
      "link-neg-rep-movs-saved-rbp",
      true,
      xavPolLinkGcDump("xfn_lnk28", [[2n, 6n, 5n, 0n], [1n, 7n, 12n], [4n, 1n, 1n], [54n]]),
      "xfn_lnk28@8: rep movs through a frame-derived rsi/rdi"
    ]
  ];
}

/**
 * R2-03 fixture of the frame-link companions (the rbx-saving frame of the R2-03 negatives: push-i 2, push rbx, push-i nil,
 * sub rsp 64; `body` from index 7), then a `rt_b_cons` safepoint (followed by the label 9 for the register-root cases,
 * `reg-p`) and the epilogue reloading rbx.
 */
// local
/** @param {string} fname @param {boolean} regP @param {readonly unknown[]} body @returns {readonly unknown[]} */
function xavPolLinkR2Dump(fname, regP, body) {
  return xavPolDump(fname, 2n, append(
    [[0n, fname], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n]],
    append(
      body,
      append(
        (al_truthy(regP) ? [[9n, "rt_b_cons"], [0n, 9n]] : [[9n, "rt_b_cons"]]),
        [[2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]]
      )
    )
  ));
}

/**
 * R2-03 twins of the 20 address-provenance negatives that the frame-link taint now refuses before their R1 check (the
 * saved rbp, a caller word, a SIB frame load and any load through a frame address of unknown offset are frame links):
 * each repeats its laundering route from a raw frame word that is no link (the return address, own frame bytes or the
 * push-i header), so the R1 slot and register-root rules stay covered.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegLinkAdrCases() {
  const sl = "R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons";
  const rg = "R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons";
  return [
    [
      "link-adr-hdr-mask-frame-bytes",
      true,
      xavPolLinkR2Dump("xfn_lnac28", null, [[2n, 0n, 5n, -17n], [35n, 0n, 8n], [12n, 0n, 8n], [3n, 5n, -24n, 0n]]),
      ("xfn_lnac28@11: " + sl)
    ],
    [
      "link-adr-untag-frame-bytes",
      true,
      xavPolLinkR2Dump("xfn_lnac55", null, [[14n, 11n, 5n, -17n], [2n, 0n, 11n, 0n], [35n, 0n, 8n], [12n, 0n, 8n], [3n, 5n, -24n, 0n]]),
      ("xfn_lnac55@12: " + sl)
    ],
    [
      "link-adr-untag-frame-copy",
      true,
      xavPolLinkR2Dump("xfn_lnac58", null, [
        [1n, 11n, 5n],
        [14n, 11n, 11n, -17n],
        [2n, 0n, 11n, 0n],
        [35n, 0n, 8n],
        [12n, 0n, 8n],
        [3n, 5n, -24n, 0n]
      ]),
      ("xfn_lnac58@13: " + sl)
    ],
    [
      "link-adr-retaddr-header-launder",
      true,
      xavPolLinkR2Dump("xfn_lnac76", null, [
        [2n, 11n, 5n, 8n],
        [14n, 11n, 11n, -1n],
        [2n, 0n, 11n, 0n],
        [35n, 0n, 8n],
        [12n, 0n, 8n],
        [3n, 5n, -24n, 0n]
      ]),
      ("xfn_lnac76@13: " + sl)
    ],
    [
      "link-adr-chain-retaddr",
      true,
      xavPolLinkR2Dump("xfn_lnac105", null, [[1n, 0n, 5n], [1n, 1n, 0n], [2n, 0n, 1n, 8n], [3n, 5n, -24n, 0n]]),
      ("xfn_lnac105@11: " + sl)
    ],
    [
      "link-adr-sib-frame-retaddr-reg",
      true,
      xavPolLinkR2Dump("xfn_lnac81", true, [[4n, 1n, 1n], [44n, 0n, 5n, 1n], [1n, 3n, 0n]]),
      ("xfn_lnac81@10: " + rg)
    ],
    [
      "link-adr-cmov-copy-reg",
      true,
      xavPolLinkR2Dump("xfn_lnac106", true, [[13n, 7n, 7n], [76n, "e", 0n, 5n], [2n, 0n, 0n, 8n], [1n, 3n, 0n]]),
      ("xfn_lnac106@11: " + rg)
    ],
    [
      "link-adr-add-rr-reg",
      true,
      xavPolLinkR2Dump("xfn_lnac107", true, [[1n, 0n, 5n], [23n, 0n, 7n], [2n, 0n, 0n, 0n], [1n, 3n, 0n]]),
      ("xfn_lnac107@11: " + rg)
    ],
    [
      "link-adr-and-raw-reg",
      true,
      xavPolLinkR2Dump("xfn_lnac108", true, [[1n, 0n, 5n], [31n, 0n, -8n], [2n, 0n, 0n, 0n], [1n, 3n, 0n]]),
      ("xfn_lnac108@11: " + rg)
    ],
    [
      "link-adr-lea-sib-reg",
      true,
      xavPolLinkR2Dump("xfn_lnac109", true, [[148n, 0n, 5n, 7n, 3n, 0n], [2n, 0n, 0n, 0n], [1n, 3n, 0n]]),
      ("xfn_lnac109@10: " + rg)
    ],
    [
      "link-adr-sib-fp-idx-reg",
      true,
      xavPolLinkR2Dump("xfn_lnac440", true, [[4n, 1n, 0n], [1n, 2n, 5n], [44n, 0n, 1n, 2n], [1n, 3n, 0n]]),
      ("xfn_lnac440@11: " + rg)
    ],
    [
      "link-adr-unframed-retaddr-launder",
      true,
      xavPolDump("xfn_lnac126", 2n, [
        [0n, "xfn_lnac126"],
        [18n, 5n],
        [2n, 10n, 4n, 8n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [3n, 5n, -24n, 10n],
        [9n, "rt_b_cons"],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      ("xfn_lnac126@9: " + sl)
    ],
    [
      "link-adr-unframed-caller-word-reg",
      true,
      xavPolDump("xfn_lnac135", 2n, [
        [0n, "xfn_lnac135"],
        [2n, 10n, 4n, 8n],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 2n],
        [18n, 3n],
        [20n, 7n],
        [12n, 4n, 64n],
        [1n, 3n, 10n],
        [9n, "rt_b_cons"],
        [0n, 9n],
        [2n, 3n, 5n, -16n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      ("xfn_lnac135@9: " + rg)
    ],
    [
      "link-adr-xmm95-retaddr-andrr",
      true,
      xavPolLinkR2Dump("xfn_lnac698", true, [[95n, 0n, 5n, 8n], [80n, 0n, 0n], [4n, 2n, -8n], [26n, 0n, 2n], [1n, 3n, 0n]]),
      ("xfn_lnac698@12: " + rg)
    ],
    [
      "link-adr-xmm97-header-andrr",
      true,
      xavPolLinkR2Dump("xfn_lnac709", true, [[97n, 0n, 5n, -16n], [80n, 0n, 0n], [4n, 2n, -8n], [26n, 0n, 2n], [1n, 3n, 0n]]),
      ("xfn_lnac709@12: " + rg)
    ],
    [
      "link-adr-xmm114-retaddr-shl3",
      true,
      xavPolLinkR2Dump("xfn_lnac710", true, [[114n, 0n, 5n, 8n], [80n, 0n, 0n], [34n, 0n, 3n], [1n, 3n, 0n]]),
      ("xfn_lnac710@11: " + rg)
    ],
    [
      "link-adr-cvt92-93-retaddr-andri",
      true,
      xavPolLinkR2Dump("xfn_lnac715", true, [[2n, 0n, 5n, 8n], [92n, 1n, 0n], [93n, 0n, 1n], [31n, 0n, -8n], [1n, 3n, 0n]]),
      ("xfn_lnac715@12: " + rg)
    ],
    [
      "link-adr-ymm127-header-span-hi",
      true,
      xavPolLinkR2Dump("xfn_lnac721", true, [
        [127n, 0n, 5n, -32n],
        [112n, 1n, 0n, 1n],
        [80n, 2n, 1n],
        [35n, 2n, 3n],
        [34n, 2n, 3n],
        [1n, 3n, 2n]
      ]),
      ("xfn_lnac721@13: " + rg)
    ],
    [
      "link-adr-ymm106-header-lane3",
      true,
      xavPolLinkR2Dump("xfn_lnac722", true, [
        [106n, 0n, 5n, -32n],
        [112n, 1n, 0n, 1n],
        [153n, 1n, 1n],
        [80n, 2n, 1n],
        [35n, 2n, 3n],
        [34n, 2n, 3n],
        [1n, 3n, 2n]
      ]),
      ("xfn_lnac722@14: " + rg)
    ]
  ];
}

/**
 * Positive twins of the frame-link negatives: the own return address word and push-i header, own slots (GPR and XMM),
 * heap loads (plain and SIB) and a saved rbp only compared with rbp (no store, pass, return or escape) still verify.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosLinkCases() {
  return [
    [
      "link-pos-own-retaddr-load",
      true,
      xavPolLinkGcDump("xfn_lnkp1", [[2n, 9n, 5n, 8n], [10n, 9n, 0n]])
    ],
    [
      "link-pos-own-slot-reload",
      true,
      xavPolLinkGcDump("xfn_lnkp2", [[3n, 5n, -16n, 7n], [2n, 9n, 5n, -16n], [1n, 7n, 9n]])
    ],
    [
      "link-pos-heap-load-store",
      true,
      xavPolLinkGcDump("xfn_lnkp3", [[2n, 9n, 7n, 0n], [3n, 9n, 8n, 7n]])
    ],
    [
      "link-pos-saved-rbp-compare-only",
      true,
      xavPolLinkGcDump("xfn_lnkp4", [[2n, 9n, 5n, 0n], [22n, 9n, 5n], [4n, 9n, 0n]])
    ],
    [
      "link-pos-header-word-load",
      true,
      xavPolLinkGcDump("xfn_lnkp5", [[2n, 9n, 5n, -8n], [10n, 9n, 0n]])
    ],
    [
      "link-pos-unframed-retaddr-load",
      true,
      xavPolDump("xfn_lnkp6", 0n, [[0n, "xfn_lnkp6"], [2n, 9n, 4n, 0n], [10n, 9n, 0n], [4n, 0n, 7n], [21n]])
    ],
    [
      "link-pos-sib-heap-load",
      true,
      xavPolLinkGcDump("xfn_lnkp7", [[4n, 10n, 2n], [44n, 9n, 7n, 10n], [1n, 7n, 9n]])
    ],
    [
      "link-pos-xmm-own-slot",
      true,
      xavPolLinkGcDump("xfn_lnkp8", [[3n, 5n, -16n, 7n], [95n, 0n, 5n, -16n]])
    ]
  ];
}

/**
 * Positive cases for raw-pointer vector software helpers (`rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`,
 * `rt_f16_widen_v`) and exact boxed FMA/FP16 arities (`rt_b_f32_to_f16_bits`, `rt_b_f16_bits_to_f32`).
 */
// local
/** @returns {readonly unknown[]} */
function xavPolPosVscrCases() {
  return [
    [
      "vscr-pos-fma-v2f64",
      true,
      xavPolDump("xfn_vscrp1", 0n, [
        [0n, "xfn_vscrp1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 64n],
        [14n, 7n, 5n, -64n],
        [98n, 7n, 0n, 0n],
        [98n, 7n, 16n, 0n],
        [98n, 7n, 32n, 0n],
        [9n, "rt_fma_soft_v2f64"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "vscr-pos-fma-v4f32",
      true,
      xavPolDump("xfn_vscrp2", 0n, [
        [0n, "xfn_vscrp2"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 64n],
        [14n, 7n, 5n, -64n],
        [98n, 7n, 0n, 0n],
        [98n, 7n, 16n, 0n],
        [98n, 7n, 32n, 0n],
        [9n, "rt_fma_soft_v4f32"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "vscr-pos-f16-narrow",
      true,
      xavPolDump("xfn_vscrp3", 0n, [
        [0n, "xfn_vscrp3"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 48n],
        [14n, 7n, 5n, -48n],
        [98n, 7n, 0n, 0n],
        [98n, 7n, 16n, 0n],
        [9n, "rt_f16_narrow_v"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "vscr-pos-f16-widen-01",
      true,
      xavPolDump("xfn_vscrp4", 0n, [
        [0n, "xfn_vscrp4"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 32n],
        [14n, 7n, 5n, -32n],
        [98n, 7n, 0n, 0n],
        [163n, 6n, 6n],
        [9n, "rt_f16_widen_v"],
        [14n, 7n, 5n, -32n],
        [98n, 7n, 0n, 0n],
        [4n, 8n, 1n],
        [1n, 6n, 8n],
        [9n, "rt_f16_widen_v"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "vscr-pos-rsp-base-fma",
      true,
      xavPolDump("xfn_vscrp5", 0n, [
        [0n, "xfn_vscrp5"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 48n],
        [14n, 7n, 4n, 0n],
        [98n, 7n, 0n, 0n],
        [98n, 7n, 16n, 0n],
        [98n, 7n, 32n, 0n],
        [9n, "rt_fma_soft_v2f64"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ],
    [
      "vscr-pos-f32-to-f16-dead-rsi",
      true,
      xavPolDump("xfn_vscrp6", 0n, [
        [0n, "xfn_vscrp6"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 7n],
        [14n, 6n, 5n, -16n],
        [9n, "rt_b_f32_to_f16_bits"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ])
    ]
  ];
}

/**
 * Negative cases for raw-pointer vector helpers (forged ptr, retaddr/GC/soffs/rsp overlap, uninit/fx output, OOB/TC
 * half selector, unframed CFI taint), returning pseudo-trap `rt_err_i64_msg`, and 3-arg `rt_b_f64_fma`/`rt_b_f32_fma`.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegVscrCases() {
  return [
    [
      "vscr-neg-fma-forged-int",
      true,
      xavPolDump("xfn_vscrn1", 0n, [
        [0n, "xfn_vscrn1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 4096n],
        [9n, "rt_fma_soft_v2f64"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "is not a known-offset frame pointer for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-fma-retaddr",
      true,
      xavPolDump("xfn_vscrn2", 0n, [
        [0n, "xfn_vscrn2"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [14n, 7n, 5n, 8n],
        [9n, "rt_fma_soft_v4f32"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "overlaps protected frame header for rt_fma_soft_v4f32"
    ],
    [
      "vscr-neg-f16n-tc",
      true,
      xavPolDump("xfn_vscrn3", 0n, [
        [0n, "xfn_vscrn3"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [70n, 7n, 0n],
        [9n, "rt_f16_narrow_v"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "thread-context pointer passed in rdi to rt_f16_narrow_v"
    ],
    [
      "vscr-neg-f16w-half-oob",
      true,
      xavPolDump("xfn_vscrn4", 0n, [
        [0n, "xfn_vscrn4"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 32n],
        [14n, 7n, 5n, -32n],
        [98n, 7n, 0n, 0n],
        [4n, 6n, 2n],
        [9n, "rt_f16_widen_v"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
    ],
    [
      "vscr-neg-f16w-half-neg",
      true,
      xavPolDump("xfn_vscrn5", 0n, [
        [0n, "xfn_vscrn5"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 32n],
        [14n, 7n, 5n, -32n],
        [98n, 7n, 0n, 0n],
        [4n, 6n, -1n],
        [9n, "rt_f16_widen_v"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
    ],
    [
      "vscr-neg-f16w-half-tc",
      true,
      xavPolDump("xfn_vscrn6", 0n, [
        [0n, "xfn_vscrn6"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 32n],
        [14n, 7n, 5n, -32n],
        [98n, 7n, 0n, 0n],
        [70n, 6n, 0n],
        [9n, "rt_f16_widen_v"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
    ],
    [
      "vscr-neg-fma-below-rsp",
      true,
      xavPolDump("xfn_vscrn7", 0n, [
        [0n, "xfn_vscrn7"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 32n],
        [14n, 7n, 5n, -64n],
        [9n, "rt_fma_soft_v2f64"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "below allocated stack rsp for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-fma-gc-overlap",
      true,
      xavPolDump("xfn_vscrn8", 1n, [
        [0n, "xfn_vscrn8"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [20n, 7n],
        [12n, 4n, 48n],
        [14n, 7n, 5n, -56n],
        [98n, 7n, 0n, 0n],
        [9n, "rt_fma_soft_v2f64"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "overlaps GC-root slots for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-fma-soffs-overlap",
      true,
      xavPolDump("xfn_vscrn9", 0n, [
        [0n, "xfn_vscrn9"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 56n],
        [3n, 5n, -16n, 3n],
        [14n, 7n, 5n, -56n],
        [98n, 7n, 0n, 0n],
        [9n, "rt_fma_soft_v2f64"],
        [2n, 3n, 5n, -16n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "overlaps saved callee-saved register slot for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-fma-uninit-out",
      true,
      xavPolDump("xfn_vscrn10", 0n, [
        [0n, "xfn_vscrn10"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 64n],
        [14n, 7n, 5n, -64n],
        [9n, "rt_fma_soft_v2f64"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "is not pre-initialized raw scratch for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-fma-fx-out",
      true,
      xavPolDump("xfn_vscrn11", 0n, [
        [0n, "xfn_vscrn11"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 64n],
        [142n, 5n, -64n, 8n],
        [142n, 5n, -56n, 8n],
        [14n, 7n, 5n, -64n],
        [9n, "rt_fma_soft_v2f64"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "is not pre-initialized raw scratch for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-fma-cfi-reload",
      true,
      xavPolDump("xfn_vscrn12", 0n, [
        [0n, "xfn_vscrn12"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [12n, 4n, 64n],
        [14n, 7n, 5n, -64n],
        [98n, 7n, 0n, 0n],
        [98n, 7n, 16n, 0n],
        [98n, 7n, 32n, 0n],
        [9n, "rt_fma_soft_v2f64"],
        [2n, 10n, 5n, -64n],
        [14n, 11n, 10n, -4n],
        [13n, 11n, 7n],
        [5n, "ne", "rt_err_notfn"],
        [2n, 11n, 10n, 4n],
        [59n, 11n],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "unverified call-r target r11"
    ],
    [
      "vscr-neg-err-i64-msg",
      true,
      xavPolDump("xfn_vscrn13", 0n, [
        [0n, "xfn_vscrn13"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 0n],
        [9n, "rt_err_i64_msg"],
        [70n, 11n, 0n],
        [4n, 0n, 999999999n],
        [3n, 11n, 328n, 0n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "non-user-callable runtime routine: rt_err_i64_msg"
    ],
    [
      "vscr-neg-f64-fma-rdx-tc",
      true,
      xavPolDump("xfn_vscrn14", 0n, [
        [0n, "xfn_vscrn14"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [70n, 2n, 0n],
        [9n, "rt_b_f64_fma"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "thread-context pointer passed in rdx to rt_b_f64_fma"
    ],
    [
      "vscr-neg-f32-fma-rdx-fp",
      true,
      xavPolDump("xfn_vscrn15", 0n, [
        [0n, "xfn_vscrn15"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 7n],
        [4n, 6n, 7n],
        [14n, 2n, 5n, -16n],
        [9n, "rt_b_f32_fma"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "frame pointer passed in rdx to rt_b_f32_fma"
    ]
  ];
}

/**
 * Negative soundness regressions for raw-return GC-root forgery, Tier A pal/lib wildcards, strict-unpriv
 * capability bypasses (`secret_slot_random`, `make_pid`, `rt_clo_pal_*`), and raw pointers into `rt_b_map_*_raw`.
 */
// local
/** @returns {readonly unknown[]} */
function xavPolNegR360Cases() {
  return [
    [
      "r360-neg-i64-bit-raw-gc-forge",
      null,
      xavPolDump("xfn_r360n1", 1n, [
        [0n, "xfn_r360n1"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [20n, 7n],
        [4n, 7n, 16n],
        [9n, "rt_b_i64_bit_raw"],
        [3n, 5n, -16n, 0n],
        [4n, 7n, 7n],
        [9n, "rt_b_str"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "r360-neg-cmp-gc-forge",
      null,
      xavPolDump("xfn_r360n2", 1n, [
        [0n, "xfn_r360n2"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [20n, 7n],
        [4n, 7n, 8n],
        [4n, 6n, 16n],
        [9n, "rt_cmp"],
        [3n, 5n, -16n, 0n],
        [4n, 7n, 7n],
        [9n, "rt_b_str"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "r360-neg-f64-unbox-gc-forge",
      null,
      xavPolDump("xfn_r360n3", 1n, [
        [0n, "xfn_r360n3"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [20n, 7n],
        [4n, 7n, 8n],
        [9n, "rt_f64_unbox"],
        [3n, 5n, -16n, 0n],
        [4n, 7n, 7n],
        [9n, "rt_b_str"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "r360-neg-arena-enter-gc-forge",
      null,
      xavPolDump("xfn_r360n4", 1n, [
        [0n, "xfn_r360n4"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 1n],
        [20n, 7n],
        [9n, "rt_arena_enter"],
        [3n, 5n, -16n, 0n],
        [4n, 7n, 7n],
        [9n, "rt_b_str"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "R1 violation: raw/uninit value live in GC-root slot"
    ],
    [
      "r360-neg-strict-secret-slot-random",
      true,
      xavPolDump("xfn_r360n5", 0n, [
        [0n, "xfn_r360n5"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 256n],
        [9n, "rt_b_secret_slot_random"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_secret_slot_random"
    ],
    [
      "r360-neg-strict-make-pid",
      true,
      xavPolDump("xfn_r360n6", 0n, [
        [0n, "xfn_r360n6"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 8n],
        [9n, "rt_b_make_pid"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_make_pid"
    ],
    [
      "r360-neg-strict-clo-pal-mmap",
      true,
      xavPolDump("xfn_r360n7", 0n, [
        [0n, "xfn_r360n7"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [15n, 0n, "rt_clo_pal_mmap"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_pal_mmap"
    ],
    [
      "r360-neg-tiera-fbip-lib",
      null,
      xavPolDump("xfn_r360n8", 0n, [
        [0n, "xfn_r360n8"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 0n],
        [9n, "rt_fbip_lib_init"],
        [4n, 0n, 7n],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "non-user-callable runtime routine: rt_fbip_lib_init"
    ],
    [
      "r360-neg-raw-map-get-raw",
      null,
      xavPolDump("xfn_r360n9", 0n, [
        [0n, "xfn_r360n9"],
        [18n, 5n],
        [1n, 5n, 4n],
        [20n, 0n],
        [4n, 7n, 4098n],
        [4n, 6n, 7n],
        [9n, "rt_b_map_get_raw"],
        [1n, 4n, 5n],
        [19n, 5n],
        [21n]
      ]),
      "raw/unboxed value passed in rdi to rt_b_map_get_raw"
    ],
    [
      "r956-neg-bt-clob-dead-je",
      null,
      xavPolFnsDump([
        ["xfn_r956c", 0n, 0n, true, [[0n, "xfn_r956c"], [4n, 2n, 99n], [4n, 0n, 7n], [21n]]],
        [
          "xfn_r956a",
          0n,
          80n,
          true,
          [
            [0n, "xfn_r956a"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [9n, "xfn_r956c"],
            [4n, 7n, 15n],
            [4n, 6n, 3n],
            [263n, 7n, 6n],
            [4n, 2n, 0n],
            [5n, "e", ".Lb"],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n],
            [0n, ".Lb"],
            [4n, 0n, 15n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ]),
      "condition code 'e' reads non-CF flag after bt-rr (op 263)"
    ],
    [
      "r956-neg-bt-clob-dead-cmove",
      null,
      xavPolFnsDump([
        ["xfn_r956c2", 0n, 0n, true, [[0n, "xfn_r956c2"], [4n, 2n, 99n], [4n, 0n, 7n], [21n]]],
        [
          "xfn_r956b",
          0n,
          80n,
          true,
          [
            [0n, "xfn_r956b"],
            [18n, 5n],
            [1n, 5n, 4n],
            [20n, 0n],
            [12n, 4n, 8n],
            [9n, "xfn_r956c2"],
            [4n, 7n, 15n],
            [4n, 6n, 3n],
            [263n, 7n, 6n],
            [4n, 2n, 0n],
            [76n, "e", 0n, 7n],
            [4n, 0n, 7n],
            [1n, 4n, 5n],
            [19n, 5n],
            [21n]
          ]
        ]
      ]),
      "condition code 'e' reads non-CF flag after bt-rr (op 263)"
    ]
  ];
}

/**
 * Execute the complete Phase V1/V2 MIR soundness policy self-test suite (rslots/ubnd units, positives, negatives and
 * the 160-seed adversarial fuzzer). Positive ACR cases use public entries; negative ACR cases use internal entries.
 */
/** @param {readonly unknown[]} rtA */
function xavRunV1PolicyTests(rtA) {
  const rtB = xavMakeRtTablesOpts(true);
  const poss = xavPolAcrPos(xavPolAcrPublic(), append(
    xavPolPosCases(),
    append(
      xavPolPosV2Cases(),
      append(
        xavPolPosV3Cases(),
        append(
          xavPolPosArityCases(),
          append(
            xavPolPosCloCases(),
            append(
              append(
                xavPolPosS1Cases(),
                append(
                  xavPolPosS1NhrSlotCases(),
                  append(xavPolPosS1NhrDeadCases(), append(xavPolPosS1NhrScopeCases(), xavPolPosS1NhrFphdrCases()))
                )
              ),
              append(
                xavPolPosJtblCopyCases(),
                append(
                  xavPolPosIsrCases(),
                  append(
                    append(xavPolPosTsvAll(), xavPolPosFp3Cases()),
                    append(
                      append(xavPolPosBsxCases(), xavPolPosLinkCases()),
                      append(xavPolPosVscrCases(), xavPolPosVscrExtCases())
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  ));
  const negs = xavPolAcrNeg(xavPolAcrInternal(), append(
    xavPolNegJtblCases(),
    append(
      xavPolNegCallCases(),
      append(
        xavPolNegV2JtblCases(),
        append(
          xavPolNegV2PolicyCases(),
          append(
            xavPolNegV3Cases(),
            append(
              xavPolNegArityCases(),
              append(
                xavPolNegCloCases(),
                append(
                  xavPolNegS1FrameCases(),
                  append(
                    append(
                      xavPolNegS1NhrCases(),
                      append(
                        xavPolNegS1NhrJoinCases(),
                        append(
                          xavPolNegS1NhrSlotCases(),
                          append(
                            xavPolNegS1NhrSlot2Cases(),
                            append(
                              xavPolNegS1NhrDeadCases(),
                              append(
                                xavPolNegS1NhrDead2Cases(),
                                append(
                                  xavPolNegS1NhrScopeCases(),
                                  append(xavPolNegS1NhrLaneSlotCases(), append(xavPolNegS1NhrFphdrCases(), xavPolNegS1NhrCmpCases()))
                                )
                              )
                            )
                          )
                        )
                      )
                    ),
                    append(
                      xavPolNegS1IpraCases(),
                      append(
                        xavPolNegS1R2Cases(),
                        append(
                          xavPolNegIsrCases(),
                          append(
                            append(xavPolNegTsvAll(), append(xavPolNegFp3Cases(), xavPolNegFp3bCases())),
                            append(
                              xavPolNegBsxCases(),
                              append(
                                append(xavPolNegLinkCasesA(), xavPolNegLinkCasesB()),
                                append(
                                  xavPolNegLinkAdrCases(),
                                  append(
                                    xavPolNegVscrCases(),
                                    append(xavPolNegVscrExtCases(), append(xavPolNegR191Low4Cases(), xavPolNegR360Cases()))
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
  ));
  const [oku, erru] = xavRunRslotsUbndUnitTests(rtA);
  if ((oku === null)) {
    return [null, 0n, 0n, erru];
  } else {
    const [okv, errv] = xavRunVscrUnitTests();
    if ((okv === null)) {
      return [null, 0n, 0n, errv];
    } else {
      const [okp, np, errp] = xavRunPolPosLoop(poss, rtA, rtB, 0n);
      if ((okp === null)) {
        return [null, 0n, 0n, errp];
      } else {
        const [okn, nn, errn] = xavRunPolNegLoop(negs, rtA, rtB, 0n);
        if ((okn === null)) {
          return [null, np, nn, errn];
        } else {
          const [okf, nf, errf] = xavPolFuzzLoop(0n, 20261206n, rtA, rtB);
          if ((okf === null)) {
            return [null, np, al_wrap((nn + nf)), errf];
          } else {
            return [true, np, al_wrap((nn + nf)), null];
          }
        }
      }
    }
  }
}

