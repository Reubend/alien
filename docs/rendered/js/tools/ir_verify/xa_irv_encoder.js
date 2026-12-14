// [Alien pure view (js) | 64 fns, 0 structs | 12 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Format a single raw IR instruction as S-expression text (tail-recursive, zero-overhead)
 * Escape quotes, backslashes, and newlines when serializing IR string operands.
 */
/** @param {string} s @param {bigint} i @param {bigint} n @param {XaiStrList} acc @returns {string} */
function xavEscStrLoop(s, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(cons("\"", reverse(cons("\"", acc))));
  } else {
    const cc = al_at(s, i);
    if ((cc === 34n)) {
      return xavEscStrLoop(s, al_wrap((i + 1n)), n, cons("\\\"", acc));
    } else if ((cc === 92n)) {
      return xavEscStrLoop(s, al_wrap((i + 1n)), n, cons("\\\\", acc));
    } else if ((cc === 10n)) {
      return xavEscStrLoop(s, al_wrap((i + 1n)), n, cons("\\n", acc));
    } else {
      return xavEscStrLoop(s, al_wrap((i + 1n)), n, cons(bytesByte(cc), acc));
    }
  }
}

/** Format a single IR operand atom as S-expression text. */
/** @returns {string} */
function xavFmtAtom(x) {
  if (stringp(x)) {
    return xavEscStrLoop(x, 0n, al_len(x), null);
  } else if (numberp(x)) {
    return al_str(x);
  } else if ((x === null)) {
    return "nil";
  } else if (al_eq(x, true)) {
    return "t";
  } else {
    return al_str(x);
  }
}

/** Format one raw IR instruction list as a parenthesized S-expression line. */
/** @param {readonly unknown[]} xs @param {XaiStrList} acc @returns {string} */
function xavFmtInstArgs(xs, acc) {
  if ((xs === null)) {
    return bytesConcat(cons("(", reverse(cons(")\n", acc))));
  } else {
    const acc1 = ((acc === null) ? acc : cons(" ", acc));
    return xavFmtInstArgs(tail(xs), cons(xavFmtAtom(head(xs)), acc1));
  }
}

/** Serialize a list of raw IR instructions into S-expression text for encoder testing. */
/** @param {readonly unknown[]} insts @param {XaiStrList} acc @returns {string} */
function xavFmtIrLoop(insts, acc) {
  if ((insts === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xavFmtIrLoop(tail(insts), cons(xavFmtInstArgs(head(insts), null), acc));
  }
}

/**
 * Exhaustive generator helpers (all 177 active opcodes in 0..179, tricky REX/ModRM/SIB/VEX edge cases!)
 * Emit mov-rm, mov-mr, and lea-rm test cases across displacements for one base register.
 */
/** @param {bigint} base @param {XaiIntList} disps @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenMovRmMrDisps(base, disps, acc) {
  if ((disps === null)) {
    return acc;
  } else {
    const d = head(disps);
    const __th_1 = acc;
    const __th_2 = cons([2n, 0n, base, d], __th_1);
    const __th_3 = cons([2n, 15n, base, d], __th_2);
    const __th_4 = cons([3n, base, d, 0n], __th_3);
    const __th_5 = cons([3n, base, d, 15n], __th_4);
    const __th_6 = cons([14n, 8n, base, d], __th_5);
    return xavGenMovRmMrDisps(base, tail(disps), __th_6);
  }
}

/** Sweep mov/lea memory encodings across all tricky base registers (rsp/rbp/r12/r13) and displacements. */
/** @param {XaiIntList} bases @param {XaiIntList} disps @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenMovMemBases(bases, disps, acc) {
  if ((bases === null)) {
    return acc;
  } else {
    return xavGenMovMemBases(tail(bases), disps, xavGenMovRmMrDisps(head(bases), disps, acc));
  }
}

/** Generate mov-ri encoding tests across registers and 8/32/64-bit signed/unsigned immediate classes. */
/** @param {XaiIntList} regs @param {readonly unknown[]} imms @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenMovRiImms(regs, imms, acc) {
  if ((regs === null)) {
    return acc;
  } else {
    return xavGenMovRiImms(tail(regs), imms, xavGenMovRiForReg(head(regs), imms, acc));
  }
}

/** Emit mov-ri test instructions for one destination register over all immediate values. */
/** @param {bigint} r @param {readonly unknown[]} imms @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenMovRiForReg(r, imms, acc) {
  if ((imms === null)) {
    return acc;
  } else {
    return xavGenMovRiForReg(r, tail(imms), cons([4n, r, head(imms)], acc));
  }
}

/** Emit conditional jump instructions (short or near) across all 14 x86-64 condition codes. */
/** @param {bigint} op @param {XaiStrList} ccs @param {string} lbl @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenJccAll(op, ccs, lbl, acc) {
  if ((ccs === null)) {
    return acc;
  } else {
    return xavGenJccAll(op, tail(ccs), lbl, cons([op, head(ccs), lbl], acc));
  }
}

/** Emit low- and high-register cmovcc instructions across all 14 condition codes. */
/** @param {XaiStrList} ccs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenCmovAll(ccs, acc) {
  if ((ccs === null)) {
    return acc;
  } else {
    const cc = head(ccs);
    const __th_1 = acc;
    const __th_2 = cons([76n, cc, 0n, 3n], __th_1);
    const __th_3 = cons([76n, cc, 15n, 8n], __th_2);
    return xavGenCmovAll(tail(ccs), __th_3);
  }
}

/** Emit 1/4/8-byte SIB indexed load and store tests for one base register across valid index registers. */
/** @param {bigint} base @param {XaiIntList} idxs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenSibForBase(base, idxs, acc) {
  if ((idxs === null)) {
    return acc;
  } else {
    const idx = head(idxs);
    const __th_1 = acc;
    const __th_2 = cons([40n, 0n, base, idx], __th_1);
    const __th_3 = cons([40n, 15n, base, idx], __th_2);
    const __th_4 = cons([41n, base, idx, 7n], __th_3);
    const __th_5 = cons([41n, base, idx, 15n], __th_4);
    const __th_6 = cons([42n, 0n, base, idx], __th_5);
    const __th_7 = cons([42n, 12n, base, idx], __th_6);
    const __th_8 = cons([43n, base, idx, 1n], __th_7);
    const __th_9 = cons([43n, base, idx, 14n], __th_8);
    const __th_10 = cons([44n, 0n, base, idx], __th_9);
    const __th_11 = cons([44n, 13n, base, idx], __th_10);
    const __th_12 = cons([45n, base, idx, 2n], __th_11);
    const __th_13 = cons([45n, base, idx, 15n], __th_12);
    const __th_14 = cons([187n, 0n, base, idx], __th_13);
    const __th_15 = cons([187n, 13n, base, idx], __th_14);
    const __th_16 = cons([188n, base, idx, 2n], __th_15);
    const __th_17 = cons([188n, base, idx, 15n], __th_16);
    const __th_18 = cons([246n, 0n, base, idx], __th_17);
    const __th_19 = cons([246n, 15n, base, idx], __th_18);
    const __th_20 = cons([247n, 0n, base, idx], __th_19);
    const __th_21 = cons([247n, 12n, base, idx], __th_20);
    const __th_22 = cons([248n, base, idx, 1n], __th_21);
    const __th_23 = cons([248n, base, idx, 14n], __th_22);
    const __th_24 = cons([190n, base, idx, 3n, 0n, 26n], __th_23);
    const __th_25 = cons([190n, base, idx, 14n, 0n, 23n], __th_24);
    const __th_26 = cons([196n, 0n, base, idx, 0n, 0n], __th_25);
    const __th_27 = cons([196n, 15n, base, idx, 0n, 3n], __th_26);
    const __th_28 = cons([197n, 8n, base, idx, 0n, 2n], __th_27);
    const __th_29 = cons([197n, 7n, base, idx, 0n, 1n], __th_28);
    return xavGenSibForBase(base, tail(idxs), __th_29);
  }
}

/** Sweep all SIB indexed load/store opcodes (40..45, 187, 188, 190, 196, 197) across tricky bases and non-rsp indices. */
/** @param {XaiIntList} bases @param {XaiIntList} idxs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenSibAll(bases, idxs, acc) {
  if ((bases === null)) {
    return acc;
  } else {
    return xavGenSibAll(tail(bases), idxs, xavGenSibForBase(head(bases), idxs, acc));
  }
}

/** Generate register-immediate ALU/shift encoder tests across opcodes, registers, and immediates. */
/** @param {XaiIntList} ops @param {XaiIntList} regs @param {XaiIntList} imms @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenAluriOps(ops, regs, imms, acc) {
  if ((ops === null)) {
    return acc;
  } else {
    return xavGenAluriOps(tail(ops), regs, imms, xavGenAluriRegs(head(ops), regs, imms, acc));
  }
}

/** The integers lo, lo+1, ..., hi-1 in increasing order (operand sweeps for the encoder cross-check). */
/** @param {bigint} lo @param {bigint} hi @param {XaiIntList} acc @returns {XaiIntList} */
function xavIntRange(lo, hi, acc) {
  if ((lo >= hi)) {
    return reverse(acc);
  } else {
    return xavIntRange(al_wrap((lo + 1n)), hi, cons(lo, acc));
  }
}

/** Emit register-immediate tests for one ALU opcode across a list of target registers. */
/** @param {bigint} op @param {XaiIntList} regs @param {XaiIntList} imms @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenAluriRegs(op, regs, imms, acc) {
  if ((regs === null)) {
    return acc;
  } else {
    return xavGenAluriRegs(op, tail(regs), imms, xavGenAluriImms(op, head(regs), imms, acc));
  }
}

/** Emit register-immediate tests for one opcode/register pair over all immediate classes. */
/** @param {bigint} op @param {bigint} r @param {XaiIntList} imms @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenAluriImms(op, r, imms, acc) {
  if ((imms === null)) {
    return acc;
  } else {
    return xavGenAluriImms(op, r, tail(imms), cons([op, r, head(imms)], acc));
  }
}

/** Generate register-register encoder tests across a list of opcodes and register pairs. */
/** @param {XaiIntList} ops @param {XaiIntPairList} pairs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenRrOps(ops, pairs, acc) {
  if ((ops === null)) {
    return acc;
  } else {
    return xavGenRrOps(tail(ops), pairs, xavGenRrPairs(head(ops), pairs, acc));
  }
}

/** Emit one register-register opcode across low/high REX-boundary register pairs. */
/** @param {bigint} op @param {XaiIntPairList} pairs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenRrPairs(op, pairs, acc) {
  if ((pairs === null)) {
    return acc;
  } else {
    const p = head(pairs);
    return xavGenRrPairs(op, tail(pairs), cons([op, head(p), tail(p)], acc));
  }
}

/** Generate SSE2/AVX2/32-bit memory-operand encoder tests across registers, bases, and displacements. */
/** @param {bigint} op @param {XaiIntList} xregs @param {XaiIntList} bases @param {XaiIntList} disps @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenSseMem(op, xregs, bases, disps, acc) {
  if ((xregs === null)) {
    return acc;
  } else {
    return xavGenSseMem(op, tail(xregs), bases, disps, xavGenSseMemBases(op, head(xregs), bases, disps, acc));
  }
}

/** Sweep one SSE/AVX memory opcode for a fixed vector/GPR register across tricky base registers. */
/** @param {bigint} op @param {bigint} xr @param {XaiIntList} bases @param {XaiIntList} disps @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenSseMemBases(op, xr, bases, disps, acc) {
  if ((bases === null)) {
    return acc;
  } else {
    return xavGenSseMemBases(op, xr, tail(bases), disps, xavGenSseMemDisps(op, xr, head(bases), disps, acc));
  }
}

/** Emit load or store memory-operand test instructions across displacements for one reg/base pair. */
/** @param {bigint} op @param {bigint} xr @param {bigint} base @param {XaiIntList} disps @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenSseMemDisps(op, xr, base, disps, acc) {
  if ((disps === null)) {
    return acc;
  } else {
    const d = head(disps);
    const ins = (
      ((op === 96n) ||
        (op === 98n) ||
        (op === 107n) ||
        (op === 136n) ||
        (op === 115n) ||
        (op === 122n) ||
        (op === 128n) ||
        (op === 151n))
        ? [op, base, d, xr]
        : [op, xr, base, d]
    );
    return xavGenSseMemDisps(op, xr, base, tail(disps), cons(ins, acc));
  }
}

/** Emit k 1-byte push-rax instructions to step alignment offset before testing align16 padding. */
/** @param {bigint} k @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavPushRaxN(k, acc) {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xavPushRaxN(al_wrap((k - 1n)), cons([18n, 0n], acc));
  }
}

/** Loop over alignment shifts 1..15 to cover every multi-byte NOP length emitted by align16. */
/** @param {bigint} k @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenAlign16ShiftsLoop(k, acc) {
  if ((k > 15n)) {
    return acc;
  } else {
    const __th_1 = acc;
    const __th_2 = xavPushRaxN(k, __th_1);
    const __th_3 = cons([51n], __th_2);
    return xavGenAlign16ShiftsLoop(al_wrap((k + 1n)), __th_3);
  }
}

/** Exercise all 15 16-byte alignment residues (testing all 7 NOP lengths 1..7 in xa-push-nops-raw!) */
/** @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenAlign16Shifts(acc) {
  return xavGenAlign16ShiftsLoop(1n, cons([51n], acc));
}

/** Exercise all 31 32-byte alignment residues of align32 (191), covering pads of 1..31 bytes. */
/** @param {bigint} k @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenAlign32ShiftsLoop(k, acc) {
  if ((k > 31n)) {
    return acc;
  } else {
    const __th_1 = acc;
    const __th_2 = xavPushRaxN(k, __th_1);
    const __th_3 = cons([191n], __th_2);
    return xavGenAlign32ShiftsLoop(al_wrap((k + 1n)), __th_3);
  }
}

/** Exercise all 63 64-byte alignment residues of align64 (267), covering pads of 1..63 bytes. */
/** @param {bigint} k @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenAlign64ShiftsLoop(k, acc) {
  if ((k > 63n)) {
    return acc;
  } else {
    const __th_1 = acc;
    const __th_2 = xavPushRaxN(k, __th_1);
    const __th_3 = cons([267n], __th_2);
    return xavGenAlign64ShiftsLoop(al_wrap((k + 1n)), __th_3);
  }
}

/**
 * Cross product helpers for the R5 opcodes 140..150 and indexed-with-displacement forms:
 * (xav-gen-cross op (list vals1 vals2 ...) acc) conses (op v1 v2 ...) for every combination.
 * Extend every accumulated operand prefix tuple with each candidate value for Cartesian test generation.
 */
/** @param {readonly (readonly unknown[])[]} prefixes @param {readonly unknown[]} vals @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xavCrossExt(prefixes, vals, acc) {
  if ((prefixes === null)) {
    return acc;
  } else {
    return xavCrossExt(tail(prefixes), vals, xavCrossExtVals(head(prefixes), vals, acc));
  }
}

/** Append each value in a domain list onto a single operand prefix tuple. */
/** @param {readonly unknown[]} p @param {readonly unknown[]} vals @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xavCrossExtVals(p, vals, acc) {
  if ((vals === null)) {
    return acc;
  } else {
    return xavCrossExtVals(p, tail(vals), cons(cons(head(vals), p), acc));
  }
}

/** Build the full Cartesian product of operand value lists for exhaustive encoder matrix tests. */
/** @param {readonly (readonly unknown[])[]} prefixes @param {readonly unknown[]} lists @returns {readonly (readonly unknown[])[]} */
function xavCrossLoop(prefixes, lists) {
  if ((lists === null)) {
    return prefixes;
  } else {
    return xavCrossLoop(xavCrossExt(prefixes, head(lists), null), tail(lists));
  }
}

/** Prepend an opcode onto each generated operand tuple and push onto the IR accumulator. */
/** @param {bigint} op @param {readonly (readonly unknown[])[]} tuples @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavCrossEmit(op, tuples, acc) {
  if ((tuples === null)) {
    return acc;
  } else {
    return xavCrossEmit(op, tail(tuples), cons(cons(op, reverse(head(tuples))), acc));
  }
}

/** Emit instructions for the Cartesian product of operand lists under one opcode. */
/** @param {bigint} op @param {readonly unknown[]} lists @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenCross(op, lists, acc) {
  return xavCrossEmit(op, xavCrossLoop([null], lists), acc);
}

/** Sweep extended encodings over their register, displacement, and immediate boundaries. */
/** @param {XaiStrList} ccs @param {readonly unknown[]} a0 @returns {readonly unknown[]} */
function xavGenR5Ops(ccs, a0) {
  const regs16 = [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n];
  const dst = [0n, 15n];
  const tb = [0n, 3n, 4n, 5n, 8n, 12n, 13n, 15n];
  const ti = [0n, 1n, 5n, 12n, 13n, 15n];
  const ds = [0n, 1n, -1n, 127n, -128n, 128n, -129n, 65536n, -65536n];
  const ids = [0n, -128n, 127n, 128n, -129n, 70000n];
  const vds = [0n, 8n, 127n, 128n, -128n, -129n, 4096n];
  const __th_1 = a0;
  const __th_2 = xavGenCross(140n, [ccs, regs16], __th_1);
  const __th_3 = xavGenCross(141n, [regs16], __th_2);
  const __th_4 = xavGenCross(142n, [tb, ds, [-1n, -2147483648n, 0n, 127n, 2147483647n]], __th_3);
  const __th_5 = xavGenCross(143n, [[0n, 8n, 15n], tb, ds], __th_4);
  const __th_6 = xavGenCross(245n, [[0n, 8n, 15n], tb, ds], __th_5);
  const __th_7 = xavGenCross(144n, [tb, ds, [0n, 3n, 4n, 5n, 8n, 12n, 15n]], __th_6);
  const __th_8 = xavGenCross(145n, [[8n, 16n, 32n], [0n, 5n, 8n, 15n], regs16], __th_7);
  const __th_9 = xavGenCross(148n, [dst, [0n, 3n, 4n, 5n, 12n, 13n], ti, [0n, 1n, 2n, 3n], ids], __th_8);
  const __th_10 = xavGenCross(150n, [[0n, 8n, 4096n, 65496n, 63424n, 2147483647n], [-1n, -2147483648n, 0n, 2147483647n, 7n]], __th_9);
  const __th_11 = xavGenCross(40n, [dst, [0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], ids], __th_10);
  const __th_12 = xavGenCross(41n, [[0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], dst, ids], __th_11);
  const __th_13 = xavGenCross(42n, [dst, [0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], ids], __th_12);
  const __th_14 = xavGenCross(43n, [[0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], dst, ids], __th_13);
  const __th_15 = xavGenCross(44n, [dst, [0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], ids], __th_14);
  const __th_16 = xavGenCross(45n, [[0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], dst, ids], __th_15);
  const __th_17 = xavGenCross(187n, [dst, [0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], ids], __th_16);
  const __th_18 = xavGenCross(188n, [[0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], dst, ids], __th_17);
  const __th_19 = xavGenCross(246n, [dst, [0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], ids], __th_18);
  const __th_20 = xavGenCross(247n, [dst, [0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], ids], __th_19);
  const __th_21 = xavGenCross(248n, [[0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], dst, ids], __th_20);
  const __th_22 = xavGenCross(190n, [[0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], dst, ids, [23n, 24n, 25n, 26n, 27n]], __th_21);
  const __th_23 = xavGenCross(120n, [dst, [0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], ids], __th_22);
  const __th_24 = xavGenCross(196n, [[0n, 7n, 8n, 15n], [0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], ids, [0n, 1n, 2n, 3n]], __th_23);
  const __th_25 = xavGenCross(197n, [[0n, 7n, 8n, 15n], [0n, 4n, 5n, 12n, 13n], [1n, 5n, 12n, 15n], ids, [0n, 1n, 2n, 3n]], __th_24);
  const __th_26 = xavGenCross(210n, [
    [0n, 7n, 8n, 15n],
    [0n, 4n, 5n, 8n, 12n, 13n],
    [0n, 1n, 5n, 8n, 12n, 13n],
    vds,
    [0n, 3n],
    [0n, 1n, 2n, 3n]
  ], __th_25);
  const __th_27 = xavGenCross(211n, [
    [0n, 4n, 5n, 8n, 12n, 13n],
    [0n, 1n, 5n, 8n, 12n, 13n],
    [0n, 7n, 8n, 15n],
    vds,
    [0n, 3n],
    [0n, 1n, 2n, 3n]
  ], __th_26);
  const __th_28 = xavGenSseMem(151n, [0n, 7n, 8n, 12n, 15n], [0n, 4n, 5n, 12n, 13n], [0n, 16n, -16n, 256n], __th_27);
  const __th_29 = xavGenRrOps([
    152n,
    153n,
    154n,
    156n,
    158n,
    159n,
    160n,
    179n,
    181n,
    184n,
    185n,
    192n,
    193n,
    194n,
    195n,
    198n,
    199n,
    200n,
    201n,
    202n,
    203n,
    204n,
    205n,
    206n,
    208n,
    209n,
    240n,
    241n,
    242n
  ], [cons(0n, 1n), cons(0n, 7n), cons(7n, 8n), cons(8n, 12n), cons(12n, 15n), cons(15n, 0n)], __th_28);
  const __th_30 = xavGenCross(239n, [[0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n], [0n, 1n, 2n, 3n]], __th_29);
  const __th_31 = xavGenCross(155n, [[0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n], [0n, 14n, 27n, 177n, 255n]], __th_30);
  const __th_32 = xavGenCross(157n, [[0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n], [0n, 4n, 8n, 12n, 16n, 255n]], __th_31);
  const __th_33 = xavGenCross(161n, [[0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n]], __th_32);
  const __th_34 = xavGenCross(162n, [[0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n]], __th_33);
  const __th_35 = xavGenCross(163n, [regs16, regs16], __th_34);
  const __th_36 = xavGenRrOps([164n, 165n, 166n, 167n, 168n, 169n, 170n, 173n], [cons(0n, 1n), cons(0n, 7n), cons(7n, 8n), cons(8n, 12n), cons(12n, 15n), cons(15n, 0n)], __th_35);
  const __th_37 = xavGenSseMem(171n, [0n, 7n, 8n, 12n, 15n], [0n, 4n, 5n, 12n, 13n], [0n, 16n, -16n, 256n], __th_36);
  const __th_38 = xavGenCross(172n, [[0n, 8n, 15n], [0n, 7n, 12n], [0n, 8n, 15n]], __th_37);
  const __th_39 = xavGenCross(174n, [[0n, 8n, 15n], [0n, 7n, 12n], [0n, 8n, 15n]], __th_38);
  const __th_40 = xavGenCross(175n, [[0n, 8n, 15n], [0n, 7n, 12n], [0n, 8n, 15n]], __th_39);
  const __th_41 = xavGenCross(176n, [[0n, 8n, 15n], [0n, 7n, 12n], [0n, 8n, 15n]], __th_40);
  const __th_42 = xavGenCross(212n, [[0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n]], __th_41);
  const __th_43 = xavGenCross(213n, [[0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n], [0n, 7n, 8n, 15n]], __th_42);
  const __th_44 = xavGenRrOps([214n], [
    cons(0n, 1n),
    cons(0n, 7n),
    cons(7n, 8n),
    cons(8n, 12n),
    cons(12n, 15n),
    cons(15n, 0n),
    cons(9n, 9n)
  ], __th_43);
  const __th_45 = xavGenFpxOps(__th_44);
  const __th_46 = xavGenCross(177n, [regs16], __th_45);
  return xavGenCross(178n, [regs16], __th_46);
}

/** Exercise both REX/VEX extension bits and each VEX.vvvv extension independently. */
// local
/** @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavGenFpxOps(acc) {
  const r = [0n, 7n, 8n, 15n];
  const rr = [r, r];
  const rrr = [r, r, r];
  const __th_1 = acc;
  const __th_2 = xavGenCross(215n, rrr, __th_1);
  const __th_3 = xavGenCross(216n, rrr, __th_2);
  const __th_4 = xavGenCross(217n, rr, __th_3);
  const __th_5 = xavGenCross(218n, rr, __th_4);
  const __th_6 = xavGenCross(219n, rr, __th_5);
  const __th_7 = xavGenCross(220n, [r, [0n, 8n, 15n]], __th_6);
  const __th_8 = xavGenCross(221n, [r, r, [0n, 136n, 221n, 255n]], __th_7);
  const __th_9 = xavGenCross(222n, rr, __th_8);
  const __th_10 = xavGenCross(223n, [r, r, [0n, 3n, 7n]], __th_9);
  const __th_11 = xavGenCross(224n, rr, __th_10);
  const __th_12 = xavGenCross(225n, rr, __th_11);
  const __th_13 = xavGenCross(226n, [r, r, [0n]], __th_12);
  const __th_14 = xavGenCross(235n, [[0n, 3n, 7n, 8n, 11n, 15n]], __th_13);
  const __th_15 = xavGenCross(236n, [[0n, 3n, 7n, 8n, 11n, 15n]], __th_14);
  const __th_16 = xavGenCross(238n, [[0n, 3n, 6n, 7n, 8n, 11n, 15n]], __th_15);
  const __th_17 = xavGenCross(249n, rrr, __th_16);
  const __th_18 = xavGenCross(250n, rrr, __th_17);
  const __th_19 = xavGenCross(251n, rrr, __th_18);
  const __th_20 = xavGenCross(252n, rrr, __th_19);
  const __th_21 = xavGenCross(253n, [r, r, [0n, 1n, 27n, 30n, 31n, 32n, 63n, 255n]], __th_20);
  const __th_22 = xavGenCross(254n, [r, r, [0n, 1n, 27n, 30n, 31n, 32n, 63n, 255n]], __th_21);
  const __th_23 = xavGenCross(255n, [r, r, [0n, 177n, 238n, 255n]], __th_22);
  const __th_24 = xavGenCross(256n, rr, __th_23);
  const __th_25 = xavGenCross(257n, [r, r, r, [0n, 1n]], __th_24);
  const __th_26 = xavGenCross(258n, [r, r, [0n, 1n]], __th_25);
  const __th_27 = xavGenCross(259n, rr, __th_26);
  const __th_28 = xavGenCross(260n, rr, __th_27);
  const __th_29 = xavGenCross(262n, [r, r, [0n, 1n, 2n, 3n, 8n, 9n, 10n, 11n]], __th_28);
  const __th_30 = xavGenCross(264n, rrr, __th_29);
  const __th_31 = xavGenCross(265n, [r, r, [0n, 1n, 7n, 31n, 63n, 128n, 255n]], __th_30);
  const __th_32 = xavGenCross(268n, rrr, __th_31);
  const __th_33 = xavGenCross(269n, rrr, __th_32);
  const __th_34 = xavGenCross(270n, [r, r, r, [0n, 1n, 2n, 14n, 17n, 30n, 31n]], __th_33);
  const __th_35 = xavGenCross(271n, [[0n, 4n, 5n, 7n, 8n, 12n, 13n, 15n], r], __th_34);
  const __th_36 = xavGenCross(272n, [[0n, 4n, 5n, 7n, 8n, 12n, 13n, 15n], r], __th_35);
  return append(
    [[227n], [228n], [229n], [230n], [231n], [232n], [233n], [234n], [237n], [243n], [244n]],
    __th_36
  );
}

/**
 * Build exhaustive executable IR covering all 172 executable opcodes in 0..179 (excluding data pseudos 46..50 and
 * reserved 146, 147, 149) plus indexed-with-displacement forms (40..45, 120, 148).
 */
/** @returns {readonly unknown[]} */
function xavBuildEncCodeIr() {
  const ccs = ["e", "ne", "l", "le", "g", "ge", "b", "be", "a", "ae", "o", "no", "s", "ns"];
  const trickyBases = [0n, 3n, 4n, 5n, 8n, 12n, 13n, 15n];
  const trickyIdxs = [0n, 1n, 5n, 12n, 13n, 15n];
  const disps = [0n, 1n, -1n, 127n, -128n, 128n, -129n, 65536n, -65536n];
  const movriImms = [
    0n,
    1n,
    -1n,
    127n,
    -128n,
    128n,
    2147483647n,
    -2147483648n,
    4294967295n,
    -4294967296n,
    1152921504606846975n,
    -1152921504606846976n,
    -9223372036854775808n
  ];
  const rrPairs = [cons(0n, 1n), cons(3n, 4n), cons(5n, 12n), cons(8n, 13n), cons(14n, 15n), cons(15n, 0n)];
  const xPairs = [cons(0n, 1n), cons(0n, 7n), cons(7n, 8n), cons(8n, 12n), cons(12n, 15n), cons(15n, 0n)];
  const xregs = [0n, 7n, 8n, 12n, 15n];
  const mBases = [0n, 4n, 5n, 12n, 13n];
  const mDisps = [0n, 16n, -16n, 256n];
  const a = xavPushInsts(null, 0n(".Lstart"), 0n("_start"));
  const a_2 = xavGenRrPairs(1n, rrPairs, a);
  const a_3 = xavGenMovMemBases(trickyBases, disps, a_2);
  const a_4 = xavGenMovRiImms([0n, 3n, 4n, 5n, 8n, 12n, 13n, 15n], movriImms, a_3);
  const a_5 = xavGenJccAll(5n, ccs, ".Lfar", a_4);
  const a_6 = xavPushInsts(a_5, 7n(".Lfar"));
  const a_7 = xavPushInsts(a_6, 9n(".Lfar"));
  const a_8 = xavPushInsts(a_7, 0n(".Lsh_bwd"));
  const a_9 = xavGenJccAll(6n, ccs, ".Lsh_fwd", a_8);
  const a_10 = xavPushInsts(a_9, 8n(".Lsh_fwd"));
  const a_11 = xavPushInsts(a_10, 6n("e", ".Lsh_bwd"));
  const a_12 = xavPushInsts(a_11, 8n(".Lsh_bwd"));
  const a_13 = xavPushInsts(a_12, 0n(".Lsh_fwd"));
  const a_14 = xavGenAluriOps([10n, 11n, 12n, 31n, 32n, 33n], [0n, 4n, 5n, 8n, 12n, 15n], [0n, 1n, -1n, 127n, -128n, 128n, -1000n, 100000n], a_13);
  const a_15 = xavGenAluriRegs(13n, [0n, 1n, 3n, 4n, 5n, 7n, 8n, 12n, 15n], [0n, 7n, 127n, 128n, 65535n, -1n], a_14);
  const a_16 = xavPushInsts(a_15, 15n(0n, ".Lfar"), 15n(12n, ".Lfar"), 15n(15n, ".Lstart"));
  const a_17 = xavPushInsts(a_16, 16n(0n, ".Lfar"), 16n(13n, ".Lfar"), 16n(15n, ".Lstart"));
  const a_18 = xavPushInsts(a_17, 17n(".Lfar", 0n), 17n(".Lfar", 12n), 17n(".Lstart", 15n));
  const a_19 = xavPushInsts(a_18, 180n(0n, ".Lfar"), 180n(7n, ".Lfar"), 180n(8n, ".Lfar"), 180n(15n, ".Lstart"));
  const a_20 = xavPushInsts(a_19, 18n(0n), 18n(5n), 18n(8n), 18n(15n));
  const a_21 = xavPushInsts(a_20, 19n(15n), 19n(8n), 19n(5n), 19n(0n));
  const a_22 = xavPushInsts(a_21, 20n(0n), 20n(7n), 20n(-128n), 20n(127n), 20n(128n), 20n(100000n), 20n(-100000n));
  const a_23 = xavGenRrOps([22n, 23n, 24n, 25n, 26n, 27n, 28n, 29n, 30n, 37n, 263n], rrPairs, a_22);
  const a_24 = xavGenAluriOps([34n, 35n, 36n], [0n, 1n, 8n, 12n, 15n], [1n, 3n, 7n, 31n, 63n], a_23);
  const a_25 = xavPushInsts(a_24, 57n(0n), 57n(12n), 58n(1n), 58n(15n), 67n(8n), 67n(13n));
  const a_26 = xavPushInsts(
    a_25,
    38n(0n, 0n, 0n),
    38n(15n, 4n, 0n),
    38n(8n, 5n, 0n),
    38n(12n, 12n, 16n),
    38n(13n, 13n, 128n)
  );
  const a_27 = xavPushInsts(
    a_26,
    39n(0n, 0n, 0n),
    39n(4n, 0n, 4n),
    39n(5n, 0n, 7n),
    39n(12n, 16n, 12n),
    39n(13n, 128n, 15n)
  );
  const a_28 = xavGenSibAll([0n, 4n, 5n, 12n, 13n], trickyIdxs, a_27);
  const a_29 = xavGenAlign16Shifts(a_28);
  const a_30 = xavGenAlign32ShiftsLoop(1n, cons([191n], a_29));
  const a_31 = xavGenAlign64ShiftsLoop(1n, cons([267n], a_30));
  const a_32 = xavPushInsts(a_31, 52n(), 53n(), 54n(), 55n());
  const a_33 = xavGenRrPairs(56n, rrPairs, a_32);
  const a_34 = xavPushInsts(a_33, 59n(0n), 59n(11n), 59n(15n), 60n(2n), 60n(11n), 60n(12n));
  const a_35 = xavPushInsts(
    a_34,
    61n(0n),
    61n(12n),
    62n(3n),
    62n(15n),
    63n(1n),
    63n(13n),
    64n(2n),
    64n(14n),
    65n(6n),
    65n(11n),
    66n(7n),
    66n(15n),
    238n(6n),
    238n(11n)
  );
  const a_36 = xavPushInsts(a_35, 68n(), 75n());
  const a_37 = xavGenRrOps([69n, 78n, 139n, 189n], rrPairs, a_36);
  const a_38 = xavPushInsts(
    a_37,
    70n(0n, 0n),
    70n(9n, 224n),
    70n(15n, 65496n),
    71n(0n, 0n),
    71n(216n, 9n),
    71n(65496n, 15n)
  );
  const a_39 = xavPushInsts(
    a_38,
    72n(3n, 0n, 0n),
    72n(4n, 8n, 12n),
    72n(13n, 0n, 15n),
    73n(0n, 0n, 1n),
    73n(12n, 16n, 14n),
    73n(5n, 0n, 9n),
    74n(3n, 0n, 2n),
    74n(12n, 128n, 15n),
    74n(13n, 0n, 8n)
  );
  const a_40 = xavGenCmovAll(ccs, a_39);
  const a_41 = xavPushInsts(a_40, 77n(0n, 3n, 8n), 77n(8n, 15n, -128n), 77n(12n, 13n, 100000n));
  const a_42 = xavGenRrOps([79n, 80n, 84n, 92n, 93n], xPairs, a_41);
  const a_43 = xavGenSseMem(81n, xregs, mBases, mDisps, a_42);
  const a_44 = xavGenRrOps([82n, 83n, 85n, 86n, 87n, 88n, 89n, 90n, 91n, 94n, 99n, 100n, 101n, 102n], xPairs, a_43);
  const a_45 = xavGenSseMem(95n, xregs, mBases, mDisps, a_44);
  const a_46 = xavGenSseMem(96n, xregs, mBases, mDisps, a_45);
  const a_47 = xavGenSseMem(97n, xregs, mBases, mDisps, a_46);
  const a_48 = xavGenSseMem(98n, xregs, mBases, mDisps, a_47);
  const a_49 = xavPushInsts(a_48, 103n(), 104n(), 105n());
  const a_50 = xavGenSseMem(106n, xregs, mBases, mDisps, a_49);
  const a_51 = xavGenSseMem(107n, xregs, mBases, mDisps, a_50);
  const a_52 = xavPushInsts(a_51, 108n(0n, 7n, 8n), 108n(8n, 12n, 15n), 108n(15n, 0n, 12n));
  const a_53 = xavPushInsts(a_52, 109n(0n, 7n, 8n), 109n(12n, 15n, 0n), 109n(8n, 8n, 15n));
  const a_54 = xavPushInsts(a_53, 110n(0n, 7n, 8n), 110n(8n, 12n, 15n), 110n(15n, 8n, 0n), 110n(15n, 8n, 12n, 0n));
  const a_55 = xavGenSseMem(111n, xregs, mBases, mDisps, a_54);
  const a_56 = xavPushInsts(a_55, 112n(0n, 7n, 0n), 112n(0n, 7n, 1n), 112n(8n, 15n, 0n), 112n(15n, 12n, 1n));
  const a_57 = xavPushInsts(a_56, 113n(0n, 0n, 0n), 113n(8n, 12n, 15n), 113n(15n, 15n, 15n));
  const a_58 = xavGenSseMem(114n, xregs, mBases, mDisps, a_57);
  const a_59 = xavGenSseMem(115n, xregs, mBases, mDisps, a_58);
  const a_60 = xavGenRrOps([116n, 117n, 118n, 119n, 132n, 133n], xPairs, a_59);
  const a_61 = xavPushInsts(a_60, 132n(4n, 0n), 132n(5n, 8n), 132n(13n, 15n));
  const a_62 = xavPushInsts(
    a_61,
    120n(0n, 0n, 1n),
    120n(15n, 4n, 5n),
    120n(8n, 5n, 12n),
    120n(12n, 12n, 13n),
    120n(14n, 13n, 15n)
  );
  const a_63 = xavGenSseMem(121n, xregs, mBases, mDisps, a_62);
  const a_64 = xavGenSseMem(134n, xregs, mBases, mDisps, a_63);
  const a_65 = xavGenSseMem(135n, xregs, mBases, mDisps, a_64);
  const a_66 = xavGenSseMem(261n, xregs, mBases, mDisps, a_65);
  const a_67 = xavGenSseMem(136n, xregs, mBases, mDisps, a_66);
  const a_68 = xavGenAluriOps([137n], [0n, 1n, 3n, 8n, 12n, 15n], [0n, 1n, 7n, 13n, 16n, 31n], a_67);
  const a_69 = xavGenAluriOps([266n], [0n, 1n, 3n, 8n, 12n, 15n], [-128n, -1n, 0n, 1n, 127n, 1000n, -1000n], a_68);
  const a_70 = xavGenAluriOps([183n], xavIntRange(0n, 16n, null), xavIntRange(1n, 64n, null), a_69);
  const a_71 = xavPushInsts(a_70, 186n(0n), 186n(1n), 186n(2n));
  const a_72 = xavPushInsts(a_71, 138n(0n), 138n(1n), 138n(3n), 138n(7n), 138n(8n), 138n(12n), 138n(15n));
  const a_73 = xavPushInsts(
    a_72,
    207n(0n),
    207n(1n),
    207n(3n),
    207n(4n),
    207n(5n),
    207n(7n),
    207n(8n),
    207n(12n),
    207n(13n),
    207n(15n)
  );
  const a_74 = xavGenSseMem(122n, xregs, mBases, mDisps, a_73);
  const a_75 = xavPushInsts(a_74, 123n(0n, 7n, 8n), 123n(8n, 12n, 15n), 123n(15n, 0n, 12n));
  const a_76 = xavPushInsts(a_75, 124n(0n, 7n, 8n), 124n(12n, 15n, 0n), 124n(8n, 8n, 15n));
  const a_77 = xavPushInsts(a_76, 125n(0n, 7n, 8n), 125n(8n, 12n, 15n), 125n(15n, 8n, 0n), 125n(0n, 15n, 8n, 0n));
  const a_78 = xavGenSseMem(126n, xregs, mBases, mDisps, a_77);
  const a_79 = xavGenSseMem(127n, xregs, mBases, mDisps, a_78);
  const a_80 = xavGenSseMem(128n, xregs, mBases, mDisps, a_79);
  const a_81 = xavPushInsts(a_80, 129n(0n, 7n, 8n), 129n(8n, 12n, 15n), 129n(15n, 0n, 12n));
  const a_82 = xavPushInsts(a_81, 130n(0n, 7n, 8n), 130n(12n, 15n, 0n), 130n(8n, 8n, 15n));
  const a_83 = xavPushInsts(a_82, 131n(0n, 7n, 8n), 131n(8n, 12n, 15n), 131n(15n, 8n, 0n));
  const a_84 = xavGenR5Ops(ccs, a_83);
  const a_85 = xavPushInsts(a_84, 21n(), 0n(".Lfar"));
  return reverse(a_85);
}

/** Build IR for xa-check-enc-sizes covering all 177 active opcodes in 0..179 (adds data pseudos 46..50). */
/** @returns {readonly unknown[]} */
function xavBuildEncAll114Ir() {
  const tail_2 = [[50n], [46n, 123456789n], [47n, "_start"], [48n, "hello_alien"], [49n, 13n], [50n], [51n]];
  return xavAppendFast(xavBuildEncCodeIr(), tail_2);
}

/** Skip one horizontal whitespace run without constructing a list of individual bytes. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xavSkipHws(s, i, n) {
  if (((i < n) &&
    al_truthy((() => {
      const b = al_at(s, i);
      return (al_bool((b === 32n)) || al_bool((b === 9n)));
    })()))) {
    return xavSkipHws(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Preserve existing single spaces and slice only at tabs or runs that actually need normalizing. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} start @param {XaiStrList} acc @returns {string} */
function xavCollapseWsLoop(s, i, n, start, acc) {
  if ((i >= n)) {
    if ((acc === null)) {
      return s;
    } else {
      return bytesConcat(reverse(cons(al_sub(s, start, n), acc)));
    }
  } else {
    const b = al_at(s, i);
    if (((b === 32n) || (b === 9n))) {
      const end = xavSkipHws(s, al_wrap((i + 1n)), n);
      if (((b === 32n) && (end === al_wrap((i + 1n))))) {
        return xavCollapseWsLoop(s, end, n, start, acc);
      } else {
        return xavCollapseWsLoop(s, end, n, end, cons(" ", cons(al_sub(s, start, i), acc)));
      }
    } else {
      return xavCollapseWsLoop(s, al_wrap((i + 1n)), n, start, acc);
    }
  }
}

/** Trim and normalize horizontal whitespace without changing instruction boundaries or operands. */
/** @param {string} s @returns {string} */
function xavCollapseWs(s) {
  const t1 = xavTrim(s);
  return xavCollapseWsLoop(t1, 0n, al_len(t1), 0n, null);
}

/** Truncate a disassembly line at the first occurrence of a delimiter byte (e.g. '#' or '<'). */
/** @param {string} s @param {bigint} chByte @returns {string} */
function xavStripFromChar(s, chByte) {
  const p = bytesFindByte(s, 0n, chByte);
  if ((p < 0n)) {
    return s;
  } else {
    return al_sub(s, 0n, p);
  }
}

/** Extract the resolved hex target address from an objdump '# <hex>' RIP-relative comment. */
/** @param {string} raw */
function xavExtractCommentAddr(raw) {
  const h = bytesFindByte(raw, 0n, 35n);
  if ((h < 0n)) {
    return null;
  } else {
    const after = xavTrim(al_sub(raw, al_wrap((h + 1n)), al_len(raw)));
    const sp = bytesFindByte(after, 0n, 32n);
    const tok = ((sp < 0n) ? after : al_sub(after, 0n, sp));
    return xavParseHex(tok);
  }
}

/** Strip objdump comments, symbol tags, extra whitespace, and redundant bare 'rex ' prefixes. */
/** @param {string} raw @returns {string} */
function xavPreCleanDisasm(raw) {
  const s0 = xavStripFromChar(raw, 35n);
  const s1 = xavStripFromChar(s0, 60n);
  const s2 = xavCollapseWs(s1);
  if (al_truthy(xavStrStartsWithP(s2, "rex "))) {
    return al_sub(s2, 4n, al_len(s2));
  } else {
    return s2;
  }
}

/** Replace [rip+...] / [rip-...] with exact resolved target index TGT#<idx> or offset OFF#<off>! */
/** @param {string} s @param {XaiIntIntMap} a2i */
function xavNormRipExpr(s, ripTgt, a2i, baseAddr) {
  const p0 = stringFind(s, "[rip+", 0n);
  const p = ((p0 >= 0n) ? p0 : stringFind(s, "[rip-", 0n));
  if ((p < 0n)) {
    return [true, s, null];
  } else {
    const rb = bytesFindByte(s, p, 93n);
    if ((rb < 0n)) {
      return [null, s, "malformed [rip...] operand"];
    } else if ((ripTgt === null)) {
      return [null, s, ("missing resolved target address for RIP-relative insn: " + s)];
    } else {
      const rep = (
        a2i.has(ripTgt)
          ? ("[rip->TGT#" + al_str((a2i.get(ripTgt) ?? null)) + "]")
          : ("[rip->OFF#" + al_str((ripTgt - baseAddr)) + "]")
      );
      return [true, (al_sub(s, 0n, p) + rep + al_sub(s, al_wrap((rb + 1n)), al_len(s))), null];
    }
  }
}

/** Canonicalize 32-bit GPR names to 64-bit names when comparing zero-extending mov-u32 encodings. */
/** @param {string} r @returns {string} */
function xavReg32To64(r) {
  if (al_equal(r, "eax")) {
    return "rax";
  } else if (al_equal(r, "ecx")) {
    return "rcx";
  } else if (al_equal(r, "edx")) {
    return "rdx";
  } else if (al_equal(r, "ebx")) {
    return "rbx";
  } else if (al_equal(r, "esp")) {
    return "rsp";
  } else if (al_equal(r, "ebp")) {
    return "rbp";
  } else if (al_equal(r, "esi")) {
    return "rsi";
  } else if (al_equal(r, "edi")) {
    return "rdi";
  } else if (al_equal(r, "r8d")) {
    return "r8";
  } else if (al_equal(r, "r9d")) {
    return "r9";
  } else if (al_equal(r, "r10d")) {
    return "r10";
  } else if (al_equal(r, "r11d")) {
    return "r11";
  } else if (al_equal(r, "r12d")) {
    return "r12";
  } else if (al_equal(r, "r13d")) {
    return "r13";
  } else if (al_equal(r, "r14d")) {
    return "r14";
  } else if (al_equal(r, "r15d")) {
    return "r15";
  } else {
    return r;
  }
}

/** Canonicalize 8-bit GPR names to 64-bit names when comparing short test-imm7 encodings. */
/** @param {string} r @returns {string} */
function xavReg8To64(r) {
  if (al_equal(r, "al")) {
    return "rax";
  } else if (al_equal(r, "cl")) {
    return "rcx";
  } else if (al_equal(r, "dl")) {
    return "rdx";
  } else if (al_equal(r, "bl")) {
    return "rbx";
  } else if (al_equal(r, "spl")) {
    return "rsp";
  } else if (al_equal(r, "bpl")) {
    return "rbp";
  } else if (al_equal(r, "sil")) {
    return "rsi";
  } else if (al_equal(r, "dil")) {
    return "rdi";
  } else if (al_equal(r, "r8b")) {
    return "r8";
  } else if (al_equal(r, "r9b")) {
    return "r9";
  } else if (al_equal(r, "r10b")) {
    return "r10";
  } else if (al_equal(r, "r11b")) {
    return "r11";
  } else if (al_equal(r, "r12b")) {
    return "r12";
  } else if (al_equal(r, "r13b")) {
    return "r13";
  } else if (al_equal(r, "r14b")) {
    return "r14";
  } else if (al_equal(r, "r15b")) {
    return "r15";
  } else {
    return r;
  }
}

/** Return true if a disassembled mnemonic is an x86-64 direct jump, call, or conditional branch. */
/** @param {string} m @returns {boolean} */
function xavIsBranchMnemP(m) {
  return (
    al_equal(m, "jmp") ||
    (
      al_equal(m, "call") ||
      (
        al_equal(m, "je") ||
        (
          al_equal(m, "jne") ||
          (
            al_equal(m, "jl") ||
            (
              al_equal(m, "jle") ||
              (
                al_equal(m, "jg") ||
                (
                  al_equal(m, "jge") ||
                  (
                    al_equal(m, "jb") ||
                    (
                      al_equal(m, "jbe") ||
                      (
                        al_equal(m, "ja") ||
                        (
                          al_equal(m, "jae") ||
                          (al_equal(m, "jo") || (al_equal(m, "jno") || (al_equal(m, "js") || al_equal(m, "jns"))))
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
  );
}

/** Tight NOP filter: match ONLY genuine NOP encodings (never arbitrary "data16 ..." instructions!) */
/** @param {string} s @returns {boolean} */
function xavIsNopLineP(s) {
  return (
    al_equal(s, "nop")
      ? true
      : al_or(
        xavStrStartsWithP(s, "nop "),
        () => al_or(
          xavStrStartsWithP(s, "cs nop"),
          () => al_or(
            xavStrStartsWithP(s, "data16 cs nop"),
            () => al_or(
              xavStrStartsWithP(s, "data16 nop"),
              () => (al_equal(s, "data16 xchg ax,ax") || al_equal(s, "xchg ax,ax"))
            )
          )
        )
      )
  );
}

/** Canonicalize one objdump Intel-syntax instruction, resolving exact branch and RIP targets to indices. */
/** @param {string} raw @param {XaiIntIntMap} a2i */
function xavNormDisasmInsn(raw, a2i, baseAddr) {
  const ripTgt = xavExtractCommentAddr(raw);
  const s3 = xavPreCleanDisasm(raw);
  const s4 = (al_truthy(xavStrStartsWithP(s3, "movabs ")) ? ("mov " + al_sub(s3, 7n, al_len(s3))) : s3);
  const [okR, s5, errR] = xavNormRipExpr(s4, ripTgt, a2i, baseAddr);
  if ((okR === null)) {
    return [null, s5, errR];
  } else {
    const sp = bytesFindByte(s5, 0n, 32n);
    if ((sp < 0n)) {
      return [true, s5, null];
    } else {
      const mnem = al_sub(s5, 0n, sp);
      const ops = al_sub(s5, al_wrap((sp + 1n)), al_len(s5));
      const cm = bytesFindByte(ops, 0n, 44n);
      if ((al_truthy(xavIsBranchMnemP(mnem)) &&
        al_truthy(xavAllHexP((al_truthy(xavStrStartsWithP(ops, "0x")) ? al_sub(ops, 2n, al_len(ops)) : ops))))) {
        const btgt = xavParseHex(ops);
        if (((!(btgt === null)) && a2i.has(btgt))) {
          return [true, (mnem + " TGT#" + al_str((a2i.get(btgt) ?? null))), null];
        } else {
          return [null, s5, ("branch/call target address " + ops + " does not land on an instruction boundary")];
        }
      } else if (((al_equal(mnem, "shl") ||
          al_equal(mnem, "shr") ||
          al_equal(mnem, "sar") ||
          al_equal(mnem, "ror")) &&
        al_truthy(xavStrEndsWithP(ops, ",1")))) {
        return [true, (mnem + " " + al_sub(ops, 0n, al_wrap((al_len(ops) - 2n))) + ",0x1"), null];
      } else if ((al_equal(mnem, "mov") && (cm > 0n))) {
        const lhs = al_sub(ops, 0n, cm);
        const rhs = al_sub(ops, al_wrap((cm + 1n)), al_len(ops));
        if ((al_truthy(xavStrStartsWithP(rhs, "0x")) && (al_len(rhs) <= 10n))) {
          return [true, ("mov " + xavReg32To64(lhs) + "," + rhs), null];
        } else {
          return [true, s5, null];
        }
      } else if ((al_equal(mnem, "test") && (cm > 0n))) {
        const lhs = al_sub(ops, 0n, cm);
        const rhs = al_sub(ops, al_wrap((cm + 1n)), al_len(ops));
        if (al_truthy(xavStrStartsWithP(rhs, "0x"))) {
          const v = xavParseHex(rhs);
          if (((!(v === null)) && (v >= 0n) && (v <= 127n))) {
            return [true, ("test " + xavReg8To64(lhs) + "," + rhs), null];
          } else {
            return [true, s5, null];
          }
        } else {
          return [true, s5, null];
        }
      } else {
        return [true, s5, null];
      }
    }
  }
}

/** Pass 1: collect (addr . body) for non-NOP insns, build addr->next-real-idx map, reject "(bad)"! */
/** @param {XaiStrList} lines @param {bigint} curIdx @param {XaiIntIntMap} a2i @param {readonly [bigint, string][]} acc */
function xavParseObjdumpP1(lines, curIdx, baseAddr, a2i, acc) {
  if ((lines === null)) {
    return [true, reverse(acc), a2i, baseAddr, null];
  } else {
    const ln = head(lines);
    const tab = bytesFindByte(ln, 0n, 9n);
    if ((tab < 0n)) {
      return xavParseObjdumpP1(tail(lines), curIdx, baseAddr, a2i, acc);
    } else {
      const pfx = xavTrim(al_sub(ln, 0n, tab));
      const plen = al_len(pfx);
      if (((plen === 0n) || (!(al_at(pfx, al_wrap((plen - 1n))) === 58n)))) {
        return xavParseObjdumpP1(tail(lines), curIdx, baseAddr, a2i, acc);
      } else {
        const addr = xavParseHex(al_sub(pfx, 0n, al_wrap((plen - 1n))));
        const body = xavTrim(al_sub(ln, al_wrap((tab + 1n)), al_len(ln)));
        if (((addr === null) || (al_len(body) === 0n))) {
          return xavParseObjdumpP1(tail(lines), curIdx, baseAddr, a2i, acc);
        } else if (al_truthy(xavStrContainsP(body, "(bad)"))) {
          return [null, null, a2i, baseAddr, ("illegal/bad x86-64 encoding at " + pfx + " " + body)];
        } else {
          const base2 = ((baseAddr === null) ? addr : baseAddr);
          const a2i2 = mapPut(a2i, addr, curIdx);
          const clean = xavPreCleanDisasm(body);
          if (al_truthy(xavIsNopLineP(clean))) {
            return xavParseObjdumpP1(tail(lines), curIdx, base2, a2i2, acc);
          } else {
            return xavParseObjdumpP1(tail(lines), al_wrap((curIdx + 1n)), base2, a2i2, cons(cons(addr, body), acc));
          }
        }
      }
    }
  }
}

/** Pass 2: normalize every instruction resolving exact branch & RIP target indices! */
/** @param {readonly [bigint, string][]} rawList @param {XaiIntIntMap} a2i @param {XaiStrList} acc */
function xavParseObjdumpP2(rawList, a2i, baseAddr, acc) {
  if ((rawList === null)) {
    return [true, reverse(acc), null];
  } else {
    const body = tail(head(rawList));
    const [ok, norm, err] = xavNormDisasmInsn(body, a2i, baseAddr);
    if ((ok === null)) {
      return [null, null, err];
    } else {
      return xavParseObjdumpP2(tail(rawList), a2i, baseAddr, cons(norm, acc));
    }
  }
}

/**
 * Parse objdump output into normalized instruction list with exact branch/RIP target verification!
 * Returns (values ok-p norm-insts err-msg)
 */
/** @param {XaiStrList} lines */
function xavParseObjdump(lines) {
  const [ok1, rawList, a2i, baseAddr, err1] = xavParseObjdumpP1(lines, 0n, null, new Map(), null);
  if ((ok1 === null)) {
    return [null, null, err1];
  } else {
    return xavParseObjdumpP2(rawList, a2i, baseAddr, null);
  }
}

/** Compare normalized direct-ELF64 and GNU-as disassembly streams 1-to-1 and report the first divergence. */
/** @param {XaiStrList} xs @param {XaiStrList} ys @param {bigint} idx */
function xavCmpDisasmLoop(xs, ys, idx) {
  if (((xs === null) && (ys === null))) {
    return [true, idx, null];
  } else if (((xs === null) || (ys === null))) {
    return [null, idx, ("instruction count mismatch at #" + al_str(idx) + " (ELF=" + ((xs === null) ? "<EOF>" : head(xs)) + ", GAS=" + ((ys === null) ? "<EOF>" : head(ys)) + ")")];
  } else if ((!(al_equal(head(xs), head(ys))))) {
    return [null, idx, ("disassembly mismatch at #" + al_str(idx) + ": ELF='" + head(xs) + "' vs GAS='" + head(ys) + "'")];
  } else {
    return xavCmpDisasmLoop(tail(xs), tail(ys), al_wrap((idx + 1n)));
  }
}

/** Disassemble an ELF64 binary (handles sectionless Alien ELF64 via PT_LOAD[0] p_filesz!) */
/** @param {string} objdump @param {string} elfPath @caps (!fs-ro !exec) */
function xavDisasmElf(objdump, elfPath) {
  return xavBindOk(
    xavFail3,
    (ok1(out1)(
      xavRunCmd([objdump, "-d", "-M", "intel", "--no-show-raw-insn", elfPath], "objdump ELF"),
      out1
    ))((pok1(ins1, err1))(xavParseObjdump(xavSplitLines(out1)))),
    (
      (!(ins1 === null))
        ? [true, ins1, null]
        : (() => {
          const raw = readFile(elfPath);
          const rlen = al_len(raw);
          if ((rlen < 192n)) {
            return [null, null, "ELF binary smaller than 192 bytes"];
          } else {
            const entry = bytesU64At(raw, 24n);
            const codeOff = (entry - 4194304n);
            const codeEnd = bytesU64At(raw, 96n);
            if (((codeOff < 176n) || (!((codeOff & 31n) === 0n)) || (codeEnd < codeOff) || (codeEnd > rlen))) {
              return [null, null, ("invalid ELF entry/PT_LOAD[0] code-off=" + al_str(codeOff) + " filesz=" + al_str(codeEnd))];
            } else {
              return xavBindOk(
                xavFail3,
                (ok2(out2)(
                  xavRunCmd(
                    [
                      objdump,
                      "-D",
                      "-b",
                      "binary",
                      "-m",
                      "i386:x86-64",
                      "-M",
                      "intel",
                      "--no-show-raw-insn",
                      ("--start-address=" + al_str(codeOff)),
                      ("--stop-address=" + al_str(codeEnd)),
                      elfPath
                    ],
                    "objdump binary ELF"
                  ),
                  out2
                ))(),
                xavParseObjdump(xavSplitLines(out2))
              );
            }
          }
        })()
    )
  );
}

/**
 * Full Part B encoder cross-checker
 * Returns (values ok-p summary-msg)
 * Fallback encoder gate returning (values ok msg skip-line) without stdout I/O so workers never interleave output.
 */
/** @param {string} comp @param {string} td @caps (!fs !exec) */
function xavRunCheckSizesOnlyQuiet(comp, td) {
  const pAll = xavPathJoin(td, "enc_all114.ir");
  const skipMsg = "[SKIP] encoder ELF64-vs-objdump (and GAS) cross-check: objdump not found";
  writeFile(pAll, xavFmtIrLoop(xavBuildEncAll114Ir(), null));
  const [okSz, outSz] = xavRunCmd([comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", pAll], "xa-check-enc-sizes");
  if ((okSz === null)) {
    return [null, outSz, skipMsg];
  } else {
    const sSz = xavTrim(outSz);
    if ((!(al_truthy(xavStrContainsP(sSz, "OK:"))))) {
      return [null, ("xa-check-enc-sizes did not report OK:<N>: " + sSz), skipMsg];
    } else {
      return [true, ("sizes=" + sSz + " elf_vs_gas=SKIPPED(objdump not found)"), skipMsg];
    }
  }
}

/** Compare exact bytes at a fixed ELF offset without depending on a host disassembler. */
// local
/** @param {string} raw @param {bigint} off @param {string} hex @param {bigint} i @returns {boolean} */
function xavEncHexAtP(raw, off, hex, i) {
  return (
    (i === al_len(hex))
      ? true
      : (() => {
        const want = al_wrap((al_wrap((xavHexVal(al_at(hex, i)) << 4n)) + xavHexVal(al_at(hex, al_wrap((i + 1n))))));
        return (
          (al_at(raw, off) === want)
            ? xavEncHexAtP(raw, al_wrap((off + 1n)), hex, al_wrap((i + 2n)))
            : null
        );
      })()
  );
}

/** Pin the compact encodings, including the rel8 cutoffs and the label that blocks TC-store reuse. */
// local
/** @param {string} comp @param {string} td @caps (!fs !exec) @returns {[boolean, string]} */
function xavCheckCompactEncoding(comp, td) {
  const path = xavPathJoin(td, "enc_compact.elf");
  const args = ("(((0 \"_start\") (10 0 127) (10 0 128) (34 13 1) (163 0 0) (150 224 0) (0 42) (150 224 0) " + "(7 1) (49 127) (0 1) (5 \"e\" 2) (49 128) (0 2) (49 126) (7 2) " + "(0 3) (49 127) (5 \"ne\" 3) (21)) ((46 1)) 0)");
  const [ok, msg] = xavRunCmd(
  [comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path],
  "compact x86 encoder fixture"
);
  if ((ok === null)) {
    return [null, msg];
  } else {
    const raw = readFile(path);
    if (((al_len(raw) >= 754n) &&
      (bytesU64At(raw, 24n) === 4194496n) &&
      (bytesU64At(raw, 96n) === 754n) &&
      al_truthy(xavEncHexAtP(raw, 176n, "00000000000000000000000000000000", 0n)) &&
      al_truthy(xavEncHexAtP(raw, 192n, ("4883f87f483d8000000049d1e531c0" + "6548890425e0000000" + "6548c70425e000000000000000eb7f"), 0n)) &&
      al_truthy(xavEncHexAtP(raw, 358n, "0f8480000000", 0n)) &&
      al_truthy(xavEncHexAtP(raw, 618n, "eb80", 0n)) &&
      al_truthy(xavEncHexAtP(raw, 747n, "0f857bffffffc3", 0n)))) {
      return [true, "compact_bytes=OK"];
    } else {
      return [null, "compact x86 encoding fixture: text bytes or rel8 cutoffs differ"];
    }
  }
}

/** Part B encoder cross-checker returning (values ok msg skip-line) for race-free worker execution. */
// local
/** @param {string} comp @param {string} td @caps (!fs !exec !try) */
function xavRunCheckEncVsGasQuiet(comp, td) {
  const objdump = xavResolveTool("objdump");
  const gas = xavResolveTool("as");
  if ((objdump === null)) {
    return xavRunCheckSizesOnlyQuiet(comp, td);
  } else {
    const ir114 = xavBuildEncAll114Ir();
    const ircode = xavBuildEncCodeIr();
    const pAll = xavPathJoin(td, "enc_all114.ir");
    const pCode = xavPathJoin(td, "enc_code.ir");
    const pElf = xavPathJoin(td, "enc_direct.elf");
    const pGas = xavPathJoin(td, "enc_gas.s");
    const pObj = xavPathJoin(td, "enc_gas.o");
    writeFile(pAll, xavFmtIrLoop(ir114, null));
    writeFile(pCode, xavFmtIrLoop(ircode, null));
    const [okSz, outSz] = xavRunCmd([comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", pAll], "xa-check-enc-sizes");
    if ((okSz === null)) {
      return [null, outSz, null];
    } else {
      const sSz = xavTrim(outSz);
      if ((!(al_truthy(xavStrContainsP(sSz, "OK:"))))) {
        return [null, ("xa-check-enc-sizes did not report OK:<N>: " + sSz), null];
      } else {
        const [okElf, outElf] = xavRunCmd(
  [comp, "--call", "xa-assemble-raw-ir-elf", "--aln-file-arg", pCode, "--out-elf", pElf],
  "xa-assemble-raw-ir-elf"
);
        if ((okElf === null)) {
          return [null, outElf, null];
        } else {
          const [okDe, elfIns, errDe] = xavDisasmElf(objdump, pElf);
          if ((okDe === null)) {
            return [null, errDe, null];
          } else {
            const nElf = xavListLen(elfIns);
            if ((nElf === 0n)) {
              return [null, "ELF disassembly produced 0 instructions", null];
            } else if ((gas === null)) {
              return [true, ("sizes=" + sSz + " elf_insns=" + al_str(nElf) + " elf_vs_gas=SKIPPED(as not found)"), "[SKIP] encoder ELF64-vs-GAS cross-check: as not found"];
            } else {
              const [okG, outG] = xavRunCmd(
  [comp, "--call", "xa-emit-raw-ir-gas-to", "--aln-file-arg", pCode, "--arg", pGas],
  "xa-emit-raw-ir-gas-to"
);
              if ((okG === null)) {
                return [null, outG, null];
              } else {
                const [okAs, outAs] = xavRunCmd([gas, "--64", pGas, "-o", pObj], "gnu-as");
                if ((okAs === null)) {
                  return [null, outAs, null];
                } else {
                  const [okDg, outDg] = xavRunCmd([objdump, "-d", "-M", "intel", "--no-show-raw-insn", pObj], "objdump GAS .o");
                  if ((okDg === null)) {
                    return [null, outDg, null];
                  } else {
                    const [pokG, gasIns, errG] = xavParseObjdump(xavSplitLines(outDg));
                    if ((pokG === null)) {
                      return [null, errG, null];
                    } else {
                      const [okCmp, cnt, cerr] = xavCmpDisasmLoop(elfIns, gasIns, 0n);
                      if ((okCmp === null)) {
                        return [null, cerr, null];
                      } else {
                        return [true, ("sizes=" + sSz + " elf_vs_gas=" + al_str(cnt) + "/" + al_str(cnt) + " exact_match=100%"), null];
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Pin every W13-D opcode against independently assembled bytes, including reversed F16C narrow ModRM operands. */
// local
/** @param {string} comp @param {string} td @caps (!fs !exec) @returns {[boolean, string]} */
function xavCheckFpxEncoding(comp, td) {
  const path = xavPathJoin(td, "enc_fpx.elf");
  const args = ("(((0 \"_start\") (215 15 8 12) (216 0 15 8) (217 15 8) (218 0 15) (219 8 0) (220 15 8) " + "(221 8 15 136) (222 12 0) (223 15 8 3) (224 0 8) (225 15 8) (226 15 0 0) " + "(110 15 8 12 0) (125 0 15 8 0) (21)) ((46 1)) 0)");
  const hex = ("c442b9bdfcc4c201bdc066450ff5f866410f60c766440f68c066410f71e708" + "450fc6c78866440f6be0450fc2f80366410fdfc0c4427913f8c4c3791dc700c442b9b8fcc4c201b8c0c3");
  const [ok, msg] = xavRunCmd(
  [comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path],
  "numeric SIMD x86 encoder fixture"
);
  if ((ok === null)) {
    return [null, msg];
  } else {
    const raw = readFile(path);
    if (((al_len(raw) >= 255n) && al_truthy(xavEncHexAtP(raw, 192n, hex, 0n)))) {
      return [true, "fpx_bytes=OK"];
    } else {
      return [null, "numeric SIMD x86 fixture: text bytes differ"];
    }
  }
}

/** Pin every 256-bit AVX/AVX2 integer/compare/movemask & VEX.128 vmovq opcode 249..260, 268..272 against exact VEX bytes. */
// local
/** @param {string} comp @param {string} td @caps (!fs !exec) @returns {[boolean, string]} */
function xavCheckAvx2IntEncoding(comp, td) {
  const path = xavPathJoin(td, "enc_avx2_int.elf");
  const args = ("(((0 \"_start\") (249 15 8 12) (250 0 15 8) (251 8 15 0) (252 15 0 8) " + "(253 15 8 30) (254 0 15 32) (255 8 15 177) (256 15 8) " + "(257 15 8 7 1) (258 8 15 1) (259 15 8) (260 8 15) " + "(268 15 8 12) (269 0 15 8) (270 10 4 10 1) (271 13 10) (272 13 10) (21)) ((46 1)) 0)");
  const hex = ("c4413dfbfcc4c105dbc0c46105f4c0c4417d6cf8c4c10573d01ec4c17d73f720" + "c4417d70c7b1c4427d59f8c4633d38ff01c4437d39f801c441f96ef8c441f97ef8" + "c4413d64fcc4c10566c0c4415dc2d201c4417c50eac4417d50eac3");
  const [ok, msg] = xavRunCmd(
  [comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path],
  "AVX2 integer x86 encoder fixture"
);
  if ((ok === null)) {
    return [null, msg];
  } else {
    const raw = readFile(path);
    if (((al_len(raw) >= 284n) && al_truthy(xavEncHexAtP(raw, 192n, hex, 0n)))) {
      return [true, "avx2_int_bytes=OK"];
    } else {
      return [null, "AVX2 integer x86 fixture: text bytes differ"];
    }
  }
}

/** Check exact bytes and code size before disassembly comparison, even on hosts without assembler tools. */
/** @param {string} comp @param {string} td @caps (!fs !exec !try) */
function xavRunCheckEncoderQuiet(comp, td) {
  const [ok, msg] = xavCheckCompactEncoding(comp, td);
  if ((ok === null)) {
    return [null, msg, null];
  } else {
    const [okF, fpxMsg] = xavCheckFpxEncoding(comp, td);
    if ((okF === null)) {
      return [null, fpxMsg, null];
    } else {
      const [okA, avxMsg] = xavCheckAvx2IntEncoding(comp, td);
      if ((okA === null)) {
        return [null, avxMsg, null];
      } else {
        const [okG, gasMsg, skipMsg] = xavRunCheckEncVsGasQuiet(comp, td);
        if (al_truthy(okG)) {
          return [true, (msg + " " + fpxMsg + " " + avxMsg + " " + gasMsg), skipMsg];
        } else {
          return [null, gasMsg, skipMsg];
        }
      }
    }
  }
}

/** Part B driver: verify opcode size predictions, direct ELF64 disassembly, and 1-to-1 ELF64 vs GNU-as parity. */
/** @param {string} comp @param {string} td @caps (!io !fs !exec !try) */
function xavRunCheckEncoder(comp, td) {
  const [ok, msg, skipMsg] = xavRunCheckEncoderQuiet(comp, td);
  if ((!(skipMsg === null))) {
    print(skipMsg);
  }
  return [ok, msg];
}

/** Print a list of buffered diagnostic lines in canonical order. */
/** @param {XaiStrList} lines @caps !io */
function xavPrintLines(lines) {
  if ((lines === null)) {
    return null;
  } else {
    print(head(lines));
    return xavPrintLines(tail(lines));
  }
}

/** Write the N-22 AIR multi-value `(return-val (values ...))` regression source file into `td` and return its path. */
/** @param {string} td @caps !fs @returns {string} */
function xavWriteN22Reg(td) {
  const lp = (td + "/reg_n22.aln");
  const _w = writeFile(
    lp,
    ("(def throw2 () (return-val (values 10 20)))\n" + "(def throw3 () (return-val (values 10 20 30)))\n" + "(def throw8 () (return-val (values 1 2 3 4 5 6 7 8)))\n" + "(def throw-loop ((i i64) (n i64))\n" + "  (if (>= i n)\n" + "    (return-val (values i (+ i 1) (+ i 2)))\n" + "    (if (= i 3)\n" + "      (return-val (values 100 200))\n" + "      (throw-loop (+ i 1) n))))\n" + "(def throw-arena ((x i64))\n" + "  (with-arena\n" + "    (let ((xs (list x (+ x 1))))\n" + "      (return-val (values (car xs) (car (cdr xs)))))))\n" + "(def main ()\n" + "  (list\n" + "    (mv-let (a b) (catch-return (throw2)) (list a b))\n" + "    (mv-let (a b c) (catch-return (throw3)) (list a b c))\n" + "    (mv-let (a b c d e f g h) (catch-return (throw8)) (list a b c d e f g h))\n" + "    (mv-let (a b) (catch-return (throw-loop 0 5)) (list a b))\n" + "    (mv-let (a b c) (catch-return (throw-loop 4 6)) (list a b c))\n" + "    (mv-let (a b) (catch-return (throw-arena 41)) (list a b))))\n")
  );
  return lp;
}

/**
 * Write the Opus-3 R3 AIR MIR false-positive regression source into `td` and return its path: two case jump tables in
 * one loop whose edge-copy trampolines see different register state (one table also has an `xjtd_` default and the
 * outer join has no direct arm), and fixnum lengths scaled by non-multiple-of-8 immediates live across allocations.
 * Each was reported as an R1 violation before per-table .data jump-table targets, referenced-only `xjta_b_` aliases,
 * and immediate-multiplier imul kinds.
 */
/** @param {string} td @caps !fs @returns {string} */
function xavWriteR3Reg(td) {
  const lp = (td + "/reg_r3.aln");
  const _w = writeFile(
    lp,
    ("(def lp0 (i acc a b)\n" + "  (if (<= i 0) acc\n" + "    (lp0 (- i 1) (case acc ((2 7) i) (1 (len (list 0 (case b (2 b) (10 a) (5 a) (11 b) (8 a) (6 a) (else b)))))\n" + "                   (10 i) (else 0)) a b)))\n" + "(def g (y) (cons y y))\n" + "(def scaled (x y) (let ((n (* (len x) 3))) (list n (g y))))\n" + "(def scaled-neg (x y) (let ((n (* (len x) -7))) (vec n (g y) (g n))))\n" + "(def main () (list (lp0 5 1 2 3) (lp0 7 1 6 8) (scaled \"abc\" 2) (scaled-neg (list 1 2) 3)))\n")
  );
  return lp;
}

/**
 * Write the tail-call regression source into `td` and return its path: adjacent mutually recursive typed functions,
 * an AIR tail call that the x64 backend folds into a conditional tail jcc to another function's entry, MV values
 * returned through rt_b_funcall inside with-arena (re-tagged only by the gs:[224]/gs:[216] cmovle clamp), and a
 * first-class `xa-try` builtin closure reference (`h.clo.new (sym xa-try)`).
 */
/** @param {string} td @caps !fs @returns {string} */
function xavWriteTailfallReg(td) {
  const lp = (td + "/reg_tailfall.aln");
  const _w = writeFile(
    lp,
    ("(def tf-even ((n i64)) -> i64 (if (fx= n 0) 1 (tf-odd (fx- n 1))))\n" + "(def tf-odd ((n i64)) -> i64 (if (fx= n 0) 0 (tf-even (fx- n 1))))\n" + "(def tf-ping ((n i64)) -> i64 (if (= n 0) 0 (tf-pong (- n 1))))\n" + "(def tf-pong ((n i64)) -> i64 (tf-ping n))\n" + "(def tf-arena (x) (with-arena (funcall (lambda (y) (values (list y) (list y y))) x)))\n" + "(def tf-try-clo () (!try !dyn) (let ((f xa-try)) (funcall f (lambda () 42))))\n" + "(def main () (!try !dyn) (list (tf-even 10) (tf-odd 7) (tf-ping 5) (mv-let (a b) (tf-arena 3) (list a b)) (tf-try-clo)))\n")
  );
  return lp;
}

