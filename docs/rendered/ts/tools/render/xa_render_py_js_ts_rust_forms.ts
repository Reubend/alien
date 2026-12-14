// [Alien pure view (ts) | 98 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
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
function al_at(v: any, i: any): any { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)
function al_soft_fma(a: number, b: number, c: number, p: number, minExp: number): number {
  if (!Number.isFinite(a) || !Number.isFinite(b)) return a * b + c;
  if (!Number.isFinite(c)) return c;
  const view = new DataView(new ArrayBuffer(8));
  function unpack(x: number): [bigint, number, boolean] {
    view.setFloat64(0, x);
    const bits = view.getBigUint64(0), e = Number((bits >> 52n) & 2047n);
    const negative = (bits >> 63n) !== 0n;
    const m = (bits & ((1n << 52n) - 1n)) | (e === 0 ? 0n : 1n << 52n);
    return [negative ? -m : m, Math.max(1, e) - 1075, negative];
  }
  const [am, ae, an] = unpack(a), [bm, be, bn] = unpack(b), [cm, ce, cn] = unpack(c);
  const pe = ae + be, base = Math.min(pe, ce);
  const sum = ((am * bm) << BigInt(pe - base)) + (cm << BigInt(ce - base));
  if (sum === 0n) return an !== bn && cn ? -0 : 0;
  const mag = sum < 0n ? -sum : sum;
  const shift = Math.max(0, mag.toString(2).length - p, minExp - base);
  let q = mag >> BigInt(shift);
  if (shift > 0) {
    const half = 1n << BigInt(shift - 1), rem = mag - (q << BigInt(shift));
    if (rem > half || (rem === half && (q & 1n) !== 0n)) q += 1n;
  }
  const e = base + shift;
  // Construct the scale exactly (including subnormal powers of two).
  view.setBigUint64(0, e < -1022 ? 1n << BigInt(e + 1074) : BigInt(Math.min(e, 1024) + 1023) << 52n);
  const rounded = Number(q) * view.getFloat64(0);
  return sum < 0n ? -rounded : rounded;
}
function al_f64_fma(a: number, b: number, c: number): number {
  return al_soft_fma(a, b, c, 53, -1074);
}
function al_f64_floor(x: number): number { return Math.floor(x); }
function al_f64_ceil(x: number): number { return Math.ceil(x); }
function al_f64_trunc(x: number): number { return Math.trunc(x); }
function al_f32_fma(a: number, b: number, c: number): number {
  return Math.fround(al_soft_fma(Math.fround(a), Math.fround(b), Math.fround(c), 24, -149));
}
function al_f16_widen(h: bigint): number {
  const sign = (h & 0x8000n) << 48n, exp = (h >> 10n) & 31n;
  let frac = h & 1023n;
  if (exp === 0n) return (sign !== 0n ? -1 : 1) * (Number(frac) / 16777216);
  if (exp === 31n && frac !== 0n) frac |= 512n; // Quiet, preserving sign and payload where exposed by the engine.
  const view = new DataView(new ArrayBuffer(8));
  view.setBigUint64(0, sign | ((exp === 31n ? 2047n : exp + 1008n) << 52n) | (frac << 42n));
  return view.getFloat64(0);
}
function al_f16_narrow(x: number): bigint {
  const view = new DataView(new ArrayBuffer(4));
  view.setFloat32(0, x);
  const bits = view.getUint32(0);
  const sign = (bits >>> 16) & 0x8000, exp = (bits >>> 23) & 255, frac = bits & 0x7fffff;
  if (exp === 255 && frac !== 0) return 0x7e00n;
  if (exp >= 143) return BigInt(sign | 0x7c00);
  if (exp < 102) return BigInt(sign);
  const shift = exp >= 113 ? 13 : 126 - exp;
  const mant = exp >= 113 ? frac : frac | 0x800000;
  const base = exp >= 113 ? (exp - 112) << 10 : 0;
  // Add half minus one, plus the retained bit for ties-to-even.
  const rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >>> shift) & 1)) >>> shift;
  return BigInt(sign | (base + rounded));
}

/** Emit the Python float bridge. FastTwoSum and round-to-odd leave only one binary32 rounding. */
// local
function xarPyFpxPrelude(used: ReadonlyMap<unknown, unknown>): string {
  return ((
    (used.has("al_f32_fma") || used.has("al_f16_narrow"))
      ? ("def al_round_f32(x):\n" + "    import math, struct\n" + "    try:\n        return struct.unpack('>f', struct.pack('>f', x))[0]\n" + "    except OverflowError:\n        return math.copysign(math.inf, x)\n")
      : ""
  ) + xarPjtrMPrelude(
    used,
    "al_f64_fma"(("def al_f64_fma(a, b, c):\n" + "    from math import fma  # Python 3.13+; no unfused fallback.\n" + "    return fma(a, b, c)\n")),
    "al_f64_floor"(("def al_f64_floor(x):\n" + "    import math\n" + "    return x if (not math.isfinite(x) or x == 0.0) else float(math.floor(x))\n")),
    "al_f64_ceil"(("def al_f64_ceil(x):\n" + "    import math\n" + "    if not math.isfinite(x) or x == 0.0: return x\n" + "    r = float(math.ceil(x))\n" + "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
    "al_f64_trunc"(("def al_f64_trunc(x):\n" + "    import math\n" + "    if not math.isfinite(x) or x == 0.0: return x\n" + "    r = float(math.trunc(x))\n" + "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
    "al_f32_fma"(("def al_f32_fma(a, b, c):\n" + "    import math, struct\n" + "    a, b, c = al_round_f32(a), al_round_f32(b), al_round_f32(c)\n" + "    p = a * b  # The binary32 product is exact in binary64.\n" + "    if abs(p) < abs(c): p, c = c, p\n" + "    s = p + c\n" + "    if not math.isfinite(s): return s\n" + "    err = c - (s - p)  # FastTwoSum residual.\n" + "    if err != 0 and struct.pack('>d', s)[-1] & 1 == 0:\n" + "        s = math.nextafter(s, math.copysign(math.inf, err))\n" + "    return al_round_f32(s)\n")),
    "al_f16_widen"(("def al_f16_widen(h):\n" + "    import struct\n" + "    sign, exp, frac = (h & 0x8000) << 48, (h >> 10) & 31, h & 1023\n" + "    if exp == 0: return (-1.0 if sign else 1.0) * (frac * (2.0 ** -24))\n" + "    if exp == 31 and frac: frac |= 512  # Quiet, preserving sign and payload.\n" + "    bits = sign | ((2047 if exp == 31 else exp + 1008) << 52) | (frac << 42)\n" + "    return struct.unpack('>d', struct.pack('>Q', bits))[0]\n")),
    "al_f16_narrow"(("def al_f16_narrow(x):\n" + "    import math, struct\n" + "    x = al_round_f32(x)\n" + "    if math.isnan(x): return 0x7e00\n" + "    try:\n        return int.from_bytes(struct.pack('>e', x), 'big')\n" + "    except OverflowError:\n        return 0xfc00 if x < 0.0 else 0x7c00\n"))
  ));
}

/** Emit typed Rust helpers without relying on an unstable f16 type or casting a fused f64 result to f32. */
// local
function xarRustFpxPrelude(used: ReadonlyMap<unknown, unknown>): string {
  return xarPjtrMPrelude(
    used,
    "al_f64_fma"("fn al_f64_fma(a: f64, b: f64, c: f64) -> f64 { f64::mul_add(a, b, c) }\n"),
    "al_f64_floor"("fn al_f64_floor(x: f64) -> f64 { f64::floor(x) }\n"),
    "al_f64_ceil"("fn al_f64_ceil(x: f64) -> f64 { f64::ceil(x) }\n"),
    "al_f64_trunc"("fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }\n"),
    "al_f32_fma"(("fn al_f32_fma(a: f64, b: f64, c: f64) -> f64 {\n" + "    f32::mul_add(a as f32, b as f32, c as f32) as f64\n}\n")),
    "al_f16_widen"(("fn al_f16_widen(h: i64) -> f64 {\n" + "    let sign = ((h as u64) & 0x8000) << 48;\n" + "    let exp = ((h as u64) >> 10) & 31;\n" + "    let mut frac = (h as u64) & 1023;\n" + "    if exp == 0 { return f64::from_bits(sign | ((frac as f64) / 16777216.0).to_bits()); }\n" + "    if exp == 31 && frac != 0 { frac |= 512; } // Quiet, preserving sign and payload.\n" + "    f64::from_bits(sign | ((if exp == 31 { 2047 } else { exp + 1008 }) << 52) | (frac << 42))\n}\n")),
    "al_f16_narrow"(("fn al_f16_narrow(x: f64) -> i64 {\n" + "    let bits = (x as f32).to_bits();\n" + "    let (sign, exp, frac) = ((bits >> 16) & 0x8000, (bits >> 23) & 255, bits & 0x7fffff);\n" + "    if exp == 255 && frac != 0 { return 0x7e00; }\n" + "    if exp >= 143 { return (sign | 0x7c00) as i64; }\n" + "    if exp < 102 { return sign as i64; }\n" + "    let (base, shift, mant) = if exp >= 113 { ((exp - 112) << 10, 13, frac) }\n" + "        else { (0, 126 - exp, frac | 0x800000) };\n" + "    // Add half minus one, plus the retained bit for ties-to-even.\n" + "    let rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n" + "    (sign | (base + rounded)) as i64\n}\n"))
  );
}

/** Align exact signed significands as BigInts and round once to the requested format, including subnormals. */
// local
function xarJsSoftFma(ts: boolean): string {
  const num = (al_truthy(ts) ? ": number" : "");
  return ("function al_soft_fma(a" + num + ", b" + num + ", c" + num + ", p" + num + ", minExp" + num + ")" + num + " {\n" + "  if (!Number.isFinite(a) || !Number.isFinite(b)) return a * b + c;\n" + "  if (!Number.isFinite(c)) return c;\n" + "  const view = new DataView(new ArrayBuffer(8));\n" + "  function unpack(x" + num + ")" + (al_truthy(ts) ? ": [bigint, number, boolean]" : "") + " {\n" + "    view.setFloat64(0, x);\n" + "    const bits = view.getBigUint64(0), e = Number((bits >> 52n) & 2047n);\n" + "    const negative = (bits >> 63n) !== 0n;\n" + "    const m = (bits & ((1n << 52n) - 1n)) | (e === 0 ? 0n : 1n << 52n);\n" + "    return [negative ? -m : m, Math.max(1, e) - 1075, negative];\n" + "  }\n" + "  const [am, ae, an] = unpack(a), [bm, be, bn] = unpack(b), [cm, ce, cn] = unpack(c);\n" + "  const pe = ae + be, base = Math.min(pe, ce);\n" + "  const sum = ((am * bm) << BigInt(pe - base)) + (cm << BigInt(ce - base));\n" + "  if (sum === 0n) return an !== bn && cn ? -0 : 0;\n" + "  const mag = sum < 0n ? -sum : sum;\n" + "  const shift = Math.max(0, mag.toString(2).length - p, minExp - base);\n" + "  let q = mag >> BigInt(shift);\n" + "  if (shift > 0) {\n" + "    const half = 1n << BigInt(shift - 1), rem = mag - (q << BigInt(shift));\n" + "    if (rem > half || (rem === half && (q & 1n) !== 0n)) q += 1n;\n" + "  }\n" + "  const e = base + shift;\n" + "  // Construct the scale exactly (including subnormal powers of two).\n" + "  view.setBigUint64(0, e < -1022 ? 1n << BigInt(e + 1074) : BigInt(Math.min(e, 1024) + 1023) << 52n);\n" + "  const rounded = Number(q) * view.getFloat64(0);\n" + "  return sum < 0n ? -rounded : rounded;\n" + "}\n");
}

/** Emit JS/TS wrappers over the exact core and half converters using explicit IEEE bit layouts. */
// local
function xarJsFpxPrelude(used: ReadonlyMap<unknown, unknown>, ts: boolean): string {
  const num = (al_truthy(ts) ? ": number" : "");
  const big = (al_truthy(ts) ? ": bigint" : "");
  return (((used.has("al_f64_fma") || used.has("al_f32_fma")) ? xarJsSoftFma(ts) : "") + xarPjtrMPrelude(
    used,
    "al_f64_fma"(("function al_f64_fma(a" + num + ", b" + num + ", c" + num + ")" + num + " {\n" + "  return al_soft_fma(a, b, c, 53, -1074);\n}\n")),
    "al_f64_floor"(("function al_f64_floor(x" + num + ")" + num + " { return Math.floor(x); }\n")),
    "al_f64_ceil"(("function al_f64_ceil(x" + num + ")" + num + " { return Math.ceil(x); }\n")),
    "al_f64_trunc"(("function al_f64_trunc(x" + num + ")" + num + " { return Math.trunc(x); }\n")),
    "al_f32_fma"(("function al_f32_fma(a" + num + ", b" + num + ", c" + num + ")" + num + " {\n" + "  return Math.fround(al_soft_fma(Math.fround(a), Math.fround(b), Math.fround(c), 24, -149));\n}\n")),
    "al_f16_widen"(("function al_f16_widen(h" + big + ")" + num + " {\n" + "  const sign = (h & 0x8000n) << 48n, exp = (h >> 10n) & 31n;\n" + "  let frac = h & 1023n;\n" + "  if (exp === 0n) return (sign !== 0n ? -1 : 1) * (Number(frac) / 16777216);\n" + "  if (exp === 31n && frac !== 0n) frac |= 512n; // Quiet, preserving sign and payload where exposed by the engine.\n" + "  const view = new DataView(new ArrayBuffer(8));\n" + "  view.setBigUint64(0, sign | ((exp === 31n ? 2047n : exp + 1008n) << 52n) | (frac << 42n));\n" + "  return view.getFloat64(0);\n}\n")),
    "al_f16_narrow"(("function al_f16_narrow(x" + num + ")" + big + " {\n" + "  const view = new DataView(new ArrayBuffer(4));\n" + "  view.setFloat32(0, x);\n" + "  const bits = view.getUint32(0);\n" + "  const sign = (bits >>> 16) & 0x8000, exp = (bits >>> 23) & 255, frac = bits & 0x7fffff;\n" + "  if (exp === 255 && frac !== 0) return 0x7e00n;\n" + "  if (exp >= 143) return BigInt(sign | 0x7c00);\n" + "  if (exp < 102) return BigInt(sign);\n" + "  const shift = exp >= 113 ? 13 : 126 - exp;\n" + "  const mant = exp >= 113 ? frac : frac | 0x800000;\n" + "  const base = exp >= 113 ? (exp - 112) << 10 : 0;\n" + "  // Add half minus one, plus the retained bit for ties-to-even.\n" + "  const rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >>> shift) & 1)) >>> shift;\n" + "  return BigInt(sign | (base + rounded));\n}\n"))
  ));
}

/** Select the float prelude without adding helpers to files that do not call these builtins. */
export function xarPjtrFpxPrelude(used: ReadonlyMap<unknown, unknown>, lang: string): string {
  if (al_equal(lang, "py")) {
    return xarPyFpxPrelude(used);
  } else if (al_equal(lang, "rust")) {
    return xarRustFpxPrelude(used);
  } else {
    return xarJsFpxPrelude(used, al_equal(lang, "ts"));
  }
}

/** Format paired `(name, optional-type)` lists as `<pfx><name>: <ty|dflt><sfx>` joined by `jsep`. */
// local
function xarPjtrMFmtFields(fs: unknown, ts: unknown, dflt: string, pfx: string, sfx: string, jsep: string, acc: XarStrlist): string {
  if ((fs === null)) {
    if ((al_len(jsep) === 0n)) {
      return bytesConcat(reverse(acc));
    } else {
      return stringJoin(reverse(acc), jsep);
    }
  } else {
    const ty = ((head(ts) === null) ? dflt : head(ts));
    return xarPjtrMFmtFields(tail(fs), tail(ts), dflt, pfx, sfx, jsep, cons((pfx + head(fs) + ": " + ty + sfx), acc));
  }
}

/** Emit rendered trait method signatures for Python, JS, TS, or Rust. */
// local
function xarPjtrMTraitMethods(ms: unknown, tyvar: string, env: unknown, stblTp: unknown, lang: string, kw: unknown, acc: XarStrlist): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const d = head(ms);
    const [nm, ps, rt] = xarTraitMethodSig(d, env, stblTp, lang, kw);
    const line = ((al_truthy(xarStrEq2(lang, "py", "rust")) && al_truthy(xarTraitDfltOf(d, stblTp))) ? xarTraitDefaultMethodCode(d, xarTraitDfltOf(d, stblTp), nm, ps, rt, env, stblTp, lang, kw) : (al_equal(lang, "py") ? ("    def " + nm + "(self" + ((al_len(ps) === 0n) ? "" : (", " + ps)) + ")" + ((rt === null) ? "" : (" -> " + rt)) + ": ...\n") : (al_equal(lang, "js") ? (" * @property {(" + xarSanitizeComment(ps, true) + ") => " + xarSanitizeComment(((rt === null) ? "any" : rt), true) + "} " + nm + "\n") : (al_equal(lang, "ts") ? ("  " + nm + "(" + ps + "): " + ((rt === null) ? "unknown" : rt) + ";\n") : (() => {
      const sized = (al_truthy(xarTraitMethodNeedsSizedP(d, tyvar)) ? " where Self: Sized" : "");
      return ("    fn " + nm + "(" + ps + ") -> " + ((rt === null) ? "Val" : rt) + sized + ";\n");
    })()))));
    return xarPjtrMTraitMethods(tail(ms), tyvar, env, stblTp, lang, kw, cons(line, acc));
  }
}

/**
 * Emit a rendered expression as a void statement, a `result = ...` contract binding, or a function
 * return expression.
 */
export function xarEmitRetStr(s: unknown, mode: unknown, lvl: unknown, lang: unknown): unknown {
  const pad = xarLangIndent(lang, lvl);
  const s2 = xarIndentCont(s, pad);
  if (al_equal(mode, "void")) {
    if (al_equal(lang, "py")) {
      return (pad + s2 + "\n");
    } else {
      return (pad + s2 + ";\n");
    }
  } else if (al_equal(mode, "result")) {
    if (al_equal(lang, "py")) {
      return (pad + "result = " + s2 + "\n");
    } else {
      return (pad + "let result = " + s2 + ";\n");
    }
  } else if (al_equal(lang, "py")) {
    return (pad + "return " + s2 + "\n");
  } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return (pad + "return " + s2 + ";\n");
  } else {
    return (pad + s2 + "\n");
  }
}

/**
 * Emit an empty-body fallback (`return nil` in value modes, `pass` in Python void mode, or empty
 * string in brace languages).
 */
export function xarEmitPass(mode: unknown, lvl: unknown, lang: unknown): unknown {
  const pad = xarLangIndent(lang, lvl);
  if ((!(al_equal(mode, "void")))) {
    return xarEmitRetStr(xarLitNil(lang), mode, lvl, lang);
  } else if (al_equal(lang, "py")) {
    return (pad + "pass\n");
  } else {
    return "";
  }
}

/**
 * Unwrap an Alien function type `(fn (P...) R [eff])` (ignoring `!` or `(struct ...)` wrappers) into
 * `(values t param-types ret-type)`, or `(values nil nil nil)` for non-function types.
 */
export function xarUnwrapFnType(ty: unknown): unknown {
  if ((pairp(ty) && symbolp(head(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    const args = tail(ty);
    if ((al_equal(hn, "struct") && pairp(args) && (tail(args) === null))) {
      return xarUnwrapFnType(head(args));
    } else if ((al_truthy(xarStrEq2(hn, "fn", "function")) &&
      pairp(args) &&
      al_truthy(xarProperListP(head(args))) &&
      pairp(tail(args)) &&
      ((tail(tail(args)) === null) ||
        ((tail(tail(tail(args))) === null) && al_truthy(xarEffSpecValidP(head(tail(tail(args))))))))) {
      return [true, head(args), head(tail(args))];
    } else {
      return [null, null, null];
    }
  } else {
    return [null, null, null];
  }
}

/** Format Rust closure parameters with explicit `: Type` annotations (`p0: T0, p1: T1`). */
export function xarFmtRustClosureParams(ps: unknown, ptys: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarFmtRustClosureParams(tail(ps), tail(ptys), cons((head(ps) + ": " + head(ptys)), acc));
  }
}

/**
 * Render a Rust `(lambda ...)` bound to a local `(fn (P...) R)` type with explicit closure parameter
 * and concrete return types so omitting `: impl Fn(...)` on `let` still guides `rustc` inference.
 */
export function xarRenderRustTypedLambda(params: unknown, rest: unknown, fnPtys: unknown, fnRty: unknown, env: unknown, stbl: unknown): unknown {
  const [_hasRet, _rawRet, body] = xarSplitDefunBody(rest);
  const [ps, hasRest, env2] = xarBindParams(params, env, stbl, "rust");
  const kw = xarEnvKw(env);
  const stblDyn = xarStblRustDyn(stbl, "rust");
  const rptys = xarRenderTypeListIn(fnPtys, "rust", kw, env, stblDyn, null);
  if (((!al_truthy(hasRest)) && (xarProperListLen(ps) === xarProperListLen(rptys)))) {
    const [rIsFn, _rp, _rr] = xarUnwrapFnType(fnRty);
    const pstr = xarFmtRustClosureParams(ps, rptys, null);
    const rstr = (al_truthy(rIsFn) ? "" : (" -> " + xarRenderTypeIn(fnRty, "rust", kw, env, stblDyn)));
    const b1 = ((body === null) ? [null] : body);
    const stblB = xarStblLambdaTys(stbl, params, "rust");
    const bstr = xarRenderStmts(b1, "ret", 1n, env2, stblB, "rust", null);
    return ("(|" + pstr + "|" + rstr + " {\n" + bstr + "})");
  } else {
    return xarRenderLambdaExpr(params, rest, env, stbl, "rust");
  }
}

/** True when rendered type-parameter name `tv` appears in any trait's bounded-parameter list in `bm`. */
export function xarBoundsHasTvLoop(ks: readonly string[], bm: unknown, tv: string): boolean {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xarStrInListP(tv, (bm.get(head(ks)) ?? null)))) {
    return true;
  } else {
    return xarBoundsHasTvLoop(tail(ks), bm, tv);
  }
}

/**
 * True when `rhs` is a bare symbol bound to an enclosing Rust type parameter carrying a trait
 * bound (and therefore `+ Clone`), so aliasing it in `let` clones instead of moving.
 */
export function xarRustRhsBoundedVarP(rhs: unknown, stbl: unknown): boolean {
  if (((!(stbl === null)) &&
    stbl.has("__cur_bounds") &&
    symbolp(rhs) &&
    (!(rhs === null)) &&
    (!(al_eq(rhs, true))))) {
    const aty = xarInferArgTy(rhs, stbl);
    const tpset = xarEffTpset(null, stbl);
    const bm = (stbl.get("__cur_bounds") ?? null);
    return (
      symbolp(aty)
        ? (
          (!(tpset === null))
            ? (
              (!(bm === null))
                ? (() => {
                  const [_isb, nm] = xarStripBang(stringDowncase(al_str(aty)));
                  const tv = (tpset.get(nm) ?? null);
                  return ((!(tv === null)) ? xarBoundsHasTvLoop(mapKeys(bm), bm, tv) : null);
                })()
                : null
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * Render a `let`/`let*`/`par-let` RHS expression, propagating Rust `(fn ...)` binding types onto
 * direct `(lambda ...)` initializers when the local `: impl Fn(...)` annotation is elided, and
 * cloning bare bounded-type-parameter aliases in Rust so the source variable stays usable.
 */
export function xarRenderLetRhs(rhs: unknown, hasTy: unknown, ty: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  if ((al_truthy(hasTy) &&
    al_equal(lang, "rust") &&
    pairp(rhs) &&
    symbolp(head(rhs)) &&
    al_equal(al_str(head(rhs)), "lambda") &&
    pairp(tail(rhs)))) {
    const [isFn, ptys, rty] = xarUnwrapFnType(ty);
    if (al_truthy(isFn)) {
      return xarRenderRustTypedLambda(head(tail(rhs)), tail(tail(rhs)), ptys, rty, env, stbl);
    } else {
      return xarRenderExpr(rhs, env, stbl, lang);
    }
  } else if ((al_equal(lang, "rust") && al_truthy(xarRustRhsBoundedVarP(rhs, stbl)))) {
    return (xarRenderExpr(rhs, env, stbl, lang) + ".clone()");
  } else {
    return xarRenderExpr(rhs, env, stbl, lang);
  }
}

/**
 * Render a local `let`/`let*`/`par-let` type annotation, omitting top-level Rust `impl Fn(...)`
 * types that `rustc` rejects with E0562 while preserving concrete and container types.
 */
export function xarRenderLetType(ty: unknown, lang: unknown, kw: unknown, env: unknown, stbl: unknown): unknown {
  const ts = xarRenderTypeIn(ty, lang, kw, env, stbl);
  if ((al_equal(lang, "rust") && (al_len(ts) >= 5n) && al_equal(al_sub(ts, 0n, 5n), "impl "))) {
    return null;
  } else {
    return ts;
  }
}

/** Flatten `let` bindings into statements (parallel evaluation on outer-env!) */
export function xarLetPrepLoop(bnds: unknown, outerEnv: unknown, env: unknown, stbl: unknown, lang: unknown, dedup: unknown, accBnds: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(accBnds), env];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const rstr = xarRenderLetRhs(rhs, hasTy, ty, outerEnv, stbl, lang);
    const [nm, env2] = xarEnvAllocWild(sym_2, env, lang, dedup);
    const tyS = (al_truthy(hasTy) ? xarRenderLetType(ty, lang, xarEnvKw(env), outerEnv, stbl) : null);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    return xarLetPrepLoop(tail(bnds), outerEnv, env2, stbl, lang, dedup, cons([nm, rstr, tyS, isU], accBnds));
  }
}

/**
 * Format a single local binding line with optional gradual type annotation and `!unique` trailing
 * comment.
 */
export function xarEmitLetLine(nm: unknown, rstr: unknown, tyS: unknown, isU: unknown, pad: unknown, lang: unknown): unknown {
  const r2 = xarIndentCont(rstr, pad);
  const tann = ((tyS === null) ? "" : (": " + tyS));
  const ucmt = (al_truthy(isU) ? (al_equal(lang, "py") ? "  # !unique" : " // !unique") : "");
  if (al_equal(lang, "py")) {
    return (pad + nm + tann + " = " + r2 + ucmt + "\n");
  } else if (al_equal(lang, "js")) {
    return (pad + "const " + nm + " = " + r2 + ";" + ucmt + "\n");
  } else if (al_equal(lang, "ts")) {
    return (pad + "const " + nm + tann + " = " + r2 + ";" + ucmt + "\n");
  } else {
    return (pad + "let " + nm + tann + " = " + r2 + ";" + ucmt + "\n");
  }
}

/**
 * Render a prepared list of parallel `let` bindings into indented target-language declaration
 * statements.
 */
export function xarEmitLetBnds(pbnds: unknown, lvl: unknown, lang: unknown, acc: unknown): unknown {
  if ((pbnds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = head(pbnds);
    const nm = al_at(b, 0n);
    const rstr = al_at(b, 1n);
    const tyS = al_at(b, 2n);
    const isU = al_vec_get_or(b, 3n, null);
    const pad = xarLangIndent(lang, lvl);
    const line = xarEmitLetLine(nm, rstr, tyS, isU, pad, lang);
    return xarEmitLetBnds(tail(pbnds), lvl, lang, cons(line, acc));
  }
}

/** Flatten `let*` bindings sequentially (tail-recursive!) */
export function xarLetstarEmitLoop(bnds: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, bytesConcat(reverse(acc))];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const rstr = xarRenderLetRhs(rhs, hasTy, ty, env, stbl, lang);
    const tyS = (al_truthy(hasTy) ? xarRenderLetType(ty, lang, xarEnvKw(env), env, stbl) : null);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    const [nm, env2] = xarEnvAllocWild(sym_2, env, lang, true);
    const pad = xarLangIndent(lang, lvl);
    const line = xarEmitLetLine(nm, rstr, tyS, isU, pad, lang);
    const stbl2 = xarT15PjtrLetTys(stbl, [b], null, env, lang);
    return xarLetstarEmitLoop(tail(bnds), lvl, env2, stbl2, lang, cons(line, acc));
  }
}

/** Replace nil entries in a list of optional type strings with a target fallback (e.g. `unknown` in TS, `_` in Rust). */
export function xarFillDefaultTys(tys: unknown, dflt: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    return xarFillDefaultTys(tail(tys), dflt, cons(((head(tys) === null) ? dflt : head(tys)), acc));
  }
}

/** Allocate fresh lexical binder names and optional rendered types for each target variable of an `mv-let`/`bind` destructuring. */
export function xarMvletBindLoop(vars: unknown, env: unknown, stbl: unknown, lang: unknown, accN: unknown, accT: unknown): unknown {
  if ((vars === null)) {
    return [reverse(accN), reverse(accT), env];
  } else {
    const [sym_2, hasTy, ty] = xarSplitLetLhs(head(vars));
    const [nm, env2] = xarEnvAllocWild(sym_2, env, lang, true);
    const tyS = (al_truthy(hasTy) ? xarRenderLetType(ty, lang, xarEnvKw(env), env, stbl) : null);
    return xarMvletBindLoop(tail(vars), env2, stbl, lang, cons(nm, accN), cons(tyS, accT));
  }
}

/**
 * Render a multiple-value `mv-let`/`bind` statement as Python tuple unpacking, JS/TS array
 * destructuring, or Rust tuple destructuring, preserving optional gradual types where supported.
 */
export function xarEmitMvlet(vars: unknown, prod: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const pstr = xarRenderExpr(prod, env, stbl, lang);
  const pad = xarLangIndent(lang, lvl);
  if (((vars === null) || (!al_truthy(xarProperListP(vars))))) {
    return [env, xarEmitRetStr(pstr, "void", lvl, lang)];
  } else {
    const [nms, tys, env2] = xarMvletBindLoop(vars, env, stbl, lang, null, null);
    const hasTy = xarAnyBoundsP(tys);
    const line = (al_equal(lang, "py") ? (
      (tail(nms) === null)
        ? (
          (!(head(tys) === null))
            ? (pad + head(nms) + ": " + head(tys) + " = " + pstr + "\n")
            : (pad + head(nms) + " = " + pstr + "\n")
        )
        : (pad + stringJoin(nms, ", ") + " = " + pstr + "\n")
    ) : (al_equal(lang, "js") ? (
      (tail(nms) === null)
        ? (pad + "const " + head(nms) + " = " + pstr + ";\n")
        : (pad + "const [" + stringJoin(nms, ", ") + "] = " + pstr + ";\n")
    ) : (al_equal(lang, "ts") ? ((tail(nms) === null) ? (
      (!(head(tys) === null))
        ? (pad + "const " + head(nms) + ": " + head(tys) + " = " + pstr + ";\n")
        : (pad + "const " + head(nms) + " = " + pstr + ";\n")
    ) : (al_truthy(hasTy) ? (pad + "const [" + stringJoin(nms, ", ") + "]: [" + stringJoin(xarFillDefaultTys(tys, "unknown", null), ", ") + "] = " + pstr + ";\n") : (pad + "const [" + stringJoin(nms, ", ") + "] = " + pstr + ";\n"))) : (
      al_truthy(hasTy)
        ? (
          (tail(nms) === null)
            ? (pad + "let " + head(nms) + ": " + head(tys) + " = " + pstr + ";\n")
            : (pad + "let (" + stringJoin(nms, ", ") + "): (" + stringJoin(xarFillDefaultTys(tys, "_", null), ", ") + ") = " + pstr + ";\n")
        )
        : (pad + "let (" + stringJoin(nms, ", ") + ") = " + pstr + ";\n")
    ))));
    return [env2, line];
  }
}

/** Return `(tst thn els)` when EXPR is a statement-position `(if ...)` with >= 2 args, else nil. */
export function xarIfParts(expr: unknown): unknown {
  if ((pairp(expr) &&
    symbolp(head(expr)) &&
    al_eq(head(expr), sym("if")) &&
    (xarProperListLen(tail(expr)) >= 2n))) {
    const ea = tail(expr);
    return [head(ea), head(tail(ea)), (pairp(tail(tail(ea))) ? head(tail(tail(ea))) : null)];
  } else {
    return null;
  }
}

/** Push statement(s) onto the tail-recursive if/cond worklist, unpacking single nested `if`/`cond` forms. */
export function xarIfcondPushBody(body: unknown, lvl: bigint, rest: unknown): unknown {
  if ((pairp(body) && (tail(body) === null))) {
    return cons([sym("stmt"), head(body), lvl], rest);
  } else {
    return cons([sym("stmts"), body, lvl], rest);
  }
}

/** Tail-recursively render arbitrarily deep nested `if`/`cond` statements in O(1) stack and O(N) time. */
// local
function xarRenderIfcondLoop(work: unknown, mode: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): string {
  if ((work === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const fr = head(work);
    const rem = tail(work);
    const tag = al_at(fr, 0n);
    if (al_eq(tag, sym("raw"))) {
      return xarRenderIfcondLoop(rem, mode, env, stbl, lang, cons(al_at(fr, 1n), acc));
    } else if (al_eq(tag, sym("stmts"))) {
      return xarRenderIfcondLoop(rem, mode, env, stbl, lang, cons(xarRenderStmts(al_at(fr, 1n), mode, al_at(fr, 2n), env, stbl, lang, null), acc));
    } else if (al_eq(tag, sym("stmt"))) {
      const e = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const ip = xarIfParts(e);
      if ((!(ip === null))) {
        return xarRenderIfcondLoop(cons([sym("if-chain"), al_at(ip, 0n), al_at(ip, 1n), al_at(ip, 2n), lvl, true], rem), mode, env, stbl, lang, acc);
      } else if ((pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond")))) {
        return xarRenderIfcondLoop(cons([sym("cond-chain"), tail(e), lvl, true], rem), mode, env, stbl, lang, acc);
      } else {
        return xarRenderIfcondLoop(rem, mode, env, stbl, lang, cons(xarRenderStmts([e], mode, lvl, env, stbl, lang, null), acc));
      }
    } else if (al_eq(tag, sym("if-chain"))) {
      const tst = al_at(fr, 1n);
      const thn = al_at(fr, 2n);
      const els = al_at(fr, 3n);
      const lvl = al_at(fr, 4n);
      const isFirst = al_at(fr, 5n);
      const pad = xarLangIndent(lang, lvl);
      const cstr = xarRenderCond(tst, env, stbl, lang);
      const hdr = xarFmtIfHdr(
        pad,
        (al_truthy(isFirst) ? "if" : (al_equal(lang, "py") ? "elif" : "} else if")),
        cstr,
        lang
      );
      const eip = xarIfParts(els);
      const after = ((!(eip === null)) ? cons([sym("if-chain"), al_at(eip, 0n), al_at(eip, 1n), al_at(eip, 2n), lvl, null], rem) : (((els === null) && al_equal(mode, "void")) ? (al_equal(lang, "py") ? rem : cons([sym("raw"), (pad + "}\n")], rem)) : (() => {
        const ehdr = (al_equal(lang, "py") ? (pad + "else:\n") : (pad + "} else {\n"));
        const r1 = (al_equal(lang, "py") ? rem : cons([sym("raw"), (pad + "}\n")], rem));
        return cons([sym("raw"), ehdr], cons([sym("stmt"), els, al_wrap((lvl + 1n))], r1));
      })()));
      return xarRenderIfcondLoop(cons([sym("stmt"), thn, al_wrap((lvl + 1n))], after), mode, env, stbl, lang, cons(hdr, acc));
    } else {
      const clauses = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const isFirst = al_at(fr, 3n);
      if ((!pairp(clauses))) {
        const tail_2 = ((!(al_equal(mode, "void"))) ? (() => {
          const pad = xarLangIndent(lang, lvl);
          const retS = xarEmitRetStr(xarLitNil(lang), mode, al_wrap((lvl + 1n)), lang);
          if (al_equal(lang, "py")) {
            if (al_truthy(isFirst)) {
              return xarEmitRetStr(xarLitNil(lang), mode, lvl, lang);
            } else {
              return (pad + "else:\n" + retS);
            }
          } else {
            if (al_truthy(isFirst)) {
              return xarEmitRetStr(xarLitNil(lang), mode, lvl, lang);
            } else {
              return (pad + "} else {\n" + retS + pad + "}\n");
            }
          }
        })() : ((al_truthy(isFirst) || al_equal(lang, "py")) ? "" : (xarLangIndent(lang, lvl) + "}\n")));
        return xarRenderIfcondLoop(rem, mode, env, stbl, lang, ((al_len(tail_2) === 0n) ? acc : cons(tail_2, acc)));
      } else {
        const cl = head(clauses);
        const crem = tail(clauses);
        if ((!pairp(cl))) {
          return xarRenderIfcondLoop(cons([sym("cond-chain"), crem, lvl, isFirst], rem), mode, env, stbl, lang, acc);
        } else {
          const tst = head(cl);
          const body = ((tail(cl) === null) ? [tst] : tail(cl));
          const isElse = (
            (al_eq(tst, true) && al_bool(((xarEnvRmap(env).get("t") ?? null) === null))) ||
            (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
          );
          const pad = xarLangIndent(lang, lvl);
          if (al_truthy(isElse)) {
            if (al_truthy(isFirst)) {
              return xarRenderIfcondLoop(xarIfcondPushBody(body, lvl, rem), mode, env, stbl, lang, acc);
            } else {
              const hdr = (al_equal(lang, "py") ? (pad + "else:\n") : (pad + "} else {\n"));
              const r1 = (al_equal(lang, "py") ? rem : cons([sym("raw"), (pad + "}\n")], rem));
              return xarRenderIfcondLoop(xarIfcondPushBody(body, al_wrap((lvl + 1n)), r1), mode, env, stbl, lang, cons(hdr, acc));
            }
          } else {
            const cstr = xarRenderCond(tst, env, stbl, lang);
            const hdr = xarFmtIfHdr(
              pad,
              (al_truthy(isFirst) ? "if" : (al_equal(lang, "py") ? "elif" : "} else if")),
              cstr,
              lang
            );
            return xarRenderIfcondLoop(xarIfcondPushBody(body, al_wrap((lvl + 1n)), cons([sym("cond-chain"), crem, lvl, null], rem)), mode, env, stbl, lang, cons(hdr, acc));
          }
        }
      }
    }
  }
}

/**
 * If / Cond statement renderer (with elif / else if flattening!)
 * Render nested `(if c a (if c2 b d))` statements as flat `if`/`elif`/`else` (or `if`/`else
 * if`/`else`) chains in O(1) stack and O(N) time.
 */
export function xarRenderIfChain(tst: unknown, thn: unknown, els: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown, isFirst: unknown, acc: unknown): unknown {
  return xarRenderIfcondLoop([[sym("if-chain"), tst, thn, els, lvl, isFirst]], mode, env, stbl, lang, acc);
}

/**
 * Lower a statement-position `(cond ...)` into a flat `if`/`elif`/`else` chain, treating `(t ...)` as
 * the final `else` branch in O(1) stack and O(N) time.
 */
export function xarRenderCondChain(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown, isFirst: unknown, acc: unknown): unknown {
  return xarRenderIfcondLoop([[sym("cond-chain"), clauses, lvl, isFirst]], mode, env, stbl, lang, acc);
}

/**
 * `case` statement helpers
 * Check whether a `case` key is a literal (`nil`, `t`, integer, finite f64, or string) directly
 * expressible in Python/Rust native `match`.
 */
export function xarPyLitKeyP(k: unknown): unknown {
  return (
    (k === null)
      ? true
      : (al_eq(k, true) ? true : (numberp(k) ? true : al_or(xarFiniteF64P(k), () => stringp(k))))
  );
}

/** Check whether every key in a multi-key `case` clause is a native-matchable literal. */
export function xarPyLitKeysP(ks: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if ((pairp(ks) && al_truthy(xarPyLitKeyP(head(ks))))) {
    return xarPyLitKeysP(tail(ks));
  } else {
    return null;
  }
}

/**
 * Verify that a `case` form can emit native Python/Rust `match` (all literal keys, non-empty key
 * lists, default only in last position).
 */
export function xarPyCaseMatchOkP(clauses: unknown): unknown {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return null;
    } else {
      const kpat = head(cl);
      if (al_truthy(xarCaseDefaultP(kpat))) {
        return al_bool((tail(clauses) === null));
      } else if ((kpat === null)) {
        return null;
      } else if (pairp(kpat)) {
        return (
          (!(kpat === null))
            ? (al_truthy(xarPyLitKeysP(kpat)) ? xarPyCaseMatchOkP(tail(clauses)) : null)
            : null
        );
      } else {
        return (al_truthy(xarPyLitKeyP(kpat)) ? xarPyCaseMatchOkP(tail(clauses)) : null);
      }
    }
  }
}

/** Render a single literal `case` key into a Python `match` pattern token. */
export function xarPyLitPatStr(k: unknown): unknown {
  if ((k === null)) {
    return "None";
  } else if (al_eq(k, true)) {
    return "True";
  } else if ((numberp(k) || f64p(k))) {
    return xarNumLit(k, "py");
  } else if (stringp(k)) {
    return xarEscapeStr(k);
  } else {
    return "_";
  }
}

/** Join multiple literal `case` keys into a Python `k1 | k2` OR-pattern. */
export function xarPyLitPatList(ks: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return stringJoin(reverse(acc), " | ");
  } else {
    return xarPyLitPatList(tail(ks), cons(xarPyLitPatStr(head(ks)), acc));
  }
}

/**
 * Emit Python 3.10+ `case` clauses for a literal-key `(case ...)`, adding a `case _: return None`
 * default in value modes.
 */
export function xarRenderPyCaseMatch(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, hasElse: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    const acc2 = (
      ((!al_truthy(hasElse)) && (!(al_equal(mode, "void"))))
        ? cons((xarIndent(lvl) + "case _:\n" + xarEmitRetStr("None", mode, al_wrap((lvl + 1n)), "py")), acc)
        : acc
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarRenderPyCaseMatch(rem, mode, lvl, env, stbl, hasElse, acc);
    } else {
      const kpat = head(cl);
      const body = ((tail(cl) === null) ? [null] : tail(cl));
      const isElse = xarCaseDefaultP(kpat);
      const pstr = (al_truthy(isElse) ? "_" : xarPyLitPatList(xarCaseKeys(kpat), null));
      const hdr = (xarIndent(lvl) + "case " + pstr + ":\n");
      const bstr = xarRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, "py", null);
      return xarRenderPyCaseMatch(rem, mode, lvl, env, stbl, (al_truthy(hasElse) ? hasElse : isElse), cons(bstr, cons(hdr, acc)));
    }
  }
}

/**
 * Lower `(case ...)` into an `if`/`elif`/`else` chain when keys include symbols, empty key lists, or
 * a non-final default clause.
 */
export function xarRenderCaseIf(kvar: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown, first: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    if ((!(al_equal(mode, "void")))) {
      const pad = xarLangIndent(lang, lvl);
      if (al_equal(lang, "py")) {
        const tail_2 = (
          al_truthy(first)
            ? xarEmitRetStr("None", mode, lvl, lang)
            : (pad + "else:\n" + xarEmitRetStr("None", mode, al_wrap((lvl + 1n)), lang))
        );
        return bytesConcat(reverse(cons(tail_2, acc)));
      } else {
        const tail_2 = (
          al_truthy(first)
            ? xarEmitRetStr(xarT12CaseFallback(lang), mode, lvl, lang)
            : (pad + "} else {\n" + xarEmitRetStr(xarT12CaseFallback(lang), mode, al_wrap((lvl + 1n)), lang) + pad + "}\n")
        );
        return bytesConcat(reverse(cons(tail_2, acc)));
      }
    } else if ((al_truthy(first) || al_equal(lang, "py"))) {
      return bytesConcat(reverse(acc));
    } else {
      return bytesConcat(reverse(cons((xarLangIndent(lang, lvl) + "}\n"), acc)));
    }
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarRenderCaseIf(kvar, rem, mode, lvl, env, stbl, lang, first, acc);
    } else {
      const kpat = head(cl);
      const body = ((tail(cl) === null) ? [null] : tail(cl));
      const isElse = xarCaseDefaultP(kpat);
      const pad = xarLangIndent(lang, lvl);
      if (al_truthy(isElse)) {
        if (al_truthy(first)) {
          const b0 = xarRenderStmts(body, mode, lvl, env, stbl, lang, null);
          return bytesConcat(reverse(cons(b0, acc)));
        } else {
          const hdr = (al_equal(lang, "py") ? (pad + "else:\n") : (pad + "} else {\n"));
          const bstr = xarRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, lang, null);
          const acc2 = cons(bstr, cons(hdr, acc));
          if (al_equal(lang, "py")) {
            return bytesConcat(reverse(acc2));
          } else {
            return bytesConcat(reverse(cons((pad + "}\n"), acc2)));
          }
        }
      } else {
        const keys = xarCaseKeys(kpat);
        const eqOp = (al_truthy(xarStrEq2(lang, "js", "ts")) ? " === " : " == ");
        const orOp = (al_equal(lang, "py") ? " or " : " || ");
        const condS = ((keys === null) ? xarLitFalse(lang) : xarCaseIfCond(kvar, keys, eqOp, orOp, lang, null));
        const hdr = (al_equal(lang, "py") ? (pad + (al_truthy(first) ? "if " : "elif ") + condS + ":\n") : (al_truthy(xarStrEq2(lang, "js", "ts")) ? (pad + (al_truthy(first) ? "if (" : "} else if (") + condS + ") {\n") : (pad + (al_truthy(first) ? "if " : "} else if ") + condS + " {\n")));
        const bstr = xarRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, lang, null);
        return xarRenderCaseIf(kvar, rem, mode, lvl, env, stbl, lang, null, cons(bstr, cons(hdr, acc)));
      }
    }
  }
}

/** Build a disjunction of equality checks (`k == key1 or k == key2`) for a `case`-as-`if` clause. */
export function xarCaseIfCond(kvar: unknown, keys: unknown, eqOp: unknown, orOp: unknown, lang: unknown, acc: unknown): unknown {
  if ((!pairp(keys))) {
    return stringJoin(reverse(acc), orOp);
  } else {
    const chk = (
      al_equal(lang, "py")
        ? ("al_equal(" + kvar + ", " + xarRenderQuote(head(keys), lang) + ")")
        : (kvar + eqOp + xarRenderQuote(head(keys), lang))
    );
    return xarCaseIfCond(kvar, tail(keys), eqOp, orOp, lang, cons(chk, acc));
  }
}

/** Emit stacked JS/TS `case <quoted-key>:` labels for a multi-key `case` branch. */
export function xarJsSwitchLabels(keys: unknown, pad: unknown, lang: unknown, acc: unknown): unknown {
  if ((!pairp(keys))) {
    return bytesConcat(reverse(acc));
  } else {
    return xarJsSwitchLabels(tail(keys), pad, lang, cons((pad + "case " + xarRenderQuote(head(keys), lang) + ":\n"), acc));
  }
}

/**
 * Emit JS/TS `switch` cases, dropping unreachable clauses after `else`/`t` so JS `default:` semantics
 * match Alien's ordered dispatch.
 */
export function xarRenderJsSwitch(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown, hasDef: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    const acc2 = (
      ((!al_truthy(hasDef)) && al_equal(mode, "ret"))
        ? cons(
          (xarLangIndent(lang, lvl) + "default: {\n" + xarLangIndent(lang, al_wrap((lvl + 1n))) + "return null;\n" + xarLangIndent(lang, lvl) + "}\n"),
          acc
        )
        : acc
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarRenderJsSwitch(rem, mode, lvl, env, stbl, lang, hasDef, acc);
    } else {
      const kpat = head(cl);
      const body = ((tail(cl) === null) ? [null] : tail(cl));
      const isElse = xarCaseDefaultP(kpat);
      const pad = xarLangIndent(lang, lvl);
      const keys = (al_truthy(isElse) ? null : xarCaseKeys(kpat));
      if (((!al_truthy(isElse)) && (keys === null))) {
        return xarRenderJsSwitch(rem, mode, lvl, env, stbl, lang, hasDef, acc);
      } else if ((al_truthy(isElse) && al_truthy(hasDef))) {
        return xarRenderJsSwitch(null, mode, lvl, env, stbl, lang, hasDef, acc);
      } else {
        const lbls = (al_truthy(isElse) ? (pad + "default:\n") : xarJsSwitchLabels(keys, pad, lang, null));
        const open = (pad + "{\n");
        const bstr = xarRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, lang, null);
        const brk = (
          (al_equal(mode, "void") && (!al_truthy(isElse)))
            ? (xarLangIndent(lang, al_wrap((lvl + 1n))) + "break;\n")
            : ""
        );
        const cls = (pad + "}\n");
        return xarRenderJsSwitch((al_truthy(isElse) ? null : rem), mode, lvl, env, stbl, lang, (al_truthy(hasDef) ? hasDef : isElse), cons(cls, cons(brk, cons(bstr, cons(open, cons(lbls, acc))))));
      }
    }
  }
}

/**
 * Python PEP 634 `case 0:` / `case 1:` matches bool (`False`/`True`) and floats (`0.0`/`1.0`),
 * so only use Python `match` for `case` when no numeric literal keys are present; otherwise use al_equal if-chain.
 */
export function xarPyCaseNoNumKeyP(k: unknown): unknown {
  return (al_bool((k === null)) || (al_eq(k, true) || stringp(k)));
}

export function xarPyCaseNoNumKeysP(ks: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if ((pairp(ks) && al_truthy(xarPyCaseNoNumKeyP(head(ks))))) {
    return xarPyCaseNoNumKeysP(tail(ks));
  } else {
    return null;
  }
}

export function xarPyCaseMatchSafeP(clauses: unknown): unknown {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return null;
    } else {
      const kpat = head(cl);
      if (al_truthy(xarCaseDefaultP(kpat))) {
        return al_bool((tail(clauses) === null));
      } else if ((kpat === null)) {
        return null;
      } else if (pairp(kpat)) {
        return (al_truthy(xarPyCaseNoNumKeysP(kpat)) ? xarPyCaseMatchSafeP(tail(clauses)) : null);
      } else {
        return (al_truthy(xarPyCaseNoNumKeyP(kpat)) ? xarPyCaseMatchSafeP(tail(clauses)) : null);
      }
    }
  }
}

/**
 * Dispatch statement-position `(case ...)` to native Python/Rust `match`, JS/TS `switch`, or an
 * `if`/`elif` fallback.
 */
export function xarRenderCaseStmt(key: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const kstr = xarRenderExpr(key, env, stbl, lang);
  const pad = xarLangIndent(lang, lvl);
  if (al_equal(lang, "py")) {
    if (al_truthy(xarPyCaseMatchSafeP(clauses))) {
      return (pad + "match " + kstr + ":\n" + xarRenderPyCaseMatch(clauses, mode, al_wrap((lvl + 1n)), env, stbl, null, null));
    } else {
      const [kv, env2] = xarEnvAlloc(sym("__xar_case_k"), env, "py", true);
      return (pad + kv + " = " + kstr + "\n" + xarRenderCaseIf(kv, clauses, mode, lvl, env2, stbl, "py", true, null));
    }
  } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return (pad + "switch (" + kstr + ") {\n" + xarRenderJsSwitch(clauses, mode, al_wrap((lvl + 1n)), env, stbl, lang, null, null) + pad + "}\n");
  } else {
    if (al_truthy(xarPyCaseMatchOkP(clauses))) {
      return (pad + "match " + kstr + " {\n" + xarRenderRustCaseMatch(clauses, mode, al_wrap((lvl + 1n)), env, stbl, null, null) + pad + "}\n");
    } else {
      const [kv, env2] = xarEnvAlloc(sym("__xar_case_k"), env, "rust", true);
      return (pad + "let " + kv + " = " + kstr + ";\n" + xarRenderCaseIf(kv, clauses, mode, lvl, env2, stbl, "rust", true, null));
    }
  }
}

/** Render a single literal `case` key into a Rust `match` pattern token. */
export function xarRustLitPatStr(k: unknown): unknown {
  if ((k === null)) {
    return "None";
  } else if (al_eq(k, true)) {
    return "true";
  } else if ((numberp(k) || f64p(k))) {
    return xarNumLit(k, "rust");
  } else if (stringp(k)) {
    return xarEscapeStr(k);
  } else {
    return "_";
  }
}

/** Join multiple literal `case` keys into a Rust `k1 | k2` pattern. */
export function xarRustLitPatList(ks: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return stringJoin(reverse(acc), " | ");
  } else {
    return xarRustLitPatList(tail(ks), cons(xarRustLitPatStr(head(ks)), acc));
  }
}

/**
 * Emit Rust `match` arms for a literal-key `(case ...)`, appending an exhaustive `_ =>` arm when no
 * default clause exists.
 */
export function xarRenderRustCaseMatch(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, hasElse: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    const acc2 = (
      (!al_truthy(hasElse))
        ? cons((xarIndent(lvl) + "_ => " + (al_equal(mode, "ret") ? "None,\n" : "{},\n")), acc)
        : acc
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarRenderRustCaseMatch(rem, mode, lvl, env, stbl, hasElse, acc);
    } else {
      const kpat = head(cl);
      const body = ((tail(cl) === null) ? [null] : tail(cl));
      const isElse = xarCaseDefaultP(kpat);
      const pstr = (al_truthy(isElse) ? "_" : xarRustLitPatList(xarCaseKeys(kpat), null));
      const pad = xarIndent(lvl);
      const hdr = (pad + pstr + " => {\n");
      const bstr = xarRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, "rust", null);
      const cls = (pad + "}\n");
      return xarRenderRustCaseMatch(rem, mode, lvl, env, stbl, (al_truthy(hasElse) ? hasElse : isElse), cons(cls, cons(bstr, cons(hdr, acc))));
    }
  }
}

/**
 * Render `match` clauses against an already-bound scrutinee variable, choosing native `match` or
 * `if`-chain per target.
 */
export function xarRenderMatchClausesOnVar(mv: unknown, clauses: unknown, mode: unknown, lvl: unknown, env2: unknown, stbl: unknown, lang: unknown, isAdt: unknown): unknown {
  if (al_equal(lang, "py")) {
    if (al_truthy(xarPyMatchAllOkInP(clauses, env2, stbl))) {
      return (xarLangIndent(lang, lvl) + "match " + mv + ":\n" + xarRenderPyMatchClauses(clauses, mode, al_wrap((lvl + 1n)), env2, stbl, isAdt, null));
    } else {
      return xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, "py", true, isAdt, null);
    }
  } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, lang, true, isAdt, null);
  } else if (al_truthy(xarRustMatchAllOkInP(clauses, env2, stbl))) {
    return (xarLangIndent(lang, lvl) + "match " + mv + " {\n" + xarRenderRustMatchClauses(clauses, mode, al_wrap((lvl + 1n)), env2, stbl, isAdt, null, null) + xarLangIndent(lang, lvl) + "}\n");
  } else {
    return xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, "rust", true, isAdt, null);
  }
}

/**
 * Evaluate a `match` scrutinee once and dispatch its clauses to Python `match`, Rust `match`, or a
 * JS/TS/fallback `if`-chain.
 */
export function xarRenderMatchStmt(scrut: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const sstr = xarRenderExpr(scrut, env, stbl, lang);
  const pad = xarLangIndent(lang, lvl);
  const isAdt = xarMatchAdtInP(clauses, env, stbl);
  if (al_equal(lang, "py")) {
    if (al_truthy(xarPyMatchAllOkInP(clauses, env, stbl))) {
      return (pad + "match " + sstr + ":\n" + xarRenderPyMatchClauses(clauses, mode, al_wrap((lvl + 1n)), env, stbl, isAdt, null));
    } else {
      const [mv, env2] = xarEnvAlloc(sym("__xar_m"), env, "py", true);
      return (pad + mv + " = " + sstr + "\n" + xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, "py", true, isAdt, null));
    }
  } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    const [mv, env2] = xarEnvAlloc(sym("__xar_m"), env, lang, true);
    return (pad + "const " + mv + " = " + sstr + ";\n" + xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, lang, true, isAdt, null));
  } else if (al_truthy(xarRustMatchAllOkInP(clauses, env, stbl))) {
    const stblM = (
      ((!(stbl === null)) && (stbl.has("__cur_bounds") || stbl.has("__has_traits")))
        ? mapPut(stbl, "__cur_match_scrut_ty", xarInferArgTy(scrut, stbl))
        : stbl
    );
    return (pad + "match " + sstr + " {\n" + xarRenderRustMatchClauses(clauses, mode, al_wrap((lvl + 1n)), env, stblM, isAdt, null, null) + pad + "}\n");
  } else {
    const [mv, env2] = xarEnvAlloc(sym("__xar_m"), env, "rust", true);
    const stblM = (
      ((!(stbl === null)) && (stbl.has("__cur_bounds") || stbl.has("__has_traits")))
        ? mapPut(stbl, "__cur_match_scrut_ty", xarInferArgTy(scrut, stbl))
        : stbl
    );
    return (pad + "let " + mv + " = " + sstr + ";\n" + xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stblM, "rust", true, isAdt, null));
  }
}

/**
 * Render an actor `(recv-match ...)` statement using `recv()` or `recv_timeout(...)` with optional
 * `:after` timeout handling.
 */
export function xarRenderRecvMatchStmt(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const [pcls, hasAfter, toE, abody] = xarSplitRecvClauses(clauses, null);
  const pad = xarLangIndent(lang, lvl);
  const isAdt = xarMatchAdtInP(pcls, env, stbl);
  const stblR = (al_equal(lang, "rust") ? xarStblClearMatchScrut(stbl) : stbl);
  if ((!al_truthy(hasAfter))) {
    const [mv, env2] = xarEnvAlloc(sym("__xar_msg"), env, lang, true);
    if (al_equal(lang, "py")) {
      return (pad + mv + " = recv()  # recv-match\n" + (
        (pcls === null)
          ? xarEmitPass(mode, lvl, lang)
          : xarRenderMatchClausesOnVar(mv, pcls, mode, lvl, env2, stbl, lang, isAdt)
      ));
    } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      return (pad + "const " + mv + " = recv(); // recv-match\n" + (
        (pcls === null)
          ? xarEmitPass(mode, lvl, lang)
          : xarRenderMatchClausesOnVar(mv, pcls, mode, lvl, env2, stbl, lang, isAdt)
      ));
    } else {
      return (pad + "let " + mv + " = recv(); // recv-match\n" + (
        (pcls === null)
          ? xarEmitPass(mode, lvl, lang)
          : xarRenderMatchClausesOnVar(mv, pcls, mode, lvl, env2, stblR, lang, isAdt)
      ));
    }
  } else {
    const [msgv, env1] = xarEnvAlloc(sym("__xar_msg"), env, lang, true);
    const [mv, env2] = xarEnvAlloc(sym("__xar_m"), env1, lang, true);
    const tstr = xarRenderExpr(toE, env, stbl, lang);
    const pad1 = xarLangIndent(lang, al_wrap((lvl + 1n)));
    const astr = xarRenderStmts(abody, mode, al_wrap((lvl + 1n)), env1, stbl, lang, null);
    const mstr = (
      (pcls === null)
        ? xarEmitPass(mode, al_wrap((lvl + 1n)), lang)
        : xarRenderMatchClausesOnVar(mv, pcls, mode, al_wrap((lvl + 1n)), env2, stblR, lang, isAdt)
    );
    if (al_equal(lang, "py")) {
      return (pad + msgv + " = recv_timeout(" + tstr + ")  # recv-match\n" + pad + "if " + msgv + " is None:\n" + astr + pad + "else:\n" + ((pcls === null) ? "" : (pad1 + mv + " = " + msgv + "[1]\n")) + mstr);
    } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      return (pad + "const " + msgv + " = recvTimeout(" + tstr + "); // recv-match\n" + pad + "if (" + msgv + " === null) {\n" + astr + pad + "} else {\n" + ((pcls === null) ? "" : (pad1 + "const " + mv + " = " + msgv + "[1];\n")) + mstr + pad + "}\n");
    } else {
      const astr2 = xarRenderStmts(abody, mode, al_wrap((lvl + 2n)), env1, stbl, "rust", null);
      const mstr2 = (
        (pcls === null)
          ? xarEmitPass(mode, al_wrap((lvl + 2n)), lang)
          : xarRenderMatchClausesOnVar(mv, pcls, mode, al_wrap((lvl + 2n)), env2, stblR, "rust", isAdt)
      );
      const pad2 = xarLangIndent(lang, al_wrap((lvl + 2n)));
      return (pad + "let " + msgv + " = recv_timeout(" + tstr + "); // recv-match\n" + pad + "match " + msgv + " {\n" + pad1 + "None => {\n" + astr2 + pad1 + "}\n" + pad1 + "Some(" + mv + ") => {\n" + ((pcls === null) ? pad2 : "") + mstr2 + pad1 + "}\n" + pad + "}\n");
    }
  }
}

/** Return true if any statement in a sequence emits block-level local declarations. */
export function xarStmtsAnyNeedBlockP(xs: unknown, wrapArena: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xarStmtNeedsBlockP(head(xs), wrapArena))) {
    return true;
  } else {
    return xarStmtsAnyNeedBlockP(tail(xs), wrapArena);
  }
}

/** Return true when B is a valid 2-element `(var expr)` binding pair with a binder symbol. */
// local
function xarMonadicPairBndP(b: unknown): boolean {
  return (
    pairp(b) &&
    (
      pairp(tail(b)) &&
      (
        al_bool((tail(tail(b)) === null)) &&
        (symbolp(head(b)) && (al_bool((!(head(b) === null))) && al_bool((!(al_eq(head(b), true))))))
      )
    )
  );
}

/** Return true when BNDS is a proper list of valid `(var expr)` binding pairs. */
// local
function xarMonadicPairBndsP(bnds: unknown): boolean {
  if ((bnds === null)) {
    return true;
  } else if ((pairp(bnds) && al_truthy(xarMonadicPairBndP(head(bnds))))) {
    return xarMonadicPairBndsP(tail(bnds));
  } else {
    return null;
  }
}

/** Parse `(let-result|let-some [(C1 C2)] ((v e) ...) body...)`, returning `(values ok bnds body)`. */
// local
function xarMonadicParseAdtLet(args: unknown): unknown {
  if ((!pairp(args))) {
    return [null, null, null];
  } else {
    const a0 = head(args);
    const rem = tail(args);
    const hasCtors = (
      pairp(a0) &&
      (
        pairp(tail(a0)) &&
        (
          al_bool((tail(tail(a0)) === null)) &&
          (
            symbolp(head(a0)) &&
            (
              al_bool((!(head(a0) === null))) &&
              (
                al_bool((!(al_eq(head(a0), true)))) &&
                (
                  symbolp(head(tail(a0))) &&
                  (al_bool((!(head(tail(a0)) === null))) && al_bool((!(al_eq(head(tail(a0)), true)))))
                )
              )
            )
          )
        )
      )
    );
    if (al_truthy(hasCtors)) {
      if ((pairp(rem) &&
        pairp(tail(rem)) &&
        al_truthy(xarProperListP(tail(rem))) &&
        al_truthy(xarMonadicPairBndsP(head(rem))))) {
        return [true, head(rem), tail(rem)];
      } else {
        return [null, null, null];
      }
    } else if ((pairp(rem) && al_truthy(xarProperListP(rem)) && al_truthy(xarMonadicPairBndsP(a0)))) {
      return [true, a0, rem];
    } else {
      return [null, null, null];
    }
  }
}

/** Parse bare or module-qualified `os-let`, `os-try`, `let-result`, or `let-some` forms into `(values kind pfx bnds body)`. */
// local
function xarMonadicParse(expr: unknown): unknown {
  if ((!(pairp(expr) && symbolp(head(expr))))) {
    return ["", "", null, null];
  } else {
    const [pfx, bare] = xarBareHead(al_str(head(expr)));
    const args = tail(expr);
    if (al_equal(bare, "os-let")) {
      if ((pairp(args) &&
        pairp(tail(args)) &&
        al_truthy(xarProperListP(tail(args))) &&
        al_truthy(xarMonadicPairBndsP(head(args))))) {
        return ["os-let", pfx, head(args), tail(args)];
      } else {
        return ["", "", null, null];
      }
    } else if (al_equal(bare, "os-try")) {
      if ((pairp(args) &&
        pairp(tail(args)) &&
        al_truthy(xarProperListP(tail(args))) &&
        al_truthy(xarMonadicPairBndP(head(args))))) {
        return ["os-try", pfx, [head(args)], tail(args)];
      } else {
        return ["", "", null, null];
      }
    } else if (al_truthy(xarStrEq2(bare, "let-result", "let-some"))) {
      const [ok, bnds, body] = xarMonadicParseAdtLet(args);
      if (al_truthy(ok)) {
        return [bare, pfx, bnds, body];
      } else {
        return ["", "", null, null];
      }
    } else {
      return ["", "", null, null];
    }
  }
}

/** Return true when EXPR is a structurally valid bare or qualified `os-let`/`os-try`/`let-result`/`let-some` form. */
export function xarMonadicFormP(expr: unknown): boolean {
  const [kind, _pfx, _bnds, _body] = xarMonadicParse(expr);
  return al_bool((al_len(kind) > 0n));
}

/** Format the optional module qualifier prefix (`os::` in Rust, `os.` in Py/JS/TS, or `""` if bare). */
// local
function xarMonadicQual(pfx: string, env: unknown, lang: string): string {
  if ((al_len(pfx) === 0n)) {
    return "";
  } else {
    const al = ((env === null) ? null : xarEnvAliases(env));
    const tsAl = (
      (al_equal(lang, "ts") && (!(al === null)))
        ? (al.get(("__ts_alias_" + stringDowncase(pfx))) ?? null)
        : null
    );
    const q = ((!(tsAl === null)) ? tsAl : xarFmtModPath(pfx, lang, xarEnvKw(env)));
    return (q + (al_equal(lang, "rust") ? "::" : "."));
  }
}

/** Wrap one rendered monadic RHS expression for `os-let`, `os-try`, `let-result`, or `let-some`. */
// local
function xarMonadicWrapRhs(kind: string, qual: string, rstr: string, lang: string): string {
  if (al_equal(kind, "os-let")) {
    return (qual + (al_truthy(xarIsCamel(lang)) ? "osStep(" : "os_step(") + rstr + ")");
  } else if (al_equal(kind, "os-try")) {
    return (qual + (al_truthy(xarIsCamel(lang)) ? "osTry(" : "os_try(") + rstr + ")");
  } else if (al_equal(lang, "rust")) {
    const needsP = al_or(
      ((al_len(rstr) >= 3n) ? stringEqAt(rstr, 0n, "if ") : null),
      () => (al_bool((al_len(rstr) > 0n)) && al_bool((al_at(rstr, 0n) === 45n)))
    );
    if (al_truthy(needsP)) {
      return ("(" + rstr + ")?");
    } else {
      return (rstr + "?");
    }
  } else if (al_equal(kind, "let-result")) {
    return ((al_truthy(xarIsCamel(lang)) ? "unwrapOk(" : "unwrap_ok(") + rstr + ")");
  } else {
    return ((al_truthy(xarIsCamel(lang)) ? "unwrapSome(" : "unwrap_some(") + rstr + ")");
  }
}

/** Allocate a sequential monadic binder, keeping `_` unrenamed in Python/Rust while deduplicating in JS/TS. */
// local
function xarMonadicAllocVar(vsym: unknown, env: unknown, lang: string): unknown {
  const dedup = (
    (symbolp(vsym) && al_equal(al_str(vsym), "_") && (!(al_truthy(xarStrEq2(lang, "js", "ts")))))
      ? null
      : true
  );
  return xarEnvAllocWild(vsym, env, lang, dedup);
}

/** Emit the one-line explanatory comment heading a flattened monadic binding block. */
// local
function xarMonadicComment(kind: string, pad: string, lang: string): string {
  const pfx = (al_equal(lang, "py") ? "# " : "// ");
  if (al_equal(kind, "os-let")) {
    return (pad + pfx + "os-let: sequential kernel requests (exits 1 on capability denial)\n");
  } else if (al_equal(kind, "let-result")) {
    return (pad + pfx + "let-result: short-circuits on Err\n");
  } else if (al_equal(kind, "let-some")) {
    return (pad + pfx + "let-some: short-circuits on None\n");
  } else {
    return "";
  }
}

/** Sequentially bind monadic `(var rhs)` pairs in `env` at indentation level `lvl`. */
// local
function xarMonadicEmitLoop(bnds: unknown, kind: string, qual: string, lvl: bigint, env: unknown, stbl: unknown, lang: string, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, bytesConcat(reverse(acc))];
  } else {
    const b = head(bnds);
    const vsym = head(b);
    const rhs = head(tail(b));
    const rstr = xarRenderExpr(rhs, env, stbl, lang);
    const wrapped = xarMonadicWrapRhs(kind, qual, rstr, lang);
    const [nm, env2] = xarMonadicAllocVar(vsym, env, lang);
    const pad = xarLangIndent(lang, lvl);
    const line = xarEmitLetLine(nm, wrapped, null, null, pad, lang);
    return xarMonadicEmitLoop(tail(bnds), kind, qual, lvl, env2, stbl, lang, cons(line, acc));
  }
}

/** Flatten `os-let`, `os-try`, `let-result`, or `let-some` into sequential statements at level `lvl`. */
// local
function xarRenderMonadicStmt(expr: unknown, mode: unknown, lvl: bigint, env: unknown, stbl: unknown, lang: string, acc: unknown): unknown {
  const [kind, pfx, bnds, body] = xarMonadicParse(expr);
  const qual = xarMonadicQual(pfx, env, lang);
  const pad = xarLangIndent(lang, lvl);
  const cmt = ((bnds === null) ? "" : xarMonadicComment(kind, pad, lang));
  const [env2, bstr] = xarMonadicEmitLoop(bnds, kind, qual, lvl, env, stbl, lang, null);
  const hdr = (cmt + bstr);
  return xarRenderStmts(body, mode, lvl, env2, stbl, lang, ((al_len(hdr) === 0n) ? acc : cons(hdr, acc)));
}

/** Lower expression-position monadic bindings in Python into nested immediately invoked lambdas. */
// local
function xarPyMonadicExprLoop(bnds: unknown, kind: string, qual: string, body: unknown, env: unknown, stbl: unknown): unknown {
  if ((bnds === null)) {
    return xarRenderPrognExpr(body, env, stbl, "py");
  } else {
    const b = head(bnds);
    const vsym = head(b);
    const rhs = head(tail(b));
    const rstr = xarRenderExpr(rhs, env, stbl, "py");
    const wrapped = xarMonadicWrapRhs(kind, qual, rstr, "py");
    const [nm, env2] = xarEnvAllocWild(vsym, env, "py", true);
    const inner = xarPyMonadicExprLoop(tail(bnds), kind, qual, body, env2, stbl);
    return xarPyFmtIifeLambda(nm, inner, wrapped);
  }
}

/** Lower expression-position `os-let`/`os-try`/`let-result`/`let-some` in Python via nested lambdas. */
export function xarPyMonadicExpr(expr: unknown, env: unknown, stbl: unknown): unknown {
  const [kind, pfx, bnds, body] = xarMonadicParse(expr);
  return xarPyMonadicExprLoop(bnds, kind, xarMonadicQual(pfx, env, "py"), body, env, stbl);
}

/**
 * Return true when a non-tail statement emits block-level local declarations that need `{ ... }`
 * scoping in brace-delimited targets (JS/TS/Rust/Go) to avoid duplicate bindings across siblings.
 */
export function xarStmtNeedsBlockP(expr: unknown, wrapArena: unknown): unknown {
  if ((pairp(expr) && symbolp(head(expr)))) {
    const hn = al_str(head(expr));
    if ((al_equal(hn, "let") ||
      al_equal(hn, "par-let") ||
      al_equal(hn, "let*") ||
      al_equal(hn, "mv-let") ||
      al_equal(hn, "bind") ||
      al_equal(hn, "->>") ||
      al_equal(hn, "match") ||
      al_equal(hn, "case") ||
      al_equal(hn, "recv-match") ||
      al_truthy(xarMonadicFormP(expr)))) {
      return true;
    } else if (al_equal(hn, "progn")) {
      return xarStmtsAnyNeedBlockP(tail(expr), wrapArena);
    } else if ((al_truthy(wrapArena) && al_equal(hn, "with-arena"))) {
      return xarStmtsAnyNeedBlockP(tail(expr), wrapArena);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Emit the arena annotation and target-specific block while preserving return mode. */
// local
function xarRenderStmtArena(args: unknown, mode: unknown, lvl: bigint, env: unknown, stbl: unknown, lang: string, acc: XarStrlist): string {
  const pad = xarLangIndent(lang, lvl);
  const cbody = ((args === null) ? [null] : args);
  if (al_equal(lang, "py")) {
    return bytesConcat(reverse(cons((pad + "# with-arena\n" + xarRenderStmts(cbody, mode, lvl, env, stbl, "py", null)), acc)));
  } else if ((al_truthy(xarStrEq2(lang, "js", "ts")) && (!(al_equal(mode, "result"))))) {
    const pad1 = xarLangIndent(lang, al_wrap((lvl + 1n)));
    const bstr = xarRenderStmts(cbody, mode, al_wrap((lvl + 1n)), env, stbl, lang, null);
    return bytesConcat(reverse(cons((pad + "{\n" + pad1 + "// with-arena\n" + bstr + pad + "}\n"), acc)));
  } else if (al_equal(lang, "rust")) {
    const pad1 = xarLangIndent(lang, al_wrap((lvl + 1n)));
    const bstr = xarRenderStmts(cbody, mode, al_wrap((lvl + 1n)), env, stbl, "rust", null);
    return bytesConcat(reverse(cons((pad + "{\n" + pad1 + "// with-arena\n" + bstr + pad + "}\n"), acc)));
  } else {
    return bytesConcat(reverse(cons((pad + "// with-arena\n" + xarRenderStmts(cbody, mode, lvl, env, stbl, lang, null)), acc)));
  }
}

/** Emit the target exception boundary with its return-value handling. */
// local
function xarRenderStmtCatchReturn(args: unknown, mode: unknown, lvl: bigint, env: unknown, stbl: unknown, lang: string, acc: XarStrlist): string {
  const pad = xarLangIndent(lang, lvl);
  const cbody = ((args === null) ? [null] : args);
  const bstr = xarRenderStmts(cbody, mode, al_wrap((lvl + 1n)), env, stbl, lang, null);
  const s = (al_equal(lang, "py") ? (pad + "try:\n" + bstr + pad + "except ReturnVal as _rv:\n" + xarIndent(al_wrap((lvl + 1n))) + (al_equal(mode, "ret") ? "return _rv.value\n" : (al_equal(mode, "result") ? "result = _rv.value\n" : "_rv.value\n"))) : (al_truthy(xarStrEq2(lang, "js", "ts")) ? (pad + "try {\n" + bstr + pad + "} catch (_rv) {\n" + xarIndent2(al_wrap((lvl + 1n))) + (al_equal(mode, "ret") ? "return _rv;\n" : "void _rv;\n") + pad + "}\n") : (pad + "catch_return(|| {\n" + bstr + pad + "})\n")));
  return bytesConcat(reverse(cons(s, acc)));
}

/** Render statement sequences, flattening tail bindings and sequencing in constant stack space. */
export function xarRenderStmts(stmts: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((!pairp(stmts))) {
    return bytesConcat(reverse(cons(xarEmitPass(mode, lvl, lang), acc)));
  } else {
    const cur = head(stmts);
    const rem = tail(stmts);
    if (pairp(rem)) {
      const s1 = (
        ((!(al_equal(lang, "py"))) && al_truthy(xarStmtNeedsBlockP(cur, null)))
          ? (() => {
            const pad = xarLangIndent(lang, lvl);
            return (pad + "{\n" + xarRenderStmts([cur], "void", al_wrap((lvl + 1n)), env, stbl, lang, null) + pad + "}\n");
          })()
          : xarRenderStmts([cur], "void", lvl, env, stbl, lang, null)
      );
      return xarRenderStmts(rem, mode, lvl, env, stbl, lang, cons(s1, acc));
    } else if ((pairp(cur) && symbolp(head(cur)))) {
      const hn = al_str(head(cur));
      const args = tail(cur);
      if (al_equal(hn, "progn")) {
        if ((args === null)) {
          return bytesConcat(reverse(cons(xarEmitPass(mode, lvl, lang), acc)));
        } else {
          return xarRenderStmts(args, mode, lvl, env, stbl, lang, acc);
        }
      } else if (al_equal(hn, "with-arena")) {
        return xarRenderStmtArena(args, mode, lvl, env, stbl, lang, acc);
      } else if ((al_truthy(xarStrEq2(hn, "let", "par-let")) && pairp(args))) {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        const isPar = al_equal(hn, "par-let");
        const pad = xarLangIndent(lang, lvl);
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarRenderStmts(body, mode, lvl, env, stbl, lang, acc);
        } else {
          const dedup = true;
          const [pbnds, env2] = xarLetPrepLoop(bnds, env, env, stbl, lang, dedup, null);
          const cmt = (al_truthy(isPar) ? (pad + (al_equal(lang, "py") ? "# par-let\n" : "// par-let\n")) : "");
          const bstr = (cmt + xarEmitLetBnds(pbnds, lvl, lang, null));
          const stbl2 = xarT15PjtrLetTys(stbl, bnds, null, env, lang);
          return xarRenderStmts(body, mode, lvl, env2, stbl2, lang, cons(bstr, acc));
        }
      } else if ((al_equal(hn, "let*") && pairp(args))) {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarRenderStmts(body, mode, lvl, env, stbl, lang, acc);
        } else {
          const [env2, bstr] = xarLetstarEmitLoop(bnds, lvl, env, stbl, lang, null);
          const stbl2 = xarT15PjtrLetTys(stbl, bnds, true, env, lang);
          return xarRenderStmts(body, mode, lvl, env2, stbl2, lang, cons(bstr, acc));
        }
      } else if ((al_truthy(xarStrEq2(hn, "mv-let", "bind")) && pairp(args) && pairp(tail(args)))) {
        const vars = head(args);
        const prod = head(tail(args));
        const body = ((tail(tail(args)) === null) ? [null] : tail(tail(args)));
        const [env2, bstr] = xarEmitMvlet(vars, prod, lvl, env, stbl, lang);
        const stbl2 = xarT15PjtrMvletTys(stbl, vars, prod, lang);
        return xarRenderStmts(body, mode, lvl, env2, stbl2, lang, cons(bstr, acc));
      } else if (al_equal(hn, "if")) {
        const n = xarProperListLen(args);
        if ((n < 2n)) {
          return bytesConcat(reverse(cons(xarEmitPass(mode, lvl, lang), acc)));
        } else {
          const tst = head(args);
          const thn = head(tail(args));
          const els = ((n >= 3n) ? head(tail(tail(args))) : null);
          const s = xarRenderIfChain(tst, thn, els, mode, lvl, env, stbl, lang, true, null);
          return bytesConcat(reverse(cons(s, acc)));
        }
      } else if (al_equal(hn, "cond")) {
        const s = xarRenderCondChain(args, mode, lvl, env, stbl, lang, true, null);
        return bytesConcat(reverse(cons(s, acc)));
      } else if (al_equal(hn, "->>")) {
        return xarRenderStmts([xarDesugarThread(args, env)], mode, lvl, env, stbl, lang, acc);
      } else if ((al_equal(hn, "case") && pairp(args))) {
        const s = xarRenderCaseStmt(head(args), tail(args), mode, lvl, env, stbl, lang);
        return bytesConcat(reverse(cons(s, acc)));
      } else if ((al_equal(hn, "match") && pairp(args))) {
        const s = xarRenderMatchStmt(head(args), tail(args), mode, lvl, env, stbl, lang);
        return bytesConcat(reverse(cons(s, acc)));
      } else if ((al_equal(hn, "recv-match") && pairp(args))) {
        const s = xarRenderRecvMatchStmt(args, mode, lvl, env, stbl, lang);
        return bytesConcat(reverse(cons(s, acc)));
      } else if (al_equal(hn, "error")) {
        const pad = xarLangIndent(lang, lvl);
        const vals = xarRenderExprList(args, env, stbl, lang, null);
        const argS = ((vals === null) ? "\"error\"" : stringJoin(vals, ", "));
        const line = (al_equal(lang, "py") ? (pad + "raise RuntimeError(" + argS + ")\n") : (al_truthy(xarStrEq2(lang, "js", "ts")) ? (pad + "throw new Error(" + argS + ");\n") : (pad + "panic!(\"{}\", " + al_list_head_or(vals, "\"error\"") + ");\n")));
        return bytesConcat(reverse(cons(line, acc)));
      } else if (al_equal(hn, "catch-return")) {
        return xarRenderStmtCatchReturn(args, mode, lvl, env, stbl, lang, acc);
      } else if (al_equal(hn, "return-val")) {
        const pad = xarLangIndent(lang, lvl);
        const vstr = ((args === null) ? xarLitNil(lang) : xarRenderExpr(head(args), env, stbl, lang));
        const line = (al_equal(lang, "py") ? (pad + "raise ReturnVal(" + vstr + ")\n") : (al_truthy(xarStrEq2(lang, "js", "ts")) ? (pad + "throw " + vstr + ";\n") : (pad + "return " + vstr + ";\n")));
        return bytesConcat(reverse(cons(line, acc)));
      } else if (al_equal(hn, "values")) {
        const vals = xarRenderExprList(args, env, stbl, lang, null);
        const vstr = ((xarProperListLen(vals) === 1n) ? head(vals) : (al_truthy(xarStrEq2(lang, "js", "ts")) ? ("[" + stringJoin(vals, ", ") + "]") : ((xarProperListLen(vals) === 0n) ? "()" : ("(" + stringJoin(vals, ", ") + ")"))));
        return bytesConcat(reverse(cons(xarEmitRetStr(vstr, mode, lvl, lang), acc)));
      } else if ((((xarEnvRmap(env).get(hn) ?? null) === null) && al_truthy(xarMonadicFormP(cur)))) {
        return xarRenderMonadicStmt(cur, mode, lvl, env, stbl, lang, acc);
      } else {
        const estr = xarRenderExpr(cur, env, stbl, lang);
        return bytesConcat(reverse(cons(xarEmitRetStr(estr, mode, lvl, lang), acc)));
      }
    } else {
      const estr = xarRenderExpr(cur, env, stbl, lang);
      return bytesConcat(reverse(cons(xarEmitRetStr(estr, mode, lvl, lang), acc)));
    }
  }
}

/**
 * Unwrap a typed `&rest` annotation to the per-element type every target's variadic syntax expects:
 * a bare type alias is expanded first (so `(type Ids (list i64))` yields `i64`, never `Vec<Ids>`),
 * `(list T)`, `(vec T)`, and `(pvec T)` yield `T`, and a bare or empty sequence annotation yields
 * `any` so the element type is never wrapped in a sequence twice.
 */
export function xarRestElemTy(ty: unknown, env: unknown, stbl: unknown): unknown {
  const ety = xarExpandTyAlias(ty, env, stbl, 8n);
  if ((symbolp(ety) &&
    al_truthy((() => {
      const nm = stringDowncase(al_str(ety));
      return (
        al_equal(nm, "list") ||
        (al_equal(nm, "vec") || (al_equal(nm, "vector") || al_equal(nm, "pvec")))
      );
    })()))) {
    return sym("any");
  } else if ((pairp(ety) &&
    symbolp(head(ety)) &&
    al_truthy(xarProperListP(ety)) &&
    al_truthy((() => {
      const hn = stringDowncase(al_str(head(ety)));
      return (al_equal(hn, "list") || (al_equal(hn, "vec") || al_equal(hn, "pvec")));
    })()))) {
    if (pairp(tail(ety))) {
      return head(tail(ety));
    } else {
      return sym("any");
    }
  } else {
    return ty;
  }
}

/**
 * Bind function parameters in lexical scope while collecting rendered types, `&rest`/dotted
 * variadic flags, parameter refinement predicates, and `!unique` notes.
 */
export function xarBindTypedParamsRest(ps: unknown, isMacro: unknown, env: unknown, stbl: unknown, lang: unknown, accN: unknown, accT: unknown, accP: unknown, accU: unknown): unknown {
  const kw = xarEnvKw(env);
  if ((ps === null)) {
    return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
  } else if ((pairp(ps) && symbolp(head(ps)) && al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
    if (pairp(tail(ps))) {
      const [sym_2, hasTy, ty, hasPred, pred] = xarSplitTypedParam(head(tail(ps)));
      const [nm, env2] = xarEnvAllocWild(sym_2, env, lang, true);
      const stblR = (al_equal(lang, "rust") ? xarStblRustDyn(stbl, lang) : stbl);
      const tys = (al_truthy(hasTy) ? xarRenderTypeIn(xarRestElemTy(ty, env, stbl), lang, kw, env, stblR) : null);
      const naccP = (al_truthy(hasPred) ? cons(pred, accP) : accP);
      const naccU = (
        (al_truthy(hasTy) && al_truthy(xarTyIsUniqueP(ty)))
          ? cons((nm + ": " + al_str(ty)), accU)
          : accU
      );
      return [reverse(cons(nm, accN)), reverse(cons(tys, accT)), true, reverse(naccP), reverse(naccU), env2];
    } else {
      return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
    }
  } else if (pairp(ps)) {
    const [sym_2, hasTy, ty, hasPred, pred] = xarSplitTypedParam(head(ps));
    const [nm, env2] = xarEnvAllocWild(sym_2, env, lang, true);
    const tys = (al_truthy(hasTy) ? xarT21BorView(ty, lang, kw, env, stbl) : null);
    const naccP = (al_truthy(hasPred) ? cons(pred, accP) : accP);
    const naccU = (
      (al_truthy(hasTy) && al_truthy(xarTyIsUniqueP(ty)))
        ? cons((nm + ": " + al_str(ty)), accU)
        : accU
    );
    return xarBindTypedParamsRest(tail(ps), isMacro, env2, stbl, lang, cons(nm, accN), cons(tys, accT), naccP, naccU);
  } else if (symbolp(ps)) {
    const [nm, env2] = xarEnvAllocWild(ps, env, lang, true);
    return [reverse(cons(nm, accN)), reverse(cons(null, accT)), isMacro, reverse(accP), reverse(accU), env2];
  } else {
    return [reverse(accN), reverse(accT), null, reverse(accP), reverse(accU), env];
  }
}

/**
 * Bind function parameters and return `(values param-names param-types has-rest new-env)` without
 * refinement or uniqueness lists (non-macro).
 */
export function xarBindTypedParamsLoop(ps: unknown, env: unknown, stbl: unknown, lang: unknown, accN: unknown, accT: unknown): unknown {
  const [nms, tys, hasRest, _ps, _us, env2] = xarBindTypedParamsRest(ps, null, env, stbl, lang, accN, accT, null, null);
  return [nms, tys, hasRest, env2];
}

/**
 * Bind parameter names and variadic rest flag in lexical scope, discarding type annotations (used for
 * untyped lambdas).
 */
export function xarBindParams(ps: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const [nms, _tys, hasRest, env2] = xarBindTypedParamsLoop(ps, env, stbl, lang, null, null);
  return [nms, hasRest, env2];
}

/**
 * Format Python function parameters, emitting `*name` for trailing `&rest` params and `: Type` where
 * annotated.
 */
export function xarFmtPyParamsEx(pnames: unknown, ptypes: unknown, hasRest: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const pfx = ((al_truthy(hasRest) && (tail(pnames) === null)) ? "*" : "");
    const entry = ((ty === null) ? (pfx + nm) : (pfx + nm + ": " + ty));
    return xarFmtPyParamsEx(tail(pnames), tail(ptypes), hasRest, cons(entry, acc));
  }
}

/** Format JavaScript function parameters, emitting `...name` for a trailing `&rest` parameter. */
export function xarFmtJsParams(pnames: unknown, hasRest: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const entry = ((al_truthy(hasRest) && (tail(pnames) === null)) ? ("..." + nm) : nm);
    return xarFmtJsParams(tail(pnames), hasRest, cons(entry, acc));
  }
}

/**
 * Format TypeScript function parameters, emitting `...name: readonly T[]` for trailing `&rest` params
 * and defaulting untyped params to `unknown`.
 */
export function xarFmtTsParamsEx(pnames: unknown, ptypes: unknown, hasRest: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const et = ((ty === null) ? "unknown" : ty);
    const isRest = (al_truthy(hasRest) ? al_bool((tail(pnames) === null)) : null);
    const entry = (
      al_truthy(isRest)
        ? (() => {
          const arr = (
            (al_truthy(xarStrContainsP(et, "=>")) ||
              al_truthy(xarStrContainsP(et, " | ")) ||
              ((al_len(et) >= 9n) && al_equal(al_sub(et, 0n, 9n), "readonly ")))
              ? ("readonly (" + et + ")[]")
              : ("readonly " + et + "[]")
          );
          return ("..." + nm + ": " + arr);
        })()
        : (nm + ": " + et)
    );
    return xarFmtTsParamsEx(tail(pnames), tail(ptypes), hasRest, cons(entry, acc));
  }
}

/** Format TypeScript function parameters, defaulting untyped parameters to `unknown`. */
export function xarFmtTsParams(pnames: unknown, ptypes: unknown, acc: unknown): unknown {
  return xarFmtTsParamsEx(pnames, ptypes, null, acc);
}

/**
 * Format Rust function parameters, wrapping typed `&rest` params in `Vec<T>` and defaulting untyped
 * parameters to `Val`.
 */
export function xarFmtRustParamsEx(pnames: unknown, ptypes: unknown, hasRest: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const isRest = (al_truthy(hasRest) ? al_bool((tail(pnames) === null)) : null);
    const rt = ((ty === null) ? "Val" : (al_truthy(isRest) ? ("Vec<" + ty + ">") : ty));
    return xarFmtRustParamsEx(tail(pnames), tail(ptypes), hasRest, cons((nm + ": " + rt), acc));
  }
}

/**
 * Extend a function's lexical scope with `result -> result` so `(ensures ...)` postconditions
 * reference the captured return value.
 */
export function xarMakeEnsEnv(env: unknown, lang: unknown): unknown {
  const rmap = xarEnvRmap(env);
  const used = xarEnvUsed(env);
  const kw = xarEnvKw(env);
  return [
    mapPut(rmap, "result", "result"),
    mapPut(used, "result", true),
    kw,
    xarEnvCurmod(env),
    xarEnvAliases(env),
    xarEnvUnqual(env)
  ];
}

/**
 * Copy key/value entries from a map into a module-context map under a given key prefix (`__al_` or
 * `__uq_`).
 */
export function xarCtxAddKvLoop(m: unknown, pfx: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xarCtxAddKvLoop(m, pfx, tail(ks), mapPut(acc, (pfx + head(ks)), (m.get(head(ks)) ?? null)));
  }
}

/**
 * Project the module, alias, and unqualified-import fields of a render environment into the flat map
 * format expected by type-context lookups.
 */
export function xarEnvToModCtx(env: unknown): unknown {
  if ((env === null)) {
    return new Map();
  } else {
    const cm = xarEnvCurmod(env);
    const al = xarEnvAliases(env);
    const uq = xarEnvUnqual(env);
    const c0 = ((cm === null) ? new Map() : mapPut(new Map(), "__curmod", cm));
    const c1 = ((al === null) ? c0 : xarCtxAddKvLoop(al, "__al_", mapKeys(al), c0));
    if ((uq === null)) {
      return c1;
    } else {
      return xarCtxAddKvLoop(uq, "__uq_", mapKeys(uq), c1);
    }
  }
}

/**
 * Register explicitly listed `:only` symbols from an `(import ...)` in the unqualified-import lookup
 * map.
 */
export function xarEnvAddOnly(uq: unknown, tm: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return uq;
  } else if (pairp(xs)) {
    return xarEnvAddOnly((symbolp(head(xs)) ? mapPut(uq, stringDowncase(al_str(head(xs))), tm) : uq), tm, tail(xs));
  } else {
    return uq;
  }
}

/** Tail-recursively map a list of lowercased member names to their defining inline module. */
export function xarEnvAddKeys(uq: unknown, tm: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return uq;
  } else {
    return xarEnvAddKeys(mapPut(uq, head(ks), tm), tm, tail(ks));
  }
}

/**
 * Reserve sanitized imported identifier names in the `used` set so local variables do not collide
 * with imported symbols.
 */
export function xarAddUsedIdents(ks: unknown, lang: unknown, kw: unknown, used: unknown): unknown {
  if ((ks === null)) {
    return used;
  } else {
    return xarAddUsedIdents(tail(ks), lang, kw, mapPut(used, xarSanitizeIdent(head(ks), lang, kw), true));
  }
}

/**
 * Bind disambiguated TypeScript external `:only` imported symbols in `rmap` when hoisted aliases
 * needed a `_2` suffix to avoid colliding with another external import or inline module root.
 */
export function xarTsBindOnlyRmap(onlys: unknown, tm: unknown, kw: unknown, stbl: unknown, rmap: unknown): unknown {
  if ((!pairp(onlys))) {
    return rmap;
  } else {
    const s = head(onlys);
    if (symbolp(s)) {
      const raw = al_str(s);
      const san = xarSanitizeIdent(raw, "ts", kw);
      const chosen = ((stbl === null) ? san : al_map_get_or(stbl, ("__ts_ext_only_" + tm + ":" + san), san));
      const rm1 = (al_equal(chosen, san) ? rmap : mapPut(rmap, raw, chosen));
      return xarTsBindOnlyRmap(tail(onlys), tm, kw, stbl, rm1);
    } else {
      return xarTsBindOnlyRmap(tail(onlys), tm, kw, stbl, rmap);
    }
  }
}

/**
 * Apply an `(import ...)` form to the lexical scope environment, updating aliases, unqualified
 * imports, disambiguated TypeScript external import bindings, and reserved `used` names.
 */
export function xarEnvApplyImport(env: unknown, f: unknown, stbl: unknown, lang: unknown): unknown {
  if ((!(pairp(tail(f)) && symbolp(head(tail(f)))))) {
    return env;
  } else {
    const tm = stringDowncase(al_str(head(tail(f))));
    const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(tail(f)), null, null, null, null);
    const apfx = (al_truthy(hasAl) ? stringDowncase(al_str(alias)) : tm);
    const kw = xarEnvKw(env);
    const al0 = xarEnvAliases(env);
    const al1a = mapPut(((al0 === null) ? new Map() : al0), apfx, tm);
    const isTsExt = (al_equal(lang, "ts") && al_bool((!(al_truthy(xarInlineModP(tm, stbl))))));
    const hasOnlyL = (
      al_truthy(hasOn)
        ? (al_truthy(xarProperListP(onlys)) ? al_bool((!(onlys === null))) : null)
        : null
    );
    const al1 = (
      (al_truthy(isTsExt) && (!al_truthy(hasOnlyL)))
        ? (() => {
          const wantId = (
            al_truthy(hasAl)
              ? xarSanitizeIdent(al_str(alias), "ts", kw)
              : xarSanitizeIdent(al_str(head(tail(f))), "ts", kw)
          );
          const chosen = ((stbl === null) ? wantId : al_map_get_or(stbl, ("__ts_ext_id_" + tm + ":" + wantId), wantId));
          return mapPut(al1a, ("__ts_alias_" + apfx), chosen);
        })()
        : al1a
    );
    const rm1 = (
      (al_truthy(isTsExt) && al_truthy(hasOnlyL))
        ? xarTsBindOnlyRmap(onlys, tm, kw, stbl, xarEnvRmap(env))
        : xarEnvRmap(env)
    );
    const uq0 = (() => {
      const m = xarEnvUnqual(env);
      if ((m === null)) {
        return new Map();
      } else {
        return m;
      }
    })();
    const uq1 = ((al_truthy(hasOn) && al_truthy(xarProperListP(onlys))) ? xarEnvAddOnly(uq0, tm, onlys) : (al_truthy(hasAl) ? uq0 : (() => {
      const expAll = ((stbl === null) ? null : (stbl.get(("__mod_exp_all_" + tm)) ?? null));
      const exps = ((stbl === null) ? null : (stbl.get(("__mod_exps_" + tm)) ?? null));
      if (((!al_truthy(expAll)) && (!(exps === null)))) {
        return xarEnvAddKeys(uq0, tm, mapKeys(exps));
      } else {
        const defs = ((stbl === null) ? null : (stbl.get(("__mod_defs_" + tm)) ?? null));
        if ((defs === null)) {
          return uq0;
        } else {
          return xarEnvAddKeys(uq0, tm, mapKeys(defs));
        }
      }
    })()));
    const u1 = xarAddUsedIdents(mapKeys(uq1), lang, kw, xarEnvUsed(env));
    const u2 = mapPut(u1, xarSanitizeIdent(apfx, lang, kw), true);
    return [rm1, u2, kw, xarEnvCurmod(env), al1, uq1];
  }
}

/**
 * Render `(requires ...)` or `(ensures ...)` contract clauses as Python `assert` or Rust
 * `debug_assert!` statements.
 */
export function xarRenderContractAsserts(exprs: unknown, kind: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((exprs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const es = xarRenderCond(head(exprs), env, stbl, lang);
    const line = (
      al_equal(lang, "py")
        ? ("    assert " + es + ", \"" + kind + "\"\n")
        : ("    debug_assert!(" + es + ");\n")
    );
    return xarRenderContractAsserts(tail(exprs), kind, env, stbl, lang, cons(line, acc));
  }
}

/** Format contract predicates as sanitized JSDoc `@requires` / `@ensures` tags for JS and TS. */
export function xarJsdocContractTags(exprs: unknown, tag: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((exprs === null)) {
    return reverse(acc);
  } else {
    const es = xarSanitizeComment(xarRenderCond(head(exprs), env, stbl, lang), true);
    return xarJsdocContractTags(tail(exprs), tag, env, stbl, lang, cons(("@" + tag + " " + es), acc));
  }
}

/**
 * Assemble a single-line JSDoc `/ ** ... * /` block combining `@param` (with a `...` rest marker on a
 * variadic tail), `@returns`, `@caps`, `@unique`, and contract tags.
 */
export function xarJsJsdocTags(pnames: unknown, ptypes: unknown, hasRet: unknown, retTy: unknown, hasRest: unknown, extraTags: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    const acc1 = xarRevAppend(extraTags, acc);
    const acc2 = (al_truthy(hasRet) ? cons(("@returns {" + retTy + "}"), acc1) : acc1);
    if ((acc2 === null)) {
      return "";
    } else {
      return ("/** " + xarSanitizeComment(stringJoin(reverse(acc2), " "), true) + " */\n");
    }
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const dots = ((al_truthy(hasRest) && (tail(pnames) === null)) ? "..." : "");
    return xarJsJsdocTags(tail(pnames), tail(ptypes), hasRet, retTy, hasRest, extraTags, ((ty === null) ? acc : cons(("@param {" + dots + ty + "} " + nm), acc)));
  }
}

/** Render `(decreases ...)` termination measures as indented comments at the top of a function body. */
export function xarRenderDecreasesComments(decs: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((decs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const es = xarSanitizeComment(xarRenderExpr(head(decs), env, stbl, lang), null);
    const pad = xarLangIndent(lang, 1n);
    const cmt = (al_equal(lang, "py") ? "# decreases: " : "// decreases: ");
    const line = (pad + cmt + es + "\n");
    return xarRenderDecreasesComments(tail(decs), env, stbl, lang, cons(line, acc));
  }
}

/**
 * Render a function's static capability annotation (`!caps: ...`) as a preceding header comment for
 * Python and Rust.
 */
export function xarRenderCapComment(capS: unknown, lang: unknown): unknown {
  if (((capS === null) || (al_len(capS) === 0n))) {
    return "";
  } else {
    const cmt = (al_equal(lang, "py") ? "# " : "// ");
    const clean = xarSanitizeComment(capS, null);
    return (cmt + "!caps: " + clean + "\n");
  }
}

/**
 * Render `!unique` ownership annotations on parameters and return types as a preceding header comment
 * for Python and Rust.
 */
export function xarRenderUniqComment(uniqNotes: unknown, lang: unknown): unknown {
  if ((uniqNotes === null)) {
    return "";
  } else {
    const cmt = (al_equal(lang, "py") ? "# " : "// ");
    return (cmt + "!unique: " + xarSanitizeComment(stringJoin(uniqNotes, ", "), null) + "\n");
  }
}

/**
 * Allocate function parameters cleanly without colliding with top-level `used` names, then merge
 * top-level `used` back for the body, keeping the parameter env's own entries (including the
 * `__xar_loc_*` shadow markers) so a parameter always masks a same-named global.
 */
export function xarBindDefunParamsKeepUsed(params: unknown, isMacro: unknown, env0: unknown, stbl: unknown, lang: unknown): unknown {
  const topUsed = xarEnvUsed(env0);
  const paramEnv0 = xarEnvWithUsed(env0, new Map());
  const [pnames, ptypes, hasRest, paramReqs, uniqPs, env1Raw] = xarBindTypedParamsRest(params, isMacro, paramEnv0, stbl, lang, null, null, null, null);
  const env1 = xarEnvWithUsed(
    env1Raw,
    xarMergeUsedLoop(pnames, xarMergeUsedLoop(xarEnvLocMarks(xarEnvUsed(env1Raw)), topUsed))
  );
  return [pnames, ptypes, hasRest, paramReqs, uniqPs, env1];
}

/**
 * Render a `def`/`defun`/`def-`/`defun-local`/`defmacro` form with optional generic type parameters,
 * effect parameters, gradual types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
 * Extend a declaration's own type-parameter map with the enclosing scope's parameters (a
 * parameterized impl's `A`, or a trait's type variable spelled `Self`), own parameters winning.
 */
export function xarOuterTpset(otps: unknown, onames: unknown, kw: unknown, tpset: unknown): unknown {
  if ((otps === null)) {
    return tpset;
  } else {
    const nm = head(otps);
    const base = ((tpset === null) ? new Map() : tpset);
    return xarOuterTpset(tail(otps), onames, kw, (
      base.has(nm)
        ? base
        : mapPut(base, nm, al_map_get_or(((onames === null) ? new Map() : onames), nm, xarPascalIdent(nm, kw)))
    ));
  }
}

/**
 * Render one definition. A symbol table carrying `__outer_tparams` (and optional `__outer_tp_names`)
 * scopes and bounds those enclosing type parameters without declaring them on this definition.
 */
export function xarRenderDefunEnvEx(form: unknown, isLocal: unknown, isMacro: unknown, env0: unknown, stbl: unknown, lang: unknown): unknown {
  const [_fnSym, fnRaw, tparams0] = xarSplitFnHdr(head(tail(form)));
  const [tparamsAll, evars] = xarPartitionTparams(tparams0);
  const lenvs = xarT12LenTparams(form, tparamsAll);
  const tparams = xarT12StripLenTps(tparamsAll, lenvs, null);
  const params = head(tail(tail(form)));
  const rest = tail(tail(tail(form)));
  const kw = xarEnvKw(env0);
  const cm = xarEnvCurmod(env0);
  const cmap = xarHdrConstraints(head(tail(form)));
  const inTraitImpl = (al_bool((!(stbl === null))) && al_bool(stbl.has("__in_trait_impl")));
  const baseFn0 = xarSanitizeIdent(fnRaw, lang, kw);
  const baseFn = ((al_equal(lang, "rust") && al_equal(baseFn0, "_")) ? "_wild" : baseFn0);
  const fnName = (
    ((!(cm === null)) && al_truthy(xarStrEq2(lang, "py", "js")))
      ? xarFixIdentHead((xarModFlatPfx(cm, lang, kw) + "__" + baseFn), kw)
      : baseFn
  );
  const modCtx = xarEnvToModCtx(env0);
  const [tvars, tpset0] = xarDisambigTparams(tparams, kw, null);
  const outer = ((stbl === null) ? null : (stbl.get("__outer_tparams") ?? null));
  const otps = xarTparamStrs(outer, null);
  const onames = ((stbl === null) ? null : (stbl.get("__outer_tp_names") ?? null));
  const tpset = xarT12TpsetWithLens(xarOuterTpset(otps, onames, kw, tpset0), lenvs);
  const stblIn = ((outer === null) ? stbl : mapDel(mapDel(stbl, "__outer_tparams"), "__outer_tp_names"));
  const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
  const bounds = xarTparamBounds(tparams, cmap, null);
  const hasBounds = xarAnyBoundsP(bounds);
  const allTps = xarAppendFast(otps, tparams);
  const allBounds = xarTparamBounds(allTps, xarHdrConstraintsLoop(outer, cmap), null);
  const hasAllBounds = xarAnyBoundsP(allBounds);
  const bnote = (al_truthy(hasBounds) ? xarBoundsNoteIn(tvars, bounds, env0, stbl, kw, lang, null) : "");
  const stblTp0 = xarStblWithEvset(xarStblWithTpset(stblIn, tpset), evset);
  const stblTp1 = (
    al_truthy(hasAllBounds)
      ? xarStblWithBoundsIn(stblTp0, env0, allTps, allBounds, tpset)
      : stblTp0
  );
  const stblTp2 = xarT18RustFnTypes(lang, rest, hasAllBounds, stblTp1, params);
  const tgenPy0 = xarPyTgen(tvars, bounds, env0, stbl, kw, null);
  const tgenTs0 = xarBrTgen(tvars, bounds, env0, stbl, kw, "ts", null);
  const tgenRs = xarBrTgen(tvars, bounds, env0, stbl, kw, "rust", null);
  const reqCmt = (
    (al_truthy(hasBounds) && al_equal(lang, "py") && al_truthy(xarMultiBoundP(bounds)))
      ? ("# requires: " + xarSanitizeComment(bnote, true) + "\n")
      : ""
  );
  const tmplAcc0 = (
    (tvars === null)
      ? null
      : (() => {
        const base = [("@template " + stringJoin(tvars, ", "))];
        if ((al_len(bnote) > 0n)) {
          return xarAppendFast(base, [("@requires " + xarSanitizeComment(bnote, true))]);
        } else {
          return base;
        }
      })()
  );
  const [tgenPy, tgenTs, wPs, wDocs, rsWhere, stblTp] = xarT15PjtrDefunWhere(head(tail(form)), params, env0, stblTp2, lang, kw, tgenPy0, tgenTs0, tpset);
  const tgenBr = (al_equal(lang, "rust") ? tgenRs : tgenTs);
  const tmplAcc = xarAppendFast(tmplAcc0, wDocs);
  const [hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body] = xarSplitDefunPartsEv(rest, evset);
  const [retTyExpr, hasRpred, rpred] = (
  al_truthy(hasRet)
    ? xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx)
    : [null, null, null]
);
  const [pnames, ptypes, hasRest, paramReqs, uniqPs, env1] = xarBindDefunParamsKeepUsed(params, isMacro, env0, stblTp, lang);
  const reqs = xarAppendFast(paramReqs, reqs0);
  const ens = (al_truthy(hasRpred) ? cons(rpred, ens0) : ens0);
  const retTy = (al_truthy(hasRet) ? xarRenderTypeIn(retTyExpr, lang, kw, env1, stblTp) : null);
  const uniqAll = (
    (al_truthy(hasRet) && al_truthy(xarTyIsUniqueP(retTyExpr)))
      ? xarAppendFast(uniqPs, [("-> " + al_str(retTyExpr))])
      : uniqPs
  );
  const capS = (al_truthy(hasCap) ? xarFmtCapSpec(capSpec) : ((!(evars === null)) ? stringJoin(evars, " ") : null));
  const capTag = ((capS === null) ? null : [("@caps " + xarSanitizeComment(capS, true))]);
  const uniqTag = (
    (uniqAll === null)
      ? null
      : [("@unique " + xarSanitizeComment(stringJoin(uniqAll, ", "), true))]
  );
  const ensEnv = xarMakeEnsEnv(env1, lang);
  const decS = xarRenderDecreasesComments(decs, env1, stblTp, lang, null);
  const pstr0 = (al_equal(lang, "py") ? xarFmtPyParamsEx(pnames, ptypes, hasRest, null) : (al_equal(lang, "ts") ? xarFmtTsParamsEx(pnames, ptypes, hasRest, null) : (al_equal(lang, "rust") ? xarFmtRustParamsEx(pnames, ptypes, hasRest, null) : xarFmtJsParams(pnames, hasRest, null))));
  const pstr = xarT15PjtrPrependParams(wPs, pstr0);
  const locCmt = (al_truthy(inTraitImpl) ? "" : (al_truthy(isMacro) ? (al_equal(lang, "py") ? "# macro\n" : "// macro\n") : (al_truthy(isLocal) ? (al_equal(lang, "py") ? "# local\n" : "// local\n") : "")));
  if (al_equal(lang, "py")) {
    const capCmt = xarRenderCapComment(capS, "py");
    const uniqCmt = xarRenderUniqComment(uniqAll, "py");
    const retAnn = (al_truthy(hasRet) ? (" -> " + retTy) : "");
    const reqS = xarRenderContractAsserts(reqs, "requires", env1, stblTp, "py", null);
    const bstr = (
      (ens === null)
        ? xarRenderStmts(body, "ret", 1n, env1, stblTp, "py", null)
        : (xarRenderStmts(body, "result", 1n, env1, stblTp, "py", null) + xarRenderContractAsserts(ens, "ensures", ensEnv, stblTp, "py", null) + "    return result\n")
    );
    return (locCmt + reqCmt + capCmt + uniqCmt + "def " + fnName + tgenPy + "(" + pstr + ")" + retAnn + ":\n" + decS + reqS + bstr + "\n");
  } else if (al_equal(lang, "js")) {
    const ctags = xarAppendFast(
      capTag,
      xarAppendFast(
        uniqTag,
        xarAppendFast(
          xarJsdocContractTags(reqs, "requires", env1, stblTp, "js", null),
          xarJsdocContractTags(ens, "ensures", ensEnv, stblTp, "js", null)
        )
      )
    );
    const jsdoc = xarJsJsdocTags(pnames, ptypes, hasRet, retTy, hasRest, ctags, tmplAcc);
    const bstr = xarRenderStmts(body, "ret", 1n, env1, stblTp, lang, null);
    return (locCmt + jsdoc + "function " + fnName + "(" + pstr + ") {\n" + decS + bstr + "}\n\n");
  } else if (al_equal(lang, "ts")) {
    const exp2 = ((al_truthy(isLocal) || al_truthy(inTraitImpl)) ? "" : "export ");
    const retAnn = (al_truthy(hasRet) ? retTy : "unknown");
    const ctags = xarAppendFast(
      capTag,
      xarAppendFast(
        uniqTag,
        xarAppendFast(
          xarJsdocContractTags(reqs, "requires", env1, stblTp, "ts", null),
          xarJsdocContractTags(ens, "ensures", ensEnv, stblTp, "ts", null)
        )
      )
    );
    const jsdoc = ((ctags === null) ? "" : ("/** " + xarSanitizeComment(stringJoin(ctags, " "), true) + " */\n"));
    const bstr = xarRenderStmts(body, "ret", 1n, env1, stblTp, lang, null);
    return (locCmt + jsdoc + exp2 + "function " + fnName + tgenBr + "(" + pstr + "): " + retAnn + " {\n" + decS + bstr + "}\n\n");
  } else {
    const stblRs = xarT21RustBorVars(params, stblTp);
    const capCmt = xarRenderCapComment(capS, "rust");
    const uniqCmt = xarRenderUniqComment(uniqAll, "rust");
    const pub = ((al_truthy(isLocal) || al_truthy(inTraitImpl)) ? "" : "pub ");
    const retAnn = (al_truthy(hasRet) ? retTy : "Val");
    const reqS = xarRenderContractAsserts(reqs, "requires", env1, stblRs, "rust", null);
    const bstr = (
      (ens === null)
        ? xarRenderStmts(body, "ret", 1n, env1, stblRs, "rust", null)
        : (() => {
          const resBind = (
            (tail(body) === null)
              ? ("    let result = " + xarIndentCont(xarRenderExpr(head(body), env1, stblRs, "rust"), "    ") + ";\n")
              : ("    let result = {\n" + xarRenderStmts(body, "ret", 2n, env1, stblRs, "rust", null) + "    };\n")
          );
          return (resBind + xarRenderContractAsserts(ens, "ensures", ensEnv, stblRs, "rust", null) + "    result\n");
        })()
    );
    return (locCmt + reqCmt + capCmt + uniqCmt + pub + "fn " + fnName + tgenBr + "(" + pstr + ") -> " + retAnn + rsWhere + " {\n" + decS + reqS + bstr + "}\n\n");
  }
}

/**
 * Render a `def`/`defun`/`def-`/`defun-local` form with optional generic type parameters, gradual
 * types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
 */
export function xarRenderDefunEnv(form: unknown, isLocal: unknown, env0: unknown, stbl: unknown, lang: unknown): unknown {
  return xarRenderDefunEnvEx(form, isLocal, null, env0, stbl, lang);
}

/**
 * Sanitize struct/variant field names and render their optional gradual types within the active
 * scope.
 */
export function xarPrepStructFieldsIn(fields: unknown, env: unknown, stbl: unknown, lang: unknown, kw: unknown, accN: unknown, accT: unknown): unknown {
  if ((!pairp(fields))) {
    return [reverse(accN), reverse(accT)];
  } else {
    const [fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const fnm = xarSanitizeIdent(al_str(fsym), lang, kw);
    const fty = (al_truthy(hasTy) ? xarRenderTypeIn(ty, lang, kw, env, stbl) : null);
    return xarPrepStructFieldsIn(tail(fields), env, stbl, lang, kw, cons(fnm, accN), cons(fty, accT));
  }
}

/** Convert generic type-parameter names into keyword-safe PascalCase identifiers (e.g. `a` -> `A`). */
export function xarPascalTparams(tparams: unknown, kw: unknown, acc: unknown): unknown {
  if ((tparams === null)) {
    return reverse(acc);
  } else {
    return xarPascalTparams(tail(tparams), kw, cons(xarPascalIdent(head(tparams), kw), acc));
  }
}

/**
 * Render a `struct`/`defstruct` declaration as a frozen Python dataclass, frozen JS class, TS
 * interface, or Rust struct plus its `make_*` constructor.
 */
export function xarRenderDefstructEnv(form: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const [_ssym, snameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const cname = xarLookupPascalIn(snameRaw, env, stbl, kw, lang);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, null);
  const stblTp = xarStblRustDyn(xarStblWithHdrParams(stbl, tpset, tparams), lang);
  const tgenPy = ((tvars === null) ? "" : ("(Generic[" + stringJoin(tvars, ", ") + "])"));
  const tgenBr = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  const fields = xarStructFieldsCtx(form, stblTp, ((tpset === null) ? new Map() : tpset), xarEnvToModCtx(env));
  const [fnames, ftypes] = xarPrepStructFieldsIn(fields, env, stblTp, lang, kw, null, null);
  if (al_equal(lang, "py")) {
    const flines = (
      (fnames === null)
        ? "    pass\n"
        : xarPjtrMFmtFields(fnames, ftypes, "object", "    ", "\n", "", null)
    );
    return ("@dataclass(frozen=True)\nclass " + cname + tgenPy + ":\n" + flines + "\n");
  } else if (al_equal(lang, "js")) {
    const tmpl = ((tvars === null) ? "" : ("/** @template " + stringJoin(tvars, ", ") + " */\n"));
    const args = stringJoin(fnames, ", ");
    const assigns = xarJsStructAssigns(fnames, null);
    return (tmpl + "class " + cname + " {\n  constructor(" + args + ") {\n" + assigns + "    Object.freeze(this);\n  }\n}\n\n");
  } else if (al_equal(lang, "ts")) {
    const flines = xarPjtrMFmtFields(fnames, ftypes, "unknown", "  readonly ", ";\n", "", null);
    return ("export interface " + cname + tgenBr + " {\n" + flines + "}\n\n");
  } else {
    const flines = xarPjtrMFmtFields(fnames, ftypes, "Val", "    pub ", ",\n", "", null);
    return (xarT18bRustStructDerive(form, env, stbl) + "pub struct " + cname + tgenBr + " {\n" + flines + "}\n\n" + xarRustStructCtor(snameRaw, cname, tgenBr, fnames, ftypes, env, kw));
  }
}

/**
 * Emit the Rust `make_*` struct constructor (the counterpart of the Go and Erlang ones) so rendered
 * `(make-X ...)` calls resolve, skipping it when the program defines that function itself.
 */
export function xarRustStructCtor(snameRaw: unknown, cname: unknown, tgen: unknown, fnames: unknown, ftypes: unknown, env: unknown, kw: unknown): unknown {
  const makeRaw = ("make-" + snameRaw);
  if ((!((xarEnvRmap(env).get(makeRaw) ?? null) === null))) {
    return "";
  } else {
    return ("pub fn " + xarSanitizeIdent(makeRaw, "rust", kw) + tgen + "(" + xarPjtrMFmtFields(fnames, ftypes, "Val", "", "", ", ", null) + ") -> " + cname + tgen + " {\n" + "    " + cname + " {" + ((fnames === null) ? "" : (" " + stringJoin(fnames, ", ") + " ")) + "}\n}\n\n");
  }
}

/**
 * Scoped symbol table and rendered spelling of a trait's type variable: inside a Rust trait it is
 * `Self`, every other target binds it to a PascalCase type parameter. Keep top-level `(fn ...)`
 * parameters as `impl Fn(...)` in Rust so trait declarations match their `impl` blocks.
 */
export function xarTraitTpStbl(tyvar: unknown, lang: unknown, kw: unknown, stbl: unknown): unknown {
  if (al_equal(tyvar, "")) {
    return [stbl, ""];
  } else {
    const tv = (al_equal(lang, "rust") ? "Self" : xarPascalIdent(tyvar, kw));
    return [xarStblWithTpset(stbl, mapPut(new Map(), tyvar, tv)), tv];
  }
}

