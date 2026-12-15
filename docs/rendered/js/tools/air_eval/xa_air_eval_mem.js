// [Alien pure view (js) | 191 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Initial virtual heap bump pointer (0x10000000) above the raw data segment. */
/** @returns {bigint} */
function xaireHpInit() {
  return 268435456n;
}

/** Initializes the simulated Thread Context map with nursery bounds, caps-mask, and virtual stack pointer. */
/** @returns {XaaeMemMap} */
function xaireTcInit() {
  const tc = new Map();
  const tc_2 = mapPut(tc, 0n, 0n);
  const tc_3 = mapPut(tc_2, 16n, 268435456n);
  const tc_4 = mapPut(tc_3, 24n, 268500992n);
  const tc_5 = mapPut(tc_4, 32n, 65536n);
  const tc_6 = mapPut(tc_5, 200n, 0n);
  const tc_7 = mapPut(tc_6, 208n, 0n);
  const tc_8 = mapPut(tc_7, 216n, 0n);
  const tc_9 = mapPut(tc_8, 496n, 1023n);
  const tc_10 = mapPut(tc_9, 65496n, 0n);
  const tc_11 = mapPut(tc_10, -1n, 268500992n);
  const tc_12 = mapPut(tc_11, -2n, 536870912n);
  return tc_12;
}

/** Encodes a runtime value into its 64-bit tagged Alien machine word representation (nil=7, t=19, fixnum<<3, href|tag). */
function xaireValToWord64(v) {
  if (al_truthy(xaireTagHeadP(v, sym("xaire-href")))) {
    return xaireUwrap((nth(1n, v) + nth(2n, v)), 64n);
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-ptr")))) {
    return nth(1n, v);
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-i64")))) {
    return xaireUwrap(nth(1n, v), 64n);
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-f64")))) {
    return xaireF64ToBits(nth(1n, v));
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-b1")))) {
    if (al_truthy(nth(1n, v))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if ((v === null)) {
    return 7n;
  } else if (al_eq(v, true)) {
    return 19n;
  } else if (al_truthy(xaireFixnumP(v))) {
    return xaireUwrap((v * 8n), 64n);
  } else if (f64p(v)) {
    return xaireF64ToBits(v);
  } else {
    return 0n;
  }
}

/** Decodes a 64-bit tagged Alien machine word back into nil, t, a signed fixnum, or a tagged heap href. */
function xaireWord64ToVal(u64) {
  const tg = al_mod(u64, 8n);
  if ((u64 === 7n)) {
    return null;
  } else if ((u64 === 19n)) {
    return true;
  } else if ((tg === 0n)) {
    return al_div(xaireI64Wrap(u64), 8n);
  } else {
    return xaireMkHref((u64 - tg), tg);
  }
}

/**
 * Decode as a signed word, then arithmetically shift past the three tag bits.
 * This also discards nonzero tag bits on inputs that were not already aligned.
 */
function xaireFixWordToVal(w) {
  const n = xaireI64Wrap(w);
  if (al_truthy(xaireFixnumP(n))) {
    return (n >> 3n);
  } else {
    return al_div(n, 8n);
  }
}

/** Extracts a 64-bit unsigned integer from a virtual-memory word cell (wraw, wval, or bare int). */
function xaireWordAsU64(w) {
  if ((w === null)) {
    return 0n;
  } else if (al_truthy(xaireTagHeadP(w, sym("wraw")))) {
    return nth(1n, w);
  } else if (al_truthy(xaireTagHeadP(w, sym("wval")))) {
    return xaireValToWord64(nth(1n, w));
  } else if (numberp(w)) {
    return xaireUwrap(w, 64n);
  } else {
    return 0n;
  }
}

/** Extracts a boxed runtime value from a virtual-memory word cell, preserving host objects stored as wval. */
function xaireWordAsVal(w) {
  if ((w === null)) {
    return null;
  } else if (al_truthy(xaireTagHeadP(w, sym("wval")))) {
    return nth(1n, w);
  } else if (al_truthy(xaireTagHeadP(w, sym("wraw")))) {
    return xaireWord64ToVal(nth(1n, w));
  } else if (numberp(w)) {
    return xaireWord64ToVal(xaireUwrap(w, 64n));
  } else {
    return w;
  }
}

/** Reads a single byte from an arbitrary byte address inside the 8-byte-aligned word memory map. */
/** @param {XaaeMemMap} mem @param {unknown} addr @returns {bigint} */
function xaireReadByte(mem, addr) {
  const off = al_mod(addr, 8n);
  const waddr = (addr - off);
  const u = xaireWordAsU64((mem.get(waddr) ?? null));
  return al_mod(al_div(u, xairePow2((off * 8n))), 256n);
}

/** Updates a single byte inside an 8-byte word cell, converting the touched word into raw wraw bits. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {unknown} b @returns {XaaeMemMap} */
function xaireWriteByte(mem, addr, b) {
  const off = al_mod(addr, 8n);
  const waddr = (addr - off);
  const u = xaireWordAsU64((mem.get(waddr) ?? null));
  const sh = xairePow2((off * 8n));
  const oldb = al_mod(al_div(u, sh), 256n);
  const nu = ((u - (oldb * sh)) + (al_mod(b, 256n) * sh));
  return mapPut(mem, waddr, [sym("wraw"), nu]);
}

/** Tail-recursively reads n little-endian bytes from virtual memory into an unsigned integer. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {bigint} i @param {bigint} n @param {unknown} acc */
function xaireReadBytesLeLoop(mem, addr, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const b = xaireReadByte(mem, (addr + i));
    return xaireReadBytesLeLoop(mem, addr, al_wrap((i + 1n)), n, (acc + (b * xairePow2((i * 8n)))));
  }
}

/** Tail-recursively writes the low n little-endian bytes of an unsigned integer into virtual memory. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {unknown} u @param {bigint} i @param {bigint} n @returns {XaaeMemMap} */
function xaireWriteBytesLeLoop(mem, addr, u, i, n) {
  if ((i >= n)) {
    return mem;
  } else {
    return xaireWriteBytesLeLoop(xaireWriteByte(mem, (addr + i), al_mod(u, 256n)), addr, al_div(u, 256n), al_wrap((i + 1n)), n);
  }
}

/** Loads a typed AIR value (val, ptr, f64, f32, b1, i64..i8) from virtual memory, preserving wval on aligned val loads. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {unknown} ty */
function xaireMemLoad(mem, addr, ty) {
  if ((al_equal(ty, "val") && (al_mod(addr, 8n) === 0n))) {
    return xaireWordAsVal((mem.get(addr) ?? null));
  } else if (al_equal(ty, "val")) {
    return xaireWord64ToVal(xaireReadBytesLeLoop(mem, addr, 0n, 8n, 0n));
  } else if (al_equal(ty, "ptr")) {
    const u = (
      (al_mod(addr, 8n) === 0n)
        ? xaireWordAsU64((mem.get(addr) ?? null))
        : xaireReadBytesLeLoop(mem, addr, 0n, 8n, 0n)
    );
    return xaireMkPtr(u);
  } else if (al_equal(ty, "f64")) {
    const u = (
      (al_mod(addr, 8n) === 0n)
        ? xaireWordAsU64((mem.get(addr) ?? null))
        : xaireReadBytesLeLoop(mem, addr, 0n, 8n, 0n)
    );
    return xaireMkF64(xaireBitsToF64(u));
  } else if (al_equal(ty, "f32")) {
    const u = xaireReadBytesLeLoop(mem, addr, 0n, 4n, 0n);
    return xaireMkF64(xaireBits32ToF64(u));
  } else if (al_equal(ty, "b1")) {
    const b = xaireReadByte(mem, addr);
    return xaireMkB1(al_bool((!(b === 0n))));
  } else if (al_equal(ty, "i64")) {
    const u = (
      (al_mod(addr, 8n) === 0n)
        ? xaireWordAsU64((mem.get(addr) ?? null))
        : xaireReadBytesLeLoop(mem, addr, 0n, 8n, 0n)
    );
    return xaireMkI64(u);
  } else if ((al_equal(ty, "i32") || al_equal(ty, "i16") || al_equal(ty, "i8"))) {
    const w = xaireTypeBits(ty);
    const nb = al_div(w, 8n);
    const u = xaireReadBytesLeLoop(mem, addr, 0n, nb, 0n);
    return xaireMkIntTyped(u, ty);
  } else {
    return xaireMkI64(xaireReadBytesLeLoop(mem, addr, 0n, 8n, 0n));
  }
}

/** Stores a typed AIR value into virtual memory, using wval for aligned val stores and little-endian bytes otherwise. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {unknown} ty @param {unknown} v @returns {XaaeMemMap} */
function xaireMemStore(mem, addr, ty, v) {
  if ((al_equal(ty, "val") && (al_mod(addr, 8n) === 0n))) {
    return mapPut(mem, addr, [sym("wval"), v]);
  } else if (al_equal(ty, "val")) {
    return xaireWriteBytesLeLoop(mem, addr, xaireValToWord64(v), 0n, 8n);
  } else if (al_equal(ty, "ptr")) {
    const u = xaireUwrap(xaireUnwrapInt(v), 64n);
    if ((al_mod(addr, 8n) === 0n)) {
      return mapPut(mem, addr, [sym("wraw"), u]);
    } else {
      return xaireWriteBytesLeLoop(mem, addr, u, 0n, 8n);
    }
  } else if (al_equal(ty, "f64")) {
    const u = xaireF64ToBits(xaireUnwrapF64(v));
    if ((al_mod(addr, 8n) === 0n)) {
      return mapPut(mem, addr, [sym("wraw"), u]);
    } else {
      return xaireWriteBytesLeLoop(mem, addr, u, 0n, 8n);
    }
  } else if (al_equal(ty, "f32")) {
    const u = xaireF64ToBits32(xaireUnwrapF64(v));
    return xaireWriteBytesLeLoop(mem, addr, u, 0n, 4n);
  } else if (al_equal(ty, "b1")) {
    return xaireWriteByte(mem, addr, (al_truthy(xaireB1TrueP(v)) ? 1n : 0n));
  } else if (al_equal(ty, "i64")) {
    const u = xaireUwrap(xaireUnwrapInt(v), 64n);
    if ((al_mod(addr, 8n) === 0n)) {
      return mapPut(mem, addr, [sym("wraw"), u]);
    } else {
      return xaireWriteBytesLeLoop(mem, addr, u, 0n, 8n);
    }
  } else if ((al_equal(ty, "i32") || al_equal(ty, "i16") || al_equal(ty, "i8"))) {
    const w = xaireTypeBits(ty);
    const nb = al_div(w, 8n);
    const u = xaireUwrap(xaireUnwrapInt(v), w);
    return xaireWriteBytesLeLoop(mem, addr, u, 0n, nb);
  } else {
    return xaireWriteBytesLeLoop(mem, addr, xaireUwrap(xaireUnwrapInt(v), 64n), 0n, 8n);
  }
}

/** Validates that the stored value matches the float or integer/pointer memory type before calling xaire-mem-store. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {unknown} ty @param {unknown} v @param {string} op */
function xaireMemStoreSafe(mem, addr, ty, v, op) {
  if ((al_equal(ty, "f64") || al_equal(ty, "f32"))) {
    const fv = xaireUnwrapF64(v);
    if (f64p(fv)) {
      return [true, xaireMemStore(mem, addr, ty, v)];
    } else {
      return [null, [sym("trap"), "type", (op + ": expected f64 for " + (ty + " store"))]];
    }
  } else if ((al_equal(ty, "ptr") ||
    al_equal(ty, "i64") ||
    al_equal(ty, "i32") ||
    al_equal(ty, "i16") ||
    al_equal(ty, "i8"))) {
    const iv = xaireUnwrapInt(v);
    if (numberp(iv)) {
      return [true, xaireMemStore(mem, addr, ty, v)];
    } else {
      return [null, [sym("trap"), "type", (op + ": expected int/ptr for " + (ty + " store"))]];
    }
  } else {
    return [true, xaireMemStore(mem, addr, ty, v)];
  }
}

/** Checks whether the 8-byte word containing an address belongs to a dead arena generation, trapping on UAF. */
/** @param {unknown} addr @param {XaaeGenSet} deadGens @param {XaaeIntMap} allocGens */
function xaireCheckAddrLive(addr, deadGens, allocGens) {
  const aligned = (addr - al_mod(addr, 8n));
  const agen = (allocGens.get(aligned) ?? null);
  if ((numberp(agen) && deadGens.has(agen))) {
    return [null, [sym("trap"), "arena-use-after-free", ("access to dead arena address 0x" + xaireToHex(addr))]];
  } else {
    return [true, addr];
  }
}

/** Extracts an effective base address from a ptr, tag-folded href (base + tag), or int and verifies arena liveness. */
/** @param {unknown} base @param {XaaeGenSet} deadGens @param {XaaeIntMap} allocGens */
function xaireBaseAddr(base, deadGens, allocGens) {
  const [ok, dv] = xaireDeref(base, deadGens);
  if ((ok === null)) {
    return [null, dv];
  } else {
    const addr = (al_truthy(xaireTagHeadP(dv, sym("xaire-ptr"))) ? nth(1n, dv) : (al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) ? (nth(1n, dv) + nth(2n, dv)) : (numberp(dv) ? dv : null)));
    if ((addr === null)) {
      return [null, [sym("trap"), "type", ("expected ptr/val address, got " + xaireFormatVal(base))]];
    } else {
      return xaireCheckAddrLive(addr, deadGens, allocGens);
    }
  }
}

/** Forward word-granularity copy loop preserving wval boxed entries when src, dst, and length are 8-byte aligned. */
/** @param {XaaeMemMap} mem @param {unknown} dst @param {unknown} src @param {unknown} i @param {unknown} n @returns {XaaeMemMap} */
function xaireMemcpyWordsLoop(mem, dst, src, i, n) {
  if ((i >= n)) {
    return mem;
  } else {
    const w = (mem.get((src + i)) ?? null);
    const nm = ((w === null) ? mapDel(mem, (dst + i)) : mapPut(mem, (dst + i), w));
    return xaireMemcpyWordsLoop(nm, dst, src, (i + 8n), n);
  }
}

/** Zero-initializes 8-byte words across an allocated stack buffer for l.alloca. */
/** @param {XaaeMemMap} mem @param {unknown} base @param {bigint} off @param {bigint} limit @returns {XaaeMemMap} */
function xaireZeroMemLoop(mem, base, off, limit) {
  if ((off >= limit)) {
    return mem;
  } else {
    return xaireZeroMemLoop(mapPut(mem, (base + off), [sym("wraw"), 0n]), base, (off + 8n), limit);
  }
}

/** Backward word-granularity copy loop preserving wval entries for overlapping aligned regions. */
/** @param {XaaeMemMap} mem @param {unknown} dst @param {unknown} src @param {unknown} i @returns {XaaeMemMap} */
function xaireMemcpyWordsRevLoop(mem, dst, src, i) {
  if ((i < 0n)) {
    return mem;
  } else {
    const w = (mem.get((src + i)) ?? null);
    const nm = ((w === null) ? mapDel(mem, (dst + i)) : mapPut(mem, (dst + i), w));
    return xaireMemcpyWordsRevLoop(nm, dst, src, (i - 8n));
  }
}

/** Forward byte-by-byte memory copy loop for unaligned transfers. */
/** @param {XaaeMemMap} mem @param {unknown} dst @param {unknown} src @param {unknown} i @param {unknown} n @returns {XaaeMemMap} */
function xaireMemcpyLoop(mem, dst, src, i, n) {
  if ((i >= n)) {
    return mem;
  } else {
    const b = xaireReadByte(mem, (src + i));
    return xaireMemcpyLoop(xaireWriteByte(mem, (dst + i), b), dst, src, (i + 1n), n);
  }
}

/** Backward byte-by-byte memory copy loop handling overlapping unaligned transfers safely. */
/** @param {XaaeMemMap} mem @param {unknown} dst @param {unknown} src @param {unknown} i @returns {XaaeMemMap} */
function xaireMemcpyRevLoop(mem, dst, src, i) {
  if ((i < 0n)) {
    return mem;
  } else {
    const b = xaireReadByte(mem, (src + i));
    return xaireMemcpyRevLoop(xaireWriteByte(mem, (dst + i), b), dst, src, (i - 1n));
  }
}

/** Copies n bytes in virtual memory, preserving wval objects on aligned copies and handling overlap safely. */
/** @param {XaaeMemMap} mem @param {unknown} dst @param {unknown} src @param {unknown} n @returns {XaaeMemMap} */
function xaireMemcpy(mem, dst, src, n) {
  if ((n <= 0n)) {
    return mem;
  } else if (((al_mod(dst, 8n) === 0n) && (al_mod(src, 8n) === 0n) && (al_mod(n, 8n) === 0n))) {
    if (((dst > src) && (dst < (src + n)))) {
      return xaireMemcpyWordsRevLoop(mem, dst, src, (n - 8n));
    } else {
      return xaireMemcpyWordsLoop(mem, dst, src, 0n, n);
    }
  } else if (((dst > src) && (dst < (src + n)))) {
    return xaireMemcpyRevLoop(mem, dst, src, (n - 1n));
  } else {
    return xaireMemcpyLoop(mem, dst, src, 0n, n);
  }
}

/** Tail-recursive byte fill loop implementing AIR-L l.memset. */
/** @param {XaaeMemMap} mem @param {unknown} dst @param {unknown} bytev @param {unknown} i @param {unknown} n @returns {XaaeMemMap} */
function xaireMemsetLoop(mem, dst, bytev, i, n) {
  if ((i >= n)) {
    return mem;
  } else {
    return xaireMemsetLoop(xaireWriteByte(mem, (dst + i), bytev), dst, bytev, (i + 1n), n);
  }
}

/** Wraps a successful parser result as (t . value). */
/** @param {unknown} v @returns {XaaeParseRes} */
function xaireOk(v) {
  return cons(true, v);
}

/** Wraps a parser failure diagnostic as (nil . message). */
/** @param {string} msg @returns {XaaeParseRes} */
function xaireErr(msg) {
  return cons(null, msg);
}

/** Tests whether a parser result pair represents an error. */
/** @param {XaaeParseRes} r @returns {boolean} */
function xaireErrP(r) {
  return al_bool((head(r) === null));
}

/** Tail-recursively maps an effect-polymorphic fallible parser function over a list, short-circuiting on the first error. */
/** @template A @param {((a0: A) => XaaeParseRes)} parseFn @param {readonly A[]} xs @param {XaaeAnyList} acc @caps !e @returns {XaaeParseRes} */
function xaireParseMapLoop(parseFn, xs, acc) {
  if ((xs === null)) {
    return xaireOk(reverse(acc));
  } else {
    const r = parseFn(head(xs));
    if (al_truthy(xaireErrP(r))) {
      return r;
    } else {
      return xaireParseMapLoop(parseFn, tail(xs), cons(tail(r), acc));
    }
  }
}

/**
 * Parses S-expressions non-trappingly via `try-parse-lisp` (skipping an optional `#!` shebang),
 * returning `(t . forms)` on success or `(nil . msg)` on syntax error.
 */
/** @param {string} src @returns {XaaeParseRes} */
function xaireSafeParseLisp(src) {
  const r = tryParseLisp(src);
  if (al_eq(al_vec_ref(r, 0n), sym("ok"))) {
    return xaireOk(al_vec_ref(r, 1n));
  } else {
    return xaireErr(al_vec_ref(r, 1n));
  }
}

/** Recognizes valid AIR scalar type names (val, i64/i32/i16/i8, f64/f32, ptr, b1). */
/** @param {unknown} ty @returns {boolean} */
function xaireScalarTypeP(ty) {
  return (
    al_equal(ty, "val") ||
    (
      al_equal(ty, "i64") ||
      (
        al_equal(ty, "i32") ||
        (
          al_equal(ty, "i16") ||
          (
            al_equal(ty, "i8") ||
            (al_equal(ty, "f64") || (al_equal(ty, "f32") || (al_equal(ty, "ptr") || al_equal(ty, "b1"))))
          )
        )
      )
    )
  );
}

/** Recognizes valid SIMD vector lane element types (i64..i8, f64, f32). */
/** @param {unknown} ty @returns {boolean} */
function xaireVecElemP(ty) {
  return (
    al_equal(ty, "i64") ||
    (
      al_equal(ty, "i32") ||
      (al_equal(ty, "i16") || (al_equal(ty, "i8") || (al_equal(ty, "f64") || al_equal(ty, "f32"))))
    )
  );
}

/** Parses an AIR scalar type name or SIMD vector type form `(v|vec ELEM LANES)`. */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseType(form) {
  if (symbolp(form)) {
    const s = symbolToString(form);
    if (al_truthy(xaireScalarTypeP(s))) {
      return xaireOk(s);
    } else {
      return xaireErr(("invalid type " + s));
    }
  } else if (stringp(form)) {
    if (al_truthy(xaireScalarTypeP(form))) {
      return xaireOk(form);
    } else {
      return xaireErr(("invalid type " + form));
    }
  } else if ((pairp(form) && al_truthy(xaireProperListP(form)) && (xaireListLen(form) === 3n))) {
    const hd = xaireIdentStr(head(form));
    const el = xaireIdentStr(nth(1n, form));
    const lanes = nth(2n, form);
    if (((al_equal(hd, "v") || al_equal(hd, "vec")) &&
      stringp(el) &&
      al_truthy(xaireVecElemP(el)) &&
      numberp(lanes) &&
      (lanes >= 1n) &&
      (lanes <= 65536n))) {
      return xaireOk([sym("vec"), el, lanes]);
    } else {
      return xaireErr("invalid vector type");
    }
  } else {
    return xaireErr("invalid type form");
  }
}

/** Recognizes valid bare symbolic AIR §4.2 fact names (fix, nonzero, immutable, unique, young, noescape). */
/** @param {unknown} s @returns {boolean} */
function xaireFactValidStrP(s) {
  return (
    al_equal(s, "fix") ||
    (
      al_equal(s, "nonzero") ||
      (
        al_equal(s, "immutable") ||
        (al_equal(s, "unique") || (al_equal(s, "young") || al_equal(s, "noescape")))
      )
    )
  );
}

/**
 * Parses a single AIR fact annotation: bare fact name or structured `(kind K)`, `(tag N)`, `(range LO HI)`, `(len-of V)`,
 * and the W13-C claims `(len-lin K (C P) ...)` and `(shape NAME)`; the internal `(cert ...)` wrapper is rejected.
 */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseFact(form) {
  if (symbolp(form)) {
    const s = symbolToString(form);
    if (al_truthy(xaireFactValidStrP(s))) {
      return xaireOk(s);
    } else {
      return xaireErr(("invalid fact " + s));
    }
  } else if (stringp(form)) {
    if (al_truthy(xaireFactValidStrP(form))) {
      return xaireOk(form);
    } else {
      return xaireErr(("invalid fact " + form));
    }
  } else if ((pairp(form) && al_truthy(xaireProperListP(form)))) {
    const hd = xaireIdentStr(head(form));
    const n = xaireListLen(form);
    if ((al_equal(hd, "kind") && (n === 2n))) {
      const k = xaireIdentStr(nth(1n, form));
      if ((stringp(k) && (al_equal(k, "list") || (!(xaireKindInfo(k) === null))))) {
        return xaireOk(["kind", k]);
      } else {
        return xaireErr("invalid kind in fact");
      }
    } else if ((al_equal(hd, "tag") && (n === 2n))) {
      const tg = nth(1n, form);
      if ((numberp(tg) && (tg >= 0n) && (tg <= 7n))) {
        return xaireOk(["tag", tg]);
      } else {
        return xaireErr("invalid tag in fact");
      }
    } else if ((al_equal(hd, "range") && (n === 3n))) {
      const lo = nth(1n, form);
      const hi = nth(2n, form);
      if ((numberp(lo) && numberp(hi) && (lo <= hi))) {
        return xaireOk(["range", lo, hi]);
      } else {
        return xaireErr("invalid range in fact");
      }
    } else if ((al_equal(hd, "len-of") && (n === 2n))) {
      const vn = xaireValIdentStr(nth(1n, form));
      if (stringp(vn)) {
        return xaireOk(["len-of", vn]);
      } else {
        return xaireErr("invalid len-of in fact");
      }
    } else if ((al_equal(hd, "len-is") && (n === 2n))) {
      const k = nth(1n, form);
      if ((numberp(k) && (!f64p(k)) && (k >= 0n) && (k <= 1048576n))) {
        return xaireOk(["len-is", k]);
      } else {
        return xaireErr("invalid len-is in fact");
      }
    } else if ((al_equal(hd, "len-class") && (n === 2n))) {
      const c = xaireIdentStr(nth(1n, form));
      if ((stringp(c) && (al_len(c) > 0n))) {
        return xaireOk(["len-class", c]);
      } else {
        return xaireErr("invalid len-class in fact");
      }
    } else if ((al_equal(hd, "len-lin") && (n >= 2n))) {
      return xaireParseLenLin(form);
    } else if ((al_equal(hd, "shape") && (n === 2n))) {
      const nm = xaireIdentStr(nth(1n, form));
      if ((stringp(nm) && (al_len(nm) > 0n))) {
        return xaireOk(["shape", nm]);
      } else {
        return xaireErr("invalid shape in fact");
      }
    } else if (al_equal(hd, "cert")) {
      return xaireErr("air-parse: reserved (cert ...) fact");
    } else {
      return xaireErr("invalid fact form");
    }
  } else {
    return xaireErr("invalid fact form");
  }
}

/**
 * Parses a W13-C `(len-lin K (C P) ...)` claim (Section 7.2 schema: integer `|K| < 2^40`, `K >= 0` without peers, at
 * most 4 peer terms with `1 <= C <= 2^16` naming SSA values) into `("len-lin" K (C "P") ...)`; the claim is inert
 * and only checked dynamically under `--check-facts`.
 */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseLenLin(form) {
  const k = nth(1n, form);
  const ts = xaireParseLenLinTerms(tail(tail(form)), null);
  if ((numberp(k) &&
    (!f64p(k)) &&
    (k < 1099511627776n) &&
    (k > -1099511627776n) &&
    (!(al_eq(ts, sym("bad")))) &&
    (pairp(ts) || (k >= 0n)) &&
    (xaireListLen(ts) <= 4n))) {
    return xaireOk(cons("len-lin", cons(k, ts)));
  } else {
    return xaireErr("invalid len-lin in fact");
  }
}

/** `(C "P")` peer terms of a parsed `len-lin` form, or 'bad. */
/** @param {unknown} xs @param {unknown} acc @returns {unknown} */
function xaireParseLenLinTerms(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(head(xs)) &&
    al_truthy(xaireProperListP(head(xs))) &&
    (xaireListLen(head(xs)) === 2n) &&
    numberp(nth(0n, head(xs))) &&
    (!(f64p(nth(0n, head(xs))))) &&
    (nth(0n, head(xs)) >= 1n) &&
    (nth(0n, head(xs)) <= 65536n) &&
    stringp(xaireValIdentStr(nth(1n, head(xs)))))) {
    return xaireParseLenLinTerms(tail(xs), cons([nth(0n, head(xs)), xaireValIdentStr(nth(1n, head(xs)))], acc));
  } else {
    return sym("bad");
  }
}

/** Tail-recursively parses a list of AIR fact annotations, short-circuiting on the first error. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireParseFactsLoop(xs, acc) {
  return xaireParseMapLoop(xaireParseFact, xs, acc);
}

/** Parses a function or block parameter as bare `name` (default val) or `(name type [facts...])`. */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseParam(form) {
  if (symbolp(form)) {
    const nm = xaireValIdentStr(form);
    if ((nm === null)) {
      return xaireErr("invalid param name");
    } else {
      return xaireOk([nm, "val", null]);
    }
  } else if ((pairp(form) && al_truthy(xaireProperListP(form)) && (xaireListLen(form) >= 2n))) {
    const nm = xaireValIdentStr(head(form));
    if ((nm === null)) {
      return xaireErr("invalid param name");
    } else {
      const tr = xaireParseType(nth(1n, form));
      if (al_truthy(xaireErrP(tr))) {
        return tr;
      } else {
        const rest = tail(tail(form));
        if ((rest === null)) {
          return xaireOk([nm, tail(tr), null]);
        } else if ((tail(rest) === null)) {
          const f1 = head(rest);
          if ((f1 === null)) {
            return xaireOk([nm, tail(tr), null]);
          } else {
            const sfr = xaireParseFact(f1);
            if ((!al_truthy(xaireErrP(sfr)))) {
              return xaireOk([nm, tail(tr), [tail(sfr)]]);
            } else if ((pairp(f1) && al_truthy(xaireProperListP(f1)))) {
              const lfr = xaireParseFactsLoop(f1, null);
              if (al_truthy(xaireErrP(lfr))) {
                return lfr;
              } else {
                return xaireOk([nm, tail(tr), tail(lfr)]);
              }
            } else {
              return sfr;
            }
          }
        } else {
          const fr = xaireParseFactsLoop(rest, null);
          if (al_truthy(xaireErrP(fr))) {
            return fr;
          } else {
            return xaireOk([nm, tail(tr), tail(fr)]);
          }
        }
      }
    }
  } else {
    return xaireErr("malformed parameter");
  }
}

/** Parses a parameter list into `(name type facts)` triples. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireParseParamsLoop(xs, acc) {
  return xaireParseMapLoop(xaireParseParam, xs, acc);
}

/** Parses the return type list following `->` in a function signature. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireParseRetsLoop(xs, acc) {
  return xaireParseMapLoop(xaireParseType, xs, acc);
}

/** Checks whether a string uses the `#x...` / `#X...` 64-bit IEEE-754 hex float literal prefix. */
/** @param {string} s @returns {boolean} */
function xaireHexImmP(s) {
  const n = al_len(s);
  if (((n < 3n) || (n > 18n))) {
    return null;
  } else {
    return (
      al_bool((al_at(s, 0n) === 35n)) &&
      (al_bool((al_at(s, 1n) === 120n)) || al_bool((al_at(s, 1n) === 88n)))
    );
  }
}

/** Advances an index past contiguous ASCII decimal digits for float literal validation. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xaireScanDigits(s, i, n) {
  if (((i >= n) || (al_at(s, i) < 48n) || (al_at(s, i) > 57n))) {
    return i;
  } else {
    return xaireScanDigits(s, al_wrap((i + 1n)), n);
  }
}

/** Validates decimal/scientific float literal syntax so invalid text traps cleanly before calling host `f64`. */
/** @param {string} s @returns {boolean} */
function xaireFlLitValidP(s) {
  const n = al_len(s);
  const c0 = ((n > 0n) ? al_at(s, 0n) : 0n);
  const i1 = (((c0 === 45n) || (c0 === 43n)) ? 1n : 0n);
  const e1 = xaireScanDigits(s, i1, n);
  if ((e1 === i1)) {
    return null;
  } else {
    const dot = (al_bool((e1 < n)) && al_bool((al_at(s, e1) === 46n)));
    const e2 = (al_truthy(dot) ? xaireScanDigits(s, al_wrap((e1 + 1n)), n) : e1);
    if ((al_truthy(dot) && (e2 === al_wrap((e1 + 1n))))) {
      return null;
    } else {
      const e3 = (
        ((e2 < n) && ((al_at(s, e2) === 101n) || (al_at(s, e2) === 69n)))
          ? (() => {
            const j = (
              ((al_wrap((e2 + 1n)) < n) &&
                ((al_at(s, al_wrap((e2 + 1n))) === 45n) || (al_at(s, al_wrap((e2 + 1n))) === 43n)))
                ? al_wrap((e2 + 2n))
                : al_wrap((e2 + 1n))
            );
            const k = xaireScanDigits(s, j, n);
            if ((k === j)) {
              return -1n;
            } else {
              return k;
            }
          })()
          : e2
      );
      return al_bool((e3 === n));
    }
  }
}

/** Parses a float token string supporting `#x` IEEE-754 bit patterns, +/-inf, nan, and validated decimal literals. */
/** @param {string} s */
function xaireParseF64Str(s) {
  const low = stringDowncase(s);
  if (al_truthy(xaireHexImmP(s))) {
    const u = xaireParseHex(al_sub(s, 2n, al_len(s)));
    if ((u === null)) {
      return null;
    } else {
      return xaireBitsToF64(u);
    }
  } else if ((al_equal(low, "inf") || al_equal(low, "+inf"))) {
    return xaireF64Inf();
  } else if (al_equal(low, "-inf")) {
    return xaireF64Ninf();
  } else if (al_equal(low, "nan")) {
    return xaireF64Nan();
  } else if (al_truthy(xaireFlLitValidP(s))) {
    return f64(s);
  } else {
    return null;
  }
}

/** Parses the argument of an `(f ...)` immediate float operand into an `imm-f` AST node. */
/** @param {unknown} v @returns {XaaeParseRes} */
function xaireParseFOperand(v) {
  if (f64p(v)) {
    return xaireOk([sym("imm-f"), v]);
  } else if (numberp(v)) {
    return xaireOk([sym("imm-f"), f64(v)]);
  } else if ((symbolp(v) || stringp(v))) {
    const s = (symbolp(v) ? symbolToString(v) : v);
    const fv = xaireParseF64Str(s);
    if (f64p(fv)) {
      return xaireOk([sym("imm-f"), fv]);
    } else {
      return xaireErr(("invalid float literal " + s));
    }
  } else {
    return xaireErr("invalid (f ...) operand");
  }
}

/** Parses a non-block AIR operand: variable, literal, or tagged form (quote, i, f, sym, str, data, type, kind, fact, vec). */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseSimpleOp(form) {
  if ((form === null)) {
    return xaireOk([sym("imm-nil")]);
  } else if (al_equal(form, true)) {
    return xaireOk([sym("imm-t")]);
  } else if (symbolp(form)) {
    const s = symbolToString(form);
    if ((al_len(s) > 0n)) {
      return xaireOk([sym("var"), s]);
    } else {
      return xaireErr("empty var name");
    }
  } else if (numberp(form)) {
    return xaireOk([sym("imm-i"), form]);
  } else if (f64p(form)) {
    return xaireOk([sym("imm-f"), form]);
  } else if (stringp(form)) {
    return xaireOk([sym("imm-str"), form]);
  } else if ((pairp(form) && al_truthy(xaireProperListP(form)))) {
    const hd = xaireIdentStr(head(form));
    const n = xaireListLen(form);
    if ((al_equal(hd, "quote") && (n === 2n))) {
      return xaireOk([sym("imm-quote"), nth(1n, form)]);
    } else if ((al_equal(hd, "i") && (n === 2n) && numberp(nth(1n, form)))) {
      return xaireOk([sym("imm-i"), nth(1n, form)]);
    } else if ((al_equal(hd, "f") && (n === 2n))) {
      return xaireParseFOperand(nth(1n, form));
    } else if ((al_equal(hd, "sym") && (n === 2n))) {
      const v = nth(1n, form);
      if (symbolp(v)) {
        return xaireOk([sym("imm-sym"), symbolToString(v)]);
      } else if (stringp(v)) {
        return xaireOk([sym("imm-sym"), stringDowncase(v)]);
      } else {
        return xaireErr("invalid (sym ...)");
      }
    } else if ((al_equal(hd, "str") && (n === 2n) && stringp(nth(1n, form)))) {
      return xaireOk([sym("imm-str"), nth(1n, form)]);
    } else if ((al_equal(hd, "data") && (n === 2n))) {
      const lbl = xaireIdentStr(nth(1n, form));
      if ((lbl === null)) {
        return xaireErr("invalid (data ...)");
      } else {
        return xaireOk([sym("imm-data"), lbl]);
      }
    } else if ((al_equal(hd, "type") && (n === 2n))) {
      const tr = xaireParseType(nth(1n, form));
      if (al_truthy(xaireErrP(tr))) {
        return tr;
      } else {
        return xaireOk([sym("imm-type"), tail(tr)]);
      }
    } else if ((al_equal(hd, "kind") && (n === 2n))) {
      const k = xaireIdentStr(nth(1n, form));
      if (al_truthy(xaireGuardKindP(k))) {
        return xaireOk([sym("imm-kind"), k]);
      } else {
        return xaireErr("unknown kind");
      }
    } else if ((al_equal(hd, "fact") && (n === 2n))) {
      const fr = xaireParseFact(nth(1n, form));
      if (al_truthy(xaireErrP(fr))) {
        return fr;
      } else {
        return xaireOk([sym("imm-fact"), tail(fr)]);
      }
    } else if ((al_equal(hd, "v") || al_equal(hd, "vec"))) {
      const tr = xaireParseType(form);
      if (al_truthy(xaireErrP(tr))) {
        return tr;
      } else {
        return xaireOk([sym("imm-type"), tail(tr)]);
      }
    } else {
      return xaireErr("malformed operand form");
    }
  } else {
    return xaireErr("malformed operand");
  }
}

/** Parses the edge-argument operand list of a block target reference. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireParseBlkRefArgs(xs, acc) {
  return xaireParseMapLoop(xaireParseSimpleOp, xs, acc);
}

/** Parses a block target reference `bname` or `(bname arg...)` into a `blk-ref` AST node. */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseBlkRef(form) {
  if ((symbolp(form) || stringp(form))) {
    const bn = xaireIdentStr(form);
    if ((bn === null)) {
      return xaireErr("empty block ref");
    } else {
      return xaireOk([sym("blk-ref"), bn, null]);
    }
  } else if ((pairp(form) && al_truthy(xaireProperListP(form)))) {
    const bn = xaireIdentStr(head(form));
    if ((bn === null)) {
      return xaireErr("empty block ref");
    } else {
      const ar = xaireParseBlkRefArgs(tail(form), null);
      if (al_truthy(xaireErrP(ar))) {
        return ar;
      } else {
        return xaireOk([sym("blk-ref"), bn, tail(ar)]);
      }
    }
  } else {
    return xaireErr("malformed block ref");
  }
}

/** Parse `(blk name ...)` specially; avoid walking other operand lists twice. */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseOperand(form) {
  if ((pairp(form) &&
    pairp(tail(form)) &&
    al_equal(xaireIdentStr(head(form)), "blk") &&
    al_truthy(xaireProperListP(tail(form))))) {
    return xaireParseBlkRef(tail(form));
  } else {
    return xaireParseSimpleOp(form);
  }
}

/** Tail-recursively parses a sequence of general AIR operands. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireParseOpList(xs, acc) {
  return xaireParseMapLoop(xaireParseOperand, xs, acc);
}

/** Identifies memory, atomic, and SIMD load/store ops that accept an optional leading type operand. */
/** @param {string} op @returns {boolean} */
function xaireOpTakesType0P(op) {
  return (
    al_equal(op, "l.load") ||
    (
      al_equal(op, "l.load.imm") ||
      (
        al_equal(op, "l.load.vol") ||
        (
          al_equal(op, "l.store.vol") ||
          (
            al_equal(op, "l.store") ||
            (
              al_equal(op, "l.loadx") ||
              (
                al_equal(op, "l.storex") ||
                (
                  al_equal(op, "l.load.acq") ||
                  (
                    al_equal(op, "l.load.sc") ||
                    (
                      al_equal(op, "l.store.rel") ||
                      (
                        al_equal(op, "l.store.sc") ||
                        (
                          al_equal(op, "l.cas") ||
                          (
                            al_equal(op, "l.xchg") ||
                            (al_equal(op, "l.xadd") || (al_equal(op, "v.load") || al_equal(op, "v.store")))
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
  );
}

/** Identifies call, closure, CPU, syscall, symbol-address, and trap ops whose first operand is a bare symbol name. */
/** @param {string} op @returns {boolean} */
function xaireOpTakesSym0P(op) {
  return (
    al_equal(op, "call") ||
    (
      al_equal(op, "call.u") ||
      (
        al_equal(op, "call.rt") ||
        (
          al_equal(op, "call.ext") ||
          (
            al_equal(op, "call.ext.raw") ||
            (
              al_equal(op, "tailcall") ||
              (
                al_equal(op, "tailcall.u") ||
                (
                  al_equal(op, "tailcall.rt") ||
                  (
                    al_equal(op, "h.clo.new") ||
                    (
                      al_equal(op, "l.cpu.has") ||
                      (al_equal(op, "l.sys") || (al_equal(op, "l.sym.addr") || al_equal(op, "trap")))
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

/** Tests whether a raw S-expression form is an explicit `(type ...)` wrapper or valid bare AIR type. */
/** @param {unknown} x @returns {boolean} */
function xaireTypeFormP(x) {
  return al_or(
    (
      pairp(x)
        ? (al_truthy(xaireProperListP(x)) ? al_equal(xaireIdentStr(head(x)), "type") : null)
        : null
    ),
    () => al_bool((!al_truthy(xaireErrP(xaireParseType(x)))))
  );
}

/** Parses a leading type operand (explicit `(type T)` or bare `T`) into an `imm-type` node. */
/** @param {unknown} a0 @returns {XaaeParseRes} */
function xaireParseTypeArg0(a0) {
  if ((pairp(a0) && al_truthy(xaireProperListP(a0)) && al_equal(xaireIdentStr(head(a0)), "type"))) {
    return xaireParseSimpleOp(a0);
  } else {
    const tr = xaireParseType(a0);
    if (al_truthy(xaireErrP(tr))) {
      return tr;
    } else {
      return xaireOk([sym("imm-type"), tail(tr)]);
    }
  }
}

/** Parses a leading bare symbol or string name as an `imm-sym` node, falling back to general operand parsing. */
/** @param {unknown} a0 @returns {XaaeParseRes} */
function xaireParseSymArg0(a0) {
  if ((symbolp(a0) && (!(al_equal(a0, true))))) {
    const s = symbolToString(a0);
    if ((al_len(s) > 0n)) {
      return xaireOk([sym("imm-sym"), s]);
    } else {
      return xaireErr("empty sym arg0");
    }
  } else if (stringp(a0)) {
    if ((al_len(a0) > 0n)) {
      return xaireOk([sym("imm-sym"), a0]);
    } else {
      return xaireErr("empty str arg0");
    }
  } else {
    return xaireParseOperand(a0);
  }
}

/** Parses the kind operand of `h.is` / `h.check` (bare kind or `(kind K)`), including `fix`, `nil`, `number`, and `list`. */
/** @param {unknown} a0 @returns {XaaeParseRes} */
function xaireParseKindArg0(a0) {
  if ((pairp(a0) && al_truthy(xaireProperListP(a0)) && al_equal(xaireIdentStr(head(a0)), "kind"))) {
    return xaireParseSimpleOp(a0);
  } else {
    const k = xaireIdentStr(a0);
    if (al_truthy(xaireGuardKindP(k))) {
      return xaireOk([sym("imm-kind"), k]);
    } else {
      return xaireErr("unknown kind");
    }
  }
}

/** Parses the fact operand of `h.refine` (bare fact or `(fact F)`) into an `imm-fact` node. */
/** @param {unknown} a1 @returns {XaaeParseRes} */
function xaireParseFactArg(a1) {
  if ((pairp(a1) && al_truthy(xaireProperListP(a1)) && al_equal(xaireIdentStr(head(a1)), "fact"))) {
    return xaireParseSimpleOp(a1);
  } else {
    const fr = xaireParseFact(a1);
    if (al_truthy(xaireErrP(fr))) {
      return fr;
    } else {
      return xaireOk([sym("imm-fact"), tail(fr)]);
    }
  }
}

/** Parses a `switch` / `h.case` dispatch key (nil, t, int, symbol, string, or tagged `(i|sym|str ...)`). */
/** @param {unknown} k @returns {XaaeParseRes} */
function xaireParseSwKey(k) {
  if ((k === null)) {
    return xaireOk([sym("k-nil")]);
  } else if (al_eq(k, true)) {
    return xaireOk([sym("k-t")]);
  } else if (numberp(k)) {
    return xaireOk([sym("k-int"), k]);
  } else if (symbolp(k)) {
    return xaireOk([sym("k-sym"), symbolToString(k)]);
  } else if (stringp(k)) {
    return xaireOk([sym("k-str"), k]);
  } else if ((pairp(k) && al_truthy(xaireProperListP(k)) && (xaireListLen(k) === 2n))) {
    const hd = xaireIdentStr(head(k));
    if ((al_equal(hd, "i") && numberp(nth(1n, k)))) {
      return xaireOk([sym("k-int"), nth(1n, k)]);
    } else if (al_equal(hd, "sym")) {
      const s = xaireIdentStr(nth(1n, k));
      if (stringp(s)) {
        return xaireOk([sym("k-sym"), s]);
      } else {
        return xaireErr("invalid switch key");
      }
    } else if ((al_equal(hd, "str") && stringp(nth(1n, k)))) {
      return xaireOk([sym("k-str"), nth(1n, k)]);
    } else {
      return xaireErr("invalid switch key");
    }
  } else {
    return xaireErr("invalid switch key");
  }
}

/** Distinguishes a single tagged switch key `(i|sym|str V)` from a grouped list of multiple keys sharing one arm. */
/** @param {unknown} k @returns {boolean} */
function xaireSwKeyTagListP(k) {
  return (
    pairp(k)
      ? (
        al_truthy(xaireProperListP(k))
          ? (
            (xaireListLen(k) === 2n)
              ? (() => {
                const hd = xaireIdentStr(head(k));
                return (al_equal(hd, "i") || (al_equal(hd, "sym") || al_equal(hd, "str")));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Expands a multi-key arm `((k1 k2 ...) target)` into individual `sw-arm` nodes targeting the same block. */
/** @param {XaaeAnyList} ks @param {unknown} bref @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireParseSwKeyGroup(ks, bref, acc) {
  if ((ks === null)) {
    return xaireOk(reverse(acc));
  } else {
    const kr = xaireParseSwKey(head(ks));
    if (al_truthy(xaireErrP(kr))) {
      return kr;
    } else {
      return xaireParseSwKeyGroup(tail(ks), bref, cons([sym("sw-arm"), tail(kr), bref], acc));
    }
  }
}

/** Parses a single `(key-or-keys target)` arm of a `switch` or `h.case` dispatch. */
/** @param {unknown} arm @returns {XaaeParseRes} */
function xaireParseSwArm(arm) {
  if ((!(pairp(arm) && al_truthy(xaireProperListP(arm)) && (xaireListLen(arm) === 2n)))) {
    return xaireErr("malformed switch arm");
  } else {
    const kform = head(arm);
    const br = xaireParseBlkRef(nth(1n, arm));
    if (al_truthy(xaireErrP(br))) {
      return br;
    } else if ((pairp(kform) && al_truthy(xaireProperListP(kform)) && (!al_truthy(xaireSwKeyTagListP(kform))))) {
      return xaireParseSwKeyGroup(kform, tail(br), null);
    } else {
      const kr = xaireParseSwKey(kform);
      if (al_truthy(xaireErrP(kr))) {
        return kr;
      } else {
        return xaireOk([[sym("sw-arm"), tail(kr), tail(br)]]);
      }
    }
  }
}

/** Parses switch arms in order and accumulates their flattened keys in reverse for a single final reversal. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} revArms @returns {XaaeParseRes} */
function xaireParseSwArms(xs, revArms) {
  if ((xs === null)) {
    return xaireOk(reverse(revArms));
  } else {
    const ar = xaireParseSwArm(head(xs));
    if (al_truthy(xaireErrP(ar))) {
      return ar;
    } else {
      return xaireParseSwArms(tail(xs), xaireRevAppend(tail(ar), revArms));
    }
  }
}

/** Checks whether every element of a list has the 2-element shape of a switch arm. */
/** @param {XaaeAnyList} xs @returns {boolean} */
function xaireAllSwArmsP(xs) {
  return xaireListEvery(
    ((x) => {
      return (pairp(x) ? (al_truthy(xaireProperListP(x)) ? al_bool((xaireListLen(x) === 2n)) : null) : null);
    }),
    xs
  );
}

/** Detects grouped `((k1 b1) (k2 b2) ...)` switch-arm syntax without misclassifying a tagged `(i|sym|str ...)` operand. */
/** @param {unknown} r1 @returns {boolean} */
function xaireGroupedSwArmsP(r1) {
  if ((r1 === null)) {
    return true;
  } else if ((pairp(r1) && al_truthy(xaireProperListP(r1)) && al_truthy(xaireAllSwArmsP(r1)))) {
    const a0 = head(r1);
    const hd = xaireIdentStr(head(a0));
    return (
      (
        al_bool((!(al_equal(hd, "i")))) &&
        (al_bool((!(al_equal(hd, "sym")))) && al_bool((!(al_equal(hd, "str")))))
      ) ||
      pairp(nth(1n, a0))
    );
  } else {
    return null;
  }
}

/** Recognizes a `(default target)` clause in `switch` and `h.case`. */
/** @param {unknown} x @returns {boolean} */
function xaireDefaultClauseP(x) {
  return (
    pairp(x)
      ? (
        al_truthy(xaireProperListP(x))
          ? (al_bool((xaireListLen(x) === 2n)) && al_equal(xaireIdentStr(head(x)), "default"))
          : null
      )
      : null
  );
}

/** Recognizes head tags of structured operands (i, f, sym, str, data, type, kind, fact, blk) to disambiguate flat `h.case` arms. */
/** @param {unknown} hd @returns {boolean} */
function xaireOpTagHdP(hd) {
  return (
    al_equal(hd, "i") ||
    (
      al_equal(hd, "f") ||
      (
        al_equal(hd, "sym") ||
        (
          al_equal(hd, "str") ||
          (
            al_equal(hd, "data") ||
            (
              al_equal(hd, "type") ||
              (al_equal(hd, "kind") || (al_equal(hd, "fact") || al_equal(hd, "blk")))
            )
          )
        )
      )
    )
  );
}

/** Parses ungrouped `h.case` tail entries supporting `(default ...)`, `(key target)` arms, and bare trailing default targets. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireParseHcaseFlat(xs, acc) {
  if ((xs === null)) {
    return xaireOk(acc);
  } else {
    const x = head(xs);
    const rem = tail(xs);
    if ((pairp(x) && al_truthy(xaireProperListP(x)) && (xaireListLen(x) === 2n))) {
      const hd = xaireIdentStr(head(x));
      const x1 = nth(1n, x);
      if (al_equal(hd, "default")) {
        const dr = xaireParseBlkRef(x1);
        if (al_truthy(xaireErrP(dr))) {
          return dr;
        } else {
          return xaireParseHcaseFlat(rem, xaireAppend(acc, [tail(dr)]));
        }
      } else if ((al_truthy(xaireOpTagHdP(hd)) && (!pairp(x1)))) {
        const or1 = xaireParseOperand(x);
        if (al_truthy(xaireErrP(or1))) {
          return or1;
        } else {
          return xaireParseHcaseFlat(rem, xaireAppend(acc, [tail(or1)]));
        }
      } else {
        const ar = xaireParseSwArm(x);
        if (al_truthy(xaireErrP(ar))) {
          return ar;
        } else {
          return xaireParseHcaseFlat(rem, xaireAppend(acc, tail(ar)));
        }
      }
    } else if (((rem === null) && (symbolp(x) || stringp(x)))) {
      const dr = xaireParseBlkRef(x);
      if (al_truthy(xaireErrP(dr))) {
        return dr;
      } else {
        return xaireParseHcaseFlat(rem, xaireAppend(acc, [tail(dr)]));
      }
    } else {
      const or1 = xaireParseOperand(x);
      if (al_truthy(xaireErrP(or1))) {
        return or1;
      } else {
        return xaireParseHcaseFlat(rem, xaireAppend(acc, [tail(or1)]));
      }
    }
  }
}

/** Parses the arm list and optional `(default ...)` clause of an `h.case` instruction or terminator. */
/** @param {XaaeAnyList} rest @returns {XaaeParseRes} */
function xaireParseHcaseTail(rest) {
  if ((rest === null)) {
    return xaireOk(null);
  } else {
    const r1 = head(rest);
    const tail_2 = tail(rest);
    if ((al_truthy(xaireGroupedSwArmsP(r1)) &&
      ((tail_2 === null) || al_truthy(xaireDefaultClauseP(head(tail_2)))))) {
      const ar = xaireParseSwArms(r1, null);
      if (al_truthy(xaireErrP(ar))) {
        return ar;
      } else if ((tail_2 === null)) {
        return xaireOk(tail(ar));
      } else {
        const dr = xaireParseBlkRef(nth(1n, head(tail_2)));
        const rr = xaireParseOpList(tail(tail_2), null);
        if (al_truthy(xaireErrP(dr))) {
          return dr;
        } else if (al_truthy(xaireErrP(rr))) {
          return rr;
        } else {
          return xaireOk(xaireAppend(tail(ar), cons(tail(dr), tail(rr))));
        }
      }
    } else {
      return xaireParseHcaseFlat(rest, null);
    }
  }
}

/** Parses a leading type operand followed by ordinary operands for typed AIR-L instructions. */
/** @param {unknown} a0 @param {XaaeAnyList} rest @returns {XaaeParseRes} */
function xaireParseTyped0Rest(a0, rest) {
  const r0 = xaireParseTypeArg0(a0);
  if (al_truthy(xaireErrP(r0))) {
    return r0;
  } else {
    const rr = xaireParseOpList(rest, null);
    if (al_truthy(xaireErrP(rr))) {
      return rr;
    } else {
      return xaireOk(cons(tail(r0), tail(rr)));
    }
  }
}

/** Parses a leading symbol operand followed by ordinary operands for named-target instructions. */
/** @param {unknown} a0 @param {XaaeAnyList} rest @returns {XaaeParseRes} */
function xaireParseSym0Rest(a0, rest) {
  const r0 = xaireParseSymArg0(a0);
  if (al_truthy(xaireErrP(r0))) {
    return r0;
  } else {
    const rr = xaireParseOpList(rest, null);
    if (al_truthy(xaireErrP(rr))) {
      return rr;
    } else {
      return xaireOk(cons(tail(r0), tail(rr)));
    }
  }
}

/** Dispatches op-specific argument parsing rules (types, symbols, kinds, facts, TC slots, predicates, and `h.case`). */
/** @param {string} op @param {XaaeAnyList} rawArgs @returns {XaaeParseRes} */
function xaireParseOpArgs(op, rawArgs) {
  if ((rawArgs === null)) {
    return xaireOk(null);
  } else {
    const a0 = head(rawArgs);
    const rest = tail(rawArgs);
    const n = xaireListLen(rawArgs);
    if (al_truthy(xaireOpTakesType0P(op))) {
      if (al_truthy(xaireTypeFormP(a0))) {
        return xaireParseTyped0Rest(a0, rest);
      } else {
        return xaireParseOpList(rawArgs, null);
      }
    } else if ((al_equal(op, "l.tc.load") || al_equal(op, "l.tc.store"))) {
      if ((((al_equal(op, "l.tc.load") && (n >= 2n)) || (al_equal(op, "l.tc.store") && (n >= 3n))) &&
        al_truthy(xaireTypeFormP(a0)))) {
        const r0 = xaireParseTypeArg0(a0);
        const r1 = xaireParseSymArg0(head(rest));
        const rr = xaireParseOpList(tail(rest), null);
        if (al_truthy(xaireErrP(r0))) {
          return r0;
        } else if (al_truthy(xaireErrP(r1))) {
          return r1;
        } else if (al_truthy(xaireErrP(rr))) {
          return rr;
        } else {
          return xaireOk(cons(tail(r0), cons(tail(r1), tail(rr))));
        }
      } else {
        return xaireParseSym0Rest(a0, rest);
      }
    } else if ((al_equal(op, "l.store.wb") && (n === 4n) && al_truthy(xaireTypeFormP(a0)))) {
      return xaireParseTyped0Rest(a0, rest);
    } else if (((al_equal(op, "l.zext") ||
        al_equal(op, "l.sext") ||
        al_equal(op, "l.trunc") ||
        al_equal(op, "l.bitcast") ||
        al_equal(op, "v.broadcast") ||
        al_equal(op, "v.movemask") ||
        al_equal(op, "v.widen")) &&
      (n === 2n) &&
      al_truthy(xaireTypeFormP(a0)))) {
      return xaireParseTyped0Rest(a0, rest);
    } else if ((al_equal(op, "v.extract") && (n === 3n) && al_truthy(xaireTypeFormP(a0)))) {
      return xaireParseTyped0Rest(a0, rest);
    } else if (al_truthy(xaireOpTakesSym0P(op))) {
      return xaireParseSym0Rest(a0, rest);
    } else if ((al_equal(op, "h.is") || al_equal(op, "h.check"))) {
      const r0 = xaireParseKindArg0(a0);
      const rr = xaireParseOpList(rest, null);
      if (al_truthy(xaireErrP(r0))) {
        return r0;
      } else if (al_truthy(xaireErrP(rr))) {
        return rr;
      } else {
        return xaireOk(cons(tail(r0), tail(rr)));
      }
    } else if ((al_equal(op, "h.refine") && (n === 2n))) {
      const r0 = xaireParseOperand(a0);
      const r1 = xaireParseFactArg(nth(1n, rawArgs));
      if (al_truthy(xaireErrP(r0))) {
        return r0;
      } else if (al_truthy(xaireErrP(r1))) {
        return r1;
      } else {
        return xaireOk([tail(r0), tail(r1)]);
      }
    } else if ((al_equal(op, "h.catch.enter") && (n === 1n))) {
      const br1 = (
        (pairp(a0) && al_truthy(xaireProperListP(a0)) && al_equal(xaireIdentStr(head(a0)), "blk"))
          ? xaireParseBlkRef(tail(a0))
          : xaireParseBlkRef(a0)
      );
      if (al_truthy(xaireErrP(br1))) {
        return br1;
      } else {
        return xaireOk([tail(br1)]);
      }
    } else if ((al_equal(op, "l.fcmp") &&
      (n === 3n) &&
      (symbolp(a0) ||
        stringp(a0) ||
        (pairp(a0) && al_truthy(xaireProperListP(a0)) && al_equal(xaireIdentStr(head(a0)), "sym"))))) {
      return xaireParseSym0Rest(a0, rest);
    } else if ((al_equal(op, "v.reduce") &&
      ((n === 2n) || (n === 3n)) &&
      (symbolp(a0) ||
        stringp(a0) ||
        (pairp(a0) && al_truthy(xaireProperListP(a0)) && al_equal(xaireIdentStr(head(a0)), "sym"))))) {
      return xaireParseSym0Rest(a0, rest);
    } else if ((al_equal(op, "l.fence") && (n === 1n) && symbolp(a0))) {
      return xaireOk([[sym("imm-sym"), symbolToString(a0)]]);
    } else if ((al_equal(op, "h.struct.new") || (al_equal(op, "h.struct.get") && (n === 3n)))) {
      const k0 = xaireIdentStr(a0);
      if ((stringp(k0) && (!(xaireKindInfo(k0) === null)))) {
        const rr = xaireParseOpList(rest, null);
        if (al_truthy(xaireErrP(rr))) {
          return rr;
        } else {
          return xaireOk(cons([sym("imm-kind"), k0], tail(rr)));
        }
      } else {
        return xaireParseOpList(rawArgs, null);
      }
    } else if (al_equal(op, "h.case")) {
      const r0 = xaireParseOperand(a0);
      const rr = xaireParseHcaseTail(rest);
      if (al_truthy(xaireErrP(r0))) {
        return r0;
      } else if (al_truthy(xaireErrP(rr))) {
        return rr;
      } else {
        return xaireOk(cons(tail(r0), tail(rr)));
      }
    } else {
      return xaireParseOpList(rawArgs, null);
    }
  }
}

/** Identifies trailing instruction metadata clauses: `facts`, `src`, `ord`, `reuse`, `cap`, `eff`, `attr`. */
/** @param {unknown} x @returns {boolean} */
function xaireClauseHeadP(x) {
  if ((pairp(x) && al_truthy(xaireProperListP(x)))) {
    const hd = xaireIdentStr(head(x));
    return (
      al_equal(hd, "facts") ||
      (
        al_equal(hd, "src") ||
        (
          al_equal(hd, "ord") ||
          (
            al_equal(hd, "reuse") ||
            (al_equal(hd, "cap") || (al_equal(hd, "eff") || al_equal(hd, "attr")))
          )
        )
      )
    );
  } else {
    return null;
  }
}

/** Peels recognized trailing metadata clauses off a reversed argument list, preserving operand order. */
/** @param {XaaeAnyList} revXs @param {XaaeAnyList} clauses @returns {[XaaeAnyList, XaaeAnyList]} */
function xaireSplitTailClauses(revXs, clauses) {
  if ((pairp(revXs) && al_truthy(xaireClauseHeadP(head(revXs))))) {
    return xaireSplitTailClauses(tail(revXs), cons(head(revXs), clauses));
  } else {
    return cons(reverse(revXs), clauses);
  }
}

/** Parses trailing metadata clauses into `(facts src attrs)` for instructions and terminators. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} facts @param {unknown} src @param {XaaeAnyList} attrs @returns {XaaeParseRes} */
function xaireParseClauses(xs, facts, src, attrs) {
  if ((xs === null)) {
    return xaireOk([facts, src, reverse(attrs)]);
  } else {
    const cl = head(xs);
    if ((!(pairp(cl) && al_truthy(xaireProperListP(cl))))) {
      return xaireErr("malformed trailing clause");
    } else {
      const hd = xaireIdentStr(head(cl));
      if (al_equal(hd, "facts")) {
        const fr = xaireParseFactsLoop(tail(cl), null);
        if (al_truthy(xaireErrP(fr))) {
          return fr;
        } else {
          return xaireParseClauses(tail(xs), xaireAppend(facts, tail(fr)), src, attrs);
        }
      } else if (al_equal(hd, "src")) {
        return xaireParseClauses(tail(xs), facts, nth(1n, cl), attrs);
      } else if (al_equal(hd, "ord")) {
        return xaireParseClauses(tail(xs), facts, src, cons(["ord", xaireIdentStr(nth(1n, cl))], attrs));
      } else if (al_equal(hd, "reuse")) {
        const rv = ((xaireListLen(cl) === 2n) ? nth(1n, cl) : true);
        return xaireParseClauses(tail(xs), facts, src, cons(["reuse", al_bool((!(rv === null)))], attrs));
      } else if (al_equal(hd, "attr")) {
        return xaireParseClauses(tail(xs), facts, src, cons([xaireIdentStr(nth(1n, cl)), nth(2n, cl)], attrs));
      } else {
        return xaireParseClauses(tail(xs), facts, src, attrs);
      }
    }
  }
}

/** Parses one SSA destination binding as `name` (default val) or `(name type)`. */
/** @param {unknown} spec @returns {XaaeParseRes} */
function xaireParseDstSpec(spec) {
  if ((symbolp(spec) || stringp(spec))) {
    const nm = xaireValIdentStr(spec);
    if ((nm === null)) {
      return xaireErr("invalid dst name");
    } else {
      return xaireOk([nm, "val"]);
    }
  } else if ((pairp(spec) && al_truthy(xaireProperListP(spec)) && (xaireListLen(spec) === 2n))) {
    const nm = xaireValIdentStr(head(spec));
    const tr = xaireParseType(nth(1n, spec));
    if ((nm === null)) {
      return xaireErr("invalid dst name");
    } else if (al_truthy(xaireErrP(tr))) {
      return tr;
    } else {
      return xaireOk([nm, tail(tr)]);
    }
  } else {
    return xaireErr("malformed dst spec");
  }
}

/** Parses a list of SSA destination specifications for multi-result instructions. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireParseDstsLoop(xs, acc) {
  return xaireParseMapLoop(xaireParseDstSpec, xs, acc);
}

/** Disambiguates a single typed destination `(x i64)` from a 2-destination list `(x y)` where `y` is not a type. */
/** @param {unknown} dstForm @returns {boolean} */
function xaireSingleTypedDstP(dstForm) {
  return (
    pairp(dstForm)
      ? (
        al_truthy(xaireProperListP(dstForm))
          ? (
            al_bool((xaireListLen(dstForm) === 2n)) &&
            (
              al_bool((!(xaireValIdentStr(head(dstForm)) === null))) &&
              al_bool((!(al_truthy(xaireErrP(xaireParseType(nth(1n, dstForm)))))))
            )
          )
          : null
      )
      : null
  );
}

/** Parses the LHS destination specification of `(= dsts (op ...))` (empty, single bare/typed, or multi-result list). */
/** @param {unknown} dstForm @returns {XaaeParseRes} */
function xaireParseDsts(dstForm) {
  if ((dstForm === null)) {
    return xaireOk(null);
  } else if (symbolp(dstForm)) {
    const nm = xaireValIdentStr(dstForm);
    if ((nm === null)) {
      return xaireErr("invalid dst");
    } else {
      return xaireOk([[nm, "val"]]);
    }
  } else if (al_truthy(xaireSingleTypedDstP(dstForm))) {
    const tr = xaireParseType(nth(1n, dstForm));
    return xaireOk([[xaireValIdentStr(head(dstForm)), tail(tr)]]);
  } else if ((pairp(dstForm) && al_truthy(xaireProperListP(dstForm)))) {
    return xaireParseDstsLoop(dstForm, null);
  } else {
    return xaireErr("malformed dst list");
  }
}

/** Cache the opcode for case dispatch while retaining the spelling for traps and sub-operations. */
// local
/** @param {(string | null)} op */
function xaireInstTag(head_2, op) {
  if (symbolp(head_2)) {
    return head_2;
  } else if ((op === null)) {
    return null;
  } else {
    const tag = stringToSymbol(op);
    if (al_equal(al_str(tag), op)) {
      return tag;
    } else {
      return null;
    }
  }
}

/** Parses a non-terminator AIR instruction (`(= dsts (op ...))` or void `(op ...)`) with trailing clauses. */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseInst(form) {
  if ((!(pairp(form) && al_truthy(xaireProperListP(form))))) {
    return xaireErr("malformed instruction");
  } else {
    const hd = xaireIdentStr(head(form));
    if (al_equal(hd, "=")) {
      if ((xaireListLen(form) < 3n)) {
        return xaireErr("(= dst (op ...)) requires dst and op");
      } else {
        const dr = xaireParseDsts(nth(1n, form));
        const opform = nth(2n, form);
        const clauses = tail(tail(tail(form)));
        if (al_truthy(xaireErrP(dr))) {
          return dr;
        } else if ((!(pairp(opform) && al_truthy(xaireProperListP(opform))))) {
          return xaireErr("expected (op ...) in =");
        } else {
          const op = xaireIdentStr(head(opform));
          const ar = ((op === null) ? xaireErr("empty op") : xaireParseOpArgs(op, tail(opform)));
          const cr = xaireParseClauses(clauses, null, null, null);
          if (al_truthy(xaireErrP(ar))) {
            return ar;
          } else if (al_truthy(xaireErrP(cr))) {
            return cr;
          } else {
            const ci = tail(cr);
            return xaireOk([xaireInstTag(head(opform), op), tail(dr), op, tail(ar), nth(0n, ci), nth(1n, ci), nth(2n, ci)]);
          }
        }
      }
    } else {
      const split = xaireSplitTailClauses(reverse(tail(form)), null);
      const rawArgs = head(split);
      const clauses = tail(split);
      const ar = ((hd === null) ? xaireErr("empty op") : xaireParseOpArgs(hd, rawArgs));
      const cr = xaireParseClauses(clauses, null, null, null);
      if (al_truthy(xaireErrP(ar))) {
        return ar;
      } else if (al_truthy(xaireErrP(cr))) {
        return cr;
      } else {
        const ci = tail(cr);
        return xaireOk([xaireInstTag(head(form), hd), null, hd, tail(ar), nth(0n, ci), nth(1n, ci), nth(2n, ci)]);
      }
    }
  }
}

/** Splits flat ungrouped `switch` arms from the mandatory `(default target)` clause. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireSplitSwitchFlat(xs, acc) {
  if ((xs === null)) {
    return xaireErr("switch missing (default ...)");
  } else if (al_truthy(xaireDefaultClauseP(head(xs)))) {
    return xaireOk([reverse(acc), head(xs), tail(xs)]);
  } else {
    return xaireSplitSwitchFlat(tail(xs), cons(head(xs), acc));
  }
}

/** Parses a block terminator (`br`, `jump`, `switch`, `ret`, `tailcall*`, `h.catch-ret`, `trap`, `h.case`, `unreachable`). */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseTerm(form) {
  if ((!(pairp(form) && al_truthy(xaireProperListP(form))))) {
    return xaireErr("malformed terminator");
  } else {
    const op = xaireIdentStr(head(form));
    if ((op === null)) {
      return xaireErr("empty terminator op");
    } else if (al_equal(op, "br")) {
      const raw = tail(form);
      if ((xaireListLen(raw) < 3n)) {
        return xaireErr("br requires cond and 2 targets");
      } else {
        const cnd = xaireParseOperand(nth(0n, raw));
        const b1 = xaireParseBlkRef(nth(1n, raw));
        const b2 = xaireParseBlkRef(nth(2n, raw));
        const cr = xaireParseClauses(tail(tail(tail(raw))), null, null, null);
        if (al_truthy(xaireErrP(cnd))) {
          return cnd;
        } else if (al_truthy(xaireErrP(b1))) {
          return b1;
        } else if (al_truthy(xaireErrP(b2))) {
          return b2;
        } else if (al_truthy(xaireErrP(cr))) {
          return cr;
        } else {
          return xaireOk([xaireInstTag(head(form), op), op, [tail(cnd), tail(b1), tail(b2)]]);
        }
      }
    } else if (al_equal(op, "jump")) {
      const raw = tail(form);
      if ((raw === null)) {
        return xaireErr("jump requires target");
      } else {
        const split = xaireSplitTailClauses(reverse(tail(raw)), null);
        const ra = cons(head(raw), head(split));
        const cr = xaireParseClauses(tail(split), null, null, null);
        const br1 = (
          ((xaireListLen(ra) === 1n) && pairp(head(ra)))
            ? xaireParseBlkRef(head(ra))
            : (() => {
              const bn = xaireIdentStr(head(ra));
              const ar = xaireParseBlkRefArgs(tail(ra), null);
              if ((bn === null)) {
                return xaireErr("invalid jump target");
              } else if (al_truthy(xaireErrP(ar))) {
                return ar;
              } else {
                return xaireOk([sym("blk-ref"), bn, tail(ar)]);
              }
            })()
        );
        if (al_truthy(xaireErrP(br1))) {
          return br1;
        } else if (al_truthy(xaireErrP(cr))) {
          return cr;
        } else {
          return xaireOk([xaireInstTag(head(form), op), op, [tail(br1)], nth(2n, tail(cr))]);
        }
      }
    } else if (al_equal(op, "switch")) {
      const raw = tail(form);
      if ((xaireListLen(raw) < 2n)) {
        return xaireErr("switch requires value, arms, default");
      } else {
        const vr = xaireParseOperand(head(raw));
        const rest = tail(raw);
        if (al_truthy(xaireErrP(vr))) {
          return vr;
        } else {
          const r1 = head(rest);
          if ((al_truthy(xaireGroupedSwArmsP(r1)) &&
            (xaireListLen(rest) >= 2n) &&
            al_truthy(xaireDefaultClauseP(nth(1n, rest))))) {
            const ar = xaireParseSwArms(r1, null);
            const dr = xaireParseBlkRef(nth(1n, nth(1n, rest)));
            if (al_truthy(xaireErrP(ar))) {
              return ar;
            } else if (al_truthy(xaireErrP(dr))) {
              return dr;
            } else {
              return xaireOk([xaireInstTag(head(form), op), op, cons(tail(vr), xaireAppend(tail(ar), [tail(dr)]))]);
            }
          } else {
            const sr = xaireSplitSwitchFlat(rest, null);
            if (al_truthy(xaireErrP(sr))) {
              return sr;
            } else {
              const si = tail(sr);
              const ar = xaireParseSwArms(nth(0n, si), null);
              const dr = xaireParseBlkRef(nth(1n, nth(1n, si)));
              if (al_truthy(xaireErrP(ar))) {
                return ar;
              } else if (al_truthy(xaireErrP(dr))) {
                return dr;
              } else {
                return xaireOk([xaireInstTag(head(form), op), op, cons(tail(vr), xaireAppend(tail(ar), [tail(dr)]))]);
              }
            }
          }
        }
      }
    } else {
      const split = xaireSplitTailClauses(reverse(tail(form)), null);
      const ar = xaireParseOpArgs(op, head(split));
      const cr = xaireParseClauses(tail(split), null, null, null);
      if (al_truthy(xaireErrP(ar))) {
        return ar;
      } else if (al_truthy(xaireErrP(cr))) {
        return cr;
      } else {
        return xaireOk([xaireInstTag(head(form), op), op, tail(ar), nth(2n, tail(cr))]);
      }
    }
  }
}

/** Parses a block's instruction sequence and final terminator, rejecting empty blocks without a terminator. */
/** @param {XaaeAnyList} xs @param {XaaeAnyList} acc @returns {XaaeParseRes} */
function xaireParseBlkBody(xs, acc) {
  if ((xs === null)) {
    return xaireErr("block missing terminator");
  } else if ((tail(xs) === null)) {
    const tr = xaireParseTerm(head(xs));
    if (al_truthy(xaireErrP(tr))) {
      return tr;
    } else {
      return xaireOk(cons(reverse(acc), tail(tr)));
    }
  } else {
    const ir = xaireParseInst(head(xs));
    if (al_truthy(xaireErrP(ir))) {
      return ir;
    } else {
      return xaireParseBlkBody(tail(xs), cons(tail(ir), acc));
    }
  }
}

/** Parses `(block name (params...) [(attrs ...)] insts... term)` into a `blk` record with a vector of instructions. */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseBlock(form) {
  if ((!(pairp(form) && al_truthy(xaireProperListP(form)) && (xaireListLen(form) >= 4n)))) {
    return xaireErr("malformed block");
  } else {
    const hd = xaireIdentStr(head(form));
    const bname = xaireIdentStr(nth(1n, form));
    const pforms = nth(2n, form);
    const rest = tail(tail(tail(form)));
    if ((!(al_equal(hd, "block")))) {
      return xaireErr("expected (block ...)");
    } else if ((bname === null)) {
      return xaireErr("invalid block name");
    } else if ((!al_truthy(xaireProperListP(pforms)))) {
      return xaireErr("block params must be list");
    } else {
      const pr = xaireParseParamsLoop(pforms, null);
      if (al_truthy(xaireErrP(pr))) {
        return pr;
      } else {
        const hasAttrs = (
          pairp(rest)
            ? (
              pairp(head(rest))
                ? (
                  al_truthy(xaireProperListP(head(rest)))
                    ? al_equal(xaireIdentStr(head(head(rest))), "attrs")
                    : null
                )
                : null
            )
            : null
        );
        const body = (al_truthy(hasAttrs) ? tail(rest) : rest);
        const br1 = xaireParseBlkBody(body, null);
        if (al_truthy(xaireErrP(br1))) {
          return br1;
        } else {
          return xaireOk([sym("blk"), bname, tail(pr), xaireListToVec(head(tail(br1))), tail(tail(br1))]);
        }
      }
    }
  }
}

/** Records declared parameter types into a function's `valtypes` map for width-sensitive AIR-L ops. */
/** @param {XaaeAnyList} params @param {XaaeStrMap} valtypes @returns {XaaeStrMap} */
function xaireRegParamsTypes(params, valtypes) {
  if ((params === null)) {
    return valtypes;
  } else {
    const p = head(params);
    return xaireRegParamsTypes(tail(params), mapPut(valtypes, nth(0n, p), nth(1n, p)));
  }
}

/** Records declared SSA destination types into a function's `valtypes` map. */
/** @param {XaaeAnyList} dsts @param {string} op @param {XaaeAnyList} args @param {XaaeStrMap} valtypes @returns {XaaeStrMap} */
function xaireRegDstsTypes(dsts, op, args, valtypes) {
  if ((dsts === null)) {
    return valtypes;
  } else {
    const d = head(dsts);
    const dname = nth(0n, d);
    const __th_1 = d;
    const __th_2 = nth(1n, __th_1);
    const __th_3 = mapPut(valtypes, dname, __th_2);
    return xaireRegDstsTypes(tail(dsts), op, args, __th_3);
  }
}

/** Walks a block's instruction vector to register all SSA destination types in `valtypes`. */
/** @param {XaaeAnyVec} insts @param {bigint} i @param {bigint} n @param {XaaeStrMap} valtypes @returns {XaaeStrMap} */
function xaireRegInstsTypes(insts, i, n, valtypes) {
  if ((i >= n)) {
    return valtypes;
  } else {
    const ins = al_vec_ref(insts, i);
    return xaireRegInstsTypes(insts, al_wrap((i + 1n)), n, xaireRegDstsTypes(nth(1n, ins), nth(2n, ins), nth(3n, ins), valtypes));
  }
}

/** Parses all basic blocks of a function into a block list, tracking the entry block name and accumulated `valtypes`. */
/** @param {XaaeAnyList} bforms @param {XaaeAnyList} blksRev @param {unknown} firstBlk @param {XaaeStrMap} valtypes @returns {XaaeParseRes} */
function xaireParseBlocksLoop(bforms, blksRev, firstBlk, valtypes) {
  if ((bforms === null)) {
    return xaireOk([reverse(blksRev), firstBlk, valtypes]);
  } else {
    const br1 = xaireParseBlock(head(bforms));
    if (al_truthy(xaireErrP(br1))) {
      return br1;
    } else {
      const blk = tail(br1);
      const bn = nth(1n, blk);
      const fb = ((firstBlk === null) ? bn : firstBlk);
      const vt1 = xaireRegParamsTypes(nth(2n, blk), valtypes);
      const insts = nth(3n, blk);
      const vt2 = xaireRegInstsTypes(insts, 0n, al_len(insts), vt1);
      return xaireParseBlocksLoop(tail(bforms), cons(blk, blksRev), fb, vt2);
    }
  }
}

/** Parses `(func name (params...) [-> (rets...)] [(attrs ...)] blocks...)` into a compiled `fn` vector. */
/** @param {unknown} form @returns {XaaeParseRes} */
function xaireParseFunc(form) {
  if ((!(pairp(form) && al_truthy(xaireProperListP(form)) && (xaireListLen(form) >= 4n)))) {
    return xaireErr("malformed func");
  } else {
    const hd = xaireIdentStr(head(form));
    const fname = xaireIdentStr(nth(1n, form));
    const pforms = nth(2n, form);
    const afterP = tail(tail(tail(form)));
    if ((!(al_equal(hd, "func")))) {
      return xaireErr("expected (func ...)");
    } else if ((fname === null)) {
      return xaireErr("invalid func name");
    } else if ((!al_truthy(xaireProperListP(pforms)))) {
      return xaireErr("func params must be list");
    } else {
      const pr = xaireParseParamsLoop(pforms, null);
      if (al_truthy(xaireErrP(pr))) {
        return pr;
      } else {
        const hasArrow = (pairp(afterP) && al_equal(xaireIdentStr(head(afterP)), "->"));
        const rr = (
          al_truthy(hasArrow)
            ? (
              (pairp(tail(afterP)) && al_truthy(xaireProperListP(nth(1n, afterP))))
                ? xaireParseRetsLoop(nth(1n, afterP), null)
                : xaireErr("-> must be followed by return types")
            )
            : xaireOk(null)
        );
        const body0 = (al_truthy(hasArrow) ? tail(tail(afterP)) : afterP);
        if (al_truthy(xaireErrP(rr))) {
          return rr;
        } else {
          const hasAttrs = (
            pairp(body0)
              ? (
                pairp(head(body0))
                  ? (
                    al_truthy(xaireProperListP(head(body0)))
                      ? al_equal(xaireIdentStr(head(head(body0))), "attrs")
                      : null
                  )
                  : null
              )
              : null
          );
          const bforms = (al_truthy(hasAttrs) ? tail(body0) : body0);
          if ((bforms === null)) {
            return xaireErr("func requires at least one block");
          } else {
            const br1 = xaireParseBlocksLoop(bforms, null, null, xaireRegParamsTypes(tail(pr), new Map()));
            if (al_truthy(xaireErrP(br1))) {
              return br1;
            } else {
              const bi = tail(br1);
              return xaireOk([
                sym("fn"),
                fname,
                tail(pr),
                tail(rr),
                null,
                nth(1n, bi),
                nth(2n, bi),
                (al_truthy(hasAttrs) ? tail(head(body0)) : null),
                null,
                -1n,
                nth(0n, bi),
                null,
                null
              ]);
            }
          }
        }
      }
    }
  }
}

/** Checks that a data payload element is an integer byte in 0..255. */
/** @param {unknown} x @returns {boolean} */
function xaireByteIntP(x) {
  return (numberp(x) && (al_bool((!f64p(x))) && (al_bool((x >= 0n)) && al_bool((x <= 255n)))));
}

/** Validates that a list contains only integer byte values 0..255. */
/** @param {unknown} xs @returns {boolean} */
function xaireByteListOkP(xs) {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if (al_truthy(xaireByteIntP(head(xs)))) {
      return xaireByteListOkP(tail(xs));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Validates and extracts byte elements 0..255 from a vector data payload. */
/** @param {XaaeAnyVec} v @param {bigint} i @param {bigint} n @param {XaaeIntList} acc */
function xaireByteVecToList(v, i, n, acc) {
  if ((i >= n)) {
    return [true, reverse(acc)];
  } else {
    const b = al_vec_ref(v, i);
    if (al_truthy(xaireByteIntP(b))) {
      return xaireByteVecToList(v, al_wrap((i + 1n)), n, cons(b, acc));
    } else {
      return [null, "invalid byte in vector"];
    }
  }
}

/** Accepts either a list or vector of bytes 0..255 for `bytes` and `raw` data declarations. */
/** @param {unknown} payload */
function xaireExtractByteList(payload) {
  if (al_truthy(xaireByteListOkP(payload))) {
    return [true, payload];
  } else if (vecp(payload)) {
    return xaireByteVecToList(payload, 0n, al_len(payload), null);
  } else {
    return [null, "expected list or vector of bytes 0..255"];
  }
}

/** Converts a list of byte integers into a host byte-string. */
/** @param {XaaeIntList} bs @param {XaaeStrList} acc @returns {string} */
function xaireByteListToStrLoop(bs, acc) {
  if ((bs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaireByteListToStrLoop(tail(bs), cons(bytesByte(head(bs)), acc));
  }
}

/** Encodes a host string as a NUL-terminated list of byte integers for `raw` data materialization. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {XaaeIntList} acc @returns {XaaeIntList} */
function xaireStrToCbytesLoop(s, i, n, acc) {
  if ((i >= n)) {
    return reverse(cons(0n, acc));
  } else {
    return xaireStrToCbytesLoop(s, al_wrap((i + 1n)), n, cons(al_at(s, i), acc));
  }
}

/** Resolves a `(data label kind payload)` declaration into its runtime value or deferred `xaire-raw-bytes` buffer. */
/** @param {string} kind @param {unknown} payload */
function xaireResolveDataVal(kind, payload) {
  if (al_equal(kind, "string")) {
    return [true, (stringp(payload) ? payload : al_str(payload))];
  } else if (al_equal(kind, "bytes")) {
    if (stringp(payload)) {
      return [true, payload];
    } else {
      const [ok, bs] = xaireExtractByteList(payload);
      if ((ok === null)) {
        return [null, ("invalid bytes payload: " + bs)];
      } else {
        return [true, xaireByteListToStrLoop(bs, null)];
      }
    }
  } else if (al_equal(kind, "raw")) {
    if ((numberp(payload) && (!f64p(payload)))) {
      return [true, xaireMkI64(payload)];
    } else if (stringp(payload)) {
      return [true, [sym("xaire-raw-bytes"), xaireStrToCbytesLoop(payload, 0n, al_len(payload), null)]];
    } else {
      const [ok, bs] = xaireExtractByteList(payload);
      if ((ok === null)) {
        return [null, ("invalid raw payload: " + bs)];
      } else {
        return [true, [sym("xaire-raw-bytes"), bs]];
      }
    }
  } else if (al_equal(kind, "symbol")) {
    return [true, (symbolp(payload) ? payload : stringToSymbol(al_str(payload)))];
  } else if (al_equal(kind, "bigint")) {
    if ((numberp(payload) && (!f64p(payload)))) {
      return [true, payload];
    } else if (stringp(payload)) {
      const iv = xaireParseIntStr(payload);
      if (numberp(iv)) {
        return [true, iv];
      } else {
        return [null, ("invalid bigint payload: " + payload)];
      }
    } else {
      return [null, "invalid bigint payload"];
    }
  } else if (al_equal(kind, "f64")) {
    if (f64p(payload)) {
      return [true, payload];
    } else if (numberp(payload)) {
      return [true, f64(payload)];
    } else if ((stringp(payload) || symbolp(payload))) {
      const s = (symbolp(payload) ? symbolToString(payload) : payload);
      const fv = xaireParseF64Str(s);
      if (f64p(fv)) {
        return [true, fv];
      } else {
        return [null, ("invalid f64 payload: " + s)];
      }
    } else {
      return [null, "invalid f64 payload"];
    }
  } else if (al_equal(kind, "vec")) {
    return [true, (vecp(payload) ? payload : ((payload === null) ? [] : (al_truthy(xaireProperListP(payload)) ? xaireListToVec(payload) : [payload])))];
  } else if (al_equal(kind, "pair")) {
    return [true, payload];
  } else {
    return [true, payload];
  }
}

/** Parses top-level `(air-module ...)` items (`attrs`, `data`, `func`) into data/function maps and declaration order. */
/** @param {XaaeAnyList} items @param {XaaeStrMap} dataMap @param {XaaeStrMap} fnMap @param {XaaeStrList} fnOrder @returns {XaaeParseRes} */
function xaireParseModItems(items, dataMap, fnMap, fnOrder) {
  if ((items === null)) {
    return xaireOk([dataMap, fnMap, reverse(fnOrder)]);
  } else {
    const it = head(items);
    if ((!(pairp(it) && al_truthy(xaireProperListP(it))))) {
      return xaireErr("malformed module item");
    } else {
      const hd = xaireIdentStr(head(it));
      if (al_equal(hd, "attrs")) {
        return xaireParseModItems(tail(items), dataMap, fnMap, fnOrder);
      } else if (al_equal(hd, "data")) {
        if ((!(xaireListLen(it) === 4n))) {
          return xaireErr("(data LABEL KIND PAYLOAD) expects 3 args");
        } else {
          const lbl = xaireIdentStr(nth(1n, it));
          const kind = xaireIdentStr(nth(2n, it));
          const pl = nth(3n, it);
          if (((lbl === null) || (kind === null))) {
            return xaireErr("invalid data label/kind");
          } else {
            const [ok, dv] = xaireResolveDataVal(kind, pl);
            if ((ok === null)) {
              return xaireErr(dv);
            } else {
              return xaireParseModItems(tail(items), mapPut(dataMap, lbl, dv), fnMap, fnOrder);
            }
          }
        }
      } else if (al_equal(hd, "func")) {
        const fr = xaireParseFunc(it);
        if (al_truthy(xaireErrP(fr))) {
          return fr;
        } else {
          const fn = tail(fr);
          return xaireParseModItems(tail(items), dataMap, mapPut(fnMap, al_at(fn, 1n), fn), cons(al_at(fn, 1n), fnOrder));
        }
      } else {
        return xaireErr(("unknown module item " + (stringp(hd) ? hd : "")));
      }
    }
  }
}

/** Parses a full AIR-H/AIR-L module string into a `mod` record, reporting syntax or schema errors without crashing. */
/** @param {unknown} src @returns {XaaeParseRes} */
function xaireParseModule(src) {
  if ((!stringp(src))) {
    return xaireErr("expected string AIR source");
  } else {
    const pr = xaireSafeParseLisp(src);
    if (al_truthy(xaireErrP(pr))) {
      return pr;
    } else {
      const forms = tail(pr);
      if ((forms === null)) {
        return xaireErr("empty AIR source");
      } else if (pairp(tail(forms))) {
        return xaireErr("expected single (air-module ...) form");
      } else {
        const m = head(forms);
        if ((!(pairp(m) &&
          al_truthy(xaireProperListP(m)) &&
          (xaireListLen(m) >= 2n) &&
          al_equal(xaireIdentStr(head(m)), "air-module")))) {
          return xaireErr("expected (air-module NAME ...)");
        } else {
          const ir = xaireParseModItems(tail(tail(m)), new Map(), new Map(), null);
          if (al_truthy(xaireErrP(ir))) {
            return ir;
          } else {
            const info = tail(ir);
            return xaireOk([sym("mod"), xaireIdentStr(nth(1n, m)), nth(0n, info), nth(1n, info), nth(2n, info)]);
          }
        }
      }
    }
  }
}

/** Engine state is private to the interpreter; AIR values never observe this representation. */
/** @typedef {readonly unknown[]} XaaeState */

/** Reads slot 0 of engine state: the currently executing function record. */
// macro
function xaireStFn(st) {
  return [sym("vec-ref"), st, 0n];
}

/** Reads slot 1 of engine state: the currently executing basic block record. */
// macro
function xaireStBlk(st) {
  return [sym("vec-ref"), st, 1n];
}

/** Reads slot 2 of engine state: the instruction index within the current block. */
// macro
function xaireStPc(st) {
  return [sym("vec-ref"), st, 2n];
}

/** Reads slot 3 of engine state: the SSA variable environment map (plus symbol-keyed MV result-count tables). */
// macro
function xaireStEnv(st) {
  return [sym("vec-ref"), st, 3n];
}

/** Reads slot 4 of engine state: the explicit call-return frame stack. */
// local
/** @param {XaaeState} st @returns {XaaeAnyList} */
function xaireStCstk(st) {
  return al_vec_ref(st, 4n);
}

/** Reads slot 5 of engine state: the dynamic `h.catch.enter` handler stack. */
// local
/** @param {XaaeState} st @returns {XaaeAnyList} */
function xaireStKstk(st) {
  return al_vec_ref(st, 5n);
}

/** Reads slot 6 of engine state: the active arena stack of `(gen-id . owner-fid)` pairs. */
// macro
function xaireStAstk(st) {
  return [sym("vec-ref"), st, 6n];
}

/** Reads slot 7 of engine state: the next monotonic arena generation counter. */
// macro
function xaireStNgen(st) {
  return [sym("vec-ref"), st, 7n];
}

/** Reads slot 8 of engine state: the map of exited/dead arena generations for UAF detection. */
// macro
function xaireStDgen(st) {
  return [sym("vec-ref"), st, 8n];
}

/** Reads slot 9 of engine state: the map from 8-byte aligned heap addresses to owning arena generations. */
// local
/** @param {XaaeState} st @returns {XaaeIntMap} */
function xaireStAgen(st) {
  return al_vec_ref(st, 9n);
}

/** Reads slot 10 of engine state: the virtual memory map of 8-byte aligned addresses to words. */
// macro
function xaireStMem(st) {
  return [sym("vec-ref"), st, 10n];
}

/** Reads slot 11 of engine state: the virtual heap bump pointer. */
// local
/** @param {XaaeState} st */
function xaireStHp(st) {
  return al_vec_ref(st, 11n);
}

/** Reads slot 12 of engine state: the simulated Thread Context slot map. */
// macro
function xaireStTc(st) {
  return [sym("vec-ref"), st, 12n];
}

/** Reads slot 13 of engine state: remaining execution fuel before trapping with `fuel`. */
// macro
function xaireStFuel(st) {
  return [sym("vec-ref"), st, 13n];
}

/** Reads slot 14 of engine state: the monotonic cycle counter returned by `l.cycles`. */
// local
/** @param {XaaeState} st */
function xaireStCyc(st) {
  return al_vec_ref(st, 14n);
}

/** Reads slot 15 of engine state: the module `(data ...)` label-to-value map. */
// macro
function xaireStData(st) {
  return [sym("vec-ref"), st, 15n];
}

/** Reads slot 16 of engine state: the module function-name-to-record map. */
// macro
function xaireStFmap(st) {
  return [sym("vec-ref"), st, 16n];
}

/** Reads slot 17 of engine state: the `--check-facts` dynamic verification toggle. */
// macro
function xaireStChkf(st) {
  return [sym("vec-ref"), st, 17n];
}

/** Reads slot 18 of engine state: the next monotonic call frame id counter. */
// local
/** @param {XaaeState} st @returns {bigint} */
function xaireStNfid(st) {
  return al_vec_ref(st, 18n);
}

/** Reads slot 19 of engine state: the current call frame id used to scope catch/arena frames and O(1) TCO. */
// local
/** @param {XaaeState} st @returns {bigint} */
function xaireStCfid(st) {
  return al_vec_ref(st, 19n);
}

/** Reads slot 20 of engine state: the map from heap allocation base addresses to byte sizes for evacuation. */
// local
/** @param {XaaeState} st @returns {XaaeIntMap} */
function xaireStAsize(st) {
  return al_vec_ref(st, 20n);
}

/** Reads slot 21 of engine state: the active closure value exposed by `l.clo.self`. */
// local
/** @param {XaaeState} st */
function xaireStCurClo(st) {
  return al_vec_ref(st, 21n);
}

/** Advances engine state to the next block/PC/environment while decrementing fuel and incrementing cycles by 1. */
// local
/** @param {XaaeState} st @param {readonly unknown[]} fn @param {readonly unknown[]} blk @param {bigint} pc @param {XaaeEnvMap} env @returns {XaaeState} */
function xaireStWithPc(st, fn, blk, pc, env) {
  return [
    fn,
    blk,
    pc,
    env,
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n),
    al_vec_ref(st, 6n),
    al_vec_ref(st, 7n),
    al_vec_ref(st, 8n),
    al_vec_ref(st, 9n),
    al_vec_ref(st, 10n),
    al_vec_ref(st, 11n),
    al_vec_ref(st, 12n),
    (al_vec_ref(st, 13n) - 1n),
    (al_vec_ref(st, 14n) + 1n),
    al_vec_ref(st, 15n),
    al_vec_ref(st, 16n),
    al_vec_ref(st, 17n),
    al_vec_ref(st, 18n),
    al_vec_ref(st, 19n),
    al_vec_ref(st, 20n),
    al_vec_ref(st, 21n)
  ];
}

/** Updates engine state after a memory, heap, or TC mutation while charging the operation's fuel cost. */
// local
/** @param {XaaeState} st @param {bigint} pc @param {XaaeEnvMap} env @param {XaaeIntMap} agen @param {XaaeMemMap} mem @param {unknown} hp @param {XaaeMemMap} tc @param {unknown} fuelCost @param {XaaeIntMap} asize @returns {XaaeState} */
function xaireStWithMem(st, pc, env, agen, mem, hp, tc, fuelCost, asize) {
  return [
    al_vec_ref(st, 0n),
    al_vec_ref(st, 1n),
    pc,
    env,
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n),
    al_vec_ref(st, 6n),
    al_vec_ref(st, 7n),
    al_vec_ref(st, 8n),
    agen,
    mem,
    hp,
    tc,
    (al_vec_ref(st, 13n) - fuelCost),
    (al_vec_ref(st, 14n) + fuelCost),
    al_vec_ref(st, 15n),
    al_vec_ref(st, 16n),
    al_vec_ref(st, 17n),
    al_vec_ref(st, 18n),
    al_vec_ref(st, 19n),
    asize,
    al_vec_ref(st, 21n)
  ];
}

/** Unwraps an integer/pointer operand or returns a `type` trap naming the instruction. */
/** @param {unknown} v @param {string} op */
function xaireReqInt(v, op) {
  const n = xaireUnwrapInt(v);
  if (numberp(n)) {
    return [true, n];
  } else {
    return [null, [sym("trap"), "type", (op + ": expected integer/ptr, got " + xaireFormatVal(v))]];
  }
}

/** Unwraps an f64 operand or returns a `type` trap naming the instruction. */
/** @param {unknown} v @param {string} op */
function xaireReqF64(v, op) {
  const x = xaireUnwrapF64(v);
  if (f64p(x)) {
    return [true, x];
  } else {
    return [null, [sym("trap"), "type", (op + ": expected f64, got " + xaireFormatVal(v))]];
  }
}

/** Evaluates a parsed AIR operand via dense O(1) register-file indexing, preserving bound nil and operand traps. */
// local
/** @param {XaaeAnyList} op @param {XaaeEnvMap} env @param {XaaeStrMap} modData @param {XaaeStrMap} valtypes */
function xaireEvalOp(op, env, modData, valtypes) {
  switch (head(op)) {
    case sym("var"):
    {
      const r1 = tail(op);
      const nm = head(r1);
      const v = (
        vecp(env)
          ? (() => {
            const r2 = tail(r1);
            const sl = (pairp(r2) ? head(r2) : al_map_get_or(al_at(env, 1n), nm, -1n));
            if ((sl >= 2n)) {
              return al_at(env, sl);
            } else {
              return xaireMissingOperand;
            }
          })()
          : al_map_get_or(env, nm, xaireMissingOperand)
      );
      if (al_eq(v, xaireMissingOperand)) {
        return [null, [sym("trap"), "user", ("undefined SSA variable: " + nm)]];
      } else {
        return [true, v];
      }
    }
    case sym("imm-i"):
    {
      return [true, xaireMkI64(head(tail(op)))];
    }
    case sym("imm-f"):
    {
      return [true, xaireMkF64(head(tail(op)))];
    }
    case sym("imm-nil"):
    {
      return [true, null];
    }
    case sym("imm-t"):
    {
      return [true, true];
    }
    case sym("imm-sym"):
    {
      return [true, stringToSymbol(head(tail(op)))];
    }
    case sym("imm-str"):
    case sym("imm-quote"):
    {
      return [true, head(tail(op))];
    }
    case sym("imm-data"):
    {
      const lbl = head(tail(op));
      const v = al_map_get_or(modData, lbl, xaireMissingOperand);
      if (al_eq(v, xaireMissingOperand)) {
        return [null, [sym("trap"), "user", ("unknown data label: " + lbl)]];
      } else {
        return [true, v];
      }
    }
    default:
    {
      return [null, [sym("trap"), "user", ("cannot evaluate operand " + formatSexp(op))]];
    }
  }
}

/** Collects long operand lists without growing the host stack, trapping at the first undefined operand. */
// local
/** @param {XaaeAnyList} ops @param {XaaeEnvMap} env @param {XaaeStrMap} modData @param {XaaeStrMap} valtypes @param {XaaeAnyList} acc */
function xaireEvalOpsLoop(ops, env, modData, valtypes, acc) {
  if ((ops === null)) {
    return [true, reverse(acc)];
  } else {
    const [ok, v] = xaireEvalOp(head(ops), env, modData, valtypes);
    if ((ok === null)) {
      return [null, v];
    } else {
      return xaireEvalOpsLoop(tail(ops), env, modData, valtypes, cons(v, acc));
    }
  }
}

/** Build the common zero-, one- and two-operand lists directly, preserving left-to-right traps. */
// local
/** @param {XaaeAnyList} ops @param {XaaeEnvMap} env @param {XaaeStrMap} modData @param {XaaeStrMap} valtypes */
function xaireEvalOps(ops, env, modData, valtypes) {
  if ((ops === null)) {
    return [true, null];
  } else {
    const [ok, a] = xaireEvalOp(head(ops), env, modData, valtypes);
    if ((ok === null)) {
      return [null, a];
    } else {
      const rest = tail(ops);
      if ((rest === null)) {
        return [true, [a]];
      } else {
        const [ok2, b] = xaireEvalOp(head(rest), env, modData, valtypes);
        if ((ok2 === null)) {
          return [null, b];
        } else {
          const tail_2 = tail(rest);
          if ((tail_2 === null)) {
            return [true, [a, b]];
          } else {
            return xaireEvalOpsLoop(tail_2, env, modData, valtypes, [b, a]);
          }
        }
      }
    }
  }
}

/** Determines an operand's static AIR type from `valtypes` (or immediate tag) for width-sensitive ops like `l.sext`/`l.store`. */
/** @param {XaaeAnyList} op @param {XaaeStrMap} valtypes */
function xaireOpValType(op, valtypes) {
  const tag = head(op);
  if (al_eq(tag, sym("var"))) {
    return al_map_get_or(valtypes, nth(1n, op), "val");
  } else if (al_eq(tag, sym("imm-i"))) {
    return "i64";
  } else if (al_eq(tag, sym("imm-f"))) {
    return "f64";
  } else {
    return "val";
  }
}

/** Writes parameter bindings in place into a thawed register-file `!vec` with arity checking. */
// local
/** @param {XaaeAnyList} params @param {XaaeAnyList} vals @param {readonly unknown[]} regs @param {string} ctx @unique regs: (!vec any) */
function xaireBindParamsMut(params, vals, regs, ctx) {
  if (((params === null) && (vals === null))) {
    return [true, regs];
  } else if (((params === null) || (vals === null))) {
    return [null, [sym("trap"), "arity", (ctx + ": parameter arity mismatch")]];
  } else {
    const p = head(params);
    const sl = nth(3n, p);
    return xaireBindParamsMut(tail(params), tail(vals), ((sl >= 2n) ? mapPut(regs, sl, head(vals)) : regs), ctx);
  }
}

/** Writes parameter bindings into a string-keyed environment map in O(arity) with zero vector copies. */
// local
/** @param {XaaeAnyList} params @param {XaaeAnyList} vals @param {ReadonlyMap<unknown, unknown>} env @param {string} ctx */
function xaireBindParamsMap(params, vals, env, ctx) {
  if (((params === null) && (vals === null))) {
    return [true, env];
  } else if (((params === null) || (vals === null))) {
    return [null, [sym("trap"), "arity", (ctx + ": parameter arity mismatch")]];
  } else {
    return xaireBindParamsMap(tail(params), tail(vals), mapPut(env, head(head(params)), head(vals)), ctx);
  }
}

/** Binds all parameter names to argument values in parallel before fact checks so cross-param `(len-of ...)` sees new bindings. */
// local
/** @param {XaaeAnyList} params @param {XaaeAnyList} vals @param {XaaeEnvMap} env @param {string} ctx */
function xaireBindParamsEnv(params, vals, env, ctx) {
  if (((params === null) && (vals === null))) {
    return [true, env];
  } else if (((params === null) || (vals === null))) {
    return [null, [sym("trap"), "arity", (ctx + ": parameter arity mismatch")]];
  } else if (vecp(env)) {
    return xaireBindParamsMut(params, vals, xaireThawRegs(env), ctx);
  } else {
    return xaireBindParamsMap(params, vals, env, ctx);
  }
}

/** Runs `--check-facts` assertions on every parameter after the full parameter environment has been bound. */
/** @param {XaaeAnyList} params @param {XaaeEnvMap} env @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {string} ctx */
function xaireCheckParamsFacts(params, env, deadGens, mem, ctx) {
  if ((params === null)) {
    return [true, null];
  } else {
    const p = head(params);
    const nm = nth(0n, p);
    const facts = nth(2n, p);
    if ((facts === null)) {
      return xaireCheckParamsFacts(tail(params), env, deadGens, mem, ctx);
    } else {
      const pv = (vecp(env) ? al_at(env, nth(3n, p)) : al_map_get_or(env, nm, xaireMissingOperand));
      const [ok, err] = xaireCheckFactsList(pv, facts, env, deadGens, mem, (ctx + " param " + nm));
      if ((ok === null)) {
        return [null, err];
      } else {
        return xaireCheckParamsFacts(tail(params), env, deadGens, mem, ctx);
      }
    }
  }
}

/** Binds function or block parameters with arity checking and optional `--check-facts` verification. */
/** @param {XaaeAnyList} params @param {XaaeAnyList} vals @param {XaaeEnvMap} env @param {boolean} chkFacts @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {string} ctx */
function xaireBindParamsLoop(params, vals, env, chkFacts, deadGens, mem, ctx) {
  const [ok, nenv] = xaireBindParamsEnv(params, vals, env, ctx);
  if ((ok === null)) {
    return [null, nenv];
  } else if ((chkFacts === null)) {
    return [true, nenv];
  } else {
    const [ok2, err] = xaireCheckParamsFacts(params, nenv, deadGens, mem, ctx);
    if ((ok2 === null)) {
      return [null, err];
    } else {
      return [true, nenv];
    }
  }
}

/** Writes multi-destination bindings into a thawed register-file `!vec` in place. */
// local
/** @param {XaaeAnyList} dsts @param {XaaeAnyList} vals @param {readonly unknown[]} regs @param {string} ctx @unique regs: (!vec any) */
function xaireBindDstsMut(dsts, vals, regs, ctx) {
  if ((dsts === null)) {
    return [true, regs];
  } else if ((vals === null)) {
    return [null, [sym("trap"), "arity", (ctx + ": missing return value")]];
  } else {
    const sl = nth(2n, head(dsts));
    return xaireBindDstsMut(tail(dsts), tail(vals), ((sl >= 2n) ? mapPut(regs, sl, head(vals)) : regs), ctx);
  }
}

/** Writes multi-destination bindings into a string-keyed environment map in O(k). */
// local
/** @param {XaaeAnyList} dsts @param {XaaeAnyList} vals @param {ReadonlyMap<unknown, unknown>} env @param {string} ctx */
function xaireBindDstsMap(dsts, vals, env, ctx) {
  if ((dsts === null)) {
    return [true, env];
  } else if ((vals === null)) {
    return [null, [sym("trap"), "arity", (ctx + ": missing return value")]];
  } else {
    return xaireBindDstsMap(tail(dsts), tail(vals), mapPut(env, head(head(dsts)), head(vals)), ctx);
  }
}

/** Binds instruction SSA destinations to result values and checks trailing `(facts ...)` on dst0 only. */
// local
/** @param {XaaeAnyList} dsts @param {XaaeAnyList} vals @param {XaaeEnvMap} env @param {XaaeAnyList} facts @param {boolean} chkFacts @param {XaaeGenSet} deadGens @param {XaaeMemMap} mem @param {string} ctx */
function xaireBindDstsLoop(dsts, vals, env, facts, chkFacts, deadGens, mem, ctx) {
  if ((dsts === null)) {
    return [true, env];
  } else if ((vals === null)) {
    return [null, [sym("trap"), "arity", (ctx + ": missing return value")]];
  } else if ((tail(dsts) === null)) {
    const d = head(dsts);
    const nm = head(d);
    const v = head(vals);
    const env1 = (
      vecp(env)
        ? (() => {
          const sl = nth(2n, d);
          if ((sl >= 2n)) {
            return vecSet(env, sl, v);
          } else {
            return env;
          }
        })()
        : mapPut(env, nm, v)
    );
    if ((al_truthy(chkFacts) && (!(facts === null)))) {
      const [ok, err] = xaireCheckFactsList(v, facts, env1, deadGens, mem, (ctx + " dst " + nm));
      if ((ok === null)) {
        return [null, err];
      } else {
        return [true, env1];
      }
    } else {
      return [true, env1];
    }
  } else {
    const d0 = head(dsts);
    const nm0 = head(d0);
    const v0 = head(vals);
    const [ok1, env1] = (
  vecp(env)
    ? xaireBindDstsMut(dsts, vals, xaireThawRegs(env), ctx)
    : xaireBindDstsMap(dsts, vals, env, ctx)
);
    if ((ok1 === null)) {
      return [null, env1];
    } else if ((al_truthy(chkFacts) && (!(facts === null)))) {
      const [ok2, err] = xaireCheckFactsList(v0, facts, env1, deadGens, mem, (ctx + " dst " + nm0));
      if ((ok2 === null)) {
        return [null, err];
      } else {
        return [true, env1];
      }
    } else {
      return [true, env1];
    }
  }
}

/** Evaluates edge arguments, binds target block parameters (with parallel swap semantics), and transfers control. */
/** @param {XaaeState} st @param {readonly unknown[]} fn @param {string} bname @param {XaaeAnyList} edgeArgOps */
function xaireJumpToBlk(st, fn, bname, edgeArgOps) {
  const blkMap = al_at(fn, 4n);
  const tblk = (blkMap.get(bname) ?? null);
  if ((tblk === null)) {
    return [null, [sym("trap"), "user", ("unknown block: " + bname)]];
  } else {
    const env = xaireStEnv(st);
    const vt = al_at(fn, 6n);
    const mdata = xaireStData(st);
    const [ok, eargs] = xaireEvalOps(edgeArgOps, env, mdata, vt);
    if ((ok === null)) {
      return [null, eargs];
    } else {
      const [ok2, nenv] = xaireBindParamsLoop(al_at(tblk, 2n), eargs, env, xaireStChkf(st), xaireStDgen(st), xaireStMem(st), (al_at(fn, 1n) + ":" + bname));
      if ((ok2 === null)) {
        return [null, nenv];
      } else {
        return [true, xaireStWithPc(st, fn, tblk, 0n, nenv)];
      }
    }
  }
}

/** Pops any stale `h.catch.enter` entries owned by frames deeper than the returning frame id. */
/** @param {XaaeAnyList} kstk @param {bigint} rfid @returns {XaaeAnyList} */
function xaireDropCatchesForFrame(kstk, rfid) {
  if ((kstk === null)) {
    return null;
  } else if ((nth(0n, head(kstk)) > rfid)) {
    return xaireDropCatchesForFrame(tail(kstk), rfid);
  } else {
    return kstk;
  }
}

/** Unwinds the arena stack down to a saved catch depth, marking all unwound arena generations dead. */
/** @param {XaaeArenaStack} astk @param {bigint} targetDepth @param {XaaeGenSet} dgen @returns {[XaaeArenaStack, XaaeGenSet]} */
function xaireUnwindArenasTo(astk, targetDepth, dgen) {
  if ((xaireListLen(astk) <= targetDepth)) {
    return cons(astk, dgen);
  } else {
    return xaireUnwindArenasTo(tail(astk), targetDepth, mapPut(dgen, head(head(astk)), true));
  }
}

/** Tail-recursive 56-bit polynomial hash loop used to synthesize non-aliasing pseudo-addresses. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} h @returns {bigint} */
function xaireStrHash56Loop(s, i, n, h) {
  if ((i >= n)) {
    return (1n + al_mod(h, 72057594037927935n));
  } else {
    return xaireStrHash56Loop(s, al_wrap((i + 1n)), n, al_mod(((h * 131n) + (al_at(s, i) + 1n)), 72057594037927936n));
  }
}

/** Computes a deterministic nonzero 56-bit hash for `l.val.bits` and `l.sym.addr` synthetic pointers. */
/** @param {string} s @returns {bigint} */
function xaireStrHash56(s) {
  return xaireStrHash56Loop(s, 0n, al_len(s), 2166136261n);
}

/** Share boxed f64 arithmetic between AIR-H instructions and AIR-L runtime fallbacks. */
/** @param {string} op @param {number} a @param {number} b @param {XaaeArenaStack} astk */
function xaireBoxedF64Binop(op, a, b, astk) {
  return xaireWrapArena(
    ((al_equal(op, "h.add") || al_equal(op, "rt_add2") || al_equal(op, "rt_b_add")) ? (a + b) : ((al_equal(op, "h.sub") || al_equal(op, "rt_sub2") || al_equal(op, "rt_b_sub")) ? (a - b) : ((al_equal(op, "h.mul") || al_equal(op, "rt_mul2") || al_equal(op, "rt_b_mul")) ? (a * b) : (a / b)))),
    astk
  );
}

/** Share the IEEE ordered comparisons admitted by the dynamic numeric operations. */
/** @param {string} op @param {number} a @param {number} b @returns {boolean} */
function xaireBoxedF64Cmp(op, a, b) {
  if ((al_equal(op, "h.lt") || al_equal(op, "rt_b_lt"))) {
    return al_bool((a < b));
  } else if ((al_equal(op, "h.gt") || al_equal(op, "rt_b_gt"))) {
    return al_bool((a > b));
  } else {
    return al_bool((a === b));
  }
}

/**
 * Map a later direct-fold step's slow path (`rt_add2_fold`, `rt_sub2_fold`, `rt_mul2_fold`) to its binary routine:
 * both trap on a mixed f64/non-f64 pair (only the native diagnostic text differs), so they share one implementation.
 */
/** @param {string} rname @returns {string} */
function xaireRtFoldBase(rname) {
  if (al_equal(rname, "rt_add2_fold")) {
    return "rt_add2";
  } else if (al_equal(rname, "rt_sub2_fold")) {
    return "rt_sub2";
  } else if (al_equal(rname, "rt_mul2_fold")) {
    return "rt_mul2";
  } else {
    return rname;
  }
}

/** Implements runtime numeric binary routines (`rt_add2`, `rt_b_add`, etc.) with BigInt arena wrapping and div0 traps. */
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeGenSet} dgen @param {XaaeArenaStack} astk @param {XaaeMemMap} mem */
function xaireRtNumBinop(rname, vals, dgen, astk, mem) {
  if ((!(xaireListLen(vals) === 2n))) {
    return [null, [sym("trap"), "arity", (rname + " expects 2 args")]];
  } else {
    const [ok1, a] = xaireDerefMem(nth(0n, vals), dgen, mem);
    if ((ok1 === null)) {
      return [null, a];
    } else {
      const [ok2, b] = xaireDerefMem(nth(1n, vals), dgen, mem);
      if ((ok2 === null)) {
        return [null, b];
      } else if ((numberp(a) && numberp(b))) {
        if (((al_equal(rname, "rt_div2") || al_equal(rname, "rt_mod2")) && (b === 0n))) {
          return [null, [sym("trap"), "div0", (rname + ": division by zero")]];
        } else {
          const r = ((al_equal(rname, "rt_add2") || al_equal(rname, "rt_b_add")) ? (a + b) : ((al_equal(rname, "rt_sub2") || al_equal(rname, "rt_b_sub")) ? (a - b) : ((al_equal(rname, "rt_mul2") || al_equal(rname, "rt_b_mul")) ? (a * b) : (al_equal(rname, "rt_div2") ? al_div(a, b) : al_mod(a, b)))));
          return [true, [(al_truthy(xaireFixnumP(r)) ? r : xaireWrapArena(r, astk))]];
        }
      } else if ((f64p(a) && f64p(b) && (!(al_equal(rname, "rt_mod2"))))) {
        return [true, [xaireBoxedF64Binop(rname, a, b, astk)]];
      } else {
        return [null, [sym("trap"), "type", (rname + " expects matching numbers")]];
      }
    }
  }
}

/** Implements runtime numeric comparisons (`rt_b_lt`..`rt_b_num_eq`) over matching integers or f64s. */
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeGenSet} dgen @param {XaaeMemMap} mem */
function xaireRtNumCmp(rname, vals, dgen, mem) {
  if ((!(xaireListLen(vals) === 2n))) {
    return [null, [sym("trap"), "arity", (rname + " expects 2 args")]];
  } else {
    const [ok1, a] = xaireDerefMem(nth(0n, vals), dgen, mem);
    if ((ok1 === null)) {
      return [null, a];
    } else {
      const [ok2, b] = xaireDerefMem(nth(1n, vals), dgen, mem);
      if ((ok2 === null)) {
        return [null, b];
      } else if ((numberp(a) && numberp(b))) {
        const res = (al_equal(rname, "rt_b_lt") ? al_bool((a < b)) : (al_equal(rname, "rt_b_le") ? al_bool((a <= b)) : (al_equal(rname, "rt_b_gt") ? al_bool((a > b)) : (al_equal(rname, "rt_b_ge") ? al_bool((a >= b)) : al_bool((a === b))))));
        return [true, [(al_truthy(res) ? true : null)]];
      } else if ((f64p(a) && f64p(b) && (!(al_equal(rname, "rt_b_le") || al_equal(rname, "rt_b_ge"))))) {
        return [true, [(al_truthy(xaireBoxedF64Cmp(rname, a, b)) ? true : null)]];
      } else {
        return [null, [sym("trap"), "type", (rname + " expects matching numbers")]];
      }
    }
  }
}

/** Dereferences and bounds-checks `(str/slice, i, j)` arguments for `rt_slice_chk` and `rt_str_range_*` routines. */
/** @param {unknown} sOp @param {unknown} iOp @param {unknown} jOp @param {XaaeGenSet} dgen @param {string} opname */
function xaireCheckStrRange(sOp, iOp, jOp, dgen, opname) {
  const [ok1, ds] = xaireDeref(sOp, dgen);
  if ((ok1 === null)) {
    return [null, ds];
  } else if ((!(stringp(ds) || al_truthy(slicep(ds))))) {
    return [null, [sym("trap"), "type", (opname + ": expected string or slice")]];
  } else {
    const s0 = (al_truthy(slicep(ds)) ? sliceToString(ds) : ds);
    const slen = al_len(s0);
    const [ok2, di] = xaireDeref(iOp, dgen);
    if ((ok2 === null)) {
      return [null, di];
    } else {
      const [ok3, dj] = xaireDeref(jOp, dgen);
      if ((ok3 === null)) {
        return [null, dj];
      } else if (((!al_truthy(xaireFixnumP(di))) ||
        (!al_truthy(xaireFixnumP(dj))) ||
        (di < 0n) ||
        (di > dj) ||
        (dj > slen))) {
        return [null, [sym("trap"), "bounds", (opname + ": range out of bounds")]];
      } else {
        return [true, [s0, di, dj]];
      }
    }
  }
}

/** Extracts total allocation byte size from the upper bits of an AIR-L heap object's header word. */
/** @param {unknown} addr @param {XaaeMemMap} mem */
function xaireHrefTotb(addr, mem) {
  const w = (mem.get(addr) ?? null);
  if (al_truthy(xaireTagHeadP(w, sym("wraw")))) {
    return al_div(nth(1n, w), 256n);
  } else if (numberp(w)) {
    return al_div(w, 256n);
  } else {
    return 0n;
  }
}

/** Reads all boxed `val` elements of a tag-5 heap vector href (header kind 104) into a host list. */
/** @param {XaaeMemMap} mem @param {unknown} addr @param {bigint} i @param {bigint} n @param {XaaeAnyList} acc @returns {XaaeAnyList} */
function xaireHrefVecToList(mem, addr, i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaireHrefVecToList(mem, addr, al_wrap((i + 1n)), n, cons(xaireMemLoad(mem, (addr + 16n + (i * 8n)), "val"), acc));
  }
}

/** Unboxes an f64 from a host float, integer, tag-5 kind-216 heap f64 href, or tag-6 heap BigInt href. */
/** @param {unknown} v @param {XaaeGenSet} dgen @param {XaaeMemMap} mem */
function xaireRtUnboxF64(v, dgen, mem) {
  const [okd, dv] = xaireDeref(v, dgen);
  if ((okd === null)) {
    return [null, dv];
  } else if (f64p(dv)) {
    return [true, dv];
  } else if (numberp(dv)) {
    return [true, f64(dv)];
  } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (nth(2n, dv) === 5n))) {
    const hk = xaireHrefHdrKind(nth(1n, dv), mem);
    if ((numberp(hk) && (hk === 216n))) {
      return [true, xaireUnwrapF64(xaireMemLoad(mem, (nth(1n, dv) + 8n), "f64"))];
    } else {
      return [null, [sym("trap"), "type", "expected f64 or number"]];
    }
  } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (nth(2n, dv) === 6n))) {
    const iv = xaireHrefBigintVal(nth(1n, dv), mem);
    if (numberp(iv)) {
      const sign = xaireUnwrapInt(xaireMemLoad(mem, (nth(1n, dv) + 8n), "i64"));
      return [true, (((iv === 0n) && numberp(sign) && (sign < 0n)) ? xaireF64NegZero() : f64(iv))];
    } else {
      return [null, [sym("trap"), "type", "expected f64 or number"]];
    }
  } else {
    return [null, [sym("trap"), "type", "expected f64 or number"]];
  }
}

/** Dereferences an index argument and requires a 61-bit fixnum (or raw i64), rejecting BigInts and non-integers. */
/** @param {unknown} v @param {XaaeGenSet} dgen @param {string} opname */
function xaireReqFixnum(v, dgen, opname) {
  const [ok, dv] = xaireDeref(v, dgen);
  if ((ok === null)) {
    return [null, dv];
  } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-i64")))) {
    return [true, nth(1n, dv)];
  } else if (al_truthy(xaireFixnumP(dv))) {
    return [true, dv];
  } else {
    return [null, [sym("trap"), "type", (opname + ": index must be fixnum")]];
  }
}

/** Evaluate string-find with the same index boundaries as the native runtime. */
/** @param {XaaeAnyList} vals @param {XaaeGenSet} dgen */
function xaireRtStringFind(vals, dgen) {
  if ((!(xaireListLen(vals) === 3n))) {
    return [null, [sym("trap"), "arity", "rt_b_string_find expects 3 args"]];
  } else {
    const [okh, hay] = xaireDeref(nth(0n, vals), dgen);
    if ((okh === null)) {
      return [null, hay];
    } else {
      const [okn, needle] = xaireDeref(nth(1n, vals), dgen);
      if ((okn === null)) {
        return [null, needle];
      } else if ((!(stringp(hay) && stringp(needle)))) {
        return [null, [sym("trap"), "type", "rt_b_string_find expects strings"]];
      } else {
        const [oki, start] = xaireReqFixnum(nth(2n, vals), dgen, "rt_b_string_find");
        if ((oki === null)) {
          return [null, start];
        } else if ((start > al_len(hay))) {
          return [true, [-1n]];
        } else {
          const from = ((start < 0n) ? 0n : start);
          return [true, [stringFind(hay, needle, from)]];
        }
      }
    }
  }
}

/** Wraps a negative string index by adding length and clamps the result into [0, slen] for `rt_b_substring`. */
/** @param {bigint} idx @param {bigint} slen @returns {bigint} */
function xaireClampStrIdx(idx, slen) {
  const i1 = ((idx < 0n) ? (idx + slen) : idx);
  if ((i1 < 0n)) {
    return 0n;
  } else if ((i1 > slen)) {
    return slen;
  } else {
    return i1;
  }
}

/** Cycle-guarded helper indexing a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end. */
// local
/** @param {bigint} i @param {unknown} xs @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeGenSet} vis */
function xaireRtNthVis(i, xs, dgen, mem, vis) {
  const [ok0, dv0] = xaireDeref(xs, dgen);
  if ((ok0 === null)) {
    return [null, dv0];
  } else if ((al_truthy(xaireTagHeadP(dv0, sym("xaire-href"))) && (nth(2n, dv0) === 1n) && (!(mem === null)))) {
    const addr = nth(1n, dv0);
    if ((i === 0n)) {
      return [true, [xaireMemLoad(mem, (addr + 8n), "val")]];
    } else if (vis.has(addr)) {
      return [null, [sym("trap"), "fuel", "cyclic heap list in nth"]];
    } else {
      return xaireRtNthVis((i - 1n), xaireMemLoad(mem, (addr + 16n), "val"), dgen, mem, mapPut(vis, addr, true));
    }
  } else if ((pairp(dv0) && (!al_truthy(xaireRawP(dv0))) && (!al_truthy(xaireSpecialValP(dv0))))) {
    if ((i === 0n)) {
      return [true, [head(dv0)]];
    } else {
      return xaireRtNthVis((i - 1n), tail(dv0), dgen, mem, vis);
    }
  } else {
    return [true, [null]];
  }
}

/** Tail-recursively indexes a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end. */
/** @param {bigint} i @param {unknown} xs @param {XaaeGenSet} dgen @param {XaaeMemMap} mem */
function xaireRtNthLoop(i, xs, dgen, mem) {
  return xaireRtNthVis(i, xs, dgen, mem, new Map());
}

/** Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`. */
// local
/** @param {unknown} xs @param {XaaeAnyList} acc @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeGenSet} vis */
function xaireRtReverseVis(xs, acc, dgen, mem, vis) {
  const [ok0, dv0] = xaireDeref(xs, dgen);
  if ((ok0 === null)) {
    return [null, dv0];
  } else if ((al_truthy(xaireTagHeadP(dv0, sym("xaire-href"))) && (nth(2n, dv0) === 1n) && (!(mem === null)))) {
    const addr = nth(1n, dv0);
    if (vis.has(addr)) {
      return [null, [sym("trap"), "fuel", "cyclic heap list in reverse"]];
    } else {
      return xaireRtReverseVis(xaireMemLoad(mem, (addr + 16n), "val"), cons(xaireMemLoad(mem, (addr + 8n), "val"), acc), dgen, mem, mapPut(vis, addr, true));
    }
  } else if ((pairp(dv0) && (!al_truthy(xaireRawP(dv0))) && (!al_truthy(xaireSpecialValP(dv0))))) {
    return xaireRtReverseVis(tail(dv0), cons(head(dv0), acc), dgen, mem, vis);
  } else {
    return [true, acc];
  }
}

/** Tail-recursively reverses a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`. */
/** @param {unknown} xs @param {XaaeAnyList} acc @param {XaaeGenSet} dgen @param {XaaeMemMap} mem */
function xaireRtReverseLoop(xs, acc, dgen, mem) {
  return xaireRtReverseVis(xs, acc, dgen, mem, new Map());
}

/** Converts an f64 to a signed 64-bit integer with exact IEEE-754 range checks matching `rt_b_f64_to_int`. */
/** @param {number} fv @param {XaaeArenaStack} astk */
function xaireRtF64ToInt(fv, astk) {
  const bits = xaireF64ToBits(fv);
  const absBits = al_mod(bits, xaireI64Half());
  if ((absBits >= 4890909195324358656n)) {
    if ((bits === 14114281232179134464n)) {
      return [true, [xaireWrapArena(xaireI64Min(), astk)]];
    } else {
      return [null, [sym("trap"), "overflow", "f64->int: value is NaN, infinite, or outside the 64-bit integer range"]];
    }
  } else {
    const iv = f64ToInt(fv);
    return [true, [(al_truthy(xaireFixnumP(iv)) ? iv : xaireWrapArena(iv, astk))]];
  }
}

/** Resolve packed-vector, slice and builder entries to the trusted host builtins and their arities. */
/** @param {string} rname */
function xairePackedRtSpec(rname) {
  switch (rname) {
    case "rt_b_i64_vec_from_list":
    {
      return cons(1n, i64VecFromList);
    }
    case "rt_b_i64_vec_make":
    {
      return cons(2n, i64VecMake);
    }
    case "rt_b_i64_vecp":
    {
      return cons(1n, i64Vecp);
    }
    case "rt_b_i64_vec_len":
    {
      return cons(1n, i64VecLen);
    }
    case "rt_b_i64_vec_ref":
    {
      return cons(2n, i64VecRef);
    }
    case "rt_b_i64_vec_set":
    case "rt_fbip_i64_vec_set":
    {
      return cons(3n, i64VecSet);
    }
    case "rt_b_i64_vec_sum":
    {
      return cons(1n, i64VecSum);
    }
    case "rt_b_f64_vec_from_list":
    {
      return cons(1n, f64VecFromList);
    }
    case "rt_b_f64_vecp":
    {
      return cons(1n, f64Vecp);
    }
    case "rt_b_f64_vec_len":
    {
      return cons(1n, f64VecLen);
    }
    case "rt_b_f64_vec_ref":
    {
      return cons(2n, f64VecRef);
    }
    case "rt_b_f64_vec_set":
    case "rt_fbip_f64_vec_set":
    {
      return cons(3n, f64VecSet);
    }
    case "rt_b_f64_vec_sum":
    {
      return cons(1n, f64VecSum);
    }
    case "rt_b_f64_vec_dot":
    {
      return cons(2n, f64VecDot);
    }
    case "rt_b_f64_vec_add":
    {
      return cons(2n, f64VecAdd);
    }
    case "rt_b_f64_vec_mul":
    {
      return cons(2n, f64VecMul);
    }
    case "rt_b_f64_vec_scale":
    {
      return cons(2n, f64VecScale);
    }
    case "rt_b_f64_vec_axpy":
    case "rt_fbip_f64_vec_axpy":
    {
      return cons(3n, f64VecAxpy);
    }
    case "rt_b_f32_vec_from_list":
    {
      return cons(1n, f32VecFromList);
    }
    case "rt_b_f32_vec_make":
    {
      return cons(2n, f32VecMake);
    }
    case "rt_b_f64_vec_make":
    {
      return cons(2n, f64VecMake);
    }
    case "rt_b_f32_vecp":
    {
      return cons(1n, f32Vecp);
    }
    case "rt_b_f32_vec_len":
    {
      return cons(1n, f32VecLen);
    }
    case "rt_b_f32_vec_ref":
    {
      return cons(2n, f32VecRef);
    }
    case "rt_b_f32_vec_set":
    case "rt_fbip_f32_vec_set":
    {
      return cons(3n, f32VecSet);
    }
    case "rt_b_f32_vec_sum":
    {
      return cons(1n, f32VecSum);
    }
    case "rt_b_f32_vec_dot":
    {
      return cons(2n, f32VecDot);
    }
    case "rt_b_f32_vec_add":
    {
      return cons(2n, f32VecAdd);
    }
    case "rt_b_f32_vec_scale":
    {
      return cons(2n, f32VecScale);
    }
    case "rt_b_i32_vec_from_list":
    {
      return cons(1n, i32VecFromList);
    }
    case "rt_b_i32_vec_make":
    {
      return cons(2n, i32VecMake);
    }
    case "rt_b_i32_vecp":
    {
      return cons(1n, i32Vecp);
    }
    case "rt_b_i32_vec_len":
    {
      return cons(1n, i32VecLen);
    }
    case "rt_b_i32_vec_ref":
    {
      return cons(2n, i32VecRef);
    }
    case "rt_b_i32_vec_set":
    case "rt_fbip_i32_vec_set":
    {
      return cons(3n, i32VecSet);
    }
    case "rt_b_i32_vec_sum":
    {
      return cons(1n, i32VecSum);
    }
    case "rt_b_i32_vec_dot":
    {
      return cons(2n, i32VecDot);
    }
    case "rt_b_i32_vec_add":
    {
      return cons(2n, i32VecAdd);
    }
    case "rt_b_u8_vec_from_list":
    {
      return cons(1n, u8VecFromList);
    }
    case "rt_b_u8_vec_make":
    {
      return cons(2n, u8VecMake);
    }
    case "rt_b_u8_vecp":
    {
      return cons(1n, u8Vecp);
    }
    case "rt_b_u8_vec_len":
    {
      return cons(1n, u8VecLen);
    }
    case "rt_b_u8_vec_ref":
    {
      return cons(2n, u8VecRef);
    }
    case "rt_b_u8_vec_set":
    case "rt_fbip_u8_vec_set":
    {
      return cons(3n, u8VecSet);
    }
    case "rt_b_u8_vec_u16_at":
    {
      return cons(2n, u8VecU16At);
    }
    case "rt_b_u8_vec_u32_at":
    {
      return cons(2n, u8VecU32At);
    }
    case "rt_b_u8_vec_u56_at":
    {
      return cons(2n, u8VecU56At);
    }
    case "rt_b_u8_vec_set_u16":
    case "rt_fbip_u8_vec_set_u16":
    {
      return cons(3n, u8VecSetU16);
    }
    case "rt_b_u8_vec_set_u32":
    case "rt_fbip_u8_vec_set_u32":
    {
      return cons(3n, u8VecSetU32);
    }
    case "rt_b_u8_vec_set_u56":
    case "rt_fbip_u8_vec_set_u56":
    {
      return cons(3n, u8VecSetU56);
    }
    case "rt_b_u8_vec_copy":
    case "rt_fbip_u8_vec_copy":
    {
      return cons(5n, u8VecCopy);
    }
    case "rt_b_u8_vec_fill":
    case "rt_fbip_u8_vec_fill":
    {
      return cons(4n, u8VecFill);
    }
    case "rt_b_u8_vec_eq_range":
    {
      return cons(5n, u8VecEqRange);
    }
    case "rt_b_u8_vec_sum":
    {
      return cons(1n, u8VecSum);
    }
    case "rt_b_u8_vec_find":
    {
      return cons(3n, u8VecFind);
    }
    case "rt_b_slice":
    {
      return cons(3n, slice);
    }
    case "rt_b_slicep":
    {
      return cons(1n, slicep);
    }
    case "rt_b_slice_len":
    {
      return cons(1n, sliceLen);
    }
    case "rt_b_slice_ref":
    {
      return cons(2n, sliceRef);
    }
    case "rt_b_slice_to_string":
    {
      return cons(1n, sliceToString);
    }
    case "rt_b_slice_to_symbol":
    {
      return cons(1n, sliceToSymbol);
    }
    case "rt_b_slice_eq":
    {
      return cons(2n, sliceEq);
    }
    case "rt_b_strbuf_new":
    {
      return cons(1n, strbufNew);
    }
    case "rt_b_strbuf_len":
    {
      return cons(1n, strbufLen);
    }
    case "rt_b_strbuf_to_str":
    case "rt_fbip_strbuf_to_str":
    {
      return cons(1n, strbufToStr);
    }
    case "rt_b_strbuf_push_byte":
    case "rt_fbip_strbuf_push_byte":
    {
      return cons(2n, strbufPushByteBang);
    }
    case "rt_b_strbuf_push_str":
    case "rt_fbip_strbuf_push_str":
    {
      return cons(2n, strbufPushStrBang);
    }
    case "rt_b_strbuf_push_slice":
    case "rt_fbip_strbuf_push_slice":
    {
      return cons(4n, strbufPushSliceBang);
    }
    case "rt_b_strbuf_push_backref":
    case "rt_fbip_strbuf_push_backref":
    {
      return cons(3n, strbufPushBackrefBang);
    }
    case "rt_b_strbuf_push_i64":
    case "rt_fbip_strbuf_push_i64":
    {
      return cons(2n, strbufPushI64Bang);
    }
    case "rt_b_strbuf_push_u16":
    case "rt_fbip_strbuf_push_u16":
    {
      return cons(2n, strbufPushU16Bang);
    }
    case "rt_b_strbuf_push_u32":
    case "rt_fbip_strbuf_push_u32":
    {
      return cons(2n, strbufPushU32Bang);
    }
    case "rt_b_strbuf_push_u56":
    case "rt_fbip_strbuf_push_u56":
    {
      return cons(2n, strbufPushU56Bang);
    }
    case "rt_b_strbuf_push_u64":
    case "rt_fbip_strbuf_push_u64":
    {
      return cons(2n, strbufPushU64Bang);
    }
    case "rt_b_strbuf_push_f64":
    case "rt_fbip_strbuf_push_f64":
    {
      return cons(2n, strbufPushF64Bang);
    }
    case "rt_b_strbuf_push_f32":
    case "rt_fbip_strbuf_push_f32":
    {
      return cons(2n, strbufPushF32Bang);
    }
    case "rt_b_strbuf_clear":
    case "rt_fbip_strbuf_clear":
    {
      return cons(1n, strbufClearBang);
    }
    case "rt_b_f64_to_bits":
    {
      return cons(1n, f64ToBits);
    }
    case "rt_b_bits_to_f64":
    {
      return cons(1n, bitsToF64);
    }
    case "rt_b_i64_popcnt":
    {
      return cons(1n, i64Popcnt);
    }
    case "rt_b_i64_ctz":
    {
      return cons(1n, i64Ctz);
    }
    case "rt_b_i64_clz":
    {
      return cons(1n, i64Clz);
    }
    case "rt_b_crc32_ieee_str":
    {
      return cons(4n, crc32IeeeStr);
    }
    case "rt_b_crc32_ieee_u8_vec":
    {
      return cons(4n, crc32IeeeU8Vec);
    }
    case "rt_b_adler32_update":
    {
      return cons(4n, adler32Update);
    }
    case "rt_b_adler32_combine":
    {
      return cons(3n, adler32Combine);
    }
    default:
    {
      return xairePackedRtSpecExt(rname);
    }
  }
}

/** Resolve u64 word-arithmetic, u8-vec blit/copy-str, and sha256-slice runtime entries to host builtins. */
// local
/** @param {string} rname */
function xairePackedRtSpecExt(rname) {
  switch (rname) {
    case "rt_b_u8_vec_copy_str":
    case "rt_fbip_u8_vec_copy_str":
    {
      return cons(3n, u8VecCopyStr);
    }
    case "rt_b_u8_vec_copy_str_2d":
    case "rt_fbip_u8_vec_copy_str_2d":
    {
      return cons(5n, u8VecCopyStr2d);
    }
    case "rt_b_u8_vec_blit_2d":
    case "rt_fbip_u8_vec_blit_2d":
    {
      return cons(8n, u8VecBlit2d);
    }
    case "rt_b_bytes_sha256_slice":
    {
      return cons(4n, bytesSha256Slice);
    }
    case "rt_b_u64":
    {
      return cons(1n, u64);
    }
    case "rt_b_u64_to_i64":
    {
      return cons(1n, u64ToI64);
    }
    case "rt_b_u64_not":
    {
      return cons(1n, u64Not);
    }
    case "rt_b_u64_bswap":
    {
      return cons(1n, u64Bswap);
    }
    case "rt_b_u64_add":
    {
      return cons(2n, u64Plus);
    }
    case "rt_b_u64_sub":
    {
      return cons(2n, u64_2);
    }
    case "rt_b_u64_mul":
    {
      return cons(2n, u64Star);
    }
    case "rt_b_u64_mulhi":
    {
      return cons(2n, u64Mulhi);
    }
    case "rt_b_u64_div":
    {
      return cons(2n, u64Div);
    }
    case "rt_b_u64_rem":
    {
      return cons(2n, u64Rem);
    }
    case "rt_b_u64_add_carry":
    {
      return cons(2n, u64AddCarry);
    }
    case "rt_b_u64_sub_borrow":
    {
      return cons(2n, u64SubBorrow);
    }
    case "rt_b_u64_and":
    {
      return cons(2n, u64And);
    }
    case "rt_b_u64_or":
    {
      return cons(2n, u64Or);
    }
    case "rt_b_u64_xor":
    {
      return cons(2n, u64Xor);
    }
    case "rt_b_u64_shl":
    {
      return cons(2n, u64Shl);
    }
    case "rt_b_u64_shr":
    {
      return cons(2n, u64Shr);
    }
    case "rt_b_u64_sar":
    {
      return cons(2n, u64Sar);
    }
    case "rt_b_u64_rotl":
    {
      return cons(2n, u64Rotl);
    }
    case "rt_b_u64_rotr":
    {
      return cons(2n, u64Rotr);
    }
    case "rt_b_u64_eq":
    {
      return cons(2n, u64Eq);
    }
    case "rt_b_u64_lt":
    {
      return cons(2n, u64Lt);
    }
    case "rt_b_u64_le":
    {
      return cons(2n, u64LtEq);
    }
    case "rt_b_u64_gt":
    {
      return cons(2n, u64Gt);
    }
    case "rt_b_u64_ge":
    {
      return cons(2n, u64GtEq);
    }
    default:
    {
      return null;
    }
  }
}

/** Check arena liveness before reifying a tag-1 heap cell or boxed lane from AIR-L memory. */
/** @param {unknown} x @param {XaaeGenSet} dgen @param {XaaeIntMap} agen @param {XaaeMemMap} mem */
function xairePackedDeref(x, dgen, agen, mem) {
  const [ok, dv] = xaireDerefLiveHref(x, dgen, agen);
  if ((ok === null)) {
    return [null, dv];
  } else {
    return xaireDerefMem(dv, dgen, mem);
  }
}

/** Dismantle the VM list spine first (including AIR-L heap pairs); never send VM wrappers to the host builtin. */
/** @param {unknown} xs @param {XaaeGenSet} dgen @param {XaaeIntMap} agen @param {XaaeMemMap} mem @param {XaaeAnyList} acc */
function xairePackedList(xs, dgen, agen, mem, acc) {
  const [ok, dv] = xairePackedDeref(xs, dgen, agen, mem);
  if ((ok === null)) {
    return [null, dv];
  } else if ((dv === null)) {
    return [true, reverse(acc)];
  } else if ((pairp(dv) && (!al_truthy(xaireRawP(dv))) && (!al_truthy(xaireSpecialValP(dv))))) {
    return xairePackedList(tail(dv), dgen, agen, mem, cons(head(dv), acc));
  } else {
    return [null, [sym("trap"), "pair", "Expected pair"]];
  }
}

/** Dereference argument values, reifying boxed f64 and preserving any VM arena-lifetime trap. */
/** @param {XaaeAnyList} xs @param {XaaeGenSet} dgen @param {XaaeIntMap} agen @param {XaaeMemMap} mem @param {XaaeAnyList} acc */
function xairePackedArgs(xs, dgen, agen, mem, acc) {
  if ((xs === null)) {
    return [true, reverse(acc)];
  } else {
    const [ok, dv] = xairePackedDeref(head(xs), dgen, agen, mem);
    if ((ok === null)) {
      return [null, dv];
    } else {
      return xairePackedArgs(tail(xs), dgen, agen, mem, cons(dv, acc));
    }
  }
}

/** Recover the native error type name for a virtual value passed to the host as a wrapper. */
// local
/** @param {unknown} v @param {XaaeMemMap} mem @returns {(string | null)} */
function xaireVirtualTypeName(v, mem) {
  if (al_truthy(xaireTagHeadP(v, sym("xaire-clo")))) {
    return "function";
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-struct")))) {
    if (al_equal(nth(1n, v), "vec")) {
      return "vec";
    } else {
      return "struct";
    }
  } else if ((al_truthy(xaireTagHeadP(v, sym("xaire-fut"))) ||
    al_truthy(xaireTagHeadP(v, sym("xaire-hamt-fallback"))))) {
    return "object";
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-href")))) {
    switch (nth(2n, v)) {
      case 1n:
      {
        return "pair";
      }
      case 2n:
      {
        return "string";
      }
      case 3n:
      {
        return "symbol";
      }
      case 4n:
      {
        return "function";
      }
      case 6n:
      {
        return "integer";
      }
      case 5n:
      {
        switch (xaireHrefHdrKind(nth(1n, v), mem)) {
          case 56n:
          {
            return "f64-vec";
          }
          case 72n:
          {
            return "pid";
          }
          case 88n:
          {
            return "f32-vec";
          }
          case 104n:
          {
            return "vec";
          }
          case 120n:
          case 152n:
          {
            return "struct";
          }
          case 136n:
          {
            return "i64-vec";
          }
          case 168n:
          {
            return "map";
          }
          case 184n:
          {
            return "i32-vec";
          }
          case 200n:
          {
            return "slice";
          }
          case 216n:
          {
            return "f64";
          }
          case 248n:
          {
            return "u8-vec";
          }
          default:
          {
            return "object";
          }
        }
      }
      default:
      {
        return "object";
      }
    }
  } else if (al_truthy(else_)) {
    return null;
  } else {
    return null;
  }
}

/** Run a checked host builtin and translate its native error into a catchable interpreter trap. */
/** @param {string} rname @param {XaaeAnyList} args @param {XaaeArenaStack} astk @param {XaaeMemMap} mem @caps !try */
function xairePackedApply(rname, f, args, astk, mem) {
  const r = xaTry(
    (() => {
      return f(...args);
    })
  );
  if (al_eq(al_vec_ref(r, 0n), sym("ok"))) {
    const v = al_vec_ref(r, 1n);
    return [true, [(((v === null) || symbolp(v) || al_truthy(xaireFixnumP(v))) ? v : xaireWrapArena(v, astk))]];
  } else {
    const raw = al_vec_ref(r, 1n);
    const n = (stringp(raw) ? al_len(raw) : 0n);
    const msg = (
      ((n > 0n) && (al_at(raw, al_wrap((n - 1n))) === 10n))
        ? al_sub(raw, 0n, al_wrap((n - 1n)))
        : raw
    );
    const kind = ((al_equal(msg, "Index out of bounds") ||
      (stringp(msg) &&
        (al_len(msg) >= 24n) &&
        al_equal(al_sub(msg, 0n, 24n), "Vector size out of range"))) ? "bounds" : (al_equal(msg, "Expected pair") ? "pair" : (al_equal(msg, "Division by zero") ? "div0" : "type")));
    const bitsOp = (al_equal(rname, "rt_b_f64_to_bits") || al_equal(rname, "rt_b_bits_to_f64"));
    const strbufOp = (
      al_truthy(bitsOp)
        ? bitsOp
        : al_or(stringEqAt(rname, 0n, "rt_b_strbuf_"), () => stringEqAt(rname, 0n, "rt_fbip_strbuf_"))
    );
    const prefix = ((!(al_truthy(strbufOp) && stringp(msg))) ? null : (al_truthy(stringEqAt(msg, 0n, "strbuf: expected builder, got ")) ? "strbuf: expected builder, got " : ((al_truthy(stringEqAt(msg, 0n, "expected an f64 value, got ")) &&
      (al_truthy(bitsOp) || pairp(tail(args)))) ? "expected an f64 value, got " : (al_truthy(else_) ? null : null))));
    const virtualType = ((prefix === null) ? null : ((al_truthy(bitsOp) || al_truthy(stringEqAt(prefix, 0n, "strbuf"))) ? xaireVirtualTypeName(head(args), mem) : (al_truthy(else_) ? xaireVirtualTypeName(head(tail(args)), mem) : null)));
    return [null, [
      sym("trap"),
      kind,
      (al_truthy(virtualType) ? (prefix + virtualType + "\n") : (al_truthy(strbufOp) ? raw : (al_truthy(else_) ? msg : null)))
    ]];
  }
}

/** Dispatch constructor and accessor calls through the same fallback for AIR-H, AIR-L and builtin closures. */
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeState} st @caps !try */
function xaireCallPackedRt(rname, spec, vals, st) {
  const argc = head(spec);
  const f = tail(spec);
  const dgen = xaireStDgen(st);
  const agen = xaireStAgen(st);
  const mem = xaireStMem(st);
  const astk = xaireStAstk(st);
  if ((!(xaireListLen(vals) === argc))) {
    return [null, [sym("trap"), "arity", (rname + " expects " + al_str(argc) + " args")]];
  } else if (((al_len(rname) >= 10n) &&
    al_equal(al_sub(rname, al_wrap((al_len(rname) - 10n)), al_len(rname)), "_from_list"))) {
    const [ok, xs] = xairePackedList(head(vals), dgen, agen, mem, null);
    if ((ok === null)) {
      return [null, xs];
    } else {
      const [ok2, elems] = xairePackedArgs(xs, dgen, agen, mem, null);
      if ((ok2 === null)) {
        return [null, elems];
      } else {
        return xairePackedApply(rname, f, [elems], astk, mem);
      }
    }
  } else {
    const [ok, args] = xairePackedArgs(vals, dgen, agen, mem, null);
    if ((ok === null)) {
      return [null, args];
    } else {
      return xairePackedApply(rname, f, args, astk, mem);
    }
  }
}

/** Recognize the same byte primitives from a direct runtime call or a first-class builtin closure. */
/** @param {string} key */
function xaireByteOp(key) {
  switch (key) {
    case "bytes-byte":
    case "rt_b_bytes_byte":
    {
      return ["rt_b_bytes_byte", 1n, sym("byte")];
    }
    case "bytes-u32":
    case "rt_b_bytes_u32":
    {
      return ["rt_b_bytes_u32", 1n, sym("u32")];
    }
    case "bytes-u64":
    case "rt_b_bytes_u64":
    {
      return ["rt_b_bytes_u64", 1n, sym("u64")];
    }
    case "bytes-concat":
    case "rt_b_bytes_concat":
    {
      return ["rt_b_bytes_concat", 1n, sym("concat")];
    }
    case "bytes-u32-at":
    case "rt_b_bytes_u32_at":
    {
      return ["rt_b_bytes_u32_at", 2n, sym("u32-at"), 4n];
    }
    case "bytes-u16-at":
    case "rt_b_bytes_u16_at":
    {
      return ["rt_b_bytes_u16_at", 2n, sym("u16-at"), 2n];
    }
    case "bytes-u56-at":
    case "rt_b_bytes_u56_at":
    {
      return ["rt_b_bytes_u56_at", 2n, sym("u56-at"), 7n];
    }
    case "bytes-u16be-at":
    case "rt_b_bytes_u16be_at":
    {
      return ["rt_b_bytes_u16be_at", 2n, sym("u16be-at"), 2n];
    }
    case "bytes-u32be-at":
    case "rt_b_bytes_u32be_at":
    {
      return ["rt_b_bytes_u32be_at", 2n, sym("u32be-at"), 4n];
    }
    case "bytes-f64-at":
    case "rt_b_bytes_f64_at":
    {
      return ["rt_b_bytes_f64_at", 2n, sym("f64-at"), 8n];
    }
    case "bytes-f32-at":
    case "rt_b_bytes_f32_at":
    {
      return ["rt_b_bytes_f32_at", 2n, sym("f32-at"), 4n];
    }
    case "bytes-f64be-at":
    case "rt_b_bytes_f64be_at":
    {
      return ["rt_b_bytes_f64be_at", 2n, sym("f64be-at"), 8n];
    }
    case "bytes-u64-at":
    case "rt_b_bytes_u64_at":
    {
      return ["rt_b_bytes_u64_at", 2n, sym("u64-at"), 8n];
    }
    case "bytes-i64-at":
    case "rt_b_bytes_i64_at":
    {
      return ["rt_b_bytes_i64_at", 2n, sym("i64-at"), 8n];
    }
    case "bytes-patch-u32":
    case "rt_b_bytes_patch_u32":
    {
      return ["rt_b_bytes_patch_u32", 3n, sym("patch"), 4n];
    }
    case "bytes-skip-ws":
    case "rt_b_bytes_skip_ws":
    {
      return ["rt_b_bytes_skip_ws", 2n, sym("ws")];
    }
    case "bytes-scan-atom":
    case "rt_b_bytes_scan_atom":
    {
      return ["rt_b_bytes_scan_atom", 2n, sym("atom")];
    }
    case "bytes-find-byte":
    case "rt_b_bytes_find_byte":
    {
      return ["rt_b_bytes_find_byte", 3n, sym("find")];
    }
    case "bytes-find-non-ascii":
    case "rt_b_bytes_find_non_ascii":
    {
      return ["rt_b_bytes_find_non_ascii", 2n, sym("non-ascii")];
    }
    case "bytes-find-html-special":
    case "rt_b_bytes_find_html_special":
    {
      return ["rt_b_bytes_find_html_special", 2n, sym("html")];
    }
    case "bytes-find-byte-in":
    case "rt_b_bytes_find_byte_in":
    {
      return ["rt_b_bytes_find_byte_in", 4n, sym("find-in")];
    }
    case "bytes-find-json-special":
    case "rt_b_bytes_find_json_special":
    {
      return ["rt_b_bytes_find_json_special", 3n, sym("special")];
    }
    case "bytes-skip-json-ws":
    case "rt_b_bytes_skip_json_ws":
    {
      return ["rt_b_bytes_skip_json_ws", 3n, sym("json-ws")];
    }
    case "bytes-write-file":
    case "rt_b_bytes_write_file":
    {
      return ["rt_b_bytes_write_file", 3n, sym("write")];
    }
    case "bytes-xxh32":
    case "rt_b_bytes_xxh32":
    {
      return ["rt_b_bytes_xxh32", 4n, sym("xxh32")];
    }
    case "bytes-xxh64":
    case "rt_b_bytes_xxh64":
    {
      return ["rt_b_bytes_xxh64", 4n, sym("xxh64")];
    }
    case "bytes-xxh64-low":
    case "rt_b_bytes_xxh64_low":
    {
      return ["rt_b_bytes_xxh64_low", 4n, sym("xxh64-low")];
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Interpret the range hashes like the native rt_w1d_xxh_entry: a string ("Expected string"), then three exact
 * integers ("Expected integer"), then 0 <= start <= end <= (len s); the host builtin hashes the range and a BigInt
 * XXH64 is arena-wrapped like every interpreted allocation.
 */
/** @param {string} op @param {XaaeAnyList} args @param {XaaeGenSet} dgen @param {XaaeArenaStack} astk @param {XaaeMemMap} mem */
function xaireByteXxh(op, args, dgen, astk, mem) {
  const [okS, s] = xaireDerefMem(nth(0n, args), dgen, mem);
  const [okA, a] = xaireDerefMem(nth(1n, args), dgen, mem);
  const [okB, b] = xaireDerefMem(nth(2n, args), dgen, mem);
  const [okK, k] = xaireDerefMem(nth(3n, args), dgen, mem);
  if ((okS === null)) {
    return [null, s];
  } else if ((okA === null)) {
    return [null, a];
  } else if ((okB === null)) {
    return [null, b];
  } else if ((okK === null)) {
    return [null, k];
  } else if ((!stringp(s))) {
    return [null, [sym("trap"), "type", "Expected string"]];
  } else if ((!(al_truthy(integerp(a)) && al_truthy(integerp(b)) && al_truthy(integerp(k))))) {
    return [null, [sym("trap"), "type", "Expected integer"]];
  } else if (((!al_truthy(fixnump(a))) || (!al_truthy(fixnump(b))) || (a < 0n) || (b < a) || (b > al_len(s)))) {
    return [null, [sym("trap"), "bounds", "Index out of bounds"]];
  } else {
    const h = (() => {
      switch (op) {
        case sym("xxh32"):
        {
          return bytesXxh32(s, a, b, k);
        }
        case sym("xxh64"):
        {
          return bytesXxh64(s, a, b, k);
        }
        default:
        {
          return bytesXxh64Low(s, a, b, k);
        }
      }
    })();
    return [true, [(al_truthy(fixnump(h)) ? h : xaireWrapArena(h, astk))]];
  }
}

/** Resolve the interpreted cons spine and each arena-wrapped string before concatenating. */
/** @param {unknown} xs @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeStrList} acc */
function xaireByteConcat(xs, dgen, mem, acc) {
  const [ok, rest] = xaireDerefMem(xs, dgen, mem);
  if ((ok === null)) {
    return [null, rest];
  } else if ((rest === null)) {
    return [true, bytesConcat(reverse(acc))];
  } else if (((!pairp(rest)) || al_truthy(xaireRawP(rest)) || al_truthy(xaireSpecialValP(rest)))) {
    return [null, [sym("trap"), "type", "Expected pair"]];
  } else {
    const [okItem, item] = xaireDerefMem(head(rest), dgen, mem);
    if ((okItem === null)) {
      return [null, item];
    } else if ((!stringp(item))) {
      return [null, [sym("trap"), "type", "Expected string"]];
    } else {
      return xaireByteConcat(tail(rest), dgen, mem, cons(item, acc));
    }
  }
}

/** Distinguish reader/patch range checks from scanner offsets (which clamp in the native primitive). */
/** @param {string} op @param {unknown} width @param {string} text @param {XaaeAnyList} args @param {XaaeGenSet} dgen @param {XaaeArenaStack} astk @param {XaaeMemMap} mem */
function xaireByteIndexed(op, width, text, args, dgen, astk, mem) {
  const [ok, i] = xaireDerefMem(head(args), dgen, mem);
  if ((ok === null)) {
    return [null, i];
  } else if (((!al_truthy(xaireFixnumP(i))) ||
    (al_truthy(width) && ((i < 0n) || ((i + width) > al_len(text)))))) {
    return [null, [sym("trap"), "bounds", "Index out of bounds"]];
  } else if (al_eq(op, sym("ws"))) {
    return [true, [bytesSkipWs(text, i)]];
  } else if (al_eq(op, sym("atom"))) {
    return [true, [bytesScanAtom(text, i)]];
  } else if (al_eq(op, sym("html"))) {
    return [true, [bytesFindHtmlSpecial(text, i)]];
  } else if (al_eq(op, sym("non-ascii"))) {
    if (((i < 0n) || (i > al_len(text)))) {
      return [null, [sym("trap"), "bounds", "Index out of bounds"]];
    } else {
      return [true, [bytesFindNonAscii(text, i)]];
    }
  } else if (al_eq(op, sym("patch"))) {
    const [okValue, n] = xaireDerefMem(head(tail(args)), dgen, mem);
    if ((okValue === null)) {
      return [null, n];
    } else if ((!numberp(n))) {
      return [null, [sym("trap"), "type", "Expected integer"]];
    } else {
      return [true, [xaireWrapArena(bytesPatchU32(text, i, al_mod(n, 4294967296n)), astk)]];
    }
  } else if ((al_eq(op, sym("find-in")) || al_eq(op, sym("special")) || al_eq(op, sym("json-ws")))) {
    const [okEnd, end] = xaireDerefMem(head(tail(args)), dgen, mem);
    if ((okEnd === null)) {
      return [null, end];
    } else if ((!al_truthy(xaireFixnumP(end)))) {
      return [null, [sym("trap"), "bounds", "Index out of bounds"]];
    } else if (al_eq(op, sym("special"))) {
      return [true, [bytesFindJsonSpecial(text, i, end)]];
    } else if (al_eq(op, sym("json-ws"))) {
      return [true, [bytesSkipJsonWs(text, i, end)]];
    } else {
      const [okByte, n] = xaireDerefMem(nth(2n, args), dgen, mem);
      if ((okByte === null)) {
        return [null, n];
      } else if ((!al_truthy(xaireFixnumP(n)))) {
        return [null, [sym("trap"), "bounds", "Index out of bounds"]];
      } else {
        return [true, [bytesFindByteIn(text, i, end, n)]];
      }
    }
  } else if (al_eq(op, sym("find"))) {
    const [okByte, n] = xaireDerefMem(head(tail(args)), dgen, mem);
    if ((okByte === null)) {
      return [null, n];
    } else if ((!al_truthy(xaireFixnumP(n)))) {
      return [null, [sym("trap"), "bounds", "Index out of bounds"]];
    } else {
      return [true, [bytesFindByte(text, i, n)]];
    }
  } else {
    const n = (() => {
      switch (op) {
        case sym("u32-at"):
        {
          return bytesU32At(text, i);
        }
        case sym("u64-at"):
        {
          return bytesU64At(text, i);
        }
        case sym("u16-at"):
        {
          return bytesU16At(text, i);
        }
        case sym("u56-at"):
        {
          return bytesU56At(text, i);
        }
        case sym("u16be-at"):
        {
          return bytesU16beAt(text, i);
        }
        case sym("u32be-at"):
        {
          return bytesU32beAt(text, i);
        }
        case sym("f64-at"):
        {
          return bytesF64At(text, i);
        }
        case sym("f32-at"):
        {
          return bytesF32At(text, i);
        }
        case sym("f64be-at"):
        {
          return bytesF64beAt(text, i);
        }
        default:
        {
          return bytesI64At(text, i);
        }
      }
    })();
    return [true, [(al_truthy(xaireFixnumP(n)) ? n : xaireWrapArena(n, astk))]];
  }
}

/** Interpret pure binary primitives without bypassing the interpreter's ban on host filesystem writes. */
/** @param {XaaeAnyList} spec @param {XaaeAnyList} args @param {XaaeState} st */
function xaireCallByteOp(spec, args, st) {
  const rname = head(spec);
  const arity = nth(1n, spec);
  const op = nth(2n, spec);
  const dgen = xaireStDgen(st);
  const mem = xaireStMem(st);
  const astk = xaireStAstk(st);
  if ((!(xaireListLen(args) === arity))) {
    return [null, [sym("trap"), "arity", (rname + " expects " + al_str(arity) + " args")]];
  } else if (al_eq(op, sym("write"))) {
    return [null, [sym("trap"), "cap", "bytes-write-file not permitted in interpreter"]];
  } else if (al_eq(op, sym("concat"))) {
    const [ok, text] = xaireByteConcat(head(args), dgen, mem, null);
    if ((ok === null)) {
      return [null, text];
    } else {
      return [true, [xaireWrapArena(text, astk)]];
    }
  } else if ((al_eq(op, sym("xxh32")) || al_eq(op, sym("xxh64")) || al_eq(op, sym("xxh64-low")))) {
    return xaireByteXxh(op, args, dgen, astk, mem);
  } else if (al_eq(op, sym("find-in"))) {
    const [okByte, n] = xaireDerefMem(nth(3n, args), dgen, mem);
    if ((okByte === null)) {
      return [null, n];
    } else if ((!al_truthy(xaireFixnumP(n)))) {
      return [null, [sym("trap"), "bounds", "Index out of bounds"]];
    } else {
      const [ok, v] = xaireDerefMem(head(args), dgen, mem);
      if ((ok === null)) {
        return [null, v];
      } else if ((!stringp(v))) {
        return [null, [sym("trap"), "type", "Expected string"]];
      } else {
        return xaireByteIndexed(op, nth(3n, spec), v, tail(args), dgen, astk, mem);
      }
    }
  } else {
    const [ok, v] = xaireDerefMem(head(args), dgen, mem);
    if ((ok === null)) {
      return [null, v];
    } else if ((arity === 1n)) {
      if ((!numberp(v))) {
        return [null, [sym("trap"), "type", "Expected integer"]];
      } else {
        const text = (() => {
          switch (op) {
            case sym("byte"):
            {
              return bytesByte(al_mod(v, 256n));
            }
            case sym("u32"):
            {
              return bytesU32(al_mod(v, 4294967296n));
            }
            default:
            {
              return bytesU64(al_mod(v, 18446744073709551616n));
            }
          }
        })();
        return [true, [(al_eq(op, sym("byte")) ? text : xaireWrapArena(text, astk))]];
      }
    } else if ((!stringp(v))) {
      return [null, [sym("trap"), "type", "Expected string"]];
    } else {
      return xaireByteIndexed(op, nth(3n, spec), v, tail(args), dgen, astk, mem);
    }
  }
}

/** Reads a runtime operand without following references past the lifetime of their arena. */
/** @param {unknown} v @param {XaaeGenSet} dgen @param {XaaeIntMap} agen */
function xaireDerefLiveHref(v, dgen, agen) {
  const [ok, dv] = xaireDeref(v, dgen);
  if ((al_truthy(ok) && al_truthy(xaireTagHeadP(dv, sym("xaire-href"))))) {
    const [okl, res] = xaireCheckAddrLive(nth(1n, dv), dgen, agen);
    if (al_truthy(okl)) {
      return [true, dv];
    } else {
      return [null, res];
    }
  } else {
    return [ok, dv];
  }
}

/** Recognizes a user pair after shallow dereferencing (including AIR-L heap cons cells). */
/** @param {unknown} v @returns {boolean} */
function xaireRtPairP(v) {
  return (
    pairp(v) &&
    (al_bool((!al_truthy(xaireRawP(v)))) && al_bool((!al_truthy(xaireSpecialValP(v)))))
  );
}

/** Checks for a byte match using boxed source arguments and the public runtime errors. */
/** @param {XaaeAnyList} vals @param {XaaeGenSet} dgen @param {XaaeMemMap} mem */
function xaireRtStringEqAt(vals, dgen, mem) {
  if ((!(xaireListLen(vals) === 3n))) {
    return [null, [sym("trap"), "arity", "rt_b_string_eq_at expects 3 args"]];
  } else {
    const [ok1, s] = xaireDerefMem(nth(0n, vals), dgen, mem);
    if ((ok1 === null)) {
      return [null, s];
    } else {
      const [ok2, i] = xaireDerefMem(nth(1n, vals), dgen, mem);
      if ((ok2 === null)) {
        return [null, i];
      } else {
        const [ok3, pat] = xaireDerefMem(nth(2n, vals), dgen, mem);
        if ((ok3 === null)) {
          return [null, pat];
        } else if (((!stringp(s)) || (!stringp(pat)))) {
          return [null, [sym("trap"), "type", "Expected string\n"]];
        } else if ((!numberp(i))) {
          return [null, [sym("trap"), "type", "Expected integer\n"]];
        } else {
          return [true, [(al_truthy(xaireFixnumP(i)) ? ((i >= 0n) ? stringEqAt(s, i, pat) : null) : null)]];
        }
      }
    }
  }
}

/** Validates each cons cell and string independently, retaining the original first element for singleton joins. */
/** @param {string} sep @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeArenaStack} astk @param {XaaeStrList} rev */
function xaireRtJoinLoop(xs, sep, dgen, mem, astk, first, rev) {
  const [ok, v] = xaireDerefMem(xs, dgen, mem);
  if ((ok === null)) {
    return [null, v];
  } else if ((v === null)) {
    return [true, [((rev === null) ? "" : ((tail(rev) === null) ? first : xaireWrapArena(stringJoin(reverse(rev), sep), astk)))]];
  } else if ((!al_truthy(xaireRtPairP(v)))) {
    return [null, [sym("trap"), "type", "Expected pair\n"]];
  } else {
    const [oks, s] = xaireDeref(head(v), dgen);
    if ((oks === null)) {
      return [null, s];
    } else if ((!stringp(s))) {
      return [null, [sym("trap"), "type", "Expected string\n"]];
    } else {
      return xaireRtJoinLoop(tail(v), sep, dgen, mem, astk, ((rev === null) ? head(v) : first), cons(s, rev));
    }
  }
}

/** Validates separator and list elements for `rt_b_string_join` (both direct calls and closures). */
/** @param {XaaeAnyList} vals @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeArenaStack} astk */
function xaireRtStringJoin(vals, dgen, mem, astk) {
  if ((!(xaireListLen(vals) === 2n))) {
    return [null, [sym("trap"), "arity", "rt_b_string_join expects 2 args"]];
  } else {
    const [ok, sep] = xaireDeref(nth(1n, vals), dgen);
    if ((ok === null)) {
      return [null, sep];
    } else if ((!stringp(sep))) {
      return [null, [sym("trap"), "type", "Expected string\n"]];
    } else {
      return xaireRtJoinLoop(head(vals), sep, dgen, mem, astk, null, null);
    }
  }
}

/** Dispatches boxed sequence operations (`len`, `at`, `elt`), delegating packed vectors and slices to `xaire-call-packed-rt`. */
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeState} st @caps !try */
function xaireRtSequence(rname, vals, dgen, mem, st) {
  const lenP = al_equal(rname, "rt_b_len");
  const eltP = al_equal(rname, "rt_b_elt");
  const n = (al_truthy(lenP) ? 1n : 2n);
  if ((!(xaireListLen(vals) === n))) {
    return [null, [sym("trap"), "arity", (rname + " expects " + al_str(n) + " args")]];
  } else {
    const [ok, v] = xaireDerefLiveHref(head(vals), dgen, xaireStAgen(st));
    if ((ok === null)) {
      return [null, v];
    } else {
      const href = xaireTagHeadP(v, sym("xaire-href"));
      const addr = (al_truthy(href) ? nth(1n, v) : 0n);
      const hk = (
        (al_truthy(href) && (nth(2n, v) === 5n) && (!(mem === null)))
          ? xaireHrefHdrKind(addr, mem)
          : null
      );
      const hkm = (numberp(hk) ? hk : -1n);
      const vecLike = (
        vecp(v)
          ? true
          : al_or(
            xaireTagHeadP(v, sym("xaire-struct")),
            () => (al_bool((hkm === 104n)) || (al_bool((hkm === 120n)) || al_bool((hkm === 152n))))
          )
      );
      const listLike = (
        (v === null)
          ? true
          : al_or(xaireRtPairP(v), () => (al_truthy(href) ? al_bool((nth(2n, v) === 1n)) : null))
      );
      if (al_truthy(lenP)) {
        if (stringp(v)) {
          return [true, [al_len(v)]];
        } else if (al_truthy(slicep(v))) {
          return [true, [al_len(v)]];
        } else if (mapp(v)) {
          return [true, [xaireMapCount(v)]];
        } else if ((hkm === 168n)) {
          return xaireCallRt("rt_b_map_len", vals, st);
        } else if (((hkm === 56n) || (hkm === 88n) || (hkm === 136n) || (hkm === 184n) || (hkm === 248n))) {
          return [true, [xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"))]];
        } else if ((hkm === 200n)) {
          return [true, [xaireUnwrapInt(xaireMemLoad(mem, (addr + 24n), "i64"))]];
        } else if (Array.isArray(v)) {
          return [true, [al_len(v)]];
        } else if ((v instanceof Int32Array)) {
          return [true, [al_len(v)]];
        } else if ((v instanceof Uint8Array)) {
          return [true, [al_len(v)]];
        } else if ((v instanceof Float64Array)) {
          return [true, [al_len(v)]];
        } else if ((v instanceof Float32Array)) {
          return [true, [al_len(v)]];
        } else if (al_truthy(vecLike)) {
          return xaireCallRt("rt_b_vec_len", vals, st);
        } else if (al_truthy(listLike)) {
          return xaireRtListLength(v, dgen, mem, 0n);
        } else {
          return [null, [
            sym("trap"),
            "type",
            ("len expects str, vec, map, slice, or list, got " + xaireRtTypeName(v, mem) + "\n")
          ]];
        }
      } else if (stringp(v)) {
        return xaireCallRt((al_truthy(eltP) ? "rt_b_string_ref" : "rt_b_char_code_at"), vals, st);
      } else if (al_truthy(vecLike)) {
        return xaireCallRt("rt_b_vec_ref", vals, st);
      } else if (((!al_truthy(eltP)) && al_truthy(slicep(v)))) {
        return xaireCallRt("rt_b_slice_ref", vals, st);
      } else if (((!al_truthy(eltP)) && Array.isArray(v))) {
        return xaireCallRt("rt_b_i64_vec_ref", vals, st);
      } else if (((!al_truthy(eltP)) && (v instanceof Float64Array))) {
        return xaireCallRt("rt_b_f64_vec_ref", vals, st);
      } else if (((!al_truthy(eltP)) && (v instanceof Float32Array))) {
        return xaireCallRt("rt_b_f32_vec_ref", vals, st);
      } else if (((!al_truthy(eltP)) && (v instanceof Int32Array))) {
        return xaireCallRt("rt_b_i32_vec_ref", vals, st);
      } else if (((!al_truthy(eltP)) && (v instanceof Uint8Array))) {
        return xaireCallRt("rt_b_u8_vec_ref", vals, st);
      } else if ((al_truthy(listLike) || al_truthy(eltP))) {
        return xaireCallRt("rt_b_nth", [nth(1n, vals), v], st);
      } else {
        return [null, [
          sym("trap"),
          "type",
          ("at expects str, list, vec, typed vec, or slice, got " + xaireRtTypeName(v, mem) + "\n")
        ]];
      }
    }
  }
}

/** Names boxed values (including AIR-L heap f64, BigInt, and map hrefs) in polymorphic collection diagnostics. */
/** @param {unknown} v @param {XaaeMemMap} mem @returns {string} */
function xaireRtTypeName(v, mem) {
  if (numberp(v)) {
    return "integer";
  } else if (f64p(v)) {
    return "f64";
  } else if (symbolp(v)) {
    return "symbol";
  } else if (mapp(v)) {
    return "map";
  } else if (al_truthy(strbufp(v))) {
    return "strbuf";
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-clo")))) {
    return "function";
  } else if (al_truthy(xaireTagHeadP(v, sym("xaire-href")))) {
    const tg = nth(2n, v);
    if ((tg === 6n)) {
      return "integer";
    } else if ((tg === 4n)) {
      return "function";
    } else if (((tg === 5n) && (!(mem === null)))) {
      const hk = xaireHrefHdrKind(nth(1n, v), mem);
      if (al_equal(hk, 216n)) {
        return "f64";
      } else if (al_equal(hk, 168n)) {
        return "map";
      } else if (al_equal(hk, 208n)) {
        return "strbuf";
      } else {
        return "object";
      }
    } else {
      return "object";
    }
  } else {
    return "object";
  }
}

/** Reads either field without losing access to virtual heap-backed pairs. */
/** @param {boolean} carP @param {XaaeGenSet} dgen @param {XaaeMemMap} mem */
function xaireRtPairField(v, carP, dgen, mem) {
  const [ok, p] = xaireDerefMem(v, dgen, mem);
  if ((ok === null)) {
    return [null, p];
  } else if ((p === null)) {
    return [true, null];
  } else if ((!al_truthy(xaireRtPairP(p)))) {
    return [null, [sym("trap"), "type", "Expected pair\n"]];
  } else {
    return [true, (al_truthy(carP) ? head(p) : tail(p))];
  }
}

/** Implements pair accessors for both runtime calls and first-class closures. */
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeGenSet} dgen @param {XaaeMemMap} mem */
function xaireRtAccessor(rname, vals, dgen, mem) {
  if ((!(xaireListLen(vals) === 1n))) {
    return [null, [sym("trap"), "arity", (rname + " expects 1 arg")]];
  } else {
    const [ok, v] = xaireRtPairField(head(vals), (al_equal(rname, "rt_b_car") || (al_equal(rname, "rt_b_caar") || al_equal(rname, "rt_b_cdar"))), dgen, mem);
    if ((ok === null)) {
      return [null, v];
    } else if ((al_equal(rname, "rt_b_car") || al_equal(rname, "rt_b_cdr"))) {
      return [true, [v]];
    } else {
      const [ok2, w] = xaireRtPairField(v, (al_equal(rname, "rt_b_caar") || al_equal(rname, "rt_b_cadr")), dgen, mem);
      if (al_truthy(ok2)) {
        return [true, [w]];
      } else {
        return [null, w];
      }
    }
  }
}

/** Finds a member tail or association entry without copying it, preserving object identity. */
/** @param {boolean} assocP @param {XaaeGenSet} dgen @param {XaaeMemMap} mem */
function xaireRtListSearch(needle, xs, assocP, dgen, mem) {
  const [ok, v] = xaireDerefMem(xs, dgen, mem);
  if ((ok === null)) {
    return [null, v];
  } else if ((!al_truthy(xaireRtPairP(v)))) {
    return [true, [null]];
  } else {
    const [oke, entry] = (al_truthy(assocP) ? xaireDerefMem(head(v), dgen, mem) : [true, null]);
    if ((oke === null)) {
      return [null, entry];
    } else if ((al_truthy(assocP) && (!al_truthy(xaireRtPairP(entry))))) {
      return xaireRtListSearch(needle, tail(v), assocP, dgen, mem);
    } else {
      const [okm, hit] = xaireDeepEqualWl([cons(needle, (al_truthy(assocP) ? head(entry) : head(v)))], dgen, mem);
      if ((okm === null)) {
        return [null, hit];
      } else if (al_truthy(hit)) {
        return [true, [(al_truthy(assocP) ? head(v) : xs)]];
      } else {
        return xaireRtListSearch(needle, tail(v), assocP, dgen, mem);
      }
    }
  }
}

/** Moves a reversed prefix onto an arbitrary (possibly dotted) list tail. */
/** @param {XaaeAnyList} rev */
function xaireRtAppendPrefix(rev, tail_2) {
  if ((rev === null)) {
    return tail_2;
  } else {
    return xaireRtAppendPrefix(tail(rev), cons(head(rev), tail_2));
  }
}

/** Copies the cons prefixes of each argument except the final tail, which may be any value. */
/** @param {XaaeAnyList} rest @param {XaaeAnyList} rev @param {XaaeGenSet} dgen @param {XaaeMemMap} mem @param {XaaeArenaStack} astk */
function xaireRtAppendLoop(cur, rest, rev, dgen, mem, astk) {
  if ((rest === null)) {
    return [true, [((rev === null) ? cur : xaireWrapArena(xaireRtAppendPrefix(rev, cur), astk))]];
  } else {
    const [ok, v] = xaireDerefMem(cur, dgen, mem);
    if ((ok === null)) {
      return [null, v];
    } else if (al_truthy(xaireRtPairP(v))) {
      return xaireRtAppendLoop(tail(v), rest, cons(head(v), rev), dgen, mem, astk);
    } else {
      return xaireRtAppendLoop(head(rest), tail(rest), rev, dgen, mem, astk);
    }
  }
}

/** Applies the pure collection calls whose result can be represented as a host map or list. */
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeGenSet} dgen @param {XaaeIntMap} agen @param {XaaeMemMap} mem @param {XaaeArenaStack} astk */
function xaireRtMapOp(rname, vals, dgen, agen, mem, astk) {
  const keysP = al_equal(rname, "rt_b_map_keys");
  const pairsP = al_equal(rname, "rt_b_map_from_pairs");
  const mergeP = al_equal(rname, "rt_b_map_merge");
  const n = ((al_truthy(keysP) || al_truthy(pairsP)) ? 1n : 2n);
  if ((!(xaireListLen(vals) === n))) {
    return [null, [sym("trap"), "arity", (rname + " expects " + al_str(n) + " args")]];
  } else if (al_truthy(pairsP)) {
    return xaireRtMapPairs(head(vals), new Map(), dgen, agen, mem, astk);
  } else {
    const [ok, m] = xaireDerefMem(head(vals), dgen, mem);
    if ((ok === null)) {
      return [null, m];
    } else if ((!mapp(m))) {
      return [null, [sym("trap"), "type", "Expected map\n"]];
    } else if (al_truthy(keysP)) {
      return [true, [xaireWrapArena(xaireMapOrigKeys(m), astk)]];
    } else {
      const [ok2, k] = xaireDerefMem(nth(1n, vals), dgen, mem);
      if ((ok2 === null)) {
        return [null, k];
      } else if (al_truthy(mergeP)) {
        if ((!mapp(k))) {
          return [null, [sym("trap"), "type", "Expected map\n"]];
        } else {
          return [true, [xaireWrapArena(xaireMapMerge(m, k), astk)]];
        }
      } else {
        const [ok3, err] = xaireCheckNoDeadWl([nth(1n, vals)], dgen, agen);
        if (al_truthy(ok3)) {
          return [true, [xaireWrapArena(mapDel(m, xaireMapKey(k, mem)), astk)]];
        } else {
          return [null, err];
        }
      }
    }
  }
}

/** Builds the map in source order so the last occurrence of each key wins. */
/** @param {XaaeAnyMap} m @param {XaaeGenSet} dgen @param {XaaeIntMap} agen @param {XaaeMemMap} mem @param {XaaeArenaStack} astk */
function xaireRtMapPairs(xs, m, dgen, agen, mem, astk) {
  const [ok, v] = xaireDerefMem(xs, dgen, mem);
  if ((ok === null)) {
    return [null, v];
  } else if ((!al_truthy(xaireRtPairP(v)))) {
    return [true, [xaireWrapArena(m, astk)]];
  } else {
    const [oke, entry] = xaireDerefMem(head(v), dgen, mem);
    if ((oke === null)) {
      return [null, entry];
    } else if ((!al_truthy(xaireRtPairP(entry)))) {
      return [null, [sym("trap"), "type", "Expected pair\n"]];
    } else {
      const [okc, err] = xaireCheckNoDeadWl([head(entry)], dgen, agen);
      if ((okc === null)) {
        return [null, err];
      } else {
        const [okk, key] = xaireDerefMem(head(entry), dgen, mem);
        if (al_truthy(okk)) {
          return xaireRtMapPairs(tail(v), xaireMapPutKey(m, key, tail(entry), mem), dgen, agen, mem, astk);
        } else {
          return [null, key];
        }
      }
    }
  }
}

/** Host closure sentinel substituted for VM closures during format-sexp/format-program so nested functions print as #<fn>. */
function xaireFmtFnSentinel(x) {
  return x;
}

/** Unforgeable private closure tag marking pre-formatted opaque AIR-L heap values (e.g. kind-168 maps of any length). */
function xaireFmtRawTag(x) {
  return cons(x, null);
}

/** Formats non-structural tag-5 AIR-L heap objects (#<map:N>, packed vecs, pid, future, or #<obj>) in O(1). */
/** @param {unknown} addr @param {bigint} hk @param {XaaeMemMap} mem @returns {string} */
function xaireHrefOpaqueSexp(addr, hk, mem) {
  if ((hk === 168n)) {
    const mlen = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
    if ((numberp(mlen) && (mlen >= 0n))) {
      return ("#<map:" + (numberToString(mlen) + ">"));
    } else {
      return "#<obj>";
    }
  } else if (((hk === 136n) || (hk === 56n) || (hk === 88n) || (hk === 184n) || (hk === 248n))) {
    const vlen = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
    const pfx = ((hk === 136n) ? "#<i64-vec:" : ((hk === 56n) ? "#<f64-vec:" : ((hk === 88n) ? "#<f32-vec:" : ((hk === 184n) ? "#<i32-vec:" : "#<u8-vec:"))));
    if ((numberp(vlen) && (vlen >= 0n))) {
      return (pfx + (numberToString(vlen) + ">"));
    } else {
      return "#<obj>";
    }
  } else if ((hk === 176n)) {
    return "#<future>";
  } else if ((hk === 72n)) {
    const pv = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
    if (numberp(pv)) {
      const u = xaireUwrap(pv, 64n);
      const hi = al_div(u, 4294967296n);
      const lo = al_mod(u, 4294967296n);
      return ("#<pid:" + (numberToString(hi) + ("." + (numberToString(lo) + ">"))));
    } else {
      return "#<obj>";
    }
  } else {
    return "#<obj>";
  }
}

/**
 * Walks a cons spine (host pairs or tag-1 heap hrefs) while checking arena liveness at each link.
 * Returns (values ok elems-in-order dotted-tail), with dotted-tail nil for proper lists.
 */
/** @param {unknown} cur @param {XaaeMemMap} mem @param {XaaeGenSet} dgen @param {XaaeIntMap} agen @param {XaaeAnyList} revAcc */
function xaireReifyCollectSpine(cur, mem, dgen, agen, revAcc) {
  const [ok, dv] = xaireDerefLiveHref(cur, dgen, agen);
  if ((ok === null)) {
    return [null, dv, null];
  } else if ((dv === null)) {
    return [true, reverse(revAcc), null];
  } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (nth(2n, dv) === 1n) && (!(mem === null)))) {
    const addr = nth(1n, dv);
    return xaireReifyCollectSpine(xaireMemLoad(mem, (addr + 16n), "val"), mem, dgen, agen, cons(xaireMemLoad(mem, (addr + 8n), "val"), revAcc));
  } else if (al_truthy(xaireRtPairP(dv))) {
    return xaireReifyCollectSpine(tail(dv), mem, dgen, agen, cons(head(dv), revAcc));
  } else {
    return [true, reverse(revAcc), dv];
  }
}

/**
 * Explicit-stack iterative state machine reifying VM wrappers, closures, and AIR-L heap values at arbitrary depth.
 * Returns (values ok reified-val has-raw-p) without host-stack recursion.
 */
/** @param {string} mode @param {unknown} v @param {XaaeAnyList} stk @param {boolean} hasRaw @param {XaaeMemMap} mem @param {XaaeGenSet} dgen @param {XaaeIntMap} agen */
function xaireReifySexpLoop(mode, v, stk, hasRaw, mem, dgen, agen) {
  if (al_eq(mode, sym("enter"))) {
    const [ok, dv] = xaireDerefLiveHref(v, dgen, agen);
    if ((ok === null)) {
      return [null, dv, null];
    } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-clo")))) {
      const [okc, err] = xaireCheckNoDeadWl(nth(2n, dv), dgen, agen);
      if ((okc === null)) {
        return [null, err, null];
      } else {
        return xaireReifySexpLoop(sym("ret"), xaireFmtFnSentinel, stk, hasRaw, mem, dgen, agen);
      }
    } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-fut")))) {
      const [okc, err] = xaireCheckNoDeadWl([nth(1n, dv)], dgen, agen);
      if ((okc === null)) {
        return [null, err, null];
      } else {
        return xaireReifySexpLoop(sym("ret"), cons(xaireFmtRawTag, "#<future>"), stk, true, mem, dgen, agen);
      }
    } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))) {
      const sk = nth(1n, dv);
      if ((al_equal(sk, "vec") || al_equal(sk, "raw-f64-struct") || al_equal(sk, "raw-i64-struct"))) {
        const items = nth(2n, dv);
        if ((items === null)) {
          return xaireReifySexpLoop(sym("ret"), [], stk, hasRaw, mem, dgen, agen);
        } else {
          return xaireReifySexpLoop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), null], stk), hasRaw, mem, dgen, agen);
        }
      } else {
        return xaireReifySexpLoop(sym("ret"), cons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen);
      }
    } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-href")))) {
      const addr = nth(1n, dv);
      const htag = nth(2n, dv);
      if (((htag === 1n) && (!(mem === null)))) {
        const [oks, elems, tail_2] = xaireReifyCollectSpine(dv, mem, dgen, agen, null);
        if ((oks === null)) {
          return [null, elems, null];
        } else {
          return xaireReifySexpLoop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), null, al_bool((!(tail_2 === null))), tail_2], stk), hasRaw, mem, dgen, agen);
        }
      } else if ((htag === 4n)) {
        return xaireReifySexpLoop(sym("ret"), xaireFmtFnSentinel, stk, hasRaw, mem, dgen, agen);
      } else if (((htag === 5n) && (!(mem === null)))) {
        const hk = xaireHrefHdrKind(addr, mem);
        if ((numberp(hk) && (hk === 104n))) {
          const vlen = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
          if ((numberp(vlen) && (vlen >= 0n))) {
            const items = xaireHrefVecToList(mem, addr, 0n, vlen, null);
            if ((items === null)) {
              return xaireReifySexpLoop(sym("ret"), [], stk, hasRaw, mem, dgen, agen);
            } else {
              return xaireReifySexpLoop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), null], stk), hasRaw, mem, dgen, agen);
            }
          } else {
            return xaireReifySexpLoop(sym("ret"), cons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen);
          }
        } else if ((numberp(hk) && ((hk === 120n) || (hk === 152n)))) {
          const totb = xaireHrefTotb(addr, mem);
          if ((totb >= 16n)) {
            const fs = xaireHrefRawStructFields(mem, addr, 16n, totb, al_bool((hk === 120n)), null);
            return xaireReifySexpLoop(sym("enter"), xaireMemLoad(mem, (addr + 8n), "val"), cons([sym("raw-struct"), fs], stk), hasRaw, mem, dgen, agen);
          } else {
            return xaireReifySexpLoop(sym("ret"), cons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen);
          }
        } else if ((numberp(hk) && (hk === 216n))) {
          return xaireReifySexpLoop(sym("ret"), xaireUnwrapF64(xaireMemLoad(mem, (addr + 8n), "f64")), stk, hasRaw, mem, dgen, agen);
        } else if (numberp(hk)) {
          return xaireReifySexpLoop(sym("ret"), cons(xaireFmtRawTag, xaireHrefOpaqueSexp(addr, hk, mem)), stk, true, mem, dgen, agen);
        } else {
          return xaireReifySexpLoop(sym("ret"), cons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen);
        }
      } else if (((htag === 6n) && (!(mem === null)))) {
        const iv = xaireHrefBigintVal(addr, mem);
        if (numberp(iv)) {
          return xaireReifySexpLoop(sym("ret"), iv, stk, hasRaw, mem, dgen, agen);
        } else {
          return xaireReifySexpLoop(sym("ret"), cons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen);
        }
      } else {
        return xaireReifySexpLoop(sym("ret"), cons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen);
      }
    } else if (al_truthy(xaireRtPairP(dv))) {
      const [oks, elems, tail_2] = xaireReifyCollectSpine(dv, mem, dgen, agen, null);
      if ((oks === null)) {
        return [null, elems, null];
      } else {
        return xaireReifySexpLoop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), null, al_bool((!(tail_2 === null))), tail_2], stk), hasRaw, mem, dgen, agen);
      }
    } else if (vecp(dv)) {
      const items = xaireVecToList(dv);
      if ((items === null)) {
        return xaireReifySexpLoop(sym("ret"), [], stk, hasRaw, mem, dgen, agen);
      } else {
        return xaireReifySexpLoop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), null], stk), hasRaw, mem, dgen, agen);
      }
    } else if (mapp(dv)) {
      const [okm, err] = xaireCheckNoDeadWl([dv], dgen, agen);
      if ((okm === null)) {
        return [null, err, null];
      } else {
        return xaireReifySexpLoop(sym("ret"), xaireMapPlain(dv), stk, hasRaw, mem, dgen, agen);
      }
    } else {
      return xaireReifySexpLoop(sym("ret"), dv, stk, hasRaw, mem, dgen, agen);
    }
  } else if ((stk === null)) {
    return [true, v, hasRaw];
  } else {
    const fr = head(stk);
    const rest = tail(stk);
    const ftag = head(fr);
    if (al_eq(ftag, sym("vec-items"))) {
      const rem = nth(1n, fr);
      const ndone = cons(v, nth(2n, fr));
      if ((rem === null)) {
        return xaireReifySexpLoop(sym("ret"), xaireListToVec(reverse(ndone)), rest, hasRaw, mem, dgen, agen);
      } else {
        return xaireReifySexpLoop(sym("enter"), head(rem), cons([sym("vec-items"), tail(rem), ndone], rest), hasRaw, mem, dgen, agen);
      }
    } else if (al_eq(ftag, sym("raw-struct"))) {
      return xaireReifySexpLoop(sym("ret"), xaireListToVec(cons(v, nth(1n, fr))), rest, hasRaw, mem, dgen, agen);
    } else if (al_eq(ftag, sym("list-elems"))) {
      const rem = nth(1n, fr);
      const ndone = cons(v, nth(2n, fr));
      const hasTail = nth(3n, fr);
      const rawTail = nth(4n, fr);
      if ((!(rem === null))) {
        return xaireReifySexpLoop(sym("enter"), head(rem), cons([sym("list-elems"), tail(rem), ndone, hasTail, rawTail], rest), hasRaw, mem, dgen, agen);
      } else if (al_truthy(hasTail)) {
        return xaireReifySexpLoop(sym("enter"), rawTail, cons([sym("list-tail"), ndone], rest), hasRaw, mem, dgen, agen);
      } else {
        return xaireReifySexpLoop(sym("ret"), reverse(ndone), rest, hasRaw, mem, dgen, agen);
      }
    } else {
      return xaireReifySexpLoop(sym("ret"), xaireRtAppendPrefix(nth(1n, fr), v), rest, hasRaw, mem, dgen, agen);
    }
  }
}

/** Reifies VM wrappers, nested closures, and AIR-L heap objects iteratively for S-expression and program formatting. */
/** @param {unknown} v @param {XaaeMemMap} mem @param {XaaeGenSet} dgen @param {XaaeIntMap} agen */
function xaireReifySexpVal(v, mem, dgen, agen) {
  return xaireReifySexpLoop(sym("enter"), v, null, null, mem, dgen, agen);
}

/** Collects elements along a reified cons spine while stopping before any opaque `(xaire-fmt-raw-tag . text)` tail. */
/** @param {unknown} p @param {XaaeAnyList} acc @returns {[XaaeAnyList, unknown]} */
function xaireCollectReifiedPair(p, acc) {
  if ((pairp(p) && (!(al_eq(head(p), xaireFmtRawTag))))) {
    return xaireCollectReifiedPair(tail(p), cons(head(p), acc));
  } else {
    return cons(acc, p);
  }
}

/** Verifies that a reified host value is a nil-terminated proper list without treating raw-tag cells as pairs. */
/** @param {unknown} xs @returns {boolean} */
function xaireReifyProperListP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && (!(al_eq(head(xs), xaireFmtRawTag))))) {
    return xaireReifyProperListP(tail(xs));
  } else {
    return null;
  }
}

/** Explicit-stack formatter matching native `format-sexp` at arbitrary nesting depth, including opaque AIR-L heap tags. */
/** @param {XaaeFmtStk} stk @param {XaaeStrList} out @returns {string} */
function xaireFormatSexpLoop(stk, out) {
  if ((stk === null)) {
    return bytesConcat(reverse(out));
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const tag = head(top);
    const item = tail(top);
    if ((tag === 0n)) {
      return xaireFormatSexpLoop(rem, cons(item, out));
    } else if ((pairp(item) && al_eq(head(item), xaireFmtRawTag))) {
      return xaireFormatSexpLoop(rem, cons(tail(item), out));
    } else if (pairp(item)) {
      const col = xaireCollectReifiedPair(item, null);
      return xaireFormatSexpLoop(xairePushSepItems(
        reverse(head(col)),
        (
          (tail(col) === null)
            ? cons(cons(0n, ")"), rem)
            : cons(cons(0n, " . "), cons(cons(1n, tail(col)), cons(cons(0n, ")"), rem)))
        )
      ), cons("(", out));
    } else if (vecp(item)) {
      const es = xaireVecToList(item);
      return xaireFormatSexpLoop(xairePushSepItems(es, cons(cons(0n, ")"), rem)), cons("#(", out));
    } else {
      return xaireFormatSexpLoop(rem, cons(formatSexp(item), out));
    }
  }
}

/** Formats a reified value into its canonical native S-expression string representation. */
/** @param {unknown} rv @returns {string} */
function xaireFormatSexpReified(rv) {
  return xaireFormatSexpLoop([cons(1n, rv)], null);
}

/** Picks a lowercase alphanumeric prefix absent from `flat` so placeholder symbols cannot collide with program text. */
/** @param {string} flat @param {string} pfx @returns {string} */
function xaireFreshRawPrefix(flat, pfx) {
  if ((stringFind(flat, pfx, 0n) < 0n)) {
    return pfx;
  } else {
    return xaireFreshRawPrefix(flat, (pfx + "x"));
  }
}

/** Replaces all occurrences of `needle` in `s` with `rep` tail-recursively. */
/** @param {string} s @param {string} needle @param {string} rep @param {bigint} pos @param {XaaeStrList} acc @returns {string} */
function xaireStrReplaceLoop(s, needle, rep, pos, acc) {
  const hit = stringFind(s, needle, pos);
  if ((hit < 0n)) {
    return bytesConcat(reverse(cons(al_sub(s, pos, al_len(s)), acc)));
  } else {
    return xaireStrReplaceLoop(s, needle, rep, (hit + al_len(needle)), cons(rep, cons(al_sub(s, pos, hit), acc)));
  }
}

/** Substitutes recorded `(placeholder . raw-text)` pairs back into formatted program output. */
/** @param {string} text @param {XaaePairList<string, string>} subs @returns {string} */
function xaireApplyRawSubs(text, subs) {
  if ((subs === null)) {
    return text;
  } else {
    const pr = head(subs);
    return xaireApplyRawSubs(xaireStrReplaceLoop(text, head(pr), tail(pr), 0n, null), tail(subs));
  }
}

/** Iteratively replaces `(xaire-fmt-raw-tag . text)` leaves with collision-free lowercase symbols for `format-program`. */
/** @param {string} mode @param {unknown} v @param {XaaeAnyList} stk @param {string} pfx @param {bigint} idx @param {XaaePairList<string, string>} subs */
function xaireSubstRawLoop(mode, v, stk, pfx, idx, subs) {
  if (al_eq(mode, sym("enter"))) {
    if ((pairp(v) && al_eq(head(v), xaireFmtRawTag))) {
      const tok = (pfx + (numberToString(idx) + "z"));
      return xaireSubstRawLoop(sym("ret"), stringToSymbol(tok), stk, pfx, al_wrap((idx + 1n)), cons(cons(tok, tail(v)), subs));
    } else if (pairp(v)) {
      const col = xaireCollectReifiedPair(v, null);
      const elems = reverse(head(col));
      const tail_2 = tail(col);
      return xaireSubstRawLoop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), null, al_bool((!(tail_2 === null))), tail_2], stk), pfx, idx, subs);
    } else if (vecp(v)) {
      const items = xaireVecToList(v);
      if ((items === null)) {
        return xaireSubstRawLoop(sym("ret"), [], stk, pfx, idx, subs);
      } else {
        return xaireSubstRawLoop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), null], stk), pfx, idx, subs);
      }
    } else {
      return xaireSubstRawLoop(sym("ret"), v, stk, pfx, idx, subs);
    }
  } else if ((stk === null)) {
    return [v, subs];
  } else {
    const fr = head(stk);
    const rest = tail(stk);
    const ftag = head(fr);
    if (al_eq(ftag, sym("vec-items"))) {
      const rem = nth(1n, fr);
      const ndone = cons(v, nth(2n, fr));
      if ((rem === null)) {
        return xaireSubstRawLoop(sym("ret"), xaireListToVec(reverse(ndone)), rest, pfx, idx, subs);
      } else {
        return xaireSubstRawLoop(sym("enter"), head(rem), cons([sym("vec-items"), tail(rem), ndone], rest), pfx, idx, subs);
      }
    } else if (al_eq(ftag, sym("list-elems"))) {
      const rem = nth(1n, fr);
      const ndone = cons(v, nth(2n, fr));
      const hasTail = nth(3n, fr);
      const rawTail = nth(4n, fr);
      if ((!(rem === null))) {
        return xaireSubstRawLoop(sym("enter"), head(rem), cons([sym("list-elems"), tail(rem), ndone, hasTail, rawTail], rest), pfx, idx, subs);
      } else if (al_truthy(hasTail)) {
        return xaireSubstRawLoop(sym("enter"), rawTail, cons([sym("list-tail"), ndone], rest), pfx, idx, subs);
      } else {
        return xaireSubstRawLoop(sym("ret"), reverse(ndone), rest, pfx, idx, subs);
      }
    } else {
      return xaireSubstRawLoop(sym("ret"), xaireRtAppendPrefix(nth(1n, fr), v), rest, pfx, idx, subs);
    }
  }
}

/** Formats a reified proper list of forms via host `format-program`, preserving any opaque AIR-L heap summaries. */
/** @param {unknown} rv @param {boolean} hasRaw @returns {string} */
function xaireFormatProgramReified(rv, hasRaw) {
  if ((hasRaw === null)) {
    return formatProgram(rv);
  } else {
    const pfx = xaireFreshRawPrefix(xaireFormatSexpReified(rv), "xairerawtok");
    const [clean, subs] = xaireSubstRawLoop(sym("enter"), rv, null, pfx, 0n, null);
    return xaireApplyRawSubs(formatProgram(clean), subs);
  }
}

/** Runs public conversion, reader, and digest builtins on dereferenced arguments with source-style traps. */
/** @param {string} rname @param {XaaeAnyList} vals @param {XaaeGenSet} dgen @param {XaaeIntMap} agen @param {XaaeMemMap} mem @param {XaaeArenaStack} astk */
function xaireRtTextOp(rname, vals, dgen, agen, mem, astk) {
  const hmacP = al_equal(rname, "rt_b_hmac_sha256");
  const n = (al_truthy(hmacP) ? 2n : 1n);
  const op = head(vals);
  if ((!(xaireListLen(vals) === n))) {
    return [null, [sym("trap"), "arity", (rname + " expects " + al_str(n) + " args")]];
  } else {
    const [okl, lv] = xaireDerefLiveHref(op, dgen, agen);
    if ((okl === null)) {
      return [null, lv];
    } else {
      const [ok, v] = xaireDerefMem(lv, dgen, mem);
      if ((ok === null)) {
        return [null, v];
      } else if (al_equal(rname, "rt_b_number_to_string")) {
        if (numberp(v)) {
          return [true, [xaireWrapArena(numberToString(v), astk)]];
        } else {
          return [null, [sym("trap"), "type", "Expected integer\n"]];
        }
      } else if (al_equal(rname, "rt_b_symbol_to_string")) {
        if (((v === null) || symbolp(v))) {
          return [true, [((v === null) ? "nil" : symbolToString(v))]];
        } else {
          return [null, [sym("trap"), "type", "Runtime type error\n"]];
        }
      } else if ((al_equal(rname, "rt_b_str") && stringp(v))) {
        return [true, [op]];
      } else if ((al_equal(rname, "rt_b_str") &&
        (numberp(v) || f64p(v) || al_truthy(slicep(v)) || (v === null) || symbolp(v)))) {
        return [true, [xaireWrapArena(al_str(v), astk)]];
      } else if ((al_equal(rname, "rt_b_format_sexp") ||
        al_equal(rname, "rt_b_str") ||
        al_equal(rname, "rt_b_format_program"))) {
        const [okc, err] = xaireCheckNoDeadWl([op], dgen, agen);
        if ((okc === null)) {
          return [null, err];
        } else {
          const [okr, rv, hasRaw] = xaireReifySexpVal(op, mem, dgen, agen);
          if ((okr === null)) {
            return [null, rv];
          } else if (al_equal(rname, "rt_b_format_program")) {
            if (al_truthy(xaireReifyProperListP(rv))) {
              return [true, [xaireWrapArena(xaireFormatProgramReified(rv, hasRaw), astk)]];
            } else {
              return [null, [sym("trap"), "type", "Expected pair\n"]];
            }
          } else {
            return [true, [xaireWrapArena(xaireFormatSexpReified(rv), astk)]];
          }
        }
      } else if ((!stringp(v))) {
        return [null, [sym("trap"), "type", "Expected string\n"]];
      } else if (al_equal(rname, "rt_b_parse_lisp")) {
        const r = xaireSafeParseLisp(v);
        if (al_truthy(xaireErrP(r))) {
          return [null, [sym("trap"), "user", tail(r)]];
        } else {
          return [true, [xaireWrapArena(tail(r), astk)]];
        }
      } else if (al_truthy(hmacP)) {
        const [ok2, s] = xaireDerefMem(nth(1n, vals), dgen, mem);
        if ((ok2 === null)) {
          return [null, s];
        } else if ((!stringp(s))) {
          return [null, [sym("trap"), "type", "Expected string\n"]];
        } else {
          return [true, [xaireWrapArena(hmacSha256(v, s), astk)]];
        }
      } else {
        return [true, [xaireWrapArena(sha256(v), astk)]];
      }
    }
  }
}

/** Uses the host fixnum operations after checking source-level arity and operand types. */
/** @param {string} op @param {XaaeAnyList} vals @param {XaaeGenSet} dgen */
function xaireRtFx(op, vals, dgen) {
  const n = xaireListLen(vals);
  const unary = (al_bool((n === 1n)) && al_equal(op, "fx-"));
  if ((!(al_truthy(unary) || (n === 2n)))) {
    return [null, [sym("trap"), "arity", "Arity mismatch\n"]];
  } else {
    const [ok, vs] = xaireDerefList(vals, dgen, null);
    if ((ok === null)) {
      return [null, vs];
    } else {
      const a = (al_truthy(unary) ? 0n : head(vs));
      const b = (al_truthy(unary) ? head(vs) : nth(1n, vs));
      if ((!(al_truthy(xaireFixnumP(a)) && al_truthy(xaireFixnumP(b))))) {
        return [null, [sym("trap"), "type", "Expected integer\n"]];
      } else if (((b === 0n) && (al_equal(op, "fx/") || al_equal(op, "fxmod")))) {
        return [null, [sym("trap"), "div0", "Division by zero\n"]];
      } else {
        return [true, [(al_equal(op, "fx+") ? al_wrap((a + b)) : (al_equal(op, "fx-") ? al_wrap((a - b)) : (al_equal(op, "fx*") ? al_wrap((a * b)) : (al_equal(op, "fx/") ? al_wrap(al_div(a, b)) : (al_equal(op, "fxmod") ? al_mod(a, b) : (al_equal(op, "fx<") ? al_bool((a < b)) : (al_equal(op, "fx>") ? al_bool((a > b)) : (al_equal(op, "fx<=") ? al_bool((a <= b)) : (al_equal(op, "fx>=") ? al_bool((a >= b)) : (al_equal(op, "fx=") ? al_bool((a === b)) : (al_equal(op, "fxand") ? (a & b) : (al_equal(op, "fxor") ? (a | b) : (al_equal(op, "fxxor") ? (a ^ b) : (al_equal(op, "fxshl") ? al_wrap((a << (b & 63n))) : (al_equal(op, "fxmulhi") ? fxmulhi(a, b) : (a >> (b & 63n)))))))))))))))))]];
      }
    }
  }
}

/** Maps each fixnum runtime entry point to its source-level builtin name. */
/** @param {string} rname */
function xaireRtFxName(rname) {
  if (al_equal(rname, "rt_b_fx_add")) {
    return "fx+";
  } else if ((al_equal(rname, "rt_b_fx_sub") || al_equal(rname, "rt_b_fx_sub_v"))) {
    return "fx-";
  } else if (al_equal(rname, "rt_b_fx_mul")) {
    return "fx*";
  } else if (al_equal(rname, "rt_b_fx_div")) {
    return "fx/";
  } else if (al_equal(rname, "rt_b_fx_mod")) {
    return "fxmod";
  } else if (al_equal(rname, "rt_b_fx_lt")) {
    return "fx<";
  } else if (al_equal(rname, "rt_b_fx_gt")) {
    return "fx>";
  } else if (al_equal(rname, "rt_b_fx_le")) {
    return "fx<=";
  } else if (al_equal(rname, "rt_b_fx_ge")) {
    return "fx>=";
  } else if (al_equal(rname, "rt_b_fx_eq")) {
    return "fx=";
  } else if (al_equal(rname, "rt_b_fxand")) {
    return "fxand";
  } else if (al_equal(rname, "rt_b_fxor")) {
    return "fxor";
  } else if (al_equal(rname, "rt_b_fxxor")) {
    return "fxxor";
  } else if (al_equal(rname, "rt_b_fxshl")) {
    return "fxshl";
  } else if (al_equal(rname, "rt_b_fxshr")) {
    return "fxshr";
  } else if (al_equal(rname, "rt_b_fxmulhi")) {
    return "fxmulhi";
  } else {
    return null;
  }
}

/** Extracts the element count of a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, returning `nil` otherwise. */
// local
/** @param {unknown} dv @param {XaaeMemMap} mem */
function xaireVecLenVal(dv, mem) {
  if (vecp(dv)) {
    return al_len(dv);
  } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))) {
    return xaireListLen(nth(2n, dv));
  } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (nth(2n, dv) === 5n))) {
    const addr = nth(1n, dv);
    const hk = xaireHrefHdrKind(addr, mem);
    if (al_equal(hk, 104n)) {
      return xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
    } else if ((al_equal(hk, 120n) || al_equal(hk, 152n))) {
      return al_div((xaireHrefTotb(addr, mem) - 8n), 8n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Reads element `idx-v` from a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, boxing raw fields in `astk`. */
// local
/** @param {unknown} dv @param {unknown} idxV @param {string} op @param {XaaeMemMap} mem @param {XaaeArenaStack} astk */
function xaireVecRefVal(dv, idxV, op, mem, astk) {
  if (vecp(dv)) {
    return xaireOkStar((idx(xaireResolveIdx(idxV, al_len(dv), op)))(), [true, al_vec_ref(dv, idx)]);
  } else if (al_truthy(xaireTagHeadP(dv, sym("xaire-struct")))) {
    const fs = nth(2n, dv);
    return xaireOkStar((idx(xaireResolveIdx(idxV, xaireListLen(fs), op)))(), [true, nth(idx, fs)]);
  } else if ((al_truthy(xaireTagHeadP(dv, sym("xaire-href"))) && (nth(2n, dv) === 5n))) {
    const addr = nth(1n, dv);
    const hk = xaireHrefHdrKind(addr, mem);
    if (al_equal(hk, 104n)) {
      const vlen = xaireUnwrapInt(xaireMemLoad(mem, (addr + 8n), "i64"));
      return xaireOkStar(
        (idx(xaireResolveIdx(idxV, vlen, op)))(),
        [true, xaireMemLoad(mem, (addr + 16n + (idx * 8n)), "val")]
      );
    } else if ((al_equal(hk, 120n) || al_equal(hk, 152n))) {
      const nfields = al_div((xaireHrefTotb(addr, mem) - 8n), 8n);
      return xaireOkStar(
        (idx(xaireResolveIdx(idxV, nfields, op)))(),
        [true, ((idx === 0n) ? xaireMemLoad(mem, (addr + 8n), "val") : ((hk === 120n) ? xaireWrapArena(xaireUnwrapF64(xaireMemLoad(mem, (addr + 16n + ((idx - 1n) * 8n)), "f64")), astk) : (() => {
          const iv = xaireUnwrapInt(xaireMemLoad(mem, (addr + 16n + ((idx - 1n) * 8n)), "i64"));
          if (al_truthy(xaireFixnumP(iv))) {
            return iv;
          } else {
            return xaireWrapArena(iv, astk);
          }
        })()))]
      );
    } else {
      return xaireTrap("type", (op + " expects vec or struct"));
    }
  } else {
    return xaireTrap("type", (op + " expects vec or struct"));
  }
}

