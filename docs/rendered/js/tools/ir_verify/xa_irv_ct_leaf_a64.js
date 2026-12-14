// [Alien pure view (js) | 21 fns, 0 structs | 0 effectful]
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Unsigned bit field w[lo, lo + n). */
/** @param {bigint} w @param {bigint} lo @param {bigint} n @returns {bigint} */
function xclAb(w, lo, n) {
  return ((w >> (lo & 63n)) & al_wrap((al_wrap((1n << (n & 63n))) - 1n)));
}

/** Sign extension of the n-bit value v. */
/** @param {bigint} v @param {bigint} n @returns {bigint} */
function xclAsx(v, n) {
  if ((v >= al_wrap((1n << (al_wrap((n - 1n)) & 63n))))) {
    return al_wrap((v - al_wrap((1n << (n & 63n)))));
  } else {
    return v;
  }
}

/** Source key list of a zero-register-capable GPR field. */
/** @param {bigint} r */
function xclAz(r) {
  if ((r === 31n)) {
    return null;
  } else {
    return [r];
  }
}

/** Key of vector register n. */
/** @param {bigint} n @returns {bigint} */
function xclAvk(n) {
  return al_wrap((32n + n));
}

/** Generic 4-byte data instruction. */
/** @param {string} txt */
function xclA4(ds, ss, txt) {
  return xclIns(4n, 0n, ds, ss, null, -1n, txt);
}

/** Decode the A64 word at p (address addr) into an instruction record. */
/** @param {string} code @param {bigint} p @param {bigint} end @param {bigint} addr */
function xclA64Dec(code, p, end, addr) {
  if ((al_wrap((p + 4n)) > end)) {
    return xclBad(0n, "truncated");
  } else {
    const w = bytesU32At(code, p);
    const op0 = xclAb(w, 25n, 4n);
    if (((op0 === 8n) || (op0 === 9n))) {
      return xclA64Dpi(w);
    } else if (((op0 === 10n) || (op0 === 11n))) {
      return xclA64Br(w, addr);
    } else if (((op0 & 5n) === 4n)) {
      return xclA64Ls(w);
    } else if (((op0 & 7n) === 5n)) {
      return xclA64Dpr(w);
    } else if (((op0 & 7n) === 7n)) {
      return xclA64Simd(w);
    } else {
      return xclBad(4n, ("unknown A64 word 0x" + xclHex(w)));
    }
  }
}

/** Branches, returns and hints. */
/** @param {bigint} w @param {bigint} addr */
function xclA64Br(w, addr) {
  if ((w === 3573751839n)) {
    return xclIns(4n, 14n, null, null, null, -1n, "nop");
  } else if ((w === 3596551104n)) {
    return xclIns(4n, 6n, null, null, null, -1n, "ret");
  } else if (((w & 4227858432n) === 335544320n)) {
    return xclIns(
      4n,
      5n,
      null,
      null,
      null,
      al_wrap((addr + al_wrap((4n * xclAsx(xclAb(w, 0n, 26n), 26n))))),
      "b"
    );
  } else if (((w & 4278190096n) === 1409286144n)) {
    const cc = (w & 15n);
    const tgt = al_wrap((addr + al_wrap((4n * xclAsx(xclAb(w, 5n, 19n), 19n)))));
    if ((cc >= 14n)) {
      return xclIns(4n, 5n, null, null, null, tgt, "b.al");
    } else {
      return xclJcc(
        4n,
        tgt,
        ((cc === 3n) ? 1n : ((cc === 2n) ? 2n : ((cc === 9n) ? 3n : ((cc === 8n) ? 4n : 0n)))),
        "b.cond"
      );
    }
  } else if ((((w & 2113929216n) === 872415232n) && (!((w & 31n) === 31n)))) {
    return vecSet(
      xclIns(
        4n,
        4n,
        null,
        [(w & 31n)],
        null,
        al_wrap((addr + al_wrap((4n * xclAsx(xclAb(w, 5n, 19n), 19n))))),
        "cbz/cbnz"
      ),
      9n,
      al_wrap((al_wrap((10n + xclAb(w, 24n, 1n))) + ((xclAb(w, 31n, 1n) === 1n) ? 0n : 2n)))
    );
  } else if ((((w & 2113929216n) === 905969664n) && (!((w & 31n) === 31n)))) {
    return xclIns(
      4n,
      4n,
      null,
      [(w & 31n)],
      null,
      al_wrap((addr + al_wrap((4n * xclAsx(xclAb(w, 5n, 14n), 14n))))),
      "tbz/tbnz"
    );
  } else if (((w & 4227858432n) === 2483027968n)) {
    return xclIns(
      4n,
      18n,
      null,
      null,
      null,
      al_wrap((addr + al_wrap((4n * xclAsx(xclAb(w, 0n, 26n), 26n))))),
      "bl"
    );
  } else {
    return xclBad(4n, ("unmodeled branch/system word 0x" + xclHex(w)));
  }
}

/** Data processing (immediate): add/sub (stack and bound tracking), logical, move wide, bitfield, extract, adr. */
/** @param {bigint} w */
function xclA64Dpi(w) {
  const rd = (w & 31n);
  const rn = xclAb(w, 5n, 5n);
  const k = xclAb(w, 23n, 3n);
  const s = al_bool((xclAb(w, 29n, 1n) === 1n));
  if ((k < 2n)) {
    return xclIns(4n, 12n, xclAz(rd), null, [-2n, -1n, 0n, 0n, 0n, 1n], -1n, "adr");
  } else if ((k === 2n)) {
    const imm = al_wrap((xclAb(w, 10n, 12n) << (((xclAb(w, 22n, 1n) === 1n) ? 12n : 0n) & 63n)));
    const sub = al_bool((xclAb(w, 30n, 1n) === 1n));
    const sf = al_bool((xclAb(w, 31n, 1n) === 1n));
    const ds = (al_truthy(s) ? cons(80n, xclAz(rd)) : [rd]);
    const ins = (
      al_truthy(sf)
        ? vecSet(
          xclIns(4n, 11n, ds, [rn], null, -1n, (al_truthy(sub) ? "sub" : "add")),
          9n,
          (al_truthy(sub) ? al_wrap((0n - imm)) : imm)
        )
        : xclA4(ds, [rn], (al_truthy(sub) ? "sub" : "add"))
    );
    if ((al_truthy(s) && al_truthy(sub) && (rd === 31n) && (!(rn === 31n)) && al_truthy(sf))) {
      return vecSet(ins, 10n, [rn, -1n, imm]);
    } else {
      return ins;
    }
  } else if ((k === 4n)) {
    const opc = xclAb(w, 29n, 2n);
    if (((opc === 1n) && (rn === 31n))) {
      return xclPub(4n, [rd], -1n, "mov");
    } else if ((opc === 3n)) {
      return xclA4(cons(80n, xclAz(rd)), xclAz(rn), "ands");
    } else {
      return xclA4([rd], xclAz(rn), "logic-imm");
    }
  } else if ((k === 5n)) {
    const opc = xclAb(w, 29n, 2n);
    const hw = xclAb(w, 21n, 2n);
    const i16 = xclAb(w, 5n, 16n);
    if ((opc === 2n)) {
      return xclPub(4n, xclAz(rd), ((hw < 2n) ? al_wrap((i16 << (al_wrap((16n * hw)) & 63n))) : -1n), "movz");
    } else if ((opc === 0n)) {
      return xclPub(4n, xclAz(rd), -1n, "movn");
    } else if ((opc === 3n)) {
      return xclA4(xclAz(rd), xclAz(rd), "movk");
    } else {
      return xclBad(4n, "unallocated move wide");
    }
  } else if ((k === 3n)) {
    return xclBad(4n, "add/sub immediate with tags");
  } else if (((k === 6n) &&
    (xclAb(w, 29n, 3n) === 6n) &&
    (xclAb(w, 16n, 7n) === 64n) &&
    (xclAb(w, 10n, 6n) <= 30n))) {
    return vecSet(
      xclIns(4n, 16n, xclAz(rd), xclAz(rn), null, -1n, "ubfx lo"),
      9n,
      al_wrap((al_wrap((2n << (xclAb(w, 10n, 6n) & 63n))) - 1n))
    );
  } else if ((k === 6n)) {
    return xclA4(xclAz(rd), xavAppendFast(xclAz(rn), ((xclAb(w, 29n, 2n) === 1n) ? xclAz(rd) : null)), "bitfield");
  } else {
    return xclA4(xclAz(rd), xavAppendFast(xclAz(rn), xclAz(xclAb(w, 16n, 5n))), "extr");
  }
}

/** Data processing (register): logical / add / sub shifted, add/sub extended, adc, csel, ccmp, 1/2/3-source. */
/** @param {bigint} w */
function xclA64Dpr(w) {
  const rd = (w & 31n);
  const rn = xclAb(w, 5n, 5n);
  const rm = xclAb(w, 16n, 5n);
  const s = al_bool((xclAb(w, 29n, 1n) === 1n));
  const sh0 = al_bool((xclAb(w, 10n, 6n) === 0n));
  if (((w & 520093696n) === 167772160n)) {
    const opc = xclAb(w, 29n, 2n);
    const nb = xclAb(w, 21n, 1n);
    if (((opc === 2n) && (nb === 0n) && (rn === rm) && al_truthy(sh0) && (!(rn === 31n)))) {
      return xclPub(4n, xclAz(rd), 0n, "eor zero");
    } else if (((opc === 1n) && (nb === 0n) && (rn === 31n) && al_truthy(sh0))) {
      if ((rm === 31n)) {
        return xclPub(4n, xclAz(rd), 0n, "mov");
      } else if ((xclAb(w, 31n, 1n) === 1n)) {
        return xclIns(4n, 1n, xclAz(rd), [rm], null, -1n, "mov");
      } else {
        return xclA4(xclAz(rd), [rm], "mov");
      }
    } else if ((opc === 3n)) {
      return xclA4(cons(80n, xclAz(rd)), xavAppendFast(xclAz(rn), xclAz(rm)), "ands");
    } else if (((opc === 1n) &&
      (nb === 0n) &&
      al_truthy(sh0) &&
      (xclAb(w, 31n, 1n) === 1n) &&
      (!(rn === rm)) &&
      (!(rn === 31n)) &&
      (!(rm === 31n)))) {
      return xclVd(xclA4(xclAz(rd), [rn, rm], "orr"));
    } else {
      return xclA4(xclAz(rd), xavAppendFast(xclAz(rn), xclAz(rm)), "logic");
    }
  } else if (((w & 522190848n) === 184549376n)) {
    const sub = al_bool((xclAb(w, 30n, 1n) === 1n));
    const ds = (al_truthy(s) ? cons(80n, xclAz(rd)) : xclAz(rd));
    const ss = xavAppendFast(xclAz(rn), xclAz(rm));
    if ((al_truthy(sub) && (!al_truthy(s)) && (rn === rm) && al_truthy(sh0) && (!(rn === 31n)))) {
      return xclPub(4n, xclAz(rd), 0n, "sub zero");
    } else if (((!al_truthy(sub)) &&
      (!al_truthy(s)) &&
      al_truthy(sh0) &&
      (!(rn === 31n)) &&
      (!(rm === 31n)) &&
      (xclAb(w, 31n, 1n) === 1n))) {
      return xclIns(4n, 15n, ds, [rn, rm], null, -1n, "add");
    } else if ((al_truthy(sub) &&
      al_truthy(s) &&
      (rd === 31n) &&
      al_truthy(sh0) &&
      (!(rn === 31n)) &&
      (!(rm === 31n)) &&
      (xclAb(w, 31n, 1n) === 1n))) {
      return vecSet(xclA4([80n], ss, "cmp"), 10n, [rn, rm, 0n]);
    } else {
      return xclA4(ds, ss, (al_truthy(sub) ? "sub" : "add"));
    }
  } else if (((w & 522190848n) === 186646528n)) {
    const ds = (al_truthy(s) ? cons(80n, xclAz(rd)) : [rd]);
    if (((!al_truthy(s)) &&
      (xclAb(w, 30n, 1n) === 0n) &&
      (xclAb(w, 10n, 3n) === 0n) &&
      ((xclAb(w, 13n, 3n) & 3n) === 3n) &&
      (!(rm === 31n)) &&
      (xclAb(w, 31n, 1n) === 1n))) {
      return xclIns(4n, 15n, ds, [rn, rm], null, -1n, "add");
    } else {
      return xclA4(ds, cons(rn, xclAz(rm)), "addsub-ext");
    }
  } else if (((w & 534838272n) === 436207616n)) {
    return xclA4((al_truthy(s) ? cons(80n, xclAz(rd)) : xclAz(rd)), cons(80n, xavAppendFast(xclAz(rn), xclAz(rm))), (al_truthy(s) ? "adcs/sbcs" : "adc/sbc"));
  } else if (((w & 534773760n) === 440401920n)) {
    return xclA4([80n], cons(80n, xavAppendFast(xclAz(rn), ((xclAb(w, 11n, 1n) === 0n) ? xclAz(rm) : null))), "ccmp");
  } else if (((w & 534773760n) === 444596224n)) {
    return xclA4(xclAz(rd), cons(80n, xavAppendFast(xclAz(rn), xclAz(rm))), "csel");
  } else {
    return xclA64Dpr2(w, rd, rn, rm);
  }
}

/**
 * Data processing (register), remaining groups: 2-source (divides forbidden), 1-source (clz/cls are bit scans;
 * pointer authentication fails closed), 3-source multiplies.
 */
/** @param {bigint} w @param {bigint} rd @param {bigint} rn @param {bigint} rm */
function xclA64Dpr2(w, rd, rn, rm) {
  if (((w & 1608515584n) === 448790528n)) {
    const o = xclAb(w, 10n, 6n);
    if (((o === 2n) || (o === 3n))) {
      return xclBad(4n, ((o === 2n) ? "udiv (variable-latency divide)" : "sdiv (variable-latency divide)"));
    } else if (((o >= 8n) && (o <= 11n))) {
      if ((rm === 31n)) {
        return xclA4(xclAz(rd), xclAz(rn), "shiftv");
      } else {
        return vecSet(xclIns(4n, 17n, xclAz(rd), xavAppendFast(xclAz(rn), [rm]), null, -1n, "shiftv"), 9n, rm);
      }
    } else if (((o >= 16n) && (o <= 23n))) {
      return xclA4(xclAz(rd), xavAppendFast(xclAz(rn), xclAz(rm)), "crc32");
    } else {
      return xclBad(4n, "unmodeled 2-source");
    }
  } else if (((w & 1608515584n) === 1522532352n)) {
    const o = xclAb(w, 10n, 6n);
    if (((!(xclAb(w, 16n, 5n) === 0n)) || (xclAb(w, 29n, 1n) === 1n))) {
      return xclBad(4n, "unmodeled 1-source (pointer authentication)");
    } else if ((o <= 3n)) {
      return xclA4(xclAz(rd), xclAz(rn), "rbit/rev");
    } else if ((o <= 5n)) {
      return xclIns(4n, 13n, xclAz(rd), xclAz(rn), null, -1n, "clz/cls");
    } else {
      return xclBad(4n, "unmodeled 1-source");
    }
  } else if (((w & 4292934656n) === 2613083136n)) {
    return xclA4(xclAz(rd), xavAppendFast(xclAz(rn), xclAz(rm)), "umulh");
  } else if (((w & 520093696n) === 452984832n)) {
    return xclA4(xclAz(rd), xavAppendFast(xclAz(rn), xavAppendFast(xclAz(rm), xclAz(xclAb(w, 10n, 5n)))), "mul");
  } else {
    return xclBad(4n, ("unmodeled data-processing word 0x" + xclHex(w)));
  }
}

/**
 * Load/store record for register(s) keys with mem (vec base index disp width dir scale); stores of one register
 * keep its exact value (mov), other stores join their sources; sign-extending loads (sx) drop bounds (gen).
 */
/** @param {boolean} ld @param {string} txt @param {boolean} sx */
function xclAls(ld, keys, mem, txt, sx) {
  if ((al_truthy(ld) && al_truthy(sx))) {
    return xclIns(4n, 0n, keys, null, mem, -1n, txt);
  } else if (al_truthy(ld)) {
    return xclIns(4n, 1n, keys, null, mem, -1n, txt);
  } else if ((keys === null)) {
    return vecSet(xclIns(4n, 2n, null, null, mem, -1n, txt), 9n, 0n);
  } else if ((xavListLen(keys) === 1n)) {
    return xclIns(4n, 1n, null, keys, mem, -1n, txt);
  } else {
    return xclIns(4n, 0n, null, keys, mem, -1n, txt);
  }
}

/**
 * Memory width, load flag and sign-extend flag of a single-register load/store (size, V, opc):
 * (vec width load-p sx-p) or nil (unmodeled); ldrsb/ldrsh/ldrsw access 1 << size bytes whatever the target width.
 */
/** @param {bigint} size @param {bigint} v @param {bigint} opc */
function xclAlsWl(size, v, opc) {
  if ((v === 1n)) {
    if (((size === 0n) && (opc >= 2n))) {
      return [16n, al_bool((opc === 3n)), null];
    } else if ((opc < 2n)) {
      return [al_wrap((1n << (size & 63n))), al_bool((opc === 1n)), null];
    } else {
      return null;
    }
  } else if ((opc === 0n)) {
    return [al_wrap((1n << (size & 63n))), null, null];
  } else if ((opc === 1n)) {
    return [al_wrap((1n << (size & 63n))), true, null];
  } else if (((opc === 2n) && (size < 3n))) {
    return [al_wrap((1n << (size & 63n))), true, true];
  } else if (((opc === 3n) && (size < 2n))) {
    return [al_wrap((1n << (size & 63n))), true, true];
  } else {
    return null;
  }
}

/**
 * Loads and stores: unsigned offset, unscaled immediate and register offset single registers, and signed-offset
 * pairs; literal loads, writeback forms, exclusives and structure loads fail closed.
 */
/** @param {bigint} w */
function xclA64Ls(w) {
  const rt = (w & 31n);
  const rn = xclAb(w, 5n, 5n);
  const v = xclAb(w, 26n, 1n);
  const size = xclAb(w, 30n, 2n);
  const opc = xclAb(w, 22n, 2n);
  const key = ((v === 1n) ? xclAvk(rt) : rt);
  const keys = (((v === 0n) && (rt === 31n)) ? null : [key]);
  if ((((w & 1073740800n) === 148896768n) && ((size === 0n) || (size === 3n)))) {
    return xclIns(4n, 24n, keys, null, [rn, -1n, 0n, al_wrap((1n << (size & 63n))), 1n, 1n], -1n, "ldar");
  } else if (((w & 4294966272n) === 3361733632n)) {
    return xclIns(4n, 23n, keys, [rn], null, -1n, "ldaxr");
  } else if (((w & 4292934656n) === 3355507712n)) {
    return xclIns(4n, 23n, xclAz(xclAb(w, 16n, 5n)), cons(rn, keys), null, -1n, "stlxr");
  } else if (((w & 989855744n) === 402653184n)) {
    return xclBad(4n, "pc-relative literal load (inline data in .text)");
  } else if (((w & 989855744n) === 956301312n)) {
    const wl = xclAlsWl(size, v, opc);
    if ((wl === null)) {
      return xclBad(4n, "unmodeled load/store");
    } else {
      return xclAls(al_at(wl, 1n), keys, [
        rn,
        -1n,
        al_wrap((xclAb(w, 10n, 12n) * al_at(wl, 0n))),
        al_at(wl, 0n),
        (al_truthy(al_at(wl, 1n)) ? 1n : 2n),
        1n
      ], "ldr/str", al_at(wl, 2n));
    }
  } else if (((w & 991952896n) === 939524096n)) {
    const wl = xclAlsWl(size, v, opc);
    const m = xclAb(w, 10n, 2n);
    if (((wl === null) || (!(m === 0n)))) {
      return xclBad(4n, "unmodeled load/store (writeback or unprivileged)");
    } else {
      return xclAls(al_at(wl, 1n), keys, [rn, -1n, xclAsx(xclAb(w, 12n, 9n), 9n), al_at(wl, 0n), (al_truthy(al_at(wl, 1n)) ? 1n : 2n), 1n], "ldur/stur", al_at(wl, 2n));
    }
  } else if (((w & 991955968n) === 941623296n)) {
    const wl = xclAlsWl(size, v, opc);
    const rm = xclAb(w, 16n, 5n);
    const opt = xclAb(w, 13n, 3n);
    if (((wl === null) || (rm === 31n) || (!((opt === 2n) || (opt === 3n))))) {
      return xclBad(4n, "unmodeled register-offset load/store (only uxtw/lsl index)");
    } else {
      return xclAls(al_at(wl, 1n), keys, [
        rn,
        rm,
        0n,
        al_at(wl, 0n),
        (al_truthy(al_at(wl, 1n)) ? 1n : 2n),
        ((xclAb(w, 12n, 1n) === 1n) ? al_at(wl, 0n) : 1n)
      ], "ldr/str reg", al_at(wl, 2n));
    }
  } else if (((w & 973078528n) === 671088640n)) {
    const m = xclAb(w, 23n, 2n);
    const ld = al_bool((xclAb(w, 22n, 1n) === 1n));
    const o2 = xclAb(w, 30n, 2n);
    const wd = ((v === 1n) ? al_wrap((4n << (o2 & 63n))) : ((o2 === 2n) ? 8n : 4n));
    const rt2 = xclAb(w, 10n, 5n);
    const k2 = ((v === 1n) ? xclAvk(rt2) : rt2);
    const ks = xavAppendFast(keys, (((v === 0n) && (rt2 === 31n)) ? null : [k2]));
    if (((v === 0n) &&
      (o2 === 2n) &&
      (((m === 3n) && (!al_truthy(ld))) || ((m === 1n) && al_truthy(ld))) &&
      (rn === 31n))) {
      return vecSet(
        vecSet(
          xclIns(
            4n,
            22n,
            (al_truthy(ld) ? ks : null),
            (al_truthy(ld) ? null : ks),
            [rn, -1n, 0n, 16n, (al_truthy(ld) ? 1n : 2n), 1n],
            -1n,
            "ldp/stp-wb"
          ),
          9n,
          al_wrap((xclAsx(xclAb(w, 15n, 7n), 7n) * wd))
        ),
        10n,
        [rt, rt2]
      );
    } else if (((m === 1n) || (m === 3n) || (o2 === 3n) || ((v === 0n) && (o2 === 1n)))) {
      return xclBad(4n, "unmodeled load/store pair (writeback)");
    } else {
      return xclIns(
        4n,
        0n,
        (al_truthy(ld) ? ks : null),
        (al_truthy(ld) ? null : ks),
        [
          rn,
          -1n,
          al_wrap((xclAsx(xclAb(w, 15n, 7n), 7n) * wd)),
          al_wrap((2n * wd)),
          (al_truthy(ld) ? 1n : 2n),
          1n
        ],
        -1n,
        "ldp/stp"
      );
    }
  } else {
    return xclBad(4n, ("unmodeled load/store word 0x" + xclHex(w)));
  }
}

/** Advanced SIMD and crypto extension instructions. */
/** @param {bigint} w */
function xclA64Simd(w) {
  const rd = xclAvk((w & 31n));
  const rn = xclAvk(xclAb(w, 5n, 5n));
  const rm = xclAvk(xclAb(w, 16n, 5n));
  if ((((w & 4294904832n) === 1311246336n) && (xclAb(w, 12n, 5n) >= 4n) && (xclAb(w, 12n, 5n) <= 7n))) {
    return xclA4([rd], ((xclAb(w, 12n, 5n) < 6n) ? [rd, rn] : [rn]), "aes");
  } else if ((((w & 4292905984n) === 1577058304n) && (xclAb(w, 12n, 3n) <= 6n))) {
    return xclA4([rd], [rd, rn, rm], "sha 3-reg");
  } else if (((w & 4294966272n) === 1579681792n)) {
    return xclA4([rd], [rn], "sha1h");
  } else if ((((w & 4294966272n) === 1579685888n) || ((w & 4294966272n) === 1579689984n))) {
    return xclA4([rd], [rd, rn], "sha1su1/sha256su0");
  } else if (((w & 4292934656n) === 3462433792n)) {
    return xclA4([rd], [rn, rm], "rax1");
  } else if ((((w & 4292931584n) === 3462430720n) && (xclAb(w, 10n, 2n) <= 2n))) {
    return xclA4([rd], [rd, rn, rm], "sha512 3-reg");
  } else if (((w & 4294963200n) === 3468722176n)) {
    return xclA4([rd], [rd, rn], "sha512su0");
  } else if (((w & 4290805760n) === 3456106496n)) {
    return xclA4([rd], [rn, rm, xclAvk(xclAb(w, 10n, 5n))], "eor3/bcax");
  } else if (((w & 4292870144n) === 3464495104n)) {
    return xclA4([rd], [rn, rm], "xar");
  } else if (((w & 2669675520n) === 236979200n)) {
    return xclA643same(w, rd, rn, rm);
  } else if (((w & 2669677568n) === 236978176n)) {
    const o = xclAb(w, 12n, 4n);
    return xclA4([rd], (
      (al_truthy(member(o, [5n, 8n, 9n, 10n, 11n])) ||
        (al_truthy(member(o, [4n, 6n])) && (xclAb(w, 30n, 1n) === 1n)))
        ? [rd, rn, rm]
        : [rn, rm]
    ), "simd 3-diff");
  } else if ((((w & 2671643648n) === 236980224n) &&
    (xclAb(w, 12n, 5n) === 31n) &&
    (xclAb(w, 29n, 1n) === 1n) &&
    (xclAb(w, 22n, 2n) >= 2n))) {
    return xclBad(4n, "fsqrt (variable latency)");
  } else if (((w & 2671643648n) === 236980224n)) {
    const o = xclAb(w, 12n, 5n);
    return xclA4([rd], (
      ((o === 3n) ||
        (o === 6n) ||
        (al_truthy(member(o, [18n, 20n, 22n])) && (xclAb(w, 30n, 1n) === 1n)))
        ? [rd, rn]
        : [rn]
    ), "simd 2-misc");
  } else if (((w & 2671643648n) === 238028800n)) {
    return xclA4([rd], [rn], "simd across");
  } else if (((w & 2682291200n) === 234882048n)) {
    return xclA64Copy(w, rd, rn);
  } else if (((w & 3219162112n) === 771751936n)) {
    return xclA4([rd], [rn, rm], "ext");
  } else if (((w & 3206581248n) === 234883072n)) {
    return xclA4([rd], [rn, rm], "zip/uzp/trn");
  } else if (((w & 3206585344n) === 234881024n)) {
    return xclA4([rd], cons(
      rm,
      xavAppendFast(
        ((xclAb(w, 12n, 1n) === 1n) ? [rd] : null),
        xclMapl(
          ((i) => {
            return xclAvk((al_wrap((xclAb(w, 5n, 5n) + i)) & 31n));
          }),
          xclRange(0n, al_wrap((1n + xclAb(w, 13n, 2n))), null)
        )
      )
    ), "tbl/tbx");
  } else if ((((w & 2675966976n) === 251659264n) && (xclAb(w, 19n, 4n) === 0n))) {
    return xclA64Modimm(w, rd);
  } else if (((w & 2675966976n) === 251659264n)) {
    const o = xclAb(w, 11n, 5n);
    const u = xclAb(w, 29n, 1n);
    const q = xclAb(w, 30n, 1n);
    return xclA4([rd], (
      (al_truthy(member(o, [2n, 6n, 8n])) ||
        ((o === 10n) && (u === 1n)) ||
        ((o >= 16n) && (o <= 19n) && (q === 1n)))
        ? [rd, rn]
        : [rn]
    ), "simd shift-imm");
  } else {
    return xclBad(4n, ("unmodeled SIMD/FP word 0x" + xclHex(w)));
  }
}

/**
 * Advanced SIMD three-same: eor v, v (same register) is a zero idiom, orr v, v a move; bsl/bit/bif, mla/mls,
 * saba/uaba, fmla/fmls, fmlal/fmlsl (opcode 29, U = 0) and fmlal2/fmlsl2 also read the destination.
 */
/** @param {bigint} w @param {bigint} rd @param {bigint} rn @param {bigint} rm */
function xclA643same(w, rd, rn, rm) {
  const o = xclAb(w, 11n, 5n);
  const u = xclAb(w, 29n, 1n);
  const sz = xclAb(w, 22n, 2n);
  if (((o === 31n) && (u === 1n) && (sz < 2n))) {
    return xclBad(4n, "fdiv (variable-latency divide)");
  } else if (((o === 3n) && (u === 1n) && (sz === 0n) && (rn === rm))) {
    return xclPub(4n, [rd], 0n, "eor zero");
  } else if (((o === 3n) && (u === 0n) && (sz === 2n) && (rn === rm))) {
    return xclIns(4n, 1n, [rd], [rn], null, -1n, "mov");
  } else if ((((o === 3n) && (u === 1n) && (sz > 0n)) ||
    (o === 15n) ||
    (o === 18n) ||
    (o === 25n) ||
    ((o === 29n) && (u === 0n)))) {
    return xclA4([rd], [rd, rn, rm], "simd 3-same acc");
  } else {
    return xclA4([rd], [rn, rm], "simd 3-same");
  }
}

/** Advanced SIMD copy: dup (element / general), ins (general / element), smov, umov. */
/** @param {bigint} w @param {bigint} rd @param {bigint} rn */
function xclA64Copy(w, rd, rn) {
  const op = xclAb(w, 29n, 1n);
  const i4 = xclAb(w, 11n, 4n);
  const gd = (w & 31n);
  const gn = xclAb(w, 5n, 5n);
  if ((op === 1n)) {
    if ((xclAb(w, 30n, 1n) === 1n)) {
      return xclA4([rd], [rd, rn], "ins element");
    } else {
      return xclBad(4n, "unallocated copy");
    }
  } else if ((i4 === 0n)) {
    return xclA4([rd], [rn], "dup element");
  } else if ((i4 === 1n)) {
    return xclA4([rd], xclAz(gn), "dup general");
  } else if ((i4 === 3n)) {
    return xclA4([rd], cons(rd, xclAz(gn)), "ins general");
  } else if (((i4 === 5n) || (i4 === 7n))) {
    return xclA4(xclAz(gd), [rn], "umov/smov");
  } else {
    return xclBad(4n, "unmodeled SIMD copy");
  }
}

/**
 * Advanced SIMD modified immediate: orr/bic immediate read the destination; movi/mvni/fmov write a public constant
 * (zero when every immediate bit is clear and the form is movi).
 */
/** @param {bigint} w @param {bigint} rd */
function xclA64Modimm(w, rd) {
  const op = xclAb(w, 29n, 1n);
  const cm = xclAb(w, 12n, 4n);
  const imm = (al_wrap((xclAb(w, 16n, 3n) << 5n)) | xclAb(w, 5n, 5n));
  if ((((cm & 1n) === 1n) && (cm < 12n))) {
    return xclA4([rd], [rd], "orr/bic imm");
  } else {
    return xclPub(4n, [rd], (((imm === 0n) && ((op === 0n) || (cm === 14n))) ? 0n : -1n), "movi");
  }
}

/**
 * Synthetic machine-code units (arch hex expect-pass needle): secret branches, secret addresses, divides, missing
 * register / stack zeroization, unknown opcodes, calls, literal pools, partial-width writes, verdict loops and their
 * zeroized or public twins (an optional fifth element names the leaf policy).
 */
function xclUnitCases() {
  return [
    ["x86-64", "488b07 4885c0 7400 c3", null, "conditional branch on secret data"],
    ["x86-64", "488b07 488b1c06 c3", null, "secret-indexed memory access"],
    ["x86-64", "48f7f9 c3", null, "variable-latency divide"],
    ["x86-64", "f30f6f07 c3", null, "secret left in xmm0"],
    ["x86-64", "4883ec10 f30f6f07 f30f7f0424 660fefc0 4883c410 c3", null, "stack cells hold secret"],
    ["x86-64", "4883ec10 f30f6f07 f30f7f0424 660fefc0 f30f7f0424 4883c410 c3", true, ""],
    ["x86-64", "c5fe6f07 660fefc0 c3", null, "ymm0.hi"],
    ["x86-64", "c5fe6f07 c5f877 660fefc0 c3", true, ""],
    ["x86-64", "0f0b c3", null, "unknown opcode"],
    ["x86-64", "488b07 b005 4885c0 7400 c3", null, "conditional branch on secret data"],
    ["x86-64", "c3 0000", null, "possible inline data"],
    ["aarch64", "010040f9 410000b4 c0035fd6 c0035fd6", null, "conditional branch on secret data"],
    ["aarch64", "010040f9 626861f8 c0035fd6", null, "secret-indexed memory access"],
    ["aarch64", "2008c29a c0035fd6", null, "variable-latency divide"],
    ["aarch64", "0000c03d c0035fd6", null, "secret left in v0"],
    [
      "aarch64",
      "ff4300d1 0000c03d e003803d 00e4006f ff430091 c0035fd6",
      null,
      "stack cells hold secret"
    ],
    ["aarch64", "ff4300d1 0000c03d e003803d 00e4006f e003803d ff430091 c0035fd6", true, ""],
    ["aarch64", "41000058 c0035fd6", null, "literal load"],
    ["x86-64", "488b07 30c0 4885c0 7400 c3", null, "conditional branch on secret data"],
    ["x86-64", "488b07 30e4 4885c0 7400 c3", null, "conditional branch on secret data"],
    ["x86-64", "488b07 6631c0 4885c0 7400 c3", null, "conditional branch on secret data"],
    ["x86-64", "488b07 28c0 4885c0 7400 c3", null, "conditional branch on secret data"],
    ["x86-64", "488b07 31c0 4885c0 7400 c3", true, ""],
    [
      "x86-64",
      "4881ec00010000 31c9 6681c18000 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4881c400010000 c3",
      null,
      "unbounded offset"
    ],
    ["x86-64", "488b07 660fb6c1 4885c0 7400 c3", null, "conditional branch on secret data"],
    ["x86-64", "488b07 668d4101 4885c0 7400 c3", null, "conditional branch on secret data"],
    [
      "x86-64",
      "4883ec10 48896740 488b4740 488b7708 f30f6f06 f30f7f00 660fefc0 4883c410 c3",
      null,
      "stack pointer stored outside",
      "rt_aead_aes128_gcm_hw"
    ],
    [
      "x86-64",
      "4883ec20 c7042405000000 c744240405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
      null,
      "unbounded offset"
    ],
    [
      "x86-64",
      "4883ec20 48c7042405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
      true,
      ""
    ],
    [
      "x86-64",
      "488b7708 488b5710 31c9 4531c9 0fb6040e 440fb6040a 4431c0 4c09c8 750d 4883c101 4883f910 72e5 31c0 c3 b801000000 c3",
      null,
      "verdict branch inside a loop",
      "rt_aead_aes128_gcm_hw"
    ],
    ["x86-64", "488b7708 488b06 488b4e08 4809c8 7400 c3", true, "", "rt_aead_aes128_gcm_hw"],
    ["x86-64", "488b442408 4885c0 7400 c3", null, "stack load above the entry stack pointer"],
    ["x86-64", "488b4424c0 4885c0 7400 c3", null, "conditional branch on secret data"],
    [
      "aarch64",
      "ff4300d1 e10340f9 610000b4 ff430091 c0035fd6 ff430091 c0035fd6",
      null,
      "conditional branch on secret data"
    ],
    [
      "x86-64",
      "488b7708 488b06 488b4e08 08c8 7a00 c3",
      null,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ],
    [
      "x86-64",
      "488b7708 488b06 488b4e08 09c8 7800 c3",
      null,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ],
    [
      "x86-64",
      "4883ec10 4885ff 740a 48c7042400000000 eb02 eb00 488b0424 4885c0 7400 4883c410 c3",
      null,
      "conditional branch on secret data"
    ],
    [
      "x86-64",
      "4883ec10 4885ff 7408 48c7042400000000 488b0424 4885c0 7400 4883c410 c3",
      null,
      "conditional branch on secret data"
    ],
    [
      "x86-64",
      "4883ec10 4885ff 7416 48c7042400000000 488b0424 4885c0 7400 4883c410 c3 48c7042401000000 ebe8",
      true,
      ""
    ],
    [
      "aarch64",
      "ff4300d1 610000b4 ff0300f9 02000014 01000014 e20340f9 220000b4 ff430091 c0035fd6",
      null,
      "conditional branch on secret data"
    ],
    [
      "x86-64",
      "4883ec10 4885ff 740d f30f6f07 f30f7f0424 660fefc0 eb00 4883c410 c3",
      null,
      "stack cells hold secret"
    ],
    [
      "aarch64",
      "010440f9 020840f9 030080d2 24686338 45686338 8400054a 840007aa a40000b5 63040091 7f4000f1 23ffff54 c0035fd6 c0035fd6",
      null,
      "verdict branch inside a loop",
      "rt_aead_aes128_gcm_hw"
    ],
    [
      "aarch64",
      "010440f9 240040f9 250440f9 840005aa 240000b4 c0035fd6",
      true,
      "",
      "rt_aead_aes128_gcm_hw"
    ],
    [
      "aarch64",
      "010440f9 240040f9 250440f9 8400052a 240000b4 c0035fd6",
      null,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ],
    [
      "aarch64",
      "010440f9 240040f9 250440f9 84fc45aa 240000b4 c0035fd6",
      null,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ],
    [
      "aarch64",
      "010440f9 240040f9 250440f9 840005aa 24000034 c0035fd6",
      null,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ],
    [
      "aarch64",
      "010440f9 240040f9 250440f9 840005aa 24000036 c0035fd6",
      null,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ],
    [
      "aarch64",
      "010440f9 240040f9 250440f9 400000b4 840005aa 240000b4 c0035fd6",
      null,
      "conditional branch on secret data",
      "rt_aead_aes128_gcm_hw"
    ],
    ["aarch64", "0000c03d 2028a14e c0035fd6", null, "secret left in v0"],
    ["aarch64", "0000c03d 2040a14e c0035fd6", null, "secret left in v0"],
    ["aarch64", "0000c03d 038c65ce 00e4006f c0035fd6", null, "secret left in v3"],
    ["aarch64", "0000c03d 038c65ce 00e4006f 03e4006f c0035fd6", true, ""],
    ["aarch64", "0000c03d 808c65ce c0035fd6", true, ""],
    ["aarch64", "ff831ff8 c0035fd6", null, "outside the allocated frame"],
    ["aarch64", "e10340f9 c0035fd6", null, "outside the allocated frame"],
    ["aarch64", "ff4308d1 212040d3 e06ba13c 00e4006f ff430891 c0035fd6", true, ""],
    [
      "aarch64",
      "010040f9 212040d3 410000b4 c0035fd6 c0035fd6",
      null,
      "conditional branch on secret data"
    ],
    ["aarch64", "0b0040f9 610140b9 c0035fd6", null, "secret left in x1", "rt_aead_aes128_ecb_hw"],
    ["aarch64", "0b0040f9 610140b9 010080d2 c0035fd6", true, "", "rt_aead_aes128_ecb_hw"],
    [
      "aarch64",
      "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa 280000b4 c0035fd6",
      true,
      "",
      "rt_aead_chacha20_avx2"
    ],
    [
      "aarch64",
      "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 1f2003d5 080109aa 280000b4 c0035fd6",
      null,
      "conditional branch on secret data",
      "rt_aead_chacha20_avx2"
    ],
    [
      "aarch64",
      "ff8300d1 0000c03d e003803d e10b8039 00e4006f e003803d ff830091 410000b4 c0035fd6 c0035fd6",
      null,
      "conditional branch on secret data"
    ],
    [
      "aarch64",
      "ff0304d1 021080d2 e20300f9 e1038039 0000c03d e06ba13c 00e4006f e003803d e007803d e00b803d e00f803d e013803d e017803d e01b803d e01f803d e023803d ff030491 c0035fd6",
      null,
      "unbounded offset"
    ],
    [
      "aarch64",
      "ff4300d1 0000c03d e003803d 00e4006f e003803d e10b8039 ff430091 410000b4 c0035fd6 c0035fd6",
      true,
      ""
    ],
    [
      "x86-64",
      "4883ec20 48c744240200001000 8b4c2404 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
      null,
      "unbounded offset"
    ],
    [
      "x86-64",
      "4883ec20 488b4f08 31c0 4889f7 aa f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
      null,
      "stos without rep",
      "rt_aead_aes128_gcm_hw"
    ],
    ["x86-64", "488b07 6651 6658 4885c0 7400 c3", null, "16-bit push"],
    ["x86-64", "488b07 51 6658 4885c0 7400 c3", null, "16-bit pop"],
    ["x86-64", "488b07 50 5c c3", null, "unbalanced stack pointer"],
    ["x86-64", "62e1fe486f07 c5f877 c3", null, "secret left in xmm16"],
    ["x86-64", "62e1fe486f07 62a17d40efc0 c3", true, ""],
    ["x86-64", "62e1fe496f07 c3", null, "unmodeled EVEX"],
    [
      "x86-64",
      "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 4881c480000000 c3",
      null,
      "stack cells hold secret"
    ],
    [
      "x86-64",
      "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 62f1fe487f842440000000 4881c480000000 c3",
      true,
      ""
    ],
    ["aarch64", "010040f9 20005fd6", null, "unmodeled branch"],
    ["aarch64", "1e0040f9 c0035fd6", null, "secret link register x30"],
    [
      "x86-64",
      "4883ec10 f30f6f07 f30f7f0424 660fefc0 89e0 f30f7f00 4883c410 c3",
      null,
      "missing zeroization"
    ],
    [
      "aarch64",
      "ff4300d1 0000c03d e003803d 00e4006f e1030011 2000803d ff430091 c0035fd6",
      null,
      "missing zeroization"
    ],
    [
      "x86-64",
      "4883ec20 4889642410 4889642418 488b442414 f30f6f07 f30f7f0424 660fefc0 f30f7f00 4883c420 c3",
      null,
      "missing zeroization"
    ],
    [
      "aarch64",
      "ff8300d1 e1030091 e10b00f9 e2434039 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
      null,
      "missing zeroization"
    ],
    [
      "aarch64",
      "ff8300d1 e1030091 e17f01a9 e20f40f9 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
      null,
      "missing zeroization"
    ],
    ["aarch64", "200040f9 4000c1da 400000b4 c0035fd6 c0035fd6", null, "pointer authentication"],
    ["aarch64", "200040f9 4010c1da 400000b4 c0035fd6 c0035fd6", null, "pointer authentication"],
    ["aarch64", "0000c03d 01e4006f 2068204e 01e4006f c0035fd6", null, "secret left in v0"],
    ["aarch64", "0000c03d 01e4006f 2068204e 00e4006f 01e4006f c0035fd6", true, ""],
    [
      "aarch64",
      "0000c03d 01e4006f 02e4006f 20ec220e 01e4006f 02e4006f c0035fd6",
      null,
      "secret left in v0"
    ],
    [
      "aarch64",
      "0000c03d 01e4006f 02e4006f 20eca20e 01e4006f 02e4006f c0035fd6",
      null,
      "secret left in v0"
    ],
    ["x86-64", "488b07 31c9 660f8500000000 c3", null, "operand-size prefixed"],
    ["x86-64", "66eb00 c3", null, "operand-size prefixed"],
    ["x86-64", "66c3", null, "operand-size prefixed"],
    ["x86-64", "f3c3", true, ""],
    ["x86-64", "31c9 480f8500000000 c3", true, ""],
    ["x86-64", "488b0f 48d3e0 c3", null, "secret variable shift count"],
    ["x86-64", "b903000000 488b07 48d3e0 c3", true, ""],
    ["aarch64", "020040f9 2020c29a c0035fd6", null, "secret variable shift count"],
    ["aarch64", "010040f9 620080d2 2020c29a c0035fd6", true, ""]
  ];
}

/** True when some message of errs contains needle. */
/** @param {string} needle @returns {boolean} */
function xclErrsHas(errs, needle) {
  if ((errs === null)) {
    return null;
  } else if ((stringFind(head(errs), needle, 0n) >= 0n)) {
    return true;
  } else {
    return xclErrsHas(tail(errs), needle);
  }
}

/** Run the units: (pair ok-p "<passed>/<total>" or the failing unit). */
/** @param {bigint} n */
function xclSelftestLoop(cases, n) {
  if ((cases === null)) {
    return cons(true, (al_str(n) + "/" + al_str(n)));
  } else {
    const c = head(cases);
    const code = xclUnhex(nth(1n, c), 0n, null);
    const pol = ((xavListLen(c) > 4n) ? xclPolicy(nth(0n, c), nth(4n, c)) : [2n, 0n]);
    const r = xclAudit(code, 0n, al_len(code), 4194304n, nth(0n, c), "unit", pol);
    const ok = (
      al_truthy(nth(2n, c))
        ? al_at(r, 0n)
        : ((!(al_truthy(al_at(r, 0n)))) ? xclErrsHas(al_at(r, 1n), nth(3n, c)) : null)
    );
    if (al_truthy(ok)) {
      return xclSelftestLoop(tail(cases), al_wrap((n + 1n)));
    } else {
      return cons(null, (nth(0n, c) + " " + nth(1n, c)));
    }
  }
}

/** Leaf auditor and CT jump-table overflow regression self-test entry used by `alien-ir-verify --self-test`. */
function xclSelftest() {
  const jtblOk = (
    al_equal(xcbDigits("1152921504606846975", 0n, 0n), 1152921504606846975n) &&
    (
      al_bool((xcbDigits("1152921504606846976", 0n, 0n) === null)) &&
      (
        al_bool((xcbDigits("2305843009213693953", 0n, 0n) === null)) &&
        al_eq(xcbJtblIdxs(mapPut(mapPut(new Map(), "lmap", mapPut(new Map(), 1n, 10n)), "jtbls", [cons("t", ["2305843009213693953"])])), sym("bad"))
      )
    )
  );
  if ((!al_truthy(jtblOk))) {
    return cons(null, "xcb-digits 61-bit overflow wraparound regression");
  } else if ((!al_truthy(xcbCoordSelftestOkP()))) {
    return cons(null, "xcb 61-bit checked stack-coordinate regression");
  } else {
    return xclSelftestLoop(xclUnitCases(), 0n);
  }
}

