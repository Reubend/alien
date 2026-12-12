// [Alien pure view (ts) | 49 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * May x86-64 MIR instruction ins write OR leave undefined any EFLAGS bit? An explicit allowlist of non-writers
 * answers nil; every other opcode (every shift and rotate with any count form, ALU, compare, test, multiply,
 * divide, bit scan, ucomisd, call, syscall, and any unknown or future opcode) answers t. Labels are not classified.
 */
export function xaBeX64LeafFlagsMayWriteP(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  return al_bool((!(numberp(op) &&
    al_truthy(xaBeX64LeafInP(
      op,
      [
        1n,
        2n,
        3n,
        4n,
        14n,
        16n,
        38n,
        39n,
        40n,
        41n,
        42n,
        43n,
        44n,
        45n,
        51n,
        52n,
        56n,
        62n,
        76n,
        79n,
        80n,
        94n,
        95n,
        96n,
        114n,
        115n,
        120n,
        135n,
        136n,
        138n,
        140n,
        141n,
        142n,
        143n,
        144n,
        145n,
        148n,
        187n,
        188n,
        196n,
        197n,
        207n,
        245n,
        246n,
        247n,
        248n
      ]
    )))));
}

/**
 * May AArch64 MIR instruction ins write OR leave undefined any NZCV bit? Explicit non-writer allowlist (literal
 * opcode names, never a suffix match); `adds-*`, `subs-*`, `cmp-*`, `cmn-*`, `tst-*` (including `tst-bm` and
 * `tst-bm0`), `ccmp-i`, `fcmp-d`, every multiply / divide, every call and every unknown op answer t.
 */
export function xaBeA64LeafNzcvMayWriteP(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  return al_bool((!(symbolp(op) &&
    al_truthy(xaBeX64LeafInP(
      op,
      [
        sym("nop"),
        sym("movz"),
        sym("movn"),
        sym("movk"),
        sym("mov-rr"),
        sym("neg-r"),
        sym("mvn-r"),
        sym("clz"),
        sym("rbit"),
        sym("rev"),
        sym("rev32"),
        sym("add-i"),
        sym("sub-i"),
        sym("add-i12"),
        sym("sub-i12"),
        sym("ror-i32"),
        sym("ubfm"),
        sym("sbfm"),
        sym("and-bm"),
        sym("orr-bm"),
        sym("eor-bm"),
        sym("and-bm0"),
        sym("orr-bm0"),
        sym("eor-bm0"),
        sym("add-r"),
        sym("sub-r"),
        sym("and-r"),
        sym("bic-r"),
        sym("orr-r"),
        sym("orn-r"),
        sym("eor-r"),
        sym("add-r-lsl"),
        sym("add-r-lsr"),
        sym("add-r-asr"),
        sym("sub-r-lsl"),
        sym("sub-r-lsr"),
        sym("sub-r-asr"),
        sym("and-r-lsl"),
        sym("and-r-lsr"),
        sym("and-r-asr"),
        sym("orr-r-lsl"),
        sym("orr-r-lsr"),
        sym("orr-r-asr"),
        sym("eor-r-lsl"),
        sym("eor-r-lsr"),
        sym("eor-r-asr"),
        sym("lslv"),
        sym("lsrv"),
        sym("asrv"),
        sym("rorv"),
        sym("rorv32"),
        sym("csel"),
        sym("csinc"),
        sym("csinv"),
        sym("csneg"),
        sym("cset"),
        sym("ldr-x"),
        sym("str-x"),
        sym("ldr-w"),
        sym("str-w"),
        sym("ldrsw-x"),
        sym("ldr-h"),
        sym("str-h"),
        sym("ldrsh-x"),
        sym("ldr-b"),
        sym("str-b"),
        sym("ldrsb-x"),
        sym("ldr-d"),
        sym("str-d"),
        sym("ldr-s"),
        sym("str-s"),
        sym("ldur-x"),
        sym("stur-x"),
        sym("ldur-w"),
        sym("stur-w"),
        sym("ldursw-x"),
        sym("ldur-h"),
        sym("stur-h"),
        sym("ldursh-x"),
        sym("ldur-b"),
        sym("stur-b"),
        sym("ldursb-x"),
        sym("ldur-d"),
        sym("stur-d"),
        sym("ldur-s"),
        sym("stur-s"),
        sym("ldr-rx"),
        sym("str-rx"),
        sym("ldr-rw"),
        sym("str-rw"),
        sym("ldr-rh"),
        sym("str-rh"),
        sym("ldr-rb"),
        sym("str-rb"),
        sym("ldrsw-rx"),
        sym("ldrsh-rx"),
        sym("ldrsb-rx"),
        sym("ldr-rd"),
        sym("str-rd"),
        sym("ldr-rs"),
        sym("str-rs"),
        sym("ldp-off"),
        sym("stp-off"),
        sym("fcvt-ds"),
        sym("fcvt-sd")
      ]
    )))));
}

/** Index every label of the code vector: label -> instruction index. */
export function xaBeLeafMirLabels(code: unknown, i: unknown, lblOp: unknown, m: unknown): unknown {
  if ((i >= al_len(code))) {
    return m;
  } else {
    const ins = al_vec_ref(code, i);
    return xaBeLeafMirLabels(code, al_wrap((i + 1n)), lblOp, ((pairp(ins) && al_equal(head(ins), lblOp)) ? mapPut(m, nth(1n, ins), i) : m));
  }
}

/** Map every label to the list of indices of the branches naming it (tpos-fn gives a branch's label position). */
export function xaBeLeafMirPreds(code: unknown, i: unknown, isa: unknown, m: unknown): unknown {
  if ((i >= al_len(code))) {
    return m;
  } else {
    const ins = al_vec_ref(code, i);
    const l = xaBeLeafMirBrLbl(ins, isa);
    return xaBeLeafMirPreds(code, al_wrap((i + 1n)), isa, ((l === null) ? m : mapPut(m, l, cons(i, (m.has(l) ? (m.get(l) ?? null) : null)))));
  }
}

/** The label a direct branch names, or nil (x86-64 `jcc`/`jmp`; AArch64 `b`, `bcond`, `cbz`/`cbnz`, `tbz`/`tbnz`). */
export function xaBeLeafMirBrLbl(ins: unknown, isa: unknown): unknown {
  if ((!pairp(ins))) {
    return null;
  } else if (al_equal(isa, "x86-64")) {
    if (al_truthy(xaBeX64LeafInP(head(ins), [5n, 6n]))) {
      return nth(2n, ins);
    } else if (al_truthy(xaBeX64LeafInP(head(ins), [7n, 8n]))) {
      return nth(1n, ins);
    } else {
      return null;
    }
  } else if (al_eq(head(ins), sym("b"))) {
    return nth(1n, ins);
  } else if (al_truthy(xaBeX64LeafInP(head(ins), [sym("bcond"), sym("cbz"), sym("cbnz")]))) {
    return nth(2n, ins);
  } else if (al_truthy(xaBeX64LeafInP(head(ins), [sym("tbz"), sym("tbnz")]))) {
    return nth(3n, ins);
  } else {
    return null;
  }
}

/** True when instruction ins ends straight-line flow (no fallthrough): x86-64 `ret`/`jmp`, AArch64 `ret`/`b`. */
export function xaBeLeafMirTermP(ins: unknown, isa: unknown): unknown {
  return (
    pairp(ins)
      ? (
        al_equal(isa, "x86-64")
          ? xaBeX64LeafInP(head(ins), [21n, 7n, 8n])
          : xaBeX64LeafInP(head(ins), [sym("ret"), sym("b")])
      )
      : null
  );
}

/** True when ins is alignment padding (x86-64 `align16` forms). */
export function xaBeLeafMirPadP(ins: unknown): unknown {
  return (pairp(ins) ? xaBeX64LeafInP(head(ins), [51n, 191n]) : null);
}

/** Index of the instruction before i that can fall through into i (skipping padding), or -1 when none does. */
export function xaBeLeafMirFallPred(code: unknown, i: unknown, isa: unknown): unknown {
  if ((i < 1n)) {
    return -1n;
  } else if (al_truthy(xaBeLeafMirPadP(al_vec_ref(code, al_wrap((i - 1n)))))) {
    return xaBeLeafMirFallPred(code, al_wrap((i - 1n)), isa);
  } else if (al_truthy(xaBeLeafMirTermP(al_vec_ref(code, al_wrap((i - 1n))), isa))) {
    return -1n;
  } else {
    return al_wrap((i - 1n));
  }
}

/**
 * True when x86-64 MIR ins is legal in a prefix range: GPR ALU / move / flag / shift, bswap, bsf/bsr, mul/imul,
 * cqo, labels, padding, control flow, and the whitelisted GPR spill / reload of a private rbp slot (the clone body
 * reaches rbp only through descriptor spill slots). Any FPR/SIMD use, other memory access (rt_val_t too), division,
 * feature-gated `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
 */
export function xaBeX64LeafPreInsP(ins: unknown): unknown {
  return (
    pairp(ins)
      ? al_or(
        xaBeX64LeafInP(
          head(ins),
          [
            0n,
            1n,
            4n,
            5n,
            6n,
            7n,
            8n,
            10n,
            11n,
            12n,
            13n,
            14n,
            21n,
            22n,
            23n,
            24n,
            25n,
            26n,
            27n,
            28n,
            29n,
            30n,
            31n,
            32n,
            33n,
            34n,
            35n,
            36n,
            37n,
            51n,
            52n,
            56n,
            57n,
            58n,
            61n,
            62n,
            63n,
            64n,
            67n,
            76n,
            77n,
            78n,
            137n,
            138n,
            139n,
            140n,
            141n,
            145n,
            148n,
            163n,
            183n,
            191n,
            207n
          ]
        ),
        () => (
          (al_equal(head(ins), 2n) && al_equal(nth(2n, ins), 5n)) ||
          (al_equal(head(ins), 3n) && al_equal(nth(1n, ins), 5n))
        )
      )
      : null
  );
}

/**
 * True when AArch64 MIR ins is legal in a prefix range: GPR ALU / move / flag ops, rbit, clz, rev, smulh / umulh,
 * mul / madd / msub, labels and control flow. FP, memory, division and every unknown op are NON_PRE.
 */
export function xaBeA64LeafPreInsP(ins: unknown): unknown {
  return (
    pairp(ins)
      ? xaBeX64LeafInP(
        head(ins),
        [
          sym("lbl"),
          sym("nop"),
          sym("ret"),
          sym("b"),
          sym("bcond"),
          sym("cbz"),
          sym("cbnz"),
          sym("tbz"),
          sym("tbnz"),
          sym("movz"),
          sym("movn"),
          sym("movk"),
          sym("mov-rr"),
          sym("neg-r"),
          sym("mvn-r"),
          sym("clz"),
          sym("rbit"),
          sym("rev"),
          sym("rev32"),
          sym("add-i"),
          sym("sub-i"),
          sym("add-i12"),
          sym("sub-i12"),
          sym("ror-i32"),
          sym("ror-i64"),
          sym("ubfm"),
          sym("sbfm"),
          sym("and-bm"),
          sym("orr-bm"),
          sym("eor-bm"),
          sym("and-bm0"),
          sym("orr-bm0"),
          sym("eor-bm0"),
          sym("add-r"),
          sym("sub-r"),
          sym("and-r"),
          sym("bic-r"),
          sym("orr-r"),
          sym("orn-r"),
          sym("eor-r"),
          sym("mul"),
          sym("smulh"),
          sym("umulh"),
          sym("lslv"),
          sym("lsrv"),
          sym("asrv"),
          sym("rorv"),
          sym("rorv32"),
          sym("madd"),
          sym("msub"),
          sym("add-r-lsl"),
          sym("add-r-lsr"),
          sym("add-r-asr"),
          sym("sub-r-lsl"),
          sym("sub-r-lsr"),
          sym("sub-r-asr"),
          sym("and-r-lsl"),
          sym("and-r-lsr"),
          sym("and-r-asr"),
          sym("orr-r-lsl"),
          sym("orr-r-lsr"),
          sym("orr-r-asr"),
          sym("eor-r-lsl"),
          sym("eor-r-lsr"),
          sym("eor-r-asr"),
          sym("adds-r"),
          sym("subs-r"),
          sym("adds-i"),
          sym("subs-i"),
          sym("adds-i12"),
          sym("subs-i12"),
          sym("cmp-i"),
          sym("cmn-i"),
          sym("cmp-i12"),
          sym("cmn-i12"),
          sym("tst-bm"),
          sym("tst-bm0"),
          sym("cmp-r"),
          sym("cmp-r-asr63"),
          sym("tst-r"),
          sym("cmp-r-lsl"),
          sym("cmp-r-lsr"),
          sym("cmp-r-asr"),
          sym("tst-r-lsl"),
          sym("tst-r-lsr"),
          sym("tst-r-asr"),
          sym("ccmp-i"),
          sym("csel"),
          sym("csinc"),
          sym("csinv"),
          sym("csneg"),
          sym("cset")
        ]
      )
      : null
  );
}

/**
 * Forward OR fixpoint of `touched` (a NON_PRE instruction executed) over the clone CFG from the entry (index 0,
 * synthetic incoming `false`). Fails ('fail) when a branch to the bailout label is reachable with touched = t, so
 * no NON_PRE instruction is ever hoisted across a cut; returns t otherwise.
 */
export function xaBeLeafPrefixOkP(code: unknown, isa: unknown, bail: unknown): unknown {
  const lbls = xaBeLeafMirLabels(code, 0n, (al_equal(isa, "x86-64") ? 0n : sym("lbl")), new Map());
  return xaBeLeafPrefixWl(code, isa, bail, lbls, [cons(0n, null)], new Map());
}

/** Worklist over (index . touched) entry states; st maps a block-start index to the joined touched state seen. */
export function xaBeLeafPrefixWl(code: unknown, isa: unknown, bail: unknown, lbls: unknown, wl: unknown, st: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const i = head(head(wl));
    const tin = tail(head(wl));
    const old = (st.has(i) ? (st.get(i) ?? null) : sym("none"));
    if ((al_equal(old, true) || (al_equal(old, null) && (tin === null)))) {
      return xaBeLeafPrefixWl(code, isa, bail, lbls, tail(wl), st);
    } else {
      const r = xaBeLeafPrefixBlk(code, isa, bail, lbls, al_wrap((i + 1n)), (al_truthy(tin) ? tin : al_equal(old, true)), tail(wl));
      if (al_eq(r, sym("fail"))) {
        return null;
      } else {
        return xaBeLeafPrefixWl(code, isa, bail, lbls, r, mapPut(st, i, (al_truthy(tin) ? tin : al_equal(old, true))));
      }
    }
  }
}

/** Walk straight-line code from i with touched state tin, pushing successor states; 'fail at a touched bailout. */
export function xaBeLeafPrefixBlk(code: unknown, isa: unknown, bail: unknown, lbls: unknown, i: unknown, tin: unknown, wl: unknown): unknown {
  if ((i >= al_len(code))) {
    return wl;
  } else {
    const ins = al_vec_ref(code, i);
    const l = xaBeLeafMirBrLbl(ins, isa);
    const lblP = (pairp(ins) && al_equal(head(ins), (al_equal(isa, "x86-64") ? 0n : sym("lbl"))));
    const t1 = (
      al_truthy(tin)
        ? tin
        : al_bool((!(al_truthy((al_equal(isa, "x86-64") ? xaBeX64LeafPreInsP(ins) : xaBeA64LeafPreInsP(ins))))))
    );
    if ((al_truthy(lblP) && (i > 0n))) {
      return cons(cons(i, tin), wl);
    } else if ((al_equal(l, bail) && al_truthy(tin))) {
      return sym("fail");
    } else if (al_truthy(xaBeLeafMirTermP(ins, isa))) {
      if (((l === null) || al_equal(l, bail))) {
        return wl;
      } else if (lbls.has(l)) {
        return cons(cons((lbls.get(l) ?? null), tin), wl);
      } else {
        return sym("fail");
      }
    } else if (((!(l === null)) && (!(al_equal(l, bail))))) {
      if (lbls.has(l)) {
        return xaBeLeafPrefixBlk(code, isa, bail, lbls, al_wrap((i + 1n)), t1, cons(cons((lbls.get(l) ?? null), tin), wl));
      } else {
        return sym("fail");
      }
    } else {
      return xaBeLeafPrefixBlk(code, isa, bail, lbls, al_wrap((i + 1n)), t1, wl);
    }
  }
}

/** True when x86-64 MIR ins may write GPR r (unknown opcodes write every register). */
export function xaBeX64LeafWritesP(ins: unknown, r: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!numberp(op))) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      0n,
      5n,
      6n,
      7n,
      8n,
      21n,
      51n,
      191n,
      10n,
      13n,
      22n,
      28n,
      91n,
      3n,
      39n,
      136n,
      144n,
      142n,
      41n,
      43n,
      45n,
      188n,
      248n,
      96n,
      115n
    ]
  ))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(op, [63n, 64n, 65n, 66n]))) {
    return (al_bool((r === 0n)) || al_bool((r === 2n)));
  } else if ((op === 52n)) {
    return al_bool((r === 2n));
  } else if (al_truthy(xaBeX64LeafInP(op, [76n, 140n, 145n]))) {
    return al_equal(nth(2n, ins), r);
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      83n,
      86n,
      87n,
      88n,
      89n,
      90n,
      94n,
      95n,
      114n,
      116n,
      117n,
      152n,
      168n,
      184n,
      185n,
      195n,
      196n,
      197n,
      79n,
      92n
    ]
  ))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      1n,
      2n,
      4n,
      11n,
      12n,
      14n,
      16n,
      23n,
      24n,
      25n,
      26n,
      27n,
      29n,
      30n,
      31n,
      32n,
      33n,
      34n,
      35n,
      36n,
      37n,
      38n,
      40n,
      42n,
      44n,
      56n,
      57n,
      58n,
      61n,
      62n,
      67n,
      69n,
      77n,
      78n,
      80n,
      120n,
      135n,
      137n,
      138n,
      139n,
      141n,
      143n,
      148n,
      163n,
      183n,
      187n,
      189n,
      207n,
      245n,
      246n,
      247n
    ]
  ))) {
    return al_equal(nth(1n, ins), r);
  } else {
    return true;
  }
}

/**
 * True when x86-64 ins tests 64-bit register r for zero and leaves ZF = (r == 0): `test r, r`, `cmp r, 0`, or a
 * ZF producer P writing r (64-bit add/sub/and/or/xor/neg register forms, the immediate forms with a nonzero
 * immediate, or an immediate shl/shr/sar whose count is nonzero mod 64), so ZF tests the value left in r.
 */
export function xaBeX64LeafZeroTestP(ins: unknown, r: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!(numberp(op) && al_equal(nth(1n, ins), r)))) {
    return null;
  } else if ((op === 28n)) {
    return al_equal(nth(2n, ins), r);
  } else if ((op === 10n)) {
    return al_equal(nth(2n, ins), 0n);
  } else if (al_truthy(xaBeX64LeafInP(op, [23n, 24n, 25n, 26n]))) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(op, [11n, 12n, 31n, 32n, 33n]))) {
    return (numberp(nth(2n, ins)) && al_bool((!(nth(2n, ins) === 0n))));
  } else if ((op === 61n)) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(op, [34n, 35n, 36n]))) {
    return (numberp(nth(2n, ins)) && al_bool((!((nth(2n, ins) & 63n) === 0n))));
  } else {
    return null;
  }
}

/**
 * The witness `(kind . val)` of AIR division name in the validator's per-division table wits (records
 * `(name kind . val)`), or nil. Only a W1 record `('w1 . u)` with a nonzero normalized word u or a W2 record
 * `('w2 . sar-p)` authorizes a MIR division; `('none . nil)`, a missing name and any other shape authorize nothing.
 */
export function xaBeLeafWitOf(wits: unknown, name: unknown): unknown {
  if (((wits === null) || (name === null))) {
    return null;
  } else if ((pairp(head(wits)) && al_equal(head(head(wits)), name) && pairp(tail(head(wits))))) {
    const w = tail(head(wits));
    if (((al_eq(head(w), sym("w1")) && numberp(tail(w)) && (!(tail(w) === 0n))) ||
      al_eq(head(w), sym("w2")))) {
      return w;
    } else {
      return null;
    }
  } else {
    return xaBeLeafWitOf(tail(wits), name);
  }
}

/**
 * True when witness w is a W2 record (only a surviving zero test proves its division), resp. a W2 record naming the
 * one `sar 3` link of the copy chain.
 */
export function xaBeLeafW2P(w: unknown): unknown {
  return (pairp(w) && al_eq(head(w), sym("w2")));
}

export function xaBeLeafSarOkP(w: unknown): unknown {
  return (al_truthy(xaBeLeafW2P(w)) ? al_bool((!(tail(w) === null))) : null);
}

/**
 * True when the normalized 64-bit word u0 of a MIR constant divisor is the nonzero AIR word of W1 witness w (a W2 or
 * missing witness never accepts a constant).
 */
export function xaBeLeafW1WordOkP(u0: unknown, w: unknown): unknown {
  return (
    pairp(w) &&
    (
      al_eq(head(w), sym("w1")) &&
      (numberp(u0) && (numberp(tail(w)) && (al_bool((!(u0 === 0n))) && al_bool((u0 === tail(w))))))
    )
  );
}

/**
 * W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
 * starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
 * other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
 * test never satisfies W1 (Sol R2-H1). W2: only a zero test of the chain register whose nonzero edge leads to the
 * division with zero intervening writes (the not-taken edge of an adjacent `test/cmp; je`, or the taken edge of an
 * adjacent `test/cmp; jne`), never a constant. Copy links are `mov cur, src` and, ONLY under `('w2 . t)`, at most one
 * `sar cur, 3` whose input carries a MIR low3-zero proof on every path (`xa-be-x64-leaf-zwalk` from the tagged entry
 * registers zin): `test r, r; je bail; sar r, 3; div r` divides by zero for an unconstrained r = 1..7 (Neon R1 HIGH-1,
 * Sol R2-H1). A path reaching the clone entry, the synthetic C-call edge, fails; seen guards revisited labels.
 */
export function xaBeX64LeafWwalk(code: unknown, lbls: unknown, preds: unknown, p: unknown, cur: unknown, sarP: unknown, w: unknown, zin: unknown, seen: unknown, fuel: unknown): unknown {
  if (((p < 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(op, 0n)) {
      const l = nth(1n, ins);
      if ((seen.has(l) ||
        (p === 0n) ||
        ((!preds.has(l)) && (xaBeLeafMirFallPred(code, p, "x86-64") < 0n)))) {
        return null;
      } else {
        return xaBeX64LeafWpreds(code, lbls, preds, (preds.has(l) ? (preds.get(l) ?? null) : null), xaBeLeafMirFallPred(code, p, "x86-64"), cur, sarP, w, zin, mapPut(seen, l, true), al_wrap((fuel - 1n)));
      }
    } else if (al_truthy(xaBeX64LeafInP(op, [5n, 6n]))) {
      if ((al_truthy(xaBeLeafW2P(w)) &&
        al_equal(nth(1n, ins), "e") &&
        (p > 0n) &&
        al_truthy(xaBeX64LeafZeroTestP(al_vec_ref(code, al_wrap((p - 1n))), cur)))) {
        return true;
      } else {
        return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), cur, sarP, w, zin, seen, al_wrap((fuel - 1n)));
      }
    } else if ((!(al_truthy(xaBeX64LeafWritesP(ins, cur))))) {
      return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), cur, sarP, w, zin, seen, al_wrap((fuel - 1n)));
    } else if ((al_equal(op, 1n) && numberp(nth(2n, ins)))) {
      return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), nth(2n, ins), sarP, w, zin, seen, al_wrap((fuel - 1n)));
    } else if ((al_equal(op, 36n) &&
      al_equal(nth(2n, ins), 3n) &&
      (!al_truthy(sarP)) &&
      al_truthy(xaBeLeafSarOkP(w)) &&
      al_truthy(xaBeX64LeafZwalk(code, preds, al_wrap((p - 1n)), cur, zin, new Map(), 256n)))) {
      return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), cur, true, w, zin, seen, al_wrap((fuel - 1n)));
    } else if ((al_equal(op, 4n) && (!al_truthy(sarP)))) {
      return (numberp(nth(2n, ins)) ? xaBeLeafW1WordOkP(tail(xaBeLeafIvWord(nth(2n, ins))), w) : null);
    } else {
      return null;
    }
  }
}

/**
 * Every predecessor of a label (branches js, plus the fallthrough index fp when >= 0) must reach a witness: under W2 the
 * taken edge of an adjacent zero test of cur and `jne` is one; a `je` edge into the label is rejected; every other edge
 * (and, under W1, every zero-test edge) continues the walk.
 */
export function xaBeX64LeafWpreds(code: unknown, lbls: unknown, preds: unknown, js: unknown, fp: unknown, cur: unknown, sarP: unknown, w: unknown, zin: unknown, seen: unknown, fuel: unknown): unknown {
  if ((js === null)) {
    if ((fp >= 0n)) {
      return xaBeX64LeafWwalk(code, lbls, preds, fp, cur, sarP, w, zin, seen, fuel);
    } else {
      return true;
    }
  } else {
    const j = head(js);
    const b = al_vec_ref(code, j);
    return (
      al_truthy((
        (al_truthy(xaBeLeafW2P(w)) &&
          al_truthy(xaBeX64LeafInP(head(b), [5n, 6n])) &&
          al_equal(nth(1n, b), "ne") &&
          (j > 0n) &&
          al_truthy(xaBeX64LeafZeroTestP(al_vec_ref(code, al_wrap((j - 1n))), cur)))
          ? true
          : (
            (!(al_truthy(xaBeX64LeafInP(head(b), [5n, 6n])) && al_equal(nth(1n, b), "e")))
              ? xaBeX64LeafWwalk(code, lbls, preds, al_wrap((j - 1n)), cur, sarP, w, zin, seen, fuel)
              : null
          )
      ))
        ? xaBeX64LeafWpreds(code, lbls, preds, tail(js), fp, cur, sarP, w, zin, seen, fuel)
        : null
    );
  }
}

/**
 * MIR low3-zero proof for the `sar 3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero just
 * after index p on EVERY path, independently of the selector. Seeds: the clone entry (index 0, never a branch target)
 * holds a tagged word in exactly the entry registers zin (each `tagged-*` representation tag of the validator enters
 * packed by `shl 3`), `shl r, k` with k mod 64 >= 3, a constant word divisible by 8, and `xor r, r`. Transfers: copies,
 * `shl` by a smaller count, `neg`, `and` with a Z operand or an immediate divisible by 8, `add`/`sub`/`or`/`xor` and
 * `lea r, [b + d]` of Z operands, `imul` with a Z factor. Anything else, a label revisited on one path, the clone entry
 * outside zin, or exhausted fuel fails closed (a decline, never an admission).
 */
export function xaBeX64LeafZwalk(code: unknown, preds: unknown, p: unknown, r: unknown, zin: unknown, seen: unknown, fuel: unknown): unknown {
  if (((p < 0n) || (fuel <= 0n) || (!numberp(r)))) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(op, 0n)) {
      const l = nth(1n, ins);
      const fp = xaBeLeafMirFallPred(code, p, "x86-64");
      if (seen.has(l)) {
        return null;
      } else if ((p === 0n)) {
        return ((!preds.has(l)) ? xaBeX64LeafInP(r, zin) : null);
      } else if (((!preds.has(l)) && (fp < 0n))) {
        return null;
      } else {
        return xaBeX64LeafZpreds(code, preds, (preds.has(l) ? (preds.get(l) ?? null) : null), fp, r, zin, mapPut(seen, l, true), al_wrap((fuel - 1n)));
      }
    } else if ((!(al_truthy(xaBeX64LeafWritesP(ins, r))))) {
      return xaBeX64LeafZwalk(code, preds, al_wrap((p - 1n)), r, zin, seen, al_wrap((fuel - 1n)));
    } else if ((!(al_equal(nth(1n, ins), r)))) {
      return null;
    } else {
      return xaBeX64LeafZdef(code, preds, al_wrap((p - 1n)), ins, op, r, zin, seen, al_wrap((fuel - 1n)), (fuel >> 1n));
    }
  }
}

/** Every predecessor of a label (branches js, then the fallthrough index fp when >= 0) proves r low3-zero. */
export function xaBeX64LeafZpreds(code: unknown, preds: unknown, js: unknown, fp: unknown, r: unknown, zin: unknown, seen: unknown, fuel: unknown): unknown {
  if ((js === null)) {
    return ((fp < 0n) ? true : xaBeX64LeafZwalk(code, preds, fp, r, zin, seen, fuel));
  } else {
    return (
      al_truthy(xaBeX64LeafZwalk(code, preds, head(js), r, zin, seen, fuel))
        ? xaBeX64LeafZpreds(code, preds, tail(js), fp, r, zin, seen, fuel)
        : null
    );
  }
}

/**
 * Low3-zero transfer of the instruction ins writing r (its destination), with q its predecessor index; a binary
 * operation splits the fuel h between its two operand walks.
 */
export function xaBeX64LeafZdef(code: unknown, preds: unknown, q: unknown, ins: unknown, op: unknown, r: unknown, zin: unknown, seen: unknown, f1: unknown, h: unknown): unknown {
  const a = nth(2n, ins);
  if ((op === 1n)) {
    return xaBeX64LeafZwalk(code, preds, q, a, zin, seen, f1);
  } else if ((op === 4n)) {
    return (numberp(a) && al_bool((al_mod(tail(xaBeLeafIvWord(a)), 8n) === 0n)));
  } else if ((al_truthy(xaBeX64LeafInP(op, [27n, 163n])) && al_equal(a, r))) {
    return true;
  } else if ((op === 34n)) {
    return (
      numberp(a)
        ? (((a & 63n) >= 3n) ? true : xaBeX64LeafZwalk(code, preds, q, r, zin, seen, f1))
        : null
    );
  } else if ((op === 61n)) {
    return xaBeX64LeafZwalk(code, preds, q, r, zin, seen, f1);
  } else if ((op === 31n)) {
    return (
      numberp(a)
        ? ((al_mod(a, 8n) === 0n) ? true : xaBeX64LeafZwalk(code, preds, q, r, zin, seen, f1))
        : null
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [11n, 12n, 32n, 33n]))) {
    return (
      numberp(a)
        ? ((al_mod(a, 8n) === 0n) ? xaBeX64LeafZwalk(code, preds, q, r, zin, seen, f1) : null)
        : null
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [26n, 37n]))) {
    return al_or(
      xaBeX64LeafZwalk(code, preds, q, r, zin, seen, h),
      () => xaBeX64LeafZwalk(code, preds, q, a, zin, seen, h)
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [23n, 24n, 25n, 27n]))) {
    return (
      al_truthy(xaBeX64LeafZwalk(code, preds, q, r, zin, seen, h))
        ? xaBeX64LeafZwalk(code, preds, q, a, zin, seen, h)
        : null
    );
  } else if ((op === 14n)) {
    return (
      numberp(nth(3n, ins))
        ? ((al_mod(nth(3n, ins), 8n) === 0n) ? xaBeX64LeafZwalk(code, preds, q, a, zin, seen, f1) : null)
        : null
    );
  } else {
    return null;
  }
}

/**
 * Operand binding (Section 3.4 (b)/(c); Sol R2-H1, Sol R3-H1, Neon R4-H1): true when register r holds, just after index
 * p on EVERY path, the value of the AIR operand location loc the selector recorded in the division's identity tag.
 * `(imm . u)`: a materialization of the normalized word u reached through copy links (`xor r, r` for u = 0). `(gpr . g)` or
 * `(mem . off)`: a copy chain (register moves, private-slot spills and reloads) that reads loc, or copies its value into
 * loc, at a point after which loc is never rewritten on the way to the division. The one exemption is for loc = rdx and
 * names exact instruction indices: ex lists THIS division's own rdx clobbers `(s . e)` as its sequence proof found them
 * (the reaching `xor edx, edx` / `mov rdx, 0` of an unsigned `div`; the adjacent `cqo` of an `idiv` and the
 * `mov rdx, INT64_MIN` of its proved INT64_MIN / -1 guard), e giving the shadow where rdx may hold that clobber's
 * output: the label-free, branch-free straight-line range [s, e] for the `xor` and the `cqo`, and for the guard's
 * INT64_MIN the map of every index its value may reach in the clone CFG (`xa-be-x64-leaf-min-reach`, Neon R4-H1). A
 * binding of rdx inside a shadow is refused, so rdx is never bound where it may still hold a clobber's output; any other
 * rdx write, whatever its shape, a revisited label, or the clone entry fails closed.
 */
export function xaBeX64LeafBindP(code: unknown, preds: unknown, p: unknown, r: unknown, loc: unknown, ex: unknown): unknown {
  return (
    pairp(loc)
      ? (
        al_truthy(xaBeX64LeafInP(head(loc), [sym("imm"), sym("gpr"), sym("mem")]))
          ? (
            numberp(tail(loc))
              ? (
                numberp(r)
                  ? xaBeX64LeafBwalk(code, preds, p, cons(sym("gpr"), r), loc, ex, null, new Map(), 512n)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

export function xaBeX64LeafBwalk(code: unknown, preds: unknown, p: unknown, cur: unknown, loc: unknown, ex: unknown, dirty: unknown, seen: unknown, fuel: unknown): unknown {
  if ((al_equal(cur, loc) && (!al_truthy(dirty)) && (!(al_truthy(xaBeX64LeafRdxShadowP(p, loc, ex)))))) {
    return true;
  } else if (((p < 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(op, 0n)) {
      const l = nth(1n, ins);
      const fp = xaBeLeafMirFallPred(code, p, "x86-64");
      if ((seen.has(l) || (p === 0n) || ((!preds.has(l)) && (fp < 0n)))) {
        return null;
      } else {
        return xaBeX64LeafBpreds(code, preds, (preds.has(l) ? (preds.get(l) ?? null) : null), fp, cur, loc, ex, dirty, mapPut(seen, l, true), al_wrap((fuel - 1n)));
      }
    } else {
      const c1 = xaBeX64LeafChainSrc(ins, cur, loc);
      if (((!al_truthy(dirty)) &&
        (!(al_truthy(xaBeX64LeafRdxShadowP(p, loc, ex)))) &&
        al_truthy(xaBeX64LeafCopyIntoLocP(ins, cur, loc)))) {
        return true;
      } else if (al_eq(c1, sym("done"))) {
        return true;
      } else if (al_eq(c1, sym("fail"))) {
        return null;
      } else {
        return xaBeX64LeafBwalk(code, preds, al_wrap((p - 1n)), c1, loc, ex, (
          al_truthy(dirty)
            ? dirty
            : (
              (!(al_eq(head(loc), sym("imm"))))
                ? (
                  al_truthy(xaBeX64LeafLocWrittenP(ins, loc))
                    ? al_bool((!(al_truthy(xaBeX64LeafDivClobberP(p, loc, ex)))))
                    : null
                )
                : null
            )
        ), seen, al_wrap((fuel - 1n)));
      }
    }
  }
}

export function xaBeX64LeafBpreds(code: unknown, preds: unknown, js: unknown, fp: unknown, cur: unknown, loc: unknown, ex: unknown, dirty: unknown, seen: unknown, fuel: unknown): unknown {
  if ((js === null)) {
    return ((fp < 0n) ? true : xaBeX64LeafBwalk(code, preds, fp, cur, loc, ex, dirty, seen, fuel));
  } else {
    return (
      al_truthy(xaBeX64LeafBwalk(code, preds, head(js), cur, loc, ex, dirty, seen, fuel))
        ? xaBeX64LeafBpreds(code, preds, tail(js), fp, cur, loc, ex, dirty, seen, fuel)
        : null
    );
  }
}

/**
 * The chain location just before x86-64 ins for chain location cur (`(gpr . r)` or `(mem . off)`): cur when ins writes
 * neither it nor anything it names, the source of a copy into cur (`mov r, s`, a private-slot reload `mov r, [rbp+off]`,
 * a spill `mov [rbp+off], s`), 'done for the materialization of the bound immediate `(imm . u)`, else 'fail.
 */
export function xaBeX64LeafChainSrc(ins: unknown, cur: unknown, loc: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  const a = (pairp(ins) ? nth(2n, ins) : null);
  if (al_eq(head(cur), sym("gpr"))) {
    const r = tail(cur);
    if ((!(al_truthy(xaBeX64LeafWritesP(ins, r))))) {
      return cur;
    } else if ((!(al_equal(nth(1n, ins), r)))) {
      return sym("fail");
    } else if ((al_equal(op, 1n) && numberp(a))) {
      return cons(sym("gpr"), a);
    } else if ((al_equal(op, 2n) && al_equal(a, 5n) && numberp(nth(3n, ins)))) {
      return cons(sym("mem"), nth(3n, ins));
    } else if ((al_eq(head(loc), sym("imm")) && al_equal(op, 4n) && numberp(a))) {
      if ((tail(xaBeLeafIvWord(a)) === tail(loc))) {
        return sym("done");
      } else {
        return sym("fail");
      }
    } else if ((al_eq(head(loc), sym("imm")) && al_truthy(xaBeX64LeafInP(op, [27n, 163n])) && al_equal(a, r))) {
      if ((tail(loc) === 0n)) {
        return sym("done");
      } else {
        return sym("fail");
      }
    } else {
      return sym("fail");
    }
  } else if ((al_equal(op, 3n) &&
    al_equal(nth(1n, ins), 5n) &&
    al_equal(a, tail(cur)) &&
    numberp(nth(3n, ins)))) {
    return cons(sym("gpr"), nth(3n, ins));
  } else if (al_truthy(xaBeX64LeafSlotWrittenP(ins, tail(cur)))) {
    return sym("fail");
  } else {
    return cur;
  }
}

/**
 * True when ins copies the chain location cur into the bound location loc (`mov g, c`, a spill `mov [rbp+off], c`, or a
 * reload `mov g, [rbp+off]` of the chain's slot): with loc never rewritten afterwards, both hold the chain value.
 */
export function xaBeX64LeafCopyIntoLocP(ins: unknown, cur: unknown, loc: unknown): unknown {
  return (
    pairp(ins)
      ? ((al_eq(head(loc), sym("gpr")) && al_eq(head(cur), sym("gpr"))) ? al_equal(ins, [1n, tail(loc), tail(cur)]) : ((al_eq(head(loc), sym("mem")) && al_eq(head(cur), sym("gpr"))) ? al_equal(ins, [3n, 5n, tail(loc), tail(cur)]) : ((al_eq(head(loc), sym("gpr")) && al_eq(head(cur), sym("mem"))) ? al_equal(ins, [2n, tail(loc), 5n, tail(cur)]) : null)))
      : null
  );
}

/** True when ins may write the 8-byte private slot [rbp + off] (any rbp-based store overlapping it). */
export function xaBeX64LeafSlotWrittenP(ins: unknown, off: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  return (
    (!numberp(op))
      ? true
      : (
        al_truthy(xaBeX64LeafInP(op, [3n, 39n, 96n, 115n, 136n, 142n, 144n]))
          ? (
            al_equal(nth(1n, ins), 5n) &&
            (
              al_bool((!(numberp(nth(2n, ins))))) ||
              (al_bool((nth(2n, ins) < al_wrap((off + 8n)))) && al_bool((al_wrap((nth(2n, ins) + 8n)) > off)))
            )
          )
          : null
      )
  );
}

/** True when ins may write the bound location loc. */
export function xaBeX64LeafLocWrittenP(ins: unknown, loc: unknown): unknown {
  if (al_eq(head(loc), sym("gpr"))) {
    return xaBeX64LeafWritesP(ins, tail(loc));
  } else {
    return xaBeX64LeafSlotWrittenP(ins, tail(loc));
  }
}

/**
 * True when loc is rdx and index p is one of THIS division's own rdx clobbers ex (`(s . e)` records): a write with the
 * same shape at any other index (another division's, or an unrelated `mov rdx, INT64_MIN`) is never exempt.
 */
export function xaBeX64LeafDivClobberP(p: unknown, loc: unknown, ex: unknown): unknown {
  return (al_equal(loc, cons(sym("gpr"), 2n)) ? xaBeX64LeafExAtP(ex, p) : null);
}

export function xaBeX64LeafExAtP(ex: unknown, p: unknown): unknown {
  if ((ex === null)) {
    return null;
  } else if ((head(head(ex)) === p)) {
    return true;
  } else {
    return xaBeX64LeafExAtP(tail(ex), p);
  }
}

/**
 * True when loc is rdx and the point just after index p lies in the shadow of one of the division's own rdx clobbers ex
 * (the range [s, e], or the index map e), where rdx may hold the clobber's output rather than the AIR operand.
 */
export function xaBeX64LeafRdxShadowP(p: unknown, loc: unknown, ex: unknown): unknown {
  return (al_equal(loc, cons(sym("gpr"), 2n)) ? xaBeX64LeafInShadowP(ex, p) : null);
}

export function xaBeX64LeafInShadowP(ex: unknown, p: unknown): unknown {
  const e = ((ex === null) ? null : tail(head(ex)));
  if ((ex === null)) {
    return null;
  } else if (al_truthy((numberp(e) ? (al_bool((p >= head(head(ex)))) && al_bool((p <= e))) : al_bool(e.has(p))))) {
    return true;
  } else {
    return xaBeX64LeafInShadowP(tail(ex), p);
  }
}

/** True when no branch lies in the index range [lo, hi). */
export function xaBeX64LeafNoBranchIn(code: unknown, lo: unknown, hi: unknown): unknown {
  if ((lo >= hi)) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(head(al_vec_ref(code, lo)), [5n, 6n, 7n, 8n]))) {
    return null;
  } else {
    return xaBeX64LeafNoBranchIn(code, al_wrap((lo + 1n)), hi);
  }
}

/**
 * Index of the nearest straight-line instruction before p zeroing rdx (`xor edx, edx`, `xor rdx, rdx`, `mov rdx, 0`)
 * with zero intervening labels, branches or writes to rdx, or -1: the unsigned `div`'s own high-half initialization,
 * whose shadow up to the division is therefore label-free and branch-free.
 */
export function xaBeX64LeafRdxZero(code: unknown, p: unknown): unknown {
  if ((p < 0n)) {
    return -1n;
  } else if (al_truthy(member(al_vec_ref(code, p), [[163n, 2n, 2n], [27n, 2n, 2n], [4n, 2n, 0n]]))) {
    return p;
  } else if (al_truthy(xaBeX64LeafInP(head(al_vec_ref(code, p)), [0n, 5n, 6n, 7n, 8n]))) {
    return -1n;
  } else if (al_truthy(xaBeX64LeafWritesP(al_vec_ref(code, p), 2n))) {
    return -1n;
  } else {
    return xaBeX64LeafRdxZero(code, al_wrap((p - 1n)));
  }
}

/**
 * True when registers a and b hold the same value just after index p: equal, or a straight-line `mov a, b` /
 * `mov b, a` reached with zero intervening writes to either.
 */
export function xaBeX64LeafSameValP(code: unknown, p: unknown, a: unknown, b: unknown): unknown {
  if (al_equal(a, b)) {
    return true;
  } else if ((p < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    if (al_equal(head(ins), 0n)) {
      return null;
    } else if ((al_equal(ins, [1n, a, b]) || al_equal(ins, [1n, b, a]))) {
      return true;
    } else if ((al_truthy(xaBeX64LeafWritesP(ins, a)) || al_truthy(xaBeX64LeafWritesP(ins, b)))) {
      return null;
    } else {
      return xaBeX64LeafSameValP(code, al_wrap((p - 1n)), a, b);
    }
  }
}

/** Index of the reaching straight-line definition of r before p (no other write in between), or -1. */
export function xaBeX64LeafReachDef(code: unknown, p: unknown, r: unknown): unknown {
  if ((p < 0n)) {
    return -1n;
  } else if (al_equal(head(al_vec_ref(code, p)), 0n)) {
    return -1n;
  } else if (al_truthy(xaBeX64LeafWritesP(al_vec_ref(code, p), r))) {
    return p;
  } else {
    return xaBeX64LeafReachDef(code, al_wrap((p - 1n)), r);
  }
}

/**
 * Signed overflow proof for the `idiv` at index i (`cqo` at i - 1): the selector's guard
 * `cmp r_div, -1; jne ok; mov r_min, INT64_MIN; cmp r_num, r_min; jne ok; ...; ok: cqo; idiv r_div` with `ok`
 * entered ONLY through the two adjacent `jne` edges (no fallthrough, no other branch), r_div holding the divisor
 * and r_num the dividend `rax`; or a dividend whose reaching definition is `mov rax, s` (s != INT64_MIN) or
 * `xor eax, eax` / `xor rax, rax`. Returns the division's own rdx clobbers for the operand bindings, the `cqo` with
 * shadow [i - 1, i - 1] and, when the proved guard materializes INT64_MIN in rdx at d, that instruction (Sol R3-H1)
 * with its exact CFG shadow (Neon R4-H1: a `jne ok` falls through with rdx still INT64_MIN); nil when the proof fails.
 */
export function xaBeX64LeafSdivEx(code: unknown, lbls: unknown, preds: unknown, i: unknown, rd: unknown): unknown {
  const k = al_wrap((i - 2n));
  const lab = ((k >= 0n) ? al_vec_ref(code, k) : null);
  const cq = cons(al_wrap((i - 1n)), al_wrap((i - 1n)));
  if ((pairp(lab) && al_equal(head(lab), 0n))) {
    const js = (preds.has(nth(1n, lab)) ? (preds.get(nth(1n, lab)) ?? null) : null);
    const g = (
      ((xaListLen(js) === 2n) && (xaBeLeafMirFallPred(code, k, "x86-64") < 0n))
        ? xaBeX64LeafGuardPair(code, head(js), nth(1n, js), rd)
        : null
    );
    if ((g === null)) {
      return null;
    } else if (numberp(g)) {
      return [cq, cons(g, xaBeX64LeafMinReach(code, lbls, g, i))];
    } else {
      return [cq];
    }
  } else {
    const d = xaBeX64LeafReachDef(code, al_wrap((i - 2n)), 0n);
    if (((d >= 0n) &&
      al_truthy((() => {
        const ins = al_vec_ref(code, d);
        return (
          al_equal(ins, [163n, 0n, 0n]) ||
          (
            al_equal(ins, [27n, 0n, 0n]) ||
            (
              al_equal(head(ins), 4n) &&
              (
                al_equal(nth(1n, ins), 0n) &&
                (numberp(nth(2n, ins)) && al_bool((!(xaAirOptKbWrap(nth(2n, ins)) === -9223372036854775808n))))
              )
            )
          )
        );
      })()))) {
      return [cq];
    } else {
      return null;
    }
  }
}

/**
 * One `jne` must be the `cmp r_div, -1` edge and the other the `cmp r_num, r_min` edge (either order in code): the
 * guard's result of `xa-be-x64-leaf-guard-min`, or nil.
 */
export function xaBeX64LeafGuardPair(code: unknown, j1: unknown, j2: unknown, rd: unknown): unknown {
  const a = (al_truthy(xaBeX64LeafGuardDivP(code, j1, rd)) ? xaBeX64LeafGuardMin(code, j2) : null);
  if ((!(a === null))) {
    return a;
  } else if (al_truthy(xaBeX64LeafGuardDivP(code, j2, rd))) {
    return xaBeX64LeafGuardMin(code, j1);
  } else {
    return null;
  }
}

/** The adjacent pair `cmp r, -1; jne ok` at j - 1, j where r holds the divisor rd. */
export function xaBeX64LeafGuardDivP(code: unknown, j: unknown, rd: unknown): unknown {
  const b = al_vec_ref(code, j);
  const c = ((j > 0n) ? al_vec_ref(code, al_wrap((j - 1n))) : null);
  return (
    al_equal(head(b), 5n)
      ? (
        al_equal(nth(1n, b), "ne")
          ? (
            pairp(c)
              ? (
                al_equal(head(c), 10n)
                  ? (
                    al_equal(nth(2n, c), -1n)
                      ? xaBeX64LeafSameValP(code, al_wrap((j - 2n)), nth(1n, c), rd)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * The adjacent pair `cmp r_num, r_min; jne ok` at j - 1, j where r_num holds rax and r_min's reaching definition
 * is `mov r_min, INT64_MIN` at d with zero intervening writes (and so no label): d when r_min is rdx and no branch lies
 * between d and the `cmp`, t for another r_min, nil otherwise.
 */
export function xaBeX64LeafGuardMin(code: unknown, j: unknown): unknown {
  const b = al_vec_ref(code, j);
  const c = ((j > 0n) ? al_vec_ref(code, al_wrap((j - 1n))) : null);
  if ((al_equal(head(b), 5n) &&
    al_equal(nth(1n, b), "ne") &&
    pairp(c) &&
    al_equal(head(c), 22n) &&
    al_truthy(xaBeX64LeafSameValP(code, al_wrap((j - 2n)), nth(1n, c), 0n)))) {
    const d = xaBeX64LeafReachDef(code, al_wrap((j - 2n)), nth(2n, c));
    if ((!((d >= 0n) && al_equal(al_vec_ref(code, d), [4n, nth(2n, c), -9223372036854775808n])))) {
      return null;
    } else if ((!(al_equal(nth(2n, c), 2n)))) {
      return true;
    } else if (al_truthy(xaBeX64LeafNoBranchIn(code, al_wrap((d + 1n)), al_wrap((j - 1n))))) {
      return d;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Exact shadow of the guard's `mov rdx, INT64_MIN` at index d (Neon R4-H1): d and every index the value may reach in the
 * clone CFG, following every successor of every instruction (both edges of each conditional branch, so the fallthrough
 * of the guard's own `jne ok`, where rdx still holds INT64_MIN), up to the division at i or an instruction that
 * overwrites all of rdx without reading it (the `cqo` at i - 1 is one); a map index -> t.
 */
export function xaBeX64LeafMinReach(code: unknown, lbls: unknown, d: unknown, i: unknown): unknown {
  return xaBeX64LeafReachWl(code, lbls, i, xaBeX64LeafSuccs(code, lbls, d), mapPut(new Map(), d, true));
}

export function xaBeX64LeafReachWl(code: unknown, lbls: unknown, i: unknown, wl: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else if ((seen.has(head(wl)) ||
    (head(wl) === i) ||
    al_truthy(xaBeX64LeafRdxKillP(al_vec_ref(code, head(wl)))))) {
    return xaBeX64LeafReachWl(code, lbls, i, tail(wl), seen);
  } else {
    return xaBeX64LeafReachWl(code, lbls, i, xaRevPrepend(xaBeX64LeafSuccs(code, lbls, head(wl)), tail(wl)), mapPut(seen, head(wl), true));
  }
}

/**
 * Successor indices of index q in the clone CFG: the next index unless ins ends straight-line flow (`ret`, `jmp`), plus
 * the label a branch names when it is a clone label (a branch to the bailout label leaves the clone).
 */
export function xaBeX64LeafSuccs(code: unknown, lbls: unknown, q: unknown): unknown {
  const ins = al_vec_ref(code, q);
  const l = xaBeLeafMirBrLbl(ins, "x86-64");
  const ft = (
    (al_truthy(xaBeLeafMirTermP(ins, "x86-64")) || (al_wrap((q + 1n)) >= al_len(code)))
      ? null
      : [al_wrap((q + 1n))]
  );
  if (((!(l === null)) && lbls.has(l))) {
    return cons((lbls.get(l) ?? null), ft);
  } else {
    return ft;
  }
}

/**
 * True when x86-64 MIR ins overwrites all of rdx without reading it, so no earlier rdx value survives it: `mov rdx, imm`,
 * a full-width copy, load, `lea`, `movq`, `popcnt`, `imul r, s, imm` or sign / zero extension into rdx from other
 * registers, the zero idioms `xor edx, edx` / `xor rdx, rdx` / `sub rdx, rdx`, `cqo`, and `mul` / `imul` of another
 * register. A read-modify-write, conditional or partial write of rdx (`bsf` / `bsr` and `tzcnt`, which a CPU without
 * BMI1 runs as `bsf`, keep it for a zero source), and every other opcode, is no kill.
 */
export function xaBeX64LeafRdxKillP(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!numberp(op))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(op, [4n, 16n, 80n]))) {
    return al_equal(nth(1n, ins), 2n);
  } else if (al_truthy(xaBeX64LeafInP(op, [24n, 27n, 163n]))) {
    return (al_equal(nth(1n, ins), 2n) && al_equal(nth(2n, ins), 2n));
  } else if (al_truthy(xaBeX64LeafInP(op, [1n, 2n, 14n, 38n, 56n, 69n, 77n, 135n, 143n, 245n]))) {
    return (al_equal(nth(1n, ins), 2n) && al_bool((!(al_equal(nth(2n, ins), 2n)))));
  } else if (al_truthy(xaBeX64LeafInP(op, [40n, 42n, 44n, 120n, 148n, 187n, 246n, 247n]))) {
    return (
      al_equal(nth(1n, ins), 2n) &&
      (al_bool((!(al_equal(nth(2n, ins), 2n)))) && al_bool((!(al_equal(nth(3n, ins), 2n)))))
    );
  } else if ((op === 145n)) {
    return (al_equal(nth(2n, ins), 2n) && al_bool((!(al_equal(nth(3n, ins), 2n)))));
  } else if ((op === 52n)) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(op, [63n, 64n]))) {
    return al_bool((!(al_equal(nth(1n, ins), 2n))));
  } else {
    return null;
  }
}

/**
 * Check every `div`/`idiv` of the swept x86-64 clone (Section 3.4 (a)-(d); Sol R2-H1) against the validator's
 * per-division witness table wits (`(name kind . val)` records), with zin the tagged entry registers. Every MIR division
 * must carry the identity tag `(xa-div name aloc bloc)` the selector attaches in a clone context and name a distinct AIR
 * division (an untagged, unknown or repeated name fails) whose own record is W1 or W2 (never `'none`); rax and the
 * divisor register must be bound to that division's AIR dividend and divisor locations; and the divisor must satisfy
 * exactly that witness. `div r32` (238) never passes.
 */
export function xaBeX64LeafDivOkP(body: unknown, wits: unknown, zin: unknown): unknown {
  const code = xaAirListToVec(body);
  return xaBeX64LeafDivScan(code, xaBeLeafMirLabels(code, 0n, 0n, new Map()), xaBeLeafMirPreds(code, 0n, "x86-64", new Map()), 0n, wits, zin, new Map());
}

/**
 * Scan for divisions from index i (done: the AIR division names already matched): an unsigned `div` needs the reaching
 * `xor edx, edx` (zero high half of the dividend), a signed `idiv` the adjacent `cqo` and the INT64_MIN / -1 guard bound to
 * the dividend `rax` and the divisor. Those proofs yield ex, the indices of exactly this division's own rdx clobbers and
 * their shadows (Sol R3-H1, Neon R4-H1), the only rdx writes either operand binding exempts; then the divisor proof runs
 * under the division's own witness.
 */
export function xaBeX64LeafDivScan(code: unknown, lbls: unknown, preds: unknown, i: unknown, wits: unknown, zin: unknown, done: unknown): unknown {
  if ((i >= al_len(code))) {
    return true;
  } else {
    const ins = al_vec_ref(code, i);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(op, 238n)) {
      return null;
    } else if ((!(al_truthy(xaBeX64LeafInP(op, [65n, 66n]))))) {
      return xaBeX64LeafDivScan(code, lbls, preds, al_wrap((i + 1n)), wits, zin, done);
    } else {
      const tag = ((xaListLen(ins) === 3n) ? nth(2n, ins) : null);
      const nm = (al_truthy(xaBeLeafDivTagP(tag)) ? nth(1n, tag) : null);
      const w = ((al_truthy(nm) && (!done.has(nm))) ? xaBeLeafWitOf(wits, nm) : null);
      const rd = nth(1n, ins);
      const ex = (((w === null) || (!numberp(rd)) || (rd === 0n) || (rd === 2n)) ? null : (al_equal(op, 65n) ? (() => {
        const z = xaBeX64LeafRdxZero(code, al_wrap((i - 1n)));
        if ((z >= 0n)) {
          return [cons(z, al_wrap((i - 1n)))];
        } else {
          return null;
        }
      })() : (((i > 0n) && al_equal(al_vec_ref(code, al_wrap((i - 1n))), [52n])) ? xaBeX64LeafSdivEx(code, lbls, preds, i, rd) : null)));
      return (
        pairp(ex)
          ? (
            al_truthy(xaBeX64LeafBindP(code, preds, al_wrap((i - 1n)), 0n, nth(2n, tag), ex))
              ? (
                al_truthy(xaBeX64LeafBindP(code, preds, al_wrap((i - 1n)), rd, nth(3n, tag), ex))
                  ? (
                    al_truthy(xaBeX64LeafWwalk(code, lbls, preds, al_wrap((i - 1n)), rd, null, w, zin, new Map(), 512n))
                      ? xaBeX64LeafDivScan(code, lbls, preds, al_wrap((i + 1n)), wits, zin, mapPut(done, nm, true))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    }
  }
}

