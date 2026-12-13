// [Alien pure view (js) | 179 fns, 0 structs | 12 effectful]
// effects: spawn=1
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
function al_vec_get_or(v, i, d) { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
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
function al_soft_fma(a, b, c, p, minExp) {
  if (!Number.isFinite(a) || !Number.isFinite(b)) return a * b + c;
  if (!Number.isFinite(c)) return c;
  const view = new DataView(new ArrayBuffer(8));
  function unpack(x) {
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
function al_f64_fma(a, b, c) {
  return al_soft_fma(a, b, c, 53, -1074);
}
function al_f32_fma(a, b, c) {
  return Math.fround(al_soft_fma(Math.fround(a), Math.fround(b), Math.fround(c), 24, -149));
}

/** Wraps a generated builtin argument expression in the matching xae-expect-* runtime type guard. */
function xaeBmacWrapArg(expr, kind, bname) {
  switch (kind) {
    case sym("any"):
    {
      return expr;
    }
    case sym("str"):
    {
      return [sym("xae-expect-str"), expr, bname];
    }
    case sym("int"):
    {
      return [sym("xae-expect-int"), expr, bname];
    }
    case sym("idx"):
    {
      return [sym("xae-expect-idx"), expr, bname];
    }
    case sym("cidx"):
    {
      return [sym("xae-expect-cidx"), expr, bname];
    }
    case sym("vec"):
    {
      return [sym("xae-expect-vec"), expr, bname];
    }
    case sym("map"):
    {
      return [sym("xae-expect-map"), expr, bname];
    }
    case sym("pid"):
    {
      return [sym("xae-expect-pid"), expr, bname];
    }
    case sym("slice"):
    {
      return [sym("xae-expect-slice"), expr, bname];
    }
    case sym("f64"):
    {
      return [sym("xae-expect-f64"), expr, bname];
    }
    case sym("f64num"):
    {
      return [sym("xae-expect-f64num"), expr, bname];
    }
    case sym("f64num-f64"):
    {
      return [sym("f64"), [sym("xae-expect-f64num"), expr, bname]];
    }
    case sym("f64vec"):
    {
      return [sym("xae-expect-f64vec"), expr, bname];
    }
    case sym("i64vec"):
    {
      return [sym("xae-expect-i64vec"), expr, bname];
    }
    case sym("f32vec"):
    {
      return [sym("xae-expect-f32vec"), expr, bname];
    }
    case sym("i32vec"):
    {
      return [sym("xae-expect-i32vec"), expr, bname];
    }
    case sym("u8vec"):
    {
      return [sym("xae-expect-u8vec"), expr, bname];
    }
    case sym("i32"):
    {
      return [sym("xae-expect-i32"), expr, bname];
    }
    case sym("u8"):
    {
      return [sym("xae-expect-u8"), expr, bname];
    }
    case sym("pvec"):
    {
      return [sym("xae-expect-pvec"), expr, bname];
    }
    default:
    {
      throw new Error(("Unknown xae-def-b arg kind: " + al_str(kind)));
    }
  }
}

/** Builds a 0-to-3-arg builtin handler def with arity checking, argument guards, and optional capability annotation. */
function xaeBmacBuild(fname, bname, caps, op, kinds, asym, gsym) {
  const body = ((kinds === null) ? [[sym("xae-arity0"), asym, bname], [op]] : ((tail(kinds) === null) ? [[op, xaeBmacWrapArg([sym("xae-arity1"), asym, bname], head(kinds), bname)]] : ((tail(tail(kinds)) === null) ? [
    [sym("xae-arity2"), asym, bname],
    [
      op,
      xaeBmacWrapArg([sym("car"), asym], head(kinds), bname),
      xaeBmacWrapArg([sym("cadr"), asym], head(tail(kinds)), bname)
    ]
  ] : ((tail(tail(tail(kinds))) === null) ? [
    [sym("xae-arity3"), asym, bname],
    [
      op,
      xaeBmacWrapArg([sym("car"), asym], head(kinds), bname),
      xaeBmacWrapArg([sym("cadr"), asym], head(tail(kinds)), bname),
      xaeBmacWrapArg([sym("nth"), 2n, asym], nth(2n, kinds), bname)
    ]
  ] : (() => { throw new Error(("Unsupported xae-def-b arity for " + bname)); })()))));
  if ((caps === null)) {
    return cons(sym("def"), cons(fname, cons([asym, gsym], body)));
  } else {
    return cons(sym("def"), cons(fname, cons([asym, gsym], cons(caps, body))));
  }
}

/** Defines a pure 0-to-3-arg builtin handler delegating to a native Alien primitive after arity/type checks. */
// macro
function xaeDefB(fname, bname, op, ...kinds) {
  return xaeBmacBuild(fname, bname, null, op, kinds, sym("a#"), sym("g#"));
}

/** Normalize only FMA NaNs so the source and AIR evaluators model the portable Wasm result. */
// local
/** @param {number} x @returns {number} */
function xaeFmaResult(x) {
  if ((x === x)) {
    return x;
  } else {
    return bitsToF64(9221120237041090560n);
  }
}

/** Delegate to the native exact fallback or fused instruction, not a multiply and add. */
// local
/** @param {number} a @param {number} b @param {number} c @returns {number} */
function xaeFma64(a, b, c) {
  return xaeFmaResult(al_f64_fma(a, b, c));
}

/** Round inputs and result at binary32 precision through the public builtin. */
// local
/** @param {number} a @param {number} b @param {number} c @returns {number} */
function xaeFma32(a, b, c) {
  return xaeFmaResult(al_f32_fma(a, b, c));
}

xaeDefB(xaeBF64Fma, "f64-fma", xaeFma64, f64numF64, f64numF64, f64numF64);

xaeDefB(xaeBF32Fma, "f32-fma", xaeFma32, f64numF64, f64numF64, f64numF64);

xaeDefB(xaeBF64Floor, "f64-floor", f64Floor, f64num);

xaeDefB(xaeBF64Ceil, "f64-ceil", f64Ceil, f64num);

xaeDefB(xaeBF64Trunc, "f64-trunc", f64Trunc, f64num);

xaeDefB(xaeBF16Widen, "f16-bits->f32", f16BitsToF32, int);

xaeDefB(xaeBF16Narrow, "f32->f16-bits", f32ToF16Bits, f64numF64);

/** Defines a capability-annotated 0-to-3-arg builtin handler delegating to a native Alien primitive. */
// macro
function xaeDefBCap(fname, bname, caps, op, ...kinds) {
  return xaeBmacBuild(fname, bname, caps, op, kinds, sym("a#"), sym("g#"));
}

/** Resolves a signed index after the caller has checked the container and index types. */
// local
/** @param {bigint} idx @param {bigint} n @returns {bigint} */
function xaeCheckedRelativeIndex(idx, n, nonlMsg) {
  const resolved = ((idx < 0n) ? (idx + n) : idx);
  if (((resolved >= 0n) && (resolved < n))) {
    return resolved;
  } else if (al_truthy(nonlMsg)) {
    return xaeRaiseNonl(nonlMsg);
  } else {
    return xaeRaise("Index out of bounds");
  }
}

/** Defines a 2-arg indexed-read builtin supporting negative indexing and caller-specific out-of-bounds errors. */
// macro
function xaeDefBRef(fname, bname, ckind, ikind, lenFn, refFn) {
  const asym = sym("a#");
  const gsym = sym("g#");
  const cExpr = xaeBmacWrapArg([sym("car"), asym], ckind, bname);
  const iExpr = xaeBmacWrapArg([sym("cadr"), asym], ikind, bname);
  const isPvec = al_equal(bname, "pvec-ref");
  const oob = (al_truthy(isPvec) ? "pvec-ref: index out of bounds" : null);
  return [sym("def"), fname, [asym, gsym], [sym("xae-arity2"), asym, bname], [sym("let*"), [[sym("v#"), cExpr], [sym("idx#"), iExpr], [sym("ridx#"), [sym("xae-checked-relative-index"), sym("idx#"), [lenFn, sym("v#")], oob]]], [refFn, sym("v#"), sym("ridx#")]]];
}

/**
 * Defines a 3-arg indexed-write builtin supporting negative indexing and caller-specific out-of-bounds errors. As in
 * compiled code the index (a non-fixnum is "Expected integer" for pvec-set, else out of bounds) is checked before the value.
 */
// macro
function xaeDefBSet(fname, bname, ckind, vkind, lenFn, setFn) {
  const asym = sym("a#");
  const gsym = sym("g#");
  const isPvec = al_equal(bname, "pvec-set");
  const cExpr = xaeBmacWrapArg([sym("car"), asym], ckind, bname);
  const iExpr = xaeBmacWrapArg([sym("cadr"), asym], (al_truthy(isPvec) ? sym("idx") : sym("cidx")), bname);
  const vExpr = xaeBmacWrapArg([sym("nth"), 2n, asym], vkind, bname);
  const oob = (al_truthy(isPvec) ? "pvec-set: index out of bounds" : null);
  return [sym("def"), fname, [asym, gsym], [sym("xae-arity3"), asym, bname], [sym("let*"), [[sym("v#"), cExpr], [sym("idx#"), iExpr], [sym("ridx#"), [sym("xae-checked-relative-index"), sym("idx#"), [lenFn, sym("v#")], oob]]], [setFn, sym("v#"), sym("ridx#"), vExpr]]];
}

/** Defines a binary typed-vector builtin that checks equal vector lengths before delegating to the native op. */
// macro
function xaeDefBVeclen2(fname, bname, vkind, lenFn, op) {
  const asym = sym("a#");
  const gsym = sym("g#");
  const aExpr = xaeBmacWrapArg([sym("car"), asym], vkind, bname);
  const bExpr = xaeBmacWrapArg([sym("cadr"), asym], vkind, bname);
  const mm = (
    (al_equal(bname, "f32-vec-add") || al_equal(bname, "i32-vec-add"))
      ? (bname + " length mismatch")
      : "Index out of bounds"
  );
  return [sym("def"), fname, [asym, gsym], [sym("xae-arity2"), asym, bname], [sym("let"), [[sym("x#"), aExpr], [sym("y#"), bExpr]], [sym("if"), [sym("not"), [sym("fx="), [lenFn, sym("x#")], [lenFn, sym("y#")]]], [sym("xae-raise"), mm], [op, sym("x#"), sym("y#")]]]];
}

/** Defines a fixed-width binary byte-buffer reader checking offset + width bounds against string length. */
// macro
function xaeDefBBytesAt(fname, bname, width, op) {
  return [sym("def"), fname, [sym("a#"), sym("g#")], [sym("xae-arity2"), sym("a#"), bname], [sym("let*"), [[sym("s#"), [sym("xae-expect-str"), [sym("car"), sym("a#")], bname]], [sym("off#"), [sym("cadr"), sym("a#")]], [sym("n#"), [sym("len"), sym("s#")]]], [sym("if"), [sym("or"), [sym("not"), [sym("and"), [sym("numberp"), sym("off#")], [sym("xae-fix61p"), sym("off#")]]], [sym("<"), sym("off#"), 0n], [sym(">"), [sym("+"), sym("off#"), width], sym("n#")]], [sym("xae-raise"), "Index out of bounds"], [op, sym("s#"), sym("off#")]]]];
}

xaeDefB(xaeBCons, "cons", cons, any, any);

/** Implements nil-tolerant car matching compiled runtime semantics (nil -> nil, non-pair -> error). */
function xaeSafeCar(x, who) {
  if ((x === null)) {
    return null;
  } else if (pairp(x)) {
    return head(x);
  } else {
    return xaeRaise("Expected pair");
  }
}

/** Implements nil-tolerant cdr matching compiled runtime semantics (nil -> nil, non-pair -> error). */
function xaeSafeCdr(x, who) {
  if ((x === null)) {
    return null;
  } else if (pairp(x)) {
    return tail(x);
  } else {
    return xaeRaise("Expected pair");
  }
}

/** Builtin handler for car with nil-tolerance and non-pair error parity. */
function xaeBCar(args, genv) {
  return xaeSafeCar(xaeArity1(args, "car"), "car");
}

/** Builtin handler for cdr with nil-tolerance and non-pair error parity. */
function xaeBCdr(args, genv) {
  return xaeSafeCdr(xaeArity1(args, "cdr"), "cdr");
}

/** Builtin handler for cadr composing nil-tolerant cdr then car. */
function xaeBCadr(args, genv) {
  return xaeSafeCar(xaeSafeCdr(xaeArity1(args, "cadr"), "cadr"), "cadr");
}

/** Builtin handler for cddr composing two nil-tolerant cdr steps. */
function xaeBCddr(args, genv) {
  return xaeSafeCdr(xaeSafeCdr(xaeArity1(args, "cddr"), "cddr"), "cddr");
}

/** Builtin handler for caar composing two nil-tolerant car steps. */
function xaeBCaar(args, genv) {
  return xaeSafeCar(xaeSafeCar(xaeArity1(args, "caar"), "caar"), "caar");
}

/** Builtin handler for cdar composing nil-tolerant car then cdr. */
function xaeBCdar(args, genv) {
  return xaeSafeCdr(xaeSafeCar(xaeArity1(args, "cdar"), "cdar"), "cdar");
}

/** Builtin handler for list returning its evaluated argument list directly. */
function xaeBList(args, genv) {
  return args;
}

xaeDefB(xaeBNull, "null", null_, any);

xaeDefB(xaeBNot, "not", not, any);

xaeDefB(xaeBPairp, "pairp", pairp, any);

xaeDefB(xaeBSymbolp, "symbolp", symbolp, any);

xaeDefB(xaeBStringp, "stringp", stringp, any);

xaeDefB(xaeBNumberp, "numberp", numberp, any);

/**
 * Builtin handler for fixnump: `t` only for an exact integer inside Alien's 61-bit tagged-fixnum
 * range [-2^60, 2^60 - 1]; a wider BigInt, an f64 and every non-number answer `nil`.
 */
function xaeBFixnump(args, genv) {
  const v = xaeArity1(args, "fixnump");
  return (numberp(v) ? ((!f64p(v)) ? (al_truthy(xaeFix61p(v)) ? true : null) : null) : null);
}

/** Builtin handler for functionp that excludes interpreted futures from matching as functions. */
function xaeBFunctionp(args, genv) {
  const v = xaeArity1(args, "functionp");
  return (al_truthy(functionp(v)) ? al_bool((!al_truthy(xaeFuturep(v)))) : null);
}

xaeDefB(xaeBEq, "eq", eq, any, any);

/** Pushes paired elements of two equal-length vectors with incremented depth onto the equality work stack. */
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @param {bigint} i @param {bigint} nd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaePushEqVec(a, b, i, nd, stk) {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaePushEqVec(a, b, al_wrap((i - 1n)), nd, cons(cons(nd, cons(al_at(a, i), al_at(b, i))), stk));
  }
}

/**
 * Scans map keys for one structurally equal to k via xae-equal, only comparing pairs where at least one side
 * contains a raw-struct wrapper (all other keys were already resolved with AOT depth-probing parity by native HAMT).
 */
/** @param {ReadonlyMap<unknown, unknown>} m @param {boolean} kHasRaw @param {readonly unknown[]} ks */
function xaeMapFindEqKeyLoop(m, k, kHasRaw, ks) {
  if ((ks === null)) {
    return null;
  } else if (((al_truthy(kHasRaw) || al_truthy(xaeValHasRawLoop([head(ks)], xaeEqtNew()))) &&
    al_truthy(xaeEqual(head(ks), k)))) {
    return cons(true, head(ks));
  } else {
    return xaeMapFindEqKeyLoop(m, k, kHasRaw, tail(ks));
  }
}

/** Scans map keys for one structurally equal to k via xae-equal when either k or a key in m wraps a raw struct. */
/** @param {ReadonlyMap<unknown, unknown>} m @param {readonly unknown[]} ks */
function xaeMapFindEqKey(m, k, ks) {
  if ((ks === null)) {
    return null;
  } else {
    const kRaw = xaeValHasRawLoop([k], xaeEqtNew());
    if ((al_truthy(kRaw) || al_truthy(xaeValHasRawLoop(ks, xaeEqtNew())))) {
      return xaeMapFindEqKeyLoop(m, k, kRaw, ks);
    } else {
      return null;
    }
  }
}

/** Tests whether any element of an f64-vec is IEEE NaN. */
/** @param {Float64Array} v @param {bigint} i @param {bigint} n @returns {boolean} */
function xaeF64VecHasNanP(v, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const x = al_vec_ref(v, i);
    return al_bool((!(x === x)));
  })())) {
    return true;
  } else {
    return xaeF64VecHasNanP(v, al_wrap((i + 1n)), n);
  }
}

/** Tests whether any element of an f32-vec is IEEE NaN. */
/** @param {Float32Array} v @param {bigint} i @param {bigint} n @returns {boolean} */
function xaeF32VecHasNanP(v, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const x = al_vec_ref(v, i);
    return al_bool((!(x === x)));
  })())) {
    return true;
  } else {
    return xaeF32VecHasNanP(v, al_wrap((i + 1n)), n);
  }
}

/** Iteratively tests whether a value graph contains any IEEE NaN (DAG-safe via an eq-identity table). */
// local
/** @param {readonly unknown[]} stk @param {ReadonlyMap<unknown, unknown>} seen @returns {boolean} */
function xaeHasNanLoop(stk, seen) {
  if ((stk === null)) {
    return null;
  } else {
    const item = head(stk);
    const rem = tail(stk);
    if (f64p(item)) {
      if ((!(item === item))) {
        return true;
      } else {
        return xaeHasNanLoop(rem, seen);
      }
    } else if (al_truthy(xaeNanMapP(item))) {
      return true;
    } else if ((item instanceof Float64Array)) {
      if (al_truthy(xaeF64VecHasNanP(item, 0n, al_len(item)))) {
        return true;
      } else {
        return xaeHasNanLoop(rem, seen);
      }
    } else if ((item instanceof Float32Array)) {
      if (al_truthy(xaeF32VecHasNanP(item, 0n, al_len(item)))) {
        return true;
      } else {
        return xaeHasNanLoop(rem, seen);
      }
    } else if (al_truthy(xaeRawStructP(item))) {
      if (al_truthy(xaeEqtHas(seen, item))) {
        return xaeHasNanLoop(rem, seen);
      } else {
        return xaeHasNanLoop(cons(xaeRawStructInner(item), rem), xaeEqtAdd(seen, item));
      }
    } else if ((pairp(item) || vecp(item))) {
      if (al_truthy(xaeEqtHas(seen, item))) {
        return xaeHasNanLoop(rem, seen);
      } else {
        const ns = xaeEqtAdd(seen, item);
        if (pairp(item)) {
          return xaeHasNanLoop(cons(head(item), cons(tail(item), rem)), ns);
        } else {
          return xaeHasNanLoop(xaePushVecWork(item, al_wrap((al_len(item) - 1n)), rem), ns);
        }
      }
    } else {
      return xaeHasNanLoop(rem, seen);
    }
  }
}

/**
 * The root of the walk has no pending siblings. Peel unary spines without building an identity table;
 * a real fork still uses the DAG-aware worklist so repeated branches are not expanded exponentially.
 */
// local
/** @returns {boolean} */
function xaeHasNanP(v) {
  if (((v === null) ||
    numberp(v) ||
    symbolp(v) ||
    stringp(v) ||
    al_truthy(pidp(v)) ||
    al_truthy(slicep(v)) ||
    mapp(v) ||
    Array.isArray(v) ||
    (v instanceof Int32Array) ||
    (v instanceof Uint8Array) ||
    al_truthy(functionp(v)))) {
    return null;
  } else if (f64p(v)) {
    return al_bool((!(v === v)));
  } else if ((pairp(v) && (tail(v) === null))) {
    return xaeHasNanP(head(v));
  } else if ((vecp(v) && (al_len(v) === 1n))) {
    return xaeHasNanP(al_at(v, 0n));
  } else if ((vecp(v) && (al_len(v) === 2n) && numberp(al_at(v, 1n)))) {
    return xaeHasNanP(al_at(v, 0n));
  } else if (al_truthy(xaeNanMapP(v))) {
    return true;
  } else {
    return xaeHasNanLoop([v], xaeEqtNew());
  }
}

/** Checks whether any value in host map m contains an IEEE NaN (base keys are guaranteed NaN-free). */
/** @param {ReadonlyMap<unknown, unknown>} m @param {readonly unknown[]} ks @returns {boolean} */
function xaeHostMapValsHaveNanP(m, ks) {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaeHasNanP((m.get(head(ks)) ?? null)))) {
    return true;
  } else {
    return xaeHostMapValsHaveNanP(m, tail(ks));
  }
}

/** Looks up non-NaN key k in a host map m with raw-struct-vs-vec structural key parity, returning default on miss. */
/** @param {ReadonlyMap<unknown, unknown>} m @param {boolean} plain */
function xaeHostMapGetEq(m, k, default_, plain) {
  const hit = al_map_get_or(m, k, xaeUnboundSentinel);
  if ((!(al_eq(hit, xaeUnboundSentinel)))) {
    return hit;
  } else if (al_truthy(plain)) {
    return default_;
  } else if (al_truthy(xaeRawStructP(k))) {
    const h2 = al_map_get_or(m, xaeRawStructInner(k), xaeUnboundSentinel);
    if ((!(al_eq(h2, xaeUnboundSentinel)))) {
      return h2;
    } else {
      return default_;
    }
  } else if ((vecp(k) || pairp(k) || mapp(k))) {
    const found = xaeMapFindEqKey(m, k, mapKeys(m));
    if (al_truthy(found)) {
      return (m.get(tail(found)) ?? null);
    } else {
      return default_;
    }
  } else {
    return default_;
  }
}

/** Looks up key k in map m (host map or nan-map) with raw-struct-vs-vec and IEEE NaN key parity. */
/** @param {boolean} plain */
function xaeMapGetEq(m, k, default_, plain) {
  if (al_truthy(xaeHasNanP(k))) {
    return default_;
  } else {
    return xaeHostMapGetEq((al_truthy(xaeNanMapP(m)) ? xaeNanMapBase(m) : m), k, default_, plain);
  }
}

/** Tests whether map m contains any key structurally equal to k (including raw-struct/vec pairs). */
/** @param {boolean} plain @returns {boolean} */
function xaeMapHasEq(m, k, plain) {
  return al_bool((!(al_eq(xaeMapGetEq(m, k, xaeUnboundSentinel, plain), xaeUnboundSentinel))));
}

/** Inserts non-NaN key k -> v into host map m while replacing any existing key structurally equal to k. */
/** @param {ReadonlyMap<unknown, unknown>} m @param {boolean} plain @returns {ReadonlyMap<unknown, unknown>} */
function xaeHostMapPutEq(m, k, v, plain) {
  if ((al_truthy(plain) || (!(pairp(k) || vecp(k) || mapp(k))))) {
    return mapPut(m, k, v);
  } else if (m.has(k)) {
    return mapPut(m, k, v);
  } else if (al_truthy(xaeRawStructP(k))) {
    const iv = xaeRawStructInner(k);
    if (m.has(iv)) {
      return mapPut(mapDel(m, iv), k, v);
    } else {
      return mapPut(m, k, v);
    }
  } else if ((vecp(k) || pairp(k) || mapp(k))) {
    const found = xaeMapFindEqKey(m, k, mapKeys(m));
    if (al_truthy(found)) {
      return mapPut(mapDel(m, tail(found)), k, v);
    } else {
      return mapPut(m, k, v);
    }
  } else {
    return mapPut(m, k, v);
  }
}

/** Inserts k -> v into map m, maintaining the invariant that a map is a nan-map iff it contains any NaN key or value. */
/** @param {boolean} plain */
function xaeMapPutEq(m, k, v, plain) {
  if (al_truthy(xaeHasNanP(k))) {
    if (al_truthy(xaeNanMapP(m))) {
      return xaeMakeNanMap(xaeNanMapBase(m), cons(cons(k, v), xaeNanMapEntries(m)));
    } else {
      return xaeMakeNanMap(m, [cons(k, v)]);
    }
  } else if (al_truthy(xaeNanMapP(m))) {
    const nbase = xaeHostMapPutEq(xaeNanMapBase(m), k, v, plain);
    const entries = xaeNanMapEntries(m);
    if (((!(entries === null)) ||
      al_truthy(xaeHasNanP(v)) ||
      al_truthy(xaeHostMapValsHaveNanP(nbase, mapKeys(nbase))))) {
      return xaeMakeNanMap(nbase, entries);
    } else {
      return nbase;
    }
  } else if (al_truthy(xaeHasNanP(v))) {
    return xaeMakeNanMap(xaeHostMapPutEq(m, k, v, plain), null);
  } else {
    return xaeHostMapPutEq(m, k, v, plain);
  }
}

/** Removes any key structurally equal to non-NaN key k from host map m. */
/** @param {ReadonlyMap<unknown, unknown>} m @param {boolean} plain @returns {ReadonlyMap<unknown, unknown>} */
function xaeHostMapDelEq(m, k, plain) {
  if ((al_truthy(plain) || (!(pairp(k) || vecp(k) || mapp(k))))) {
    return mapDel(m, k);
  } else if (m.has(k)) {
    return mapDel(m, k);
  } else if (al_truthy(xaeRawStructP(k))) {
    const iv = xaeRawStructInner(k);
    if (m.has(iv)) {
      return mapDel(m, iv);
    } else {
      return m;
    }
  } else if ((vecp(k) || pairp(k) || mapp(k))) {
    const found = xaeMapFindEqKey(m, k, mapKeys(m));
    if (al_truthy(found)) {
      return mapDel(m, tail(found));
    } else {
      return m;
    }
  } else {
    return m;
  }
}

/** Removes any key structurally equal to k from map m, unwrapping a value-only nan-map if no NaN values remain. */
/** @param {boolean} plain */
function xaeMapDelEq(m, k, plain) {
  if (al_truthy(xaeHasNanP(k))) {
    return m;
  } else if (al_truthy(xaeNanMapP(m))) {
    const base = xaeNanMapBase(m);
    const entries = xaeNanMapEntries(m);
    const nbase = xaeHostMapDelEq(base, k, plain);
    if (al_eq(nbase, base)) {
      return m;
    } else if (((!(entries === null)) || al_truthy(xaeHostMapValsHaveNanP(nbase, mapKeys(nbase))))) {
      return xaeMakeNanMap(nbase, entries);
    } else {
      return nbase;
    }
  } else {
    return xaeHostMapDelEq(m, k, plain);
  }
}

/**
 * Matches key k of a map entry in host map mb for map equality: (v) when found, nil when absent. In plain mode
 * (no raw structs in the program), uses a direct native HAMT lookup without scanning for NaN or raw structs.
 */
/** @param {ReadonlyMap<unknown, unknown>} mb @param {boolean} plain */
function xaeEqualMapGet(mb, k, plain) {
  const v = (
    al_truthy(plain)
      ? al_map_get_or(mb, k, xaeUnboundSentinel)
      : xaeMapGetEq(mb, k, xaeUnboundSentinel, null)
  );
  if (al_eq(v, xaeUnboundSentinel)) {
    return null;
  } else {
    return [v];
  }
}

/**
 * Orders map keys scalar-first (their lookups never reach the depth cap), then compound, so xae-equal-map-entries
 * settles every scalar-keyed entry before a compound key lookup that might raise.
 */
/** @param {readonly unknown[]} ks @param {readonly unknown[]} sc @param {readonly unknown[]} cp @returns {readonly unknown[]} */
function xaeEqualMapKeyOrder(ks, sc, cp) {
  if ((ks === null)) {
    return append(reverse(sc), reverse(cp));
  } else if ((pairp(head(ks)) || vecp(head(ks)) || mapp(head(ks)))) {
    return xaeEqualMapKeyOrder(tail(ks), sc, cons(head(ks), cp));
  } else {
    return xaeEqualMapKeyOrder(tail(ks), cons(head(ks), sc), cp);
  }
}

/**
 * Decides the entries of two non-identical equal-size host maps like AOT rt_w1d_hnode_subset, whatever the entry order:
 * nil as soon as a key is absent or a value pair is unequal, else 'undec when a value comparison (probe mode at depth
 * nd) hit the depth cap, else t; threads ok-self/ok-cnt so shared NaN-free DAG values are not rescanned per entry.
 */
/** @param {ReadonlyMap<unknown, unknown>} ma @param {ReadonlyMap<unknown, unknown>} mb @param {readonly unknown[]} ks @param {bigint} nd @param {boolean} undec @param {readonly unknown[]} okSelf @param {bigint} okCnt @param {boolean} plain */
function xaeEqualMapEntries(ma, mb, ks, nd, undec, okSelf, okCnt, plain) {
  if ((ks === null)) {
    return [(al_truthy(undec) ? sym("undec") : true), okSelf, okCnt];
  } else {
    const k = head(ks);
    const hit = xaeEqualMapGet(mb, k, plain);
    if ((hit === null)) {
      return [null, okSelf, okCnt];
    } else {
      const [r, ok2, cnt2] = xaeEqualLoop([cons(nd, cons((ma.get(k) ?? null), head(hit)))], okSelf, okCnt, true, plain);
      if ((r === null)) {
        return [null, ok2, cnt2];
      } else if (al_eq(r, true)) {
        return xaeEqualMapEntries(ma, mb, tail(ks), nd, undec, ok2, cnt2, plain);
      } else {
        return xaeEqualMapEntries(ma, mb, tail(ks), nd, true, ok2, cnt2, plain);
      }
    }
  }
}

/** Resolves a depth-cap hit while expanding a container in xae-equal-loop: 'undec in probe mode, else the AOT error. */
/** @param {boolean} probe */
function xaeEqualDepthHit(probe) {
  if (al_truthy(probe)) {
    return sym("undec");
  } else {
    return xaeRaise("Maximum recursion depth exceeded");
  }
}

/** Checks pointer identity membership (eq) in a list without triggering structural hashing or equality. */
/** @param {readonly unknown[]} xs @returns {boolean} */
function xaeMemq(x, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_eq(x, head(xs))) {
    return true;
  } else {
    return xaeMemq(x, tail(xs));
  }
}

/**
 * Iteratively compares depth-tagged pairs on stk like AOT rt_w1d_eq_rec (IEEE NaN != NaN, raw-struct vs boxed-vec
 * equality): identical operands are equal iff NaN-free (depth-unlimited DAG-safe xae-has-nan-p, memoized for up to
 * 1024 objects in ok-self), and only expanding a non-identical container (pair, non-empty vec or map, raw struct) at
 * depth 512 or deeper hits the cap. Returns (values res ok-self ok-cnt) with res t, nil, or 'undec in probe mode.
 */
/** @param {readonly unknown[]} stk @param {readonly unknown[]} okSelf @param {bigint} okCnt @param {boolean} probe @param {boolean} plain */
function xaeEqualLoop(stk, okSelf, okCnt, probe, plain) {
  if ((stk === null)) {
    return [true, okSelf, okCnt];
  } else {
    const ent = head(stk);
    const rem = tail(stk);
    const d = head(ent);
    const p = tail(ent);
    const a = head(p);
    const b = tail(p);
    if ((al_eq(a, b) && ((a === null) || symbolp(a) || stringp(a) || (numberp(a) && (!f64p(a)))))) {
      return xaeEqualLoop(rem, okSelf, okCnt, probe, plain);
    } else if (al_eq(a, b)) {
      if (al_truthy(xaeMemq(a, okSelf))) {
        return xaeEqualLoop(rem, okSelf, okCnt, probe, plain);
      } else if (al_truthy(xaeHasNanP(a))) {
        return [null, okSelf, okCnt];
      } else if ((okCnt < 1024n)) {
        return xaeEqualLoop(rem, cons(a, okSelf), al_wrap((okCnt + 1n)), probe, plain);
      } else {
        return xaeEqualLoop(rem, okSelf, okCnt, probe, plain);
      }
    } else if ((al_truthy(xaeNanMapP(a)) || al_truthy(xaeNanMapP(b)))) {
      if (((d >= 512n) &&
        al_truthy(xaeMapp(a)) &&
        al_truthy(xaeMapp(b)) &&
        (xaeMapLenVal(a) === xaeMapLenVal(b)))) {
        return [xaeEqualDepthHit(probe), okSelf, okCnt];
      } else {
        return [null, okSelf, okCnt];
      }
    } else {
      const aa = (al_truthy(xaeRawStructP(a)) ? xaeRawStructInner(a) : a);
      const bb = (al_truthy(xaeRawStructP(b)) ? xaeRawStructInner(b) : b);
      if ((al_truthy(xaeRawStructP(a)) &&
        al_truthy(xaeRawStructP(b)) &&
        (!(al_eq(xaeRawStructRkind(a), xaeRawStructRkind(b)))))) {
        return [null, okSelf, okCnt];
      } else if ((pairp(aa) && pairp(bb))) {
        if ((d >= 512n)) {
          return [xaeEqualDepthHit(probe), okSelf, okCnt];
        } else {
          return xaeEqualLoop(cons(
            cons(al_wrap((d + 1n)), cons(head(aa), head(bb))),
            cons(cons(d, cons(tail(aa), tail(bb))), rem)
          ), okSelf, okCnt, probe, plain);
        }
      } else if ((vecp(aa) && vecp(bb))) {
        if ((!(al_len(aa) === al_len(bb)))) {
          return [null, okSelf, okCnt];
        } else if ((al_len(aa) === 0n)) {
          return xaeEqualLoop(rem, okSelf, okCnt, probe, plain);
        } else if ((d >= 512n)) {
          return [xaeEqualDepthHit(probe), okSelf, okCnt];
        } else {
          return xaeEqualLoop(xaePushEqVec(aa, bb, al_wrap((al_len(aa) - 1n)), al_wrap((d + 1n)), rem), okSelf, okCnt, probe, plain);
        }
      } else if ((mapp(aa) && mapp(bb))) {
        if ((!(al_len(aa) === al_len(bb)))) {
          return [null, okSelf, okCnt];
        } else if ((al_len(aa) === 0n)) {
          return xaeEqualLoop(rem, okSelf, okCnt, probe, plain);
        } else if ((d >= 512n)) {
          return [xaeEqualDepthHit(probe), okSelf, okCnt];
        } else {
          const [r, ok2, cnt2] = xaeEqualMapEntries(aa, bb, xaeEqualMapKeyOrder(mapKeys(aa), null, null), al_wrap((d + 1n)), null, okSelf, okCnt, plain);
          if ((r === null)) {
            return [null, ok2, cnt2];
          } else if (al_eq(r, true)) {
            return xaeEqualLoop(rem, ok2, cnt2, probe, plain);
          } else {
            return [xaeEqualDepthHit(probe), ok2, cnt2];
          }
        }
      } else if (al_equal(aa, bb)) {
        return xaeEqualLoop(rem, okSelf, okCnt, probe, plain);
      } else {
        return [null, okSelf, okCnt];
      }
    }
  }
}

/** Avoids setting up an equality worklist for atoms, keeping the depth and NaN rules for compound values. */
// local
/** @param {boolean} plain @returns {boolean} */
function xaeEqualMode(a, b, plain) {
  if ((pairp(a) || vecp(a) || mapp(a) || pairp(b) || vecp(b) || mapp(b))) {
    const [r, _ok, _cnt] = xaeEqualLoop([cons(0n, cons(a, b))], null, 0n, null, plain);
    return al_eq(r, true);
  } else {
    return al_equal(a, b);
  }
}

/**
 * Structural equality matching AOT semantics (512-level container cap, identical operands NaN-checked at any depth,
 * order-independent map entries, raw-struct vs boxed-vec parity); uses the conservative raw-struct path when no
 * program provenance is available.
 */
/** @returns {boolean} */
function xaeEqual(a, b) {
  return xaeEqualMode(a, b, null);
}

/** Builtin handler for equal supporting raw structs, NaN maps, and DAG-safe 512-depth structural equality. */
function xaeBEqual(args, genv) {
  xaeArity2(args, "equal");
  return xaeEqualMode(head(args), head(tail(args)), xaeGenvPlainMapsP(genv));
}

/** Validates that all non-final arguments to append are proper lists. */
function xaeAppendCheckPrefix(xs) {
  if ((tail(xs) === null)) {
    return true;
  } else {
    xaeCheckProperList(head(xs), "append");
    return xaeAppendCheckPrefix(tail(xs));
  }
}

/** Checks prefix arguments for >1030-arg append calls with compiled-runtime type error parity. */
function xaeAppendChkLongRev(rxs) {
  if ((rxs === null)) {
    return true;
  } else {
    const a = head(rxs);
    if (((a === null) || pairp(a))) {
      return xaeAppendChkLongRev(tail(rxs));
    } else {
      return xaeRaise(("append expects lists, got " + xaeTypeName(a)));
    }
  }
}

/** Builtin handler for append matching compiled non-list tolerance for <=1030 args and strict checks above. */
function xaeBAppend(args, genv) {
  if ((args === null)) {
    return null;
  } else if (al_truthy(xaeLenGtP(args, 1030n))) {
    xaeAppendChkLongRev(tail(reverse(args)));
    return append(...args);
  } else {
    return append(...args);
  }
}

xaeDefB(xaeBReverse, "reverse", reverse, any);

/**
 * Computes sequence length with raw-struct unwrapping (raw structs report `nf + 1`, matching AOT) and
 * nan-map isolation for AOT length parity.
 */
/** @returns {bigint} */
function xaeLengthVal(v) {
  if (al_truthy(xaeNanMapP(v))) {
    return 0n;
  } else if (al_truthy(xaeRawStructP(v))) {
    return al_len(xaeRawStructInner(v));
  } else {
    return al_len(v);
  }
}

xaeDefB(xaeBLength, "length", xaeLengthVal, any);

/** Walks a list up to index idx, tolerating non-list tails by returning nil for out-of-range positions. */
function xaeNthWalk(idx, cur) {
  if (((idx <= 0n) || (!pairp(cur)))) {
    if (((idx === 0n) && pairp(cur))) {
      return head(cur);
    } else {
      return null;
    }
  } else {
    return xaeNthWalk((idx - 1n), tail(cur));
  }
}

/** Builtin handler for nth rejecting BigInt indices and returning nil for negative or out-of-bounds indices. */
function xaeBNth(args, genv) {
  xaeArity2(args, "nth");
  const idx = xaeExpectIdx(head(args), "nth");
  const lst = head(tail(args));
  if ((idx < 0n)) {
    return null;
  } else {
    return xaeNthWalk(idx, lst);
  }
}

/**
 * Builtin handler for polymorphic sequence indexing across plain vectors, strings (with negative index), and lists.
 * Raw structs (AOT subtags 120/152) and nan-maps fall through to nil, matching compiled `rt_elt`.
 */
function xaeBElt(args, genv) {
  xaeArity2(args, "elt");
  const seq = head(args);
  const idx = xaeExpectIdx(head(tail(args)), "elt");
  if (al_truthy(xaePlainVecP(seq))) {
    return xaeBVecRef(args, genv);
  } else if (stringp(seq)) {
    const n = al_len(seq);
    const ridx = ((idx < 0n) ? (idx + n) : idx);
    if (((ridx < 0n) || (ridx >= n))) {
      return xaeRaise("Index out of bounds");
    } else {
      return stringRef(seq, ridx);
    }
  } else {
    if ((idx < 0n)) {
      return null;
    } else {
      return xaeNthWalk(idx, seq);
    }
  }
}

/** Tail-recursively searches an alist using xae-equal, skipping non-pair entries for AOT parity. */
function xaeAssocLoop(k, xs) {
  if ((!pairp(xs))) {
    return null;
  } else if ((pairp(head(xs)) && al_truthy(xaeEqual(caar(xs), k)))) {
    return head(xs);
  } else {
    return xaeAssocLoop(k, tail(xs));
  }
}

/** Tail-recursively searches a list tail for an element matching k via xae-equal, tolerating non-list tails. */
function xaeMemberLoop(k, xs) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeEqual(head(xs), k))) {
    return xs;
  } else {
    return xaeMemberLoop(k, tail(xs));
  }
}

xaeDefB(xaeBAssoc, "assoc", xaeAssocLoop, any, any);

xaeDefB(xaeBMember, "member", xaeMemberLoop, any, any);

/** Validates that a value is an f64 float, raising a descriptive type error otherwise. */
function xaeExpectF64(v, name) {
  if (f64p(v)) {
    return v;
  } else {
    return xaeRaise(("expected an f64 value, got " + xaeTypeName(v)));
  }
}

/** Accumulates variadic integer addition while type-checking each operand. */
function xaeAddLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xaeAddLoop(tail(xs), (acc + xaeExpectInt(head(xs), "+")));
  }
}

/** Accumulates variadic f64 addition after binary float dispatch. */
function xaeF64AddLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xaeF64AddLoop(tail(xs), (acc + xaeExpectF64(head(xs), "+")));
  }
}

/** Builtin handler for + supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 addition. */
function xaeBAdd(args, genv) {
  if ((args === null)) {
    return 0n;
  } else if ((tail(args) === null)) {
    return xaeExpectInt(head(args), "+");
  } else if ((f64p(head(args)) && f64p(head(tail(args))))) {
    return xaeF64AddLoop(tail(tail(args)), (head(args) + head(tail(args))));
  } else {
    return xaeAddLoop(args, 0n);
  }
}

/** Accumulates variadic integer subtraction while type-checking each operand. */
function xaeSubLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xaeSubLoop(tail(xs), (acc - xaeExpectInt(head(xs), "-")));
  }
}

/** Accumulates variadic f64 subtraction after binary float dispatch. */
function xaeF64SubLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xaeF64SubLoop(tail(xs), (acc - xaeExpectF64(head(xs), "-")));
  }
}

/** Builtin handler for - supporting unary integer negation and variadic integer or f64 subtraction. */
function xaeBSub(args, genv) {
  if ((args === null)) {
    return xaeRaise("Arity mismatch");
  } else {
    const a0 = head(args);
    if ((tail(args) === null)) {
      return (0n - xaeExpectInt(a0, "-"));
    } else if ((f64p(a0) && f64p(head(tail(args))))) {
      return xaeF64SubLoop(tail(tail(args)), (a0 - head(tail(args))));
    } else {
      return xaeSubLoop(tail(args), xaeExpectInt(a0, "-"));
    }
  }
}

/** Accumulates variadic integer multiplication while type-checking each operand. */
function xaeMulLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xaeMulLoop(tail(xs), (acc * xaeExpectInt(head(xs), "*")));
  }
}

/** Accumulates variadic f64 multiplication after binary float dispatch. */
function xaeF64MulLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xaeF64MulLoop(tail(xs), (acc * xaeExpectF64(head(xs), "*")));
  }
}

/** Builtin handler for * supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 products. */
function xaeBMul(args, genv) {
  if ((args === null)) {
    return 1n;
  } else if ((tail(args) === null)) {
    return xaeExpectInt(head(args), "*");
  } else if ((f64p(head(args)) && f64p(head(tail(args))))) {
    return xaeF64MulLoop(tail(tail(args)), (head(args) * head(tail(args))));
  } else {
    return xaeMulLoop(args, 1n);
  }
}

/** Builtin handler for / dispatching f64 division vs exact integer division with zero-divisor error. */
function xaeBDiv(args, genv) {
  xaeArity2(args, "/");
  if ((f64p(head(args)) && f64p(head(tail(args))))) {
    return (head(args) / head(tail(args)));
  } else {
    const a = xaeExpectInt(head(args), "/");
    const b = xaeExpectInt(head(tail(args)), "/");
    if ((b === 0n)) {
      return xaeRaise("Division by zero");
    } else {
      return al_div(a, b);
    }
  }
}

/** Builtin handler for mod enforcing integer operands and raising Division by zero on 0 divisor. */
function xaeBMod(args, genv) {
  xaeArity2(args, "mod");
  const a = xaeExpectInt(head(args), "mod");
  const b = xaeExpectInt(head(tail(args)), "mod");
  if ((b === 0n)) {
    return xaeRaise("Division by zero");
  } else {
    return al_mod(a, b);
  }
}

/** Defines a comparator that uses IEEE semantics for two f64s and integer guards otherwise. */
// macro
function xaeDefBNumCmp(fname, bname, intOp, f64Op) {
  return [sym("def"), fname, [sym("args#"), sym("genv#")], [sym("xae-arity2"), sym("args#"), bname], [sym("let"), [[sym("a#"), [sym("car"), sym("args#")]], [sym("b#"), [sym("cadr"), sym("args#")]]], [sym("if"), [sym("and"), [sym("f64p"), sym("a#")], [sym("f64p"), sym("b#")]], [f64Op, sym("a#"), sym("b#")], [intOp, [sym("xae-expect-int"), sym("a#"), bname], [sym("xae-expect-int"), sym("b#"), bname]]]]];
}

xaeDefBNumCmp(xaeBLt, "<", Lt, f64Lt);

xaeDefBNumCmp(xaeBGt, ">", Gt, f64Gt);

xaeDefB(xaeBLe, "<=", LtEq, int, int);

xaeDefB(xaeBGe, ">=", GtEq, int, int);

xaeDefBNumCmp(xaeBNumEq, "=", Eq, f64Eq);

xaeDefB(xaeBStringLength, "string-length", len, str);

xaeDefBRef(xaeBStringRef, "string-ref", str, idx, len, stringRef);

xaeDefB(xaeBSubstring, "substring", sub, str, idx, idx);

/** Builtin handler for string-append using compiler-parity >1030-arg diagnostics and bytes-concat. */
function xaeBStringAppend(args, genv) {
  if (al_truthy(xaeLenGtP(args, 1030n))) {
    xaeCheckStrListLong(args);
  } else {
    xaeCheckStrList(args, "string-append");
  }
  return bytesConcat(args);
}

xaeDefB(xaeBSha256, "sha256", sha256, str);

xaeDefB(xaeBHmacSha256, "hmac-sha256", hmacSha256, str, str);

/** Builtin handler for zero-copy bytes-sha256-slice(hdr, data, off, len) matching compiled runtime checks. */
function xaeBBytesSha256Slice(args, genv) {
  if ((!(al_len(args) === 4n))) {
    xaeRaise("bytes-sha256-slice expects 4 arguments");
  }
  const hdr = nth(0n, args);
  const data = nth(1n, args);
  const off = nth(2n, args);
  const slen = nth(3n, args);
  if ((!(stringp(hdr) && stringp(data)))) {
    xaeRaise("Runtime type error: bytes-sha256-slice expects str");
  }
  if ((!(al_truthy(fixnump(off)) && al_truthy(fixnump(slen))))) {
    xaeRaise("Runtime type error: bytes-sha256-slice expects i64");
  }
  return bytesSha256Slice(hdr, data, off, slen);
}

xaeDefB(xaeBStringDowncase, "string-downcase", stringDowncase, str);

xaeDefB(xaeBCharCode, "char-code", charCode, str);

xaeDefB(xaeBStringToSymbol, "string-to-symbol", sym, str);

/** Builtin handler for symbol-to-string mapping nil to "nil" and rejecting non-symbols with Runtime type error. */
function xaeBSymbolToString(args, genv) {
  const x = xaeArity1(args, "symbol-to-string");
  if ((x === null)) {
    return "nil";
  } else if (symbolp(x)) {
    return al_str(x);
  } else {
    return xaeRaise("Runtime type error");
  }
}

xaeDefB(xaeBStringToNumber, "string-to-number", int, str);

xaeDefB(xaeBNumberToString, "number-to-string", str, int);

xaeDefBRef(xaeBCharCodeAt, "char-code-at", str, idx, len, at);

/** Builtin handler for string-eq-at returning nil for negative or BigInt offsets instead of trapping. */
function xaeBStringEqAt(args, genv) {
  xaeArity3(args, "string-eq-at");
  const s = xaeExpectStr(head(args), "string-eq-at");
  const pat = xaeExpectStr(nth(2n, args), "string-eq-at");
  const off = xaeExpectInt(head(tail(args)), "string-eq-at");
  if (((off < 0n) || (!al_truthy(xaeFix61p(off))))) {
    return null;
  } else {
    return stringEqAt(s, off, pat);
  }
}

/** Builtin handler for string-find rejecting BigInt start indices and clamping negative starts to 0. */
function xaeBStringFind(args, genv) {
  xaeArity3(args, "string-find");
  const s = xaeExpectStr(head(args), "string-find");
  const pat = xaeExpectStr(head(tail(args)), "string-find");
  const st = xaeExpectIdx(nth(2n, args), "string-find");
  const rst = ((st < 0n) ? 0n : st);
  return stringFind(s, pat, rst);
}

/** Validates a proper list of strings for string-join and bytes-concat with compiler-parity errors. */
function xaeCheckJoinList(xs) {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if (stringp(head(xs))) {
      return xaeCheckJoinList(tail(xs));
    } else {
      return xaeRaise("Expected string");
    }
  } else {
    return xaeRaise("Expected pair");
  }
}

/** Builtin handler for string-join checking separator and string-list types before delegating natively. */
function xaeBStringJoin(args, genv) {
  xaeArity2(args, "string-join");
  const xs = head(args);
  const sep = head(tail(args));
  if ((!stringp(sep))) {
    return xaeRaise("Expected string");
  } else {
    xaeCheckJoinList(xs);
    return stringJoin(xs, sep);
  }
}

xaeDefB(xaeBStrbufNew, "strbuf-new", strbufNew, any);

xaeDefB(xaeBStrbufp, "strbufp", strbufp, any);

xaeDefB(xaeBStrbufLen, "strbuf-len", strbufLen, any);

xaeDefB(xaeBStrbufPushByte, "strbuf-push-byte!", strbufPushByteBang, any, any);

xaeDefB(xaeBStrbufPushStr, "strbuf-push-str!", strbufPushStrBang, any, any);

xaeDefB(xaeBStrbufPushI64, "strbuf-push-i64!", strbufPushI64Bang, any, any);

xaeDefB(xaeBStrbufToStr, "strbuf-to-str", strbufToStr, any);

xaeDefB(xaeBStrbufClear, "strbuf-clear!", strbufClearBang, any);

xaeDefB(xaeBStrbufPushBackref, "strbuf-push-backref!", strbufPushBackrefBang, any, any, any);

/** Delegate span validation and copy-on-write to the native shared append. */
// local
/** @param {readonly unknown[]} args @param {unknown} genv @returns {Strbuf} */
function xaeBStrbufPushSlice(args, genv) {
  xaeArity4(args, "strbuf-push-slice!");
  return strbufPushSliceBang(head(args), head(tail(args)), nth(2n, args), nth(3n, args));
}

/** Builtin handler for funcall enforcing >=1 argument and tail-applying the target callable. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeBFuncall(args, genv) {
  if ((args === null)) {
    return xaeRaiseArityMin("funcall", 1n, 0n);
  } else {
    return xaeApplyTail(head(args), tail(args), genv);
  }
}

/** Builtin handler for apply flattening prefix args with the final list under the 1030-arg limit. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeBApply(args, genv) {
  if (((args === null) || (tail(args) === null))) {
    return xaeRaiseArityMin("apply", 2n, xaeProperListLenLoop(args, 0n));
  } else {
    return xaeApplyTail(head(args), xaeFlattenApplyArgs(head(args), tail(args), null, 0n), genv);
  }
}

/** Builtin handler for read-file verifying file existence via sys-stat before reading bytes. */
/** @caps !fs-ro */
function xaeBReadFile(args, genv) {
  const p = xaeExpectStr(xaeArity1(args, "read-file"), "read-file");
  if ((sysStat(p) === null)) {
    return xaeRaise(("read-file failed: " + p));
  } else {
    return readFile(p);
  }
}

xaeDefBCap(xaeBWriteFile, "write-file", Bangfs, writeFile, str, str);

xaeDefBCap(xaeBWriteStdout, "write-stdout", Bangio, writeStdout, str);

xaeDefBCap(xaeBAppendFile, "append-file", Bangfs, appendFile, str, str);

xaeDefBCap(xaeBReadLine, "read-line", Bangio, readLine);

xaeDefBCap(xaeBCliArgs, "cli-args", Bangio, cliArgs);

xaeDefB(xaeBFormatSexp, "format-sexp", xaeFormatSexp, any);

xaeDefB(xaeBFormatProgram, "format-program", xaeFormatProgram, any);

/** Builtin handler for parse-lisp wrapping reader errors via xae-raise-nonl for compiled xa-try parity. */
function xaeBParseLisp(args, genv) {
  const src = xaeExpectStr(xaeArity1(args, "parse-lisp"), "parse-lisp");
  const res = (() => {
    try {
      return cons(xaeOkSentinel, xaeParseLisp(src));
    } catch (_rv) {
      return _rv;
    }
  })();
  if ((pairp(res) && al_eq(head(res), xaeOkSentinel))) {
    return tail(res);
  } else {
    return xaeRaiseNonl(xaeErrText(tail(res)));
  }
}

/** Builtin handler for pure try-parse-lisp returning #(ok forms) or #(err msg) without !try. */
function xaeBTryParseLisp(args, genv) {
  const src = xaeExpectStr(xaeArity1(args, "try-parse-lisp"), "try-parse-lisp");
  const res = (() => {
    try {
      return cons(xaeOkSentinel, xaeParseLisp(src));
    } catch (_rv) {
      return _rv;
    }
  })();
  if ((pairp(res) && al_eq(head(res), xaeOkSentinel))) {
    return [sym("ok"), tail(res)];
  } else {
    return [sym("err"), xaeErrText(tail(res))];
  }
}

/** Private stdlib twin of `try-parse-lisp` (reserved by the compiler; lib/result.aln's parse-lisp-result calls it). */
function xaeBXaStdParseLispTry(args, genv) {
  return xaeBTryParseLisp(args, genv);
}

/** Formats print/print-err/error arguments space-separated (strings unquoted) and tracks the last value. */
function xaeFmtPrintItems(args, acc, last) {
  if ((args === null)) {
    return cons(stringJoin(reverse(acc), " "), last);
  } else {
    const x = head(args);
    const s = (stringp(x) ? x : xaeFormatSexp(x));
    return xaeFmtPrintItems(tail(args), cons(s, acc), x);
  }
}

/** Builtin handler for print writing space-separated formatted args to stdout and returning the last value. */
/** @caps !io */
function xaeBPrint(args, genv) {
  const res = xaeFmtPrintItems(args, null, null);
  print(head(res));
  return tail(res);
}

/** Builtin handler for print-err writing space-separated formatted args to stderr and returning the last value. */
/** @caps !io */
function xaeBPrintErr(args, genv) {
  const res = xaeFmtPrintItems(args, null, null);
  printErr(head(res));
  return tail(res);
}

/**
 * Builtin handler for user (error ...) raising a no-trailing-newline error matching compiled runtime output: every
 * argument joined by spaces (strings verbatim), or "error" when called with no arguments.
 */
function xaeBError(args, genv) {
  if ((args === null)) {
    return xaeRaiseNonl("error");
  } else {
    const res = xaeFmtPrintItems(args, null, null);
    return xaeRaiseNonl(head(res));
  }
}

/** Builtin handler for vec constructing an immutable vector from arbitrary evaluated arguments. */
function xaeBVec(args, genv) {
  return vec(...args);
}

/** Returns the visible element count of a plain boxed vec or genuine raw-struct wrapper. */
/** @param {readonly unknown[]} v @returns {bigint} */
function xaeVecLenVal(v) {
  return al_len(xaeVecUnwrap(v));
}

/** Reads slot idx from a plain boxed vec or genuine raw-struct wrapper. */
/** @param {readonly unknown[]} v @param {bigint} idx */
function xaeVecRefVal(v, idx) {
  return al_at(xaeVecUnwrap(v), idx);
}

xaeDefBRef(xaeBVecRef, "vec-ref", vec, cidx, xaeVecLenVal, xaeVecRefVal);

/** Builtin handler for vec-set matching AOT raw-struct preservation on representable field writes and widening to boxed vec otherwise. */
function xaeBVecSet(args, genv) {
  xaeArity3(args, "vec-set");
  const v = xaeExpectVec(head(args), "vec-set");
  const idx = xaeExpectCidx(head(tail(args)), "vec-set");
  const val = nth(2n, args);
  const isRaw = xaeRawStructP(v);
  const iv = (al_truthy(isRaw) ? xaeRawStructInner(v) : v);
  const ridx = xaeCheckedRelativeIndex(idx, al_len(iv), null);
  const nv = mapPut(iv, ridx, val);
  if (al_truthy(isRaw)) {
    const rk = xaeRawStructRkind(v);
    if (((ridx > 0n) &&
      ((al_eq(rk, sym("raw-i64")) && al_truthy(xaeFix64p(val))) ||
        (al_eq(rk, sym("raw-f64")) && f64p(val))))) {
      return xaeMakeRawStruct(rk, nv);
    } else {
      return nv;
    }
  } else {
    return nv;
  }
}

xaeDefB(xaeBVecLen, "vec-len", xaeVecLenVal, vec);

xaeDefB(xaeBVecp, "vecp", xaeVecp, any);

xaeDefB(xaeBMakeMap, "make-map", map);

/**
 * Shares the certified HAMT lookup between direct and first-class calls.
 * Uncertified programs can receive opaque raw keys even without a local raw type declaration.
 */
// local
/** @param {readonly unknown[]} genv */
function xaeMapGetMode(m, k, genv) {
  const checked = xaeExpectMap(m, "map-get");
  const plain = xaeGenvPlainMapsP(genv);
  if ((al_truthy(plain) && (!al_truthy(xaeNanMapP(checked))))) {
    return al_map_get_or(checked, k, null);
  } else {
    return xaeMapGetEq(checked, k, null, plain);
  }
}

/** Validates map-get arity before routing to the shared mode-aware key lookup. */
function xaeBMapGet(args, genv) {
  xaeArity2(args, "map-get");
  return xaeMapGetMode(head(args), head(tail(args)), genv);
}

/** Preserves special key representation while allowing certified plain maps to use native HAMT updates. */
// local
/** @param {readonly unknown[]} genv */
function xaeBMapPut(args, genv) {
  xaeArity3(args, "map-put");
  return xaeMapPutEq(xaeExpectMap(head(args), "map-put"), head(tail(args)), nth(2n, args), xaeGenvPlainMapsP(genv));
}

/** Deletes a key, retaining NaN-key behavior and raw-key equivalence when applicable. */
// local
/** @param {readonly unknown[]} genv */
function xaeBMapDel(args, genv) {
  xaeArity2(args, "map-del");
  return xaeMapDelEq(xaeExpectMap(head(args), "map-del"), head(tail(args)), xaeGenvPlainMapsP(genv));
}

/** Distinguishes a stored nil from a missing key in either map representation. */
// local
/** @param {readonly unknown[]} genv @returns {boolean} */
function xaeBMapHas(args, genv) {
  xaeArity2(args, "map-has");
  return xaeMapHasEq(xaeExpectMap(head(args), "map-has"), head(tail(args)), xaeGenvPlainMapsP(genv));
}

xaeDefB(xaeBMapLen, "map-len", xaeMapLenVal, map);

/** Tests whether a key value contains any nested raw-struct wrapper (DAG-safe via an eq-identity table). */
/** @param {readonly unknown[]} stk @param {ReadonlyMap<unknown, unknown>} seen @returns {boolean} */
function xaeValHasRawLoop(stk, seen) {
  if ((stk === null)) {
    return null;
  } else {
    const item = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaeRawStructP(item))) {
      return true;
    } else if ((pairp(item) || vecp(item) || mapp(item))) {
      if (al_truthy(xaeEqtHas(seen, item))) {
        return xaeValHasRawLoop(rem, seen);
      } else {
        const ns = xaeEqtAdd(seen, item);
        if (al_truthy(xaeNanMapP(item))) {
          const base = xaeNanMapBase(item);
          const s1 = xaePushEntriesWork(xaeNanMapEntries(item), rem);
          const s2 = xaePushMapWork(base, mapKeys(base), s1);
          return xaeValHasRawLoop(s2, ns);
        } else if (pairp(item)) {
          return xaeValHasRawLoop(cons(head(item), cons(tail(item), rem)), ns);
        } else if (vecp(item)) {
          return xaeValHasRawLoop(xaePushVecWork(item, al_wrap((al_len(item) - 1n)), rem), ns);
        } else {
          return xaeValHasRawLoop(xaePushMapWork(item, mapKeys(item), rem), ns);
        }
      }
    } else {
      return xaeValHasRawLoop(rem, seen);
    }
  }
}

/** Recursively unwraps raw-struct wrappers inside a vector for canonical map-keys sorting (DAG-safe). */
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @param {readonly unknown[]} acc @param {ReadonlyMap<unknown, unknown>} memo */
function xaeUnwrapRawVec(v, i, n, acc, memo) {
  if ((i >= n)) {
    return [vec(...reverse(acc)), memo];
  } else {
    const [ue, m1] = xaeUnwrapRawGo(al_at(v, i), memo);
    return xaeUnwrapRawVec(v, al_wrap((i + 1n)), n, cons(ue, acc), m1);
  }
}

/** Recursively unwraps raw-struct wrappers inside a host map for canonical map-keys sorting (DAG-safe). */
/** @param {ReadonlyMap<unknown, unknown>} m @param {readonly unknown[]} ks @param {ReadonlyMap<unknown, unknown>} acc @param {ReadonlyMap<unknown, unknown>} memo */
function xaeUnwrapRawMap(m, ks, acc, memo) {
  if ((ks === null)) {
    return [acc, memo];
  } else {
    const k = head(ks);
    const [uk, m1] = xaeUnwrapRawGo(k, memo);
    const [uv, m2] = xaeUnwrapRawGo((m.get(k) ?? null), m1);
    return xaeUnwrapRawMap(m, tail(ks), mapPut(acc, uk, uv), m2);
  }
}

/** Inserts unwrapped (key . val) entries from a nan-map into a host map for canonical map-keys sorting. */
/** @param {readonly unknown[]} entries @param {ReadonlyMap<unknown, unknown>} acc @param {ReadonlyMap<unknown, unknown>} memo */
function xaeUnwrapRawEntries(entries, acc, memo) {
  if ((entries === null)) {
    return [acc, memo];
  } else {
    const e = head(entries);
    const [uk, m1] = xaeUnwrapRawGo(head(e), memo);
    const [uv, m2] = xaeUnwrapRawGo(tail(e), m1);
    return xaeUnwrapRawEntries(tail(entries), mapPut(acc, uk, uv), m2);
  }
}

/**
 * Recursively unwraps raw-struct and nan-map wrappers into plain host containers for sort comparison,
 * memoizing by pointer identity in an eq-identity table so shared DAG nodes are rebuilt exactly once.
 */
/** @param {ReadonlyMap<unknown, unknown>} memo */
function xaeUnwrapRawGo(v, memo) {
  if ((!(pairp(v) || vecp(v) || mapp(v)))) {
    return [v, memo];
  } else {
    const hit = xaeEqtGet(memo, v);
    if ((!(hit === null))) {
      return [tail(hit), memo];
    } else {
      const [res, m1] = (al_truthy(xaeRawStructP(v)) ? xaeUnwrapRawGo(xaeRawStructInner(v), memo) : (al_truthy(xaeNanMapP(v)) ? (() => {
  const base = xaeNanMapBase(v);
  const [ub, m0] = xaeUnwrapRawMap(base, mapKeys(base), new Map(), memo);
  return xaeUnwrapRawEntries(xaeNanMapEntries(v), ub, m0);
})() : (pairp(v) ? (() => {
  const [ua, m0] = xaeUnwrapRawGo(head(v), memo);
  const [ud, ma] = xaeUnwrapRawGo(tail(v), m0);
  return [((al_eq(ua, head(v)) && al_eq(ud, tail(v))) ? v : cons(ua, ud)), ma];
})() : (vecp(v) ? xaeUnwrapRawVec(v, 0n, al_len(v), null, memo) : xaeUnwrapRawMap(v, mapKeys(v), new Map(), memo)))));
      return [res, xaeEqtPut(m1, v, res)];
    }
  }
}

/** Recursively unwraps raw-struct wrappers to their inner boxed vectors for canonical sort comparison only. */
function xaeUnwrapRawDeep(v) {
  const [res, _m] = xaeUnwrapRawGo(v, xaeEqtNew());
  return res;
}

/** Decorates each key with (xa-std-deco (xae-unwrap-raw-deep k)) while retaining original key identity. */
/** @param {readonly unknown[]} ks @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeDecoKeysLoop(ks, acc) {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xaeDecoKeysLoop(tail(ks), cons(cons(xaStdDeco(xaeUnwrapRawDeep(k)), k), acc));
  }
}

/** Merges two ascending decorated-key runs using xa-std-dcmp on their unwrapped sort decorations. */
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeRawMsMerge(a, b, acc) {
  if ((a === null)) {
    return append(reverse(acc), b);
  } else if ((b === null)) {
    return append(reverse(acc), a);
  } else if ((xaStdDcmp(head(head(a)), head(head(b))) <= 0n)) {
    return xaeRawMsMerge(tail(a), b, cons(head(a), acc));
  } else {
    return xaeRawMsMerge(a, tail(b), cons(head(b), acc));
  }
}

/** Performs one bottom-up merge pass over decorated-key runs. */
/** @param {readonly unknown[]} runs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeRawMsPass(runs, acc) {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaeRawMsPass(tail(tail(runs)), cons(xaeRawMsMerge(head(runs), head(tail(runs)), null), acc));
  }
}

/** Iterates bottom-up merge passes until one sorted run remains, returning the original keys. */
/** @param {readonly unknown[]} runs @returns {readonly unknown[]} */
function xaeRawMsLoop(runs) {
  if ((tail(runs) === null)) {
    return xaeRawUndeco(head(runs), null);
  } else {
    return xaeRawMsLoop(xaeRawMsPass(runs, null));
  }
}

/** Strips sort decorations from a sorted (deco . orig-key) list while preserving original key order. */
/** @param {readonly unknown[]} xs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeRawUndeco(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaeRawUndeco(tail(xs), cons(tail(head(xs)), acc));
  }
}

/** Wraps each decorated entry as a singleton run for bottom-up merge sort. */
/** @param {readonly unknown[]} xs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeRawSingles(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaeRawSingles(tail(xs), cons([head(xs)], acc));
  }
}

/** Prepends entry keys from a nan-map entry list onto an existing key list. */
/** @param {readonly unknown[]} entries @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaePrependEntryKeys(entries, acc) {
  if ((entries === null)) {
    return acc;
  } else {
    return xaePrependEntryKeys(tail(entries), cons(head(head(entries)), acc));
  }
}

/** Returns map keys in canonical AOT order, handling nan-maps and sorting raw-struct keys by unwrapped vector form. */
/** @param {boolean} plain @returns {readonly unknown[]} */
function xaeMapKeys(m, plain) {
  if (al_truthy(xaeNanMapP(m))) {
    const ks = xaePrependEntryKeys(xaeNanMapEntries(m), mapKeys(xaeNanMapBase(m)));
    if (((ks === null) || (tail(ks) === null))) {
      return ks;
    } else {
      return xaeRawMsLoop(xaeRawSingles(xaeDecoKeysLoop(ks, null), null));
    }
  } else {
    const ks = mapKeys(m);
    if ((al_truthy(plain) ||
      (ks === null) ||
      (tail(ks) === null) ||
      (!(al_truthy(xaeValHasRawLoop(ks, xaeEqtNew())))))) {
      return ks;
    } else {
      return xaeRawMsLoop(xaeRawSingles(xaeDecoKeysLoop(ks, null), null));
    }
  }
}

/** Returns native canonical keys directly if no raw wrapper can change their order. */
// local
/** @param {readonly unknown[]} genv @returns {readonly unknown[]} */
function xaeBMapKeys(args, genv) {
  return xaeMapKeys(xaeExpectMap(xaeArity1(args, "map-keys"), "map-keys"), xaeGenvPlainMapsP(genv));
}

xaeDefB(xaeBMapp, "mapp", xaeMapp, any);

xaeDefB(xaeBBytesByte, "bytes-byte", bytesByte, int);

xaeDefB(xaeBBytesU32, "bytes-u32", bytesU32, int);

xaeDefB(xaeBBytesU64, "bytes-u64", bytesU64, int);

/** Builtin handler for bytes-concat validating a proper list of byte strings before concatenating. */
function xaeBBytesConcat(args, genv) {
  const xs = xaeArity1(args, "bytes-concat");
  xaeCheckJoinList(xs);
  return bytesConcat(xs);
}

/** Check byte offsets before inspecting the patch value, matching native type and bounds errors. */
function xaeBBytesPatchU32(args, genv) {
  xaeArity3(args, "bytes-patch-u32");
  const s = xaeExpectStr(head(args), "bytes-patch-u32");
  const off = head(tail(args));
  if (((!(numberp(off) && al_truthy(xaeFix61p(off)))) || (off < 0n) || ((off + 4n) > al_len(s)))) {
    return xaeRaise("Index out of bounds");
  } else {
    return bytesPatchU32(s, off, al_mod(xaeExpectInt(nth(2n, args), "bytes-patch-u32"), 4294967296n));
  }
}

xaeDefBCap(xaeBBytesWriteFile, "bytes-write-file", Bangfs, bytesWriteFile, str, str, idx);

xaeDefBBytesAt(xaeBBytesU32At, "bytes-u32-at", 4n, bytesU32At);

xaeDefBBytesAt(xaeBBytesU64At, "bytes-u64-at", 8n, bytesU64At);

xaeDefB(xaeBFxAdd, "fx+", fxPlus, idx, idx);

/** Builtin handler for fx- supporting both unary negation and binary 61-bit fixnum subtraction. */
function xaeBFxSub(args, genv) {
  if ((pairp(args) && (tail(args) === null))) {
    return al_wrap((-(xaeExpectIdx(head(args), "fx-"))));
  } else if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    return al_wrap((xaeExpectIdx(head(args), "fx-") - xaeExpectIdx(head(tail(args)), "fx-")));
  } else {
    return xaeRaise("Arity mismatch");
  }
}

xaeDefB(xaeBFxMul, "fx*", fxStar, idx, idx);

/** Defines a fixnum division operation that validates both types before testing for zero. */
// macro
function xaeDefBFxDivisor(fname, bname, op) {
  return [sym("def"), fname, [sym("args#"), sym("genv#")], [sym("xae-arity2"), sym("args#"), bname], [sym("let"), [[sym("a#"), [sym("xae-expect-idx"), [sym("car"), sym("args#")], bname]], [sym("b#"), [sym("xae-expect-idx"), [sym("cadr"), sym("args#")], bname]]], [sym("if"), [sym("fx="), sym("b#"), 0n], [sym("xae-raise"), "Division by zero"], [op, sym("a#"), sym("b#")]]]];
}

xaeDefBFxDivisor(xaeBFxDiv, "fx/", fxDiv);

xaeDefBFxDivisor(xaeBFxMod, "fxmod", fxmod);

xaeDefB(xaeBFxLt, "fx<", fxLt, idx, idx);

xaeDefB(xaeBFxGt, "fx>", fxGt, idx, idx);

xaeDefB(xaeBFxLe, "fx<=", fxLtEq, idx, idx);

xaeDefB(xaeBFxGe, "fx>=", fxGtEq, idx, idx);

xaeDefB(xaeBFxEq, "fx=", fxEq, idx, idx);

xaeDefB(xaeBFxand, "fxand", fxand, idx, idx);

xaeDefB(xaeBFxor, "fxor", fxor, idx, idx);

xaeDefB(xaeBFxxor, "fxxor", fxxor, idx, idx);

xaeDefB(xaeBFxshl, "fxshl", fxshl, idx, idx);

xaeDefB(xaeBFxshr, "fxshr", fxshr, idx, idx);

/** Raises spawn's argument-list error with the improper tail's type, as both compiled runtimes report it (like apply). */
function xaeCheckSpawnArgs(xs) {
  if ((xs === null)) {
    return null;
  } else if (pairp(xs)) {
    return xaeCheckSpawnArgs(tail(xs));
  } else {
    return xaeRaise(("spawn: expected proper list, got " + xaeTypeName(xs)));
  }
}

/** Builtin handler for spawn snapshotting callable and genv to launch a real OS-thread actor running xae-actor-entry. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeBSpawn(args, genv) {
  xaeArity2(args, "spawn");
  const fn = head(args);
  const aList = head(tail(args));
  if (((!al_truthy(functionp(fn))) || al_truthy(xaeFuturep(fn)))) {
    return xaeRaise("Not callable");
  } else {
    xaeCheckSpawnArgs(aList);
    xaeCheckPure(aList, "spawn");
    const fnSnap = xaeSnapFn(fn);
    const genvSnap = xaeSnapGenv(genv);
    return spawn(xaeActorEntry, [fnSnap, xaeWirePack(aList), genvSnap, self()]);
  }
}

xaeDefBCap(xaeBSelf, "self", Bangactors, self);

xaeDefB(xaeBPidp, "pidp", pidp, any);

/** Builtin handler for make-pid validating unsigned 32-bit node and local actor ids before constructing a pid. */
/** @caps !net */
function xaeBMakePid(args, genv) {
  xaeArity2(args, "make-pid");
  const nid = head(args);
  const lid = head(tail(args));
  if (((!numberp(nid)) ||
    (!numberp(lid)) ||
    (nid < 0n) ||
    (lid < 0n) ||
    (nid > 4294967295n) ||
    (lid > 4294967295n))) {
    return xaeRaise("make-pid expects node and local ids in 0..4294967295");
  } else {
    return makePid(nid, lid);
  }
}

/**
 * Builtin handler for send enforcing pure payload immutability and connected-peer checks for remote nodes. Node 0 is
 * the runtime's local alias (pids minted before node-listen keep it), so it never needs a connected peer.
 */
/** @caps !actors */
function xaeBSend(args, genv) {
  xaeArity2(args, "send");
  const pid = xaeExpectPid(head(args), "send");
  const msg = head(tail(args));
  xaeCheckPure(msg, "send");
  if ((!al_truthy(xaeGenvIsChild(genv)))) {
    const tnid = xaePidNodeId(pid);
    const lnid = xaePidNodeId(self());
    if (((!(tnid === lnid)) && (!(tnid === 0n)) && (!xaeGenvPeers(genv).has(tnid)))) {
      xaeRaise(("send: remote node " + al_str(tnid) + " is not connected"));
    }
  }
  return send(pid, xaeWirePack(msg));
}

/** Builtin handler for recv pulling from the selective-receive stash or blocking on the actor mailbox. */
/** @caps !actors */
function xaeBRecv(args, genv) {
  xaeArity0(args, "recv");
  return xaeRecvLoop(genv);
}

/** Builtin handler for recv-timeout rejecting BigInt timeouts and draining the stash before waiting. */
/** @caps !actors */
function xaeBRecvTimeout(args, genv) {
  const ms = xaeExpectInt(xaeArity1(args, "recv-timeout"), "recv-timeout");
  if (al_truthy(xaeFix61p(ms))) {
    return xaeRecvTimeoutLoop(ms, genv);
  } else {
    return xaeRaise("Expected integer");
  }
}

xaeDefBCap(xaeBMonitor, "monitor", Bangactors, monitor, pid);

/**
 * Security: the interpreter delegates to the host runtime's node-listen / node-connect, so it speaks the identical
 * authenticated transport: 127.0.0.1-only bind (opt-in ALIEN_NODE_BIND), mandatory env ALIEN_NODE_COOKIE (>= 16 bytes)
 * and the mutual HMAC-SHA256 challenge-response handshake (the cookie never crosses the wire) before any frame
 * (see src/xa_air_rt_w2_par.aln); sha256 / hmac-sha256 are the same host builtins.
 */
/** @caps !net */
function xaeBNodeListen(args, genv) {
  xaeArity2(args, "node-listen");
  const nid = xaeExpectInt(head(args), "node-listen");
  const port = xaeExpectInt(head(tail(args)), "node-listen");
  if (((nid < 0n) || (port < 0n) || (port > 65535n))) {
    return xaeRaise("node-listen expects valid node-id and port 0..65535");
  } else {
    const r = nodeListen(nid, port);
    return [r, xaeGenvWithNode(genv, nid)];
  }
}

/** Builtin handler for node-connect validating peer id/port, opening authenticated TCP link, and recording peer in genv. */
/** @caps !net */
function xaeBNodeConnect(args, genv) {
  xaeArity3(args, "node-connect");
  const peer = xaeExpectInt(head(args), "node-connect");
  const host = xaeExpectStr(head(tail(args)), "node-connect");
  const port = xaeExpectInt(nth(2n, args), "node-connect");
  if (((peer < 0n) || (port <= 0n) || (port > 65535n))) {
    return xaeRaise("node-connect expects valid peer-node-id and port 1..65535");
  } else {
    const r = nodeConnect(peer, host, port);
    return [r, xaeGenvWithPeers(genv, mapPut(xaeGenvPeers(genv), peer, true))];
  }
}

/** Checks whether an ASCII byte code is a valid leading identifier character (A-Z, a-z, _). */
function xaeModAlphaP(c) {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    ((al_bool((c >= 97n)) && al_bool((c <= 122n))) || al_bool((c === 95n)))
  );
}

/** Checks whether an ASCII byte code is valid inside a module/alias segment (alphanumeric, _, -). */
function xaeModRestP(c) {
  return al_or(
    xaeModAlphaP(c),
    () => ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 45n)))
  );
}

/** Scans remaining bytes of a module alias segment to ensure all match xae-mod-rest-p. */
function xaeModValidSegLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaeModRestP(al_at(s, i)))) {
    return xaeModValidSegLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Validates a single 1..64 char module alias identifier starting with an ASCII letter or underscore. */
function xaeModValidSegP(s) {
  return (
    stringp(s)
      ? (
        (al_len(s) >= 1n)
          ? (
            (al_len(s) <= 64n)
              ? (al_truthy(xaeModAlphaP(al_at(s, 0n))) ? xaeModValidSegLoop(s, 1n, al_len(s)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Validates dot-separated module path segments (at most 8 segments, each starting with alpha/_). */
function xaeModValidNameLoop(s, i, n, dotstart, segCnt) {
  if ((i >= n)) {
    return (al_bool((i > dotstart)) && al_bool((segCnt <= 8n)));
  } else {
    const c = al_at(s, i);
    if ((c === 46n)) {
      if (((i === dotstart) || (segCnt >= 8n))) {
        return null;
      } else {
        return xaeModValidNameLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), al_wrap((segCnt + 1n)));
      }
    } else if ((i === dotstart)) {
      if (al_truthy(xaeModAlphaP(c))) {
        return xaeModValidNameLoop(s, al_wrap((i + 1n)), n, dotstart, segCnt);
      } else {
        return null;
      }
    } else if (al_truthy(xaeModRestP(c))) {
      return xaeModValidNameLoop(s, al_wrap((i + 1n)), n, dotstart, segCnt);
    } else {
      return null;
    }
  }
}

/** Validates a dotted module name (1..64 bytes, 1..8 valid segments) for AOT module parity. */
function xaeModValidNameP(s) {
  return (
    stringp(s)
      ? (
        (al_len(s) >= 1n)
          ? ((al_len(s) <= 64n) ? xaeModValidNameLoop(s, 0n, al_len(s), 0n, 1n) : null)
          : null
      )
      : null
  );
}

/** Finds the byte index of the rightmost '/' in a string, or -1 if unqualified. */
/** @param {string} s @param {bigint} i @param {bigint} last @returns {bigint} */
function xaeModLastSlash(s, i, last) {
  if ((i >= al_len(s))) {
    return last;
  } else {
    return xaeModLastSlash(s, al_wrap((i + 1n)), ((al_at(s, i) === 47n) ? i : last));
  }
}

/**
 * Base name of a possibly module-qualified lowercase name: everything after the last `/`. A trait declared
 * inside `(module m ...)` is named `m/Ord` and its methods `m/cmp`, while the one method they describe, and
 * every generated helper name derived from it, keeps the base name `cmp`.
 */
/** @param {string} nm @returns {string} */
function xaeBaseName(nm) {
  const sl = xaeModLastSlash(nm, 0n, -1n);
  if ((sl < 0n)) {
    return nm;
  } else {
    return al_sub(nm, al_wrap((sl + 1n)), al_len(nm));
  }
}

/** Module a qualified lowercase name belongs to, or nil for an unqualified one. */
/** @param {string} nm */
function xaeNameMod(nm) {
  const sl = xaeModLastSlash(nm, 0n, -1n);
  if ((sl <= 0n)) {
    return null;
  } else {
    return al_sub(nm, 0n, sl);
  }
}

/**
 * Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
 * gives a declaration written inside `(module ...)`: a valid module name, one `/`, and a non-empty base name.
 */
/** @param {string} nm @returns {boolean} */
function xaeQualNameOkP(nm) {
  const sl = xaeModLastSlash(nm, 0n, -1n);
  if ((al_len(nm) === 0n)) {
    return null;
  } else if ((sl < 0n)) {
    return true;
  } else if (((sl === 0n) || (sl === al_wrap((al_len(nm) - 1n))))) {
    return null;
  } else if ((stringFind(al_sub(nm, 0n, sl), "/", 0n) >= 0n)) {
    return null;
  } else {
    return xaeModValidNameP(al_sub(nm, 0n, sl));
  }
}

/** Fast-path check testing whether a top-level form list contains any module or import declarations. */
/** @param {readonly unknown[]} forms @returns {boolean} */
function xaeModHasFormsP(forms) {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "module") || al_equal(hn, "import"))) {
        return true;
      } else {
        return xaeModHasFormsP(tail(forms));
      }
    } else {
      return xaeModHasFormsP(tail(forms));
    }
  }
}

/** Validates a module-local identifier symbol, rejecting any '/' character and returning lowercase text. */
/** @param {string} what @returns {string} */
function xaeModCheckNoSlashSym(sym_2, what) {
  if ((!symbolp(sym_2))) {
    return xaeRaise(("Module error: expected identifier for " + what));
  } else {
    const s = al_str(sym_2);
    if ((stringFind(s, "/", 0n) >= 0n)) {
      return xaeRaise(("Module error: identifier cannot contain '/': " + s));
    } else {
      return stringDowncase(s);
    }
  }
}

/**
 * Registers generated struct field accessors (S-f) and updaters (S-with-f) in a module's local def table, stopping at
 * an improper tail so the expanded struct's field validator reports it (as the compiler does).
 */
/** @param {string} nstr @param {unknown} fields @param {XaeStrSet} defmap @returns {XaeStrSet} */
function xaeModAddStructDefs(nstr, fields, defmap) {
  if ((!pairp(fields))) {
    return defmap;
  } else {
    const f0 = head(fields);
    const fsym = (pairp(f0) ? head(f0) : f0);
    const fnm = stringDowncase(al_str(fsym));
    const d1 = mapPut(defmap, (nstr + "-" + fnm), true);
    const d2 = mapPut(d1, (nstr + "-with-" + fnm), true);
    return xaeModAddStructDefs(nstr, tail(fields), d2);
  }
}

/**
 * Registers generated ADT variant field accessors (V-f) in a module's local def table, stopping at an improper tail
 * so the expanded `data` validator reports it (as the compiler does).
 */
/** @param {string} vname @param {unknown} fspecs @param {XaeStrSet} defmap @returns {XaeStrSet} */
function xaeModAddDataVarDefs(vname, fspecs, defmap) {
  if ((!pairp(fspecs))) {
    return defmap;
  } else {
    const f0 = head(fspecs);
    const fsym = (pairp(f0) ? head(f0) : f0);
    const fnm = stringDowncase(al_str(fsym));
    return xaeModAddDataVarDefs(vname, tail(fspecs), mapPut(defmap, (vname + "-" + fnm), true));
  }
}

/**
 * Registers ADT variant constructors, predicates, accessors, and nullary/ctor tags for a module's data decl, rejecting a
 * `/` in a variant or field name (an improper variant list or field list is left to the expanded `data` validator,
 * matching the compiler).
 */
/** @param {string} tname @param {unknown} vars @param {XaeStrSet} defmap @param {ReadonlyMap<string, string>} adtset @returns {[XaeStrSet, ReadonlyMap<string, string>]} */
function xaeModAddDataVars(tname, vars, defmap, adtset) {
  if ((!pairp(vars))) {
    return cons(defmap, adtset);
  } else {
    const v = head(vars);
    const vsym = (symbolp(v) ? v : (pairp(v) ? head(v) : null));
    const vn = xaeModCheckNoSlashSym(vsym, ("variant of " + tname));
    const fspecs = (symbolp(v) ? null : tail(v));
    const _fchk = xaeModChkNoSlashNames(fspecs);
    const d1 = mapPut(mapPut(defmap, vn, true), (vn + "-p"), true);
    const d2 = xaeModAddDataVarDefs(vn, fspecs, d1);
    const a1 = mapPut(adtset, vn, ((fspecs === null) ? sym("nullary") : sym("ctor")));
    return xaeModAddDataVars(tname, tail(vars), d2, a1);
  }
}

/** Collects validated lowercase symbol names from an (export ...) form inside a module body. */
/** @param {readonly unknown[]} syms @param {string} mname @param {XaeStrList} exps @returns {XaeStrList} */
function xaeModAddExportsLoop(syms, mname, exps) {
  if ((syms === null)) {
    return exps;
  } else {
    const nm = xaeModCheckNoSlashSym(head(syms), ("export in module " + mname));
    return xaeModAddExportsLoop(tail(syms), mname, cons(nm, exps));
  }
}

/** Module-pass heuristic distinguishing a typed struct field (f T) from an untyped field name list. */
/** @param {XaeStrSet} tpset @param {XaeStrIntMap} typmap @returns {boolean} */
function xaeModFieldTexprP(texpr, tpset, typmap) {
  if (al_truthy(xaeKnownTypeSymP(texpr))) {
    return true;
  } else if (al_truthy(xaeSymBangP(texpr))) {
    xaeCheckBangType(texpr);
    return true;
  } else if (symbolp(texpr)) {
    const low = stringDowncase(al_str(texpr));
    return (
      al_bool((stringFind(low, "/", 0n) >= 0n)) ||
      (al_bool(tpset.has(low)) || al_bool(typmap.has(low)))
    );
  } else if ((pairp(texpr) && (xaeProperListLenLoop(texpr, 0n) >= 0n) && symbolp(head(texpr)))) {
    return true;
  } else {
    return null;
  }
}

/** Normalizes parenthesized vs flat struct field lists during module definition scanning. */
function xaeModRawStructFields(r2, tpset, typmap) {
  if ((r2 === null)) {
    return null;
  } else if (((tail(r2) === null) && ((head(r2) === null) || pairp(head(r2))))) {
    const f0 = head(r2);
    if ((f0 === null)) {
      return null;
    } else if ((symbolp(head(f0)) &&
      pairp(tail(f0)) &&
      (tail(tail(f0)) === null) &&
      (al_truthy(xaeT21aNtbaseP(head(tail(f0)))) ||
        al_truthy(xaeModFieldTexprP(head(tail(f0)), tpset, typmap))))) {
      return [f0];
    } else {
      return f0;
    }
  } else {
    return r2;
  }
}

/** Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise. */
/** @param {bigint} acc @returns {bigint} */
function xaeModSymListLen(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else if ((pairp(xs) && symbolp(head(xs)) && (!(head(xs) === null)) && (!(al_eq(head(xs), true))))) {
    return xaeModSymListLen(tail(xs), al_wrap((acc + 1n)));
  } else {
    return -1n;
  }
}

/** Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil. */
function xaeModTryTypeHdr(hdr) {
  if ((symbolp(hdr) && (!(hdr === null)) && (!(al_eq(hdr, true))))) {
    return cons(stringDowncase(al_str(hdr)), 0n);
  } else if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)) && (!(al_eq(head(hdr), true))))) {
    const n = xaeModSymListLen(tail(hdr), 0n);
    if ((n >= 0n)) {
      return cons(stringDowncase(al_str(head(hdr))), n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints. */
function xaeModPrescanTypesSafe(body, acc) {
  if ((body === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type"))) {
        const hi = xaeModTryTypeHdr(head(tail(f)));
        if ((hi === null)) {
          return xaeModPrescanTypesSafe(tail(body), acc);
        } else {
          return xaeModPrescanTypesSafe(tail(body), mapPut(acc, head(hi), tail(hi)));
        }
      } else {
        return xaeModPrescanTypesSafe(tail(body), acc);
      }
    } else {
      return xaeModPrescanTypesSafe(tail(body), acc);
    }
  }
}

/** Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items. */
function xaeModPrescanExpSyms(syms, acc) {
  if ((syms === null)) {
    return acc;
  } else if ((pairp(syms) && symbolp(head(syms)))) {
    return xaeModPrescanExpSyms(tail(syms), mapPut(acc, stringDowncase(al_str(head(syms))), true));
  } else if (pairp(syms)) {
    return xaeModPrescanExpSyms(tail(syms), acc);
  } else {
    return acc;
  }
}

/** Walks a module body collecting all declared export names into a map set. */
function xaeModPrescanModExports(body, acc) {
  if ((body === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "export"))) {
      return xaeModPrescanModExports(tail(body), xaeModPrescanExpSyms(tail(f), acc));
    } else {
      return xaeModPrescanModExports(tail(body), acc);
    }
  }
}

/** Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses. */
function xaeModFilterExpTypes(ks, typmap, expset, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if (expset.has(k)) {
      return xaeModFilterExpTypes(tail(ks), typmap, expset, mapPut(acc, k, (typmap.get(k) ?? null)));
    } else {
      return xaeModFilterExpTypes(tail(ks), typmap, expset, acc);
    }
  }
}

/** Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs. */
function xaeModPrescanModExptyps(forms, acc) {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      al_truthy(xaeProperListP(f)))) {
      const mname = stringDowncase(al_str(head(tail(f))));
      if ((al_truthy(xaeModValidNameP(mname)) && (!acc.has(mname)))) {
        const body = tail(tail(f));
        const typs = xaeModPrescanTypesSafe(body, new Map());
        const exps = xaeModPrescanModExports(body, new Map());
        const exptyps = xaeModFilterExpTypes(mapKeys(typs), typs, exps, new Map());
        return xaeModPrescanModExptyps(tail(forms), mapPut(acc, mname, exptyps));
      } else {
        return xaeModPrescanModExptyps(tail(forms), acc);
      }
    } else {
      return xaeModPrescanModExptyps(tail(forms), acc);
    }
  }
}

/** Non-throwing option scan for `(import mod ...)` returning `#(has-as has-only onlyset)` for field-type hints. */
function xaeModScanImpOpts(opts, hasas, hasonly, onlyset) {
  if ((!pairp(opts))) {
    return [hasas, hasonly, onlyset];
  } else {
    const kw = head(opts);
    if ((!symbolp(kw))) {
      return [true, null, new Map()];
    } else {
      const ks = stringDowncase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if (pairp(tail(opts))) {
          return xaeModScanImpOpts(tail(tail(opts)), true, hasonly, onlyset);
        } else {
          return [true, null, new Map()];
        }
      } else if (al_equal(ks, ":only")) {
        if ((pairp(tail(opts)) && al_truthy(xaeProperListP(head(tail(opts)))))) {
          return xaeModScanImpOpts(tail(tail(opts)), hasas, true, xaeModPrescanExpSyms(head(tail(opts)), onlyset));
        } else {
          return [true, null, new Map()];
        }
      } else {
        return [true, null, new Map()];
      }
    }
  }
}

/** Merges exported types from an unqualified imported module (filtered by `:only` if present) into `acc`. */
function xaeModPutImpTypes(ks, exptyps, hasonly, onlyset, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if ((al_truthy(hasonly) && (!onlyset.has(k)))) {
      return xaeModPutImpTypes(tail(ks), exptyps, hasonly, onlyset, acc);
    } else {
      return xaeModPutImpTypes(tail(ks), exptyps, hasonly, onlyset, mapPut(acc, k, (exptyps.get(k) ?? null)));
    }
  }
}

/** Updates a module body's field-type map when an unqualified `(import mod ...)` brings exported types in scope. */
function xaeModScanImpTypes(impform, modExptyps, fieldTypes) {
  if ((al_truthy(xaeProperListP(impform)) && pairp(tail(impform)) && symbolp(head(tail(impform))))) {
    const tname = stringDowncase(al_str(head(tail(impform))));
    if ((!modExptyps.has(tname))) {
      return fieldTypes;
    } else {
      const opts = xaeModScanImpOpts(tail(tail(impform)), null, null, new Map());
      const hasas = al_at(opts, 0n);
      const hasonly = al_at(opts, 1n);
      const onlyset = al_at(opts, 2n);
      const exptyps = (modExptyps.get(tname) ?? null);
      if (al_truthy(hasas)) {
        return fieldTypes;
      } else {
        return xaeModPutImpTypes(mapKeys(exptyps), exptyps, hasonly, onlyset, fieldTypes);
      }
    }
  } else {
    return fieldTypes;
  }
}

/** Prescans type headers so forward declarations and outer types disambiguate one-field structs. */
function xaeModPrescanTypes(forms, acc) {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    const hn = ((pairp(f) && symbolp(head(f)) && pairp(tail(f))) ? stringDowncase(al_str(head(f))) : "");
    if (al_equal(hn, "type")) {
      const hinfo = xaeParseTypeAliasHdr(head(tail(f)));
      return xaeModPrescanTypes(tail(forms), mapPut(acc, al_at(hinfo, 0n), al_at(hinfo, 1n)));
    } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data"))) {
      const hinfo = xaeParseTypeHdr(head(tail(f)), "Type error");
      return xaeModPrescanTypes(tail(forms), mapPut(acc, al_at(hinfo, 0n), al_at(hinfo, 1n)));
    } else {
      return xaeModPrescanTypes(tail(forms), acc);
    }
  }
}

/**
 * Scans a module body to collect exports, local definitions, type arities, and ADT constructors, rejecting nested
 * modules/defvar and a `/` in a definition, type, variant or field name.
 */
function xaeModScanBody(fieldTypes, modExptyps, body, mname, exps, defmap, typmap, adtset) {
  if ((body === null)) {
    return [reverse(exps), defmap, typmap, adtset];
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        return xaeRaise("Module error: nested modules are not allowed");
      } else if (al_equal(hn, "import")) {
        return xaeModScanBody(xaeModScanImpTypes(f, modExptyps, fieldTypes), modExptyps, tail(body), mname, exps, defmap, typmap, adtset);
      } else if (al_equal(hn, "export")) {
        if ((xaeProperListLenLoop(f, 0n) < 0n)) {
          return xaeRaise(("Module error: invalid export form in module " + mname));
        } else {
          return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, xaeModAddExportsLoop(tail(f), mname, exps), defmap, typmap, adtset);
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        if ((!pairp(tail(f)))) {
          return xaeRaise(("Module error: malformed definition in module " + mname));
        } else {
          const hinfo = xaeParseFnHdr(head(tail(f)));
          const nm = xaeModCheckNoSlashSym(al_at(hinfo, 0n), (hn + " in module " + mname));
          return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, exps, mapPut(defmap, nm, true), typmap, adtset);
        }
      } else if (al_equal(hn, "defmacro")) {
        if ((!pairp(tail(f)))) {
          return xaeRaise(("Module error: malformed definition in module " + mname));
        } else {
          const nm = xaeModCheckNoSlashSym(head(tail(f)), (hn + " in module " + mname));
          return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, exps, mapPut(defmap, nm, true), typmap, adtset);
        }
      } else if (al_equal(hn, "type")) {
        if ((!(xaeProperListLenLoop(f, 0n) === 3n))) {
          return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
        } else {
          const hinfo = xaeParseTypeAliasHdr(head(tail(f)));
          const aname = al_at(hinfo, 0n);
          const ntparams = al_at(hinfo, 1n);
          const _chk = (
            (stringFind(aname, "/", 0n) >= 0n)
              ? xaeRaise(("Module error: type alias name cannot contain '/': " + aname))
              : true
          );
          return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, exps, mapPut(defmap, aname, true), mapPut(typmap, aname, ntparams), adtset);
        }
      } else if (al_equal(hn, "defvar")) {
        return xaeRaise("Pure error: Alien is strictly pure; defvar is not supported");
      } else if (al_equal(hn, "trait")) {
        return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, exps, xaeModAddTraitDefs(cons(xaeModTraitDeclName(f, mname), xaeModTraitMethodNames(tail(tail(f)), mname, null)), defmap), xaeT15ModAddTraitAssocs(f, typmap), adtset);
      } else if (al_equal(hn, "impl")) {
        return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, exps, defmap, typmap, adtset);
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        if ((!pairp(tail(f)))) {
          return xaeRaise(("Module error: invalid struct in module " + mname));
        } else {
          const hinfo = xaeParseTypeHdr(head(tail(f)), "Struct error");
          const sname = al_at(hinfo, 0n);
          const ntparams = al_at(hinfo, 1n);
          const _chk = (
            (stringFind(sname, "/", 0n) >= 0n)
              ? xaeRaise(("Module error: struct name cannot contain '/': " + sname))
              : true
          );
          const _pchk = (al_truthy(xaeProperListP(f)) ? true : xaeRaise("Struct error: malformed struct form"));
          const tpset = xaeTparamSet(al_at(hinfo, 2n), new Map());
          const fields = xaeModRawStructFields(tail(tail(f)), tpset, mapMerge(fieldTypes, typmap));
          const _fchk = xaeModChkNoSlashNames(fields);
          const d0 = mapPut(mapPut(mapPut(defmap, sname, true), ("make-" + sname), true), (sname + "-p"), true);
          const d1 = xaeModAddStructDefs(sname, fields, d0);
          return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, exps, d1, mapPut(typmap, sname, ntparams), adtset);
        }
      } else if (al_equal(hn, "data")) {
        if ((!pairp(tail(f)))) {
          return xaeRaise(("Module error: invalid data type in module " + mname));
        } else {
          const hinfo = xaeParseTypeHdr(head(tail(f)), "Data error");
          const tname = al_at(hinfo, 0n);
          const ntparams = al_at(hinfo, 1n);
          const _chk = (
            (stringFind(tname, "/", 0n) >= 0n)
              ? xaeRaise(("Module error: data name cannot contain '/': " + tname))
              : true
          );
          const d0 = mapPut(mapPut(defmap, tname, true), (tname + "-p"), true);
          const res = xaeModAddDataVars(tname, tail(tail(f)), d0, adtset);
          return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, exps, head(res), mapPut(typmap, tname, ntparams), tail(res));
        }
      } else {
        return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, exps, defmap, typmap, adtset);
      }
    } else {
      return xaeModScanBody(fieldTypes, modExptyps, tail(body), mname, exps, defmap, typmap, adtset);
    }
  }
}

/** Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`. */
/** @param {string} mname @returns {string} */
function xaeModTraitDeclName(f, mname) {
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))) {
    return xaeModCheckNoSlashSym(head(hdr), ("trait in module " + mname));
  } else {
    return xaeRaise(("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...) in module " + mname));
  }
}

/**
 * Lowercase method names a module trait declares (signatures and default methods, a `:super` clause skipped),
 * each a member of the module callable as `m/<method>`; a malformed method is left for the trait validator.
 */
/** @param {string} mname @param {XaeStrList} acc @returns {XaeStrList} */
function xaeModTraitMethodNames(ms0, mname, acc) {
  return xaeModTraitMethodNamesL(xaeTraitBodyItems(ms0), mname, acc);
}

/** Spine walk of xae-mod-trait-method-names over the method items. */
/** @param {string} mname @param {XaeStrList} acc @returns {XaeStrList} */
function xaeModTraitMethodNamesL(ms, mname, acc) {
  if ((!pairp(ms))) {
    return reverse(acc);
  } else {
    const m = head(ms);
    const mh = xaeTraitItemHead(m);
    return xaeModTraitMethodNamesL(tail(ms), mname, (
      (symbolp(mh) && (!(mh === null)))
        ? cons(xaeModCheckNoSlashSym(mh, ("trait method in module " + mname)), acc)
        : acc
    ));
  }
}

/**
 * Registers a module trait and its methods in the module definition table, so they are qualified, exported,
 * kept private and imported exactly as the module's functions and types are.
 */
/** @param {XaeStrList} names @param {XaeStrSet} defmap @returns {XaeStrSet} */
function xaeModAddTraitDefs(names, defmap) {
  if ((names === null)) {
    return defmap;
  } else {
    return xaeModAddTraitDefs(tail(names), mapPut(defmap, head(names), true));
  }
}

/** Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it. */
/** @param {readonly unknown[]} body @param {string} mname */
function xaeModTraitExpMap(body, mname, acc) {
  if ((body === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "trait") &&
      pairp(tail(f)))) {
      return xaeModTraitExpMap(tail(body), mname, mapPut(acc, xaeModTraitDeclName(f, mname), xaeModTraitMethodNames(tail(tail(f)), mname, null)));
    } else {
      return xaeModTraitExpMap(tail(body), mname, acc);
    }
  }
}

/**
 * Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
 * declares, while an unexported trait and its methods stay private to the module.
 */
/** @param {XaeStrList} exps @param {XaeStrList} acc @returns {XaeStrList} */
function xaeModAddTraitExports(exps, tmap, acc) {
  if ((exps === null)) {
    return reverse(acc);
  } else {
    const e = head(exps);
    const ms = (tmap.get(e) ?? null);
    return xaeModAddTraitExports(tail(exps), tmap, ((ms === null) ? cons(e, acc) : xaeRevOnto(reverse(ms), cons(e, acc))));
  }
}

/** Verifies every symbol named in (export ...) is actually defined in the module and builds the export map. */
/** @param {XaeStrList} exps @param {XaeStrSet} defmap @param {string} mname @param {XaeStrSet} acc @returns {XaeStrSet} */
function xaeModVerifyExports(exps, defmap, mname, acc) {
  if ((exps === null)) {
    return acc;
  } else {
    const e = head(exps);
    if ((!defmap.has(e))) {
      return xaeRaise(("Module error: exported symbol " + e + " is not defined in module " + mname));
    } else {
      return xaeModVerifyExports(tail(exps), defmap, mname, mapPut(acc, e, true));
    }
  }
}

/** Collects lowercase names of all defmacro definitions inside a module body for import conflict checks. */
/** @param {XaeStrSet} acc @returns {XaeStrSet} */
function xaeModMacroNames(body, acc) {
  if ((!pairp(body))) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "defmacro") &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))))) {
      return xaeModMacroNames(tail(body), mapPut(acc, stringDowncase(al_str(head(tail(f)))), true));
    } else {
      return xaeModMacroNames(tail(body), acc);
    }
  }
}

/** First pass over a program indexing all modules and top-level definitions/types/ADTs before rewriting. */
function xaeModCollectLoop(outerTypes, modExptyps, forms, modmap, topdefs, toptypes, topadt) {
  if ((forms === null)) {
    return [modmap, topdefs, toptypes, topadt];
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        if (((xaeProperListLenLoop(f, 0n) < 0n) || (!pairp(tail(f))) || (!symbolp(head(tail(f)))))) {
          return xaeRaise("Module error: expected (module name ...)");
        } else {
          const mname = stringDowncase(al_str(head(tail(f))));
          if ((!al_truthy(xaeModValidNameP(mname)))) {
            return xaeRaise(("Module error: invalid module name " + al_str(head(tail(f)))));
          } else if (modmap.has(mname)) {
            return xaeRaise(("Module error: duplicate module " + mname));
          } else {
            const localTypes = xaeModPrescanTypes(tail(tail(f)), new Map());
            const sc = xaeModScanBody(outerTypes, modExptyps, tail(tail(f)), mname, null, new Map(), localTypes, new Map());
            const exps = xaeModAddTraitExports(al_at(sc, 0n), xaeModTraitExpMap(tail(tail(f)), mname, new Map()), null);
            const expmap = xaeModVerifyExports(exps, al_at(sc, 1n), mname, new Map());
            const mrec = [expmap, al_at(sc, 1n), al_at(sc, 2n), al_at(sc, 3n), xaeModMacroNames(tail(tail(f)), new Map())];
            return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), mapPut(modmap, mname, mrec), topdefs, toptypes, topadt);
          }
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        if (pairp(tail(f))) {
          const hinfo = xaeParseFnHdr(head(tail(f)));
          const nm = xaeModCheckNoSlashSym(al_at(hinfo, 0n), hn);
          return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), modmap, mapPut(topdefs, nm, true), toptypes, topadt);
        } else {
          return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), modmap, topdefs, toptypes, topadt);
        }
      } else if (al_equal(hn, "defmacro")) {
        if (pairp(tail(f))) {
          const nm = xaeModCheckNoSlashSym(head(tail(f)), hn);
          return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), modmap, mapPut(topdefs, nm, true), toptypes, topadt);
        } else {
          return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), modmap, topdefs, toptypes, topadt);
        }
      } else if (al_equal(hn, "type")) {
        if ((!(xaeProperListLenLoop(f, 0n) === 3n))) {
          return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
        } else {
          const hinfo = xaeParseTypeAliasHdr(head(tail(f)));
          const aname = al_at(hinfo, 0n);
          const ntparams = al_at(hinfo, 1n);
          const _chk = (
            (stringFind(aname, "/", 0n) >= 0n)
              ? xaeRaise(("Module error: identifier cannot contain '/': " + aname))
              : true
          );
          return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), modmap, topdefs, mapPut(toptypes, aname, ntparams), topadt);
        }
      } else if (al_equal(hn, "defvar")) {
        return xaeRaise("Pure error: Alien is strictly pure; defvar is not supported");
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        if ((!pairp(tail(f)))) {
          return xaeRaise("Struct error: invalid struct form");
        } else {
          const hinfo = xaeParseTypeHdr(head(tail(f)), "Struct error");
          const sname = al_at(hinfo, 0n);
          const ntparams = al_at(hinfo, 1n);
          const _chk = (
            (stringFind(sname, "/", 0n) >= 0n)
              ? xaeRaise(("Module error: identifier cannot contain '/': " + sname))
              : true
          );
          const _pchk = (al_truthy(xaeProperListP(f)) ? true : xaeRaise("Struct error: malformed struct form"));
          return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), modmap, topdefs, mapPut(toptypes, sname, ntparams), topadt);
        }
      } else if (al_equal(hn, "data")) {
        if ((!pairp(tail(f)))) {
          return xaeRaise("Data error: invalid data form");
        } else {
          const hinfo = xaeParseTypeHdr(head(tail(f)), "Data error");
          const tname = al_at(hinfo, 0n);
          const ntparams = al_at(hinfo, 1n);
          const _chk = (
            (stringFind(tname, "/", 0n) >= 0n)
              ? xaeRaise(("Module error: identifier cannot contain '/': " + tname))
              : true
          );
          const res = xaeModAddDataVars(tname, tail(tail(f)), topdefs, topadt);
          return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), modmap, head(res), mapPut(toptypes, tname, ntparams), tail(res));
        }
      } else {
        return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), modmap, topdefs, toptypes, topadt);
      }
    } else {
      return xaeModCollectLoop(outerTypes, modExptyps, tail(forms), modmap, topdefs, toptypes, topadt);
    }
  }
}

/** Validates every symbol in an import's :only (...) list against the target module's exports. */
/** @param {readonly unknown[]} syms @param {string} tname @param {XaeStrSet} expmap @param {XaeStrSet} onlyset @returns {XaeStrSet} */
function xaeModParseOnlyList(syms, tname, expmap, onlyset) {
  if ((syms === null)) {
    return onlyset;
  } else {
    const s = xaeModCheckNoSlashSym(head(syms), (":only import of " + tname));
    if ((!expmap.has(s))) {
      return xaeRaise(("Module error: symbol " + s + " is not exported by module " + tname));
    } else {
      return xaeModParseOnlyList(tail(syms), tname, expmap, mapPut(onlyset, s, true));
    }
  }
}

/** Parses optional :as alias and :only (...) modifiers on an (import ...) form, rejecting duplicates or unknown keys. */
function xaeModParseImpOpts(opts, tname, expmap, alias, onlyset, hasonly) {
  if ((opts === null)) {
    return [alias, onlyset, hasonly];
  } else {
    const kw = head(opts);
    if ((!symbolp(kw))) {
      return xaeRaise(("Module error: invalid import option in import of " + tname));
    } else {
      const ks = stringDowncase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if ((!(alias === null))) {
          return xaeRaise(("Module error: duplicate :as option in import of " + tname));
        } else if (((!pairp(tail(opts))) || (!symbolp(head(tail(opts)))))) {
          return xaeRaise(("Module error: invalid :as option in import of " + tname));
        } else {
          const al = stringDowncase(al_str(head(tail(opts))));
          if ((!al_truthy(xaeModValidSegP(al)))) {
            return xaeRaise(("Module error: invalid import alias " + al_str(head(tail(opts)))));
          } else {
            return xaeModParseImpOpts(tail(tail(opts)), tname, expmap, al, onlyset, hasonly);
          }
        }
      } else if (al_equal(ks, ":only")) {
        if ((al_truthy(hasonly) ||
          (!pairp(tail(opts))) ||
          (xaeProperListLenLoop(head(tail(opts)), 0n) < 0n))) {
          return xaeRaise(("Module error: invalid :only option in import of " + tname));
        } else {
          const os = xaeModParseOnlyList(head(tail(opts)), tname, expmap, new Map());
          return xaeModParseImpOpts(tail(tail(opts)), tname, expmap, alias, os, true);
        }
      } else {
        return xaeRaise(("Module error: unknown import option " + ks));
      }
    }
  }
}

/** Binds unqualified imported names while rejecting conflicts with local defs, top-level defs, top-level macros, or other imports. */
/** @param {XaeStrList} keys @param {string} tname @param {XaeStrSet} localdefs @param {ReadonlyMap<string, XaeStrPair>} unqual @param {XaeStrSet} macset @returns {ReadonlyMap<string, XaeStrPair>} */
function xaeModBindUnqualKeys(keys, tname, curmod, localdefs, unqual, macset) {
  if ((keys === null)) {
    return unqual;
  } else {
    const k = head(keys);
    if (((!(curmod === null)) && localdefs.has(k))) {
      return xaeRaise(("Module error: ambiguous import of " + k + " conflicts with local definition in " + curmod));
    } else {
      const prev = (unqual.get(k) ?? null);
      const nq = (tname + "/" + k);
      if (((curmod === null) && localdefs.has(k))) {
        if (macset.has(k)) {
          xaeRaise(("Module error: local definition of " + k + " conflicts with imported macro " + nq));
        } else {
          xaeRaise(("Module error: top-level definition of " + k + " conflicts with imported " + nq));
        }
      }
      if (((!(prev === null)) && (!(al_equal(tail(prev), nq))))) {
        return xaeRaise(("Module error: ambiguous unqualified import of " + k + " from " + head(prev) + " and " + tname));
      } else {
        return xaeModBindUnqualKeys(tail(keys), tname, curmod, localdefs, mapPut(unqual, k, cons(tname, nq)), macset);
      }
    }
  }
}

/** Validates an (import ...) declaration against modmap and updates unqualified bindings and alias tables. */
function xaeModProcessImport(impform, curmod, localdefs, unqual, aliases, modmap) {
  if (((xaeProperListLenLoop(impform, 0n) < 0n) ||
    (!pairp(tail(impform))) ||
    (!symbolp(head(tail(impform)))))) {
    return xaeRaise("Module error: invalid import declaration");
  } else {
    const tname = stringDowncase(al_str(head(tail(impform))));
    if ((!al_truthy(xaeModValidNameP(tname)))) {
      return xaeRaise(("Module error: invalid module name " + al_str(head(tail(impform)))));
    } else if (((!(curmod === null)) && al_equal(tname, curmod))) {
      return xaeRaise(("Module error: module cannot import itself: " + curmod));
    } else {
      const mrec = (modmap.get(tname) ?? null);
      if ((mrec === null)) {
        return xaeRaise(("Module error: unknown module " + tname));
      } else {
        const expmap = al_at(mrec, 0n);
        const opts = xaeModParseImpOpts(tail(tail(impform)), tname, expmap, null, new Map(), null);
        const alias = al_at(opts, 0n);
        const onlyset = al_at(opts, 1n);
        const hasonly = al_at(opts, 2n);
        const allowed = (al_truthy(hasonly) ? onlyset : expmap);
        const qallowed = ((alias === null) ? expmap : allowed);
        const apfx = ((alias === null) ? tname : alias);
        const aprev = (aliases.get(apfx) ?? null);
        if (((!(aprev === null)) && (!(al_equal(al_at(aprev, 0n), tname))))) {
          return xaeRaise(("Module error: duplicate import alias " + apfx));
        } else {
          const naliases = mapPut(aliases, apfx, [tname, qallowed, expmap]);
          if ((alias === null)) {
            const nunqual = xaeModBindUnqualKeys(mapKeys(allowed), tname, curmod, localdefs, unqual, al_at(mrec, 4n));
            return cons(nunqual, naliases);
          } else {
            return cons(unqual, naliases);
          }
        }
      }
    }
  }
}

/** Checks whether a symbol is both exported and declared as a struct/data type by a given module. */
/** @param {string} tmod @param {string} nm @param {ReadonlyMap<string, readonly unknown[]>} modmap @returns {boolean} */
function xaeModIsExportedTypeP(tmod, nm, modmap) {
  const mrec = (modmap.get(tmod) ?? null);
  if ((mrec === null)) {
    return null;
  } else {
    return (al_bool((al_at(mrec, 0n)).has(nm)) && al_bool((al_at(mrec, 2n)).has(nm)));
  }
}

/** Checks whether an unqualified name resolves to a local or imported nullary ADT variant constructor. */
function xaeModIsAdtCtorP(nm, unqual, env) {
  const curmod = al_at(env, 0n);
  const adtset = al_at(env, 3n);
  const modmap = al_at(env, 6n);
  if (((!(curmod === null)) && al_eq((adtset.get(nm) ?? null), sym("nullary")))) {
    return true;
  } else {
    const uhit = (unqual.get(nm) ?? null);
    if ((uhit === null)) {
      return null;
    } else {
      const mrec = (modmap.get(head(uhit)) ?? null);
      if ((mrec === null)) {
        return null;
      } else {
        return (
          al_bool((al_at(mrec, 0n)).has(nm)) &&
          al_eq(((al_at(mrec, 3n)).get(nm) ?? null), sym("nullary"))
        );
      }
    }
  }
}

/** Qualifies a free symbol reference using lexical shadowing, alias/module lookup, and export visibility rules. */
function xaeModRwSym(s, lex, istype, env) {
  if ((!symbolp(s))) {
    return s;
  } else {
    const nm = stringDowncase(al_str(s));
    if ((al_equal(nm, "/") || al_equal(nm, "fx/") || al_equal(nm, "f64/") || lex.has(nm))) {
      return s;
    } else {
      const curmod = al_at(env, 0n);
      const defmap = al_at(env, 1n);
      const typmap = al_at(env, 2n);
      const unqual = al_at(env, 4n);
      const aliases = al_at(env, 5n);
      const modmap = al_at(env, 6n);
      const sl = xaeModLastSlash(nm, 0n, -1n);
      if ((sl >= 0n)) {
        const pfx = al_sub(nm, 0n, sl);
        const mem = al_sub(nm, al_wrap((sl + 1n)), al_len(nm));
        if (((al_len(pfx) === 0n) || (al_len(mem) === 0n))) {
          return xaeRaise(("Module error: invalid qualified symbol " + nm));
        } else {
          const ahit = (aliases.get(pfx) ?? null);
          if ((ahit === null)) {
            const mrec = (modmap.get(pfx) ?? null);
            if ((mrec === null)) {
              return xaeRaise(("Module error: undefined alias " + pfx + " in " + nm));
            } else if ((!((al_at(mrec, 0n)).has(mem)))) {
              return xaeRaise(("Module error: symbol " + mem + " is not exported by module " + pfx));
            } else {
              return xaeRaise(("Module error: module " + pfx + " is not imported for " + nm));
            }
          } else {
            const tm = al_at(ahit, 0n);
            if ((!((al_at(ahit, 2n)).has(mem)))) {
              return xaeRaise(("Module error: symbol " + mem + " is not exported by module " + tm));
            } else if ((!((al_at(ahit, 1n)).has(mem)))) {
              return xaeRaise(("Module error: symbol " + mem + " is not imported from module " + tm));
            } else {
              return stringToSymbol((tm + "/" + mem));
            }
          }
        }
      } else if (al_truthy(istype)) {
        if (((!(curmod === null)) && typmap.has(nm))) {
          return stringToSymbol((curmod + "/" + nm));
        } else {
          const uhit = (unqual.get(nm) ?? null);
          if (((!(uhit === null)) && al_truthy(xaeModIsExportedTypeP(head(uhit), nm, modmap)))) {
            return stringToSymbol(tail(uhit));
          } else {
            return s;
          }
        }
      } else if (((!(curmod === null)) && defmap.has(nm))) {
        return stringToSymbol((curmod + "/" + nm));
      } else {
        const uhit = (unqual.get(nm) ?? null);
        if ((!(uhit === null))) {
          return stringToSymbol(tail(uhit));
        } else {
          return s;
        }
      }
    }
  }
}

/** Reads the active function type-parameter set stored on slot 11 of a module rewrite env, or an empty map. */
/** @param {readonly unknown[]} env @returns {XaeStrSet} */
function xaeModEnvTpset(env) {
  return al_vec_get_or(env, 11n, new Map());
}

/** Returns a copy of a module rewrite env with its active function type-parameter set replaced on slot 11. */
/** @param {readonly unknown[]} env @param {XaeStrSet} tpset @returns {readonly unknown[]} */
function xaeModEnvWithTpset(env, tpset) {
  return [
    al_at(env, 0n),
    al_at(env, 1n),
    al_at(env, 2n),
    al_at(env, 3n),
    al_at(env, 4n),
    al_at(env, 5n),
    al_at(env, 6n),
    al_at(env, 7n),
    al_at(env, 8n),
    al_at(env, 9n),
    al_at(env, 10n),
    tpset,
    al_vec_get_or(env, 12n, new Map())
  ];
}

/**
 * Qualifies user-defined struct/data/alias type names inside a type expression while leaving ! types, effects, and generics intact.
 * A singleton type and a refinement's binder and predicates are not type references, so only a refinement's base is qualified.
 */
function xaeModRwType(texpr, tpset, env) {
  if ((texpr === null)) {
    return null;
  } else if (symbolp(texpr)) {
    const s = al_str(texpr);
    if (((al_len(s) > 0n) && ((al_at(s, 0n) === 33n) || (al_at(s, 0n) === 38n)))) {
      return xaeT21aModRwQualSym(texpr, tpset, env);
    } else {
      return xaeModRwSym(texpr, tpset, true, env);
    }
  } else if (al_truthy(xaeT21aNtbaseP(texpr))) {
    return [xaeT21aNtbaseTag, xaeModRwType(head(tail(texpr)), tpset, env)];
  } else if (al_truthy(xaeT12QuoteTypeP(texpr))) {
    return texpr;
  } else if (al_truthy(xaeT18bDynFormP(texpr))) {
    return xaeT18bModRwDynType(texpr, tpset, env);
  } else if (al_truthy(xaeT15RecordFormP(texpr))) {
    return xaeT15ModRwRecord(texpr, tpset, env, new Map());
  } else if ((al_truthy(xaeT12RefineShapeP(texpr)) &&
    al_truthy(xaeT12ModRefineBaseP(head(texpr), tpset, env)))) {
    return xaeT12ModRwRtype(texpr, tpset, env, new Map());
  } else if ((pairp(texpr) && (xaeProperListLenLoop(texpr, 0n) >= 0n))) {
    const hd = head(texpr);
    const args = tail(texpr);
    if ((symbolp(hd) &&
      (!(hd === null)) &&
      al_truthy((() => {
        const hs = stringDowncase(al_str(hd));
        return (al_equal(hs, "fn") || al_equal(hs, "function"));
      })()) &&
      pairp(args) &&
      pairp(tail(args)) &&
      ((tail(tail(args)) === null) || (tail(tail(tail(args))) === null)))) {
      const ps = head(args);
      const rps = (
        (pairp(ps) && (xaeProperListLenLoop(ps, 0n) >= 0n))
          ? xaeModRwTypeList(ps, tpset, env, null)
          : xaeModRwType(ps, tpset, env)
      );
      const rret = xaeModRwType(head(tail(args)), tpset, env);
      if ((tail(tail(args)) === null)) {
        return [hd, rps, rret];
      } else {
        return [hd, rps, rret, nth(2n, args)];
      }
    } else {
      return xaeModRwTypeList(texpr, tpset, env, null);
    }
  } else {
    return texpr;
  }
}

/** Maps xae-mod-rw-type across argument type expressions inside a compound type form. */
function xaeModRwTypeList(xs, tpset, env, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaeModRwTypeList(tail(xs), tpset, env, cons(xaeModRwType(head(xs), tpset, env), acc));
  }
}

/**
 * Rewrites pattern constructor heads/nullary ADT variants to qualified names while collecting pattern-bound variables
 * (a bare top-level else clause head binds nothing; an else nested in a pattern is a variable, like the compiler).
 */
function xaeModPatEval(pat, headp, env, pvars) {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return cons(pat, pvars);
  } else {
    return xaeModSubpatEval(pat, headp, env, pvars, pvars);
  }
}

/** Rewrites one (sub-)pattern for xae-mod-pat-eval, collecting every bound variable (else included) while keeping enclosing `base-lex` for record defaults. */
function xaeModSubpatEval(pat, headp, env, pvars, baseLex) {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return cons(pat, pvars);
  } else if (symbolp(pat)) {
    const sn = stringDowncase(al_str(pat));
    if ((al_equal(sn, "_") || al_equal(sn, "nil") || al_equal(sn, "t"))) {
      return cons(pat, pvars);
    } else if (al_truthy(headp)) {
      return cons(xaeModRwSym(pat, new Map(), null, env), pvars);
    } else if (((xaeModLastSlash(sn, 0n, -1n) >= 0n) || al_truthy(xaeModIsAdtCtorP(sn, al_at(env, 4n), env)))) {
      return cons(xaeModRwSym(pat, new Map(), null, env), pvars);
    } else {
      return cons(pat, mapPut(pvars, sn, true));
    }
  } else if ((!pairp(pat))) {
    return cons(pat, pvars);
  } else {
    const hd = head(pat);
    if ((!symbolp(hd))) {
      return cons(pat, pvars);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return cons(pat, pvars);
      } else if ((!al_truthy(xaeProperListP(tail(pat))))) {
        return xaeRaise((al_equal(hn, "or") ? "match: invalid or pattern" : "match: invalid pattern list"));
      } else if ((al_equal(hn, ":") && pairp(tail(pat)) && pairp(tail(tail(pat))))) {
        const r1 = xaeModSubpatEval(head(tail(pat)), null, env, pvars, baseLex);
        const nt = xaeModRwType(nth(2n, pat), xaeModEnvTpset(env), env);
        return cons(cons(hd, cons(head(r1), cons(nt, tail(tail(tail(pat)))))), tail(r1));
      } else if (al_equal(hn, "record")) {
        const res = xaeT18ModRwRecPat(tail(pat), baseLex, env, pvars, null);
        return cons(cons(hd, head(res)), tail(res));
      } else {
        const nhd = (
          (al_equal(hn, "cons") || al_equal(hn, "vec") || al_equal(hn, "list") || al_equal(hn, "or"))
            ? hd
            : xaeModRwSym(hd, new Map(), null, env)
        );
        const res = xaeModPatList(tail(pat), env, pvars, baseLex, null);
        return cons(cons(nhd, head(res)), tail(res));
      }
    }
  }
}

/** Rewrites a list of sub-patterns left-to-right, threading accumulated pattern variable bindings. */
function xaeModPatList(xs, env, pvars, baseLex, acc) {
  if ((xs === null)) {
    return cons(reverse(acc), pvars);
  } else {
    const r1 = xaeModSubpatEval(head(xs), null, env, pvars, baseLex);
    return xaeModPatList(tail(xs), env, tail(r1), baseLex, cons(head(r1), acc));
  }
}

/** Adds parameter or binding variable names (bare or typed pairs) into a lexical shadowing map. */
/** @param {readonly unknown[]} xs @param {XaeStrSet} lex @returns {XaeStrSet} */
function xaeModAddSymsLex(xs, lex) {
  if ((xs === null)) {
    return lex;
  } else {
    const x = head(xs);
    const s = (pairp(x) ? head(x) : x);
    const nlex = (symbolp(s) ? mapPut(lex, stringDowncase(al_str(s)), true) : lex);
    return xaeModAddSymsLex(tail(xs), nlex);
  }
}

/**
 * Rewrites the optional type annotation on a let/let* binding LHS without renaming the bound variable; a malformed typed
 * binder (no type, extra elements, or a dotted tail) keeps its shape so the binder validation still rejects it. The
 * binder's own name is in scope for its spec, as in its check (`xae-eval-let-bnds-d`): left out, `(let (((lim (i64 p
 * (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`. Mirrors the compiler's `xa-mod-rw-bnd-pair`.
 */
function xaeModRwBndPair(b, lex, env) {
  if (pairp(b)) {
    const lhs = head(b);
    if ((pairp(lhs) && pairp(tail(lhs)))) {
      const slex = (
        (symbolp(head(lhs)) && (!(head(lhs) === null)))
          ? mapPut(lex, stringDowncase(al_str(head(lhs))), true)
          : lex
      );
      return cons(
        head(lhs),
        cons(xaeModRwTypeLex(head(tail(lhs)), xaeModEnvTpset(env), env, slex), tail(tail(lhs)))
      );
    } else {
      return lhs;
    }
  } else {
    return b;
  }
}

/** Extracts the variable symbols from a reversed list of rewritten let binding pairs. */
function xaeModRwBndNames(rbnds, acc) {
  if ((rbnds === null)) {
    return reverse(acc);
  } else {
    const lhs = head(head(rbnds));
    const s = (pairp(lhs) ? head(lhs) : lhs);
    return xaeModRwBndNames(tail(rbnds), cons(s, acc));
  }
}

/** Rewrites let/par-let/let* binding initializers and returns rewritten bindings plus the extended lexical map. */
function xaeModRwLetBnds(bnds, lex, baselex, isstar, env, acc) {
  if ((bnds === null)) {
    const rbnds = reverse(acc);
    return cons(rbnds, (al_truthy(isstar) ? lex : xaeModAddSymsLex(xaeModRwBndNames(rbnds, null), baselex)));
  } else {
    const b = head(bnds);
    const nlhs = xaeModRwBndPair(b, lex, env);
    const nrhs = xaeModRwExpr(head(tail(b)), lex, env);
    const vname = stringDowncase(al_str((pairp(nlhs) ? head(nlhs) : nlhs)));
    const nlex = (al_truthy(isstar) ? mapPut(lex, vname, true) : lex);
    return xaeModRwLetBnds(tail(bnds), nlex, baselex, isstar, env, cons([nlhs, nrhs], acc));
  }
}

/** Rewrites test and body expressions across every clause of a cond form. */
function xaeModRwCondCls(cls, lex, env, acc) {
  if ((cls === null)) {
    return reverse(acc);
  } else {
    return xaeModRwCondCls(tail(cls), lex, env, cons(xaeModRwExprs(head(cls), lex, env), acc));
  }
}

/** Rewrites case clause bodies while leaving literal datum keys untouched. */
function xaeModRwCaseCls(cls, lex, env, acc) {
  if ((cls === null)) {
    return reverse(acc);
  } else {
    const cl = head(cls);
    return xaeModRwCaseCls(tail(cls), lex, env, cons(cons(head(cl), xaeModRwExprs(tail(cl), lex, env)), acc));
  }
}

/** Rewrites match and recv-match clauses (including :after timeouts) with per-arm pattern-bound lexical scopes. */
function xaeModRwMatchCls(cls, isrecv, lex, env, acc) {
  if ((cls === null)) {
    return reverse(acc);
  } else {
    const cl = head(cls);
    if ((al_truthy(isrecv) &&
      pairp(head(cl)) &&
      symbolp(head(head(cl))) &&
      al_equal(stringDowncase(al_str(head(head(cl)))), ":after"))) {
      const a0 = head(cl);
      const nt = xaeModRwExpr(head(tail(a0)), lex, env);
      const nb = xaeModRwExprs(tail(cl), lex, env);
      return xaeModRwMatchCls(tail(cls), isrecv, lex, env, cons(cons([sym(":after"), nt], nb), acc));
    } else {
      const pr = xaeModPatEval(head(cl), null, env, lex);
      const npat = head(pr);
      const clex = tail(pr);
      const nb = xaeModRwExprs(tail(cl), clex, env);
      return xaeModRwMatchCls(tail(cls), isrecv, lex, env, cons(cons(npat, nb), acc));
    }
  }
}

/**
 * Extends lexical scope with function parameter names and rewrites parameter type/refinement expressions (a bare-symbol
 * or dotted parameter list adds no names and keeps its tail, so the post-expansion validation rejects it like the compiler).
 */
function xaeModRwParams(ps, lex, env) {
  const nlex = (al_truthy(xaeProperListP(ps)) ? xaeModAddSymsLex(xaeModParamsBinders(ps, null), lex) : lex);
  return cons(xaeModRwParamsLoop(ps, nlex, env, null), nlex);
}

/** Drops the &rest marker from a parameter list so only real binders (the typed rest binder included) shadow module names. */
/** @param {readonly unknown[]} ps @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeModParamsBinders(ps, acc) {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else if (al_truthy(xaeRestMarkerP(head(ps)))) {
    return xaeModParamsBinders(tail(ps), acc);
  } else {
    return xaeModParamsBinders(tail(ps), cons(head(ps), acc));
  }
}

/**
 * Rewrites parameter type annotations and optional refinement predicates for each parameter entry, keeping a
 * bare-symbol or dotted tail verbatim.
 */
function xaeModRwParamsLoop(ps, lex, env, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((!pairp(ps))) {
    return xaeRevOnto(acc, ps);
  } else {
    return xaeModRwParamsLoop(tail(ps), lex, env, cons(xaeModRwParamSpec(head(ps), lex, env), acc));
  }
}

/**
 * Rewrites one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
 * `(x . T)`, extra elements, a dotted tail), like the compiler's xa-mod-rw-param-spec, so validation still rejects it.
 */
function xaeModRwParamSpec(p, lex, env) {
  if ((pairp(p) && pairp(tail(p)))) {
    const nt = xaeModRwTypeLex(head(tail(p)), xaeModEnvTpset(env), env, lex);
    const tl = tail(tail(p));
    if (pairp(tl)) {
      return cons(head(p), cons(nt, cons(xaeModRwExpr(head(tl), lex, env), tail(tl))));
    } else {
      return cons(head(p), cons(nt, tl));
    }
  } else {
    return p;
  }
}

