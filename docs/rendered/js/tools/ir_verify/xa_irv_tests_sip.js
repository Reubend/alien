// [Alien pure view (js) | 50 fns, 0 structs | 4 effectful]
// effects: sys-exec=3
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Two verified user functions with distinct tables, including a two-slot table with distinct local targets. */
// local
/** @returns {readonly unknown[]} */
function xavSipTestDump() {
  return [
    sym("xa-air-mir-dump"),
    "binding-test",
    null,
    null,
    [
      [
        "xfn_sip_entry",
        0n,
        0n,
        true,
        [
          [0n, "xfn_sip_entry"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [9n, "xfn_sip_leaf"],
          [4n, 1n, 0n],
          [15n, 10n, "xjtbl_sip"],
          [44n, 11n, 10n, 1n],
          [60n, 11n],
          [0n, "xjta_sip"],
          [4n, 0n, 7n],
          [7n, 50n],
          [0n, "xjtd_sip"],
          [4n, 0n, 15n],
          [0n, 50n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ],
        [["xjtbl_sip", "xjta_sip", "xjtd_sip"]]
      ],
      [
        "xfn_sip_leaf",
        0n,
        0n,
        true,
        [
          [0n, "xfn_sip_leaf"],
          [4n, 1n, 0n],
          [15n, 10n, "xjtbl_sip_leaf"],
          [44n, 11n, 10n, 1n],
          [60n, 11n],
          [0n, "xjta_sip_leaf"],
          [4n, 0n, 7n],
          [21n]
        ],
        [["xjtbl_sip_leaf", "xjta_sip_leaf"]]
      ]
    ]
  ];
}

/** Change one byte without changing layout, to distinguish content failures from parse failures. */
// local
/** @param {string} s @param {bigint} i @returns {string} */
function xavSipTestFlip(s, i) {
  return (al_sub(s, 0n, i) + bytesByte((al_at(s, i) ^ 1n)) + al_sub(s, al_wrap((i + 1n)), al_len(s)));
}

/** Exercise exact binding even when all files still have valid PT_LOAD headers. */
// local
/** @param {string} elf @param {string} comp @param {string} td @caps (!fs !exec) @returns {string} */
function xavSipTestBinding(elf, dump, comp, td) {
  const text = xavElfBindForm(xavSipTestFlip(elf, 192n), dump, comp, td);
  const data = xavElfBindForm(xavSipTestFlip(elf, al_wrap((al_len(elf) - 8n))), dump, comp, td);
  const dead = xavElfBindForm(elf, xavSipTestDeadDump(), comp, td);
  const firstTable = xavElfBindForm(xavSipTestFlip(elf, al_wrap((al_len(elf) - 24n))), dump, comp, td);
  if ((!(al_equal(text, "ELF text differs from re-encoded MIR")))) {
    return ("text mutation: " + text);
  } else if ((!(al_equal(data, "ELF jump-table data differs from the MIR manifest")))) {
    return ("second table mutation: " + data);
  } else if ((!(al_equal(firstTable, "ELF jump-table data differs from the MIR manifest")))) {
    return ("first table mutation: " + firstTable);
  } else if ((stringFind(dead, "unreachable instruction", 0n) < 0n)) {
    return ("unreachable gadget block: " + dead);
  } else if (al_equal(xavElfBindBytes(xavSipTestFlip(elf, 128n), elf), "")) {
    return "accepted a modified PT_LOAD offset";
  } else if (al_equal(xavElfBindBytes((elf + "extra"), elf), "")) {
    return "accepted trailing file bytes";
  } else if (al_equal(xavElfBindBytes(xavSipTestFlip(elf, 176n), elf), "")) {
    return "accepted modified padding";
  } else {
    return xavElfBindForm(elf, dump, comp, td);
  }
}

/** The caller relies on the callee's checked return ABI. A local frame address must not reach its rax. */
// local
/** @returns {readonly unknown[]} */
function xavSipTestReturnDump() {
  return [
    sym("xa-air-mir-dump"),
    "return-test",
    null,
    null,
    [
      [
        "xfn_sip_caller",
        0n,
        0n,
        true,
        [
          [0n, "xfn_sip_caller"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [9n, "xfn_sip_bad_result"],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ],
        null
      ],
      [
        "xfn_sip_bad_result",
        0n,
        0n,
        true,
        [
          [0n, "xfn_sip_bad_result"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [14n, 0n, 5n, -8n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ],
        null
      ]
    ]
  ];
}

/** An unrestricted user argument cannot serve as the count of a staged runtime frame window. */
// local
/** @param {boolean} bounded @returns {readonly unknown[]} */
function xavSipTestCountDump(bounded) {
  const body = append(
    [[0n, "xfn_sip_count"], [18n, 5n], [1n, 5n, 4n], [20n, 1n], [12n, 4n, 8n], [142n, 5n, -16n, 7n]],
    (al_truthy(bounded) ? [[31n, 7n, 1n]] : null),
    [[14n, 6n, 5n, -16n], [9n, "rt_b_vec"], [1n, 4n, 5n], [19n, 5n], [21n]]
  );
  return [
    sym("xa-air-mir-dump"),
    "count-test",
    null,
    null,
    [
      [
        "xfn_sip_forward_count",
        0n,
        0n,
        true,
        [
          [0n, "xfn_sip_forward_count"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [9n, "xfn_sip_count"],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ],
        null
      ],
      ["xfn_sip_count", 1n, 0n, true, body, null]
    ]
  ];
}

/** A block no control path reaches is checked for opcode and label bounds only, so its bytes must never be bound. */
// local
/** @returns {readonly unknown[]} */
function xavSipTestDeadDump() {
  return [
    sym("xa-air-mir-dump"),
    "dead-test",
    null,
    null,
    [
      [
        "xfn_sip_dead",
        0n,
        0n,
        true,
        [
          [0n, "xfn_sip_dead"],
          [4n, 0n, 7n],
          [21n],
          [0n, ".Lsip_dead"],
          [4n, 0n, 4198408n],
          [3n, 0n, 0n, 1n],
          [4n, 11n, 4194496n],
          [60n, 11n],
          [71n, 208n, 0n],
          [21n]
        ],
        null
      ]
    ]
  ];
}

/** Require a negative to fail at the intended verifier check, not an unrelated shape or encoder error. */
// local
/** @param {string} diagnostic @returns {string} */
function xavSipTestMirErr(dump, diagnostic) {
  const [ok, msg, _af, _mf, _mi] = xavVerifyAirFormRt(dump, xavMakeRtTablesOpts(true));
  if (((!al_truthy(ok)) && (stringFind(msg, diagnostic, 0n) >= 0n))) {
    return "";
  } else {
    return ("expected " + diagnostic + ": " + msg);
  }
}

/**
 * A checked build must compile the stock code: `-O2 --verify-ir` takes the stock `-O2` inline plan, so a module whose
 * private helpers that plan inlines yields the stock ELF byte for byte.
 */
// local
/** @param {string} comp @param {string} td @caps (!fs !exec) @returns {string} */
function xavSipVerifyIrParity(comp, td) {
  const src = xavPathJoin(td, "vir-parity.aln");
  const stock = xavPathJoin(td, "vir-parity-o2");
  const checked = xavPathJoin(td, "vir-parity-checked");
  const _w = writeFile(
    src,
    ("(def- sq ((x i64)) -> i64 (* x x))\n" + "(def- add3 ((a i64) (b i64) (c i64)) -> i64 (+ a (+ b c)))\n" + "(def main () -> i64 (add3 (sq 3) (sq 4) 5))\n")
  );
  const r1 = sysExec(
    [comp, "--call", "xa-compile-air-m4b-elf-o2", "--aln-file-arg", src, "--out-elf", stock],
    ""
  );
  const r2 = sysExec(
    [
      comp,
      "--call",
      "xa-compile-air-elf-verified",
      "--aln-file-arg",
      src,
      "--args",
      "(\"all\" t nil t t nil nil nil nil)",
      "--out-elf",
      checked,
      "--",
      "--verify-ir"
    ],
    ""
  );
  if ((!(head(r1) === 0n))) {
    return ("stock -O2 build: " + nth(2n, r1));
  } else if ((!(head(r2) === 0n))) {
    return ("--verify-ir -O2 build: " + nth(2n, r2));
  } else if ((!(al_equal(readFile(stock), readFile(checked))))) {
    return "the --verify-ir -O2 ELF differs from the stock -O2 ELF";
  } else {
    return "";
  }
}

/**
 * Each final x86-64 IR case is `(args-tail expected-output-prefix)`: a guarded function passes, while a lost entry
 * stack guard, a dangling local label and a compile result without frame facts are rejected.
 */
// local
/** @returns {readonly unknown[]} */
function xavSipFinalIrCases() {
  const g = "(70 11 504) (22 4 11) (5 \"be\" \"rt_sb_stack_err\")";
  const facts = " (0 0 0 full (nil 0 nil 0))";
  const fail = "\"Post-peephole IR check failed in f: ";
  return [
    [("((0 \"xfn_f\") " + g + " (4 0 7) (21))" + facts), "nil"],
    [("((0 \"xfn_f\") (4 0 7) (21))" + facts), (fail + "missing entry stack guard")],
    [("((0 \"xfn_f\") " + g + " (7 77) (21))" + facts), (fail + "undefined local numeric label: 77")],
    [("((0 \"xfn_f\") " + g + " (4 0 7) (21)) (0 0 0 full)"), (fail + "no post-emission frame facts")]
  ];
}

/**
 * Run the final (post-peephole) x86-64 IR check that checked builds apply to every user function; "" when each case
 * prints its expected result.
 */
// local
/** @param {string} comp @param {readonly unknown[]} cases @caps !exec @returns {string} */
function xavSipFinalIrLoop(comp, cases) {
  if ((cases === null)) {
    return "";
  } else {
    const c = head(cases);
    const r = sysExec([comp, "--call", "xa-be-x64-final-ir-err", "--args", ("(\"f\" " + head(c) + ")")], "");
    const out = nth(1n, r);
    if (((head(r) === 0n) && al_truthy(stringEqAt(out, 0n, nth(1n, c))))) {
      return xavSipFinalIrLoop(comp, tail(cases));
    } else {
      return ("final x86-64 IR check, expected " + nth(1n, c) + ": " + out + nth(2n, r));
    }
  }
}

/** Generate the candidate with independent ordered relocations, then test strict MIR and full-image binding. */
/** @param {string} comp @param {string} td @caps (!fs !exec) @returns {string} */
function xavSipSelftest(comp, td) {
  const dump = xavSipTestDump();
  const fns = nth(4n, dump);
  const code = cons([0n, "_start"], append(nth(4n, head(fns)), nth(4n, head(tail(fns)))));
  const data = [
    [0n, "xjtbl_sip"],
    [47n, "xjta_sip"],
    [47n, "xjtd_sip"],
    [0n, "xjtbl_sip_leaf"],
    [47n, "xjta_sip_leaf"]
  ];
  const out = xavPathJoin(td, "elf-bind-fixture");
  const errRet = xavSipTestMirErr(xavSipTestReturnDump(), "frame pointer passed in rax to <return>");
  const errCount = xavSipTestMirErr(xavSipTestCountDump(null), "staged-array count in rdi");
  const errFinal = xavSipFinalIrLoop(comp, xavSipFinalIrCases());
  const errParity = xavSipVerifyIrParity(comp, td);
  if ((!(al_equal(errRet, "")))) {
    return errRet;
  } else if ((!(al_equal(errCount, "")))) {
    return errCount;
  } else if ((!(al_equal(errFinal, "")))) {
    return errFinal;
  } else if ((!(al_equal(errParity, "")))) {
    return errParity;
  } else {
    const [okCount, msgCount, _af, _mf, _mi] = xavVerifyAirFormRt(xavSipTestCountDump(true), xavMakeRtTablesOpts(true));
    if ((!al_truthy(okCount))) {
      return ("bounded dynamic staged count: " + msgCount);
    } else {
      const [ok, msg] = xavElfEncode(comp, td, code, data, out);
      if (al_truthy(ok)) {
        return xavSipTestBinding(readFile(out), dump, comp, td);
      } else {
        return msg;
      }
    }
  }
}

/** Additional positive vector-scratch cases: compiled Wave 311 `rax` buffer reload shape and `ubnd <= 2` half proof. */
/** @returns {readonly unknown[]} */
function xavPolPosVscrExtCases() {
  return [
    [
      "vscr-pos-fma-ret-reload",
      true,
      xavPolDump(
        "xfn_vscrep1",
        0n,
        [
          [0n, "xfn_vscrep1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 64n],
          [14n, 7n, 5n, -64n],
          [98n, 7n, 0n, 0n],
          [98n, 7n, 16n, 0n],
          [98n, 7n, 32n, 0n],
          [9n, "rt_fma_soft_v2f64"],
          [1n, 6n, 0n],
          [97n, 0n, 6n, 0n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "vscr-pos-f16w-ubnd2",
      true,
      xavPolDump(
        "xfn_vscrep2",
        0n,
        [
          [0n, "xfn_vscrep2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 32n],
          [14n, 7n, 5n, -32n],
          [98n, 7n, 0n, 0n],
          [10n, 6n, 2n],
          [5n, "ae", 1n],
          [9n, "rt_f16_widen_v"],
          [0n, 1n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "ext-bytes-pos-strict-unpriv-builtins",
      true,
      xavPolDump(
        "xfn_ebpos1",
        0n,
        [
          [0n, "xfn_ebpos1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 7n],
          [9n, "rt_ext_bytes_len"],
          [4n, 7n, 7n],
          [4n, 6n, 0n],
          [9n, "rt_ext_bytes_u8_at"],
          [4n, 7n, 7n],
          [9n, "rt_mut_bytes_len"],
          [4n, 7n, 7n],
          [4n, 6n, 0n],
          [4n, 2n, 0n],
          [9n, "rt_mut_bytes_set_u8"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "ext-bytes-pos-ffi-wrap-and-handle-tier-a",
      null,
      xavPolDump(
        "xfn_ebpos2",
        0n,
        [
          [0n, "xfn_ebpos2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 7n],
          [9n, "rt_ffi_ext_bytes_wrap"],
          [4n, 7n, 7n],
          [9n, "rt_ffi_handle_new"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ],
    [
      "ubnd-pos-cmp-jne-fallthrough-staged-err",
      true,
      xavPolDump(
        "xfn_jne_ub1",
        1n,
        [
          [0n, "xfn_jne_ub1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [12n, 4n, 16n],
          [142n, 5n, -16n, 7n],
          [10n, 7n, 1n],
          [5n, "ne", 1n],
          [14n, 6n, 5n, -16n],
          [9n, "rt_b_error"],
          [0n, 1n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      )
    ]
  ];
}

/**
 * Additional negative vector-scratch cases: returned `rax` frame provenance (retaddr/saved-rbp/escape), full 48/32B
 * input-lane raw & R2-03 `'adr` checks, `'clob` spill overlap, `ubnd <= 3` half bound, and TC `rsi` under `ubnd <= 2`.
 */
/** @returns {readonly unknown[]} */
function xavPolNegVscrExtCases() {
  return [
    [
      "vscr-neg-fma-ret-rax-retaddr",
      true,
      xavPolDump(
        "xfn_vscren1",
        0n,
        [
          [0n, "xfn_vscren1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 64n],
          [14n, 7n, 5n, -64n],
          [98n, 7n, 0n, 0n],
          [98n, 7n, 16n, 0n],
          [98n, 7n, 32n, 0n],
          [9n, "rt_fma_soft_v2f64"],
          [4n, 1n, 4702111234474983745n],
          [3n, 0n, 72n, 1n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "overlaps protected frame header/retaddr"
    ],
    [
      "vscr-neg-fma-ret-rax-savedrbp",
      true,
      xavPolDump(
        "xfn_vscren2",
        0n,
        [
          [0n, "xfn_vscren2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 64n],
          [14n, 7n, 5n, -64n],
          [98n, 7n, 0n, 0n],
          [98n, 7n, 16n, 0n],
          [98n, 7n, 32n, 0n],
          [9n, "rt_fma_soft_v2f64"],
          [4n, 1n, 4702111234474983745n],
          [3n, 0n, 64n, 1n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "overlaps protected frame header/retaddr"
    ],
    [
      "vscr-neg-fma-ret-rax-escape",
      true,
      xavPolDump(
        "xfn_vscren3",
        0n,
        [
          [0n, "xfn_vscren3"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 64n],
          [14n, 7n, 5n, -64n],
          [98n, 7n, 0n, 0n],
          [98n, 7n, 16n, 0n],
          [98n, 7n, 32n, 0n],
          [9n, "rt_fma_soft_v2f64"],
          [3n, 5n, -24n, 0n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "frame-derived address"
    ],
    [
      "vscr-neg-f16w-ret-rax-retaddr",
      true,
      xavPolDump(
        "xfn_vscren4",
        0n,
        [
          [0n, "xfn_vscren4"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 64n],
          [14n, 7n, 5n, -32n],
          [98n, 7n, 0n, 0n],
          [163n, 6n, 6n],
          [9n, "rt_f16_widen_v"],
          [4n, 1n, 4702111234474983745n],
          [3n, 0n, 40n, 1n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "overlaps protected frame header/retaddr"
    ],
    [
      "vscr-neg-fma-uninit-input",
      true,
      xavPolDump(
        "xfn_vscren5",
        0n,
        [
          [0n, "xfn_vscren5"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 64n],
          [14n, 7n, 5n, -64n],
          [98n, 7n, 0n, 0n],
          [9n, "rt_fma_soft_v2f64"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "vector scratch footprint [rbp-64..-16) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-narrow-uninit-input",
      true,
      xavPolDump(
        "xfn_vscren6",
        0n,
        [
          [0n, "xfn_vscren6"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 48n],
          [14n, 7n, 5n, -48n],
          [98n, 7n, 0n, 0n],
          [9n, "rt_f16_narrow_v"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "vector scratch footprint [rbp-48..-16) is not pre-initialized raw scratch for rt_f16_narrow_v"
    ],
    [
      "vscr-neg-fma-heap-ptr-input",
      true,
      xavPolDump(
        "xfn_vscren7h",
        1n,
        [
          [0n, "xfn_vscren7h"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [12n, 4n, 96n],
          [4n, 7n, 7n],
          [4n, 6n, 7n],
          [9n, "rt_b_cons"],
          [14n, 7n, 5n, -80n],
          [98n, 7n, 0n, 0n],
          [98n, 7n, 16n, 0n],
          [98n, 7n, 32n, 0n],
          [3n, 5n, -48n, 0n],
          [9n, "rt_fma_soft_v2f64"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "vector scratch footprint [rbp-80..-32) is not pre-initialized raw scratch for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-fma-adr-input",
      true,
      xavPolDump(
        "xfn_vscren7",
        1n,
        [
          [0n, "xfn_vscren7"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [12n, 4n, 96n],
          [4n, 7n, 7n],
          [4n, 6n, 7n],
          [9n, "rt_b_cons"],
          [31n, 0n, -8n],
          [14n, 7n, 5n, -80n],
          [98n, 7n, 0n, 0n],
          [98n, 7n, 16n, 0n],
          [98n, 7n, 32n, 0n],
          [3n, 5n, -48n, 0n],
          [9n, "rt_fma_soft_v2f64"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "reads an address spill into unmarked raw output for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-f16w-adr-input",
      true,
      xavPolDump(
        "xfn_vscren8",
        1n,
        [
          [0n, "xfn_vscren8"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [20n, 7n],
          [12n, 4n, 64n],
          [4n, 7n, 7n],
          [4n, 6n, 7n],
          [9n, "rt_b_cons"],
          [31n, 0n, -8n],
          [14n, 7n, 5n, -48n],
          [98n, 7n, 0n, 0n],
          [3n, 5n, -40n, 0n],
          [4n, 6n, 1n],
          [9n, "rt_f16_widen_v"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "reads an address spill into unmarked raw output for rt_f16_widen_v"
    ],
    [
      "vscr-neg-fma-clob-overlap",
      true,
      xavPolFnsDump(
        [
          [
            "xfn_vscren9a",
            0n,
            80n,
            true,
            [
              [0n, "xfn_vscren9a"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 0n],
              [12n, 4n, 64n],
              [9n, "xfn_vscren9b"],
              [14n, 7n, 5n, -64n],
              [98n, 7n, 0n, 0n],
              [98n, 7n, 16n, 0n],
              [98n, 7n, 32n, 0n],
              [3n, 5n, -24n, 6n],
              [9n, "rt_fma_soft_v2f64"],
              [4n, 0n, 7n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          ["xfn_vscren9b", 0n, 80n, true, [[0n, "xfn_vscren9b"], [70n, 6n, 0n], [4n, 0n, 7n], [21n]]]
        ]
      ),
      "overlaps call-clobbered spill slot for rt_fma_soft_v2f64"
    ],
    [
      "vscr-neg-f16w-half-ubnd3",
      true,
      xavPolDump(
        "xfn_vscren10",
        0n,
        [
          [0n, "xfn_vscren10"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 32n],
          [14n, 7n, 5n, -32n],
          [98n, 7n, 0n, 0n],
          [10n, 6n, 3n],
          [5n, "ae", 1n],
          [9n, "rt_f16_widen_v"],
          [0n, 1n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
    ],
    [
      "vscr-neg-f16w-half-tc-ubnd2",
      true,
      xavPolDump(
        "xfn_vscren11",
        0n,
        [
          [0n, "xfn_vscren11"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [12n, 4n, 32n],
          [14n, 7n, 5n, -32n],
          [98n, 7n, 0n, 0n],
          [70n, 6n, 0n],
          [10n, 6n, 2n],
          [5n, "ae", 1n],
          [9n, "rt_f16_widen_v"],
          [0n, 1n],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "thread-context pointer passed in rsi to rt_f16_widen_v"
    ],
    [
      "ext-bytes-neg-internal-resolve-denied",
      null,
      xavPolDump(
        "xfn_ebneg1",
        0n,
        [
          [0n, "xfn_ebneg1"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 7n],
          [9n, "rt_ext_bytes_resolve"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "non-user-callable runtime routine: rt_ext_bytes_resolve"
    ],
    [
      "mut-bytes-neg-internal-resolve-denied",
      null,
      xavPolDump(
        "xfn_ebneg2",
        0n,
        [
          [0n, "xfn_ebneg2"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 7n],
          [9n, "rt_mut_bytes_resolve"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "non-user-callable runtime routine: rt_mut_bytes_resolve"
    ],
    [
      "ext-bytes-neg-ffi-wrap-strict-unpriv",
      true,
      xavPolDump(
        "xfn_ebneg3",
        0n,
        [
          [0n, "xfn_ebneg3"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 7n],
          [9n, "rt_ffi_ext_bytes_wrap"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_ext_bytes_wrap"
    ],
    [
      "ext-bytes-neg-ffi-handle-strict-unpriv",
      true,
      xavPolDump(
        "xfn_ebneg4",
        0n,
        [
          [0n, "xfn_ebneg4"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 7n],
          [9n, "rt_ffi_handle_new"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_handle_new"
    ],
    [
      "ext-bytes-neg-f32-dot-u-raw-rax-gc-slot",
      true,
      xavPolDump(
        "xfn_ebneg5",
        1n,
        [
          [0n, "xfn_ebneg5"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 1n],
          [12n, 4n, 16n],
          [142n, 5n, -16n, 7n],
          [4n, 7n, 7n],
          [4n, 6n, 0n],
          [4n, 2n, 7n],
          [4n, 1n, 0n],
          [9n, "rt_ext_bytes_f32_dot_at_u"],
          [3n, 5n, -16n, 0n],
          [4n, 7n, 7n],
          [4n, 6n, 7n],
          [9n, "rt_b_cons"],
          [4n, 0n, 7n],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ]
  ];
}

/** Direct unit checks for vector-scratch CFI memory taint (`cfm`), helper arity/use-mask, and unframed end overlap. */
function xavRunVscrUnitTests() {
  const stCfi = xavAmirStCfi(
    xavAmirMkSt(
      -72n,
      0n,
      3n,
      4096n,
      0n,
      1515543125n,
      0n,
      null,
      0n,
      0n,
      mapPut(new Map(), 7n, -72n),
      new Map(),
      0n,
      0n
    ),
    0n,
    0n,
    null
  );
  const stUnf = xavAmirMkSt(
    -64n,
    0n,
    0n,
    4096n,
    0n,
    1515543125n,
    0n,
    null,
    0n,
    0n,
    mapPut(new Map(), 7n, -16n),
    new Map(),
    0n,
    0n
  );
  const unfErr = xavAmirVecScratchErr(stUnf, 48n, "rt_fma_soft_v2f64", "u_vscr", 0n);
  const [_a, _b, m1, _e] = xavAmirCfiWords([9n, "rt_fma_soft_v2f64"], null, stCfi, 0n, 0n, 1515543125n, new Map(), new Map());
  if ((((xavCfmGet(m1, -72n) & 1n) === 0n) || ((xavCfmGet(m1, -64n) & 1n) === 0n))) {
    return [null, "vscr unit failed: xav-amir-cfi-words did not taint [buf, buf+16) in cfm"];
  } else if ((!((xavAmirRtArity("rt_fma_soft_v2f64") === 1n) &&
    (xavAmirRtArity("rt_fma_soft_v4f32") === 1n) &&
    (xavAmirRtArity("rt_f16_narrow_v") === 1n) &&
    (xavAmirRtArity("rt_f16_widen_v") === 2n) &&
    (xavAmirRtUseMask("rt_fma_soft_v2f64") === 128n) &&
    (xavAmirRtUseMask("rt_f16_widen_v") === 192n)))) {
    return [null, "vscr unit failed: vector scratch helper arity/use-mask mismatch"];
  } else if ((!(al_truthy(xavStrContainsP(unfErr, "unframed vector scratch buffer overlaps saved rbp/caller frame"))))) {
    return [null, ("vscr unit failed: unframed end overlap check missed: " + unfErr)];
  } else {
    return [true, null];
  }
}

/**
 * Negatives (R159) on catch-handler lanes: x1..x7 are dead at a handler (whatever this function, the thrower or the
 * unwinder left there) and x10 holds the live outer record after rt_unwind_return; only the verified multi-value
 * receive (entry marker == x29 and entry count > lane, the marker and count unchanged since entry, the lane untouched
 * and the other csel source plain) revives a lane.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR159Cases() {
  const un = "store through unknown-offset frame/TC pointer x";
  const es = "forbidden store escaping TC/frame/stack pointer to memory";
  return [
    [
      "a64-neg-r159-lane-x1-link",
      true,
      xavA64W6CatchFn(
        "xfn_r15901",
        [[sym("ldr-x"), 1n, 29n, 0n], [sym("bl"), "rt_b_car"]],
        [[sym("movz"), 0n, 4096n, 0n], [sym("str-x"), 0n, 1n, 8n]]
      ),
      ("xfn_r15901@38: " + un + "1")
    ],
    [
      "a64-neg-r159-lane-x3-trap",
      true,
      xavA64W6CatchFn(
        "xfn_r15902",
        [[sym("ldr-x"), 3n, 29n, 0n], [sym("cbz"), 4n, "rt_prim_oob"]],
        [[sym("movz"), 0n, 4096n, 0n], [sym("str-x"), 0n, 3n, 8n]]
      ),
      ("xfn_r15902@38: " + un + "3")
    ],
    [
      "a64-neg-r159-lane-x7-tc",
      true,
      xavA64W6CatchFn(
        "xfn_r15903",
        [[sym("mov-rr"), 7n, 28n], [sym("bl"), "rt_b_car"]],
        [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 7n, 496n]]
      ),
      ("xfn_r15903@38: " + un + "7")
    ],
    [
      "a64-neg-r159-lane-x1-outer-record",
      true,
      xavA64W6CatchFn(
        "xfn_r15904",
        [[sym("bl"), "rt_b_car"]],
        [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 1n, 24n]]
      ),
      ("xfn_r15904@37: " + un + "1")
    ],
    [
      "a64-neg-r159-lane-x2-popped-record",
      true,
      xavA64W6CatchFn(
        "xfn_r15905",
        [[sym("bl"), "rt_b_car"]],
        [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 2n, 24n]]
      ),
      ("xfn_r15905@37: " + un + "2")
    ],
    [
      "a64-neg-r159-x10-prev-link",
      true,
      xavA64W6CatchFn(
        "xfn_r15906",
        [[sym("bl"), "rt_b_car"]],
        [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 10n, 24n]]
      ),
      ("xfn_r15906@37: " + un + "10")
    ],
    [
      "a64-neg-r159-lane-clean-pre-throw",
      true,
      xavA64W6CatchFn(
        "xfn_r15907",
        [[sym("movz"), 3n, 5n, 0n], [sym("bl"), "rt_b_car"]],
        [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 3n, 0n]]
      ),
      ("xfn_r15907@38: " + un + "3")
    ],
    [
      "a64-neg-r159-lane-stored",
      true,
      xavA64W6CatchFn(
        "xfn_r15908",
        [[sym("movz"), 5n, 7n, 0n], [sym("bl"), "rt_b_car"]],
        [[sym("str-x"), 5n, 0n, 0n]]
      ),
      ("xfn_r15908@37: " + es)
    ],
    [
      "a64-neg-r159-recv-marker-stored",
      true,
      xavA64W6CatchFn(
        "xfn_r15909",
        [[sym("bl"), "rt_b_car"]],
        xavA64R159Recv([[sym("str-x"), 29n, 28n, 224n], [sym("movz"), 17n, 8n, 0n], [sym("str-x"), 17n, 28n, 216n]], [
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 1n, 0n, 0n]
        ])
      ),
      ("xfn_r15909@45: " + es)
    ],
    [
      "a64-neg-r159-recv-nzcv0",
      true,
      xavA64W6CatchFn(
        "xfn_r15910",
        [[sym("bl"), "rt_b_car"]],
        xavA64R159Recv(null, [
          [sym("ccmp-i"), 17n, 1n, 0n, "eq"],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 1n, 0n, 0n]
        ])
      ),
      ("xfn_r15910@42: " + es)
    ],
    [
      "a64-neg-r159-recv-lane-above-count",
      true,
      xavA64W6CatchFn(
        "xfn_r15911",
        [[sym("bl"), "rt_b_car"]],
        xavA64R159Recv(null, [
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 2n, 2n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 2n, 0n, 0n]
        ])
      ),
      ("xfn_r15911@42: " + es)
    ],
    [
      "a64-neg-r159-recv-flags-clobbered",
      true,
      xavA64W6CatchFn(
        "xfn_r15912",
        [[sym("bl"), "rt_b_car"]],
        xavA64R159Recv(null, [
          [sym("cmp-i"), 0n, 0n],
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 1n, 0n, 0n]
        ])
      ),
      ("xfn_r15912@43: " + es)
    ],
    [
      "a64-neg-r159-recv-flags-subs",
      true,
      xavA64W6CatchFn(
        "xfn_r15932",
        [[sym("bl"), "rt_b_car"]],
        xavA64R159Recv(null, [
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("subs-i"), 12n, 12n, 0n],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 1n, 0n, 0n]
        ])
      ),
      ("xfn_r15932@43: " + es)
    ],
    [
      "a64-neg-r159-recv-count-forged",
      true,
      xavA64W6CatchFn(
        "xfn_r15913",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("ldr-x"), 16n, 28n, 224n],
          [sym("movz"), 17n, 8n, 0n],
          [sym("cmp-r"), 16n, 29n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 1n, 0n, 0n]
        ]
      ),
      ("xfn_r15913@43: " + es)
    ],
    [
      "a64-neg-r159-recv-marker-forged",
      true,
      xavA64W6CatchFn(
        "xfn_r15914",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("ldr-x"), 16n, 28n, 216n],
          [sym("ldr-x"), 17n, 28n, 216n],
          [sym("cmp-r"), 16n, 29n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 1n, 0n, 0n]
        ]
      ),
      ("xfn_r15914@43: " + es)
    ],
    [
      "a64-neg-r159-recv-count-unchecked-marker",
      true,
      xavA64W6CatchFn(
        "xfn_r15915",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("ldr-x"), 17n, 28n, 216n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("cmp-i"), 17n, 1n],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 1n, 0n, 0n]
        ]
      ),
      ("xfn_r15915@41: " + es)
    ],
    [
      "a64-neg-r159-recv-marker-mismatch-edge",
      true,
      xavA64W6CatchFn(
        "xfn_r15916",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("ldr-x"), 16n, 28n, 224n],
          [sym("cmp-r"), 16n, 29n],
          [sym("bcond"), "eq", ".Lk"],
          [sym("ldr-x"), 17n, 28n, 216n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("cmp-i"), 17n, 1n],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 1n, 0n, 0n],
          [sym("lbl"), ".Lk"],
          [sym("str-x"), 31n, 28n, 224n]
        ]
      ),
      ("xfn_r15916@43: " + es)
    ],
    [
      "a64-neg-r159-recv-mkok-other-flags",
      true,
      xavA64W6CatchFn(
        "xfn_r15933",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("cmp-i"), 0n, 0n],
          [sym("bcond"), "ne", ".Lk"],
          [sym("ldr-x"), 17n, 28n, 216n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("cmp-i"), 17n, 1n],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 1n, 0n, 0n],
          [sym("lbl"), ".Lk"],
          [sym("str-x"), 31n, 28n, 224n]
        ]
      ),
      ("xfn_r15933@42: " + es)
    ],
    [
      "a64-neg-r159-recv-lane-overwritten",
      true,
      xavA64W6CatchFn(
        "xfn_r15917",
        [[sym("bl"), "rt_b_car"]],
        xavA64R159Recv([[sym("add-i"), 1n, 29n, 0n]], [
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 1n, 0n, 0n]
        ])
      ),
      ("xfn_r15917@43: " + es)
    ],
    [
      "a64-neg-r159-recv-else-pointer",
      true,
      xavA64W6CatchFn(
        "xfn_r15918",
        [[sym("bl"), "rt_b_car"]],
        xavA64R159Recv(null, [
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 1n, 1n, 29n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("str-x"), 1n, 0n, 0n]
        ])
      ),
      ("xfn_r15918@42: " + es)
    ]
  ];
}

/**
 * Negatives (R159) on deliveries and trap edges: x0 handed to rt_unwind_return (branch, call or conditional branch) and
 * x0..x7 at an inline catch unwind tail may not be frame, stack, TC or catch pointers, a trap edge carries this
 * function's own x0 (an address, the handler label the catch-enter sequence leaves there, or a forged closure word),
 * static addresses in x8..x27 and the FP/SIMD registers stay tainted across the unwind, and a dead lane is no closure.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR159CasesB() {
  const un = "store through unknown-offset frame/TC pointer x";
  const sa = "forbidden store through static code/data label address x";
  const dv = "catch-return value x0 is a frame/stack/TC pointer";
  const cc = "closure dispatcher rt_call_clo called with an unverified closure value in x0";
  return [
    [
      "a64-neg-r159-deliver-b",
      true,
      xavA64Dump(
        "xfn_r15919",
        [
          [sym("lbl"), "xfn_r15919"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("add-i"), 0n, 31n, 0n],
          [sym("b"), "rt_unwind_return"]
        ]
      ),
      ("xfn_r15919@4: " + dv)
    ],
    [
      "a64-neg-r159-deliver-bl",
      true,
      xavA64Dump(
        "xfn_r15920",
        [
          [sym("lbl"), "xfn_r15920"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("mov-rr"), 0n, 28n],
          [sym("bl"), "rt_unwind_return"],
          [sym("brk"), 0n]
        ]
      ),
      ("xfn_r15920@4: " + dv)
    ],
    [
      "a64-neg-r159-deliver-cbz",
      true,
      xavA64Dump(
        "xfn_r15921",
        [
          [sym("lbl"), "xfn_r15921"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("add-i"), 0n, 29n, 0n],
          [sym("cbz"), 4n, "rt_unwind_return"],
          [sym("movz"), 0n, 0n, 0n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      ("xfn_r15921@4: " + dv)
    ],
    [
      "a64-neg-r159-deliver-tail-lane",
      true,
      xavA64Dump(
        "xfn_r15922",
        [
          [sym("lbl"), "xfn_r15922"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 1n, 0n],
          [sym("add-i"), 3n, 29n, 0n],
          [sym("ldr-x"), 9n, 28n, 208n],
          [sym("cbz"), 9n, "rt_unwind_return"],
          [sym("movz"), 16n, 2n, 0n],
          [sym("str-x"), 16n, 28n, 216n],
          [sym("ldr-x"), 16n, 9n, 8n],
          [sym("str-x"), 16n, 28n, 224n],
          [sym("ldr-x"), 16n, 9n, 0n],
          [sym("str-x"), 16n, 28n, 208n],
          [sym("ldp-off"), 29n, 16n, 9n, 1n],
          [sym("mov-rr"), 31n, 16n],
          [sym("ldr-x"), 16n, 9n, 24n],
          [sym("br"), 16n]
        ]
      ),
      "xfn_r15922@13: catch unwind tail delivers a frame/stack/TC pointer in x3"
    ],
    [
      "a64-neg-r159-trap-call-x0-label",
      true,
      xavA64W6CatchFn(
        "xfn_r15934",
        [[sym("adr-lbl"), 0n, ".Lj"], [sym("bl"), "rt_unwind_return"]],
        [[sym("movz"), 1n, 0n, 0n], [sym("str-x"), 1n, 0n, 0n]]
      ),
      ("xfn_r15934@38: " + sa + "0")
    ],
    [
      "a64-neg-r159-trap-x0-frame",
      true,
      xavA64W6CatchFn(
        "xfn_r15923",
        [[sym("add-i"), 0n, 29n, 0n], [sym("cbz"), 4n, "rt_prim_oob"], [sym("movz"), 0n, 0n, 0n]],
        [[sym("movz"), 1n, 0n, 0n], [sym("str-x"), 1n, 0n, 8n]]
      ),
      ("xfn_r15923@39: " + un + "0")
    ],
    [
      "a64-neg-r159-trap-x0-handler-label",
      true,
      xavA64W6CatchFn(
        "xfn_r15924",
        [[sym("cbz"), 4n, "rt_prim_oob"]],
        [[sym("movz"), 1n, 0n, 0n], [sym("str-x"), 1n, 0n, 0n]]
      ),
      ("xfn_r15924@37: " + sa + "0")
    ],
    [
      "a64-neg-r159-sa-x11-call",
      true,
      xavA64W6CatchFn(
        "xfn_r15925",
        [[sym("adr-lbl"), 11n, ".Lj"], [sym("bl"), "rt_b_car"]],
        [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 11n, 0n]]
      ),
      ("xfn_r15925@38: " + sa + "11")
    ],
    [
      "a64-neg-r159-sa-x17-trap",
      true,
      xavA64W6CatchFn(
        "xfn_r15926",
        [[sym("adr-lbl"), 17n, ".Lj"], [sym("cbz"), 4n, "rt_prim_oob"]],
        [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 17n, 0n]]
      ),
      ("xfn_r15926@38: " + sa + "17")
    ],
    [
      "a64-neg-r159-sa-x10-trap",
      true,
      xavA64W6CatchFn(
        "xfn_r15927",
        [[sym("adr-lbl"), 10n, ".Lj"], [sym("b"), "rt_prim_oob"]],
        [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 10n, 0n]]
      ),
      ("xfn_r15927@38: " + sa + "10")
    ],
    [
      "a64-neg-r159-sa-x8-call",
      true,
      xavA64W6CatchFn(
        "xfn_r15928",
        [[sym("adr-lbl"), 8n, ".Lj"], [sym("bl"), "rt_b_car"]],
        [[sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 8n, 0n]]
      ),
      ("xfn_r15928@38: " + sa + "8")
    ],
    [
      "a64-neg-r159-sa-d0-call",
      true,
      xavA64W6CatchFn(
        "xfn_r15929",
        [[sym("adr-lbl"), 11n, ".Lj"], [sym("fmov-dx"), 0n, 11n], [sym("bl"), "rt_b_car"]],
        [[sym("fmov-xd"), 12n, 0n], [sym("movz"), 0n, 0n, 0n], [sym("str-x"), 0n, 12n, 0n]]
      ),
      ("xfn_r15929@40: " + sa + "12")
    ],
    [
      "a64-neg-r159-lane-forged-closure",
      true,
      xavA64W6CatchFn(
        "xfn_r15930",
        [[sym("movz"), 3n, 4n, 0n], [sym("movk"), 3n, 4096n, 1n], [sym("bl"), "rt_b_car"]],
        [[sym("mov-rr"), 0n, 3n], [sym("movz"), 1n, 0n, 0n], [sym("bl"), "rt_call_clo"]]
      ),
      ("xfn_r15930@40: " + cc)
    ],
    [
      "a64-neg-r159-trap-x0-forged-closure",
      true,
      xavA64W6CatchFn(
        "xfn_r15931",
        [
          [sym("movz"), 0n, 4n, 0n],
          [sym("movk"), 0n, 4096n, 1n],
          [sym("cbz"), 4n, "rt_prim_oob"],
          [sym("movz"), 0n, 0n, 0n]
        ],
        [[sym("movz"), 1n, 0n, 0n], [sym("bl"), "rt_call_clo"]]
      ),
      ("xfn_r15931@40: " + cc)
    ]
  ];
}

/**
 * The compiled multi-value receive head (load the count and the marker, compare the marker with x29, load the tagged nil)
 * after `pre`, followed by the lane selects `lanes`.
 */
// local
/** @param {readonly unknown[]} pre @param {readonly unknown[]} lanes @returns {readonly unknown[]} */
function xavA64R159Recv(pre, lanes) {
  return append(
    pre,
    append(
      [[sym("ldp-off"), 17n, 16n, 28n, 27n], [sym("cmp-r"), 16n, 29n], [sym("movz"), 16n, 7n, 0n]],
      lanes
    )
  );
}

/**
 * Positives (R159): compiled multi-value receives revive the lanes they check (the cascade with skipped lanes and a
 * csel into another register, the branching form for nine or more values) as plain values a handler may also dispatch
 * as closures, pre-throw pointers in lanes and x10 stay harmless when the receive replaces them, and checked deliveries
 * (nil to rt_unwind_return, clean mv tail lanes) pass.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64R159PosCases() {
  return [
    [
      "a64-pos-r159-recv-skipped-lanes",
      true,
      xavA64W6CatchFn(
        "xfn_r159p1",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("ldp-off"), 17n, 16n, 28n, 27n],
          [sym("cmp-r"), 16n, 29n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("ccmp-i"), 17n, 2n, 4n, "gt"],
          [sym("ccmp-i"), 17n, 3n, 4n, "gt"],
          [sym("csel"), 3n, 3n, 16n, "gt"],
          [sym("ccmp-i"), 17n, 4n, 4n, "gt"],
          [sym("ccmp-i"), 17n, 5n, 4n, "gt"],
          [sym("ccmp-i"), 17n, 6n, 4n, "gt"],
          [sym("ccmp-i"), 17n, 7n, 4n, "gt"],
          [sym("csel"), 20n, 7n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("stp-off"), 3n, 20n, 0n, 0n]
        ]
      )
    ],
    [
      "a64-pos-r159-recv-branching",
      true,
      xavA64W6CatchFn(
        "xfn_r159p2",
        [[sym("bl"), "rt_b_car"]],
        [
          [sym("ldr-x"), 16n, 28n, 224n],
          [sym("cmp-r"), 16n, 29n],
          [sym("bcond"), "ne", ".Lsng"],
          [sym("ldr-x"), 17n, 28n, 216n],
          [sym("stur-x"), 17n, 29n, -64n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("cmp-i"), 17n, 1n],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("cmp-i"), 17n, 2n],
          [sym("csel"), 2n, 2n, 16n, "gt"],
          [sym("stp-off"), 1n, 2n, 0n, 0n],
          [sym("b"), ".Ldn"],
          [sym("lbl"), ".Lsng"],
          [sym("movz"), 3n, 7n, 0n],
          [sym("stp-off"), 3n, 3n, 0n, 0n],
          [sym("lbl"), ".Ldn"],
          [sym("str-x"), 31n, 28n, 224n]
        ]
      )
    ],
    [
      "a64-pos-r159-recv-replaces-ptrs",
      true,
      xavA64W6CatchFn(
        "xfn_r159p3",
        [[sym("ldr-x"), 3n, 29n, 0n], [sym("add-i"), 10n, 29n, 0n], [sym("bl"), "rt_b_car"]],
        [
          [sym("ldp-off"), 17n, 16n, 28n, 27n],
          [sym("cmp-r"), 16n, 29n],
          [sym("movz"), 16n, 7n, 0n],
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("ccmp-i"), 17n, 2n, 4n, "gt"],
          [sym("csel"), 2n, 2n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("mov-rr"), 3n, 0n],
          [sym("stp-off"), 1n, 2n, 3n, 0n]
        ]
      )
    ],
    [
      "a64-pos-r159-deliver-nil",
      true,
      xavA64Dump(
        "xfn_r159p4",
        [
          [sym("lbl"), "xfn_r159p4"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("b"), "rt_unwind_return"]
        ]
      )
    ],
    [
      "a64-pos-r159-deliver-tail",
      true,
      xavA64Dump(
        "xfn_r159p5",
        [
          [sym("lbl"), "xfn_r159p5"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 1n, 0n],
          [sym("movz"), 1n, 2n, 0n],
          [sym("ldr-x"), 9n, 28n, 208n],
          [sym("cbz"), 9n, "rt_unwind_return"],
          [sym("movz"), 16n, 2n, 0n],
          [sym("str-x"), 16n, 28n, 216n],
          [sym("ldr-x"), 16n, 9n, 8n],
          [sym("str-x"), 16n, 28n, 224n],
          [sym("ldr-x"), 16n, 9n, 0n],
          [sym("str-x"), 16n, 28n, 208n],
          [sym("ldp-off"), 29n, 16n, 9n, 1n],
          [sym("mov-rr"), 31n, 16n],
          [sym("ldr-x"), 16n, 9n, 24n],
          [sym("br"), 16n]
        ]
      )
    ],
    [
      "a64-pos-r159-recv-closure",
      true,
      xavA64W6CatchFn(
        "xfn_r159p7",
        [[sym("bl"), "rt_b_car"]],
        xavA64R159Recv(null, [
          [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
          [sym("csel"), 1n, 1n, 16n, "gt"],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("mov-rr"), 0n, 1n],
          [sym("movz"), 1n, 0n, 0n],
          [sym("bl"), "rt_call_clo"]
        ])
      )
    ],
    [
      "a64-pos-r159-sa-overwritten",
      true,
      xavA64W6CatchFn(
        "xfn_r159p6",
        [[sym("adr-lbl"), 11n, ".Lj"], [sym("bl"), "rt_b_car"]],
        [[sym("movz"), 11n, 0n, 0n], [sym("str-x"), 0n, 31n, 0n]]
      )
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191): staged-array window bounds/provenance/unwritten/dead-spill checks for variadic
 * `rt_b_vec`/`rt_b_list`/`rt_b_funcall` and `rt_call_clo`, `rt_tail_guard` variadic rejection, and frame/stack/TC
 * pointer argument checks on `rt_*`, user calls and indirect closure calls (`blr`).
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR191StagedCases() {
  return [
    [
      "a64-neg-r191-vec-saved-fp",
      true,
      xavA64Dump(
        "xfn_r191_01",
        [
          [sym("lbl"), "xfn_r191_01"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 2n, 0n],
          [sym("mov-rr"), 1n, 29n],
          [sym("bl"), "rt_b_vec"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_b_vec"
    ],
    [
      "a64-neg-r191-vec-tc-base",
      true,
      xavA64Dump(
        "xfn_r191_02",
        [
          [sym("lbl"), "xfn_r191_02"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 2n, 0n],
          [sym("mov-rr"), 1n, 28n],
          [sym("bl"), "rt_b_vec"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
    ],
    [
      "a64-neg-r191-list-dead-spill",
      true,
      xavA64Dump(
        "xfn_r191_03",
        [
          [sym("lbl"), "xfn_r191_03"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("bl"), "rt_b_null"],
          [sym("str-x"), 17n, 31n, 0n],
          [sym("movz"), 0n, 1n, 0n],
          [sym("mov-rr"), 1n, 31n],
          [sym("bl"), "rt_b_list"],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "staged-array footprint [-32..-24) contains dead scratch spill for rt_b_list"
    ],
    [
      "a64-neg-r191-vec-oob-cnt",
      true,
      xavA64Dump(
        "xfn_r191_04",
        [
          [sym("lbl"), "xfn_r191_04"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("movz"), 10n, 7n, 0n],
          [sym("str-x"), 10n, 31n, 0n],
          [sym("movz"), 0n, 100n, 0n],
          [sym("mov-rr"), 1n, 31n],
          [sym("bl"), "rt_b_vec"],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "staged-array footprint [-32..768) overlaps saved x29/x30 or caller frame for rt_b_vec"
    ],
    [
      "a64-neg-r191-vec-unbounded-cnt",
      true,
      xavA64Dump(
        "xfn_r191_05",
        [
          [sym("lbl"), "xfn_r191_05"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("movz"), 10n, 7n, 0n],
          [sym("str-x"), 10n, 31n, 0n],
          [sym("mov-rr"), 1n, 31n],
          [sym("bl"), "rt_b_vec"],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "staged-array count in x0 has no proven upper bound for rt_b_vec"
    ],
    [
      "a64-neg-r191-vec-unwritten-slot",
      true,
      xavA64Dump(
        "xfn_r191_06",
        [
          [sym("lbl"), "xfn_r191_06"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("movz"), 10n, 7n, 0n],
          [sym("str-x"), 10n, 31n, 0n],
          [sym("movz"), 0n, 2n, 0n],
          [sym("mov-rr"), 1n, 31n],
          [sym("bl"), "rt_b_vec"],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "staged-array footprint [-32..-16) contains unwritten stack bytes for rt_b_vec"
    ],
    [
      "a64-neg-r191-vec-forged-base",
      true,
      xavA64Dump(
        "xfn_r191_07",
        [
          [sym("lbl"), "xfn_r191_07"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 2n, 0n],
          [sym("movz"), 1n, 64n, 1n],
          [sym("bl"), "rt_b_vec"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "staged-array base in x1 is not a tracked own-stack pointer for rt_b_vec"
    ],
    [
      "a64-neg-r191-vec-tail-guard",
      true,
      xavA64Dump(
        "xfn_r191_08",
        [
          [sym("lbl"), "xfn_r191_08"],
          [sym("adr-lbl"), 10n, "rt_b_vec"],
          [sym("movz"), 11n, 1n, 0n],
          [sym("movz"), 0n, 2n, 0n],
          [sym("mov-rr"), 1n, 31n],
          [sym("b"), "rt_tail_guard"]
        ]
      ),
      "rt_tail_guard target x10 is not a verified closure code word or function entry"
    ],
    [
      "a64-neg-r191-call-clo-bad-argv",
      true,
      xavA64Dump(
        "xfn_r191_09",
        [
          [sym("lbl"), "xfn_r191_09"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 1n, 2n, 0n],
          [sym("mov-rr"), 2n, 29n],
          [sym("bl"), "rt_call_clo"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "staged-array footprint [-16..0) overlaps saved x29/x30 or caller frame for rt_call_clo"
    ],
    [
      "a64-neg-r191-funcall-oob-argc",
      true,
      xavA64Dump(
        "xfn_r191_10",
        [
          [sym("lbl"), "xfn_r191_10"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("str-x"), 0n, 31n, 0n],
          [sym("movz"), 0n, 10n, 0n],
          [sym("mov-rr"), 1n, 31n],
          [sym("bl"), "rt_b_funcall"],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "staged-array footprint [-32..48) overlaps saved x29/x30 or caller frame for rt_b_funcall"
    ],
    [
      "a64-neg-r191-cons-x29-arg",
      true,
      xavA64Dump(
        "xfn_r191_11",
        [
          [sym("lbl"), "xfn_r191_11"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("mov-rr"), 0n, 29n],
          [sym("movz"), 1n, 7n, 0n],
          [sym("bl"), "rt_b_cons"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "frame/stack/TC pointer passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191-user-call-x29",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191_12a",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191_12a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 0n, 29n],
              [sym("bl"), "xfn_r191_12b"],
              [sym("str-x"), 1n, 0n, 8n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_r191_12b", 0n, 0n, null, [[sym("lbl"), "xfn_r191_12b"], [sym("ret")]]]
        ]
      ],
      "frame/stack/TC pointer passed in x0 to xfn_r191_12b"
    ],
    [
      "a64-neg-r191-blr-x29-arg",
      true,
      xavA64Dump(
        "xfn_r191_13",
        [
          [sym("lbl"), "xfn_r191_13"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("and-bm"), 17n, 0n, 0n, 2n],
          [sym("cmp-i"), 17n, 4n],
          [sym("bcond"), "ne", ".Lx"],
          [sym("mov-rr"), 9n, 0n],
          [sym("ldur-x"), 16n, 0n, 4n],
          [sym("mov-rr"), 0n, 29n],
          [sym("blr"), 16n],
          [sym("lbl"), ".Lx"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "frame/stack/TC pointer passed in x0 to closure call blr"
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191): unwritten stack byte reads (`sub-i`, stale re-lower, partial write over-read,
 * one-arm CFG join, FP/SIMD unwritten load, `tbz` oracle) and saved `x30` return-address leak.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR191UnwrittenCases() {
  return [
    [
      "a64-neg-r191-unwritten-u01",
      true,
      xavA64Dump(
        "xfn_r191_21",
        [
          [sym("lbl"), "xfn_r191_21"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("ldr-x"), 0n, 31n, 0n],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "read of unwritten stack bytes [-32..-24)"
    ],
    [
      "a64-neg-r191-unwritten-tbz",
      true,
      xavA64Dump(
        "xfn_r191_22",
        [
          [sym("lbl"), "xfn_r191_22"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("ldr-x"), 10n, 31n, 0n],
          [sym("tbz"), 10n, 12n, ".L0"],
          [sym("movz"), 0n, 8n, 0n],
          [sym("b"), ".L1"],
          [sym("lbl"), ".L0"],
          [sym("movz"), 0n, 0n, 0n],
          [sym("lbl"), ".L1"],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "read of unwritten stack bytes [-32..-24)"
    ],
    [
      "a64-neg-r191-stale-relower",
      true,
      xavA64Dump(
        "xfn_r191_23",
        [
          [sym("lbl"), "xfn_r191_23"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("str-x"), 0n, 31n, 0n],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("bl"), "rt_b_null"],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("ldr-x"), 0n, 31n, 0n],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "read of unwritten stack bytes [-32..-24)"
    ],
    [
      "a64-neg-r191-partial-overread",
      true,
      xavA64Dump(
        "xfn_r191_24",
        [
          [sym("lbl"), "xfn_r191_24"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("movz"), 0n, 0n, 0n],
          [sym("str-b"), 0n, 31n, 0n],
          [sym("ldr-x"), 0n, 31n, 0n],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "read of unwritten stack bytes [-32..-24)"
    ],
    [
      "a64-neg-r191-join-unwritten",
      true,
      xavA64Dump(
        "xfn_r191_25",
        [
          [sym("lbl"), "xfn_r191_25"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("cbz"), 0n, ".Lm"],
          [sym("movz"), 1n, 8n, 0n],
          [sym("str-x"), 1n, 31n, 0n],
          [sym("lbl"), ".Lm"],
          [sym("ldr-x"), 0n, 31n, 0n],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "read of unwritten stack bytes [-32..-24)"
    ],
    [
      "a64-neg-r191-saved-x30-return",
      true,
      xavA64Dump(
        "xfn_r191_26",
        [
          [sym("lbl"), "xfn_r191_26"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("ldr-x"), 0n, 29n, 8n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "ret returns a frame/stack/TC pointer in x0"
    ],
    [
      "a64-neg-r191-fp-unwritten-load",
      true,
      xavA64Dump(
        "xfn_r191_27",
        [
          [sym("lbl"), "xfn_r191_27"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("ldr-d"), 0n, 31n, 0n],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "read of unwritten stack bytes [-32..-24)"
    ]
  ];
}

/**
 * Positive AArch64 fixtures (R191 / R191b): valid staged `rt_b_vec`, zero-arg `rt_b_list`, exact partial write+read,
 * 1-arg user call with dead `x1`, `return-val` arena-unwind save/restore bracket with dead `x2`, inter-procedural
 * 1-arg callee chain, catch-handler self-call, verified MV receive after SV call, and arity-1 guarded closure `blr`.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64R191PosCases() {
  const cbw = [
    "xfn_r191b_cb1",
    0n,
    0n,
    null,
    [[sym("lbl"), "xfn_r191b_cb1"], [sym("add-i"), 0n, 0n, 8n], [sym("ret")]]
  ];
  return [
    [
      "a64-pos-r191-vec-staged-valid",
      true,
      xavA64Dump(
        "xfn_r191p1",
        [
          [sym("lbl"), "xfn_r191p1"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("movz"), 10n, 7n, 0n],
          [sym("stp-off"), 10n, 10n, 31n, 0n],
          [sym("movz"), 0n, 2n, 0n],
          [sym("mov-rr"), 1n, 31n],
          [sym("bl"), "rt_b_vec"],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191-list-zero-cnt",
      true,
      xavA64Dump(
        "xfn_r191p2",
        [
          [sym("lbl"), "xfn_r191p2"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 0n, 0n],
          [sym("movz"), 1n, 0n, 0n],
          [sym("bl"), "rt_b_list"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191-partial-write-read",
      true,
      xavA64Dump(
        "xfn_r191p3",
        [
          [sym("lbl"), "xfn_r191p3"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("movz"), 10n, 42n, 0n],
          [sym("str-b"), 10n, 31n, 0n],
          [sym("ldr-b"), 0n, 31n, 0n],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191-user-call-dead-x1",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191p4a",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191p4a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 1n, 29n],
              [sym("bl"), "xfn_r191p4b"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_r191p4b", 0n, 0n, null, [[sym("lbl"), "xfn_r191p4b"], [sym("ret")]]]
        ]
      ]
    ],
    [
      "a64-pos-r191b-catch-ret-arena-unwind-x2",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191bp5a",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191bp5a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 2n, 29n],
              [sym("bl"), "xfn_r191bp5b"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r191bp5b",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191bp5b"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("tbnz"), 0n, 63n, ".Luw"],
              [sym("add-i"), 1n, 0n, 8n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Luw"],
              [sym("movz"), 0n, 8n, 0n],
              [sym("movz"), 1n, 16n, 0n],
              [sym("ldr-x"), 9n, 28n, 208n],
              [sym("cbz"), 9n, "rt_unwind_return"],
              [sym("add-i12"), 16n, 28n, 15n],
              [sym("ldr-x"), 16n, 16n, 4056n],
              [sym("cbz"), 16n, ".Lgo"],
              [sym("stp-pre"), 0n, 1n, 31n, -2n],
              [sym("stp-pre"), 2n, 3n, 31n, -2n],
              [sym("stp-pre"), 4n, 5n, 31n, -2n],
              [sym("stp-pre"), 6n, 7n, 31n, -2n],
              [sym("stp-pre"), 9n, 30n, 31n, -2n],
              [sym("ldr-x"), 0n, 9n, 8n],
              [sym("mov-rr"), 1n, 9n],
              [sym("bl"), "rt_arena_unwind_to"],
              [sym("ldp-post"), 9n, 30n, 31n, 2n],
              [sym("ldp-post"), 6n, 7n, 31n, 2n],
              [sym("ldp-post"), 4n, 5n, 31n, 2n],
              [sym("ldp-post"), 2n, 3n, 31n, 2n],
              [sym("ldp-post"), 0n, 1n, 31n, 2n],
              [sym("lbl"), ".Lgo"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 9n, 8n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldr-x"), 16n, 9n, 0n],
              [sym("str-x"), 16n, 28n, 208n],
              [sym("ldp-off"), 29n, 16n, 9n, 1n],
              [sym("mov-rr"), 31n, 16n],
              [sym("ldr-x"), 16n, 9n, 24n],
              [sym("br"), 16n]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r191b-interproc-callee-chain",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191bp6a",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191bp6a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 8n, 0n],
              [sym("mov-rr"), 1n, 29n],
              [sym("bl"), "xfn_r191bp6b"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r191bp6b",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191bp6b"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_r191b_cb1"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ]
    ],
    [
      "a64-pos-r191b-mv-revive-after-sv-call",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191bp7a",
            0n,
            32n,
            null,
            [
              [sym("lbl"), "xfn_r191bp7a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("movz"), 10n, 7n, 0n],
              [sym("str-x"), 10n, 31n, 0n],
              [sym("movz"), 0n, 1n, 0n],
              [sym("mov-rr"), 1n, 31n],
              [sym("bl"), "rt_b_string_append"],
              [sym("bl"), "xfn_r191bp7m"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_r191b_cb1"],
              [sym("add-i"), 31n, 31n, 16n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r191bp7m",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191bp7m"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 8n, 0n],
              [sym("movz"), 1n, 16n, 0n],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ]
    ],
    [
      "a64-pos-r191b-blr-guarded-arity1",
      true,
      xavA64Dump(
        "xfn_r191bp8",
        [
          [sym("lbl"), "xfn_r191bp8"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("and-bm"), 17n, 0n, 0n, 2n],
          [sym("cmp-i"), 17n, 4n],
          [sym("bcond"), "ne", ".Lx"],
          [sym("ldur-x"), 17n, 0n, 12n],
          [sym("cmp-i"), 17n, 1n],
          [sym("bcond"), "ne", ".Lx"],
          [sym("mov-rr"), 9n, 0n],
          [sym("ldur-x"), 16n, 9n, 4n],
          [sym("mov-rr"), 2n, 29n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("blr"), 16n],
          [sym("lbl"), ".Lx"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191c-cd-own-spill-reload",
      true,
      xavA64Dump(
        "xfn_r191cp1",
        [
          [sym("lbl"), "xfn_r191cp1"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("bl"), "rt_b_car"],
          [sym("stur-x"), 11n, 29n, -16n],
          [sym("movz"), 11n, 7n, 0n],
          [sym("ldur-x"), 11n, 29n, -16n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191c-mv-fwd-tail-call",
      true,
      xavA64Dump(
        "xfn_r191cp2",
        [
          [sym("lbl"), "xfn_r191cp2"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("stur-x"), 0n, 29n, -16n],
          [sym("movz"), 1n, 0n, 0n],
          [sym("str-x"), 31n, 28n, 224n],
          [sym("bl"), "rt_call_clo"],
          [sym("ldr-x"), 16n, 28n, 224n],
          [sym("cmp-r"), 16n, 29n],
          [sym("bcond"), "ne", ".Ld"],
          [sym("ldr-x"), 16n, 29n, 0n],
          [sym("str-x"), 16n, 28n, 224n],
          [sym("lbl"), ".Ld"],
          [sym("add-i"), 31n, 31n, 16n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191c-rmv-valid-pair",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-o2",
        null,
        [
          sym("air-module"),
          sym("module"),
          [sym("attrs"), sym("target-independent")],
          [
            sym("func"),
            sym("rmv_pair"),
            [[sym("a"), sym("val"), [sym("fix")]], [sym("b"), sym("val"), [sym("fix")]]],
            sym("->"),
            [sym("val"), sym("val")],
            [sym("attrs"), sym("raw-mv"), sym("closed-world")],
            [
              sym("block"),
              sym("entry"),
              [[sym("a"), sym("val"), [sym("fix")]], [sym("b"), sym("val"), [sym("fix")]]],
              [sym("ret"), sym("a"), sym("b")]
            ]
          ],
          [
            sym("func"),
            sym("main"),
            null,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("loop-opt")],
            [
              sym("block"),
              sym("entry"),
              null,
              [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("i"), 1n]]],
              [sym("="), [sym("v1"), sym("val")], [sym("h.const"), [sym("i"), 2n]]],
              [
                sym("="),
                [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
                [sym("call"), [sym("sym"), sym("rmv_pair")], sym("v0"), sym("v1")],
                [sym("attr"), sym("mv-exact"), true],
                [
                  sym("attr"),
                  sym("abi"),
                  [[sym("raw-mv")], [sym("params"), "val", "val"], [sym("rets"), "val", "val"]]
                ]
              ],
              [sym("ret"), sym("r1")]
            ]
          ]
        ],
        [
          [
            "xfn_r191cp3a",
            0n,
            0n,
            null,
            [[sym("lbl"), "xfn_r191cp3a"], [sym("ret")]],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "rmv_pair"],
              [
                sym("tier2-v1"),
                [
                  sym("sig"),
                  [sym("params"), sym("val"), sym("val")],
                  [sym("rets"), sym("val"), sym("val")],
                  [sym("raw-mv")]
                ],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ],
          [
            "xfn_r191cp3b",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191cp3b"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 8n, 0n],
              [sym("movz"), 1n, 16n, 0n],
              [sym("bl"), "xfn_r191cp3a"],
              [sym("mov-rr"), 0n, 1n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ],
            null,
            [
              sym("ev"),
              1n,
              [sym("air-fn"), "main"],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params")], [sym("rets"), sym("val")], sym("legacy")],
                [sym("layout")],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191b / R287-1): call-clobbered-dead (`cd-m`, slot 33) laundering across `bl`/`blr`
 * for `x0..x15` (`e-caller-saved-x3-cons`, `e-x30-ret`, `e-store-heap`, `e-rt-launder-cons`, `bound-x1`/`x15`,
 * TC/FP store-base, load-base, `blr` roundtrip, closure-tail `br` forwarding, and stale MV `csel` revival).
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR191bCdCases() {
  const cbw = [
    "xfn_r191b_w",
    0n,
    0n,
    null,
    [
      [sym("lbl"), "xfn_r191b_w"],
      [sym("movz"), 0n, 8n, 0n],
      [sym("movz"), 1n, 16n, 0n],
      [sym("movz"), 2n, 24n, 0n],
      [sym("ret")]
    ]
  ];
  return [
    [
      "a64-neg-r191b-cd-x3-cons",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_01",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_01"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191b_w"],
              [sym("mov-rr"), 0n, 3n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191b-cd-x30-ret",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_02",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_02"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("ldr-x"), 3n, 29n, 8n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191b_w"],
              [sym("mov-rr"), 0n, 3n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ],
      "ret returns a call-clobbered dead register in x0"
    ],
    [
      "a64-neg-r191b-cd-store-heap",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_03",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_03"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 4n, 0n],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191b_w"],
              [sym("str-x"), 3n, 4n, 8n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ],
      "forbidden store of call-clobbered dead register to memory"
    ],
    [
      "a64-neg-r191b-cd-rt-launder",
      true,
      xavA64Dump(
        "xfn_r191b_04",
        [
          [sym("lbl"), "xfn_r191b_04"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("mov-rr"), 3n, 29n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("bl"), "rt_b_car"],
          [sym("mov-rr"), 0n, 3n],
          [sym("movz"), 1n, 7n, 0n],
          [sym("bl"), "rt_b_cons"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191b-cd-bound-x1",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_05",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_05"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 1n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191b_w"],
              [sym("mov-rr"), 0n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191b-cd-bound-x15",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_06",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_06"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 15n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191b_w"],
              [sym("mov-rr"), 0n, 15n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191b-cd-store-base-tc",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_07",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_07"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 1n, 28n],
              [sym("bl"), "xfn_r191b_w"],
              [sym("movz"), 2n, 0n, 0n],
              [sym("str-x"), 2n, 1n, 504n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ],
      "forbidden store through call-clobbered dead register x1"
    ],
    [
      "a64-neg-r191b-cd-store-base-fp",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_08",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_08"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 1n, 29n],
              [sym("bl"), "xfn_r191b_w"],
              [sym("movz"), 2n, 0n, 0n],
              [sym("str-x"), 2n, 1n, 8n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ],
      "forbidden store through call-clobbered dead register x1"
    ],
    [
      "a64-neg-r191b-cd-load-base",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_09",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_09"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 1n, 29n],
              [sym("bl"), "xfn_r191b_w"],
              [sym("ldr-x"), 0n, 1n, 8n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ],
      "memory load through call-clobbered dead register x1"
    ],
    [
      "a64-neg-r191b-cd-blr-x10",
      true,
      xavA64Dump(
        "xfn_r191b_10",
        [
          [sym("lbl"), "xfn_r191b_10"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("and-bm"), 17n, 0n, 0n, 2n],
          [sym("cmp-i"), 17n, 4n],
          [sym("bcond"), "ne", ".Lx"],
          [sym("mov-rr"), 9n, 0n],
          [sym("ldur-x"), 16n, 0n, 4n],
          [sym("mov-rr"), 10n, 29n],
          [sym("blr"), 16n],
          [sym("mov-rr"), 0n, 10n],
          [sym("movz"), 1n, 7n, 0n],
          [sym("bl"), "rt_b_cons"],
          [sym("lbl"), ".Lx"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191b-clo-tail-br-x1",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_11a",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_11a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 1n, 29n],
              [sym("bl"), "xfn_r191b_11b"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r191b_11b",
            0n,
            0n,
            null,
            [
              [sym("lbl"), "xfn_r191b_11b"],
              [sym("and-bm"), 17n, 0n, 0n, 2n],
              [sym("cmp-i"), 17n, 4n],
              [sym("bcond"), "ne", ".Lx"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 0n, 4n],
              [sym("br"), 16n],
              [sym("lbl"), ".Lx"],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "frame/stack/TC pointer passed in x1 to xfn_r191b_11b"
    ],
    [
      "a64-neg-r191b-cd-stale-mv-revive",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r191b_12a",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_12a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_r191b_12m"],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191b_w"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 3n, 4n, "eq"],
              [sym("csel"), 3n, 3n, 16n, "gt"],
              [sym("mov-rr"), 0n, 3n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r191b_12m",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_r191b_12m"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 8n, 0n],
              [sym("movz"), 1n, 16n, 0n],
              [sym("movz"), 2n, 24n, 0n],
              [sym("movz"), 3n, 32n, 0n],
              [sym("movz"), 16n, 4n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          cbw
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191c part A): stale-marker MV revival, non-x28 TC-copy count publication, unverified MV
 * pub/dead-lane pub, `raw-mv` param/lane/tailcall bypasses, inline catch-unwind TC-copy count, `blr` DLV bypass, and
 * catch-handler sticky bit-31 reload leaks.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR191cCasesA() {
  const nop = [
    "xfn_r191c_nop",
    0n,
    0n,
    null,
    [[sym("lbl"), "xfn_r191c_nop"], [sym("movz"), 0n, 7n, 0n], [sym("ret")]]
  ];
  const mkHdl = ((nm, hbody) => {
    return [
      sym("xa-air-a64-mir-dump"),
      "a64-test",
      null,
      null,
      [
        [
          nm,
          0n,
          32n,
          true,
          append(
            [
              [sym("lbl"), "xfn_c"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 144n],
              [sym("stp-off"), 20n, 19n, 29n, -3n],
              [sym("stp-off"), 22n, 21n, 29n, -5n],
              [sym("stp-off"), 24n, 23n, 29n, -7n],
              [sym("stur-x"), 25n, 29n, -72n],
              [sym("stp-d-off"), 9n, 8n, 29n, -11n],
              [sym("stp-d-off"), 11n, 10n, 29n, -13n],
              [sym("stp-d-off"), 13n, 12n, 29n, -15n],
              [sym("stp-d-off"), 15n, 14n, 29n, -17n],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191c_nop"],
              [sym("movz"), 2n, 0n, 0n],
              [sym("stp-pre"), 2n, 3n, 31n, -2n],
              [sym("ldr-x"), 1n, 28n, 208n],
              [sym("cbz"), 1n, ".Li"],
              [sym("add-i"), 2n, 1n, 32n],
              [sym("add-i12"), 0n, 28n, 15n],
              [sym("add-i"), 0n, 0n, 1952n],
              [sym("cmp-r"), 2n, 0n],
              [sym("bcond"), "cs", ".Lf"],
              [sym("b"), ".Lg"],
              [sym("lbl"), ".Li"],
              [sym("add-i12"), 2n, 28n, 2n],
              [sym("add-i"), 2n, 2n, 512n],
              [sym("lbl"), ".Lg"],
              [sym("stp-off"), 1n, 29n, 2n, 0n],
              [sym("mov-rr"), 0n, 31n],
              [sym("str-x"), 0n, 2n, 16n],
              [sym("adr-lbl"), 0n, ".Lh"],
              [sym("str-x"), 0n, 2n, 24n],
              [sym("str-x"), 2n, 28n, 208n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "rt_b_car"],
              [sym("ldr-x"), 16n, 28n, 208n],
              [sym("ldr-x"), 16n, 16n, 0n],
              [sym("str-x"), 16n, 28n, 208n],
              [sym("b"), ".Lj"],
              [sym("lbl"), ".Lh"]
            ],
            append(
              hbody,
              [
                [sym("ldp-off"), 20n, 19n, 29n, -3n],
                [sym("ldp-off"), 22n, 21n, 29n, -5n],
                [sym("ldp-off"), 24n, 23n, 29n, -7n],
                [sym("ldur-x"), 25n, 29n, -72n],
                [sym("ldp-d-off"), 9n, 8n, 29n, -11n],
                [sym("ldp-d-off"), 11n, 10n, 29n, -13n],
                [sym("ldp-d-off"), 13n, 12n, 29n, -15n],
                [sym("ldp-d-off"), 15n, 14n, 29n, -17n],
                [sym("lbl"), ".Lj"],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")],
                [sym("lbl"), ".Lf"],
                [sym("bl"), "rt_err_catch_depth"],
                [sym("brk"), 0n]
              ]
            )
          )
        ],
        nop
      ]
    ];
  });
  const mkRmv = ((pTys, calleeIns, callerIns) => {
    return [
      sym("xa-air-a64-mir-dump"),
      "a64-o2",
      null,
      [
        sym("air-module"),
        sym("module"),
        [sym("attrs"), sym("target-independent")],
        [
          sym("func"),
          sym("rmv_fn"),
          pTys,
          sym("->"),
          [sym("val"), sym("val")],
          [sym("attrs"), sym("raw-mv"), sym("closed-world")],
          [
            sym("block"),
            sym("entry"),
            pTys,
            [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("i"), 1n]]],
            [sym("="), [sym("v1"), sym("val")], [sym("h.const"), [sym("i"), 2n]]],
            [sym("ret"), sym("v0"), sym("v1")]
          ]
        ],
        [
          sym("func"),
          sym("main"),
          null,
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("loop-opt")],
          [
            sym("block"),
            sym("entry"),
            null,
            [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("i"), 0n]]],
            [sym("ret"), sym("v0")]
          ]
        ]
      ],
      [
        [
          "xfn_rmv_c",
          0n,
          16n,
          null,
          cons([sym("lbl"), "xfn_rmv_c"], calleeIns),
          null,
          [
            sym("ev"),
            1n,
            [sym("air-fn"), "rmv_fn"],
            [
              sym("tier2-v1"),
              [
                sym("sig"),
                cons(sym("params"), ((xavListLen(pTys) === 1n) ? [sym("val")] : [sym("val"), sym("val")])),
                [sym("rets"), sym("val"), sym("val")],
                [sym("raw-mv")]
              ],
              (
                (xavListLen(pTys) === 1n)
                  ? [sym("layout"), [0n, sym("val"), sym("gpr"), 0n]]
                  : [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]]
              ),
              0n,
              0n,
              [sym("entry-copy"), 0n, 0n],
              [sym("calls")]
            ]
          ]
        ],
        [
          "xfn_rmv_m",
          0n,
          16n,
          null,
          cons([sym("lbl"), "xfn_rmv_m"], callerIns),
          null,
          [
            sym("ev"),
            1n,
            [sym("air-fn"), "main"],
            [
              sym("tier2-v1"),
              [sym("sig"), [sym("params")], [sym("rets"), sym("val")], sym("legacy")],
              [sym("layout")],
              0n,
              0n,
              [sym("entry-copy"), 0n, 0n],
              [sym("calls")]
            ]
          ]
        ]
      ]
    ];
  });
  return [
    [
      "a64-neg-r191c-stale-marker-same-depth",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c01m",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c01m"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_c01f1"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_c01f2"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_c01f1",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c01f1"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_c01g"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_c01g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c01g"],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("str-x"), 29n, 28n, 224n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_c01f2",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c01f2"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191c_nop"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 3n, 4n, "eq"],
              [sym("csel"), 3n, 3n, 16n, "gt"],
              [sym("mov-rr"), 0n, 3n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          nop
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-root-entry-mv-revive",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c02",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c02"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191c_nop"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 3n, 4n, "eq"],
              [sym("csel"), 3n, 3n, 16n, "gt"],
              [sym("mov-rr"), 0n, 3n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          nop
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-callee-count-tc-copy",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c03",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c03"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_c03p"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 3n, 4n, "eq"],
              [sym("csel"), 3n, 3n, 16n, "gt"],
              [sym("mov-rr"), 0n, 3n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_c03p",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c03p"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 8n, 0n],
              [sym("mov-rr"), 5n, 28n],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 5n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
    ],
    [
      "a64-neg-r191c-unverified-mv-pub-ret",
      true,
      xavA64Dump(
        "xfn_c04",
        [
          [sym("lbl"), "xfn_c04"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ldr-x"), 16n, 29n, 0n],
          [sym("str-x"), 16n, 28n, 224n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "ret returns after unverified multi-value marker [x28 + 224] publication"
    ],
    [
      "a64-neg-r191c-mv-pub-dead-lane",
      true,
      xavA64Dump(
        "xfn_c05",
        [
          [sym("lbl"), "xfn_c05"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("bl"), "rt_b_car"],
          [sym("movz"), 16n, 4n, 0n],
          [sym("str-x"), 16n, 28n, 216n],
          [sym("ldr-x"), 16n, 29n, 0n],
          [sym("str-x"), 16n, 28n, 224n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "ret returns a call-clobbered dead register in x1"
    ],
    [
      "a64-neg-r191c-rmv-x29-param-exploit",
      true,
      mkRmv([[sym("a"), sym("val"), [sym("fix")]], [sym("b"), sym("val"), [sym("fix")]]], [[sym("movz"), 0n, 8n, 0n], [sym("ret")]], [
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("movz"), 0n, 8n, 0n],
        [sym("mov-rr"), 1n, 29n],
        [sym("bl"), "xfn_rmv_c"],
        [sym("mov-rr"), 0n, 1n],
        [sym("movz"), 1n, 7n, 0n],
        [sym("bl"), "rt_b_cons"],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "frame/stack/TC pointer passed in x1 to xfn_rmv_c"
    ],
    [
      "a64-neg-r191c-rmv-cd-dead-param",
      true,
      mkRmv([[sym("a"), sym("val"), [sym("fix")]], [sym("b"), sym("val"), [sym("fix")]]], [[sym("movz"), 0n, 8n, 0n], [sym("ret")]], [
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("movz"), 0n, 8n, 0n],
        [sym("bl"), "rt_b_car"],
        [sym("bl"), "xfn_rmv_c"],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "call-clobbered dead register passed in x1 to xfn_rmv_c"
    ],
    [
      "a64-neg-r191c-rmv-pointer-lane1",
      true,
      mkRmv([[sym("a"), sym("val"), [sym("fix")]]], [[sym("movz"), 0n, 8n, 0n], [sym("mov-rr"), 1n, 29n], [sym("ret")]], [
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("movz"), 0n, 8n, 0n],
        [sym("bl"), "xfn_rmv_c"],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "ret returns a frame/stack/TC pointer in x1"
    ],
    [
      "a64-neg-r191c-rmv-tailcall-legacy",
      true,
      mkRmv([[sym("a"), sym("val"), [sym("fix")]]], [[sym("b"), "xfn_rmv_m"]], [[sym("movz"), 0n, 8n, 0n], [sym("ret")]]),
      "raw-mv function tail-transfers to target xfn_rmv_m that does not return all required GPR lanes"
    ],
    [
      "a64-neg-r191c-catch-tail-tc-copy-cnt8",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c06",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c06"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191c_nop"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("movz"), 0n, 8n, 0n],
              [sym("ldr-x"), 9n, 28n, 208n],
              [sym("cbz"), 9n, "rt_unwind_return"],
              [sym("movz"), 16n, 1n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("mov-rr"), 12n, 28n],
              [sym("movz"), 13n, 8n, 0n],
              [sym("str-x"), 13n, 12n, 216n],
              [sym("ldr-x"), 16n, 9n, 8n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldr-x"), 16n, 9n, 0n],
              [sym("str-x"), 16n, 28n, 208n],
              [sym("ldp-off"), 29n, 16n, 9n, 1n],
              [sym("mov-rr"), 31n, 16n],
              [sym("ldr-x"), 16n, 9n, 24n],
              [sym("br"), 16n]
            ]
          ],
          nop
        ]
      ],
      "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
    ],
    [
      "a64-neg-r191c-catch-tail-tcplus8-cnt8",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c07",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c07"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191c_nop"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("movz"), 0n, 8n, 0n],
              [sym("ldr-x"), 9n, 28n, 208n],
              [sym("cbz"), 9n, "rt_unwind_return"],
              [sym("movz"), 16n, 1n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("add-i"), 12n, 28n, 8n],
              [sym("movz"), 13n, 8n, 0n],
              [sym("str-x"), 13n, 12n, 208n],
              [sym("ldr-x"), 16n, 9n, 8n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldr-x"), 16n, 9n, 0n],
              [sym("str-x"), 16n, 28n, 208n],
              [sym("ldp-off"), 29n, 16n, 9n, 1n],
              [sym("mov-rr"), 31n, 16n],
              [sym("ldr-x"), 16n, 9n, 24n],
              [sym("br"), 16n]
            ]
          ],
          nop
        ]
      ],
      "forbidden MV count/marker store through non-x28 TC copy [x28 + 216]"
    ],
    [
      "a64-neg-r191c-blr-dlv-x1-arity2",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c08",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c08"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("stp-off"), 20n, 19n, 31n, 0n],
              [sym("mov-rr"), 19n, 0n],
              [sym("mov-rr"), 1n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_r191c_nop"],
              [sym("and-bm"), 17n, 19n, 0n, 2n],
              [sym("cmp-i"), 17n, 4n],
              [sym("bcond"), "ne", ".Lx"],
              [sym("ldur-x"), 17n, 19n, 12n],
              [sym("cmp-i"), 17n, 2n],
              [sym("bcond"), "ne", ".Lx"],
              [sym("mov-rr"), 9n, 19n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("blr"), 16n],
              [sym("lbl"), ".Lx"],
              [sym("ldr-x"), 16n, 28n, 224n],
              [sym("ldp-off"), 20n, 19n, 31n, 0n],
              [sym("add-i"), 31n, 31n, 16n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          nop
        ]
      ],
      "frame/stack/TC pointer passed in x1 to closure call blr"
    ],
    [
      "a64-neg-r191c-blr-dlv-dead-mv-load",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c09",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c09"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("stp-off"), 20n, 19n, 31n, 0n],
              [sym("mov-rr"), 19n, 0n],
              [sym("mov-rr"), 1n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_r191c_nop"],
              [sym("and-bm"), 17n, 19n, 0n, 2n],
              [sym("cmp-i"), 17n, 4n],
              [sym("bcond"), "ne", ".Lx"],
              [sym("ldur-x"), 17n, 19n, 12n],
              [sym("cmp-i"), 17n, 2n],
              [sym("bcond"), "ne", ".Lx"],
              [sym("mov-rr"), 9n, 19n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("blr"), 16n],
              [sym("lbl"), ".Lx"],
              [sym("ldp-off"), 20n, 19n, 31n, 0n],
              [sym("add-i"), 31n, 31n, 16n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Ld"],
              [sym("ldr-x"), 16n, 28n, 224n],
              [sym("ret")]
            ]
          ],
          nop
        ]
      ],
      "frame/stack/TC pointer passed in x1 to closure call blr"
    ],
    [
      "a64-neg-r191c-handler-reload-bit8-ldr",
      true,
      mkHdl("xfn_c", [
        [sym("ldr-x"), 4n, 31n, 8n],
        [sym("mov-rr"), 0n, 4n],
        [sym("movz"), 1n, 7n, 0n],
        [sym("bl"), "rt_b_cons"]
      ]),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-handler-reload-bit8-ldp",
      true,
      mkHdl("xfn_c", [
        [sym("ldp-off"), 5n, 4n, 31n, 0n],
        [sym("mov-rr"), 0n, 4n],
        [sym("movz"), 1n, 7n, 0n],
        [sym("bl"), "rt_b_cons"]
      ]),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-handler-reload-bit8-fp",
      true,
      mkHdl("xfn_c", [
        [sym("ldr-d"), 0n, 31n, 8n],
        [sym("fmov-xd"), 4n, 0n],
        [sym("mov-rr"), 0n, 4n],
        [sym("movz"), 1n, 7n, 0n],
        [sym("bl"), "rt_b_cons"]
      ]),
      "call-clobbered dead register escapes into an FP/SIMD register"
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191c part B): callee-planted pointers in x1..x15, non-argument entry registers x8..x18,
 * `rt_tail_guard` argument forwarding (`x0..x7`), and `x30` (LR) leaks.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR191cCasesB() {
  const nop = [
    "xfn_r191c_n2",
    0n,
    0n,
    null,
    [[sym("lbl"), "xfn_r191c_n2"], [sym("movz"), 0n, 7n, 0n], [sym("ret")]]
  ];
  const rd = [
    "xfn_r191c_rd",
    0n,
    32n,
    true,
    [
      [sym("lbl"), "xfn_r191c_rd"],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n],
      [sym("movz"), 1n, 7n, 0n],
      [sym("bl"), "rt_b_cons"],
      [sym("ldp-post"), 29n, 30n, 31n, 2n],
      [sym("ret")]
    ]
  ];
  const mkF1 = ((nm, reg, srcIns) => {
    return [
      sym("xa-air-a64-mir-dump"),
      "a64-test",
      null,
      null,
      [
        [
          nm,
          0n,
          32n,
          true,
          [
            [sym("lbl"), nm],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("movz"), reg, 0n, 0n],
            [sym("movz"), 0n, 7n, 0n],
            [sym("bl"), "xfn_c_lk"],
            [sym("mov-rr"), 0n, reg],
            [sym("movz"), 1n, 7n, 0n],
            [sym("bl"), "rt_b_cons"],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ]
        ],
        [
          "xfn_c_lk",
          0n,
          32n,
          true,
          [[sym("lbl"), "xfn_c_lk"], srcIns, [sym("movz"), 0n, 7n, 0n], [sym("ret")]]
        ]
      ]
    ];
  });
  const mkF2 = ((nm, reg) => {
    return [
      sym("xa-air-a64-mir-dump"),
      "a64-test",
      null,
      null,
      [
        [
          nm,
          0n,
          32n,
          true,
          [
            [sym("lbl"), nm],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("mov-rr"), reg, 29n],
            [sym("movz"), 0n, 7n, 0n],
            [sym("bl"), "xfn_c_r2"],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ]
        ],
        [
          "xfn_c_r2",
          0n,
          32n,
          true,
          [
            [sym("lbl"), "xfn_c_r2"],
            [sym("stp-pre"), 29n, 30n, 31n, -2n],
            [sym("mov-rr"), 29n, 31n],
            [sym("mov-rr"), 0n, reg],
            [sym("movz"), 1n, 7n, 0n],
            [sym("bl"), "rt_b_cons"],
            [sym("ldp-post"), 29n, 30n, 31n, 2n],
            [sym("ret")]
          ]
        ]
      ]
    ];
  });
  return [
    [
      "a64-neg-r191c-callee-x29-in-x3",
      true,
      mkF1("xfn_c10", 3n, [sym("mov-rr"), 3n, 29n]),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-callee-sp-in-x3",
      true,
      mkF1("xfn_c11", 3n, [sym("mov-rr"), 3n, 31n]),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-callee-tc-in-x3",
      true,
      mkF1("xfn_c12", 3n, [sym("add-i"), 3n, 28n, 0n]),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-callee-x29-in-x8",
      true,
      mkF1("xfn_c13", 8n, [sym("mov-rr"), 8n, 29n]),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-callee-x29-in-x15",
      true,
      mkF1("xfn_c14", 15n, [sym("mov-rr"), 15n, 29n]),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-callee-x29-in-x1-ret",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c15",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c15"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 1n, 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_c15l"],
              [sym("mov-rr"), 0n, 1n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_c15l",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_c15l"], [sym("mov-rr"), 1n, 29n], [sym("movz"), 0n, 7n, 0n], [sym("ret")]]
          ]
        ]
      ],
      "ret returns a call-clobbered dead register in x0"
    ],
    [
      "a64-neg-r191c-callee-x29-in-x3-store",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c16",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c16"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("stp-off"), 20n, 19n, 31n, 0n],
              [sym("mov-rr"), 19n, 0n],
              [sym("movz"), 3n, 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_c16l"],
              [sym("str-x"), 3n, 19n, 8n],
              [sym("ldp-off"), 20n, 19n, 31n, 0n],
              [sym("add-i"), 31n, 31n, 16n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_c16l",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_c16l"], [sym("mov-rr"), 3n, 29n], [sym("movz"), 0n, 7n, 0n], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store of call-clobbered dead register to memory"
    ],
    [
      "a64-neg-r191c-entry-x8-cons",
      true,
      mkF2("xfn_c17", 8n),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-entry-x10-cons",
      true,
      mkF2("xfn_c18", 10n),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-entry-x15-cons",
      true,
      mkF2("xfn_c19", 15n),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-root-entry-x18-cons",
      true,
      xavA64Dump(
        "xfn_c20",
        [
          [sym("lbl"), "xfn_c20"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("mov-rr"), 0n, 18n],
          [sym("movz"), 1n, 7n, 0n],
          [sym("bl"), "rt_b_cons"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-tailguard-x29",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c21",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c21"],
              [sym("adr-lbl"), 10n, "xfn_r191c_rd"],
              [sym("movz"), 11n, 1n, 0n],
              [sym("mov-rr"), 0n, 29n],
              [sym("b"), "rt_tail_guard"]
            ]
          ],
          rd
        ]
      ],
      "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
    ],
    [
      "a64-neg-r191c-tailguard-sp",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c22",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c22"],
              [sym("adr-lbl"), 10n, "xfn_r191c_rd"],
              [sym("movz"), 11n, 1n, 0n],
              [sym("mov-rr"), 0n, 31n],
              [sym("b"), "rt_tail_guard"]
            ]
          ],
          rd
        ]
      ],
      "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
    ],
    [
      "a64-neg-r191c-tailguard-tc",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c23",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c23"],
              [sym("adr-lbl"), 10n, "xfn_r191c_rd"],
              [sym("movz"), 11n, 1n, 0n],
              [sym("mov-rr"), 0n, 28n],
              [sym("b"), "rt_tail_guard"]
            ]
          ],
          rd
        ]
      ],
      "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
    ],
    [
      "a64-neg-r191c-tailguard-bl-x29",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c24",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c24"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl"), 10n, "xfn_r191c_rd"],
              [sym("movz"), 11n, 1n, 0n],
              [sym("mov-rr"), 0n, 29n],
              [sym("bl"), "rt_tail_guard"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          rd
        ]
      ],
      "frame/stack/TC pointer passed in x0 to xfn_r191c_rd"
    ],
    [
      "a64-neg-r191c-tailguard-cd-dead-x0",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c25",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c25"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 3n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191c_n2"],
              [sym("adr-lbl"), 10n, "xfn_r191c_rd"],
              [sym("movz"), 11n, 1n, 0n],
              [sym("mov-rr"), 0n, 3n],
              [sym("bl"), "rt_tail_guard"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          rd,
          nop
        ]
      ],
      "call-clobbered dead register passed in x0 to xfn_r191c_rd"
    ],
    [
      "a64-neg-r191c-tailguard-clo-x1-x29",
      true,
      xavA64Dump(
        "xfn_c26",
        [
          [sym("lbl"), "xfn_c26"],
          [sym("and-bm"), 17n, 0n, 0n, 2n],
          [sym("cmp-i"), 17n, 4n],
          [sym("bcond"), "ne", ".Lx"],
          [sym("ldur-x"), 17n, 0n, 12n],
          [sym("cmp-i"), 17n, 2n],
          [sym("bcond"), "ne", ".Lx"],
          [sym("mov-rr"), 9n, 0n],
          [sym("ldur-x"), 10n, 9n, 4n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 1n, 29n],
          [sym("movz"), 11n, 2n, 0n],
          [sym("b"), "rt_tail_guard"],
          [sym("lbl"), ".Lx"],
          [sym("ret")]
        ]
      ),
      "frame/stack/TC pointer passed in x1 to rt_tail_guard"
    ],
    [
      "a64-neg-r191c-tailguard-clo-x1-sp",
      true,
      xavA64Dump(
        "xfn_c27",
        [
          [sym("lbl"), "xfn_c27"],
          [sym("and-bm"), 17n, 0n, 0n, 2n],
          [sym("cmp-i"), 17n, 4n],
          [sym("bcond"), "ne", ".Lx"],
          [sym("ldur-x"), 17n, 0n, 12n],
          [sym("cmp-i"), 17n, 2n],
          [sym("bcond"), "ne", ".Lx"],
          [sym("mov-rr"), 9n, 0n],
          [sym("ldur-x"), 10n, 9n, 4n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 1n, 31n],
          [sym("movz"), 11n, 2n, 0n],
          [sym("b"), "rt_tail_guard"],
          [sym("lbl"), ".Lx"],
          [sym("ret")]
        ]
      ),
      "frame/stack/TC pointer passed in x1 to rt_tail_guard"
    ],
    [
      "a64-neg-r191c-x30-leaf-ret",
      true,
      xavA64Dump("xfn_c28", [[sym("lbl"), "xfn_c28"], [sym("mov-rr"), 0n, 30n], [sym("ret")]]),
      "ret returns a frame/stack/TC pointer in x0"
    ],
    [
      "a64-neg-r191c-x30-direct-cons",
      true,
      xavA64Dump(
        "xfn_c29",
        [
          [sym("lbl"), "xfn_c29"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("mov-rr"), 0n, 30n],
          [sym("movz"), 1n, 7n, 0n],
          [sym("bl"), "rt_b_cons"],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "frame/stack/TC pointer passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-x30-across-call-cons",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c30",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c30"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 3n, 30n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191c_n2"],
              [sym("mov-rr"), 0n, 3n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          nop
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191c-x30-after-bl-ret",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_c31",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_c31"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_r191c_n2"],
              [sym("mov-rr"), 0n, 30n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          nop
        ]
      ],
      "ret returns a frame/stack/TC pointer in x0"
    ]
  ];
}

/**
 * Negative x86-64 policy fixtures (R191 LOW-4): forged raw immediates to `rt_fatal_str`, `rt_b_format_sexp`, `rt_b_car`,
 * `rt_err_expects`, `rt_err_arity_clo` and `rt_err_i64_val` (both `call` and tail `jmp`).
 */
/** @returns {readonly unknown[]} */
function xavPolNegR191Low4Cases() {
  return [
    [
      "v2-neg-r191-tail-fatal-str",
      true,
      xavPolDump(
        "xfn_r191_31",
        0n,
        [
          [0n, "xfn_r191_31"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 4194306n],
          [1n, 4n, 5n],
          [19n, 5n],
          [7n, "rt_fatal_str"]
        ]
      ),
      "non-user-callable runtime routine: rt_fatal_str"
    ],
    [
      "v2-neg-r191-tail-format-sexp",
      true,
      xavPolDump(
        "xfn_r191_32",
        0n,
        [
          [0n, "xfn_r191_32"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 4194306n],
          [1n, 4n, 5n],
          [19n, 5n],
          [7n, "rt_b_format_sexp"]
        ]
      ),
      "raw/unboxed value passed in rdi to rt_b_format_sexp"
    ],
    [
      "v2-neg-r191-tail-car-raw",
      true,
      xavPolDump(
        "xfn_r191_33",
        0n,
        [
          [0n, "xfn_r191_33"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 4194306n],
          [1n, 4n, 5n],
          [19n, 5n],
          [7n, "rt_b_car"]
        ]
      ),
      "raw/unboxed value passed in rdi to rt_b_car"
    ],
    [
      "v2-neg-r191-call-car-raw",
      true,
      xavPolDump(
        "xfn_r191_34",
        0n,
        [
          [0n, "xfn_r191_34"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 4194306n],
          [9n, "rt_b_car"],
          [1n, 4n, 5n],
          [19n, 5n],
          [21n]
        ]
      ),
      "raw/unboxed value passed in rdi to rt_b_car"
    ],
    [
      "v2-neg-r191-err-expects-forged",
      true,
      xavPolDump(
        "xfn_r191_35",
        0n,
        [
          [0n, "xfn_r191_35"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 4194306n],
          [4n, 6n, 4194306n],
          [9n, "rt_err_expects"]
        ]
      ),
      "non-user-callable runtime routine: rt_err_expects"
    ],
    [
      "v2-neg-r191-err-arity-clo-rsp",
      true,
      xavPolDump(
        "xfn_r191_36",
        0n,
        [
          [0n, "xfn_r191_36"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [1n, 7n, 4n],
          [4n, 6n, 0n],
          [9n, "rt_err_arity_clo"]
        ]
      ),
      "non-user-callable runtime routine: rt_err_arity_clo"
    ],
    [
      "v2-neg-r191-err-i64-val-raw",
      true,
      xavPolDump(
        "xfn_r191_37",
        0n,
        [
          [0n, "xfn_r191_37"],
          [18n, 5n],
          [1n, 5n, 4n],
          [20n, 0n],
          [4n, 7n, 4194309n],
          [9n, "rt_err_i64_val"]
        ]
      ),
      "raw/unboxed value passed in rdi to rt_err_i64_val"
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191d HIGH-1 & HIGH-2 & LOW-2/3): MV publication obligation stickiness across calls,
 * count re-stores, tail transfers, fps-without-fr relay, post-forward lane overwrites, unaligned `ldp-off` reloads of
 * own-stack `cd`-dead spills, FP stores to `[x28 + 224]`, and Tier A cross-unit dead-lane calls.
 */
/** @returns {readonly unknown[]} */
function xavA64NegR191dCasesA() {
  const pub = [
    "xfn_d_pub",
    0n,
    32n,
    true,
    [
      [sym("lbl"), "xfn_d_pub"],
      [sym("movz"), 0n, 7n, 0n],
      [sym("movz"), 1n, 7n, 0n],
      [sym("movz"), 2n, 7n, 0n],
      [sym("movz"), 3n, 7n, 0n],
      [sym("movz"), 4n, 7n, 0n],
      [sym("movz"), 5n, 7n, 0n],
      [sym("movz"), 6n, 7n, 0n],
      [sym("movz"), 7n, 7n, 0n],
      [sym("movz"), 16n, 8n, 0n],
      [sym("str-x"), 16n, 28n, 216n],
      [sym("str-x"), 29n, 28n, 224n],
      [sym("ret")]
    ]
  ];
  const pl = [
    "xfn_d_pl",
    0n,
    32n,
    true,
    [
      [sym("lbl"), "xfn_d_pl"],
      [sym("mov-rr"), 1n, 29n],
      [sym("mov-rr"), 3n, 29n],
      [sym("movz"), 0n, 7n, 0n],
      [sym("ret")]
    ]
  ];
  return [
    [
      "a64-neg-r191d-mv-fps-nofr-relay",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d01",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d01"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("bl"), "xfn_d_pub"],
              [sym("mov-rr"), 1n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pub
        ]
      ],
      "call before frame pointer x29 is set up"
    ],
    [
      "a64-neg-r191d-mv-count-restore",
      true,
      xavA64Dump(
        "xfn_d02",
        [
          [sym("lbl"), "xfn_d02"],
          [sym("movz"), 16n, 1n, 0n],
          [sym("str-x"), 16n, 28n, 216n],
          [sym("str-x"), 29n, 28n, 224n],
          [sym("movz"), 16n, 8n, 0n],
          [sym("str-x"), 16n, 28n, 216n],
          [sym("mov-rr"), 1n, 31n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ret")]
        ]
      ),
      "ret returns a frame/stack/TC pointer in x1"
    ],
    [
      "a64-neg-r191d-mv-pub-then-bl",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d03",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d03"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 9n, 29n, 0n],
              [sym("str-x"), 9n, 28n, 224n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_d_pl"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pl
        ]
      ],
      "ret returns a call-clobbered dead register in x1"
    ],
    [
      "a64-neg-r191d-mv-badpub-then-bl",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d04",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d04"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("mov-rr"), 6n, 29n],
              [sym("ldr-x"), 5n, 6n, 0n],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("str-x"), 5n, 28n, 224n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_d_pl"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pl
        ]
      ],
      "ret returns after unverified multi-value marker [x28 + 224] publication"
    ],
    [
      "a64-neg-r191d-mv-pub-then-tail",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d05",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d05"],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("str-x"), 29n, 28n, 224n],
              [sym("b"), "xfn_d_pl"]
            ]
          ],
          pl
        ]
      ],
      "tail branch to xfn_d_pl after unchecked multi-value marker [x28 + 224] publication"
    ],
    [
      "a64-neg-r191d-mv-fwd-then-overwrite",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d06",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d06"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_d_pub"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("bcond"), "ne", ".Lnf"],
              [sym("ldr-x"), 9n, 29n, 0n],
              [sym("str-x"), 9n, 28n, 224n],
              [sym("mov-rr"), 1n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lnf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pub
        ]
      ],
      "ret returns a frame/stack/TC pointer in x1"
    ],
    [
      "a64-neg-r191d-unaligned-ldp-cd",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d07",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d07"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("movz"), 7n, 7n, 0n],
              [sym("stur-x"), 7n, 29n, -24n],
              [sym("stur-x"), 7n, 29n, -8n],
              [sym("stur-x"), 7n, 29n, -32n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_d_pl"],
              [sym("stur-x"), 3n, 29n, -16n],
              [sym("sub-i"), 5n, 29n, 20n],
              [sym("ldp-off"), 1n, 2n, 5n, 0n],
              [sym("mov-rr"), 0n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pl
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191d-strd-mv-marker",
      true,
      xavA64Dump(
        "xfn_d08",
        [
          [sym("lbl"), "xfn_d08"],
          [sym("movz"), 5n, 7n, 0n],
          [sym("fmov-dx"), 0n, 5n],
          [sym("str-d"), 0n, 28n, 224n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ret")]
        ]
      ),
      "forbidden non-qword-GPR store to MV count/marker [x28 + 224]"
    ],
    [
      "a64-neg-r191d-tier-a-cross-unit-dlv",
      null,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d09",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d09"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_d_pub"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn:ext_other"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pub
        ]
      ],
      "call-clobbered dead register passed in x1 to xfn:ext_other"
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191d MED-2 & LOW-1 mutant killers): cross-call static-label taint (`xstr`, code label,
 * FP `d1` round trip, identity-function laundering) plus pins killing Mg (`x30` in `all-ptr-mask`), Ml (own-stack
 * `cd` spill marking), and Mq (publisher call clearing `mv-clean`).
 */
/** @returns {readonly unknown[]} */
function xavA64NegR191dCasesB() {
  const pub = [
    "xfn_d_pub2",
    0n,
    32n,
    true,
    [
      [sym("lbl"), "xfn_d_pub2"],
      [sym("movz"), 0n, 7n, 0n],
      [sym("movz"), 1n, 7n, 0n],
      [sym("movz"), 2n, 7n, 0n],
      [sym("movz"), 3n, 7n, 0n],
      [sym("movz"), 4n, 7n, 0n],
      [sym("movz"), 5n, 7n, 0n],
      [sym("movz"), 6n, 7n, 0n],
      [sym("movz"), 7n, 7n, 0n],
      [sym("movz"), 16n, 8n, 0n],
      [sym("str-x"), 16n, 28n, 216n],
      [sym("str-x"), 29n, 28n, 224n],
      [sym("ret")]
    ]
  ];
  const pl = [
    "xfn_d_pl2",
    0n,
    32n,
    true,
    [[sym("lbl"), "xfn_d_pl2"], [sym("mov-rr"), 1n, 29n], [sym("movz"), 0n, 7n, 0n], [sym("ret")]]
  ];
  return [
    [
      "a64-neg-r191d-sa-callee-literal-store",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d10",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d10"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_d10a"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_d10a",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_d10a"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191d-sa-callee-code-store",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d11",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d11"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_d11a"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("str-x"), 5n, 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_d11a",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_d11a"], [sym("adr-lbl"), 0n, "xfn_d11"], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191d-sa-callee-fp-d1-store",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d12",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d12"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_d12a"],
              [sym("fmov-xd"), 4n, 1n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("str-x"), 5n, 4n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_d12a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d12a"],
              [sym("adr-lbl"), 2n, "xfn_d12"],
              [sym("fmov-dx"), 1n, 2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x4"
    ],
    [
      "a64-neg-r191d-sa-id-launder-store",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d13",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d13"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_d13_id"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_d13_id", 0n, 32n, true, [[sym("lbl"), "xfn_d13_id"], [sym("ret")]]]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191d-x30-fmov-mg",
      true,
      xavA64Dump(
        "xfn_d14",
        [[sym("lbl"), "xfn_d14"], [sym("fmov-dx"), 0n, 30n], [sym("fmov-xd"), 0n, 0n], [sym("ret")]]
      ),
      "forbidden move of TC/frame/stack pointer into FP/SIMD register"
    ],
    [
      "a64-neg-r191d-cd-own-spill-reload-ml",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d15",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d15"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_d_pl2"],
              [sym("stur-x"), 3n, 29n, -16n],
              [sym("ldur-x"), 0n, 29n, -16n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pl
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ],
    [
      "a64-neg-r191d-pub-clears-mvclean-mq",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_d16",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_d16"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_d_pub2"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_d_pl2"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("mov-rr"), 0n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("bl"), "rt_b_cons"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pub,
          pl
        ]
      ],
      "call-clobbered dead register passed in x0 to rt_b_cons"
    ]
  ];
}

/**
 * Positive AArch64 fixtures (R191d): clean verified MV forward (writing clean x0 only) and clean static-literal read
 * across a call return.
 */
/** @returns {readonly unknown[]} */
function xavA64R191dPosCases() {
  return [
    [
      "a64-pos-r191d-mv-fwd-clean",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_dp01",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_dp01"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_dp01g"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("bcond"), "ne", ".Lnf"],
              [sym("ldr-x"), 9n, 29n, 0n],
              [sym("str-x"), 9n, 28n, 224n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lnf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_dp01g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_dp01g"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("movz"), 2n, 7n, 0n],
              [sym("movz"), 3n, 7n, 0n],
              [sym("movz"), 4n, 7n, 0n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("movz"), 6n, 7n, 0n],
              [sym("movz"), 7n, 7n, 0n],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("str-x"), 29n, 28n, 224n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r191d-sa-callee-literal-read",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_dp02",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_dp02"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_dp02a"],
              [sym("ldur-x"), 0n, 0n, -2n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_dp02a",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_dp02a"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191e LOW-2 mutant killers & MED-1): MV forward tail/count/join/blr pins (killing N03,
 * N04, N06, N23), `ubnd` range-check split-rebuild pins (MED-1 / N18), `gp` deref (N20), and `csa` spill reload (N22).
 */
/** @returns {readonly unknown[]} */
function xavA64NegR191eCasesA() {
  const pub = [
    "xfn_e_pub",
    0n,
    32n,
    true,
    [
      [sym("lbl"), "xfn_e_pub"],
      [sym("movz"), 0n, 7n, 0n],
      [sym("movz"), 1n, 7n, 0n],
      [sym("movz"), 2n, 7n, 0n],
      [sym("movz"), 3n, 7n, 0n],
      [sym("movz"), 4n, 7n, 0n],
      [sym("movz"), 5n, 7n, 0n],
      [sym("movz"), 6n, 7n, 0n],
      [sym("movz"), 7n, 7n, 0n],
      [sym("movz"), 16n, 8n, 0n],
      [sym("str-x"), 16n, 28n, 216n],
      [sym("str-x"), 29n, 28n, 224n],
      [sym("ret")]
    ]
  ];
  return [
    [
      "a64-neg-r191e-mv-fwd-tail-n03",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e01",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e01"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_e_pub"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("bcond"), "ne", ".Lnf"],
              [sym("ldr-x"), 9n, 29n, 0n],
              [sym("str-x"), 9n, 28n, 224n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("b"), "xfn_e01t"],
              [sym("lbl"), ".Lnf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pub,
          [
            "xfn_e01t",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_e01t"], [sym("mov-rr"), 1n, 29n], [sym("movz"), 0n, 7n, 0n], [sym("ret")]]
          ]
        ]
      ],
      "tail branch to xfn_e01t after unchecked multi-value marker [x28 + 224] publication"
    ],
    [
      "a64-neg-r191e-mv-fwd-cnt-restore-n04",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e02",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e02"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_e_pub"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("bcond"), "ne", ".Lnf"],
              [sym("ldr-x"), 9n, 29n, 0n],
              [sym("str-x"), 9n, 28n, 224n],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("add-i"), 1n, 31n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lnf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pub
        ]
      ],
      "ret returns a frame/stack/TC pointer in x1"
    ],
    [
      "a64-neg-r191e-mv-pub-then-blr-n06",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e03",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e03"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("ldr-x"), 9n, 29n, 0n],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("str-x"), 9n, 28n, 224n],
              [sym("and-bm"), 17n, 0n, 0n, 2n],
              [sym("cmp-i"), 17n, 4n],
              [sym("bcond"), "ne", ".Lx"],
              [sym("ldur-x"), 17n, 0n, 12n],
              [sym("cmp-i"), 17n, 1n],
              [sym("bcond"), "ne", ".Lx"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 0n, 4n],
              [sym("blr"), 16n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lx"],
              [sym("bl"), "rt_err_not_num"],
              [sym("brk"), 0n]
            ]
          ]
        ]
      ],
      "ret returns a call-clobbered dead register in x1"
    ],
    [
      "a64-neg-r191e-mv-fwd-onearm-join-n23",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e04",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e04"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_e_pub"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("bcond"), "ne", ".Lj"],
              [sym("ldr-x"), 9n, 29n, 0n],
              [sym("str-x"), 9n, 28n, 224n],
              [sym("lbl"), ".Lj"],
              [sym("mov-rr"), 1n, 29n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          pub
        ]
      ],
      "ret returns a frame/stack/TC pointer in x1"
    ],
    [
      "a64-neg-r191e-ubnd-split-rebuild-n18",
      true,
      xavA64Dump(
        "xfn_e05",
        [
          [sym("lbl"), "xfn_e05"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("ubfm"), 1n, 0n, 0n, 11n],
          [sym("ubfm"), 2n, 0n, 12n, 23n],
          [sym("ubfm"), 3n, 0n, 24n, 35n],
          [sym("cmp-i"), 1n, 4095n],
          [sym("bcond"), "hi", ".Lo"],
          [sym("cmp-i"), 2n, 4095n],
          [sym("bcond"), "hi", ".Lo"],
          [sym("cmp-i"), 3n, 4095n],
          [sym("bcond"), "hi", ".Lo"],
          [sym("orr-r-lsl"), 4n, 1n, 2n, 12n],
          [sym("orr-r-lsl"), 4n, 4n, 3n, 24n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 4n, -2n],
          [sym("lbl"), ".Lo"],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x4"
    ],
    [
      "a64-neg-r191e-ubnd-split-csa-n18b",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e06",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e06"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_e06a"],
              [sym("ubfm"), 1n, 0n, 0n, 11n],
              [sym("ubfm"), 2n, 0n, 12n, 23n],
              [sym("ubfm"), 3n, 0n, 24n, 35n],
              [sym("cmp-i"), 1n, 4095n],
              [sym("bcond"), "hi", ".Lo"],
              [sym("cmp-i"), 2n, 4095n],
              [sym("bcond"), "hi", ".Lo"],
              [sym("cmp-i"), 3n, 4095n],
              [sym("bcond"), "hi", ".Lo"],
              [sym("orr-r-lsl"), 4n, 1n, 2n, 12n],
              [sym("orr-r-lsl"), 4n, 4n, 3n, 24n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 4n, -2n],
              [sym("lbl"), ".Lo"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_e06a",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_e06a"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store through static code/data label address x4"
    ],
    [
      "a64-neg-r191e-gp-code-deref-n20",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e07",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e07"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_e07a"],
              [sym("ldr-x"), 1n, 0n, 0n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("str-x"), 5n, 1n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_e07a",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_e07a"], [sym("adr-lbl"), 0n, "xfn_e07"], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191e-csa-spill-reload-n22",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e08",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e08"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_e08a"],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("stur-x"), 0n, 29n, -16n],
              [sym("ldur-x"), 1n, 29n, -16n],
              [sym("add-i"), 31n, 31n, 16n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_e08a",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_e08a"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store through static code/data label address x1"
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191e MED-2): multi-level and tail-branch identity chains, deref and `rt_call_clo`
 * eligibility of callee-returned static addresses, TC extra-arg identity and roundtrip, `rt_b_car`/`rt_b_cdr`, and
 * downward parameter store.
 */
/** @returns {readonly unknown[]} */
function xavA64NegR191eCasesB() {
  const saA = [
    "xfn_e_sa",
    0n,
    32n,
    true,
    [[sym("lbl"), "xfn_e_sa"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
  ];
  const idG = ["xfn_e_idg", 0n, 32n, true, [[sym("lbl"), "xfn_e_idg"], [sym("ret")]]];
  return [
    [
      "a64-neg-r191e-sa-nested-id-2",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e09",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e09"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_e09f"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_e09f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e09f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_e_idg"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          idG
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191e-sa-nested-id-3",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e10",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e10"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_e10f"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_e10f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e10f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_e10f2"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_e10f2",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e10f2"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_e_idg"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          idG
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191e-sa-tail-id",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e11",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e11"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_e11f"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_e11f", 0n, 32n, true, [[sym("lbl"), "xfn_e11f"], [sym("b"), "xfn_e_idg"]]],
          idG
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191e-sa-csa-deref-store",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e12",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e12"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_e_sa"],
              [sym("ldur-x"), 1n, 0n, 6n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          saA
        ]
      ],
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191e-sa-csa-load-clo",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e13",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e13"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_e_sa"],
              [sym("ldur-x"), 0n, 0n, 6n],
              [sym("movz"), 1n, 0n, 0n],
              [sym("movz"), 2n, 0n, 0n],
              [sym("bl"), "rt_call_clo"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          saA
        ]
      ],
      "closure dispatcher rt_call_clo called with an unverified closure value in x0"
    ],
    [
      "a64-neg-r191e-sa-tc-extra-id",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e14",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e14"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("str-x"), 0n, 28n, 512n],
              [sym("bl"), "xfn_e14ld"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_e14ld",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_e14ld"], [sym("ldr-x"), 0n, 28n, 512n], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191e-sa-tc-roundtrip",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e15",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e15"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_e15w"],
              [sym("ldr-x"), 0n, 28n, 512n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_e15w",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e15w"],
              [sym("adr-lbl-add"), 5n, "xstr_7", 2n],
              [sym("str-x"), 5n, 28n, 512n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191e-sa-rt-car",
      true,
      xavA64Dump(
        "xfn_e16",
        [
          [sym("lbl"), "xfn_e16"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("bl"), "rt_b_car"],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 0n, -2n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191e-sa-rt-cdr",
      true,
      xavA64Dump(
        "xfn_e17",
        [
          [sym("lbl"), "xfn_e17"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("bl"), "rt_b_cdr"],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 0n, -2n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191e-sa-downward-store",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e18",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e18"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_e18w"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_e18w",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e18w"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_e18w (stores through parameter)"
    ],
    [
      "a64-neg-r191e-blr-clo-sa-spill-store",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_e19",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_e19"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("and-bm"), 16n, 0n, 0n, 2n],
              [sym("cmp-i"), 16n, 4n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("blr"), 16n],
              [sym("stur-x"), 0n, 29n, -8n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ldur-x"), 1n, 29n, -8n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, -2n],
              [sym("lbl"), ".Lf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          saA
        ]
      ],
      "forbidden store through static code/data label address x1"
    ]
  ];
}

/**
 * Positive AArch64 fixtures (R191e MED-1 N19 & LOW-3): exact-constant `ne`/`eq`/`cbz` clearing of `sa-m` and paired
 * spill taint isolation (`stp-off`/`ldp-off`) in call summaries.
 */
/** @returns {readonly unknown[]} */
function xavA64R191ePosCases() {
  return [
    [
      "a64-pos-r191e-sa-ne-const-clear-n19",
      true,
      xavA64Dump(
        "xfn_ep01",
        [
          [sym("lbl"), "xfn_ep01"],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("cmp-i"), 0n, 0n],
          [sym("bcond"), "ne", ".Lo"],
          [sym("add-r"), 4n, 1n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("str-x"), 5n, 4n, 0n],
          [sym("lbl"), ".Lo"],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191e-sa-eq-const-clear",
      true,
      xavA64Dump(
        "xfn_ep02",
        [
          [sym("lbl"), "xfn_ep02"],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("cmp-i"), 0n, 0n],
          [sym("bcond"), "eq", ".Leq"],
          [sym("b"), ".Lo"],
          [sym("lbl"), ".Leq"],
          [sym("add-r"), 4n, 1n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("str-x"), 5n, 4n, 0n],
          [sym("lbl"), ".Lo"],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191e-sa-cbz-const-clear",
      true,
      xavA64Dump(
        "xfn_ep03",
        [
          [sym("lbl"), "xfn_ep03"],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("cbz"), 0n, ".Lz"],
          [sym("b"), ".Lo"],
          [sym("lbl"), ".Lz"],
          [sym("add-r"), 4n, 1n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("str-x"), 5n, 4n, 0n],
          [sym("lbl"), ".Lo"],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191e-sa-pair-spill-iso",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_ep04",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ep04"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("bl"), "xfn_ep04f"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, 8n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_ep04f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ep04f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("ldur-x"), 2n, 0n, 8n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("stp-off"), 2n, 1n, 29n, -2n],
              [sym("ldp-off"), 2n, 1n, 29n, -2n],
              [sym("add-i"), 31n, 31n, 16n],
              [sym("mov-rr"), 0n, 2n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Build a caller-first `n`-deep call chain whose leaf generates a static string address (`xstr_7`), pinning linear
 * worklist convergence and fail-closed deep-chain propagation (R191f MED-3 / LOW-2, kills M08).
 */
// local
/** @param {bigint} i @param {bigint} n @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64R191fChainFns(i, n, acc) {
  if ((i > n)) {
    return acc;
  } else {
    const nm = ("xfn_fc_" + al_str(i));
    const nxt = ("xfn_fc_" + al_str(al_wrap((i + 1n))));
    const body = (
      (i === n)
        ? [[sym("lbl"), nm], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
        : [
          [sym("lbl"), nm],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("bl"), nxt],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
    );
    return xavA64R191fChainFns(al_wrap((i + 1n)), n, append(acc, [[nm, 0n, 32n, true, body]]));
  }
}

/**
 * Negative AArch64 fixtures (R191f MED-1, MED-2, MED-3 part A): FP loads through static addresses, unproven fake
 * vector element store, callee self-param deref, transitive FP filter, TC extra args, and high-half sinks/deref.
 */
/** @returns {readonly unknown[]} */
function xavA64NegR191fCasesA() {
  const saA = [
    "xfn_f_sa",
    0n,
    32n,
    true,
    [[sym("lbl"), "xfn_f_sa"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
  ];
  const stW = [
    "xfn_f_w",
    0n,
    32n,
    true,
    [
      [sym("lbl"), "xfn_f_w"],
      [sym("movz"), 5n, 7n, 0n],
      [sym("stur-x"), 5n, 0n, -2n],
      [sym("movz"), 0n, 7n, 0n],
      [sym("ret")]
    ]
  ];
  return [
    [
      "a64-neg-r191f-fp-load-static-base",
      true,
      xavA64Dump(
        "xfn_f01",
        [
          [sym("lbl"), "xfn_f01"],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("ldur-d"), 0n, 0n, 6n],
          [sym("fmov-xd"), 1n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("str-x"), 5n, 1n, 0n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191f-fp-load-q-static",
      true,
      xavA64Dump(
        "xfn_f02",
        [
          [sym("lbl"), "xfn_f02"],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("ldr-q"), 0n, 0n, 0n],
          [sym("fmov-xd"), 1n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("str-x"), 5n, 1n, 0n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191f-callee-fp-load-static",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f03",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f03"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_f03a"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("str-x"), 5n, 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f03a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f03a"],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("ldur-d"), 0n, 1n, 6n],
              [sym("fmov-xd"), 0n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-fake-vec-store-t32",
      true,
      xavA64Dump(
        "xfn_f04",
        [
          [sym("lbl"), "xfn_f04"],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("movz"), 2n, 16n, 0n],
          [sym("movz"), 1n, 0n, 0n],
          [sym("cmp-r-lsl"), 1n, 2n, 3n],
          [sym("bcond"), "cs", ".Lo"],
          [sym("add-i"), 3n, 0n, 11n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("str-rx"), 5n, 3n, 1n, 0n],
          [sym("lbl"), ".Lo"],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x3"
    ],
    [
      "a64-neg-r191f-callee-param-deref-t1",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f05",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f05"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_f05a"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("str-x"), 5n, 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_f05a", 0n, 32n, true, [[sym("lbl"), "xfn_f05a"], [sym("ldur-x"), 0n, 0n, 6n], [sym("ret")]]]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-callee-param-store-field-t1c",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f06",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f06"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_f06a"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f06a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f06a"],
              [sym("ldur-x"), 1n, 0n, 6n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("str-x"), 5n, 1n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_f06a (stores through parameter)"
    ],
    [
      "a64-neg-r191f-transitive-fp-t2",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f07",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f07"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("fmov-dx"), 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_f07m"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f07m",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f07m"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_f07f"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_f07f", 0n, 32n, true, [[sym("lbl"), "xfn_f07f"], [sym("fmov-xd"), 0n, 0n], [sym("ret")]]]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-tc-exact-store-t3",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f08",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f08"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("str-x"), 0n, 28n, 512n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_f08a"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f08a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f08a"],
              [sym("movz"), 1n, 7n, 0n],
              [sym("str-x"), 1n, 28n, 520n],
              [sym("ldr-x"), 0n, 28n, 512n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-tc-arg-storing-callee-t6",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f09",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f09"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("str-x"), 0n, 28n, 512n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_f09w"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f09w",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f09w"],
              [sym("ldr-x"), 1n, 28n, 512n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in tc to xfn_f09w (stores through parameter)"
    ],
    [
      "a64-neg-r191f-hi-half-storing-callee-t4",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f10",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f10"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("and-bm"), 16n, 0n, 0n, 2n],
              [sym("cmp-i"), 16n, 4n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("blr"), 16n],
              [sym("bl"), "xfn_f_w"],
              [sym("lbl"), ".Lf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          saA,
          stW
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_f_w (stores through parameter)"
    ],
    [
      "a64-neg-r191f-hi-half-direct-store-m16",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f11",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f11"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("and-bm"), 16n, 0n, 0n, 2n],
              [sym("cmp-i"), 16n, 4n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("blr"), 16n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("lbl"), ".Lf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          saA
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-hi-half-deref-store-t5",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f12",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f12"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("and-bm"), 16n, 0n, 0n, 2n],
              [sym("cmp-i"), 16n, 4n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("blr"), 16n],
              [sym("ldur-x"), 1n, 0n, 6n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("str-x"), 5n, 1n, 0n],
              [sym("lbl"), ".Lf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          saA
        ]
      ],
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191f-hi-half-load-clo-t5b",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f13",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f13"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("and-bm"), 16n, 0n, 0n, 2n],
              [sym("cmp-i"), 16n, 4n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("blr"), 16n],
              [sym("ldur-x"), 0n, 0n, 6n],
              [sym("movz"), 1n, 0n, 0n],
              [sym("movz"), 2n, 0n, 0n],
              [sym("bl"), "rt_call_clo"],
              [sym("lbl"), ".Lf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          saA
        ]
      ],
      "closure dispatcher rt_call_clo called with an unverified closure value in x0"
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191f MED-3 part B & LOW-1 mutant killers): `cs` bound-check laundering, MV-root TC
 * roundtrip, 2-level downward sink (M06), indirect closure sink (t26), callee own-literal deref (M01/M01b), FP
 * preservation across non-FP call (M17), FP arg downward sink (M19), `ldp` high-half preservation (M22), and 20-deep
 * caller-first chain (t8 / M08).
 */
/** @returns {readonly unknown[]} */
function xavA64NegR191fCasesB() {
  const saA = [
    "xfn_fb_sa",
    0n,
    32n,
    true,
    [[sym("lbl"), "xfn_fb_sa"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
  ];
  return [
    [
      "a64-neg-r191f-cs-index-launder-t9",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f14",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f14"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_f14a"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f14a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f14a"],
              [sym("cmp-r-lsl"), 0n, 1n, 3n],
              [sym("bcond"), "cs", ".Lo"],
              [sym("ret")],
              [sym("lbl"), ".Lo"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-mv-root-tc-roundtrip-t12",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f15",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f15"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_f15w"],
              [sym("ldr-x"), 0n, 28n, 216n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f15w",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f15w"],
              [sym("adr-lbl-add"), 5n, "xstr_7", 2n],
              [sym("str-x"), 5n, 28n, 216n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-two-level-sink-m06",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f16",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f16"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_f16m"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f16m",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f16m"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_f16w"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f16w",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f16w"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_f16m (stores through parameter)"
    ],
    [
      "a64-neg-r191f-indirect-sink-t26",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f17",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f17"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl"), 0n, "xfn_f17w"],
              [sym("movz"), 1n, 1n, 0n],
              [sym("movz"), 2n, 0n, 0n],
              [sym("movz"), 3n, 7n, 0n],
              [sym("bl"), "rt_alloc_clo"],
              [sym("and-bm"), 17n, 0n, 0n, 2n],
              [sym("cmp-i"), 17n, 4n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("ldur-x"), 17n, 0n, 12n],
              [sym("cmp-i"), 17n, 1n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("blr"), 16n],
              [sym("lbl"), ".Lf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f17w",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f17w"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x0 to closure call blr (stores through parameter)"
    ],
    [
      "a64-neg-r191f-callee-deref-own-lit-m01",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f18",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f18"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_f18a"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("str-x"), 5n, 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f18a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f18a"],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("ldur-x"), 0n, 1n, 6n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-callee-ldr-rx-lit-m01b",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f19",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f19"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_f19a"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("str-x"), 5n, 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f19a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f19a"],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("movz"), 2n, 0n, 0n],
              [sym("ldr-rx"), 0n, 1n, 2n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-fp-survives-nonfp-call-m17",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f20",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f20"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("fmov-dx"), 1n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_f20c"],
              [sym("fmov-xd"), 1n, 1n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_f20c", 0n, 32n, true, [[sym("lbl"), "xfn_f20c"], [sym("movz"), 0n, 7n, 0n], [sym("ret")]]]
        ]
      ],
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191f-fp-arg-storing-callee-m19",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f21",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f21"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("fmov-dx"), 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("bl"), "xfn_f21w"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f21w",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f21w"],
              [sym("fmov-xd"), 1n, 0n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in fp to xfn_f21w (stores through parameter)"
    ],
    [
      "a64-neg-r191f-ldp-keeps-hi-taint-m22",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f22",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f22"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("movz"), 2n, 7n, 0n],
              [sym("stp-off"), 2n, 2n, 29n, -2n],
              [sym("and-bm"), 17n, 0n, 0n, 2n],
              [sym("cmp-i"), 17n, 4n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("ldur-x"), 17n, 0n, 12n],
              [sym("cmp-i"), 17n, 0n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("blr"), 16n],
              [sym("ldp-off"), 2n, 3n, 29n, -2n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("lbl"), ".Lf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          saA
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-chain20-callerfirst-t8",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        cons(
          [
            "xfn_f23",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f23"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_fc_1"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          xavA64R191fChainFns(1n, 20n, null)
        )
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-cycle-wl-m08",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f24a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f24a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".La"],
              [sym("bl"), "xfn_f24b"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".La"],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f24b",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f24b"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lb"],
              [sym("bl"), "xfn_f24a"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lb"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_f24",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f24"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_f24b"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191f-hi-spill-reload-m16",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_f25",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_f25"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("and-bm"), 17n, 0n, 0n, 2n],
              [sym("cmp-i"), 17n, 4n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("ldur-x"), 17n, 0n, 12n],
              [sym("cmp-i"), 17n, 0n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("blr"), 16n],
              [sym("movz"), 2n, 7n, 0n],
              [sym("stur-x"), 2n, 29n, -8n],
              [sym("stur-w"), 0n, 29n, -8n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ldur-x"), 1n, 29n, -8n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, -2n],
              [sym("lbl"), ".Lf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          saA
        ]
      ],
      "forbidden store through static code/data label address x1"
    ]
  ];
}

/**
 * Positive AArch64 fixtures (R191f LOW-1 M12/M13 killers & MED-2 precision): `rt_w1d_vec_writable` `cbz` taint
 * clearing in both main and summary passes, and `:ok`/`:err` MV-discriminant clearing.
 */
/** @returns {readonly unknown[]} */
function xavA64R191fPosCases() {
  return [
    [
      "a64-pos-r191f-wr-drop-m12",
      true,
      xavA64Dump(
        "xfn_fp01",
        [
          [sym("lbl"), "xfn_fp01"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 16n],
          [sym("stur-x"), 19n, 29n, -8n],
          [sym("adr-lbl-add"), 19n, "xstr_7", 2n],
          [sym("sub-i"), 0n, 19n, 5n],
          [sym("bl"), "rt_w1d_vec_writable"],
          [sym("cbz"), 0n, ".Lo"],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 19n, 8n],
          [sym("lbl"), ".Lo"],
          [sym("movz"), 0n, 7n, 0n],
          [sym("ldur-x"), 19n, 29n, -8n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      )
    ],
    [
      "a64-pos-r191f-sum-wr-cbz-m13",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_fp02",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_fp02"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_fp02a"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, 8n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_fp02a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_fp02a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 16n],
              [sym("stur-x"), 19n, 29n, -8n],
              [sym("adr-lbl-add"), 19n, "xstr_7", 2n],
              [sym("sub-i"), 0n, 19n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbnz"), 0n, ".Lok"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ldur-x"), 19n, 29n, -8n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lok"],
              [sym("mov-rr"), 0n, 19n],
              [sym("ldur-x"), 19n, 29n, -8n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r191f-mv-ok-err-disc",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_fp03",
            0n,
            32n,
            null,
            [
              [sym("lbl"), "xfn_fp03"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_fp03a"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 101n, 0n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Le"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, 8n],
              [sym("lbl"), ".Le"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_fp03a",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_fp03a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lerr"],
              [sym("movz"), 0n, 101n, 0n],
              [sym("movz"), 1n, 16n, 0n],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lerr"],
              [sym("movz"), 0n, 100n, 0n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Build the 400-slot shift-loop body (descending `399->400 .. 0->1`) that exhausts per-function summary fuel (`x03`). */
// local
/** @param {bigint} k @param {bigint} lim @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64R191gShiftBody(k, lim, acc) {
  if ((k >= lim)) {
    return acc;
  } else {
    return xavA64R191gShiftBody(al_wrap((k + 1n)), lim, cons(
      [sym("ldr-x"), 3n, 31n, al_wrap((k * 8n))],
      cons([sym("str-x"), 3n, 31n, al_wrap((al_wrap((k + 1n)) * 8n))], acc)
    ));
  }
}

/** Build the zero-init prefix of the 400-slot shift-loop function (`x03`). */
// local
/** @param {bigint} k @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64R191gShiftInit(k, acc) {
  if ((k < 0n)) {
    return acc;
  } else {
    return xavA64R191gShiftInit(al_wrap((k - 1n)), cons([sym("str-x"), 31n, 31n, al_wrap((k * 8n))], acc));
  }
}

/** Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string "hello")` (5 B) and `(imap (fn fname) (0 0 main 0 N))`. */
// local
/** @param {string} fname @param {readonly unknown[]} insts @param {bigint} adrIdx @returns {readonly unknown[]} */
function xavA64R191gV2XstrDump(fname, insts, adrIdx) {
  const n = xavListLen(insts);
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-test",
    null,
    [
      sym("air-module"),
      sym("m"),
      [sym("data"), sym("str_0"), sym("string"), "hello"],
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("b0"),
          [[sym("a"), sym("val")], [sym("b"), sym("val")]],
          [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("data"), sym("str_0")]]],
          [sym("ret"), sym("v0")]
        ]
      ]
    ],
    [
      [
        fname,
        0n,
        32n,
        true,
        insts,
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            0n,
            -1n,
            [
              sym("imap"),
              [sym("fn"), stringToSymbol(fname)],
              [0n, 0n, sym("main"), 0n, al_wrap((n - 1n))],
              [0n, 1n, sym("main"), al_wrap((n - 1n)), n]
            ],
            [sym("def")],
            [sym("use")],
            [sym("calls")]
          ],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/** Negative AArch64 fixtures (R191g MED-1..MED-3): bounded RO literal OOB/v1/launder, stale marker clobbers, self-recursion. */
/** @returns {readonly unknown[]} */
function xavA64NegR191gCasesA() {
  return [
    [
      "a64-neg-r191g-med1-v2-oob-rb",
      true,
      xavA64R191gV2XstrDump("xfn_g1a", [
        [sym("lbl"), "xfn_g1a"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("cmp-i"), 1n, 6n],
        [sym("bcond"), "cs", ".Le"],
        [sym("ldr-rb"), 2n, 0n, 1n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 2n, 0n],
        [sym("lbl"), ".Le"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ], 3n),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-r191g-med1-v2-oob-ldrd",
      true,
      xavA64R191gV2XstrDump("xfn_g1b", [
        [sym("lbl"), "xfn_g1b"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("ldr-d"), 0n, 0n, 0n],
        [sym("fmov-xd"), 2n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 2n, 0n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ], 3n),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-r191g-med1-v2-oob-ldrrx",
      true,
      xavA64R191gV2XstrDump("xfn_g1c", [
        [sym("lbl"), "xfn_g1c"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("movz"), 2n, 4000n, 0n],
        [sym("ldr-rx"), 1n, 0n, 2n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 1n, -2n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ], 3n),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191g-med1-v1-u1-ldrd",
      true,
      xavA64Dump(
        "xfn_g1d",
        [
          [sym("lbl"), "xfn_g1d"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("add-i"), 0n, 0n, 14n],
          [sym("ldr-d"), 0n, 0n, 4000n],
          [sym("fmov-xd"), 1n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 1n, -2n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191g-med1-v1-u2-ldrrx",
      true,
      xavA64Dump(
        "xfn_g1e",
        [
          [sym("lbl"), "xfn_g1e"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("add-i"), 0n, 0n, 14n],
          [sym("movz"), 2n, 4000n, 0n],
          [sym("ldr-rx"), 1n, 0n, 2n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 1n, -2n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191g-med1-v1-u3-callee",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_g1f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_g1f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_g1fc"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_g1fc",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_g1fc"],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("add-i"), 1n, 1n, 14n],
              [sym("movz"), 2n, 4000n, 0n],
              [sym("ldr-rx"), 0n, 1n, 2n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191g-med2-sp-clobber",
      true,
      xavA64Dump(
        "xfn_g2a",
        [
          [sym("lbl"), "xfn_g2a"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("adr-lbl"), 1n, "xba_dfk_3"],
          [sym("stur-x"), 1n, 29n, -16n],
          [sym("adr-lbl-add"), 2n, "xstr_9", 2n],
          [sym("stur-x"), 2n, 31n, 16n],
          [sym("ldur-x"), 1n, 29n, -16n],
          [sym("ldr-d"), 0n, 1n, 0n],
          [sym("fmov-xd"), 3n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 3n, -2n],
          [sym("add-i"), 31n, 31n, 32n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x3"
    ],
    [
      "a64-neg-r191g-med2-stp-sp-clobber",
      true,
      xavA64Dump(
        "xfn_g2b",
        [
          [sym("lbl"), "xfn_g2b"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("adr-lbl"), 1n, "xba_dfk_3"],
          [sym("stur-x"), 1n, 29n, -16n],
          [sym("adr-lbl-add"), 2n, "xstr_9", 2n],
          [sym("stp-off"), 2n, 2n, 31n, 2n],
          [sym("ldur-x"), 1n, 29n, -16n],
          [sym("ldr-d"), 0n, 1n, 0n],
          [sym("fmov-xd"), 3n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 3n, -2n],
          [sym("add-i"), 31n, 31n, 32n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x3"
    ],
    [
      "a64-neg-r191g-med2-unaligned-clobber",
      true,
      xavA64Dump(
        "xfn_g2c",
        [
          [sym("lbl"), "xfn_g2c"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("adr-lbl"), 1n, "xba_dfk_3"],
          [sym("stur-x"), 1n, 29n, -16n],
          [sym("adr-lbl-add"), 2n, "xstr_9", 2n],
          [sym("stur-x"), 2n, 29n, -20n],
          [sym("ldur-x"), 1n, 29n, -16n],
          [sym("ldr-d"), 0n, 1n, 0n],
          [sym("fmov-xd"), 3n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 3n, -2n],
          [sym("add-i"), 31n, 31n, 32n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x3"
    ],
    [
      "a64-neg-r191g-med2-fp-store-clobber",
      true,
      xavA64Dump(
        "xfn_g2d",
        [
          [sym("lbl"), "xfn_g2d"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("sub-i"), 31n, 31n, 32n],
          [sym("adr-lbl"), 1n, "xba_dfk_3"],
          [sym("stur-x"), 1n, 29n, -16n],
          [sym("adr-lbl-add"), 2n, "xstr_9", 2n],
          [sym("fmov-dx"), 1n, 2n],
          [sym("stur-d"), 1n, 29n, -16n],
          [sym("ldur-x"), 1n, 29n, -16n],
          [sym("ldr-d"), 0n, 1n, 0n],
          [sym("fmov-xd"), 3n, 0n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 3n, -2n],
          [sym("add-i"), 31n, 31n, 32n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x3"
    ],
    [
      "a64-neg-r191g-med3-selfrec-ret-w2",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_g3a",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_g3a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("adr-lbl-add"), 2n, "xstr_7", 2n],
              [sym("movz"), 1n, 1n, 0n],
              [sym("bl"), "xfn_g3af"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_g3af",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_g3af"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 1n, ".Lb"],
              [sym("mov-rr"), 0n, 2n],
              [sym("movz"), 1n, 0n, 0n],
              [sym("bl"), "xfn_g3af"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lb"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191g-med3-selfrec-sink-w4",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_g3b",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_g3b"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("adr-lbl-add"), 2n, "xstr_7", 2n],
              [sym("movz"), 1n, 1n, 0n],
              [sym("movz"), 3n, 1n, 0n],
              [sym("bl"), "xfn_g3bf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_g3bf",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_g3bf"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 1n, ".Lb"],
              [sym("mov-rr"), 0n, 2n],
              [sym("movz"), 1n, 0n, 0n],
              [sym("bl"), "xfn_g3bf"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lb"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("cbz"), 3n, ".Lc"],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("lbl"), ".Lc"],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x2 to xfn_g3bf (stores through parameter)"
    ]
  ];
}

/** Negative AArch64 fixtures (R191g MED-4 + LOW-1): rt_b_funcall writing closure, X02/X03/X05/X06/X08/X09/X10/X11/X13 pins. */
/** @returns {readonly unknown[]} */
function xavA64NegR191gCasesB() {
  const x03Fn = append(
    [
      [sym("lbl"), "xfn_gx03f"],
      [sym("stp-pre"), 29n, 30n, 31n, -2n],
      [sym("mov-rr"), 29n, 31n],
      [sym("sub-i"), 31n, 31n, 3216n]
    ],
    append(
      xavA64R191gShiftInit(400n, [[sym("movz"), 2n, 401n, 0n], [sym("lbl"), ".Lloop"]]),
      xavA64R191gShiftBody(0n, 400n, [
        [sym("str-x"), 0n, 31n, 0n],
        [sym("sub-i"), 2n, 2n, 1n],
        [sym("cbnz"), 2n, ".Lloop"],
        [sym("ldr-x"), 0n, 31n, 3200n],
        [sym("add-i"), 31n, 31n, 3216n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    )
  );
  return [
    [
      "a64-neg-r191g-med4-funcall-wr",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_g4w",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_g4w"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_g4n",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_g4n"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("adr-lbl"), 0n, "xfn_g4w"],
              [sym("movz"), 1n, 1n, 0n],
              [sym("movz"), 2n, 0n, 0n],
              [sym("movz"), 3n, 0n, 0n],
              [sym("bl"), "rt_alloc_clo"],
              [sym("stur-x"), 0n, 29n, -16n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("stur-x"), 1n, 29n, -8n],
              [sym("movz"), 0n, 2n, 0n],
              [sym("sub-i"), 1n, 29n, 16n],
              [sym("bl"), "rt_b_funcall"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
    ],
    [
      "a64-neg-r191g-low1-x02b-icall",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_gx02h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_gx02h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl"), 0n, "xfn_gx02w"],
              [sym("movz"), 1n, 1n, 0n],
              [sym("movz"), 2n, 0n, 0n],
              [sym("movz"), 3n, 0n, 0n],
              [sym("bl"), "rt_alloc_clo"],
              [sym("bl"), "xfn_gx02k"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_gx02k",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_gx02k"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("and-bm"), 17n, 0n, 0n, 2n],
              [sym("cmp-i"), 17n, 4n],
              [sym("bcond"), "ne", ".Lx"],
              [sym("ldur-x"), 17n, 0n, 12n],
              [sym("cmp-i"), 17n, 1n],
              [sym("bcond"), "ne", ".Lx"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 0n, 4n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("blr"), 16n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lx"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_gx02w",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_gx02w"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191g-low1-x03-fuel",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_gx03h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_gx03h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_gx03f"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_gx03f", 0n, 32n, true, x03Fn]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_gx03f (stores through parameter)"
    ],
    [
      "a64-neg-r191g-low1-x05-cmpr",
      true,
      xavA64Dump(
        "xfn_gx05",
        [
          [sym("lbl"), "xfn_gx05"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("movz"), 1n, 5n, 0n],
          [sym("movz"), 2n, 5n, 0n],
          [sym("cmp-r"), 1n, 2n],
          [sym("bcond"), "eq", ".La"],
          [sym("b"), ".Le"],
          [sym("lbl"), ".La"],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 0n, -2n],
          [sym("lbl"), ".Le"],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191g-low1-x06-disc",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_gx06",
            0n,
            32n,
            null,
            [
              [sym("lbl"), "xfn_gx06"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_gx06a"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("adr-lbl-add"), 1n, "xstr_9", 2n],
              [sym("movz"), 16n, 101n, 0n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Le"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, 8n],
              [sym("lbl"), ".Le"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_gx06a",
            0n,
            16n,
            null,
            [
              [sym("lbl"), "xfn_gx06a"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lerr"],
              [sym("movz"), 0n, 101n, 0n],
              [sym("movz"), 1n, 16n, 0n],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lerr"],
              [sym("movz"), 0n, 100n, 0n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191g-low1-x08b-andbm",
      true,
      xavA64Dump(
        "xfn_gx08",
        [
          [sym("lbl"), "xfn_gx08"],
          [sym("stp-pre"), 29n, 30n, 31n, -2n],
          [sym("mov-rr"), 29n, 31n],
          [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
          [sym("and-bm"), 1n, 0n, 48n, 7n],
          [sym("movz"), 5n, 7n, 0n],
          [sym("stur-x"), 5n, 1n, 0n],
          [sym("movz"), 0n, 7n, 0n],
          [sym("mov-rr"), 31n, 29n],
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          [sym("ret")]
        ]
      ),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191g-low1-x09-sum-andbm",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_gx09",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_gx09"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_gx09c"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_gx09c",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_gx09c"], [sym("and-bm"), 0n, 0n, 48n, 7n], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191g-low1-x10-sclo-air",
      true,
      [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-test",
        null,
        [
          sym("air-module"),
          sym("m"),
          [
            sym("func"),
            sym("xfn_gx10w"),
            [[sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs")],
            [
              sym("block"),
              sym("b0"),
              [[sym("a"), sym("val")]],
              [sym("="), [sym("v0"), sym("val")], [sym("h.const"), 7n]],
              [sym("ret"), sym("v0")]
            ]
          ],
          [
            sym("func"),
            sym("xfn_gx10"),
            [[sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs")],
            [
              sym("block"),
              sym("b0"),
              [[sym("a"), sym("val")]],
              [sym("="), [sym("v0"), sym("val")], [sym("h.const"), 7n]],
              [sym("ret"), sym("v0")]
            ]
          ]
        ],
        [
          [
            "xfn_gx10w",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_gx10w"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ],
            null,
            [
              sym("ev"),
              1n,
              [
                sym("csp-v1"),
                0n,
                -1n,
                [
                  sym("imap"),
                  [sym("fn"), sym("xfn_gx10w")],
                  [0n, 0n, sym("main"), 0n, 4n],
                  [0n, 1n, sym("main"), 4n, 5n]
                ],
                [sym("def")],
                [sym("use")],
                [sym("calls")]
              ],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ],
          [
            "xfn_gx10",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_gx10"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("adr-lbl-add"), 0n, "xclo_gx10w", 4n],
              [sym("stur-x"), 0n, 29n, -16n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("stur-x"), 1n, 29n, -8n],
              [sym("movz"), 0n, 2n, 0n],
              [sym("sub-i"), 1n, 29n, 16n],
              [sym("bl"), "rt_b_funcall"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ],
            null,
            [
              sym("ev"),
              1n,
              [
                sym("csp-v1"),
                0n,
                4n,
                [
                  sym("imap"),
                  [sym("fn"), sym("xfn_gx10")],
                  [0n, 0n, sym("main"), 0n, 15n],
                  [0n, 1n, sym("main"), 15n, 16n]
                ],
                [sym("def")],
                [sym("use")],
                [sym("calls"), [10n, [sym("call"), "rt_b_funcall"], 0n]]
              ],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address in staged arguments to rt_b_funcall (stores through parameter)"
    ],
    [
      "a64-neg-r191g-low1-x11-xstr-idx",
      true,
      xavA64R191gV2XstrDump("xfn_gx11", [
        [sym("lbl"), "xfn_gx11"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("adr-lbl-add"), 3n, "xstr_9", 2n],
        [sym("sub-r"), 2n, 3n, 0n],
        [sym("cmp-i"), 2n, 5n],
        [sym("bcond"), "cs", ".Le"],
        [sym("ldr-rb"), 1n, 0n, 2n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 1n, -2n],
        [sym("lbl"), ".Le"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ], 3n),
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191g-low1-x13-non-t5trap",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_gx13",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_gx13"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("and-bm"), 17n, 0n, 0n, 2n],
              [sym("cmp-i"), 17n, 4n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("ldur-x"), 17n, 0n, 12n],
              [sym("cmp-i"), 17n, 0n],
              [sym("bcond"), "ne", ".Lf"],
              [sym("mov-rr"), 9n, 0n],
              [sym("ldur-x"), 16n, 9n, 4n],
              [sym("blr"), 16n],
              [sym("bl"), "xfn_gx13p"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, -2n],
              [sym("lbl"), ".Lf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_gx13p", 0n, 32n, true, [[sym("lbl"), "xfn_gx13p"], [sym("ret")]]],
          [
            "xfn_gx13a",
            0n,
            32n,
            true,
            [[sym("lbl"), "xfn_gx13a"], [sym("adr-lbl-add"), 0n, "xstr_7", 2n], [sym("ret")]]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ]
  ];
}

/** Positive AArch64 fixtures (R191g MED-1 + MED-4): bounded `-v2` `xstr_*` read-only load and clean `rt_b_funcall` closure. */
/** @returns {readonly unknown[]} */
function xavA64R191gPosCases() {
  return [
    [
      "a64-pos-r191g-med1-v2-inbounds",
      true,
      xavA64R191gV2XstrDump("xfn_gp1", [
        [sym("lbl"), "xfn_gp1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("cmp-i"), 1n, 5n],
        [sym("bcond"), "cs", ".Le"],
        [sym("ldr-rb"), 2n, 0n, 1n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 2n, 0n],
        [sym("lbl"), ".Le"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ], 3n)
    ],
    [
      "a64-pos-r191g-med4-funcall-clean",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          ["xfn_g4c", 0n, 32n, true, [[sym("lbl"), "xfn_g4c"], [sym("movz"), 0n, 7n, 0n], [sym("ret")]]],
          [
            "xfn_g4p",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_g4p"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("adr-lbl"), 0n, "xfn_g4c"],
              [sym("movz"), 1n, 1n, 0n],
              [sym("movz"), 2n, 0n, 0n],
              [sym("movz"), 3n, 0n, 0n],
              [sym("bl"), "rt_alloc_clo"],
              [sym("stur-x"), 0n, 29n, -16n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("stur-x"), 1n, 29n, -8n],
              [sym("movz"), 0n, 2n, 0n],
              [sym("sub-i"), 1n, 29n, 16n],
              [sym("bl"), "rt_b_funcall"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Build one CRIT-1 atomic/exclusive store-through-static-label negative fixture for `st-ins`. */
// local
/** @param {string} tag @param {string} fname @param {readonly unknown[]} stIns @returns {readonly unknown[]} */
function xavA64R191hAtomicNeg(tag, fname, stIns) {
  return [
    tag,
    true,
    xavA64Dump(
      fname,
      [
        [sym("lbl"), fname],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 3n, "xstr_7", 2n],
        [sym("movz"), 1n, 0n, 0n],
        [sym("movz"), 2n, 5n, 0n],
        stIns,
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]
    ),
    "forbidden store through static code/data label address x3"
  ];
}

/** Build a `-v2` AIR-backed dump whose AIR-L module holds `(data str_0 string s)` for a single function. */
// local
/** @param {string} fname @param {string} s @param {readonly unknown[]} insts @returns {readonly unknown[]} */
function xavA64R191hV2StrDump(fname, s, insts) {
  const n = xavListLen(insts);
  return [
    sym("xa-air-a64-mir-dump-v2"),
    "a64-test",
    null,
    [
      sym("air-module"),
      sym("m"),
      [sym("data"), sym("str_0"), sym("string"), s],
      [
        sym("func"),
        stringToSymbol(fname),
        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
          sym("block"),
          sym("b0"),
          [[sym("a"), sym("val")], [sym("b"), sym("val")]],
          [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("data"), sym("str_0")]]],
          [sym("ret"), sym("v0")]
        ]
      ]
    ],
    [
      [
        fname,
        0n,
        32n,
        true,
        insts,
        null,
        [
          sym("ev"),
          1n,
          [
            sym("csp-v1"),
            0n,
            -1n,
            [
              sym("imap"),
              [sym("fn"), stringToSymbol(fname)],
              [0n, 0n, sym("main"), 0n, al_wrap((n - 1n))],
              [0n, 1n, sym("main"), al_wrap((n - 1n)), n]
            ],
            [sym("def")],
            [sym("use")],
            [sym("calls")]
          ],
          [
            sym("tier2-v1"),
            [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
            [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
            0n,
            0n,
            [sym("entry-copy"), 0n, 0n],
            [sym("calls")]
          ]
        ]
      ]
    ]
  ];
}

/** Negative AArch64 fixtures (R191h CRIT-1): all 12 atomic and exclusive store opcodes through a static data label. */
/** @returns {readonly unknown[]} */
function xavA64NegR191hCasesA() {
  return [
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-casal-h", "xfn_h1c1", [sym("casal-h"), 1n, 2n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-casal-b", "xfn_h1c2", [sym("casal-b"), 1n, 2n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-ldaddal-w", "xfn_h1c3", [sym("ldaddal-w"), 2n, 1n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-ldaddal-h", "xfn_h1c4", [sym("ldaddal-h"), 2n, 1n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-ldaddal-b", "xfn_h1c5", [sym("ldaddal-b"), 2n, 1n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-swpal-w", "xfn_h1c6", [sym("swpal-w"), 2n, 1n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-swpal-h", "xfn_h1c7", [sym("swpal-h"), 2n, 1n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-swpal-b", "xfn_h1c8", [sym("swpal-b"), 2n, 1n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-ldsetal-w", "xfn_h1c9", [sym("ldsetal-w"), 2n, 1n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-ldclral-w", "xfn_h1c10", [sym("ldclral-w"), 2n, 1n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-stlxr-h", "xfn_h1c11", [sym("stlxr-h"), 1n, 2n, 3n]),
    xavA64R191hAtomicNeg("a64-neg-r191h-crit1-stlxr-b", "xfn_h1c12", [sym("stlxr-b"), 1n, 2n, 3n])
  ];
}

/** Negative AArch64 fixtures (R191h MED-1, MED-2, LOW-1, LOW-2, LOW-3): self-add bounds, x1 tag5/nt5, wr-vec, 6 unpinned guards. */
/** @returns {readonly unknown[]} */
function xavA64NegR191hCasesB() {
  return [
    [
      "a64-neg-r191h-med1-selfadd-e2",
      true,
      xavA64R191hV2StrDump("xfn_he2", "hello world!", [
        [sym("lbl"), "xfn_he2"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("and-bm"), 1n, 1n, 0n, 7n],
        [sym("add-i"), 1n, 1n, 4000n],
        [sym("cmp-i"), 1n, 4003n],
        [sym("bcond"), "cs", ".Le"],
        [sym("ldr-rx"), 2n, 0n, 1n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 2n, 0n],
        [sym("lbl"), ".Le"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-r191h-med1-selfadd-sum-e3",
      true,
      [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-test",
        null,
        [
          sym("air-module"),
          sym("m"),
          [sym("data"), sym("str_0"), sym("string"), "hello world!"],
          [
            sym("func"),
            sym("xfn_he3h"),
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs")],
            [
              sym("block"),
              sym("b0"),
              [[sym("a"), sym("val")], [sym("b"), sym("val")]],
              [sym("="), [sym("v0"), sym("val")], [sym("h.const"), 9n]],
              [
                sym("="),
                [sym("v1"), sym("val")],
                [sym("call"), [sym("sym"), sym("xfn_he3g")], sym("v0"), sym("v0")]
              ],
              [sym("ret"), sym("v1")]
            ]
          ],
          [
            sym("func"),
            sym("xfn_he3g"),
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs")],
            [
              sym("block"),
              sym("b0"),
              [[sym("a"), sym("val")], [sym("b"), sym("val")]],
              [sym("="), [sym("v0"), sym("val")], [sym("h.const"), [sym("data"), sym("str_0")]]],
              [sym("ret"), sym("v0")]
            ]
          ]
        ],
        [
          [
            "xfn_he3h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_he3h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 1n, 9n, 0n],
              [sym("bl"), "xfn_he3g"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, 0n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ],
            null,
            [
              sym("ev"),
              1n,
              [
                sym("csp-v1"),
                0n,
                -1n,
                [
                  sym("imap"),
                  [sym("fn"), sym("xfn_he3h")],
                  [0n, 0n, sym("main"), 0n, 4n],
                  [0n, 1n, sym("main"), 4n, 5n],
                  [0n, 2n, sym("main"), 5n, 11n]
                ],
                [sym("def")],
                [sym("use")],
                [sym("calls"), [4n, [sym("air"), 0n, 1n, sym("main")], 0n]]
              ],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ],
          [
            "xfn_he3g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_he3g"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
              [sym("add-i"), 0n, 0n, 14n],
              [sym("and-bm"), 1n, 1n, 0n, 7n],
              [sym("add-i"), 1n, 1n, 4000n],
              [sym("cmp-i"), 1n, 4003n],
              [sym("bcond"), "cs", ".Lz"],
              [sym("ldr-rx"), 0n, 0n, 1n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lz"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ],
            null,
            [
              sym("ev"),
              1n,
              [
                sym("csp-v1"),
                0n,
                -1n,
                [
                  sym("imap"),
                  [sym("fn"), sym("xfn_he3g")],
                  [0n, 0n, sym("main"), 0n, 17n],
                  [0n, 1n, sym("main"), 17n, 18n]
                ],
                [sym("def")],
                [sym("use")],
                [sym("calls")]
              ],
              [
                sym("tier2-v1"),
                [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                [sym("layout"), [0n, sym("val"), sym("gpr"), 0n], [1n, sym("val"), sym("gpr"), 1n]],
                0n,
                0n,
                [sym("entry-copy"), 0n, 0n],
                [sym("calls")]
              ]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x0"
    ],
    [
      "a64-neg-r191h-med2-x1-tag5-t3",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_ht3h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ht3h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_ht3g"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("and-bm"), 9n, 1n, 0n, 2n],
              [sym("cmp-i"), 9n, 5n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, 3n],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_ht3g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ht3g"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 5n],
              [sym("movz"), 2n, 7n, 0n],
              [sym("movz"), 3n, 7n, 0n],
              [sym("movz"), 4n, 7n, 0n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("movz"), 6n, 7n, 0n],
              [sym("movz"), 7n, 7n, 0n],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("str-x"), 29n, 28n, 224n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191h-low1-x1-nt5-t1",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_ht1h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ht1h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_ht1g"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("and-bm"), 9n, 1n, 0n, 2n],
              [sym("cmp-i"), 9n, 5n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, 3n],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_ht1g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ht1g"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("adr-lbl"), 1n, "xfn_ht1g"],
              [sym("add-i"), 1n, 1n, 5n],
              [sym("movz"), 2n, 7n, 0n],
              [sym("movz"), 3n, 7n, 0n],
              [sym("movz"), 4n, 7n, 0n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("movz"), 6n, 7n, 0n],
              [sym("movz"), 7n, 7n, 0n],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("str-x"), 29n, 28n, 224n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden store through static code/data label address x1"
    ],
    [
      "a64-neg-r191h-low2-wr-lsl-scaled-d1",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_hd1h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hd1h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("bl"), "xfn_hd1f"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_hd1f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hd1f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stp-off"), 19n, 20n, 31n, 0n],
              [sym("mov-rr"), 19n, 0n],
              [sym("mov-rr"), 20n, 1n],
              [sym("sub-i"), 0n, 19n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbz"), 0n, ".Lno"],
              [sym("ldur-x"), 9n, 19n, 3n],
              [sym("cmp-r-lsl"), 20n, 9n, 3n],
              [sym("bcond"), "cs", ".Lno"],
              [sym("add-i"), 10n, 19n, 11n],
              [sym("movz"), 11n, 7n, 0n],
              [sym("str-rx"), 11n, 10n, 20n, 1n],
              [sym("lbl"), ".Lno"],
              [sym("ldp-off"), 19n, 20n, 31n, 0n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x1 to xfn_hd1f (stores through parameter)"
    ],
    [
      "a64-neg-r191h-low2-wr-ubfm-scaled-d1c",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_hd1ch",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hd1ch"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("bl"), "xfn_hd1cf"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_hd1cf",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hd1cf"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stp-off"), 19n, 20n, 31n, 0n],
              [sym("mov-rr"), 19n, 0n],
              [sym("mov-rr"), 20n, 1n],
              [sym("sub-i"), 0n, 19n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbz"), 0n, ".Lno"],
              [sym("ldur-x"), 9n, 19n, 3n],
              [sym("ubfm"), 12n, 9n, 61n, 60n],
              [sym("cmp-r"), 20n, 12n],
              [sym("bcond"), "cs", ".Lno"],
              [sym("add-i"), 10n, 19n, 11n],
              [sym("movz"), 11n, 7n, 0n],
              [sym("str-rx"), 11n, 10n, 20n, 1n],
              [sym("lbl"), ".Lno"],
              [sym("ldp-off"), 19n, 20n, 31n, 0n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x1 to xfn_hd1cf (stores through parameter)"
    ],
    [
      "a64-neg-r191h-low2-wr-stale-v-d2",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_hd2h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hd2h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("adr-lbl-add"), 2n, "xstr_7", 2n],
              [sym("bl"), "xfn_hd2f"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_hd2f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hd2f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stp-off"), 19n, 20n, 31n, 0n],
              [sym("stp-off"), 21n, 22n, 31n, 2n],
              [sym("mov-rr"), 19n, 0n],
              [sym("mov-rr"), 20n, 1n],
              [sym("mov-rr"), 21n, 2n],
              [sym("sub-i"), 0n, 19n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbz"), 0n, ".Lno"],
              [sym("add-i"), 22n, 19n, 11n],
              [sym("sub-i"), 0n, 20n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbz"), 0n, ".Lno"],
              [sym("mov-rr"), 19n, 20n],
              [sym("ldur-x"), 9n, 19n, 3n],
              [sym("cmp-r"), 21n, 9n],
              [sym("bcond"), "cs", ".Lno"],
              [sym("movz"), 11n, 7n, 0n],
              [sym("str-rx"), 11n, 22n, 21n, 1n],
              [sym("lbl"), ".Lno"],
              [sym("ldp-off"), 19n, 20n, 31n, 0n],
              [sym("ldp-off"), 21n, 22n, 31n, 2n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x2 to xfn_hd2f (stores through parameter)"
    ],
    [
      "a64-neg-r509-wr-fakelen-elem",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_hp2h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hp2h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("bl"), "xfn_hp2f"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_hp2f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hp2f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stp-off"), 19n, 20n, 31n, 0n],
              [sym("mov-rr"), 19n, 0n],
              [sym("mov-rr"), 20n, 1n],
              [sym("sub-i"), 0n, 19n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbz"), 0n, ".Lno"],
              [sym("ldur-x"), 9n, 19n, 3n],
              [sym("cmp-r"), 20n, 9n],
              [sym("bcond"), "cs", ".Lno"],
              [sym("add-i"), 10n, 19n, 11n],
              [sym("movz"), 11n, 7n, 0n],
              [sym("str-rx"), 11n, 10n, 20n, 1n],
              [sym("lbl"), ".Lno"],
              [sym("ldp-off"), 19n, 20n, 31n, 0n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x1 to xfn_hp2f (stores through parameter)"
    ],
    [
      "a64-neg-r509-wr-fakelen-byte",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_hp3h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hp3h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("bl"), "xfn_hp3f"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_hp3f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hp3f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stp-off"), 19n, 20n, 31n, 0n],
              [sym("mov-rr"), 19n, 0n],
              [sym("mov-rr"), 20n, 1n],
              [sym("sub-i"), 0n, 19n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbz"), 0n, ".Lno"],
              [sym("ldur-x"), 9n, 19n, 3n],
              [sym("cmp-r-lsl"), 20n, 9n, 3n],
              [sym("bcond"), "cs", ".Lno"],
              [sym("add-i"), 10n, 19n, 11n],
              [sym("movz"), 11n, 7n, 0n],
              [sym("str-rx"), 11n, 10n, 20n, 0n],
              [sym("lbl"), ".Lno"],
              [sym("ldp-off"), 19n, 20n, 31n, 0n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x1 to xfn_hp3f (stores through parameter)"
    ]
  ];
}

/** Negative AArch64 fixtures (R191h LOW-3): pin the 6 remaining guards (MED1a, MED1d, Y01, Y03, Y07, Y09). */
/** @returns {readonly unknown[]} */
function xavA64NegR191hCasesC() {
  return [
    [
      "a64-neg-r191h-low3-med1a-base-ldurd",
      true,
      xavA64R191hV2StrDump("xfn_he4", "hello", [
        [sym("lbl"), "xfn_he4"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("ldur-d"), 0n, 0n, 200n],
        [sym("fmov-xd"), 2n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 2n, 0n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-r191h-low3-med1d-unbnd-ldrrb",
      true,
      xavA64R191hV2StrDump("xfn_he5", "hello", [
        [sym("lbl"), "xfn_he5"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("ldr-rb"), 2n, 0n, 1n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 2n, 0n],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x2"
    ],
    [
      "a64-neg-r191h-low3-y01-cset-stale",
      true,
      xavA64R191hV2StrDump("xfn_hy01", "hello", [
        [sym("lbl"), "xfn_hy01"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("cmp-i"), 1n, 5n],
        [sym("cset"), 2n, "lo"],
        [sym("add-i"), 1n, 1n, 64n],
        [sym("cbz"), 2n, ".Le"],
        [sym("ldr-rb"), 3n, 0n, 1n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 3n, 0n],
        [sym("lbl"), ".Le"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x3"
    ],
    [
      "a64-neg-r191h-low3-y03-wr-nobound",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_hy03h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hy03h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("bl"), "xfn_hy03f"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_hy03f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hy03f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stp-off"), 19n, 20n, 31n, 0n],
              [sym("mov-rr"), 19n, 0n],
              [sym("mov-rr"), 20n, 1n],
              [sym("sub-i"), 0n, 19n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbz"), 0n, ".Lno"],
              [sym("ldur-x"), 9n, 19n, 3n],
              [sym("add-i"), 10n, 19n, 11n],
              [sym("movz"), 11n, 7n, 0n],
              [sym("str-rx"), 11n, 10n, 20n, 1n],
              [sym("lbl"), ".Lno"],
              [sym("ldp-off"), 19n, 20n, 31n, 0n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x1 to xfn_hy03f (stores through parameter)"
    ],
    [
      "a64-neg-r191h-low3-y07-wr-othervec",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_hy07h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hy07h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("adr-lbl-add"), 2n, "xstr_7", 2n],
              [sym("bl"), "xfn_hy07f"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_hy07f",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_hy07f"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stp-off"), 19n, 20n, 31n, 0n],
              [sym("stp-off"), 21n, 22n, 31n, 2n],
              [sym("mov-rr"), 19n, 0n],
              [sym("mov-rr"), 20n, 1n],
              [sym("mov-rr"), 21n, 2n],
              [sym("sub-i"), 0n, 19n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbz"), 0n, ".Lno"],
              [sym("add-i"), 22n, 19n, 11n],
              [sym("sub-i"), 0n, 20n, 5n],
              [sym("bl"), "rt_w1d_vec_writable"],
              [sym("cbz"), 0n, ".Lno"],
              [sym("ldur-x"), 9n, 20n, 3n],
              [sym("cmp-r"), 21n, 9n],
              [sym("bcond"), "cs", ".Lno"],
              [sym("movz"), 11n, 7n, 0n],
              [sym("str-rx"), 11n, 22n, 21n, 1n],
              [sym("lbl"), ".Lno"],
              [sym("ldp-off"), 19n, 20n, 31n, 0n],
              [sym("ldp-off"), 21n, 22n, 31n, 2n],
              [sym("add-i"), 31n, 31n, 32n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "forbidden static code/data label address passed in x2 to xfn_hy07f (stores through parameter)"
    ],
    [
      "a64-neg-r191h-low3-y09-pay-step",
      true,
      xavA64R191hV2StrDump("xfn_hy09", "hello", [
        [sym("lbl"), "xfn_hy09"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("add-i"), 0n, 0n, 100n],
        [sym("cmp-i"), 1n, 5n],
        [sym("bcond"), "cs", ".Le"],
        [sym("ldr-rb"), 3n, 0n, 1n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 3n, 0n],
        [sym("lbl"), ".Le"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ]),
      "forbidden store through static code/data label address x3"
    ]
  ];
}

/**
 * Negative AArch64 fixtures (R191i/R191j/R191k): pin R509 MED-2 (`movk` hw=0 clearing `nt5`), 3 LOW-1 meta-step guards
 * (alu2 `t6`, `ldur-x` reload, `ldp-off` reload), 4 MED-1 store-through-param regressions, 2 `.Ltm` soundness pins, and
 * the R536 `393`-join / `.Ltm` soundness pins (appended via `xav-a64-neg-r536-cases`).
 */
/** @returns {readonly unknown[]} */
function xavA64NegR191iCases() {
  const x1Caller = [
    [sym("lbl"), "xfn_ih"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("str-x"), 31n, 28n, 224n],
    [sym("bl"), "xfn_ig"],
    [sym("ldp-off"), 17n, 16n, 28n, 27n],
    [sym("cmp-r"), 16n, 29n],
    [sym("movz"), 16n, 7n, 0n],
    [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
    [sym("csel"), 1n, 1n, 16n, "gt"],
    [sym("and-bm"), 9n, 1n, 0n, 2n],
    [sym("cmp-i"), 9n, 5n],
    [sym("bcond"), "ne", ".Lskip"],
    [sym("movz"), 5n, 7n, 0n],
    [sym("stur-x"), 5n, 1n, 3n],
    [sym("lbl"), ".Lskip"],
    [sym("movz"), 0n, 7n, 0n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")]
  ];
  const wrCaller = [
    [sym("lbl"), "xfn_iwh"],
    [sym("stp-pre"), 29n, 30n, 31n, -2n],
    [sym("mov-rr"), 29n, 31n],
    [sym("movz"), 0n, 7n, 0n],
    [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
    [sym("bl"), "xfn_iwf"],
    [sym("movz"), 0n, 7n, 0n],
    [sym("mov-rr"), 31n, 29n],
    [sym("ldp-post"), 29n, 30n, 31n, 2n],
    [sym("ret")]
  ];
  const ltmSink = [
    [sym("lbl"), "xfn_jws"],
    [sym("movz"), 5n, 7n, 0n],
    [sym("stur-x"), 5n, 0n, 3n],
    [sym("movz"), 0n, 7n, 0n],
    [sym("ret")]
  ];
  return append(
    [
      [
        "a64-neg-r191i-med2-x1-movk-tag5",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            ["xfn_ih", 0n, 32n, true, x1Caller],
            [
              "xfn_ig",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_ig"],
                [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
                [sym("movk"), 1n, 5n, 0n],
                [sym("movz"), 0n, 7n, 0n],
                [sym("movz"), 2n, 7n, 0n],
                [sym("movz"), 3n, 7n, 0n],
                [sym("movz"), 4n, 7n, 0n],
                [sym("movz"), 5n, 7n, 0n],
                [sym("movz"), 6n, 7n, 0n],
                [sym("movz"), 7n, 7n, 0n],
                [sym("movz"), 16n, 8n, 0n],
                [sym("str-x"), 16n, 28n, 216n],
                [sym("str-x"), 29n, 28n, 224n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        "forbidden store through static code/data label address x1"
      ],
      [
        "a64-neg-r191i-med2-x0-movk-tag5",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            [
              "xfn_ih0",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_ih0"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("bl"), "xfn_ig0"],
                [sym("and-bm"), 9n, 0n, 0n, 2n],
                [sym("cmp-i"), 9n, 5n],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("movz"), 5n, 7n, 0n],
                [sym("stur-x"), 5n, 0n, 3n],
                [sym("lbl"), ".Lskip"],
                [sym("movz"), 0n, 7n, 0n],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")]
              ]
            ],
            [
              "xfn_ig0",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_ig0"],
                [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
                [sym("movk"), 0n, 5n, 0n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        "forbidden store through static code/data label address x0"
      ],
      [
        "a64-neg-r191i-low1-alu2-t6",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            ["xfn_ih", 0n, 32n, true, x1Caller],
            [
              "xfn_ig",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_ig"],
                [sym("movz"), 0n, 7n, 0n],
                [sym("adr-lbl"), 1n, "xfn_ig"],
                [sym("adr-lbl-add"), 9n, "xstr_7", 5n],
                [sym("orr-r"), 1n, 9n, 31n],
                [sym("movz"), 2n, 7n, 0n],
                [sym("movz"), 3n, 7n, 0n],
                [sym("movz"), 4n, 7n, 0n],
                [sym("movz"), 5n, 7n, 0n],
                [sym("movz"), 6n, 7n, 0n],
                [sym("movz"), 7n, 7n, 0n],
                [sym("movz"), 16n, 8n, 0n],
                [sym("str-x"), 16n, 28n, 216n],
                [sym("str-x"), 29n, 28n, 224n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        "forbidden store through static code/data label address x1"
      ],
      [
        "a64-neg-r191i-low1-ldx-reload",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            ["xfn_ih", 0n, 32n, true, x1Caller],
            [
              "xfn_ig",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_ig"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("sub-i"), 31n, 31n, 16n],
                [sym("adr-lbl-add"), 9n, "xstr_7", 5n],
                [sym("stur-x"), 9n, 31n, 0n],
                [sym("adr-lbl"), 1n, "xfn_ig"],
                [sym("ldur-x"), 1n, 31n, 0n],
                [sym("add-i"), 31n, 31n, 16n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("movz"), 0n, 7n, 0n],
                [sym("movz"), 2n, 7n, 0n],
                [sym("movz"), 3n, 7n, 0n],
                [sym("movz"), 4n, 7n, 0n],
                [sym("movz"), 5n, 7n, 0n],
                [sym("movz"), 6n, 7n, 0n],
                [sym("movz"), 7n, 7n, 0n],
                [sym("movz"), 16n, 8n, 0n],
                [sym("str-x"), 16n, 28n, 216n],
                [sym("str-x"), 29n, 28n, 224n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        "forbidden store through static code/data label address x1"
      ],
      [
        "a64-neg-r191i-low1-ldp-reload",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            ["xfn_ih", 0n, 32n, true, x1Caller],
            [
              "xfn_ig",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_ig"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("sub-i"), 31n, 31n, 16n],
                [sym("adr-lbl-add"), 9n, "xstr_7", 5n],
                [sym("stp-off"), 9n, 9n, 31n, 0n],
                [sym("adr-lbl"), 1n, "xfn_ig"],
                [sym("ldp-off"), 1n, 2n, 31n, 0n],
                [sym("add-i"), 31n, 31n, 16n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("movz"), 0n, 7n, 0n],
                [sym("movz"), 2n, 7n, 0n],
                [sym("movz"), 3n, 7n, 0n],
                [sym("movz"), 4n, 7n, 0n],
                [sym("movz"), 5n, 7n, 0n],
                [sym("movz"), 6n, 7n, 0n],
                [sym("movz"), 7n, 7n, 0n],
                [sym("movz"), 16n, 8n, 0n],
                [sym("str-x"), 16n, 28n, 216n],
                [sym("str-x"), 29n, 28n, 224n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        "forbidden store through static code/data label address x1"
      ],
      [
        "a64-neg-r191i-med1-wr-keyed-len",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            ["xfn_iwh", 0n, 32n, true, wrCaller],
            [
              "xfn_iwf",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_iwf"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("sub-i"), 31n, 31n, 32n],
                [sym("stp-off"), 19n, 20n, 31n, 0n],
                [sym("mov-rr"), 19n, 0n],
                [sym("mov-rr"), 20n, 1n],
                [sym("sub-i"), 0n, 19n, 5n],
                [sym("bl"), "rt_w1d_vec_writable"],
                [sym("cbz"), 0n, ".Lno"],
                [sym("ldur-x"), 9n, 19n, 3n],
                [sym("add-i"), 9n, 9n, 100n],
                [sym("cmp-r"), 20n, 9n],
                [sym("bcond"), "cs", ".Lno"],
                [sym("add-i"), 10n, 19n, 11n],
                [sym("movz"), 11n, 7n, 0n],
                [sym("str-rx"), 11n, 10n, 20n, 1n],
                [sym("lbl"), ".Lno"],
                [sym("ldp-off"), 19n, 20n, 31n, 0n],
                [sym("add-i"), 31n, 31n, 32n],
                [sym("movz"), 0n, 7n, 0n],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
      ],
      [
        "a64-neg-r191i-med1-wr-lsl-bytelen",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            ["xfn_iwh", 0n, 32n, true, wrCaller],
            [
              "xfn_iwf",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_iwf"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("sub-i"), 31n, 31n, 32n],
                [sym("stp-off"), 19n, 20n, 31n, 0n],
                [sym("mov-rr"), 19n, 0n],
                [sym("mov-rr"), 20n, 1n],
                [sym("sub-i"), 0n, 19n, 5n],
                [sym("bl"), "rt_w1d_vec_writable"],
                [sym("cbz"), 0n, ".Lno"],
                [sym("ldur-x"), 9n, 19n, 3n],
                [sym("ubfm"), 12n, 9n, 61n, 60n],
                [sym("cmp-r-lsl"), 20n, 12n, 3n],
                [sym("bcond"), "cs", ".Lno"],
                [sym("add-i"), 10n, 19n, 11n],
                [sym("movz"), 11n, 7n, 0n],
                [sym("str-rx"), 11n, 10n, 20n, 0n],
                [sym("lbl"), ".Lno"],
                [sym("ldp-off"), 19n, 20n, 31n, 0n],
                [sym("add-i"), 31n, 31n, 32n],
                [sym("movz"), 0n, 7n, 0n],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
      ],
      [
        "a64-neg-r191i-med1-wr-ubfm-twice",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            ["xfn_iwh", 0n, 32n, true, wrCaller],
            [
              "xfn_iwf",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_iwf"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("sub-i"), 31n, 31n, 32n],
                [sym("stp-off"), 19n, 20n, 31n, 0n],
                [sym("mov-rr"), 19n, 0n],
                [sym("mov-rr"), 20n, 1n],
                [sym("sub-i"), 0n, 19n, 5n],
                [sym("bl"), "rt_w1d_vec_writable"],
                [sym("cbz"), 0n, ".Lno"],
                [sym("ldur-x"), 9n, 19n, 3n],
                [sym("ubfm"), 12n, 9n, 61n, 60n],
                [sym("ubfm"), 13n, 12n, 61n, 60n],
                [sym("cmp-r"), 20n, 13n],
                [sym("bcond"), "cs", ".Lno"],
                [sym("add-i"), 10n, 19n, 11n],
                [sym("movz"), 11n, 7n, 0n],
                [sym("str-rx"), 11n, 10n, 20n, 0n],
                [sym("lbl"), ".Lno"],
                [sym("ldp-off"), 19n, 20n, 31n, 0n],
                [sym("add-i"), 31n, 31n, 32n],
                [sym("movz"), 0n, 7n, 0n],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
      ],
      [
        "a64-neg-r191i-med1-wr-strq-elem",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            ["xfn_iwh", 0n, 32n, true, wrCaller],
            [
              "xfn_iwf",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_iwf"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("sub-i"), 31n, 31n, 32n],
                [sym("stp-off"), 19n, 20n, 31n, 0n],
                [sym("mov-rr"), 19n, 0n],
                [sym("mov-rr"), 20n, 1n],
                [sym("sub-i"), 0n, 19n, 5n],
                [sym("bl"), "rt_w1d_vec_writable"],
                [sym("cbz"), 0n, ".Lno"],
                [sym("ldur-x"), 9n, 19n, 3n],
                [sym("cmp-r"), 20n, 9n],
                [sym("bcond"), "cs", ".Lno"],
                [sym("add-i"), 10n, 19n, 11n],
                [sym("ldur-q"), 0n, 31n, 0n],
                [sym("str-rq"), 0n, 10n, 20n, 1n],
                [sym("lbl"), ".Lno"],
                [sym("ldp-off"), 19n, 20n, 31n, 0n],
                [sym("add-i"), 31n, 31n, 32n],
                [sym("movz"), 0n, 7n, 0n],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        "forbidden static code/data label address passed in x1 to xfn_iwf (stores through parameter)"
      ],
      [
        "a64-neg-r191j-o2-ltm-two-errk",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            [
              "xfn_j1c",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_j1c"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("str-x"), 31n, 28n, 224n],
                [sym("bl"), "xfn_j1g"],
                [sym("ldp-off"), 17n, 16n, 28n, 27n],
                [sym("cmp-r"), 16n, 29n],
                [sym("movz"), 16n, 7n, 0n],
                [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
                [sym("csel"), 1n, 1n, 16n, "gt"],
                [sym("movz"), 16n, 12112n, 0n],
                [sym("movk"), 16n, 341n, 1n],
                [sym("cmp-r"), 0n, 16n],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("mov-rr"), 0n, 1n],
                [sym("bl"), "xfn_jws"],
                [sym("lbl"), ".Lskip"],
                [sym("movz"), 0n, 7n, 0n],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")]
              ]
            ],
            [
              "xfn_j1g",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_j1g"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("cbz"), 0n, ".Le2"],
                [sym("cmp-i"), 0n, 8n],
                [sym("bcond"), "eq", ".Lok"],
                [sym("movz"), 0n, 12104n, 0n],
                [sym("movk"), 0n, 341n, 1n],
                [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
                [sym("b"), ".Ltm"],
                [sym("lbl"), ".Le2"],
                [sym("movz"), 0n, 12112n, 0n],
                [sym("movk"), 0n, 341n, 1n],
                [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
                [sym("b"), ".Ltm"],
                [sym("lbl"), ".Lok"],
                [sym("movz"), 0n, 12096n, 0n],
                [sym("movk"), 0n, 341n, 1n],
                [sym("movz"), 1n, 7n, 0n],
                [sym("lbl"), ".Ltm"],
                [sym("movz"), 16n, 2n, 0n],
                [sym("str-x"), 16n, 28n, 216n],
                [sym("ldr-x"), 16n, 29n, 0n],
                [sym("str-x"), 16n, 28n, 224n],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")]
              ]
            ],
            ["xfn_jws", 0n, 32n, true, ltmSink]
          ]
        ],
        "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
      ],
      [
        "a64-neg-r191j-o2-ltm-x1-reclobber",
        true,
        [
          sym("xa-air-a64-mir-dump"),
          "a64-test",
          null,
          null,
          [
            [
              "xfn_j2c",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_j2c"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("str-x"), 31n, 28n, 224n],
                [sym("bl"), "xfn_j2g"],
                [sym("ldp-off"), 17n, 16n, 28n, 27n],
                [sym("cmp-r"), 16n, 29n],
                [sym("movz"), 16n, 7n, 0n],
                [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
                [sym("csel"), 1n, 1n, 16n, "gt"],
                [sym("movz"), 16n, 12096n, 0n],
                [sym("movk"), 16n, 341n, 1n],
                [sym("cmp-r"), 0n, 16n],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("mov-rr"), 0n, 1n],
                [sym("bl"), "xfn_jws"],
                [sym("lbl"), ".Lskip"],
                [sym("movz"), 0n, 7n, 0n],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")]
              ]
            ],
            [
              "xfn_j2g",
              0n,
              32n,
              true,
              [
                [sym("lbl"), "xfn_j2g"],
                [sym("stp-pre"), 29n, 30n, 31n, -2n],
                [sym("mov-rr"), 29n, 31n],
                [sym("cbz"), 0n, ".Lok"],
                [sym("movz"), 0n, 12104n, 0n],
                [sym("movk"), 0n, 341n, 1n],
                [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
                [sym("b"), ".Ltm"],
                [sym("lbl"), ".Lok"],
                [sym("movz"), 0n, 12096n, 0n],
                [sym("movk"), 0n, 341n, 1n],
                [sym("movz"), 1n, 7n, 0n],
                [sym("lbl"), ".Ltm"],
                [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
                [sym("movz"), 16n, 2n, 0n],
                [sym("str-x"), 16n, 28n, 216n],
                [sym("ldr-x"), 16n, 29n, 0n],
                [sym("str-x"), 16n, 28n, 224n],
                [sym("mov-rr"), 31n, 29n],
                [sym("ldp-post"), 29n, 30n, 31n, 2n],
                [sym("ret")]
              ]
            ],
            ["xfn_jws", 0n, 32n, true, ltmSink]
          ]
        ],
        "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
      ]
    ],
    append(xavA64NegR536Cases(ltmSink), xavA64NegR672SipCases())
  );
}

/** Negative AArch64 fixtures (R536): pin `393` join disagreement, `.Ltm` x0/x1 rewrites, Err1/Ok/Err2 order, and `390`. */
/** @param {readonly unknown[]} ltmSink @returns {readonly unknown[]} */
function xavA64NegR536Cases(ltmSink) {
  return [
    [
      "a64-neg-r536-dr-mismatch-join",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_k6c",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_k6c"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 1n, 0n],
              [sym("movz"), 2n, 1n, 0n],
              [sym("bl"), "xfn_k6g"],
              [sym("bl"), "xfn_jws"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_k6g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_k6g"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 2n, ".Lq"],
              [sym("cbz"), 0n, ".Lpb"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 9n, "xstr_7", 2n],
              [sym("b"), ".Lj0"],
              [sym("lbl"), ".Lpb"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 9n, 7n, 0n],
              [sym("lbl"), ".Lj0"],
              [sym("movz"), 1n, 12112n, 0n],
              [sym("movk"), 1n, 341n, 1n],
              [sym("b"), ".Lj2"],
              [sym("lbl"), ".Lq"],
              [sym("cbz"), 0n, ".Lqb"],
              [sym("movz"), 1n, 12104n, 0n],
              [sym("movk"), 1n, 341n, 1n],
              [sym("adr-lbl-add"), 9n, "xstr_7", 2n],
              [sym("b"), ".Lj1"],
              [sym("lbl"), ".Lqb"],
              [sym("movz"), 9n, 7n, 0n],
              [sym("lbl"), ".Lj1"],
              [sym("b"), ".Lj2"],
              [sym("lbl"), ".Lj2"],
              [sym("movz"), 16n, 12112n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 1n, 16n],
              [sym("bcond"), "ne", ".Lout"],
              [sym("mov-rr"), 0n, 9n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")],
              [sym("lbl"), ".Lout"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_jws", 0n, 32n, true, ltmSink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ],
    [
      "a64-neg-r536-ltm-x0-rewrite",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_k7c",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_k7c"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_k7g"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12112n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_jws"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_k7g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_k7g"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stur-x"), 21n, 29n, -16n],
              [sym("cbz"), 0n, ".Le2"],
              [sym("cmp-i"), 0n, 8n],
              [sym("bcond"), "eq", ".Lok"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("mov-rr"), 21n, 1n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Le2"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("add-i"), 0n, 0n, 8n],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldur-x"), 21n, 29n, -16n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_jws", 0n, 32n, true, ltmSink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ],
    [
      "a64-neg-r536-ltm-x1-rewrite-x9-kept",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_k8c",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_k8c"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_k8g"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_jws"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_k8g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_k8g"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stur-x"), 21n, 29n, -16n],
              [sym("cbz"), 0n, ".Le2"],
              [sym("cmp-i"), 0n, 8n],
              [sym("bcond"), "eq", ".Lok"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("mov-rr"), 9n, 1n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Le2"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("adr-lbl"), 1n, "xstr_7"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldur-x"), 21n, 29n, -16n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_jws", 0n, 32n, true, ltmSink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ],
    [
      "a64-neg-r536-ltm-order-e1-ok-e2",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_k9c",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_k9c"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_k9g"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12112n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_jws"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_k9g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_k9g"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lok"],
              [sym("cmp-i"), 0n, 8n],
              [sym("bcond"), "eq", ".Le2"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Le2"],
              [sym("movz"), 0n, 12112n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_jws", 0n, 32n, true, ltmSink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ],
    [
      "a64-neg-r536-movrr0-x9-with-390",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_kac",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_kac"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_kag"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12112n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_jws"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_kag",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_kag"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lok"],
              [sym("movz"), 1n, 12104n, 0n],
              [sym("movk"), 1n, 341n, 1n],
              [sym("movz"), 9n, 12112n, 0n],
              [sym("movk"), 9n, 341n, 1n],
              [sym("cbz"), 2n, ".Lsw"],
              [sym("movz"), 3n, 7n, 0n],
              [sym("lbl"), ".Lsw"],
              [sym("mov-rr"), 0n, 9n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_jws", 0n, 32n, true, ltmSink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ],
    [
      "a64-neg-r581-disc-clobber-no-copy",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r581nc",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581nc"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_r581ng"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("mov-rr"), 0n, 1n],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 2n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("bl"), "xfn_jws"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r581ng",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581ng"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lok"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_jws", 0n, 32n, true, ltmSink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ],
    [
      "a64-neg-r581-paired-csel-diff-cc",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r581dc",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581dc"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stur-x"), 21n, 29n, -16n],
              [sym("adr-lbl-add"), 2n, "xstr_7", 2n],
              [sym("cmp-i"), 0n, 8n],
              [sym("movz"), 3n, 12096n, 0n],
              [sym("movk"), 3n, 341n, 1n],
              [sym("movz"), 4n, 12104n, 0n],
              [sym("movk"), 4n, 341n, 1n],
              [sym("csel"), 3n, 3n, 4n, "ne"],
              [sym("csel"), 21n, 0n, 2n, "eq"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 3n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 21n],
              [sym("bl"), "xfn_jws"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ldur-x"), 21n, 29n, -16n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_jws", 0n, 32n, true, ltmSink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ],
    [
      "a64-neg-r581-paired-csel-same-k",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r581sk",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581sk"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stur-x"), 21n, 29n, -16n],
              [sym("adr-lbl-add"), 2n, "xstr_7", 2n],
              [sym("cmp-i"), 0n, 8n],
              [sym("movz"), 3n, 12104n, 0n],
              [sym("movk"), 3n, 341n, 1n],
              [sym("movz"), 4n, 12104n, 0n],
              [sym("movk"), 4n, 341n, 1n],
              [sym("csel"), 3n, 3n, 4n, "ne"],
              [sym("csel"), 21n, 0n, 2n, "ne"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 3n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 21n],
              [sym("bl"), "xfn_jws"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ldur-x"), 21n, 29n, -16n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          ["xfn_jws", 0n, 32n, true, ltmSink]
        ]
      ],
      "forbidden static code/data label address passed in x0 to xfn_jws (stores through parameter)"
    ]
  ];
}

/** R672 negative SIP fixtures: high TC slot `TCB+768` (`k=32`) exact pass-through. */
// local
/** @returns {readonly unknown[]} */
function xavA64NegR672SipCases() {
  return [
    [
      "a64-neg-r672-hi-tc-slot-exact",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r672tcnc",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r672tcnc"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("str-x"), 1n, 28n, 768n],
              [sym("bl"), "xfn_r672tcng"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r672tcng",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r672tcng"],
              [sym("ldr-x"), 2n, 28n, 768n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 2n, 3n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "xfn_r672tcnc@5: forbidden static code/data label address passed in tc to xfn_r672tcng"
    ],
    [
      "a64-neg-rt-err-i64-msg-returns",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_imsg",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_imsg"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("movz"), 0n, 0n, 0n],
              [sym("bl"), "rt_err_i64_msg"],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, 3n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "non-user-callable runtime routine: rt_err_i64_msg"
    ],
    [
      "a64-neg-slice-off3-keeps-taint",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_slc3c",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_slc3c"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_slc3g"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_slc3g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_slc3g"],
              [sym("and-bm"), 1n, 0n, 0n, 2n],
              [sym("cmp-i"), 1n, 5n],
              [sym("bcond"), "ne", ".Le"],
              [sym("ldur-x"), 1n, 0n, -5n],
              [sym("and-bm"), 1n, 1n, 61n, 4n],
              [sym("cmp-i"), 1n, 200n],
              [sym("bcond"), "ne", ".Le"],
              [sym("ldur-x"), 2n, 0n, 3n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 2n, 3n],
              [sym("lbl"), ".Le"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      "xfn_slc3c@4: forbidden static code/data label address passed in x0 to xfn_slc3g (stores through parameter)"
    ]
  ];
}

/** Positive AArch64 fixtures (R191h/R191i/R191j): add-i bound tightening, `movk hw=1` controls, and `-O2` `.Ltm` MV epilogue. */
/** @returns {readonly unknown[]} */
function xavA64R191hPosCases() {
  return [
    [
      "a64-pos-f64v-off3-len",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_fv3c",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_fv3c"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("bl"), "xfn_fv3g"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_fv3g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_fv3g"],
              [sym("and-bm"), 1n, 0n, 0n, 2n],
              [sym("cmp-i"), 1n, 5n],
              [sym("bcond"), "ne", ".Le"],
              [sym("ldur-x"), 1n, 0n, -5n],
              [sym("and-bm"), 1n, 1n, 61n, 4n],
              [sym("cmp-i"), 1n, 56n],
              [sym("bcond"), "ne", ".Le"],
              [sym("ldur-x"), 2n, 0n, 3n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 2n, 3n],
              [sym("lbl"), ".Le"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r191h-med1-distinct-src",
      true,
      xavA64R191hV2StrDump("xfn_hp1", "hello", [
        [sym("lbl"), "xfn_hp1"],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("mov-rr"), 29n, 31n],
        [sym("adr-lbl-add"), 0n, "xstr_0", 2n],
        [sym("add-i"), 0n, 0n, 14n],
        [sym("and-bm"), 1n, 1n, 0n, 7n],
        [sym("add-i"), 3n, 1n, 2n],
        [sym("cmp-i"), 3n, 5n],
        [sym("bcond"), "cs", ".Le"],
        [sym("ldr-rb"), 2n, 0n, 1n, 0n],
        [sym("movz"), 5n, 7n, 0n],
        [sym("stur-x"), 5n, 2n, 0n],
        [sym("lbl"), ".Le"],
        [sym("movz"), 0n, 7n, 0n],
        [sym("mov-rr"), 31n, 29n],
        [sym("ldp-post"), 29n, 30n, 31n, 2n],
        [sym("ret")]
      ])
    ],
    [
      "a64-pos-r191i-med2-x1-movk-hi16",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_ip1h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ip1h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_ip1g"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("and-bm"), 9n, 1n, 0n, 2n],
              [sym("cmp-i"), 9n, 5n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 1n, 3n],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_ip1g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ip1g"],
              [sym("adr-lbl"), 1n, "xfn_ip1g"],
              [sym("movk"), 1n, 5n, 1n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("movz"), 2n, 7n, 0n],
              [sym("movz"), 3n, 7n, 0n],
              [sym("movz"), 4n, 7n, 0n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("movz"), 6n, 7n, 0n],
              [sym("movz"), 7n, 7n, 0n],
              [sym("movz"), 16n, 8n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("str-x"), 29n, 28n, 224n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r191i-med2-x0-movk-hi16",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_ip0h",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ip0h"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("bl"), "xfn_ip0g"],
              [sym("and-bm"), 9n, 0n, 0n, 2n],
              [sym("cmp-i"), 9n, 5n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, 3n],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_ip0g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_ip0g"],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("movk"), 0n, 5n, 1n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r191j-o2-ltm-disc-clear",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_jp1c",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_jp1c"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_jp1g"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_jp1s"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_jp1g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_jp1g"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stur-x"), 21n, 29n, -16n],
              [sym("cbz"), 0n, ".Le2"],
              [sym("cmp-i"), 0n, 8n],
              [sym("bcond"), "eq", ".Lok"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("mov-rr"), 21n, 1n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Le2"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldur-x"), 21n, 29n, -16n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_jp1s",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_jp1s"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, 3n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r191j-o2-ltm-movrr01",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_jp2c",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_jp2c"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_jp2g"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_jp2s"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_jp2g",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_jp2g"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lok"],
              [sym("movz"), 1n, 12104n, 0n],
              [sym("movk"), 1n, 341n, 1n],
              [sym("cmp-i"), 0n, 8n],
              [sym("bcond"), "ne", ".Le2"],
              [sym("adr-lbl-add"), 0n, "xstr_7", 2n],
              [sym("b"), ".Lsw"],
              [sym("lbl"), ".Le2"],
              [sym("adr-lbl-add"), 0n, "xstr_8", 2n],
              [sym("lbl"), ".Lsw"],
              [sym("mov-rr"), 16n, 0n],
              [sym("mov-rr"), 0n, 1n],
              [sym("mov-rr"), 1n, 16n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_jp2s",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_jp2s"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, 3n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r581-disc-movrr-dreg-diamond",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r581pc",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581pc"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lalt"],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_r581pg"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("mov-rr"), 2n, 0n],
              [sym("mov-rr"), 0n, 1n],
              [sym("b"), ".Lj"],
              [sym("lbl"), ".Lalt"],
              [sym("movz"), 2n, 12096n, 0n],
              [sym("movk"), 2n, 341n, 1n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("lbl"), ".Lj"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 2n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("bl"), "xfn_r581ps"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r581pg",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581pg"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("cbz"), 0n, ".Lok"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("movz"), 1n, 7n, 0n],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r581ps",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581ps"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, 3n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r581-paired-csel-disc",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r581qc",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581qc"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("str-x"), 31n, 28n, 224n],
              [sym("bl"), "xfn_r581qg"],
              [sym("ldp-off"), 17n, 16n, 28n, 27n],
              [sym("cmp-r"), 16n, 29n],
              [sym("movz"), 16n, 7n, 0n],
              [sym("ccmp-i"), 17n, 1n, 4n, "eq"],
              [sym("csel"), 1n, 1n, 16n, "gt"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 0n, 16n],
              [sym("bcond"), "ne", ".Lskip"],
              [sym("mov-rr"), 0n, 1n],
              [sym("bl"), "xfn_r581qs"],
              [sym("lbl"), ".Lskip"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r581qg",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581qg"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("sub-i"), 31n, 31n, 32n],
              [sym("stur-x"), 19n, 29n, -16n],
              [sym("adr-lbl-add"), 3n, "xstr_7", 2n],
              [sym("cbnz"), 2n, ".Lerr"],
              [sym("movz"), 4n, 12096n, 0n],
              [sym("movk"), 4n, 341n, 1n],
              [sym("movz"), 5n, 12104n, 0n],
              [sym("movk"), 5n, 341n, 1n],
              [sym("cmp-i"), 0n, 8n],
              [sym("csel"), 4n, 4n, 5n, "ls"],
              [sym("csel"), 19n, 1n, 3n, "ls"],
              [sym("mov-rr"), 1n, 4n],
              [sym("b"), ".Lj"],
              [sym("lbl"), ".Lerr"],
              [sym("movz"), 1n, 12104n, 0n],
              [sym("movk"), 1n, 341n, 1n],
              [sym("mov-rr"), 19n, 3n],
              [sym("lbl"), ".Lj"],
              [sym("movz"), 16n, 12096n, 0n],
              [sym("movk"), 16n, 341n, 1n],
              [sym("cmp-r"), 1n, 16n],
              [sym("bcond"), "eq", ".Lok"],
              [sym("movz"), 0n, 12104n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("mov-rr"), 1n, 19n],
              [sym("b"), ".Ltm"],
              [sym("lbl"), ".Lok"],
              [sym("movz"), 0n, 12096n, 0n],
              [sym("movk"), 0n, 341n, 1n],
              [sym("mov-rr"), 1n, 19n],
              [sym("lbl"), ".Ltm"],
              [sym("movz"), 16n, 2n, 0n],
              [sym("str-x"), 16n, 28n, 216n],
              [sym("ldr-x"), 16n, 29n, 0n],
              [sym("str-x"), 16n, 28n, 224n],
              [sym("ldur-x"), 19n, 29n, -16n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r581qs",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r581qs"],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 0n, 3n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ],
    [
      "a64-pos-r672-hi-tc-slot-exact",
      true,
      [
        sym("xa-air-a64-mir-dump"),
        "a64-test",
        null,
        null,
        [
          [
            "xfn_r672tcpc",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r672tcpc"],
              [sym("stp-pre"), 29n, 30n, 31n, -2n],
              [sym("mov-rr"), 29n, 31n],
              [sym("adr-lbl-add"), 1n, "xstr_7", 2n],
              [sym("str-x"), 1n, 28n, 512n],
              [sym("movz"), 2n, 7n, 0n],
              [sym("str-x"), 2n, 28n, 768n],
              [sym("bl"), "xfn_r672tcpg"],
              [sym("movz"), 0n, 7n, 0n],
              [sym("mov-rr"), 31n, 29n],
              [sym("ldp-post"), 29n, 30n, 31n, 2n],
              [sym("ret")]
            ]
          ],
          [
            "xfn_r672tcpg",
            0n,
            32n,
            true,
            [
              [sym("lbl"), "xfn_r672tcpg"],
              [sym("ldr-x"), 2n, 28n, 768n],
              [sym("movz"), 5n, 7n, 0n],
              [sym("stur-x"), 5n, 2n, 3n],
              [sym("movz"), 0n, 7n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ]
  ];
}

