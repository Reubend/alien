// [Alien pure view (ts) | 97 fns, 0 structs | 0 effectful]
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

/** True when offset off is an 8-byte aligned private frame slot strictly inside [frame-lo, frame-hi) (negative). */
export function xaBeLeafPrivSlotP(off: unknown, frameLo: unknown, frameHi: unknown): unknown {
  return (
    numberp(off) &&
    (
      al_bool((off < 0n)) &&
      (
        al_bool(((off & 7n) === 0n)) &&
        (al_bool((off >= frameLo)) && al_bool((al_wrap((off + 8n)) <= frameHi)))
      )
    )
  );
}

/**
 * True when x86-64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
 * move / flag / shift, bswap, bsf/bsr, mul/imul, cqo, labels, padding, control flow, and private negative-rbp GPR
 * spills/reloads strictly inside [frame-lo, frame-hi). Positive [rbp + >=0] is NEVER admitted here (handled solely
 * by the Wave 4A-3 caller-stack load verifier). Any FPR/SIMD use, foreign memory access, division, feature-gated
 * `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
 */
export function xaBeX64LeafPreInsExP(ins: unknown, frameLo: unknown, frameHi: unknown): unknown {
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
            207n,
            263n
          ]
        ),
        () => al_or(
          (
            al_equal(head(ins), 2n)
              ? (al_equal(nth(2n, ins), 5n) ? xaBeLeafPrivSlotP(nth(3n, ins), frameLo, frameHi) : null)
              : null
          ),
          () => (
            al_truthy(xaBeX64LeafInP(head(ins), [3n, 142n]))
              ? (al_equal(nth(1n, ins), 5n) ? xaBeLeafPrivSlotP(nth(2n, ins), frameLo, frameHi) : null)
              : null
          )
        )
      )
      : null
  );
}

/** Legacy 1-arg wrapper for synthetic tests without explicit frame bounds. */
export function xaBeX64LeafPreInsP(ins: unknown): unknown {
  return xaBeX64LeafPreInsExP(ins, -4096n, 0n);
}

/**
 * True when AArch64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
 * move / flag ops, rbit, clz, rev, smulh / umulh, mul / madd / msub, labels, control flow, and private negative-x29
 * GPR spills/reloads (`ldur-x`/`stur-x`). Positive [x29 + >=0] is handled solely by the caller-stack verifier.
 */
export function xaBeA64LeafPreInsExP(ins: unknown, frameLo: unknown, frameHi: unknown): unknown {
  return (
    pairp(ins)
      ? al_or(
        xaBeX64LeafInP(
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
        ),
        () => (
          al_truthy(xaBeX64LeafInP(head(ins), [sym("ldur-x"), sym("stur-x")]))
            ? (al_equal(nth(2n, ins), 29n) ? xaBeLeafPrivSlotP(nth(3n, ins), frameLo, frameHi) : null)
            : null
        )
      )
      : null
  );
}

/** Legacy 1-arg wrapper for synthetic tests. */
export function xaBeA64LeafPreInsP(ins: unknown): unknown {
  return xaBeA64LeafPreInsExP(ins, -256n, 0n);
}

/** Expected byte width of a representation tag on the caller stack (0 for an unknown tag). */
export function xaBeLeafTagStkSz(tag: unknown): unknown {
  if (al_equal(tag, "raw-bool")) {
    return 1n;
  } else if ((al_equal(tag, "raw-i32") || al_equal(tag, "raw-u32"))) {
    return 4n;
  } else if (al_truthy(member(tag, ["raw-f64", "raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr"]))) {
    return 8n;
  } else {
    return 0n;
  }
}

/** Lookup a caller-stack descriptor entry `(disp tag sz home)` by exact displacement disp, or nil. */
export function xaBeLeafStkEntry(stkDesc: unknown, disp: unknown): unknown {
  if ((stkDesc === null)) {
    return null;
  } else if (al_equal(nth(0n, head(stkDesc)), disp)) {
    return head(stkDesc);
  } else {
    return xaBeLeafStkEntry(tail(stkDesc), disp);
  }
}

/** True when GPR r is an allowed non-frame leaf GPR for isa (`0..15` != 4,5 on x86-64; `0..27` != 18 on AArch64). */
export function xaBeLeafStkGprOkP(r: unknown, isa: unknown): unknown {
  return (
    numberp(r)
      ? (
        al_equal(isa, "x86-64")
          ? (
            al_bool((r >= 0n)) &&
            (al_bool((r <= 15n)) && (al_bool((!(r === 4n))) && al_bool((!(r === 5n)))))
          )
          : (al_bool((r >= 0n)) && (al_bool((r <= 27n)) && al_bool((!(r === 18n)))))
      )
      : null
  );
}

/** True when FPR f is an allowed leaf FPR for isa / win64-p (`xmm0..5` Win64, `xmm0..15` SysV, `d0..7`/`d16..31` AArch64). */
export function xaBeLeafStkFprOkP(f: unknown, isa: unknown, win64P: unknown): unknown {
  return (
    numberp(f)
      ? (
        al_equal(isa, "x86-64")
          ? xaBeX64LeafXmmOkP(f, win64P)
          : ((al_bool((f >= 0n)) && al_bool((f <= 7n))) || (al_bool((f >= 16n)) && al_bool((f <= 31n))))
      )
      : null
  );
}

/** True when byte interval `[disp, disp + sz)` overlaps any `(d . s)` in `ranges`. */
export function xaBeLeafStkOverlapP(disp: unknown, sz: unknown, ranges: unknown): unknown {
  if ((ranges === null)) {
    return null;
  } else if (((disp < al_wrap((head(head(ranges)) + tail(head(ranges))))) &&
    (head(head(ranges)) < al_wrap((disp + sz))))) {
    return true;
  } else {
    return xaBeLeafStkOverlapP(disp, sz, tail(ranges));
  }
}

/** True when every non-dead entry of `stk-desc` appears in `loaded`. */
export function xaBeLeafStkAllLoadedP(stkDesc: unknown, loaded: unknown): unknown {
  if ((stkDesc === null)) {
    return true;
  } else if (al_eq(nth(3n, head(stkDesc)), sym("dead"))) {
    return xaBeLeafStkAllLoadedP(tail(stkDesc), loaded);
  } else if (loaded.has(nth(0n, head(stkDesc)))) {
    return xaBeLeafStkAllLoadedP(tail(stkDesc), loaded);
  } else {
    return null;
  }
}

/** True when any instruction in `code` branches directly to label `lbl`. */
export function xaBeLeafMirHasBrToP(code: unknown, i: unknown, isa: unknown, lbl: unknown): unknown {
  if ((i >= al_len(code))) {
    return null;
  } else if (al_equal(xaBeLeafMirBrLbl(al_vec_ref(code, i), isa), lbl)) {
    return true;
  } else {
    return xaBeLeafMirHasBrToP(code, al_wrap((i + 1n)), isa, lbl);
  }
}

/**
 * Validate caller-stack descriptor `stk-desc`: distinct non-overlapping displacements >= 16 within ISA encoding
 * limits (signed 32-bit on x86-64, scaled imm12 on AArch64), exact tag/width/alignment, and pairwise-disjoint exact
 * typed homes (`'dead`, `(gpr . r)`, `(fpr . f)`, or `(mem . off)` inside `[frame-lo, frame-hi)`; no `'reg` or
 * duplicate register/slot homes).
 */
export function xaBeLeafStkDescOkP(stkDesc: unknown, isa: unknown, frameLo: unknown, frameHi: unknown, win64P: unknown): unknown {
  return xaBeLeafStkDescLoop(stkDesc, isa, frameLo, frameHi, win64P, new Map(), null, new Map(), new Map(), new Map());
}

export function xaBeLeafStkDescLoop(xs: unknown, isa: unknown, flo: unknown, fhi: unknown, win64P: unknown, disps: unknown, ranges: unknown, mems: unknown, gprs: unknown, fprs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const e = head(xs);
    const disp = nth(0n, e);
    const tag = nth(1n, e);
    const sz = nth(2n, e);
    const home = nth(3n, e);
    const esz = xaBeLeafTagStkSz(tag);
    const dispOk = (
      al_equal(isa, "x86-64")
        ? (
          al_truthy(xaBeX64LeafI32P(disp))
            ? (al_bool((disp >= 16n)) && al_bool(((disp & 7n) === 0n)))
            : null
        )
        : ((disp >= 16n) ? xaBeA64LeafScaledOkP(disp, sz) : null)
    );
    const gprP = (pairp(home) && al_eq(head(home), sym("gpr")));
    const fprP = (pairp(home) && al_eq(head(home), sym("fpr")));
    const memP = (pairp(home) && al_eq(head(home), sym("mem")));
    const homeOk = (al_eq(home, sym("dead")) ? true : (al_truthy(gprP) ? (
      (!(al_equal(tag, "raw-f64")))
        ? (al_truthy(xaBeLeafStkGprOkP(tail(home), isa)) ? al_bool((!gprs.has(tail(home)))) : null)
        : null
    ) : (al_truthy(fprP) ? (
      al_equal(tag, "raw-f64")
        ? (
          al_truthy(xaBeLeafStkFprOkP(tail(home), isa, win64P))
            ? al_bool((!fprs.has(tail(home))))
            : null
        )
        : null
    ) : (al_truthy(memP) ? (al_truthy(xaBeLeafPrivSlotP(tail(home), flo, fhi)) ? al_bool((!mems.has(tail(home)))) : null) : null))));
    return (
      pairp(e)
        ? (
          (xaListLen(e) === 4n)
            ? (
              numberp(disp)
                ? (
                  (esz > 0n)
                    ? (
                      (sz === esz)
                        ? (
                          al_truthy(dispOk)
                            ? (
                              (!disps.has(disp))
                                ? (
                                  (!(al_truthy(xaBeLeafStkOverlapP(disp, sz, ranges))))
                                    ? (
                                      al_truthy(homeOk)
                                        ? xaBeLeafStkDescLoop(tail(xs), isa, flo, fhi, win64P, mapPut(disps, disp, true), cons(cons(disp, sz), ranges), (al_truthy(memP) ? mapPut(mems, tail(home), true) : mems), (al_truthy(gprP) ? mapPut(gprs, tail(home), true) : gprs), (al_truthy(fprP) ? mapPut(fprs, tail(home), true) : fprs))
                                        : null
                                    )
                                    : null
                                )
                                : null
                            )
                            : null
                        )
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
}

/** True when x86-64 GPR id r is rsp (4) or rbp (5). */
export function xaBeLeafX64FpSpP(r: unknown): unknown {
  return (al_equal(r, 4n) || al_equal(r, 5n));
}

/**
 * Fail-closed check: true when x86-64 MIR instruction `ins` implicitly modifies rsp (`call` 9, `push` 18, `pop` 19,
 * `push-i` 20, `call-r` 59, Win64 stack probe 182), names rsp (4) or rbp (5) in any register operand position, or
 * names 4/5 anywhere in `(cdr ins)` for any opcode outside the known leaf MIR catalogue (including RMW atomics
 * `72`/`73`/`74`, SIMD stores `151`, VSIB `210`/`211`).
 */
export function xaBeLeafX64TouchesFpSpP(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!numberp(op))) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(op, [9n, 18n, 19n, 20n, 59n, 182n]))) {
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
      52n,
      83n,
      86n,
      87n,
      88n,
      89n,
      90n,
      91n,
      94n,
      116n,
      117n,
      152n,
      168n,
      184n,
      185n,
      191n,
      195n
    ]
  ))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      4n,
      10n,
      11n,
      12n,
      13n,
      16n,
      31n,
      32n,
      33n,
      34n,
      35n,
      36n,
      57n,
      58n,
      61n,
      62n,
      63n,
      64n,
      65n,
      66n,
      67n,
      80n,
      96n,
      115n,
      137n,
      138n,
      141n,
      142n,
      183n,
      207n
    ]
  ))) {
    return xaBeLeafX64FpSpP(nth(1n, ins));
  } else if (al_truthy(xaBeX64LeafInP(op, [79n, 92n, 95n, 114n, 140n]))) {
    return xaBeLeafX64FpSpP(nth(2n, ins));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      1n,
      2n,
      14n,
      22n,
      23n,
      24n,
      25n,
      26n,
      27n,
      28n,
      29n,
      30n,
      37n,
      38n,
      56n,
      69n,
      77n,
      78n,
      135n,
      139n,
      143n,
      163n,
      189n,
      245n,
      261n,
      263n
    ]
  ))) {
    return al_or(xaBeLeafX64FpSpP(nth(1n, ins)), () => xaBeLeafX64FpSpP(nth(2n, ins)));
  } else if (al_truthy(xaBeX64LeafInP(op, [3n, 39n, 136n, 144n]))) {
    return al_or(xaBeLeafX64FpSpP(nth(1n, ins)), () => xaBeLeafX64FpSpP(nth(3n, ins)));
  } else if (al_truthy(xaBeX64LeafInP(op, [76n, 145n, 196n, 197n]))) {
    return al_or(xaBeLeafX64FpSpP(nth(2n, ins)), () => xaBeLeafX64FpSpP(nth(3n, ins)));
  } else if (al_truthy(xaBeX64LeafInP(op, [40n, 41n, 42n, 43n, 44n, 45n, 120n, 148n, 187n, 188n, 246n, 247n, 248n]))) {
    return al_or(
      xaBeLeafX64FpSpP(nth(1n, ins)),
      () => al_or(xaBeLeafX64FpSpP(nth(2n, ins)), () => xaBeLeafX64FpSpP(nth(3n, ins)))
    );
  } else {
    return al_or(xaBeX64LeafInP(4n, tail(ins)), () => xaBeX64LeafInP(5n, tail(ins)));
  }
}

/** True when AArch64 GPR id r is x29 (29) or x30 (30), resp. also sp/xzr (31). */
export function xaBeLeafA64FpP(r: unknown): unknown {
  return (al_equal(r, 29n) || al_equal(r, 30n));
}

export function xaBeLeafA64FpSpP(r: unknown): unknown {
  return (al_equal(r, 29n) || (al_equal(r, 30n) || al_equal(r, 31n)));
}

/**
 * Fail-closed check: true when AArch64 MIR instruction `ins` implicitly writes x30 (`bl`/`blr`), names x29/x30 (or
 * sp=31 outside valid XZR positions), or names 29/30/31 anywhere in `(cdr ins)` for any opcode outside the known
 * leaf MIR catalogue (including writeback `stp-pre`/`str-pre`/`ldp-post`/`str-post` and atomics).
 */
export function xaBeLeafA64TouchesFpSpP(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!symbolp(op))) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("bl"), sym("blr")]))) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("lbl"),
      sym("nop"),
      sym("ret"),
      sym("b"),
      sym("bcond"),
      sym("fadd-d"),
      sym("fsub-d"),
      sym("fmul-d"),
      sym("fdiv-d"),
      sym("fsqrt-d"),
      sym("frintm-d"),
      sym("frintp-d"),
      sym("frintz-d"),
      sym("fmov-dd"),
      sym("fcvt-ds"),
      sym("fcvt-sd"),
      sym("fmadd-d"),
      sym("fmsub-d"),
      sym("fcmp-d"),
      sym("fcsel-d")
    ]
  ))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("cbz"),
      sym("cbnz"),
      sym("tbz"),
      sym("tbnz"),
      sym("cmp-i"),
      sym("cmn-i"),
      sym("cmp-i12"),
      sym("cmn-i12"),
      sym("tst-bm"),
      sym("tst-bm0"),
      sym("movz"),
      sym("movn"),
      sym("movk"),
      sym("cset"),
      sym("adr-ldr-x"),
      sym("fmov-xd")
    ]
  ))) {
    return xaBeLeafA64FpSpP(nth(1n, ins));
  } else if (al_eq(op, sym("ccmp-i"))) {
    return xaBeLeafA64FpP(nth(1n, ins));
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("fmov-dx"), sym("scvtf-dx")]))) {
    return xaBeLeafA64FpP(nth(2n, ins));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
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
      sym("adds-i"),
      sym("subs-i"),
      sym("adds-i12"),
      sym("subs-i12")
    ]
  ))) {
    return al_or(xaBeLeafA64FpSpP(nth(1n, ins)), () => xaBeLeafA64FpSpP(nth(2n, ins)));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [sym("and-bm"), sym("orr-bm"), sym("eor-bm"), sym("and-bm0"), sym("orr-bm0"), sym("eor-bm0")]
  ))) {
    return al_or(xaBeLeafA64FpSpP(nth(1n, ins)), () => xaBeLeafA64FpP(nth(2n, ins)));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("cmp-r"),
      sym("cmp-r-asr63"),
      sym("tst-r"),
      sym("cmp-r-lsl"),
      sym("cmp-r-lsr"),
      sym("cmp-r-asr"),
      sym("tst-r-lsl"),
      sym("tst-r-lsr"),
      sym("tst-r-asr")
    ]
  ))) {
    return al_or(xaBeLeafA64FpP(nth(1n, ins)), () => xaBeLeafA64FpP(nth(2n, ins)));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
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
      sym("sdiv"),
      sym("udiv"),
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
      sym("csel"),
      sym("csinc"),
      sym("csinv"),
      sym("csneg")
    ]
  ))) {
    return al_or(
      xaBeLeafA64FpSpP(nth(1n, ins)),
      () => al_or(xaBeLeafA64FpP(nth(2n, ins)), () => xaBeLeafA64FpP(nth(3n, ins)))
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("madd"), sym("msub")]))) {
    return al_or(
      xaBeLeafA64FpSpP(nth(1n, ins)),
      () => al_or(
        xaBeLeafA64FpP(nth(2n, ins)),
        () => al_or(xaBeLeafA64FpP(nth(3n, ins)), () => xaBeLeafA64FpP(nth(4n, ins)))
      )
    );
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("ldr-x"),
      sym("ldr-w"),
      sym("ldrsw-x"),
      sym("ldr-h"),
      sym("ldrsh-x"),
      sym("ldr-b"),
      sym("ldrsb-x"),
      sym("ldur-x"),
      sym("ldur-w"),
      sym("ldursw-x"),
      sym("ldur-h"),
      sym("ldursh-x"),
      sym("ldur-b"),
      sym("ldursb-x")
    ]
  ))) {
    return al_or(xaBeLeafA64FpSpP(nth(1n, ins)), () => xaBeLeafA64FpSpP(nth(2n, ins)));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("str-x"),
      sym("str-w"),
      sym("str-h"),
      sym("str-b"),
      sym("stur-x"),
      sym("stur-w"),
      sym("stur-h"),
      sym("stur-b")
    ]
  ))) {
    return al_or(xaBeLeafA64FpP(nth(1n, ins)), () => xaBeLeafA64FpSpP(nth(2n, ins)));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("ldr-d"),
      sym("ldr-s"),
      sym("ldur-d"),
      sym("ldur-s"),
      sym("str-d"),
      sym("str-s"),
      sym("stur-d"),
      sym("stur-s")
    ]
  ))) {
    return xaBeLeafA64FpSpP(nth(2n, ins));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("ldr-rx"),
      sym("ldr-rw"),
      sym("ldr-rh"),
      sym("ldr-rb"),
      sym("ldrsw-rx"),
      sym("ldrsh-rx"),
      sym("ldrsb-rx")
    ]
  ))) {
    return al_or(
      xaBeLeafA64FpSpP(nth(1n, ins)),
      () => al_or(xaBeLeafA64FpSpP(nth(2n, ins)), () => xaBeLeafA64FpSpP(nth(3n, ins)))
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("str-rx"), sym("str-rw"), sym("str-rh"), sym("str-rb")]))) {
    return al_or(
      xaBeLeafA64FpP(nth(1n, ins)),
      () => al_or(xaBeLeafA64FpSpP(nth(2n, ins)), () => xaBeLeafA64FpSpP(nth(3n, ins)))
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("ldr-rd"), sym("ldr-rs"), sym("str-rd"), sym("str-rs")]))) {
    return al_or(xaBeLeafA64FpSpP(nth(2n, ins)), () => xaBeLeafA64FpSpP(nth(3n, ins)));
  } else if (al_eq(op, sym("ldp-off"))) {
    return al_or(
      xaBeLeafA64FpSpP(nth(1n, ins)),
      () => al_or(xaBeLeafA64FpSpP(nth(2n, ins)), () => xaBeLeafA64FpSpP(nth(3n, ins)))
    );
  } else if (al_eq(op, sym("stp-off"))) {
    return al_or(
      xaBeLeafA64FpP(nth(1n, ins)),
      () => al_or(xaBeLeafA64FpP(nth(2n, ins)), () => xaBeLeafA64FpSpP(nth(3n, ins)))
    );
  } else {
    return al_or(
      xaBeX64LeafInP(29n, tail(ins)),
      () => al_or(xaBeX64LeafInP(30n, tail(ins)), () => xaBeX64LeafInP(31n, tail(ins)))
    );
  }
}

/**
 * Classify an x86-64 instruction touching rbp (5) as a memory base or index: `('load . disp)`, `('store . disp)`,
 * `('bad . 0)` (indexed/lea rbp), or nil when it does not address via rbp.
 */
export function xaBeLeafX64RbpMem(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!numberp(op))) {
    return null;
  } else if ((al_truthy(xaBeX64LeafInP(op, [2n, 38n, 95n, 114n, 135n, 143n, 245n])) &&
    al_equal(nth(2n, ins), 5n))) {
    return cons(sym("load"), nth(3n, ins));
  } else if ((al_truthy(xaBeX64LeafInP(op, [3n, 39n, 96n, 115n, 136n, 142n, 144n])) &&
    al_equal(nth(1n, ins), 5n))) {
    return cons(sym("store"), nth(2n, ins));
  } else if ((al_truthy(xaBeX64LeafInP(op, [14n, 40n, 42n, 44n, 120n, 148n, 187n, 196n, 197n, 246n, 247n])) &&
    (al_equal(nth(2n, ins), 5n) ||
      ((xaListLen(ins) > 3n) && (!(op === 14n)) && al_equal(nth(3n, ins), 5n))))) {
    return cons(sym("bad"), 0n);
  } else if ((al_truthy(xaBeX64LeafInP(op, [41n, 43n, 45n, 188n, 248n])) &&
    (al_equal(nth(1n, ins), 5n) || al_equal(nth(2n, ins), 5n)))) {
    return cons(sym("bad"), 0n);
  } else {
    return null;
  }
}

/**
 * Classify an AArch64 instruction touching x29 (29) as a memory base: `('load . disp)`, `('store . disp)`,
 * `('bad . 0)` (pair/register-offset x29), or nil when it does not address via x29.
 */
export function xaBeLeafA64FpMem(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!symbolp(op))) {
    return null;
  } else if ((al_truthy(xaBeX64LeafInP(
      op,
      [
        sym("ldr-x"),
        sym("ldr-w"),
        sym("ldrsw-x"),
        sym("ldr-h"),
        sym("ldrsh-x"),
        sym("ldr-b"),
        sym("ldrsb-x"),
        sym("ldr-d"),
        sym("ldr-s"),
        sym("ldur-x"),
        sym("ldur-w"),
        sym("ldursw-x"),
        sym("ldur-h"),
        sym("ldursh-x"),
        sym("ldur-b"),
        sym("ldursb-x"),
        sym("ldur-d"),
        sym("ldur-s")
      ]
    )) &&
    al_equal(nth(2n, ins), 29n))) {
    return cons(sym("load"), nth(3n, ins));
  } else if ((al_truthy(xaBeX64LeafInP(
      op,
      [
        sym("str-x"),
        sym("str-w"),
        sym("str-h"),
        sym("str-b"),
        sym("str-d"),
        sym("str-s"),
        sym("stur-x"),
        sym("stur-w"),
        sym("stur-h"),
        sym("stur-b"),
        sym("stur-d"),
        sym("stur-s")
      ]
    )) &&
    al_equal(nth(2n, ins), 29n))) {
    return cons(sym("store"), nth(3n, ins));
  } else if ((al_truthy(xaBeX64LeafInP(op, [sym("ldp-off"), sym("stp-off"), sym("ldp-d-off"), sym("stp-d-off")])) &&
    al_equal(nth(3n, ins), 29n))) {
    return cons(sym("bad"), 0n);
  } else if ((al_truthy(xaBeX64LeafInP(
      op,
      [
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
        sym("str-rs")
      ]
    )) &&
    (al_equal(nth(2n, ins), 29n) || al_equal(nth(3n, ins), 29n)))) {
    return cons(sym("bad"), 0n);
  } else {
    return null;
  }
}

/** Slice elements [i, vec-len(v)) of vector v as a list. */
export function xaBeLeafVecSlice(v: unknown, i: unknown): unknown {
  return xaBeLeafVecSliceAcc(v, i, null);
}

export function xaBeLeafVecSliceAcc(v: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= al_len(v))) {
    return reverse(acc);
  } else {
    return xaBeLeafVecSliceAcc(v, al_wrap((i + 1n)), cons(al_vec_ref(v, i), acc));
  }
}

/**
 * Fail-closed AArch64 GPR read classifier for scratch-liveness verification (`ret` implicitly reads x0..x7 and
 * x19..x30; `cbz`/`cbnz`/`tbz`/`tbnz` read pos 1; unknown opcodes answer t).
 */
export function xaBeA64LeafReadsGprP(ins: unknown, r: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!symbolp(op))) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("lbl"),
      sym("nop"),
      sym("b"),
      sym("bcond"),
      sym("fadd-d"),
      sym("fsub-d"),
      sym("fmul-d"),
      sym("fdiv-d"),
      sym("fsqrt-d"),
      sym("frintm-d"),
      sym("frintp-d"),
      sym("frintz-d"),
      sym("fmov-dd"),
      sym("fcvt-ds"),
      sym("fcvt-sd"),
      sym("fmadd-d"),
      sym("fmsub-d"),
      sym("fcmp-d"),
      sym("fcsel-d"),
      sym("movz"),
      sym("movn"),
      sym("cset"),
      sym("adr-ldr-x"),
      sym("fmov-xd")
    ]
  ))) {
    return null;
  } else if (al_eq(op, sym("ret"))) {
    return ((al_bool((r >= 0n)) && al_bool((r <= 7n))) || (al_bool((r >= 19n)) && al_bool((r <= 30n))));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("movk"),
      sym("cbz"),
      sym("cbnz"),
      sym("tbz"),
      sym("tbnz"),
      sym("cmp-i"),
      sym("cmn-i"),
      sym("cmp-i12"),
      sym("cmn-i12"),
      sym("tst-bm"),
      sym("tst-bm0"),
      sym("ccmp-i")
    ]
  ))) {
    return al_equal(nth(1n, ins), r);
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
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
      sym("adds-i"),
      sym("subs-i"),
      sym("adds-i12"),
      sym("subs-i12"),
      sym("fmov-dx"),
      sym("scvtf-dx"),
      sym("ldr-x"),
      sym("ldr-w"),
      sym("ldrsw-x"),
      sym("ldr-h"),
      sym("ldrsh-x"),
      sym("ldr-b"),
      sym("ldrsb-x"),
      sym("ldur-x"),
      sym("ldur-w"),
      sym("ldursw-x"),
      sym("ldur-h"),
      sym("ldursh-x"),
      sym("ldur-b"),
      sym("ldursb-x"),
      sym("ldr-d"),
      sym("ldr-s"),
      sym("ldur-d"),
      sym("ldur-s"),
      sym("str-d"),
      sym("str-s"),
      sym("stur-d"),
      sym("stur-s")
    ]
  ))) {
    return al_equal(nth(2n, ins), r);
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("cmp-r"),
      sym("cmp-r-asr63"),
      sym("tst-r"),
      sym("cmp-r-lsl"),
      sym("cmp-r-lsr"),
      sym("cmp-r-asr"),
      sym("tst-r-lsl"),
      sym("tst-r-lsr"),
      sym("tst-r-asr"),
      sym("str-x"),
      sym("str-w"),
      sym("str-h"),
      sym("str-b"),
      sym("stur-x"),
      sym("stur-w"),
      sym("stur-h"),
      sym("stur-b")
    ]
  ))) {
    return (al_equal(nth(1n, ins), r) || al_equal(nth(2n, ins), r));
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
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
      sym("sdiv"),
      sym("udiv"),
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
      sym("csel"),
      sym("csinc"),
      sym("csinv"),
      sym("csneg"),
      sym("ldr-rx"),
      sym("ldr-rw"),
      sym("ldr-rh"),
      sym("ldr-rb"),
      sym("ldrsw-rx"),
      sym("ldrsh-rx"),
      sym("ldrsb-rx"),
      sym("ldr-rd"),
      sym("ldr-rs"),
      sym("str-rd"),
      sym("str-rs")
    ]
  ))) {
    return (al_equal(nth(2n, ins), r) || al_equal(nth(3n, ins), r));
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("str-rx"), sym("str-rw"), sym("str-rh"), sym("str-rb")]))) {
    return (al_equal(nth(1n, ins), r) || (al_equal(nth(2n, ins), r) || al_equal(nth(3n, ins), r)));
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("madd"), sym("msub")]))) {
    return (al_equal(nth(2n, ins), r) || (al_equal(nth(3n, ins), r) || al_equal(nth(4n, ins), r)));
  } else if (al_eq(op, sym("ldp-off"))) {
    return al_equal(nth(3n, ins), r);
  } else if (al_eq(op, sym("stp-off"))) {
    return (al_equal(nth(1n, ins), r) || (al_equal(nth(2n, ins), r) || al_equal(nth(3n, ins), r)));
  } else {
    return true;
  }
}

/** True when AArch64 MIR instruction `ins` unconditionally overwrites all of GPR `r` without reading `r`. */
export function xaBeA64LeafPureDefGprP(ins: unknown, r: unknown): unknown {
  return (
    pairp(ins)
      ? (
        (!(al_truthy(xaBeA64LeafReadsGprP(ins, r))))
          ? (() => {
            const op = head(ins);
            return (
              (al_eq(op, sym("ldp-off")) && (al_equal(nth(1n, ins), r) || al_equal(nth(2n, ins), r)))
                ? true
                : (
                  al_truthy(xaBeX64LeafInP(
                    op,
                    [
                      sym("movz"),
                      sym("movn"),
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
                      sym("sdiv"),
                      sym("udiv"),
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
                      sym("csel"),
                      sym("csinc"),
                      sym("csinv"),
                      sym("csneg"),
                      sym("cset"),
                      sym("adr-ldr-x"),
                      sym("fmov-xd"),
                      sym("ldr-x"),
                      sym("ldr-w"),
                      sym("ldrsw-x"),
                      sym("ldr-h"),
                      sym("ldrsh-x"),
                      sym("ldr-b"),
                      sym("ldrsb-x"),
                      sym("ldur-x"),
                      sym("ldur-w"),
                      sym("ldursw-x"),
                      sym("ldur-h"),
                      sym("ldursh-x"),
                      sym("ldur-b"),
                      sym("ldursb-x"),
                      sym("ldr-rx"),
                      sym("ldr-rw"),
                      sym("ldr-rh"),
                      sym("ldr-rb"),
                      sym("ldrsw-rx"),
                      sym("ldrsh-rx"),
                      sym("ldrsb-rx")
                    ]
                  ))
                    ? al_equal(nth(1n, ins), r)
                    : null
                )
            );
          })()
          : null
      )
      : null
  );
}

/**
 * Prove AArch64 GPR `r` (specifically `x16` after a spilled `raw-f64` copy pair) is never read before being
 * defined on any reachable path from index `start` (catches `ret`, branch, ALU, move, store, and unknown-op reads).
 */
export function xaBeA64LeafRegDeadP(code: unknown, start: unknown, r: unknown, lbls: unknown, bail: unknown): unknown {
  return xaBeA64LeafRegDeadWl(code, [start], r, lbls, bail, new Map());
}

export function xaBeA64LeafRegDeadWl(code: unknown, wl: unknown, r: unknown, lbls: unknown, bail: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const i = head(wl);
    const rest = tail(wl);
    if (seen.has(i)) {
      return xaBeA64LeafRegDeadWl(code, rest, r, lbls, bail, seen);
    } else if (((i < 0n) || (i >= al_len(code)))) {
      return null;
    } else {
      const ins = al_vec_ref(code, i);
      const op = (pairp(ins) ? head(ins) : null);
      const s1 = mapPut(seen, i, true);
      const l = xaBeLeafMirBrLbl(ins, "aarch64");
      const bailP = (al_bool((!(bail === null))) && al_equal(l, bail));
      if ((!symbolp(op))) {
        return null;
      } else if (al_eq(op, sym("lbl"))) {
        return xaBeA64LeafRegDeadWl(code, cons(al_wrap((i + 1n)), rest), r, lbls, bail, s1);
      } else if (al_truthy(xaBeA64LeafReadsGprP(ins, r))) {
        return null;
      } else if (al_eq(op, sym("ret"))) {
        return xaBeA64LeafRegDeadWl(code, rest, r, lbls, bail, s1);
      } else if (al_eq(op, sym("b"))) {
        if (al_truthy(bailP)) {
          if (al_equal(r, 16n)) {
            return xaBeA64LeafRegDeadWl(code, rest, r, lbls, bail, s1);
          } else {
            return null;
          }
        } else if (lbls.has(l)) {
          return xaBeA64LeafRegDeadWl(code, cons((lbls.get(l) ?? null), rest), r, lbls, bail, s1);
        } else {
          return null;
        }
      } else if ((!(l === null))) {
        if (al_truthy(bailP)) {
          if (al_equal(r, 16n)) {
            return xaBeA64LeafRegDeadWl(code, cons(al_wrap((i + 1n)), rest), r, lbls, bail, s1);
          } else {
            return null;
          }
        } else if (lbls.has(l)) {
          return xaBeA64LeafRegDeadWl(code, cons(al_wrap((i + 1n)), cons((lbls.get(l) ?? null), rest)), r, lbls, bail, s1);
        } else {
          return null;
        }
      } else if (al_truthy(xaBeA64LeafPureDefGprP(ins, r))) {
        return xaBeA64LeafRegDeadWl(code, rest, r, lbls, bail, s1);
      } else {
        return xaBeA64LeafRegDeadWl(code, cons(al_wrap((i + 1n)), rest), r, lbls, bail, s1);
      }
    }
  }
}

/**
 * True when GPR dst satisfies the exact descriptor home for an integer/bool/ptr stack load (`scratch` for spilled homes;
 * `'reg` wildcard is never admitted).
 */
export function xaBeLeafStkGprHomeOkP(dst: unknown, home: unknown, isa: unknown, scratch: unknown): unknown {
  return (
    al_truthy(xaBeLeafStkGprOkP(dst, isa))
      ? ((pairp(home) && al_eq(head(home), sym("gpr"))) ? al_equal(dst, tail(home)) : ((pairp(home) && al_eq(head(home), sym("mem"))) ? al_equal(dst, scratch) : null))
      : null
  );
}

/** True when x86-64 MIR instruction `ins` is one straight-line in-place `r11` tag-conversion op. */
export function xaBeLeafX64R11ConvP(ins: unknown): unknown {
  return (
    al_equal(ins, [34n, 11n, 3n]) ||
    (
      al_equal(ins, [28n, 11n, 11n]) ||
      (
        al_equal(ins, [10n, 11n, 0n]) ||
        (
          al_equal(ins, [140n, "ne", 11n]) ||
          (al_equal(ins, [141n, 11n]) || al_equal(ins, [56n, 11n, 11n]))
        )
      )
    )
  );
}

/** Index immediately after `(3 5 off 11)` following 0..fuel straight-line r11 tag-conversion ops, or -1 on mismatch. */
export function xaBeLeafX64MemStoreEnd(code: unknown, j: unknown, off: unknown, fuel: unknown): unknown {
  if (((j >= al_len(code)) || (fuel < 0n))) {
    return -1n;
  } else if (al_equal(al_vec_ref(code, j), [3n, 5n, off, 11n])) {
    return al_wrap((j + 1n));
  } else if (al_truthy(xaBeLeafX64R11ConvP(al_vec_ref(code, j)))) {
    return xaBeLeafX64MemStoreEnd(code, al_wrap((j + 1n)), off, al_wrap((fuel - 1n)));
  } else {
    return -1n;
  }
}

/** Legacy boolean wrapper for spilled non-f64 x86-64 store verification. */
export function xaBeLeafX64MemStoreOkP(code: unknown, j: unknown, off: unknown, fuel: unknown): unknown {
  return al_bool((xaBeLeafX64MemStoreEnd(code, j, off, fuel) > 0n));
}

/**
 * Verify a spilled non-f64 x86-64 caller-stack unit from conversion start j0: exact store `(3 5 off 11)` after 0..4
 * straight-line r11 conversions AND `r11` provably dead on every path after that store; returns end index or -1.
 */
export function xaBeLeafX64MemUnitEnd(code: unknown, j0: unknown, off: unknown, tails: unknown): unknown {
  const end = xaBeLeafX64MemStoreEnd(code, j0, off, 4n);
  if (((end > 0n) &&
    al_truthy(xaBeX64LeafR11DeadP(xaBeLeafVecSlice(code, end), 11n, tails, new Map())))) {
    return end;
  } else {
    return -1n;
  }
}

/** True when AArch64 MIR instruction `ins` is one straight-line in-place `x16` tag-conversion op. */
export function xaBeLeafA64X16ConvP(ins: unknown): unknown {
  return al_or(
    (
      pairp(ins)
        ? (
          al_truthy(xaBeX64LeafInP(head(ins), [sym("ubfm"), sym("sbfm")]))
            ? (al_equal(nth(1n, ins), 16n) && al_equal(nth(2n, ins), 16n))
            : null
        )
        : null
    ),
    () => (
      al_equal(ins, [sym("tst-bm"), 16n, 0n, 7n]) ||
      (al_equal(ins, [sym("cmp-i"), 16n, 0n]) || al_equal(ins, [sym("cset"), 16n, "ne"]))
    )
  );
}

/** Index immediately after `(stur-x 16 29 off)` following 0..fuel straight-line x16 tag-conversion ops, or -1. */
export function xaBeLeafA64MemStoreEnd(code: unknown, j: unknown, off: unknown, fuel: unknown): unknown {
  if (((j >= al_len(code)) || (fuel < 0n))) {
    return -1n;
  } else if (al_equal(al_vec_ref(code, j), [sym("stur-x"), 16n, 29n, off])) {
    return al_wrap((j + 1n));
  } else if (al_truthy(xaBeLeafA64X16ConvP(al_vec_ref(code, j)))) {
    return xaBeLeafA64MemStoreEnd(code, al_wrap((j + 1n)), off, al_wrap((fuel - 1n)));
  } else {
    return -1n;
  }
}

/** Legacy boolean wrapper for spilled non-f64 AArch64 store verification. */
export function xaBeLeafA64MemStoreOkP(code: unknown, j: unknown, off: unknown, fuel: unknown): unknown {
  return al_bool((xaBeLeafA64MemStoreEnd(code, j, off, fuel) > 0n));
}

/**
 * Verify a spilled non-f64 AArch64 caller-stack unit from conversion start j0: exact store `(stur-x 16 29 off)`
 * after 0..3 straight-line x16 conversions AND `x16` provably dead on every path after that store; returns end or -1.
 */
export function xaBeLeafA64MemUnitEnd(code: unknown, j0: unknown, off: unknown, lbls: unknown, bail: unknown): unknown {
  const end = xaBeLeafA64MemStoreEnd(code, j0, off, 3n);
  if (((end > 0n) && al_truthy(xaBeA64LeafRegDeadP(code, end, 16n, lbls, bail)))) {
    return end;
  } else {
    return -1n;
  }
}

/** True when any register id in list `rs` is already present in map `m`. */
export function xaBeLeafAnyInMapP(rs: unknown, m: unknown): unknown {
  if ((rs === null)) {
    return null;
  } else if (m.has(head(rs))) {
    return true;
  } else {
    return xaBeLeafAnyInMapP(tail(rs), m);
  }
}

/**
 * Verify an x86-64 caller-stack access at index i (Section 3.5): returns 0 when code[i] does not touch [rbp + >=0]
 * (and does not illegally touch rsp/rbp), `(list unit-len disp written-gprs home-gpr)` when it is a verified read-only
 * caller-stack load unit (`raw-i32` mov-rm32+movsx-rr pair, spilled `raw-f64` r11 pair, spilled non-f64 unit with
 * scratch-dead walk after its store, or exact-width load into its exact descriptor home), or 'bad on any violation.
 */
export function xaBeLeafX64StkAt(code: unknown, i: unknown, stkDesc: unknown, flo: unknown, fhi: unknown, win64P: unknown, tails: unknown): unknown {
  const ins = al_vec_ref(code, i);
  const rm = xaBeLeafX64RbpMem(ins);
  if ((rm === null)) {
    if (al_truthy(xaBeLeafX64TouchesFpSpP(ins))) {
      return sym("bad");
    } else {
      return 0n;
    }
  } else if (al_eq(head(rm), sym("bad"))) {
    return sym("bad");
  } else if (((!numberp(tail(rm))) || (tail(rm) < 0n))) {
    const op = head(ins);
    if ((numberp(tail(rm)) &&
      al_truthy(xaBeLeafPrivSlotP(tail(rm), flo, fhi)) &&
      (((op === 2n) && (!(al_truthy(xaBeLeafX64FpSpP(nth(1n, ins)))))) ||
        ((op === 3n) && (!(al_truthy(xaBeLeafX64FpSpP(nth(3n, ins)))))) ||
        (op === 95n) ||
        (op === 96n) ||
        (op === 142n)))) {
      return 0n;
    } else {
      return sym("bad");
    }
  } else if (al_eq(head(rm), sym("store"))) {
    return sym("bad");
  } else {
    const op = head(ins);
    const disp = tail(rm);
    const e = xaBeLeafStkEntry(stkDesc, disp);
    if (((e === null) || al_eq(nth(3n, e), sym("dead")))) {
      return sym("bad");
    } else {
      const tag = nth(1n, e);
      const home = nth(3n, e);
      const nx = ((al_wrap((i + 1n)) < al_len(code)) ? al_vec_ref(code, al_wrap((i + 1n))) : null);
      if (al_equal(tag, "raw-i32")) {
        if (((op === 135n) &&
          al_truthy(xaBeLeafStkGprOkP(nth(1n, ins), "x86-64")) &&
          pairp(nx) &&
          al_equal(head(nx), 145n) &&
          al_equal(nth(1n, nx), 32n) &&
          al_equal(nth(3n, nx), nth(1n, ins)) &&
          al_truthy(xaBeLeafStkGprHomeOkP(nth(2n, nx), home, "x86-64", 11n)))) {
          const treg = nth(1n, ins);
          const dreg = nth(2n, nx);
          if ((pairp(home) && al_eq(head(home), sym("mem")))) {
            const end = xaBeLeafX64MemUnitEnd(code, al_wrap((i + 2n)), tail(home), tails);
            if (((end > 0n) &&
              (al_equal(treg, 11n) ||
                al_truthy(xaBeX64LeafR11DeadP(xaBeLeafVecSlice(code, al_wrap((i + 2n))), treg, tails, new Map()))))) {
              return [al_wrap((end - i)), disp, (al_equal(treg, 11n) ? [11n] : [treg, 11n]), null];
            } else {
              return sym("bad");
            }
          } else if ((al_equal(treg, dreg) ||
            al_truthy(xaBeX64LeafR11DeadP(xaBeLeafVecSlice(code, al_wrap((i + 2n))), treg, tails, new Map())))) {
            return [2n, disp, (al_equal(treg, dreg) ? [dreg] : [treg, dreg]), dreg];
          } else {
            return sym("bad");
          }
        } else {
          return sym("bad");
        }
      } else if (al_equal(tag, "raw-f64")) {
        if ((pairp(home) && al_eq(head(home), sym("mem")))) {
          if ((al_equal(ins, [2n, 11n, 5n, disp]) &&
            al_equal(nx, [3n, 5n, tail(home), 11n]) &&
            al_truthy(xaBeLeafPrivSlotP(tail(home), flo, fhi)) &&
            al_truthy(xaBeX64LeafR11DeadP(xaBeLeafVecSlice(code, al_wrap((i + 2n))), 11n, tails, new Map())))) {
            return [2n, disp, [11n], null];
          } else {
            return sym("bad");
          }
        } else if (((op === 95n) &&
          al_truthy(xaBeX64LeafXmmOkP(nth(1n, ins), win64P)) &&
          al_equal(home, cons(sym("fpr"), nth(1n, ins))))) {
          return [1n, disp, null, null];
        } else {
          return sym("bad");
        }
      } else if (((al_equal(tag, "raw-u32") && (op === 135n)) ||
        (al_equal(tag, "raw-bool") && (op === 38n)) ||
        ((!(al_equal(tag, "raw-u32"))) && (!(al_equal(tag, "raw-bool"))) && (op === 2n)))) {
        if (al_truthy(xaBeLeafStkGprHomeOkP(nth(1n, ins), home, "x86-64", 11n))) {
          if ((pairp(home) && al_eq(head(home), sym("mem")))) {
            const end = xaBeLeafX64MemUnitEnd(code, al_wrap((i + 1n)), tail(home), tails);
            if ((end > 0n)) {
              return [al_wrap((end - i)), disp, [11n], null];
            } else {
              return sym("bad");
            }
          } else {
            return [1n, disp, [nth(1n, ins)], nth(1n, ins)];
          }
        } else {
          return sym("bad");
        }
      } else {
        return sym("bad");
      }
    }
  }
}

/** Verify an AArch64 caller-stack access at index i (Section 3.5): returns 0, `(list unit-len disp written-gprs home-gpr)`, or 'bad. */
export function xaBeLeafA64StkAt(code: unknown, i: unknown, stkDesc: unknown, flo: unknown, fhi: unknown, lbls: unknown, bail: unknown): unknown {
  const ins = al_vec_ref(code, i);
  const rm = xaBeLeafA64FpMem(ins);
  if ((rm === null)) {
    if (al_truthy(xaBeLeafA64TouchesFpSpP(ins))) {
      return sym("bad");
    } else {
      return 0n;
    }
  } else if (al_eq(head(rm), sym("bad"))) {
    return sym("bad");
  } else if (((!numberp(tail(rm))) || (tail(rm) < 0n))) {
    const op = head(ins);
    if ((numberp(tail(rm)) &&
      al_truthy(xaBeLeafPrivSlotP(tail(rm), flo, fhi)) &&
      ((al_eq(op, sym("ldur-x")) && (!(al_truthy(xaBeLeafA64FpSpP(nth(1n, ins)))))) ||
        (al_eq(op, sym("stur-x")) && (!(al_truthy(xaBeLeafA64FpP(nth(1n, ins)))))) ||
        al_eq(op, sym("ldur-d")) ||
        al_eq(op, sym("stur-d"))))) {
      return 0n;
    } else {
      return sym("bad");
    }
  } else if (al_eq(head(rm), sym("store"))) {
    return sym("bad");
  } else {
    const op = head(ins);
    const disp = tail(rm);
    const e = xaBeLeafStkEntry(stkDesc, disp);
    if (((e === null) || al_eq(nth(3n, e), sym("dead")))) {
      return sym("bad");
    } else {
      const tag = nth(1n, e);
      const home = nth(3n, e);
      const nx = ((al_wrap((i + 1n)) < al_len(code)) ? al_vec_ref(code, al_wrap((i + 1n))) : null);
      if (al_equal(tag, "raw-f64")) {
        if ((pairp(home) && al_eq(head(home), sym("mem")))) {
          if ((al_equal(ins, [sym("ldr-x"), 16n, 29n, disp]) &&
            al_equal(nx, [sym("stur-x"), 16n, 29n, tail(home)]) &&
            al_truthy(xaBeLeafPrivSlotP(tail(home), flo, fhi)) &&
            al_truthy(xaBeA64LeafRegDeadP(code, al_wrap((i + 2n)), 16n, lbls, bail)))) {
            return [2n, disp, [16n], null];
          } else {
            return sym("bad");
          }
        } else if ((al_eq(op, sym("ldr-d")) &&
          al_truthy(xaBeLeafStkFprOkP(nth(1n, ins), "aarch64", null)) &&
          al_equal(home, cons(sym("fpr"), nth(1n, ins))))) {
          return [1n, disp, null, null];
        } else {
          return sym("bad");
        }
      } else if (((al_equal(tag, "raw-i32") && al_eq(op, sym("ldrsw-x"))) ||
        (al_equal(tag, "raw-u32") && al_eq(op, sym("ldr-w"))) ||
        (al_equal(tag, "raw-bool") && al_eq(op, sym("ldr-b"))) ||
        ((!(al_equal(tag, "raw-i32"))) &&
          (!(al_equal(tag, "raw-u32"))) &&
          (!(al_equal(tag, "raw-bool"))) &&
          al_eq(op, sym("ldr-x"))))) {
        if (al_truthy(xaBeLeafStkGprHomeOkP(nth(1n, ins), home, "aarch64", 16n))) {
          if ((pairp(home) && al_eq(head(home), sym("mem")))) {
            const end = xaBeLeafA64MemUnitEnd(code, al_wrap((i + 1n)), tail(home), lbls, bail);
            if ((end > 0n)) {
              return [al_wrap((end - i)), disp, [16n], null];
            } else {
              return sym("bad");
            }
          } else {
            return [1n, disp, [nth(1n, ins)], nth(1n, ins)];
          }
        } else {
          return sym("bad");
        }
      } else {
        return sym("bad");
      }
    }
  }
}

/**
 * Forward OR fixpoint of `touched` (a NON_PRE instruction executed) AND caller-stack load verification (Section 3.5)
 * over the clone CFG from entry (index 0, synthetic incoming `false`). When `div-pre-ok-p` is `t` (passed ONLY after
 * `xa-be-x64-leaf-div-ok-p` / `xa-be-a64-leaf-div-ok-p` proved every division in `code` non-trapping and witness-bound),
 * verified non-trapping `div`/`idiv`/`sdiv`/`udiv` stay replayable in `PRE` (zero memory, zero FP, zero `#DE`).
 */
export function xaBeLeafPrefixOkEx2P(code: unknown, isa: unknown, bail: unknown, stkDesc: unknown, flo: unknown, fhi: unknown, win64P: unknown, divPreOkP: unknown): unknown {
  if ((!(al_truthy(xaBeLeafStkDescOkP(stkDesc, isa, flo, fhi, win64P))))) {
    return null;
  } else {
    const x64P = al_equal(isa, "x86-64");
    const lblOp = (al_truthy(x64P) ? 0n : sym("lbl"));
    const lbls = xaBeLeafMirLabels(code, 0n, lblOp, new Map());
    const tails0 = (al_truthy(x64P) ? xaBeX64LeafLabelTails(xaBeLeafVecSlice(code, 0n), new Map()) : null);
    const tails = ((al_truthy(x64P) && (!(bail === null))) ? mapPut(tails0, bail, [[21n]]) : tails0);
    const ctx = [code, isa, bail, lbls, stkDesc, flo, fhi, win64P, tails, divPreOkP];
    const lbl0P = (
      al_bool((al_len(code) > 0n)) &&
      (pairp(al_vec_ref(code, 0n)) && al_equal(head(al_vec_ref(code, 0n)), lblOp))
    );
    const loop0P = (
      al_truthy(lbl0P)
        ? (pairp(stkDesc) ? xaBeLeafMirHasBrToP(code, 0n, isa, nth(1n, al_vec_ref(code, 0n))) : null)
        : null
    );
    const r0 = (
      al_truthy(loop0P)
        ? sym("fail")
        : xaBeLeafPrefixBlkEx(ctx, (al_truthy(lbl0P) ? 1n : 0n), null, true, new Map(), new Map(), null)
    );
    if (al_eq(r0, sym("fail"))) {
      return null;
    } else {
      return xaBeLeafPrefixWlEx(ctx, r0, mapPut(new Map(), 0n, null));
    }
  }
}

/** Legacy 7-arg entry (unwitnessed divisions remain NON_PRE). */
export function xaBeLeafPrefixOkExP(code: unknown, isa: unknown, bail: unknown, stkDesc: unknown, flo: unknown, fhi: unknown, win64P: unknown): unknown {
  return xaBeLeafPrefixOkEx2P(code, isa, bail, stkDesc, flo, fhi, win64P, null);
}

/** Legacy 3-arg entry for existing callers/selftests (zero caller-stack slots allowed, divisions NON_PRE). */
export function xaBeLeafPrefixOkP(code: unknown, isa: unknown, bail: unknown): unknown {
  return xaBeLeafPrefixOkEx2P(code, isa, bail, null, -4096n, 0n, null, null);
}

/** Worklist over `(index . touched)` block-start states (every queued block after index 0 runs with in-entry-p = nil). */
export function xaBeLeafPrefixWlEx(ctx: unknown, wl: unknown, st: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const i = head(head(wl));
    const tin = tail(head(wl));
    const old = (st.has(i) ? (st.get(i) ?? null) : sym("none"));
    if ((al_equal(old, true) || (al_equal(old, null) && (tin === null)))) {
      return xaBeLeafPrefixWlEx(ctx, tail(wl), st);
    } else {
      const nt = (al_truthy(tin) ? tin : al_equal(old, true));
      const r = xaBeLeafPrefixBlkEx(ctx, al_wrap((i + 1n)), nt, null, null, null, tail(wl));
      if (al_eq(r, sym("fail"))) {
        return null;
      } else {
        return xaBeLeafPrefixWlEx(ctx, r, mapPut(st, i, nt));
      }
    }
  }
}

/**
 * True when ins is a pure bit-exact entry-parcopy FPR register move (`movsd-xx` / `movdqa` on x86-64, `fmov-dd` on
 * AArch64) touching only allowed volatile FPRs (changes zero MXCSR/FPSR flags and zero memory; Section 3.5 entry
 * parallel copies, admitted strictly while in the entry unpacking prefix `ie-p` before any NON_PRE op).
 */
export function xaBeLeafEntryFprCopyP(ins: unknown, isa: unknown, win64P: unknown): unknown {
  return (
    pairp(ins)
      ? (
        al_equal(isa, "x86-64")
          ? (
            al_truthy(xaBeX64LeafInP(head(ins), [94n, 152n]))
              ? (
                al_truthy(xaBeLeafStkFprOkP(nth(1n, ins), isa, win64P))
                  ? xaBeLeafStkFprOkP(nth(2n, ins), isa, win64P)
                  : null
              )
              : null
          )
          : (
            al_eq(head(ins), sym("fmov-dd"))
              ? (
                al_truthy(xaBeLeafStkFprOkP(nth(1n, ins), isa, null))
                  ? xaBeLeafStkFprOkP(nth(2n, ins), isa, null)
                  : null
              )
              : null
          )
      )
      : null
  );
}

/**
 * Walk straight-line code from i with touched state tin, entry-prefix flag ie-p, loaded-displacement map loaded,
 * and loaded-GPR-home map lgprs; returns updated worklist or 'fail on any violation.
 */
export function xaBeLeafPrefixBlkEx(ctx: unknown, i: unknown, tin: unknown, ieP: unknown, loaded: unknown, lgprs: unknown, wl: unknown): unknown {
  const code = al_vec_ref(ctx, 0n);
  const isa = al_vec_ref(ctx, 1n);
  const bail = al_vec_ref(ctx, 2n);
  const lbls = al_vec_ref(ctx, 3n);
  const stkDesc = al_vec_ref(ctx, 4n);
  const flo = al_vec_ref(ctx, 5n);
  const fhi = al_vec_ref(ctx, 6n);
  const win64P = al_vec_ref(ctx, 7n);
  const tails = al_vec_ref(ctx, 8n);
  const divPreP = al_vec_ref(ctx, 9n);
  if ((i >= al_len(code))) {
    if ((al_truthy(ieP) && (!(al_truthy(xaBeLeafStkAllLoadedP(stkDesc, loaded)))))) {
      return sym("fail");
    } else {
      return wl;
    }
  } else {
    const ins = al_vec_ref(code, i);
    const x64P = al_equal(isa, "x86-64");
    const lblP = (pairp(ins) && al_equal(head(ins), (al_truthy(x64P) ? 0n : sym("lbl"))));
    const l = xaBeLeafMirBrLbl(ins, isa);
    const bailP = (al_bool((!(bail === null))) && al_equal(l, bail));
    if ((al_truthy(lblP) && (i > 0n))) {
      if ((al_truthy(ieP) && (!(al_truthy(xaBeLeafStkAllLoadedP(stkDesc, loaded)))))) {
        return sym("fail");
      } else {
        return cons(cons(i, tin), wl);
      }
    } else if ((al_truthy(bailP) && al_truthy(tin))) {
      return sym("fail");
    } else {
      const stk = (
        al_truthy(x64P)
          ? xaBeLeafX64StkAt(code, i, stkDesc, flo, fhi, win64P, tails)
          : xaBeLeafA64StkAt(code, i, stkDesc, flo, fhi, lbls, bail)
      );
      if (al_eq(stk, sym("bad"))) {
        return sym("fail");
      } else if (pairp(stk)) {
        const ulen = nth(0n, stk);
        const disp = nth(1n, stk);
        const wgprs = nth(2n, stk);
        const hgpr = nth(3n, stk);
        if ((al_truthy(tin) ||
          (!al_truthy(ieP)) ||
          loaded.has(disp) ||
          al_truthy(xaBeLeafAnyInMapP(wgprs, lgprs)))) {
          return sym("fail");
        } else {
          return xaBeLeafPrefixBlkEx(ctx, al_wrap((i + ulen)), null, ieP, mapPut(loaded, disp, true), ((hgpr === null) ? lgprs : mapPut(lgprs, hgpr, true)), wl);
        }
      } else {
        const preOk = al_or(
          (al_truthy(x64P) ? xaBeX64LeafPreInsExP(ins, flo, fhi) : xaBeA64LeafPreInsExP(ins, flo, fhi)),
          () => al_or(
            (
              al_truthy(divPreP)
                ? (
                  pairp(ins)
                    ? (
                      al_truthy(x64P)
                        ? xaBeX64LeafInP(head(ins), [65n, 66n])
                        : xaBeX64LeafInP(head(ins), [sym("sdiv"), sym("udiv")])
                    )
                    : null
                )
                : null
            ),
            () => (al_truthy(ieP) ? ((!al_truthy(tin)) ? xaBeLeafEntryFprCopyP(ins, isa, win64P) : null) : null)
          )
        );
        const t1 = (al_truthy(tin) ? tin : al_bool((!al_truthy(preOk))));
        const ie1 = (
          al_truthy(ieP)
            ? (al_bool((l === null)) && (al_bool((!al_truthy(lblP))) && al_bool((!al_truthy(t1)))))
            : null
        );
        const exitingIe = (al_truthy(ieP) ? ((!al_truthy(ie1)) ? true : xaBeLeafMirTermP(ins, isa)) : null);
        if ((al_truthy(exitingIe) && (!(al_truthy(xaBeLeafStkAllLoadedP(stkDesc, loaded)))))) {
          return sym("fail");
        } else if (al_truthy(xaBeLeafMirTermP(ins, isa))) {
          if (((l === null) || al_truthy(bailP))) {
            return wl;
          } else if (lbls.has(l)) {
            return cons(cons((lbls.get(l) ?? null), tin), wl);
          } else {
            return sym("fail");
          }
        } else if (((!(l === null)) && (!al_truthy(bailP)))) {
          if (lbls.has(l)) {
            return xaBeLeafPrefixBlkEx(ctx, al_wrap((i + 1n)), t1, null, null, null, cons(cons((lbls.get(l) ?? null), tin), wl));
          } else {
            return sym("fail");
          }
        } else {
          return xaBeLeafPrefixBlkEx(ctx, al_wrap((i + 1n)), t1, ie1, (al_truthy(ie1) ? loaded : null), (al_truthy(ie1) ? lgprs : null), wl);
        }
      }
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

/** Inverse x86-64 condition code ("" for unknown). */
export function xaBeX64LeafInvCc(cc: unknown): unknown {
  if (al_equal(cc, "e")) {
    return "ne";
  } else if (al_equal(cc, "ne")) {
    return "e";
  } else if (al_equal(cc, "g")) {
    return "le";
  } else if (al_equal(cc, "le")) {
    return "g";
  } else if (al_equal(cc, "ge")) {
    return "l";
  } else if (al_equal(cc, "l")) {
    return "ge";
  } else if (al_equal(cc, "a")) {
    return "be";
  } else if (al_equal(cc, "be")) {
    return "a";
  } else if (al_equal(cc, "ae")) {
    return "b";
  } else if (al_equal(cc, "b")) {
    return "ae";
  } else if (al_equal(cc, "s")) {
    return "ns";
  } else if (al_equal(cc, "ns")) {
    return "s";
  } else {
    return "";
  }
}

/**
 * Reaching straight-line flag-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
 * branches, or flag-writers (Section 3.4 (d)), or nil.
 */
export function xaBeX64LeafReachFlagAny(code: unknown, p: unknown): unknown {
  return xaBeX64LeafRfaLoop(code, al_wrap((p - 1n)));
}

export function xaBeX64LeafRfaLoop(code: unknown, q: unknown): unknown {
  if ((q < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(code, q);
    const op = (pairp(ins) ? head(ins) : null);
    if (((!numberp(op)) || al_equal(op, 0n) || al_truthy(xaBeX64LeafInP(op, [5n, 6n, 7n, 8n, 21n])))) {
      return null;
    } else if (al_truthy(xaBeX64LeafFlagsMayWriteP(ins))) {
      return cons(q, ins);
    } else {
      return xaBeX64LeafRfaLoop(code, al_wrap((q - 1n)));
    }
  }
}

/** True when no instruction in index range [lo, hi) writes GPR r. */
export function xaBeX64LeafNoWriteIn(code: unknown, lo: unknown, hi: unknown, r: unknown): unknown {
  if ((lo >= hi)) {
    return true;
  } else if (al_truthy(xaBeX64LeafWritesP(al_vec_ref(code, lo), r))) {
    return null;
  } else {
    return xaBeX64LeafNoWriteIn(code, al_wrap((lo + 1n)), hi, r);
  }
}

/**
 * True when branch at index p with condition cc (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`
 * via its reaching flag-defining instruction `(q . ti)`: `ti` tests register `tr`, `tr` is untouched in `(q, p)`,
 * `ti` + `cc` prove `tr != 0`, AND `same-val-p` proves `tr == cur` at `p - 1` (handling peephole copy-propagation
 * of `mov cur, tr; test tr, tr; jcc` with zero intervening labels or writes to `cur`/`tr`).
 */
export function xaBeX64LeafNzAtP(code: unknown, p: unknown, cc: unknown, takenP: unknown, cur: unknown): unknown {
  const rf = xaBeX64LeafReachFlagAny(code, p);
  const q = (al_truthy(rf) ? head(rf) : -1n);
  const ti = (al_truthy(rf) ? tail(rf) : null);
  const tr = ((al_truthy(ti) && pairp(tail(ti)) && numberp(nth(1n, ti))) ? nth(1n, ti) : null);
  return (
    al_truthy(tr)
      ? (
        al_truthy(xaBeX64LeafNoWriteIn(code, al_wrap((q + 1n)), p, tr))
          ? (
            al_truthy(xaBeX64LeafNzBranchP(ti, cc, takenP, tr))
              ? xaBeX64LeafSameValP(code, al_wrap((p - 1n)), tr, cur)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * True when `test-ins` immediately feeding branch condition `cc` (taken when `taken-p`, else fallthrough) proves
 * full-width 64-bit `cur != 0`: ZF-producing zero tests for `ne`, `test r, r` / `cmp r, 0` for `s`, and `test r, r` /
 * `cmp r, i32` for ordered nonzero bounds (`g` with c>=0, `ge` with c>=1, `l` with c<=0, `le` with c<=-1, `a`, `ae` with c!=0).
 */
export function xaBeX64LeafNzBranchP(testIns: unknown, cc: unknown, takenP: unknown, cur: unknown): unknown {
  if ((testIns === null)) {
    return null;
  } else {
    const ecc = (al_truthy(takenP) ? cc : xaBeX64LeafInvCc(cc));
    if (al_equal(ecc, "ne")) {
      return xaBeX64LeafZeroTestP(testIns, cur);
    } else if (al_equal(ecc, "s")) {
      return (al_equal(testIns, [28n, cur, cur]) || al_equal(testIns, [10n, cur, 0n]));
    } else if (al_truthy(xaBeX64LeafInP(ecc, ["g", "ge", "l", "le", "a", "ae"]))) {
      const c = (al_equal(testIns, [28n, cur, cur]) ? 0n : ((pairp(testIns) &&
        al_equal(head(testIns), 10n) &&
        al_equal(nth(1n, testIns), cur) &&
        al_truthy(xaBeX64LeafI32P(nth(2n, testIns)))) ? nth(2n, testIns) : null));
      if ((c === null)) {
        return null;
      } else if (al_equal(ecc, "g")) {
        return al_bool((c >= 0n));
      } else if (al_equal(ecc, "ge")) {
        return al_bool((c >= 1n));
      } else if (al_equal(ecc, "l")) {
        return al_bool((c <= 0n));
      } else if (al_equal(ecc, "le")) {
        return al_bool((c <= -1n));
      } else if (al_equal(ecc, "a")) {
        return true;
      } else if (al_equal(ecc, "ae")) {
        return al_bool((!(c === 0n)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
 * starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
 * other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
 * test never satisfies W1 (Sol R2-H1). W2: only a zero or ordered nonzero test of the chain register (or a straight-line
 * copy alias proved equal by `same-val-p`) whose nonzero edge leads to the division, never a constant. Copy links are
 * `mov cur, src` and, ONLY under `('w2 . t)`, at most one `sar cur, 3` whose input carries a MIR low3-zero proof.
 */
export function xaBeX64LeafWwalk(code: unknown, lbls: unknown, preds: unknown, p: unknown, cur: unknown, sarP: unknown, w: unknown, zin: unknown, seen: unknown, fuel: unknown): unknown {
  if (((p < 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(op, 0n)) {
      const l = nth(1n, ins);
      const prev = (seen.has(l) ? (seen.get(l) ?? null) : null);
      const st = cons(cur, sarP);
      if (al_truthy(member(st, prev))) {
        return true;
      } else if (((p === 0n) || ((!preds.has(l)) && (xaBeLeafMirFallPred(code, p, "x86-64") < 0n)))) {
        return null;
      } else {
        return xaBeX64LeafWpreds(code, lbls, preds, (preds.has(l) ? (preds.get(l) ?? null) : null), xaBeLeafMirFallPred(code, p, "x86-64"), cur, sarP, w, zin, mapPut(seen, l, cons(st, prev)), al_wrap((fuel - 1n)));
      }
    } else if ((cur < 0n)) {
      if ((al_equal(op, 3n) &&
        al_equal(nth(1n, ins), 5n) &&
        al_equal(nth(2n, ins), cur) &&
        numberp(nth(3n, ins)) &&
        (nth(3n, ins) >= 0n))) {
        return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), nth(3n, ins), sarP, w, zin, seen, al_wrap((fuel - 1n)));
      } else if (al_truthy(xaBeX64LeafSlotWrittenP(ins, cur))) {
        return null;
      } else {
        return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), cur, sarP, w, zin, seen, al_wrap((fuel - 1n)));
      }
    } else if (al_truthy(xaBeX64LeafInP(op, [5n, 6n]))) {
      if ((al_truthy(xaBeLeafW2P(w)) && al_truthy(xaBeX64LeafNzAtP(code, p, nth(1n, ins), null, cur)))) {
        return true;
      } else {
        return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), cur, sarP, w, zin, seen, al_wrap((fuel - 1n)));
      }
    } else if ((!(al_truthy(xaBeX64LeafWritesP(ins, cur))))) {
      return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), cur, sarP, w, zin, seen, al_wrap((fuel - 1n)));
    } else if ((al_equal(op, 1n) && numberp(nth(2n, ins)))) {
      return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), nth(2n, ins), sarP, w, zin, seen, al_wrap((fuel - 1n)));
    } else if ((al_equal(op, 2n) && al_equal(nth(2n, ins), 5n) && numberp(nth(3n, ins)) && (nth(3n, ins) < 0n))) {
      return xaBeX64LeafWwalk(code, lbls, preds, al_wrap((p - 1n)), nth(3n, ins), sarP, w, zin, seen, al_wrap((fuel - 1n)));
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
 * taken edge of a reaching nonzero test of cur (or straight-line copy alias) is one; a `je` edge testing `cur == 0` is
 * rejected; every other edge (and, under W1, every zero-test edge) continues the walk.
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
    const rf = (
      ((cur >= 0n) && al_truthy(xaBeX64LeafInP(head(b), [5n, 6n])))
        ? xaBeX64LeafReachFlagAny(code, j)
        : null
    );
    const ti = (al_truthy(rf) ? tail(rf) : null);
    return (
      al_truthy((
        ((cur >= 0n) &&
          al_truthy(xaBeLeafW2P(w)) &&
          al_truthy(xaBeX64LeafInP(head(b), [5n, 6n])) &&
          al_truthy(xaBeX64LeafNzAtP(code, j, nth(1n, b), true, cur)))
          ? true
          : (
            (!((cur >= 0n) &&
              al_truthy(xaBeX64LeafInP(head(b), [5n, 6n])) &&
              al_equal(nth(1n, b), "e") &&
              ((ti === null) || al_truthy(xaBeX64LeafZeroTestP(ti, cur)))))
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
      const prev = (seen.has(l) ? (seen.get(l) ?? null) : null);
      const fp = xaBeLeafMirFallPred(code, p, "x86-64");
      if (al_truthy(member(r, prev))) {
        return true;
      } else if ((p === 0n)) {
        return ((!preds.has(l)) ? xaBeX64LeafInP(r, zin) : null);
      } else if (((!preds.has(l)) && (fp < 0n))) {
        return null;
      } else {
        return xaBeX64LeafZpreds(code, preds, (preds.has(l) ? (preds.get(l) ?? null) : null), fp, r, zin, mapPut(seen, l, cons(r, prev)), al_wrap((fuel - 1n)));
      }
    } else if ((r < 0n)) {
      if ((al_equal(op, 3n) &&
        al_equal(nth(1n, ins), 5n) &&
        al_equal(nth(2n, ins), r) &&
        numberp(nth(3n, ins)))) {
        return xaBeX64LeafZwalk(code, preds, al_wrap((p - 1n)), nth(3n, ins), zin, seen, al_wrap((fuel - 1n)));
      } else if ((al_equal(op, 142n) &&
        al_equal(nth(1n, ins), 5n) &&
        al_equal(nth(2n, ins), r) &&
        numberp(nth(3n, ins)))) {
        return al_bool((al_mod(tail(xaBeLeafIvWord(nth(3n, ins))), 8n) === 0n));
      } else if (al_truthy(xaBeX64LeafSlotWrittenP(ins, r))) {
        return null;
      } else {
        return xaBeX64LeafZwalk(code, preds, al_wrap((p - 1n)), r, zin, seen, al_wrap((fuel - 1n)));
      }
    } else if ((!(al_truthy(xaBeX64LeafWritesP(ins, r))))) {
      return xaBeX64LeafZwalk(code, preds, al_wrap((p - 1n)), r, zin, seen, al_wrap((fuel - 1n)));
    } else if (((op === 76n) && al_equal(nth(2n, ins), r))) {
      return xaBeX64LeafZdef(code, preds, al_wrap((p - 1n)), ins, op, r, zin, seen, al_wrap((fuel - 1n)), (fuel >> 1n));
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
  } else if (((op === 2n) && al_equal(a, 5n) && numberp(nth(3n, ins)) && (nth(3n, ins) < 0n))) {
    return xaBeX64LeafZwalk(code, preds, q, nth(3n, ins), zin, seen, f1);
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
  } else if ((op === 76n)) {
    return (
      al_truthy(xaBeX64LeafZwalk(code, preds, q, r, zin, seen, h))
        ? xaBeX64LeafZwalk(code, preds, q, nth(3n, ins), zin, seen, h)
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
 * True when loc is rdx (or rax for a `'rax` entry) and index p is one of THIS division's own clobbers ex:
 * `(s . e)` exempts rdx; `('rax s . e)` exempts ONLY this division's straight-line rax dividend load during divisor binding.
 */
export function xaBeX64LeafDivClobberP(p: unknown, loc: unknown, ex: unknown): unknown {
  if (al_equal(loc, cons(sym("gpr"), 2n))) {
    return xaBeX64LeafExAtP(ex, p, null);
  } else if (al_equal(loc, cons(sym("gpr"), 0n))) {
    return xaBeX64LeafExAtP(ex, p, true);
  } else {
    return null;
  }
}

export function xaBeX64LeafExAtP(ex: unknown, p: unknown, raxP: unknown): unknown {
  if ((ex === null)) {
    return null;
  } else {
    const it = head(ex);
    if (al_truthy((
      al_truthy(raxP)
        ? (al_eq(head(it), sym("rax")) && al_bool((head(tail(it)) === p)))
        : (numberp(head(it)) && al_bool((head(it) === p)))
    ))) {
      return true;
    } else {
      return xaBeX64LeafExAtP(tail(ex), p, raxP);
    }
  }
}

/**
 * True when loc is rdx (or rax for a `'rax` entry) and the point just after index p lies in the shadow of one of the
 * division's own clobbers ex, where that register may hold the clobber's output rather than the AIR operand.
 */
export function xaBeX64LeafRdxShadowP(p: unknown, loc: unknown, ex: unknown): unknown {
  if (al_equal(loc, cons(sym("gpr"), 2n))) {
    return xaBeX64LeafInShadowP(ex, p, null);
  } else if (al_equal(loc, cons(sym("gpr"), 0n))) {
    return xaBeX64LeafInShadowP(ex, p, true);
  } else {
    return null;
  }
}

export function xaBeX64LeafInShadowP(ex: unknown, p: unknown, raxP: unknown): unknown {
  if ((ex === null)) {
    return null;
  } else {
    const it = head(ex);
    const hit = (al_truthy(raxP) ? (
      al_eq(head(it), sym("rax")) &&
      (al_bool((p >= head(tail(it)))) && al_bool((p <= tail(tail(it)))))
    ) : ((!numberp(head(it))) ? null : (numberp(tail(it)) ? (al_bool((p >= head(it))) && al_bool((p <= tail(it)))) : al_bool(tail(it).has(p)))));
    if (al_truthy(hit)) {
      return true;
    } else {
      return xaBeX64LeafInShadowP(tail(ex), p, raxP);
    }
  }
}

/**
 * Index of the nearest straight-line instruction before p loading rax (dividend setup immediately before `div`/`idiv`)
 * with zero intervening labels, branches, or other writes to rax, or -1.
 */
export function xaBeX64LeafRaxLoad(code: unknown, p: unknown): unknown {
  if ((p < 0n)) {
    return -1n;
  } else if (al_truthy(xaBeX64LeafInP(head(al_vec_ref(code, p)), [0n, 5n, 6n, 7n, 8n]))) {
    return -1n;
  } else if (al_truthy(xaBeX64LeafWritesP(al_vec_ref(code, p), 0n))) {
    const ins = al_vec_ref(code, p);
    if ((al_equal(head(ins), 4n) ||
      al_equal(head(ins), 1n) ||
      al_equal(head(ins), 2n) ||
      al_truthy(member(ins, [[163n, 0n, 0n], [27n, 0n, 0n]])))) {
      return p;
    } else {
      return -1n;
    }
  } else {
    return xaBeX64LeafRaxLoad(code, al_wrap((p - 1n)));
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
    const fp = xaBeLeafMirFallPred(code, k, "x86-64");
    const g = (((xaListLen(js) === 2n) && (fp < 0n)) ? xaBeX64LeafGuardPair(code, head(js), nth(1n, js), rd) : (((xaListLen(js) === 1n) &&
      (fp === al_wrap((k - 1n))) &&
      al_truthy(xaBeX64LeafGuardDivP(code, head(js), rd))) ? xaBeX64LeafGuardMinCc(code, fp, "e") : null));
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
 * The adjacent pair `cmp r_num, r_min; jcc` at j - 1, j (`cc` = `"ne"` for taken edge into `ok`, `"e"` for fallthrough
 * into `ok`) where r_num holds rax and r_min's reaching definition is `mov r_min, INT64_MIN` at d with zero intervening
 * writes (and so no label): d when r_min is rdx and no branch lies between d and the `cmp`, t for another r_min, nil else.
 */
export function xaBeX64LeafGuardMin(code: unknown, j: unknown): unknown {
  return xaBeX64LeafGuardMinCc(code, j, "ne");
}

export function xaBeX64LeafGuardMinCc(code: unknown, j: unknown, cc: unknown): unknown {
  const b = al_vec_ref(code, j);
  const c = ((j > 0n) ? al_vec_ref(code, al_wrap((j - 1n))) : null);
  if ((al_equal(head(b), 5n) &&
    al_equal(nth(1n, b), cc) &&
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
      const rk = (
        (pairp(ex) && al_equal(nth(3n, tag), cons(sym("gpr"), 0n)))
          ? xaBeX64LeafRaxLoad(code, al_wrap((i - 1n)))
          : -1n
      );
      const ex1 = ((rk >= 0n) ? cons(cons(sym("rax"), cons(rk, al_wrap((i - 1n)))), ex) : ex);
      return (
        pairp(ex)
          ? (
            al_truthy(xaBeX64LeafBindP(code, preds, al_wrap((i - 1n)), 0n, nth(2n, tag), ex))
              ? (
                al_truthy(xaBeX64LeafBindP(code, preds, al_wrap((i - 1n)), rd, nth(3n, tag), ex1))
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

