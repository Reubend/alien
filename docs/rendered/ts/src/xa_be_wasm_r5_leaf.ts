// [Alien pure view (ts) | 103 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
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

/** Emit a 0xFD-prefixed SIMD128 memory instruction with (align, offset) memarg. */
// local
function xaR5wVmem(sub: unknown, align: unknown, off: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(off, xaObjWasmUleb(align, xaObjWasmSimd(sub, acc)));
}

/** Emit v128.load align=0 offset=off. */
// local
function xaR5wVld(off: unknown, acc: unknown): unknown {
  return xaR5wVmem(0n, 0n, off, acc);
}

/** Emit v128.store align=0 offset=off. */
// local
function xaR5wVst(off: unknown, acc: unknown): unknown {
  return xaR5wVmem(11n, 0n, off, acc);
}

/** Emit v128.load32_zero align=0 offset=off (sub=92). */
// local
function xaR5wVld32z(off: unknown, acc: unknown): unknown {
  return xaR5wVmem(92n, 0n, off, acc);
}

/** Emit v128.load64_zero align=0 offset=off (sub=93). */
// local
function xaR5wVld64z(off: unknown, acc: unknown): unknown {
  return xaR5wVmem(93n, 0n, off, acc);
}

/** Emit v128.store16/32/64_lane (sub=89/90/91) align=0 offset=off lane=lane. */
// local
function xaR5wVstLane(sub: unknown, off: unknown, lane: unknown, acc: unknown): unknown {
  return cons(lane, xaR5wVmem(sub, 0n, off, acc));
}

/** Emit i8x16.shuffle (sub=13) with 16 lane bytes. */
// local
function xaR5wShuf(lanes: unknown, acc: unknown): unknown {
  return xaObjWasmSimdBytes(13n, lanes, acc);
}

/** Emit v128.const with 16 raw immediate bytes. */
// local
function xaR5wVconst(bs: unknown, acc: unknown): unknown {
  return xaObjWasmSimdBytes(12n, bs, acc);
}

/** Emit local.set dst (i32.wrap_i64 (local.get src)). */
// local
function xaR5wWrap(src: unknown, dst: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(acc, lget(src), op(167n), lset(dst));
}

/** Emit local.set loc (i32.add (local.get loc) (i32.const imm)). */
// local
function xaR5wAdd32(loc: unknown, imm: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(acc, lget(loc), i32(imm), op(106n), lset(loc));
}

/** Emit a list of n repeated valtype bytes onto acc. */
// local
function xaR5wRep(n: unknown, vt: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaR5wRep(al_wrap((n - 1n)), vt, cons(vt, acc));
  }
}

/**
 * Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of i32 local `vloc` to [dp=local 6].
 * Params/locals: 6=dp, 7=rp, 8=pp, 9=rb, 10=bpp, 11=done, vloc=pixel i32.
 */
// local
function xaR5wPngStPx(vloc: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(10n),
    i32(4n),
    op(70n),
    if_(64n),
    lget(6n),
    lget(vloc),
    op(54n),
    xaObjWasmUleb(0n),
    xaObjWasmUleb(0n),
    else_(),
    lget(6n),
    lget(vloc),
    op(59n),
    xaObjWasmUleb(0n),
    xaObjWasmUleb(0n),
    lget(10n),
    i32(3n),
    op(70n),
    if_(64n),
    lget(6n),
    lget(vloc),
    i32(16n),
    op(118n),
    op(58n),
    xaObjWasmUleb(0n),
    xaObjWasmUleb(2n),
    end(),
    end(),
    lget(6n),
    lget(10n),
    op(106n),
    lset(6n),
    lget(7n),
    lget(10n),
    op(106n),
    lset(7n),
    lget(8n),
    lget(10n),
    op(106n),
    lset(8n),
    lget(11n),
    lget(10n),
    op(106n),
    ltee(11n),
    i32(4n),
    op(106n),
    lget(9n),
    op(77n),
    xaObjWasmBrIf(0n)
  );
}

/**
 * Emit tight Wasm32 bpp=1 PNG unfilter loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, no pp load), Paeth (4).
 * Uses i32 locals: 5=flt, 6=dp, 7=rp, 8=pp, 9=rb, 11=done, 12=cnt, 22=a, 23=c, 24=b, 25=pa/min, 26=pb, 27=pc, 28=pr.
 */
// local
function xaR5wPngBpp1(acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(9n),
    i32(0n),
    op(74n),
    if_(64n),
    lget(5n),
    i32(1n),
    op(70n),
    lget(5n),
    i32(6n),
    op(70n),
    op(114n),
    if_(64n),
    i32(0n),
    lset(22n),
    lget(9n),
    ltee(11n),
    lset(12n),
    xaObjWasmLoop(64n),
    lget(6n),
    lget(22n),
    lget(7n),
    mem(45n, 0n, 0n),
    op(106n),
    i32(255n),
    op(113n),
    ltee(22n),
    mem(58n, 0n, 0n),
    xaR5wAdd32(6n, 1n),
    xaR5wAdd32(7n, 1n),
    lget(12n),
    i32(1n),
    op(107n),
    ltee(12n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    else_(),
    lget(5n),
    i32(3n),
    op(70n),
    if_(64n),
    i32(0n),
    lset(22n),
    lget(9n),
    ltee(11n),
    lset(12n),
    xaObjWasmLoop(64n),
    lget(6n),
    lget(22n),
    lget(8n),
    mem(45n, 0n, 0n),
    op(106n),
    i32(1n),
    op(118n),
    lget(7n),
    mem(45n, 0n, 0n),
    op(106n),
    i32(255n),
    op(113n),
    ltee(22n),
    mem(58n, 0n, 0n),
    xaR5wAdd32(6n, 1n),
    xaR5wAdd32(7n, 1n),
    xaR5wAdd32(8n, 1n),
    lget(12n),
    i32(1n),
    op(107n),
    ltee(12n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    else_(),
    lget(5n),
    i32(5n),
    op(70n),
    if_(64n),
    i32(0n),
    lset(22n),
    lget(9n),
    ltee(11n),
    lset(12n),
    xaObjWasmLoop(64n),
    lget(6n),
    lget(22n),
    i32(1n),
    op(118n),
    lget(7n),
    mem(45n, 0n, 0n),
    op(106n),
    i32(255n),
    op(113n),
    ltee(22n),
    mem(58n, 0n, 0n),
    xaR5wAdd32(6n, 1n),
    xaR5wAdd32(7n, 1n),
    lget(12n),
    i32(1n),
    op(107n),
    ltee(12n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    else_(),
    lget(5n),
    i32(4n),
    op(70n),
    if_(64n),
    i32(0n),
    lset(22n),
    i32(0n),
    lset(23n),
    lget(9n),
    ltee(11n),
    lset(12n),
    xaObjWasmLoop(64n),
    lget(8n),
    mem(45n, 0n, 0n),
    ltee(24n),
    lget(23n),
    op(107n),
    ltee(25n),
    lget(22n),
    lget(23n),
    op(107n),
    ltee(26n),
    op(106n),
    lset(27n),
    lget(25n),
    i32(0n),
    op(72n),
    if_(64n),
    i32(0n),
    lget(25n),
    op(107n),
    lset(25n),
    end(),
    lget(26n),
    i32(0n),
    op(72n),
    if_(64n),
    i32(0n),
    lget(26n),
    op(107n),
    lset(26n),
    end(),
    lget(27n),
    i32(0n),
    op(72n),
    if_(64n),
    i32(0n),
    lget(27n),
    op(107n),
    lset(27n),
    end(),
    lget(22n),
    lset(28n),
    lget(26n),
    lget(25n),
    op(72n),
    if_(64n),
    lget(26n),
    lset(25n),
    lget(24n),
    lset(28n),
    end(),
    lget(27n),
    lget(25n),
    op(72n),
    if_(64n),
    lget(23n),
    lset(28n),
    end(),
    lget(6n),
    lget(28n),
    lget(7n),
    mem(45n, 0n, 0n),
    op(106n),
    i32(255n),
    op(113n),
    ltee(22n),
    mem(58n, 0n, 0n),
    lget(24n),
    lset(23n),
    xaR5wAdd32(6n, 1n),
    xaR5wAdd32(7n, 1n),
    xaR5wAdd32(8n, 1n),
    lget(12n),
    i32(1n),
    op(107n),
    ltee(12n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    end(),
    end(),
    end(),
    end(),
    end()
  );
}

/**
 * Emit SIMD128 `rt_r5_png_unfilter_hw(fbm, dp, rp, pp, rb) -> done`.
 * Accelerates Up (16B/iter across all bpp), bpp=1 tight loops, and bpp in {2, 3, 4} SIMD loops.
 */
// local
function xaR5wPngUnfilterRec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR5wWrap(0n, 5n),
    xaR5wWrap(1n, 6n),
    xaR5wWrap(2n, 7n),
    xaR5wWrap(3n, 8n),
    xaR5wWrap(4n, 9n),
    lget(5n),
    i32(4n),
    op(118n),
    i32(15n),
    op(113n),
    lset(10n),
    lget(5n),
    i32(15n),
    op(113n),
    lset(5n),
    i32(0n),
    lset(11n),
    lget(5n),
    i32(2n),
    op(70n),
    if_(64n),
    lget(9n),
    i32(16n),
    op(79n),
    if_(64n),
    lget(9n),
    i32(-16n),
    op(113n),
    ltee(11n),
    lset(12n),
    xaObjWasmLoop(64n),
    lget(6n),
    lget(7n),
    xaR5wVld(0n),
    lget(8n),
    xaR5wVld(0n),
    xaObjWasmSimd(110n),
    xaR5wVst(0n),
    xaR5wAdd32(6n, 16n),
    xaR5wAdd32(7n, 16n),
    xaR5wAdd32(8n, 16n),
    lget(12n),
    i32(16n),
    op(107n),
    ltee(12n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    end(),
    else_(),
    lget(10n),
    i32(1n),
    op(70n),
    if_(64n),
    xaR5wPngBpp1(),
    else_(),
    lget(9n),
    i32(4n),
    op(79n),
    lget(10n),
    i32(2n),
    op(70n),
    lget(10n),
    i32(3n),
    op(70n),
    op(114n),
    lget(10n),
    i32(4n),
    op(70n),
    op(114n),
    op(113n),
    if_(64n),
    lget(5n),
    i32(4n),
    op(70n),
    if_(64n),
    i32(0n),
    xaObjWasmSimd(17n),
    ltee(13n),
    lset(14n),
    i32(255n),
    xaObjWasmSimd(16n),
    lset(21n),
    xaObjWasmLoop(64n),
    lget(7n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(137n),
    lset(15n),
    lget(8n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(137n),
    lset(16n),
    lget(16n),
    lget(14n),
    xaObjWasmSimd(145n),
    ltee(17n),
    lget(13n),
    lget(14n),
    xaObjWasmSimd(145n),
    ltee(18n),
    xaObjWasmSimd(142n),
    xaObjWasmSimd(128n),
    lset(19n),
    lget(17n),
    xaObjWasmSimd(128n),
    lset(17n),
    lget(18n),
    xaObjWasmSimd(128n),
    lset(18n),
    lget(17n),
    lget(18n),
    xaObjWasmSimd(150n),
    lget(19n),
    xaObjWasmSimd(150n),
    lset(20n),
    lget(13n),
    lget(16n),
    lget(14n),
    lget(18n),
    lget(20n),
    xaObjWasmSimd(45n),
    xaObjWasmSimd(82n),
    lget(17n),
    lget(20n),
    xaObjWasmSimd(45n),
    xaObjWasmSimd(82n),
    lget(15n),
    xaObjWasmSimd(142n),
    lget(21n),
    xaObjWasmSimd(78n),
    ltee(13n),
    lget(13n),
    xaObjWasmSimd(102n),
    xaObjWasmSimdBytes(27n, [0n]),
    lset(12n),
    lget(16n),
    lset(14n),
    xaR5wPngStPx(12n),
    end(),
    else_(),
    lget(5n),
    i32(1n),
    op(70n),
    lget(5n),
    i32(6n),
    op(70n),
    op(114n),
    if_(64n),
    i32(0n),
    xaObjWasmSimd(17n),
    lset(13n),
    xaObjWasmLoop(64n),
    lget(13n),
    lget(7n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(110n),
    ltee(13n),
    xaObjWasmSimdBytes(27n, [0n]),
    lset(12n),
    xaR5wPngStPx(12n),
    end(),
    else_(),
    lget(5n),
    i32(3n),
    op(70n),
    lget(5n),
    i32(5n),
    op(70n),
    op(114n),
    if_(64n),
    i32(0n),
    xaObjWasmSimd(17n),
    ltee(13n),
    lset(16n),
    i32(1n),
    xaObjWasmSimd(15n),
    lset(21n),
    xaObjWasmLoop(64n),
    lget(5n),
    i32(3n),
    op(70n),
    if_(64n),
    lget(8n),
    xaR5wVld32z(0n),
    lset(16n),
    end(),
    lget(13n),
    lget(16n),
    xaObjWasmSimd(123n),
    lget(13n),
    lget(16n),
    xaObjWasmSimd(81n),
    lget(21n),
    xaObjWasmSimd(78n),
    xaObjWasmSimd(113n),
    lget(7n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(110n),
    ltee(13n),
    xaObjWasmSimdBytes(27n, [0n]),
    lset(12n),
    xaR5wPngStPx(12n),
    end(),
    end(),
    end(),
    end(),
    end(),
    end(),
    end(),
    lget(11n),
    op(173n)
  );
  return [
    "rt_r5_png_unfilter_hw",
    xaR5wRep(5n, 126n, null),
    [126n],
    xaR5wRep(8n, 127n, xaR5wRep(9n, 123n, xaR5wRep(7n, 127n, null))),
    body
  ];
}

/**
 * Emit SIMD128 VP8L serial modes 5, 6, 10 (exact floor ~avgr_u(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half).
 * Locals: 4=op, 5=dp, 6=pp, 7=px, 8=done, 9=cnt, 10=v_ff/v_L, 11=v_L/v_TL, 12=v_T, 13=v_TR/v_df, 14=v_tmp.
 */
// local
function xaR5wVp8lExt(acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(4n),
    i32(5n),
    op(70n),
    if_(64n),
    i32(-1n),
    xaObjWasmSimd(15n),
    lset(10n),
    lget(5n),
    i32(4n),
    op(107n),
    xaR5wVld32z(0n),
    lset(11n),
    lget(7n),
    ltee(8n),
    lset(9n),
    xaObjWasmLoop(64n),
    lget(5n),
    lget(11n),
    lget(10n),
    xaObjWasmSimd(81n),
    lget(6n),
    xaR5wVld32z(8n),
    lget(10n),
    xaObjWasmSimd(81n),
    xaObjWasmSimd(123n),
    lget(6n),
    xaR5wVld32z(4n),
    lget(10n),
    xaObjWasmSimd(81n),
    xaObjWasmSimd(123n),
    lget(10n),
    xaObjWasmSimd(81n),
    lget(5n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(110n),
    ltee(11n),
    xaR5wVstLane(90n, 0n, 0n),
    xaR5wAdd32(5n, 4n),
    xaR5wAdd32(6n, 4n),
    lget(9n),
    i32(1n),
    op(107n),
    ltee(9n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    else_(),
    lget(4n),
    i32(6n),
    op(70n),
    if_(64n),
    i32(-1n),
    xaObjWasmSimd(15n),
    lset(10n),
    lget(5n),
    i32(4n),
    op(107n),
    xaR5wVld32z(0n),
    lset(11n),
    lget(7n),
    ltee(8n),
    lset(9n),
    xaObjWasmLoop(64n),
    lget(5n),
    lget(11n),
    lget(10n),
    xaObjWasmSimd(81n),
    lget(6n),
    xaR5wVld32z(0n),
    lget(10n),
    xaObjWasmSimd(81n),
    xaObjWasmSimd(123n),
    lget(10n),
    xaObjWasmSimd(81n),
    lget(5n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(110n),
    ltee(11n),
    xaR5wVstLane(90n, 0n, 0n),
    xaR5wAdd32(5n, 4n),
    xaR5wAdd32(6n, 4n),
    lget(9n),
    i32(1n),
    op(107n),
    ltee(9n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    else_(),
    lget(4n),
    i32(10n),
    op(70n),
    if_(64n),
    i32(-1n),
    xaObjWasmSimd(15n),
    lset(10n),
    lget(5n),
    i32(4n),
    op(107n),
    xaR5wVld32z(0n),
    lset(11n),
    lget(7n),
    ltee(8n),
    lset(9n),
    xaObjWasmLoop(64n),
    lget(5n),
    lget(11n),
    lget(10n),
    xaObjWasmSimd(81n),
    lget(6n),
    xaR5wVld32z(0n),
    lget(10n),
    xaObjWasmSimd(81n),
    xaObjWasmSimd(123n),
    lget(6n),
    xaR5wVld32z(4n),
    lget(10n),
    xaObjWasmSimd(81n),
    lget(6n),
    xaR5wVld32z(8n),
    lget(10n),
    xaObjWasmSimd(81n),
    xaObjWasmSimd(123n),
    xaObjWasmSimd(123n),
    lget(10n),
    xaObjWasmSimd(81n),
    lget(5n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(110n),
    ltee(11n),
    xaR5wVstLane(90n, 0n, 0n),
    xaR5wAdd32(5n, 4n),
    xaR5wAdd32(6n, 4n),
    lget(9n),
    i32(1n),
    op(107n),
    ltee(9n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    else_(),
    lget(4n),
    i32(12n),
    op(70n),
    if_(64n),
    lget(5n),
    i32(4n),
    op(107n),
    xaR5wVld32z(0n),
    lset(11n),
    lget(7n),
    ltee(8n),
    lset(9n),
    xaObjWasmLoop(64n),
    lget(5n),
    lget(11n),
    xaObjWasmSimd(137n),
    lget(6n),
    xaR5wVld32z(4n),
    xaObjWasmSimd(137n),
    xaObjWasmSimd(142n),
    lget(6n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(137n),
    xaObjWasmSimd(145n),
    ltee(12n),
    lget(12n),
    xaObjWasmSimd(102n),
    lget(5n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(110n),
    ltee(11n),
    xaR5wVstLane(90n, 0n, 0n),
    xaR5wAdd32(5n, 4n),
    xaR5wAdd32(6n, 4n),
    lget(9n),
    i32(1n),
    op(107n),
    ltee(9n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    else_(),
    lget(4n),
    i32(13n),
    op(70n),
    if_(64n),
    lget(5n),
    i32(4n),
    op(107n),
    xaR5wVld32z(0n),
    lset(11n),
    lget(7n),
    ltee(8n),
    lset(9n),
    xaObjWasmLoop(64n),
    lget(11n),
    xaObjWasmSimd(137n),
    lget(6n),
    xaR5wVld32z(4n),
    xaObjWasmSimd(137n),
    xaObjWasmSimd(142n),
    i32(1n),
    xaObjWasmSimd(141n),
    ltee(12n),
    lget(6n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(137n),
    xaObjWasmSimd(145n),
    ltee(13n),
    lget(13n),
    i32(15n),
    xaObjWasmSimd(141n),
    xaObjWasmSimd(142n),
    i32(1n),
    xaObjWasmSimd(140n),
    lget(12n),
    xaObjWasmSimd(142n),
    lset(14n),
    lget(5n),
    lget(14n),
    lget(14n),
    xaObjWasmSimd(102n),
    lget(5n),
    xaR5wVld32z(0n),
    xaObjWasmSimd(110n),
    ltee(11n),
    xaR5wVstLane(90n, 0n, 0n),
    xaR5wAdd32(5n, 4n),
    xaR5wAdd32(6n, 4n),
    lget(9n),
    i32(1n),
    op(107n),
    ltee(9n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    end(),
    end(),
    end(),
    end(),
    end()
  );
}

/**
 * Emit SIMD128 `rt_r5_vp8l_xform_hw(opm, dp, pp, px) -> done`.
 * Accelerates op 0, parallel ops 2/3/4/8/9 (4px/iter), and serial ops 5/6/10/12/13.
 */
// local
function xaR5wVp8lXformRec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR5wWrap(0n, 4n),
    xaR5wWrap(1n, 5n),
    xaR5wWrap(2n, 6n),
    xaR5wWrap(3n, 7n),
    lget(4n),
    i32(255n),
    op(113n),
    lset(4n),
    i32(0n),
    lset(8n),
    lget(4n),
    op(69n),
    if_(64n),
    lget(7n),
    i32(4n),
    op(79n),
    if_(64n),
    xaR5wVconst([1n, 255n, 1n, 255n, 5n, 255n, 5n, 255n, 9n, 255n, 9n, 255n, 13n, 255n, 13n, 255n]),
    lset(10n),
    lget(7n),
    i32(-4n),
    op(113n),
    ltee(8n),
    lset(9n),
    xaObjWasmLoop(64n),
    lget(5n),
    lget(5n),
    xaR5wVld(0n),
    ltee(11n),
    lget(11n),
    lget(10n),
    xaObjWasmSimd(14n),
    xaObjWasmSimd(110n),
    xaR5wVst(0n),
    xaR5wAdd32(5n, 16n),
    lget(9n),
    i32(4n),
    op(107n),
    ltee(9n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    end(),
    else_(),
    lget(4n),
    i32(14n),
    op(70n),
    if_(64n),
    lget(7n),
    i32(4n),
    op(79n),
    if_(64n),
    lget(6n),
    op(44n),
    op(0n),
    op(0n),
    i32(65535n),
    op(113n),
    xaObjWasmSimd(17n),
    lset(10n),
    lget(6n),
    op(44n),
    op(0n),
    op(1n),
    i32(65535n),
    op(113n),
    xaObjWasmSimd(17n),
    lset(11n),
    lget(6n),
    op(44n),
    op(0n),
    op(2n),
    i32(65535n),
    op(113n),
    xaObjWasmSimd(17n),
    lset(12n),
    i32(16711680n),
    xaObjWasmSimd(17n),
    lset(13n),
    i32(255n),
    xaObjWasmSimd(17n),
    lset(14n),
    lget(7n),
    i32(-4n),
    op(113n),
    ltee(8n),
    lset(9n),
    xaObjWasmLoop(64n),
    lget(5n),
    xaR5wVld(0n),
    ltee(15n),
    i32(8n),
    xaObjWasmSimd(140n),
    ltee(16n),
    lget(10n),
    xaObjWasmSimd(149n),
    i32(5n),
    xaObjWasmSimd(140n),
    i32(16n),
    xaObjWasmSimd(171n),
    lget(13n),
    xaObjWasmSimd(78n),
    lget(15n),
    xaObjWasmSimd(110n),
    lset(15n),
    lget(5n),
    lget(15n),
    lget(16n),
    lget(11n),
    xaObjWasmSimd(149n),
    i32(5n),
    xaObjWasmSimd(140n),
    lget(15n),
    i32(8n),
    xaObjWasmSimd(139n),
    i32(8n),
    xaObjWasmSimd(140n),
    i32(16n),
    xaObjWasmSimd(173n),
    lget(12n),
    xaObjWasmSimd(149n),
    i32(5n),
    xaObjWasmSimd(140n),
    xaObjWasmSimd(142n),
    lget(14n),
    xaObjWasmSimd(78n),
    xaObjWasmSimd(110n),
    xaR5wVst(0n),
    xaR5wAdd32(5n, 16n),
    lget(9n),
    i32(4n),
    op(107n),
    ltee(9n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    end(),
    else_(),
    lget(4n),
    i32(2n),
    op(70n),
    lget(4n),
    i32(3n),
    op(70n),
    op(114n),
    lget(4n),
    i32(4n),
    op(70n),
    op(114n),
    if_(64n),
    lget(7n),
    i32(4n),
    op(79n),
    if_(64n),
    lget(4n),
    i32(2n),
    op(70n),
    if_(64n),
    xaR5wAdd32(6n, 4n),
    else_(),
    lget(4n),
    i32(3n),
    op(70n),
    if_(64n),
    xaR5wAdd32(6n, 8n),
    end(),
    end(),
    lget(7n),
    i32(-4n),
    op(113n),
    ltee(8n),
    lset(9n),
    xaObjWasmLoop(64n),
    lget(5n),
    lget(5n),
    xaR5wVld(0n),
    lget(6n),
    xaR5wVld(0n),
    xaObjWasmSimd(110n),
    xaR5wVst(0n),
    xaR5wAdd32(5n, 16n),
    xaR5wAdd32(6n, 16n),
    lget(9n),
    i32(4n),
    op(107n),
    ltee(9n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    end(),
    else_(),
    lget(4n),
    i32(8n),
    op(70n),
    lget(4n),
    i32(9n),
    op(70n),
    op(114n),
    if_(64n),
    lget(7n),
    i32(4n),
    op(79n),
    if_(64n),
    lget(4n),
    i32(9n),
    op(70n),
    if_(64n),
    xaR5wAdd32(6n, 4n),
    end(),
    i32(1n),
    xaObjWasmSimd(15n),
    lset(10n),
    lget(7n),
    i32(-4n),
    op(113n),
    ltee(8n),
    lset(9n),
    xaObjWasmLoop(64n),
    lget(6n),
    xaR5wVld(0n),
    lset(11n),
    lget(6n),
    xaR5wVld(4n),
    lset(12n),
    lget(5n),
    lget(5n),
    xaR5wVld(0n),
    lget(11n),
    lget(12n),
    xaObjWasmSimd(123n),
    lget(11n),
    lget(12n),
    xaObjWasmSimd(81n),
    lget(10n),
    xaObjWasmSimd(78n),
    xaObjWasmSimd(113n),
    xaObjWasmSimd(110n),
    xaR5wVst(0n),
    xaR5wAdd32(5n, 16n),
    xaR5wAdd32(6n, 16n),
    lget(9n),
    i32(4n),
    op(107n),
    ltee(9n),
    i32(0n),
    op(74n),
    xaObjWasmBrIf(0n),
    end(),
    end(),
    else_(),
    xaR5wVp8lExt(),
    end(),
    end(),
    end(),
    end(),
    lget(8n),
    op(173n)
  );
  return [
    "rt_r5_vp8l_xform_hw",
    xaR5wRep(4n, 126n, null),
    [126n],
    xaR5wRep(6n, 127n, xaR5wRep(7n, 123n, null)),
    body
  ];
}

/** Pack two signed 16-bit constants into one 32-bit word for i32x4.splat. */
// local
function xaR5wP16(a: unknown, b: unknown): unknown {
  return (al_mod((a + 65536n), 65536n) + (al_mod((b + 65536n), 65536n) * 65536n));
}

/** Emit 8x8 i16 in-register transpose on v128 locals [base..base+7] using scratch [tmp..tmp+7]. */
// local
function xaR5wTr8x8I16(base: unknown, tmp: unknown, acc: unknown): unknown {
  const lo16 = [0n, 1n, 16n, 17n, 2n, 3n, 18n, 19n, 4n, 5n, 20n, 21n, 6n, 7n, 22n, 23n];
  const hi16 = [8n, 9n, 24n, 25n, 10n, 11n, 26n, 27n, 12n, 13n, 28n, 29n, 14n, 15n, 30n, 31n];
  const lo32 = [0n, 1n, 2n, 3n, 16n, 17n, 18n, 19n, 4n, 5n, 6n, 7n, 20n, 21n, 22n, 23n];
  const hi32 = [8n, 9n, 10n, 11n, 24n, 25n, 26n, 27n, 12n, 13n, 14n, 15n, 28n, 29n, 30n, 31n];
  const lo64 = [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 16n, 17n, 18n, 19n, 20n, 21n, 22n, 23n];
  const hi64 = [8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n, 24n, 25n, 26n, 27n, 28n, 29n, 30n, 31n];
  const r0 = base;
  const r1 = (base + 1n);
  const r2 = (base + 2n);
  const r3 = (base + 3n);
  const r4 = (base + 4n);
  const r5 = (base + 5n);
  const r6 = (base + 6n);
  const r7 = (base + 7n);
  const t0 = tmp;
  const t1 = (tmp + 1n);
  const t2 = (tmp + 2n);
  const t3 = (tmp + 3n);
  const t4 = (tmp + 4n);
  const t5 = (tmp + 5n);
  const t6 = (tmp + 6n);
  const t7 = (tmp + 7n);
  return xaBeWasmAsm(
    acc,
    lget(r0),
    lget(r1),
    xaR5wShuf(lo16),
    lset(t0),
    lget(r0),
    lget(r1),
    xaR5wShuf(hi16),
    lset(t1),
    lget(r2),
    lget(r3),
    xaR5wShuf(lo16),
    lset(t2),
    lget(r2),
    lget(r3),
    xaR5wShuf(hi16),
    lset(t3),
    lget(r4),
    lget(r5),
    xaR5wShuf(lo16),
    lset(t4),
    lget(r4),
    lget(r5),
    xaR5wShuf(hi16),
    lset(t5),
    lget(r6),
    lget(r7),
    xaR5wShuf(lo16),
    lset(t6),
    lget(r6),
    lget(r7),
    xaR5wShuf(hi16),
    lset(t7),
    lget(t0),
    lget(t2),
    xaR5wShuf(lo32),
    lset(r0),
    lget(t0),
    lget(t2),
    xaR5wShuf(hi32),
    lset(r1),
    lget(t1),
    lget(t3),
    xaR5wShuf(lo32),
    lset(r2),
    lget(t1),
    lget(t3),
    xaR5wShuf(hi32),
    lset(r3),
    lget(t4),
    lget(t6),
    xaR5wShuf(lo32),
    lset(r4),
    lget(t4),
    lget(t6),
    xaR5wShuf(hi32),
    lset(r5),
    lget(t5),
    lget(t7),
    xaR5wShuf(lo32),
    lset(r6),
    lget(t5),
    lget(t7),
    xaR5wShuf(hi32),
    lset(r7),
    lget(r0),
    lget(r4),
    xaR5wShuf(lo64),
    lset(t0),
    lget(r0),
    lget(r4),
    xaR5wShuf(hi64),
    lset(t1),
    lget(r1),
    lget(r5),
    xaR5wShuf(lo64),
    lset(t2),
    lget(r1),
    lget(r5),
    xaR5wShuf(hi64),
    lset(t3),
    lget(r2),
    lget(r6),
    xaR5wShuf(lo64),
    lset(t4),
    lget(r2),
    lget(r6),
    xaR5wShuf(hi64),
    lset(t5),
    lget(r3),
    lget(r7),
    xaR5wShuf(lo64),
    lset(t6),
    lget(r3),
    lget(r7),
    xaR5wShuf(hi64),
    lset(t7),
    lget(t0),
    lset(r0),
    lget(t1),
    lset(r1),
    lget(t2),
    lset(r2),
    lget(t3),
    lset(r3),
    lget(t4),
    lset(r4),
    lget(t5),
    lset(r5),
    lget(t6),
    lset(r6),
    lget(t7),
    lset(r7)
  );
}

/** Push i32x4.dot_i16x8_s(pA, splat(cA)) + i32x4.dot_i16x8_s(pB, splat(cB)) onto Wasm stack. */
// local
function xaR5wDot4(pa: unknown, ca: unknown, pb: unknown, cb: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(pa),
    i32(ca),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(186n),
    lget(pb),
    i32(cb),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(186n),
    xaObjWasmSimd(174n)
  );
}

/** Store one IDCT 4-col half output lane k: hi-p=nil stores to t_k (18+k), hi-p=t narrows (t_k, hi_k) to r_k (10+k). */
// local
function xaR5wIdctSt(hiP: unknown, shift: unknown, k: unknown, tloc: unknown, opSign: unknown, sloc: unknown, a: unknown): unknown {
  if (al_truthy(hiP)) {
    return xaBeWasmAsm(
      a,
      lget((18n + k)),
      lget(tloc),
      lget(sloc),
      xaObjWasmSimd(opSign),
      i32(shift),
      xaObjWasmSimd(172n),
      xaObjWasmSimd(133n),
      lset((10n + k))
    );
  } else {
    return xaBeWasmAsm(
      a,
      lget(tloc),
      lget(sloc),
      xaObjWasmSimd(opSign),
      i32(shift),
      xaObjWasmSimd(172n),
      lset((18n + k))
    );
  }
}

/**
 * Emit one 4-col IDCT half (hi-p=nil stores 8 i32x4 into t0..t7; hi-p=t narrows (t_k, hi_k) into r0..r7).
 * Locals: r0..r7 at base (10..17), t0..t7 at tmp (18..25), e0..e7 at 26..33, p0..p3 at 34..37.
 */
// local
function xaR5wIdctHalf(hiP: unknown, bias: unknown, shift: unknown, acc: unknown): unknown {
  const shf = (
    al_truthy(hiP)
      ? [8n, 9n, 24n, 25n, 10n, 11n, 26n, 27n, 12n, 13n, 28n, 29n, 14n, 15n, 30n, 31n]
      : [0n, 1n, 16n, 17n, 2n, 3n, 18n, 19n, 4n, 5n, 20n, 21n, 6n, 7n, 22n, 23n]
  );
  const a0 = xaBeWasmAsm(
    acc,
    lget(10n),
    lget(14n),
    xaR5wShuf(shf),
    lset(34n),
    lget(12n),
    lget(16n),
    xaR5wShuf(shf),
    lset(35n),
    lget(17n),
    lget(15n),
    xaR5wShuf(shf),
    lset(36n),
    lget(13n),
    lget(11n),
    xaR5wShuf(shf),
    lset(37n),
    lget(34n),
    i32(xaR5wP16(8192n, 8192n)),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(186n),
    lset(30n),
    lget(34n),
    i32(xaR5wP16(8192n, -8192n)),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(186n),
    lset(31n),
    lget(35n),
    i32(xaR5wP16(4433n, -10704n)),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(186n),
    lset(32n),
    lget(35n),
    i32(xaR5wP16(10703n, 4433n)),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(186n),
    lset(33n),
    lget(30n),
    lget(33n),
    xaObjWasmSimd(174n),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    lset(26n),
    lget(30n),
    lget(33n),
    xaObjWasmSimd(177n),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    lset(27n),
    lget(31n),
    lget(32n),
    xaObjWasmSimd(174n),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    lset(28n),
    lget(31n),
    lget(32n),
    xaObjWasmSimd(177n),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    lset(29n),
    xaR5wDot4(36n, xaR5wP16(-11363n, 9633n), 37n, xaR5wP16(-6436n, 2260n)),
    lset(30n),
    xaR5wDot4(36n, xaR5wP16(9633n, 2261n), 37n, xaR5wP16(-11362n, 6437n)),
    lset(31n),
    xaR5wDot4(36n, xaR5wP16(-6436n, -11362n), 37n, xaR5wP16(-2259n, 9633n)),
    lset(32n),
    xaR5wDot4(36n, xaR5wP16(2260n, 6437n), 37n, xaR5wP16(9633n, 11363n)),
    lset(33n)
  );
  return xaR5wIdctSt(hiP, shift, 7n, 26n, 177n, 33n, xaR5wIdctSt(hiP, shift, 6n, 28n, 177n, 32n, xaR5wIdctSt(hiP, shift, 5n, 29n, 177n, 31n, xaR5wIdctSt(hiP, shift, 4n, 27n, 177n, 30n, xaR5wIdctSt(hiP, shift, 3n, 27n, 174n, 30n, xaR5wIdctSt(hiP, shift, 2n, 29n, 174n, 31n, xaR5wIdctSt(hiP, shift, 1n, 28n, 174n, 32n, xaR5wIdctSt(hiP, shift, 0n, 26n, 174n, 33n, a0))))))));
}

/** Load 8 i64 coefficients of row `r` from `[cp + r*64]`, OR (cv+1024) into local 8, pack 8 i16s into local (10+r). */
// local
function xaR5wIdctLdRow(r: unknown, c: unknown, acc: unknown): unknown {
  if ((c >= 8n)) {
    return acc;
  } else {
    return xaR5wIdctLdRow(r, al_wrap((c + 1n)), xaBeWasmAsm(
      acc,
      lget(6n),
      mem(41n, 3n, al_wrap((al_wrap((al_wrap((r * 8n)) + c)) * 8n))),
      ltee(9n),
      i64(1024n),
      op(124n),
      lget(8n),
      op(132n),
      lset(8n),
      lget(9n),
      op(167n),
      xaObjWasmSimdBytes(26n, [c])
    ));
  }
}

/** Load all 8 rows of i64 coefficients into v128 locals 10..17 with single-pass [-1024, 1023] range accumulator. */
// local
function xaR5wIdctLdAll(r: unknown, acc: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    return xaR5wIdctLdAll(al_wrap((r + 1n)), xaBeWasmAsm(xaR5wIdctLdRow(r, 0n, xaBeWasmAsm(acc, i32(0n), xaObjWasmSimd(17n))), lset((10n + r))));
  }
}

/** Store 8 rows of 8 clamped u8 pixels from v128 locals 10..17 into [dp + r * stride_b]. */
// local
function xaR5wIdctStAll(r: unknown, acc: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    return xaR5wIdctStAll(al_wrap((r + 1n)), xaBeWasmAsm(
      acc,
      lget(4n),
      lget((10n + r)),
      i32(128n),
      xaObjWasmSimd(16n),
      xaObjWasmSimd(142n),
      ltee(18n),
      lget(18n),
      xaObjWasmSimd(102n),
      xaR5wVstLane(91n, 0n, 0n),
      lget(4n),
      lget(5n),
      op(106n),
      lset(4n)
    ));
  }
}

/** Emit SIMD128 `rt_r5_idct8x8_hw(dp, stride4, cp, mode) -> 1` (returns 0 if any |c| > 1023). */
// local
function xaR5wIdct8x8Rec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR5wWrap(0n, 4n),
    xaR5wWrap(1n, 5n),
    xaR5wWrap(2n, 6n),
    lget(5n),
    i32(2n),
    op(116n),
    lset(5n),
    i64(0n),
    lset(8n),
    xaR5wIdctLdAll(0n),
    lget(8n),
    i64(-2048n),
    op(131n),
    op(80n),
    if_(126n),
    xaR5wIdctHalf(null, 1024n, 11n),
    xaR5wIdctHalf(true, 1024n, 11n),
    xaR5wTr8x8I16(10n, 18n),
    xaR5wIdctHalf(null, 131072n, 18n),
    xaR5wIdctHalf(true, 131072n, 18n),
    xaR5wTr8x8I16(10n, 18n),
    xaR5wIdctStAll(0n),
    i64(1n),
    else_(),
    i64(0n),
    end()
  );
  return [
    "rt_r5_idct8x8_hw",
    xaR5wRep(4n, 126n, null),
    [126n],
    xaR5wRep(4n, 127n, xaR5wRep(2n, 126n, xaR5wRep(28n, 123n, null))),
    body
  ];
}

/** Store one FDCT 4-col half output lane k: hi-p=nil stores to t_k (26+k), hi-p=t narrows (t_k, hi_k) to r_k (18+k). */
// local
function xaR5wFdctSt(hiP: unknown, k: unknown, a: unknown): unknown {
  if (al_truthy(hiP)) {
    return xaBeWasmAsm(a, lset(42n), lget((26n + k)), lget(42n), xaObjWasmSimd(133n), lset((18n + k)));
  } else {
    return xaBeWasmAsm(a, lset((26n + k)));
  }
}

/**
 * Emit one 4-col FDCT half on v128 locals 18..25 (hi-p=nil -> t0..t7 at 26..33; hi-p=t -> narrow into 18..25).
 * Scratch: b0..b3 at 34..37 (t10,t13,t11,t12 / t4..t7), p0..p3 at 38..41.
 */
// local
function xaR5wFdctHalf(hiP: unknown, p2: unknown, acc: unknown): unknown {
  const shf = (
    al_truthy(hiP)
      ? [8n, 9n, 24n, 25n, 10n, 11n, 26n, 27n, 12n, 13n, 28n, 29n, 14n, 15n, 30n, 31n]
      : [0n, 1n, 16n, 17n, 2n, 3n, 18n, 19n, 4n, 5n, 20n, 21n, 6n, 7n, 22n, 23n]
  );
  const bias = (al_truthy(p2) ? 16384n : 1024n);
  const sh = (al_truthy(p2) ? 15n : 11n);
  const a0 = xaBeWasmAsm(
    acc,
    lget(18n),
    lget(25n),
    xaObjWasmSimd(142n),
    lset(34n),
    lget(19n),
    lget(24n),
    xaObjWasmSimd(142n),
    lset(35n),
    lget(20n),
    lget(23n),
    xaObjWasmSimd(142n),
    lset(36n),
    lget(21n),
    lget(22n),
    xaObjWasmSimd(142n),
    lset(37n),
    lget(18n),
    lget(25n),
    xaObjWasmSimd(145n),
    lset(38n),
    lget(19n),
    lget(24n),
    xaObjWasmSimd(145n),
    lset(39n),
    lget(20n),
    lget(23n),
    xaObjWasmSimd(145n),
    lset(40n),
    lget(21n),
    lget(22n),
    xaObjWasmSimd(145n),
    lset(41n),
    lget(41n),
    lget(40n),
    xaR5wShuf(shf),
    lset(42n),
    lget(39n),
    lget(38n),
    xaR5wShuf(shf),
    lset(39n),
    lget(42n),
    lset(38n),
    lget(34n),
    lget(37n),
    xaObjWasmSimd(142n),
    lget(35n),
    lget(36n),
    xaObjWasmSimd(142n),
    xaR5wShuf(shf),
    lset(40n),
    lget(35n),
    lget(36n),
    xaObjWasmSimd(145n),
    lget(34n),
    lget(37n),
    xaObjWasmSimd(145n),
    xaR5wShuf(shf),
    lset(41n)
  );
  const a1 = xaR5wFdctSt(hiP, 0n, (
    al_truthy(p2)
      ? xaBeWasmAsm(
        a0,
        lget(40n),
        i32(xaR5wP16(1n, 1n)),
        xaObjWasmSimd(17n),
        xaObjWasmSimd(186n),
        i32(2n),
        xaObjWasmSimd(17n),
        xaObjWasmSimd(174n),
        i32(2n),
        xaObjWasmSimd(172n)
      )
      : xaBeWasmAsm(
        a0,
        lget(40n),
        i32(xaR5wP16(1n, 1n)),
        xaObjWasmSimd(17n),
        xaObjWasmSimd(186n),
        i32(2n),
        xaObjWasmSimd(171n)
      )
  ));
  const a2 = xaR5wFdctSt(hiP, 4n, (
    al_truthy(p2)
      ? xaBeWasmAsm(
        a1,
        lget(40n),
        i32(xaR5wP16(1n, -1n)),
        xaObjWasmSimd(17n),
        xaObjWasmSimd(186n),
        i32(2n),
        xaObjWasmSimd(17n),
        xaObjWasmSimd(174n),
        i32(2n),
        xaObjWasmSimd(172n)
      )
      : xaBeWasmAsm(
        a1,
        lget(40n),
        i32(xaR5wP16(1n, -1n)),
        xaObjWasmSimd(17n),
        xaObjWasmSimd(186n),
        i32(2n),
        xaObjWasmSimd(171n)
      )
  ));
  const a3 = xaR5wFdctSt(hiP, 2n, xaBeWasmAsm(
    a2,
    lget(41n),
    i32(xaR5wP16(4433n, 10703n)),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(186n),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    i32(sh),
    xaObjWasmSimd(172n)
  ));
  const a4 = xaR5wFdctSt(hiP, 6n, xaBeWasmAsm(
    a3,
    lget(41n),
    i32(xaR5wP16(-10704n, 4433n)),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(186n),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    i32(sh),
    xaObjWasmSimd(172n)
  ));
  const a5 = xaR5wFdctSt(hiP, 7n, xaBeWasmAsm(
    a4,
    xaR5wDot4(38n, xaR5wP16(-11363n, 9633n), 39n, xaR5wP16(-6436n, 2260n)),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    i32(sh),
    xaObjWasmSimd(172n)
  ));
  const a6 = xaR5wFdctSt(hiP, 5n, xaBeWasmAsm(
    a5,
    xaR5wDot4(38n, xaR5wP16(9633n, 2261n), 39n, xaR5wP16(-11362n, 6437n)),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    i32(sh),
    xaObjWasmSimd(172n)
  ));
  const a7 = xaR5wFdctSt(hiP, 3n, xaBeWasmAsm(
    a6,
    xaR5wDot4(38n, xaR5wP16(-6436n, -11362n), 39n, xaR5wP16(-2259n, 9633n)),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    i32(sh),
    xaObjWasmSimd(172n)
  ));
  return xaR5wFdctSt(hiP, 1n, xaBeWasmAsm(
    a7,
    xaR5wDot4(38n, xaR5wP16(2260n, 6437n), 39n, xaR5wP16(9633n, 11363n)),
    i32(bias),
    xaObjWasmSimd(17n),
    xaObjWasmSimd(174n),
    i32(sh),
    xaObjWasmSimd(172n)
  ));
}

/** Load 8 rows of 8 u8s - 128 from [sp + r*stride] into v128 locals 18..25. */
// local
function xaR5wFdctLdAll(r: unknown, acc: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    return xaR5wFdctLdAll(al_wrap((r + 1n)), xaBeWasmAsm(
      acc,
      lget(8n),
      xaR5wVld64z(0n),
      xaObjWasmSimd(137n),
      i32(128n),
      xaObjWasmSimd(16n),
      xaObjWasmSimd(145n),
      lset((18n + r)),
      lget(8n),
      lget(9n),
      op(106n),
      lset(8n)
    ));
  }
}

/**
 * Quantize + zigzag scatter 8 lanes (c=0..7) of current row `v42` at row index `local 12`.
 * Uses divide-free 24-bit reciprocal table at `local 11` (`rtab`); updates `local 13` (`lnz`).
 */
// local
function xaR5wFdctQuantCols(c: unknown, acc: unknown): unknown {
  if ((c >= 8n)) {
    return acc;
  } else {
    return xaR5wFdctQuantCols(al_wrap((c + 1n)), xaBeWasmAsm(
      acc,
      lget(42n),
      xaObjWasmSimdBytes(24n, [c]),
      ltee(14n),
      i32(31n),
      op(117n),
      ltee(16n),
      lget(14n),
      op(115n),
      lget(16n),
      op(107n),
      lset(14n),
      lget(10n),
      lget(12n),
      i32(3n),
      op(116n),
      i32(c),
      op(106n),
      i32(3n),
      op(116n),
      op(106n),
      mem(40n, 2n, 0n),
      lset(15n),
      lget(14n),
      lget(15n),
      i32(2n),
      op(116n),
      op(106n),
      i32(3n),
      op(118n),
      op(173n),
      lget(11n),
      lget(15n),
      i32(2n),
      op(116n),
      op(106n),
      mem(53n, 2n, 0n),
      op(126n),
      i64(24n),
      op(136n),
      lset(17n),
      lget(16n),
      if_(64n),
      i64(0n),
      lget(17n),
      op(125n),
      lset(17n),
      end(),
      lget(12n),
      i32(c),
      op(106n),
      ltee(15n),
      i32(7n),
      op(76n),
      if_(127n),
      lget(15n),
      lget(15n),
      i32(1n),
      op(106n),
      op(108n),
      i32(1n),
      op(118n),
      lget(15n),
      i32(1n),
      op(113n),
      if_(127n),
      lget(12n),
      else_(),
      i32(c),
      end(),
      op(106n),
      else_(),
      i32(14n),
      lget(15n),
      op(107n),
      lset(14n),
      i32(64n),
      lget(14n),
      i32(1n),
      op(106n),
      lget(14n),
      i32(2n),
      op(106n),
      op(108n),
      i32(1n),
      op(118n),
      op(107n),
      lget(15n),
      i32(1n),
      op(113n),
      if_(127n),
      lget(12n),
      else_(),
      i32(c),
      end(),
      lget(15n),
      i32(7n),
      op(107n),
      op(107n),
      op(106n),
      end(),
      lset(14n),
      lget(7n),
      lget(14n),
      i32(3n),
      op(116n),
      op(106n),
      lget(17n),
      mem(55n, 3n, 0n),
      lget(17n),
      i64(0n),
      op(82n),
      lget(14n),
      lget(13n),
      op(74n),
      op(113n),
      if_(64n),
      lget(14n),
      lset(13n),
      end()
    ));
  }
}

/** Emit SIMD128 `rt_r5_fdct8x8_hw(wsp, coff, sp, stride, qp, rtab) -> 1`. */
// local
function xaR5wFdct8x8Rec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR5wWrap(0n, 6n),
    xaR5wWrap(1n, 7n),
    xaR5wWrap(2n, 8n),
    xaR5wWrap(3n, 9n),
    xaR5wWrap(4n, 10n),
    xaR5wWrap(5n, 11n),
    lget(6n),
    lget(7n),
    i32(3n),
    op(116n),
    op(106n),
    lset(7n),
    xaR5wFdctLdAll(0n),
    xaR5wTr8x8I16(18n, 26n),
    xaR5wFdctHalf(null, null),
    xaR5wFdctHalf(true, null),
    xaR5wTr8x8I16(18n, 26n),
    xaR5wFdctHalf(null, true),
    xaR5wFdctHalf(true, true),
    i32(0n),
    lset(12n),
    i32(0n),
    lset(13n),
    xaObjWasmLoop(64n),
    lget(12n),
    op(69n),
    if_(123n),
    lget(18n),
    else_(),
    lget(12n),
    i32(1n),
    op(70n),
    if_(123n),
    lget(19n),
    else_(),
    lget(12n),
    i32(2n),
    op(70n),
    if_(123n),
    lget(20n),
    else_(),
    lget(12n),
    i32(3n),
    op(70n),
    if_(123n),
    lget(21n),
    else_(),
    lget(12n),
    i32(4n),
    op(70n),
    if_(123n),
    lget(22n),
    else_(),
    lget(12n),
    i32(5n),
    op(70n),
    if_(123n),
    lget(23n),
    else_(),
    lget(12n),
    i32(6n),
    op(70n),
    if_(123n),
    lget(24n),
    else_(),
    lget(25n),
    end(),
    end(),
    end(),
    end(),
    end(),
    end(),
    end(),
    lset(42n),
    xaR5wFdctQuantCols(0n),
    lget(12n),
    i32(1n),
    op(106n),
    ltee(12n),
    i32(8n),
    op(72n),
    xaObjWasmBrIf(0n),
    end(),
    lget(6n),
    lget(13n),
    op(173n),
    mem(55n, 3n, 0n),
    i64(1n)
  );
  return [
    "rt_r5_fdct8x8_hw",
    xaR5wRep(6n, 126n, null),
    [126n],
    xaR5wRep(11n, 127n, xaR5wRep(1n, 126n, xaR5wRep(25n, 123n, null))),
    body
  ];
}

/** Push unsigned byte |a - b| of two v128 locals onto Wasm stack. */
// local
function xaR5wLpfAdiff(a: unknown, b: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(a),
    lget(b),
    xaObjWasmSimd(115n),
    lget(b),
    lget(a),
    xaObjWasmSimd(115n),
    xaObjWasmSimd(80n)
  );
}

/** Apply signed saturating delta dloc to u8 v128 local rloc via XOR 0x80 (local 29): add-p -> add_sat_s else sub_sat_s. */
// local
function xaR5wLpfApply(rloc: unknown, dloc: unknown, addP: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(rloc),
    lget(29n),
    xaObjWasmSimd(81n),
    lget(dloc),
    xaObjWasmSimd((al_truthy(addP) ? 111n : 114n)),
    lget(29n),
    xaObjWasmSimd(81n),
    lset(rloc)
  );
}

/** Compute MB delta (a_nh_lo/hi in 30/31, 63 in 32) * fac + 63 >> 7 -> narrow_s into local 27. */
// local
function xaR5wLpfMbDelta(fac: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(30n),
    i32(fac),
    xaObjWasmSimd(16n),
    xaObjWasmSimd(149n),
    lget(32n),
    xaObjWasmSimd(142n),
    i32(7n),
    xaObjWasmSimd(140n),
    lget(31n),
    i32(fac),
    xaObjWasmSimd(16n),
    xaObjWasmSimd(149n),
    lget(32n),
    xaObjWasmSimd(142n),
    i32(7n),
    xaObjWasmSimd(140n),
    xaObjWasmSimd(101n),
    lset(27n)
  );
}

/** Emit 8x8 u8 in-register transpose on v128 locals 14..21 (p3..q3) using scratch 22..25. */
// local
function xaR5wLpfTr8x8(acc: unknown): unknown {
  const lo8 = [0n, 16n, 1n, 17n, 2n, 18n, 3n, 19n, 4n, 20n, 5n, 21n, 6n, 22n, 7n, 23n];
  const lo16 = [0n, 1n, 16n, 17n, 2n, 3n, 18n, 19n, 4n, 5n, 20n, 21n, 6n, 7n, 22n, 23n];
  const hi16 = [8n, 9n, 24n, 25n, 10n, 11n, 26n, 27n, 12n, 13n, 28n, 29n, 14n, 15n, 30n, 31n];
  const lo32 = [0n, 1n, 2n, 3n, 16n, 17n, 18n, 19n, 4n, 5n, 6n, 7n, 20n, 21n, 22n, 23n];
  const hi32 = [8n, 9n, 10n, 11n, 24n, 25n, 26n, 27n, 12n, 13n, 14n, 15n, 28n, 29n, 30n, 31n];
  const hi64 = [8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n, 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n];
  return xaBeWasmAsm(
    acc,
    lget(14n),
    lget(15n),
    xaR5wShuf(lo8),
    lset(22n),
    lget(16n),
    lget(17n),
    xaR5wShuf(lo8),
    lset(23n),
    lget(18n),
    lget(19n),
    xaR5wShuf(lo8),
    lset(24n),
    lget(20n),
    lget(21n),
    xaR5wShuf(lo8),
    lset(25n),
    lget(22n),
    lget(23n),
    xaR5wShuf(lo16),
    lset(14n),
    lget(22n),
    lget(23n),
    xaR5wShuf(hi16),
    lset(15n),
    lget(24n),
    lget(25n),
    xaR5wShuf(lo16),
    lset(16n),
    lget(24n),
    lget(25n),
    xaR5wShuf(hi16),
    lset(17n),
    lget(14n),
    lget(16n),
    xaR5wShuf(lo32),
    lset(22n),
    lget(14n),
    lget(16n),
    xaR5wShuf(hi32),
    lset(23n),
    lget(15n),
    lget(17n),
    xaR5wShuf(lo32),
    lset(24n),
    lget(15n),
    lget(17n),
    xaR5wShuf(hi32),
    lset(25n),
    lget(22n),
    lset(14n),
    lget(22n),
    lget(22n),
    xaR5wShuf(hi64),
    lset(15n),
    lget(23n),
    lset(16n),
    lget(23n),
    lget(23n),
    xaR5wShuf(hi64),
    lset(17n),
    lget(24n),
    lset(18n),
    lget(24n),
    lget(24n),
    xaR5wShuf(hi64),
    lset(19n),
    lget(25n),
    lset(20n),
    lget(25n),
    lget(25n),
    xaR5wShuf(hi64),
    lset(21n)
  );
}

/** Mask upper 8 bytes of v128 local 25 (fmask) when eight-only or when local 7 == 8. */
// local
function xaR5wLpfMask8(eightOnly: unknown, acc: unknown): unknown {
  if (al_truthy(eightOnly)) {
    return xaBeWasmAsm(
      acc,
      lget(25n),
      xaR5wVconst([255n, 255n, 255n, 255n, 255n, 255n, 255n, 255n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]),
      xaObjWasmSimd(78n),
      lset(25n)
    );
  } else {
    return xaBeWasmAsm(
      acc,
      lget(7n),
      i32(8n),
      op(70n),
      if_(64n),
      lget(25n),
      xaR5wVconst([255n, 255n, 255n, 255n, 255n, 255n, 255n, 255n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]),
      xaObjWasmSimd(78n),
      lset(25n),
      end()
    );
  }
}

/** Emit v128.load64_zero when ld64-p else v128.load. */
// local
function xaR5wVldSel(ld64P: unknown, acc: unknown): unknown {
  if (al_truthy(ld64P)) {
    return xaR5wVld64z(0n, acc);
  } else {
    return xaR5wVld(0n, acc);
  }
}

/** Emit v128.store64_lane 0 when st64-p else v128.store. */
// local
function xaR5wVstSel(st64P: unknown, acc: unknown): unknown {
  if (al_truthy(st64P)) {
    return xaR5wVstLane(91n, 0n, 0n, acc);
  } else {
    return xaR5wVst(0n, acc);
  }
}

/**
 * Core SIMD128 VP8 normal filter on v128 locals 14..21 (p3..q3).
 * Inputs: i32 locals 7=cnt, 8=thresh2, 9=lim, 10=hev, 11=is_mb.
 * Sets i32 local 12 = any_filtered (0/1), local 13 = nonhev_any (0/1).
 */
// local
function xaR5wLpfCore(eightOnly: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    i32(0n),
    xaObjWasmSimd(17n),
    lset(28n),
    i32(128n),
    xaObjWasmSimd(15n),
    lset(29n),
    xaR5wLpfAdiff(16n, 17n),
    xaR5wLpfAdiff(18n, 19n),
    xaObjWasmSimd(121n),
    ltee(22n),
    lget(10n),
    xaObjWasmSimd(15n),
    xaObjWasmSimd(115n),
    lget(28n),
    xaObjWasmSimd(35n),
    xaObjWasmSimd(77n),
    lset(24n),
    lget(22n),
    xaR5wLpfAdiff(15n, 16n),
    xaObjWasmSimd(121n),
    xaR5wLpfAdiff(19n, 20n),
    xaObjWasmSimd(121n),
    xaR5wLpfAdiff(14n, 15n),
    xaObjWasmSimd(121n),
    xaR5wLpfAdiff(20n, 21n),
    xaObjWasmSimd(121n),
    lget(9n),
    xaObjWasmSimd(15n),
    xaObjWasmSimd(115n),
    lget(28n),
    xaObjWasmSimd(35n),
    lset(25n),
    xaR5wLpfAdiff(17n, 18n),
    lset(22n),
    xaR5wLpfAdiff(16n, 19n),
    lset(23n),
    lget(8n),
    i32(1n),
    op(106n),
    xaObjWasmSimd(16n),
    ltee(26n),
    lget(22n),
    xaObjWasmSimd(137n),
    i32(2n),
    xaObjWasmSimd(139n),
    lget(23n),
    xaObjWasmSimd(137n),
    xaObjWasmSimd(142n),
    xaObjWasmSimd(49n),
    lget(26n),
    lget(22n),
    xaObjWasmSimd(138n),
    i32(2n),
    xaObjWasmSimd(139n),
    lget(23n),
    xaObjWasmSimd(138n),
    xaObjWasmSimd(142n),
    xaObjWasmSimd(49n),
    xaObjWasmSimd(101n),
    lget(25n),
    xaObjWasmSimd(78n),
    lset(25n),
    xaR5wLpfMask8(eightOnly),
    lget(25n),
    xaObjWasmSimd(83n),
    ltee(12n),
    if_(64n),
    lget(25n),
    lget(24n),
    xaObjWasmSimd(79n),
    ltee(26n),
    xaObjWasmSimd(83n),
    lset(13n),
    lget(18n),
    xaObjWasmSimd(137n),
    lget(17n),
    xaObjWasmSimd(137n),
    xaObjWasmSimd(145n),
    i32(3n),
    xaObjWasmSimd(16n),
    xaObjWasmSimd(149n),
    lset(30n),
    lget(18n),
    xaObjWasmSimd(138n),
    lget(17n),
    xaObjWasmSimd(138n),
    xaObjWasmSimd(145n),
    i32(3n),
    xaObjWasmSimd(16n),
    xaObjWasmSimd(149n),
    lset(31n),
    lget(16n),
    lget(29n),
    xaObjWasmSimd(81n),
    lget(19n),
    lget(29n),
    xaObjWasmSimd(81n),
    xaObjWasmSimd(114n),
    lset(27n),
    lget(30n),
    lget(27n),
    xaObjWasmSimd(135n),
    xaObjWasmSimd(142n),
    lget(31n),
    lget(27n),
    xaObjWasmSimd(136n),
    xaObjWasmSimd(142n),
    xaObjWasmSimd(101n),
    lget(25n),
    xaObjWasmSimd(78n),
    ltee(27n),
    i32(4n),
    xaObjWasmSimd(15n),
    xaObjWasmSimd(111n),
    i32(3n),
    xaObjWasmSimd(108n),
    lset(22n),
    lget(27n),
    i32(3n),
    xaObjWasmSimd(15n),
    xaObjWasmSimd(111n),
    i32(3n),
    xaObjWasmSimd(108n),
    lset(23n),
    lget(11n),
    if_(64n),
    lget(27n),
    lget(24n),
    xaObjWasmSimd(79n),
    ltee(27n),
    xaObjWasmSimd(135n),
    lset(30n),
    lget(27n),
    xaObjWasmSimd(136n),
    lset(31n),
    i32(63n),
    xaObjWasmSimd(16n),
    lset(32n),
    xaR5wLpfMbDelta(27n),
    lget(23n),
    lget(27n),
    lget(24n),
    xaObjWasmSimd(82n),
    lset(33n),
    xaR5wLpfApply(17n, 33n, true),
    lget(22n),
    lget(27n),
    lget(24n),
    xaObjWasmSimd(82n),
    lset(33n),
    xaR5wLpfApply(18n, 33n, null),
    lget(13n),
    if_(64n),
    xaR5wLpfMbDelta(18n),
    xaR5wLpfApply(16n, 27n, true),
    xaR5wLpfApply(19n, 27n, null),
    xaR5wLpfMbDelta(9n),
    xaR5wLpfApply(15n, 27n, true),
    xaR5wLpfApply(20n, 27n, null),
    end(),
    else_(),
    lget(30n),
    lget(31n),
    xaObjWasmSimd(101n),
    lget(26n),
    xaObjWasmSimd(78n),
    ltee(27n),
    i32(4n),
    xaObjWasmSimd(15n),
    xaObjWasmSimd(111n),
    i32(3n),
    xaObjWasmSimd(108n),
    lset(32n),
    lget(27n),
    i32(3n),
    xaObjWasmSimd(15n),
    xaObjWasmSimd(111n),
    i32(3n),
    xaObjWasmSimd(108n),
    lset(33n),
    lget(23n),
    lget(33n),
    lget(24n),
    xaObjWasmSimd(82n),
    lset(27n),
    xaR5wLpfApply(17n, 27n, true),
    lget(22n),
    lget(32n),
    lget(24n),
    xaObjWasmSimd(82n),
    lset(27n),
    xaR5wLpfApply(18n, 27n, null),
    lget(13n),
    if_(64n),
    lget(32n),
    xaObjWasmSimd(135n),
    i32(1n),
    xaObjWasmSimd(16n),
    xaObjWasmSimd(142n),
    i32(1n),
    xaObjWasmSimd(140n),
    lget(32n),
    xaObjWasmSimd(136n),
    i32(1n),
    xaObjWasmSimd(16n),
    xaObjWasmSimd(142n),
    i32(1n),
    xaObjWasmSimd(140n),
    xaObjWasmSimd(101n),
    lset(27n),
    xaR5wLpfApply(16n, 27n, true),
    xaR5wLpfApply(19n, 27n, null),
    end(),
    end(),
    end()
  );
}

/** Load 8 rows of 16B (or 8B when ld64-p) at [ptr=local 4] advancing by stride (local 6) into v128 locals 14..21. */
// local
function xaR5wLpfLd8(r: unknown, ld64P: unknown, acc: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    return xaR5wLpfLd8(al_wrap((r + 1n)), ld64P, xaBeWasmAsm(
      acc,
      lget(4n),
      xaR5wVldSel(ld64P),
      lset((14n + r)),
      lget(4n),
      lget(6n),
      op(106n),
      lset(4n)
    ));
  }
}

/** Store 8 transposed V-chunk rows from v128 locals 14..21 into [local 4 + r*stride]: kind 0=2B, 1=4B, 2=6B. */
// local
function xaR5wLpfVst8(r: unknown, kind: unknown, acc: unknown): unknown {
  if ((r >= 8n)) {
    return acc;
  } else {
    return xaR5wLpfVst8(al_wrap((r + 1n)), kind, ((kind === 0n) ? xaBeWasmAsm(
      acc,
      lget(4n),
      i32(1n),
      op(107n),
      lget((14n + r)),
      xaObjWasmSimdBytes(29n, [0n]),
      i64(24n),
      op(136n),
      op(167n),
      mem(59n, 0n, 0n),
      lget(4n),
      lget(6n),
      op(106n),
      lset(4n)
    ) : ((kind === 1n) ? xaBeWasmAsm(
      acc,
      lget(4n),
      i32(2n),
      op(107n),
      lget((14n + r)),
      xaObjWasmSimdBytes(29n, [0n]),
      i64(16n),
      op(136n),
      op(167n),
      mem(54n, 0n, 0n),
      lget(4n),
      lget(6n),
      op(106n),
      lset(4n)
    ) : xaBeWasmAsm(
      acc,
      lget(4n),
      i32(3n),
      op(107n),
      lget((14n + r)),
      xaObjWasmSimdBytes(29n, [0n]),
      i64(8n),
      op(136n),
      op(167n),
      mem(54n, 0n, 0n),
      lget(4n),
      i32(1n),
      op(106n),
      lget((14n + r)),
      xaObjWasmSimdBytes(29n, [0n]),
      i64(40n),
      op(136n),
      op(167n),
      mem(59n, 0n, 0n),
      lget(4n),
      lget(6n),
      op(106n),
      lset(4n)
    ))));
  }
}

/** Store one H-16 or H-8 LPF row v into [local 4]. */
// local
function xaR5wLpfHst1(st64P: unknown, v: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(acc, lget(4n), lget(v), xaR5wVstSel(st64P));
}

/** Emit H-16 or H-8 store (st64-p=nil -> v128.store; st64-p=t -> v128.store64_lane 0) for p2..q2 respecting HEV/inner. */
// local
function xaR5wLpfHst(st64P: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(5n),
    lget(6n),
    i32(3n),
    op(108n),
    op(107n),
    lset(4n),
    lget(13n),
    if_(64n),
    lget(11n),
    if_(64n),
    xaR5wLpfHst1(st64P, 15n),
    end(),
    lget(4n),
    lget(6n),
    op(106n),
    lset(4n),
    xaR5wLpfHst1(st64P, 16n),
    lget(4n),
    lget(6n),
    op(106n),
    lset(4n),
    xaR5wLpfHst1(st64P, 17n),
    lget(4n),
    lget(6n),
    op(106n),
    lset(4n),
    xaR5wLpfHst1(st64P, 18n),
    lget(4n),
    lget(6n),
    op(106n),
    lset(4n),
    xaR5wLpfHst1(st64P, 19n),
    lget(4n),
    lget(6n),
    op(106n),
    lset(4n),
    lget(11n),
    if_(64n),
    xaR5wLpfHst1(st64P, 20n),
    end(),
    else_(),
    lget(4n),
    lget(6n),
    i32(2n),
    op(108n),
    op(106n),
    lset(4n),
    xaR5wLpfHst1(st64P, 17n),
    lget(4n),
    lget(6n),
    op(106n),
    lset(4n),
    xaR5wLpfHst1(st64P, 18n),
    end()
  );
}

/** Emit SIMD128 `rt_r5_vp8_lpf_hw(mcm, dp, stride, blh) -> cnt` (full H-16/H-8/V-16/V-8 MB & inner). */
// local
function xaR5wVp8LpfRec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR5wWrap(0n, 4n),
    xaR5wWrap(1n, 5n),
    xaR5wWrap(2n, 6n),
    xaR5wWrap(3n, 8n),
    lget(4n),
    i32(4n),
    op(118n),
    i32(255n),
    op(113n),
    lset(7n),
    lget(4n),
    i32(15n),
    op(113n),
    ltee(4n),
    i32(2n),
    op(72n),
    lset(11n),
    lget(8n),
    i32(255n),
    op(113n),
    lset(10n),
    lget(8n),
    i32(8n),
    op(118n),
    i32(255n),
    op(113n),
    lset(9n),
    lget(8n),
    i32(16n),
    op(118n),
    i32(255n),
    op(113n),
    i32(1n),
    op(116n),
    i32(1n),
    op(106n),
    lset(8n),
    lget(4n),
    i32(1n),
    op(113n),
    op(69n),
    if_(64n),
    lget(5n),
    lget(6n),
    i32(2n),
    op(116n),
    op(107n),
    lset(4n),
    lget(7n),
    i32(16n),
    op(70n),
    if_(64n),
    xaR5wLpfLd8(0n, null),
    else_(),
    xaR5wLpfLd8(0n, true),
    end(),
    xaR5wLpfCore(null),
    lget(12n),
    if_(64n),
    lget(7n),
    i32(16n),
    op(70n),
    if_(64n),
    xaR5wLpfHst(null),
    else_(),
    xaR5wLpfHst(true),
    end(),
    end(),
    else_(),
    lget(7n),
    i32(3n),
    op(118n),
    op(173n),
    lset(0n),
    xaObjWasmLoop(64n),
    lget(5n),
    i32(4n),
    op(107n),
    lset(4n),
    xaR5wLpfLd8(0n, true),
    xaR5wLpfTr8x8(),
    xaR5wLpfCore(true),
    lget(12n),
    if_(64n),
    xaR5wLpfTr8x8(),
    lget(5n),
    lset(4n),
    lget(13n),
    if_(64n),
    lget(11n),
    if_(64n),
    xaR5wLpfVst8(0n, 2n),
    else_(),
    xaR5wLpfVst8(0n, 1n),
    end(),
    else_(),
    xaR5wLpfVst8(0n, 0n),
    end(),
    end(),
    lget(5n),
    lget(6n),
    i32(3n),
    op(116n),
    op(106n),
    lset(5n),
    lget(0n),
    i64(1n),
    op(125n),
    ltee(0n),
    i64(0n),
    op(82n),
    xaObjWasmBrIf(0n),
    end(),
    end(),
    lget(7n),
    op(173n)
  );
  return [
    "rt_r5_vp8_lpf_hw",
    xaR5wRep(4n, 126n, null),
    [126n],
    xaR5wRep(10n, 127n, xaR5wRep(20n, 123n, null)),
    body
  ];
}

/** Dispatch Wasm32 SIMD128 R5 media leaf routines by name (never called when --wasm-no-simd is active). */
export function xaBeWasmR5MediaLeafRec(nm: unknown): unknown {
  if (al_equal(nm, "rt_r5_png_unfilter_hw")) {
    return xaR5wPngUnfilterRec();
  } else if (al_equal(nm, "rt_r5_vp8l_xform_hw")) {
    return xaR5wVp8lXformRec();
  } else if (al_equal(nm, "rt_r5_idct8x8_hw")) {
    return xaR5wIdct8x8Rec();
  } else if (al_equal(nm, "rt_r5_fdct8x8_hw")) {
    return xaR5wFdct8x8Rec();
  } else if (al_equal(nm, "rt_r5_vp8_lpf_hw")) {
    return xaR5wVp8LpfRec();
  } else {
    return null;
  }
}

/** True when any instruction in `insts[i..n)` is an `f64` `l.loadx` (candidates for SIMD128 f64x2 pre-loop). */
// local
function xaBeWasmBlkHasF64LoadxP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.loadx") &&
      pairp(ds) &&
      al_equal(al_str(xaAirVDstType(head(ds))), "f64"))) {
      return true;
    } else {
      return xaBeWasmBlkHasF64LoadxP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** True when any block in `blks[bi..nb)` contains an `f64` `l.loadx`. */
export function xaBeWasmFnHasF64LoadxP(blks: unknown, bi: unknown, nb: unknown): unknown {
  if ((bi >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    if (al_truthy(xaBeWasmBlkHasF64LoadxP(insts, 0n, xaAirVNinsts(insts)))) {
      return true;
    } else {
      return xaBeWasmFnHasF64LoadxP(blks, al_wrap((bi + 1n)), nb);
    }
  }
}

/** True when block named `bnm` in `blks[0..nb)` is a 0-param, 0-inst block returning `(var iv-nm)` directly. */
// local
function xaBeWasmF64x2RetIvBlkP(blks: unknown, i: unknown, nb: unknown, bnm: unknown, ivNm: unknown): unknown {
  if ((i >= nb)) {
    return null;
  } else {
    const b = xaAirVBlkAt(blks, i);
    if (al_equal(al_str(xaAirBlkName(b)), bnm)) {
      const tm = xaAirBlkTerm(b);
      return (
        al_bool((xaAirBlkParams(b) === null)) &&
        (
          al_bool((xaAirVNinsts(xaAirBlkInsts(b)) === 0n)) &&
          (
            al_bool((!(tm === null))) &&
            (
              al_equal(al_str(xaAirTermOp(tm)), "ret") &&
              (
                al_bool((xaListLen(xaAirTermArgs(tm)) === 1n)) &&
                (
                  al_eq(xaAirVOpTag(head(xaAirTermArgs(tm))), sym("var")) &&
                  al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(tm)))), ivNm)
                )
              )
            )
          )
        )
      );
    } else {
      return xaBeWasmF64x2RetIvBlkP(blks, al_wrap((i + 1n)), nb, bnm, ivNm);
    }
  }
}

/** True when `ins` matches `(= (d f64) (l.loadx (type f64) base iv (i 1) (i off)))` with `iv` matching `iv-nm` and `base` in `bm`. */
// local
function xaBeWasmF64x2LdP(ins: unknown, ivNm: unknown, bm: unknown, tiv32: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  if ((al_equal(op, "l.loadx") &&
    pairp(ds) &&
    al_equal(al_str(xaAirVDstType(head(ds))), "f64") &&
    (xaListLen(as) === 5n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
    al_equal(al_str(xaAirVOpArg1(nth(2n, as))), ivNm) &&
    al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
    (xaAirVOpArg1(nth(3n, as)) === 1n) &&
    al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
    (xaAirVOpArg1(nth(4n, as)) >= 0n) &&
    (xaAirVOpArg1(nth(4n, as)) <= 4294967295n))) {
    const bnm = al_str(xaAirVOpArg1(nth(1n, as)));
    const bloc = (bm.get(bnm) ?? null);
    if (((bloc === null) || ((!(tiv32 === null)) && (bloc === tiv32)))) {
      return null;
    } else {
      return [al_str(xaAirVDstName(head(ds))), bloc, xaAirVOpArg1(nth(4n, as))];
    }
  } else {
    return null;
  }
}

/** True when `ins` matches `(= (d f64) (l.fsub (var src-nm) (var rhs)))` returning `(dst-nm . rhs-op)`. */
// local
function xaBeWasmF64x2SubP(ins: unknown, srcNm: unknown): unknown {
  const as = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  if ((al_equal(al_str(xaAirInstOp(ins)), "l.fsub") &&
    pairp(ds) &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, as))), srcNm) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    return cons(al_str(xaAirVDstName(head(ds))), nth(1n, as));
  } else {
    return null;
  }
}

/** True when `ins` matches `(= (d f64) (l.fmul (var v) (var v)))` returning `dst-nm`. */
// local
function xaBeWasmF64x2SqP(ins: unknown, vnm: unknown): unknown {
  const as = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  if ((al_equal(al_str(xaAirInstOp(ins)), "l.fmul") &&
    pairp(ds) &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, as))), vnm) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_equal(al_str(xaAirVOpArg1(nth(1n, as))), vnm))) {
    return al_str(xaAirVDstName(head(ds)));
  } else {
    return null;
  }
}

/** Verify `b2`'s `jump b0` args: `iv-nm` receives `step-dst`, and every other `b0` param is passed unchanged to itself. */
// local
function xaBeWasmF64x2B2ArgsOkP(bps: unknown, jargs: unknown, ivNm: unknown, stepDst: unknown): unknown {
  if (((bps === null) && (jargs === null))) {
    return true;
  } else if (((bps === null) || (jargs === null))) {
    return null;
  } else {
    const pnm = al_str(xaAirVParamName(head(bps)));
    const a = head(jargs);
    const want = (al_equal(pnm, ivNm) ? stepDst : pnm);
    if ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal(al_str(xaAirVOpArg1(a)), want))) {
      return xaBeWasmF64x2B2ArgsOkP(tail(bps), tail(jargs), ivNm, stepDst);
    } else {
      return null;
    }
  }
}

/** True when variable name `vnm` is not defined by any instruction in `insts[i..n)`. */
// local
function xaBeWasmF64x2NotDefInP(vnm: unknown, insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ds = xaAirInstDsts(xaAirVInstAt(insts, i));
    if ((pairp(ds) && al_equal(al_str(xaAirVDstName(head(ds))), vnm))) {
      return null;
    } else {
      return xaBeWasmF64x2NotDefInP(vnm, insts, al_wrap((i + 1n)), n);
    }
  }
}

/** True when `op` is a loop-invariant variable (not `iv-nm` and not defined in `b0`, `b1`, or `b2`). */
// local
function xaBeWasmF64x2InvVarP(op: unknown, ivNm: unknown, i0: unknown, n0: unknown, i1: unknown, n1: unknown, i2: unknown, n2: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return null;
  } else {
    const nm = al_str(xaAirVOpArg1(op));
    return (
      (!(al_equal(nm, ivNm)))
        ? (
          al_truthy(xaBeWasmF64x2NotDefInP(nm, i0, 0n, n0))
            ? (
              al_truthy(xaBeWasmF64x2NotDefInP(nm, i1, 0n, n1))
                ? xaBeWasmF64x2NotDefInP(nm, i2, 0n, n2)
                : null
            )
            : null
        )
        : null
    );
  }
}

/**
 * Match canonical 3-block read-only early-exit 2D f64 distance search loop `bi..bi+2` safe for f64x2 SIMD128 pre-loop.
 * Returns `(list iv-loc end-op bx-loc by-loc off xi-op yi-op thr-op dir-ret)` or nil.
 */
export function xaBeWasmF64x2MatchDist(blks: unknown, bi: unknown, le: unknown, ivSym: unknown, bm: unknown, fx_2: unknown): unknown {
  if (((!(al_wrap((le - bi)) === 2n)) || (ivSym === null) || (bm === null))) {
    return null;
  } else {
    const ivNm = al_str(ivSym);
    const ivLoc = ((fx_2.get("loc") ?? null).get(ivNm) ?? null);
    const ivSlot = ((fx_2.get("slots") ?? null).get(ivNm) ?? null);
    const b0 = xaAirVBlkAt(blks, bi);
    const b1 = xaAirVBlkAt(blks, al_wrap((bi + 1n)));
    const b2 = xaAirVBlkAt(blks, al_wrap((bi + 2n)));
    const i0 = xaAirBlkInsts(b0);
    const n0 = xaAirVNinsts(i0);
    const i1 = xaAirBlkInsts(b1);
    const n1 = xaAirVNinsts(i1);
    const i2 = xaAirBlkInsts(b2);
    const n2 = xaAirVNinsts(i2);
    const t0 = xaAirBlkTerm(b0);
    const t1 = xaAirBlkTerm(b1);
    const t2 = xaAirBlkTerm(b2);
    if (((ivLoc === null) ||
      (!(ivSlot === null)) ||
      (n0 < 2n) ||
      (n0 > 3n) ||
      (!(n1 === 8n)) ||
      (n2 < 1n) ||
      (n2 > 2n) ||
      (!(xaAirBlkParams(b1) === null)) ||
      (!(xaAirBlkParams(b2) === null)) ||
      (!(al_equal(al_str(xaAirTermOp(t0)), "br"))) ||
      (!(xaListLen(xaAirTermArgs(t0)) === 3n)) ||
      (!(al_equal(al_str(xaAirTermOp(t1)), "br"))) ||
      (!(xaListLen(xaAirTermArgs(t1)) === 3n)) ||
      (!(al_equal(al_str(xaAirTermOp(t2)), "jump"))) ||
      (!(xaListLen(xaAirTermArgs(t2)) === 1n)))) {
      return null;
    } else {
      const in00 = xaAirVInstAt(i0, 0n);
      const ivbOk = (
        al_equal(al_str(xaAirInstOp(in00)), "l.val.bits") &&
        (
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(in00))), sym("var")) &&
          al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirInstArgs(in00)))), ivNm)
        )
      );
      const ivbNm = (al_truthy(ivbOk) ? al_str(xaAirVDstName(head(xaAirInstDsts(in00)))) : "");
      const in0c = xaAirVInstAt(i0, al_wrap((n0 - 1n)));
      const endR = ((n0 === 3n) ? (() => {
        const in01 = xaAirVInstAt(i0, 1n);
        const eok = al_equal(al_str(xaAirInstOp(in01)), "l.val.bits");
        const enm = (al_truthy(eok) ? al_str(xaAirVDstName(head(xaAirInstDsts(in01)))) : "");
        if ((al_truthy(eok) &&
          al_equal(al_str(xaAirInstOp(in0c)), "l.lt") &&
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(in0c))), sym("var")) &&
          al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirInstArgs(in0c)))), ivbNm) &&
          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(in0c))), sym("var")) &&
          al_equal(al_str(xaAirVOpArg1(nth(1n, xaAirInstArgs(in0c)))), enm))) {
          return nth(0n, xaAirInstArgs(in01));
        } else {
          return null;
        }
      })() : ((al_equal(al_str(xaAirInstOp(in0c)), "l.lt") &&
        al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(in0c))), sym("var")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirInstArgs(in0c)))), ivbNm) &&
        al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(in0c))), sym("imm-i"))) ? nth(1n, xaAirInstArgs(in0c)) : null));
      const c0Dst = (
        (al_truthy(ivbOk) && pairp(xaAirInstDsts(in0c)))
          ? al_str(xaAirVDstName(head(xaAirInstDsts(in0c))))
          : ""
      );
      const t0Cond = nth(0n, xaAirTermArgs(t0));
      const cmp0Ok = (
        al_truthy(ivbOk)
          ? (
            al_bool((!(endR === null))) &&
            (
              al_eq(xaAirVOpTag(t0Cond), sym("var")) &&
              (
                al_equal(al_str(xaAirVOpArg1(t0Cond)), c0Dst) &&
                al_bool((xaAirVOpArg2(nth(1n, xaAirTermArgs(t0))) === null))
              )
            )
          )
          : null
      );
      const endOp = endR;
      const b0Thn = al_str(xaAirVOpArg1(nth(1n, xaAirTermArgs(t0))));
      const b1Els = al_str(xaAirVOpArg1(nth(2n, xaAirTermArgs(t1))));
      const b2Tgt = al_str(xaAirVOpArg1(nth(0n, xaAirTermArgs(t2))));
      const tiv32 = (fx_2.get("tiv32") ?? null);
      const ld0 = (al_truthy(cmp0Ok) ? xaBeWasmF64x2LdP(xaAirVInstAt(i1, 0n), ivbNm, bm, tiv32) : null);
      const sub0 = ((ld0 === null) ? null : xaBeWasmF64x2SubP(xaAirVInstAt(i1, 1n), nth(0n, ld0)));
      const ld1 = ((sub0 === null) ? null : xaBeWasmF64x2LdP(xaAirVInstAt(i1, 2n), ivbNm, bm, tiv32));
      const sub1 = ((ld1 === null) ? null : xaBeWasmF64x2SubP(xaAirVInstAt(i1, 3n), nth(0n, ld1)));
      const sq0 = ((sub1 === null) ? null : xaBeWasmF64x2SqP(xaAirVInstAt(i1, 4n), head(sub0)));
      const sq1 = ((sq0 === null) ? null : xaBeWasmF64x2SqP(xaAirVInstAt(i1, 5n), head(sub1)));
      const in16 = xaAirVInstAt(i1, 6n);
      const in17 = xaAirVInstAt(i1, 7n);
      const addOk = (
        al_bool((!(sq1 === null))) &&
        (
          al_equal(al_str(xaAirInstOp(in16)), "l.fadd") &&
          (
            al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(in16))), sym("var")) &&
            (
              al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirInstArgs(in16)))), sq0) &&
              (
                al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(in16))), sym("var")) &&
                al_equal(al_str(xaAirVOpArg1(nth(1n, xaAirInstArgs(in16)))), sq1)
              )
            )
          )
        )
      );
      const sumNm = (al_truthy(addOk) ? al_str(xaAirVDstName(head(xaAirInstDsts(in16)))) : "");
      const t1Cond = nth(0n, xaAirTermArgs(t1));
      const fcmpOk = (
        al_truthy(addOk)
          ? (
            al_equal(al_str(xaAirInstOp(in17)), "l.fcmp") &&
            (
              pairp(xaAirInstDsts(in17)) &&
              (
                al_bool((xaListLen(xaAirInstArgs(in17)) === 3n)) &&
                (
                  al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirInstArgs(in17)))), "olt") &&
                  (
                    al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(in17))), sym("var")) &&
                    (
                      al_equal(al_str(xaAirVOpArg1(nth(1n, xaAirInstArgs(in17)))), sumNm) &&
                      (
                        al_eq(xaAirVOpTag(nth(2n, xaAirInstArgs(in17))), sym("var")) &&
                        (
                          al_eq(xaAirVOpTag(t1Cond), sym("var")) &&
                          (
                            al_equal(al_str(xaAirVOpArg1(t1Cond)), al_str(xaAirVDstName(head(xaAirInstDsts(in17))))) &&
                            al_bool((xaAirVOpArg2(nth(2n, xaAirTermArgs(t1))) === null))
                          )
                        )
                      )
                    )
                  )
                )
              )
            )
          )
          : null
      );
      const in20 = xaAirVInstAt(i2, 0n);
      const stepOk = (
        al_equal(al_str(xaAirInstOp(in20)), "l.add") &&
        (
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(in20))), sym("var")) &&
          (
            al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirInstArgs(in20)))), ivbNm) &&
            (
              al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(in20))), sym("imm-i")) &&
              al_bool((xaAirVOpArg1(nth(1n, xaAirInstArgs(in20))) === 8n))
            )
          )
        )
      );
      const stepAddNm = (
        (al_truthy(stepOk) && pairp(xaAirInstDsts(in20)))
          ? al_str(xaAirVDstName(head(xaAirInstDsts(in20))))
          : ""
      );
      const stepDst = ((!al_truthy(stepOk)) ? null : ((n2 === 1n) ? stepAddNm : (() => {
        const in21 = xaAirVInstAt(i2, 1n);
        if ((al_equal(al_str(xaAirInstOp(in21)), "l.fix.word") &&
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(in21))), sym("var")) &&
          al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirInstArgs(in21)))), stepAddNm) &&
          pairp(xaAirInstDsts(in21)))) {
          return al_str(xaAirVDstName(head(xaAirInstDsts(in21))));
        } else {
          return null;
        }
      })()));
      const b2Jargs = xaAirVOpArg2(nth(0n, xaAirTermArgs(t2)));
      const b2Ok = (
        (!(stepDst === null))
          ? xaBeWasmF64x2B2ArgsOkP(xaAirBlkParams(b0), b2Jargs, ivNm, stepDst)
          : null
      );
      if ((al_truthy(fcmpOk) &&
        al_truthy(b2Ok) &&
        al_equal(b0Thn, al_str(xaAirBlkName(b1))) &&
        al_equal(b1Els, al_str(xaAirBlkName(b2))) &&
        al_equal(b2Tgt, al_str(xaAirBlkName(b0))) &&
        (nth(2n, ld0) === nth(2n, ld1)) &&
        al_truthy(xaBeWasmF64x2InvVarP(tail(sub0), ivNm, i0, n0, i1, n1, i2, n2)) &&
        al_truthy(xaBeWasmF64x2InvVarP(tail(sub1), ivNm, i0, n0, i1, n1, i2, n2)) &&
        al_truthy(xaBeWasmF64x2InvVarP(nth(2n, xaAirInstArgs(in17)), ivNm, i0, n0, i1, n1, i2, n2)) &&
        (al_eq(xaAirVOpTag(endOp), sym("imm-i")) ||
          al_truthy(xaBeWasmF64x2InvVarP(endOp, ivNm, i0, n0, i1, n1, i2, n2))) &&
        (!((fx_2.get("tv3") ?? null) === null)))) {
        const hitNm = al_str(xaAirVOpArg1(nth(1n, xaAirTermArgs(t1))));
        const dirRet = (
          (!(al_truthy((fx_2.get("framed") ?? null))))
            ? (
              (!(al_truthy((fx_2.get("cold-wrap") ?? null))))
                ? (
                  (!(al_truthy((fx_2.get("has-hnd") ?? null))))
                    ? (
                      (al_or((fx_2.get("nat") ?? null), () => 0n) === 0n)
                        ? (
                          al_equal((fx_2.get("res") ?? null), [126n])
                            ? (
                              (xaAirVOpArg2(nth(1n, xaAirTermArgs(t1))) === null)
                                ? xaBeWasmF64x2RetIvBlkP(blks, 0n, (fx_2.get("nb") ?? null), hitNm, ivNm)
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
        return [
          ivLoc,
          endOp,
          nth(1n, ld0),
          nth(1n, ld1),
          nth(2n, ld0),
          tail(sub0),
          tail(sub1),
          nth(2n, xaAirInstArgs(in17)),
          dirRet
        ];
      } else {
        return null;
      }
    }
  }
}

/** Emit `f64x2.lt(dx*dx + dy*dy, tv2)` for two contiguous f64 lanes at `bx+tiv+off` / `by+tiv+off` using `tmp`. */
// local
function xaBeWasmF64x2PairLt(bx: unknown, by: unknown, tiv: unknown, off: unknown, tv0: unknown, tv1: unknown, tv2: unknown, tmp: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaObjWasmLocalGet(bx, __th_1);
  const __th_3 = xaObjWasmLocalGet(tiv, __th_2);
  const __th_4 = xaObjWasmOp(106n, __th_3);
  const __th_5 = xaObjWasmSimd(0n, __th_4);
  const __th_6 = xaObjWasmUleb(3n, __th_5);
  const __th_7 = xaObjWasmUleb(off, __th_6);
  const __th_8 = xaObjWasmLocalGet(tv0, __th_7);
  const __th_9 = xaObjWasmSimd(241n, __th_8);
  const __th_10 = xaObjWasmLocalTee(tmp, __th_9);
  const __th_11 = xaObjWasmLocalGet(tmp, __th_10);
  const __th_12 = xaObjWasmSimd(242n, __th_11);
  const __th_13 = xaObjWasmLocalGet(by, __th_12);
  const __th_14 = xaObjWasmLocalGet(tiv, __th_13);
  const __th_15 = xaObjWasmOp(106n, __th_14);
  const __th_16 = xaObjWasmSimd(0n, __th_15);
  const __th_17 = xaObjWasmUleb(3n, __th_16);
  const __th_18 = xaObjWasmUleb(off, __th_17);
  const __th_19 = xaObjWasmLocalGet(tv1, __th_18);
  const __th_20 = xaObjWasmSimd(241n, __th_19);
  const __th_21 = xaObjWasmLocalTee(tmp, __th_20);
  const __th_22 = xaObjWasmLocalGet(tmp, __th_21);
  const __th_23 = xaObjWasmSimd(242n, __th_22);
  const __th_24 = xaObjWasmSimd(240n, __th_23);
  const __th_25 = xaObjWasmLocalGet(tv2, __th_24);
  return xaObjWasmSimd(73n, __th_25);
}

/** Emit exact hit-offset exit: `hit = tiv + (((tmsk & 1) == 0) << 3)` -> set `$mvn = 1` + `return`, or `br br-depth`. */
// local
function xaBeWasmF64x2HitExit(tiv: unknown, tmsk: unknown, dirRet: unknown, brDepth: unknown, acc: unknown): unknown {
  const ah = xaObjWasmOp(
    106n,
    xaObjWasmOp(
      116n,
      xaObjWasmI32Const(
        3n,
        xaObjWasmOp(
          69n,
          xaObjWasmOp(113n, xaObjWasmI32Const(1n, xaObjWasmLocalGet(tmsk, xaObjWasmLocalGet(tiv, acc))))
        )
      )
    )
  );
  if (al_truthy(dirRet)) {
    return xaObjWasmOp(15n, xaObjWasmGlobalSet(xaBeWasmGMvn(), xaObjWasmI32Const(1n, xaObjWasmOp(173n, ah))));
  } else {
    return xaObjWasmBr(brDepth, xaObjWasmLocalSet(tiv, ah));
  }
}

/** Emit hoisted v128-local f64x2 SIMD128 2-wide pre-loop with i64x2.bitmask exact hit index for early-exit 2D search. */
export function xaBeWasmEmitF64x2DistPreloop(m: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const ivLoc = nth(0n, m);
  const endOp = nth(1n, m);
  const bx = nth(2n, m);
  const by = nth(3n, m);
  const off = nth(4n, m);
  const xiOp = nth(5n, m);
  const yiOp = nth(6n, m);
  const thrOp = nth(7n, m);
  const dirRet = nth(8n, m);
  const tiv = (fx_2.get("tiv32") ?? null);
  const tend = (fx_2.get("ti2") ?? null);
  const tmsk = (fx_2.get("ti") ?? null);
  const tv0 = (fx_2.get("tv0") ?? null);
  const tv1 = (fx_2.get("tv1") ?? null);
  const tv2 = (fx_2.get("tv2") ?? null);
  const tv3 = (fx_2.get("tv3") ?? null);
  const rEnd = xaBeWasmOp(endOp, 126n, null, fx_2, mc, acc);
  const g0 = xaObjWasmOp(
    88n,
    xaObjWasmI64Const(2147483632n, xaObjWasmLocalTee((fx_2.get("ta") ?? null), head(rEnd)))
  );
  const g1 = xaObjWasmOp(113n, xaObjWasmOp(88n, xaObjWasmI64Const(2147483632n, xaObjWasmLocalGet(ivLoc, g0))));
  const a0 = xaObjWasmIf(64n, g1);
  const a1 = xaObjWasmLocalSet(tend, xaObjWasmOp(167n, xaObjWasmLocalGet((fx_2.get("ta") ?? null), a0)));
  const a2 = xaObjWasmLocalSet(tiv, xaObjWasmOp(167n, xaObjWasmLocalGet(ivLoc, a1)));
  const a2b = xaObjWasmIf(
    64n,
    xaObjWasmOp(
      77n,
      xaObjWasmLocalGet(tend, xaObjWasmOp(106n, xaObjWasmI32Const(16n, xaObjWasmLocalGet(tiv, a2))))
    )
  );
  const a2c = xaObjWasmLocalSet(tend, xaObjWasmOp(107n, xaObjWasmI32Const(16n, xaObjWasmLocalGet(tend, a2b))));
  const rXi = xaBeWasmOp(xiOp, 124n, null, fx_2, tail(rEnd), a2c);
  const aXi = xaObjWasmLocalSet(tv0, xaObjWasmSimd(20n, head(rXi)));
  const rYi = xaBeWasmOp(yiOp, 124n, null, fx_2, tail(rXi), aXi);
  const aYi = xaObjWasmLocalSet(tv1, xaObjWasmSimd(20n, head(rYi)));
  const rTh = xaBeWasmOp(thrOp, 124n, null, fx_2, tail(rYi), aYi);
  const aTh = xaObjWasmLocalSet(tv2, xaObjWasmSimd(20n, head(rTh)));
  const a3 = xaObjWasmLoop(64n, xaObjWasmBlock(64n, aTh));
  const a4 = xaObjWasmBrIf(1n, xaObjWasmOp(75n, xaObjWasmLocalGet(tend, xaObjWasmLocalGet(tiv, a3))));
  const a7 = xaObjWasmIf(
    64n,
    xaObjWasmLocalTee(
      tmsk,
      xaObjWasmSimd(196n, xaBeWasmF64x2PairLt(bx, by, tiv, off, tv0, tv1, tv2, tv3, a4))
    )
  );
  const a8 = xaObjWasmEnd(xaBeWasmF64x2HitExit(tiv, tmsk, dirRet, 2n, a7));
  const a10 = xaObjWasmEnd(
    xaObjWasmEnd(
      xaObjWasmBr(
        0n,
        xaObjWasmLocalSet(tiv, xaObjWasmOp(106n, xaObjWasmI32Const(16n, xaObjWasmLocalGet(tiv, a8))))
      )
    )
  );
  const a11 = xaObjWasmEnd(xaObjWasmEnd(xaObjWasmLocalSet(ivLoc, xaObjWasmOp(173n, xaObjWasmLocalGet(tiv, a10)))));
  return cons(a11, tail(rTh));
}

/**
 * Emit SIMD128 (when `not ns`) or scalar 4x-unrolled unchecked 64-bit word fill loop for `rt_w1x_fill64`.
 * Params: 0=dp, 1=nw, 2=w64, 3=res; Locals: 6=p32 (i32), 7=cnt32 (i32), 8=v (v128 when `not ns`).
 */
// local
function xaBeWasmFill64Loop(ns: unknown, acc: unknown): unknown {
  if (al_truthy(ns)) {
    return xaBeWasmAsm(
      acc,
      lget(7n),
      i32(4n),
      op(79n),
      if_(64n),
      xaObjWasmLoop(64n),
      lget(6n),
      lget(2n),
      mem(55n, 3n, 0n),
      lget(6n),
      lget(2n),
      mem(55n, 3n, 8n),
      lget(6n),
      lget(2n),
      mem(55n, 3n, 16n),
      lget(6n),
      lget(2n),
      mem(55n, 3n, 24n),
      lget(6n),
      i32(32n),
      op(106n),
      lset(6n),
      lget(7n),
      i32(4n),
      op(107n),
      ltee(7n),
      i32(4n),
      op(79n),
      xaObjWasmBrIf(0n),
      end(),
      end(),
      lget(7n),
      if_(64n),
      xaObjWasmLoop(64n),
      lget(6n),
      lget(2n),
      mem(55n, 3n, 0n),
      lget(6n),
      i32(8n),
      op(106n),
      lset(6n),
      lget(7n),
      i32(1n),
      op(107n),
      ltee(7n),
      xaObjWasmBrIf(0n),
      end(),
      end()
    );
  } else {
    return xaBeWasmAsm(
      acc,
      lget(2n),
      xaObjWasmSimd(18n),
      lset(8n),
      lget(7n),
      i32(4n),
      op(79n),
      if_(64n),
      xaObjWasmLoop(64n),
      lget(6n),
      lget(8n),
      xaR5wVmem(11n, 3n, 0n),
      lget(6n),
      lget(8n),
      xaR5wVmem(11n, 3n, 16n),
      lget(6n),
      i32(32n),
      op(106n),
      lset(6n),
      lget(7n),
      i32(4n),
      op(107n),
      ltee(7n),
      i32(4n),
      op(79n),
      xaObjWasmBrIf(0n),
      end(),
      end(),
      lget(7n),
      i32(2n),
      op(79n),
      if_(64n),
      lget(6n),
      lget(8n),
      xaR5wVmem(11n, 3n, 0n),
      lget(6n),
      i32(16n),
      op(106n),
      lset(6n),
      lget(7n),
      i32(2n),
      op(107n),
      lset(7n),
      end(),
      lget(7n),
      if_(64n),
      lget(6n),
      lget(2n),
      mem(55n, 3n, 0n),
      end()
    );
  }
}

/**
 * Native Wasm32 bulk-memory leaf for `rt_w1x_fill64`: single bounds check, `memory.fill` for 0/-1, and unchecked
 * SIMD128 (or scalar under `--wasm-no-simd`) stores for arbitrary 64-bit words.
 */
export function xaBeWasmFill64Rec(ns: unknown): unknown {
  const body = xaBeWasmAsm(
    null,
    lget(1n),
    i64(0n),
    op(87n),
    if_(64n),
    i32(1n),
    gset(xaBeWasmGMvn()),
    lget(3n),
    op(15n),
    end(),
    lget(1n),
    i64(536870911n),
    op(86n),
    xaBeWasmOobBr(),
    lget(1n),
    i64(3n),
    op(134n),
    ltee(4n),
    gget(xaBeWasmGMemlim()),
    ltee(5n),
    op(86n),
    xaBeWasmOobBr(),
    lget(0n),
    i64(4096n),
    op(125n),
    lget(5n),
    lget(4n),
    op(125n),
    op(86n),
    xaBeWasmOobBr(),
    lget(2n),
    op(80n),
    lget(2n),
    i64(-1n),
    op(81n),
    op(114n),
    if_(64n),
    lget(0n),
    op(167n),
    lget(2n),
    op(167n),
    lget(4n),
    op(167n),
    mfill(),
    i32(1n),
    gset(xaBeWasmGMvn()),
    lget(3n),
    op(15n),
    end(),
    lget(0n),
    op(167n),
    lset(6n),
    lget(1n),
    op(167n),
    lset(7n),
    xaBeWasmFill64Loop(ns),
    i32(1n),
    gset(xaBeWasmGMvn()),
    lget(3n)
  );
  return [
    "rt_w1x_fill64",
    [126n, 126n, 126n, 126n],
    [126n],
    (al_truthy(ns) ? [126n, 126n, 127n, 127n] : [126n, 126n, 127n, 127n, 123n]),
    body
  ];
}

/**
 * Bulk-memory Wasm32 overrides for strbuf/string/GC copy routines (replaces per-16B `__wasm_chk16` SIMD copy ladders
 * with single hardware `memory.copy` ops; compatible with default, `--wasm-compact`, and `--wasm-embedded`).
 */
export function xaBeWasmBulkRtOverrides(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_strbuf_reserve",
      [[sym("sb"), sym("val")], [sym("extra"), sym("i64")], [sym("unique"), sym("i64")]],
      sym("->"),
      [sym("val"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 248n], 208n]
          ],
          [sym("progn"), [sym("call"), "rt_w1d_strbuf_err", sym("sb")], [sym("ret"), [null], 0n]]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("sb")]]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3n]],
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 11n]],
          [sym("need"), sym("i64"), [sym("+"), sym("n"), sym("extra")]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("need"), 268435456n],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null], 0n]]
        ],
        [sym("if"), [sym("=="), sym("extra"), 0n], [sym("ret"), sym("sb"), sym("n")]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("unique"), 0n],
            [sym("<="), sym("need"), sym("cap")],
            [sym("!="), [sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0n]
          ],
          [sym("ret"), sym("sb"), sym("n")]
        ],
        [
          sym("let"),
          [[sym("next"), sym("i64"), sym("cap")]],
          [
            sym("while"),
            [sym("<"), sym("next"), sym("need")],
            [
              sym("set!"),
              sym("next"),
              [sym("if"), [sym(">"), sym("next"), 134217728n], 268435456n, [sym("shl"), sym("next"), 1n]]
            ]
          ],
          [
            sym("let"),
            [[sym("out"), sym("val"), [sym("call"), "rt_w1d_strbuf_alloc", sym("next"), sym("n")]]],
            [
              sym("if"),
              [sym(">"), sym("n"), 0n],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 19n]],
                [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sb")], 19n]],
                sym("n")
              ]
            ],
            [sym("ret"), sym("out"), sym("n")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_strbuf_copy_long",
      [
        [sym("sb"), sym("val")],
        [sym("src_i"), sym("i64")],
        [sym("dst_i"), sym("i64")],
        [sym("count"), sym("i64")],
        [sym("new_n"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("memcpy"), [sym("i64->ptr"), sym("dst_i")], [sym("i64->ptr"), sym("src_i")], sym("count")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sb")]], 3n, sym("new_n")],
      [sym("ret"), sym("sb")]
    ],
    [
      sym("routine"),
      "rt_w1d_strbuf_to_str_slow",
      [[sym("sb"), sym("val")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
      [
        sym("let"),
        [[sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("n")]]],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 14n]],
          [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sb")], 19n]],
          sym("n")
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_str_fill_long",
      [[sym("dst"), sym("i64")], [sym("src_i"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("memcpy"),
        [sym("i64->ptr"), [sym("+"), sym("dst"), 16n]],
        [sym("i64->ptr"), sym("src_i")],
        sym("n")
      ],
      [sym("ret"), [sym("i64->val"), [sym("or"), sym("dst"), 2n]]]
    ],
    [
      sym("routine"),
      "rt_w1s_gc_copy_2gen",
      [
        [sym("v"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("ne"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("oe"), sym("i64")],
        [sym("to_slot"), sym("i64")],
        [sym("is_maj"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("v"), 7n]]],
        [sym("if"), [sym("u>="), [sym("-"), sym("tg"), 1n], 6n], [sym("ret"), sym("v")]],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("v"), sym("tg")]],
            [
              sym("nsz"),
              sym("i64"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("ne"), sym("ns")]],
                [sym("-"), sym("ne"), sym("ns")],
                0n
              ]
            ],
            [
              sym("osz"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("is_maj"), 0n],
                  [sym("!="), sym("os"), 0n],
                  [sym("u>"), sym("oe"), sym("os")]
                ],
                [sym("-"), sym("oe"), sym("os")],
                0n
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("not"),
              [
                sym("or"),
                [sym("u<"), [sym("-"), sym("obj"), sym("os")], sym("osz")],
                [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")]
              ]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 5n]],
                  [sym("or"), [sym("!="), sym("is_maj"), 0n], [sym("=="), sym("os"), 0n]]
                ],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69648n]], 0n],
                    0n
                  ],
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
                      [sym("call-void"), "rt_w1s_sbin_mark", [sym("-"), sym("obj"), 16n]]
                    ]
                  ]
                ]
              ],
              [sym("ret"), sym("v")]
            ]
          ],
          [
            sym("let"),
            [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("hdr"), 1n], 0n],
              [sym("ret"), [sym("or"), [sym("-"), sym("hdr"), 1n], sym("tg")]]
            ],
            [
              sym("let"),
              [[sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("is_maj"), 0n], [sym("u>="), sym("totb"), 262144n]],
                [
                  sym("let"),
                  [
                    [
                      sym("lv"),
                      sym("i64"),
                      [sym("call"), "rt_w1s_los_try_promote", sym("obj"), sym("hdr"), sym("tg"), 1n]
                    ]
                  ],
                  [sym("if"), [sym("!="), sym("lv"), 0n], [sym("ret"), sym("lv")]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("dst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0n]],
                  [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("to_slot")],
                  0n,
                  [sym("+"), sym("dst"), sym("totb")]
                ],
                [sym("store"), sym("i64"), sym("dp"), 0n, sym("hdr")],
                [
                  sym("if"),
                  [sym("=="), sym("totb"), 24n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                    [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("op"), 16n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("totb"), 16n],
                    [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                    [
                      sym("if"),
                      [sym("=="), sym("totb"), 32n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("dp"), 8n, [sym("load"), sym("i64"), sym("op"), 8n]],
                        [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("op"), 16n]],
                        [sym("store"), sym("i64"), sym("dp"), 24n, [sym("load"), sym("i64"), sym("op"), 24n]]
                      ],
                      [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("dst"), 8n]],
                        [sym("i64->ptr"), [sym("+"), sym("obj"), 8n]],
                        [sym("-"), sym("totb"), 8n]
                      ]
                    ]
                  ]
                ],
                [sym("store"), sym("i64"), sym("op"), 0n, [sym("or"), sym("dst"), 1n]],
                [sym("ret"), [sym("or"), sym("dst"), sym("tg")]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Checked Wasm32 no-HW fallback for x86-64-only R5 filter modes 13..17 (inflate/jpeg_emit/jpeg_enc_row/jpeg_dec/vp8l_dec).
 * Preserves tag/bounds validation, sandbox fuel, copy-on-write aliasing, and status-zeroing without pulling x86-64 routines.
 */
// local
function xaBeWasmR5NoopExtRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1r5_wasm_noop_ext",
    [
      [sym("flt_v"), sym("val")],
      [sym("bpp_v"), sym("val")],
      [sym("dst"), sym("val")],
      [sym("doff_v"), sym("val")],
      [sym("raw"), sym("val")],
      [sym("roff_v"), sym("val")],
      [sym("prev"), sym("val")],
      [sym("poff_v"), sym("val")],
      [sym("rb_v"), sym("val")],
      [sym("affine"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
        [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
        ],
        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
      ],
      [
        sym("let"),
        [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7n]]],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
            0n
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("doff_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("roff_v")],
                  [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                ]
              ],
              7n
            ],
            0n
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]],
            [
              sym("rhdr"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("rtg"), 5n],
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n],
                0n
              ]
            ],
            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
            [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("flt"), 15n],
            [sym("if"), [sym("!="), sym("rhdr"), 248n], [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]],
            [
              sym("if"),
              [sym("=="), sym("flt"), 14n],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("rhdr"), 248n], [sym("!="), sym("rhdr"), 184n]],
                [sym("tailcall"), "rt_err_type_val"]
              ],
              [
                sym("if"),
                [sym("=="), sym("flt"), 17n],
                [sym("if"), [sym("!="), sym("rtg"), 2n], [sym("tailcall"), "rt_err_type_val"]],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("rtg"), 2n], [sym("!="), sym("rhdr"), 248n]],
                  [sym("tailcall"), "rt_err_type_val"]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("flt"), 13n],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>"), sym("doff"), sym("dlen")],
                [sym("u<"), [sym("-"), sym("dlen"), sym("doff")], 40n]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("flt"), 14n], [sym("=="), sym("flt"), 15n]],
              [sym("if"), [sym("<"), sym("dlen"), 64n], [sym("tailcall"), "rt_prim_oob_val"]],
              [
                sym("if"),
                [sym("=="), sym("flt"), 16n],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u>"), sym("poff"), sym("dlen")],
                    [sym("u<"), [sym("-"), sym("dlen"), sym("poff")], 64n]
                  ],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u>"), sym("doff"), sym("dlen")],
                    [sym("u<"), [sym("-"), sym("dlen"), sym("doff")], 80n]
                  ],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_w1d_sb_charge", 1n]],
          [
            sym("let*"),
            [
              [
                sym("in_p"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("affine"), 0n],
                    [sym("!="), sym("sb"), 2n],
                    [sym("!="), sym("dw"), sym("pw")],
                    [sym("or"), [sym("!="), sym("rtg"), 5n], [sym("!="), sym("dw"), sym("rw")]],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("out"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("in_p"), 0n],
                  sym("dst"),
                  [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                ]
              ],
              [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("flt"), 13n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 32n], 0n],
              [
                sym("if"),
                [sym("=="), sym("flt"), 14n],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56n, [sym("trunc"), sym("i32"), 0n]],
                [
                  sym("if"),
                  [sym("=="), sym("flt"), 15n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56n, [sym("trunc"), sym("i32"), 0n]],
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 60n, [sym("trunc"), sym("i32"), 0n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("flt"), 16n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("poff"), 48n], 0n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("poff"), 56n], 0n]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 72n], 0n]
                  ]
                ]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Wasm32 override for `rt_w1r5_png_unfilter` routing x86-64-only modes 13..17 to `rt_w1r5_wasm_noop_ext` so decode-only
 * Wasm32 builds never retain `rt_w1r5_jpeg_enc_row_ext` or other dead x86-64-only AVX2/SWAR helpers.
 */
export function xaBeWasmR5PngOverrides(): unknown {
  return [
    xaBeWasmR5NoopExtRoutine(),
    [
      sym("routine"),
      "rt_w1r5_png_unfilter",
      [
        [sym("flt_v"), sym("val")],
        [sym("bpp_v"), sym("val")],
        [sym("dst"), sym("val")],
        [sym("doff_v"), sym("val")],
        [sym("raw"), sym("val")],
        [sym("roff_v"), sym("val")],
        [sym("prev"), sym("val")],
        [sym("poff_v"), sym("val")],
        [sym("rb_v"), sym("val")],
        [sym("affine"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("flt_v")], 7n], 0n],
          [sym("u>"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n], 6n]
        ],
        [
          sym("let"),
          [[sym("f0"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]]],
          [
            sym("if"),
            [sym("and"), [sym(">="), sym("f0"), 13n], [sym("<="), sym("f0"), 17n]],
            [
              sym("tailcall"),
              "rt_w1r5_wasm_noop_ext",
              sym("flt_v"),
              sym("bpp_v"),
              sym("dst"),
              sym("doff_v"),
              sym("raw"),
              sym("roff_v"),
              sym("prev"),
              sym("poff_v"),
              sym("rb_v"),
              sym("affine")
            ],
            [
              sym("if"),
              [sym("=="), sym("f0"), 18n],
              [
                sym("tailcall"),
                "rt_w1r5_vp8l_xform_u8_ext",
                sym("flt_v"),
                sym("bpp_v"),
                sym("dst"),
                sym("doff_v"),
                sym("raw"),
                sym("roff_v"),
                sym("prev"),
                sym("poff_v"),
                sym("rb_v"),
                sym("affine")
              ],
              [
                sym("if"),
                [sym("=="), sym("f0"), 19n],
                [
                  sym("tailcall"),
                  "rt_w1r5_jpeg_prog_ext",
                  sym("flt_v"),
                  sym("bpp_v"),
                  sym("dst"),
                  sym("doff_v"),
                  sym("raw"),
                  sym("roff_v"),
                  sym("prev"),
                  sym("poff_v"),
                  sym("rb_v"),
                  sym("affine")
                ],
                [
                  sym("if"),
                  [sym("=="), sym("f0"), 20n],
                  [
                    sym("tailcall"),
                    "rt_w1r5_vp8_ext",
                    sym("flt_v"),
                    sym("bpp_v"),
                    sym("dst"),
                    sym("doff_v"),
                    sym("raw"),
                    sym("roff_v"),
                    sym("prev"),
                    sym("poff_v"),
                    sym("rb_v"),
                    sym("affine")
                  ],
                  [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("f0"), 9n], [sym("<="), sym("f0"), 11n]],
                    [
                      sym("tailcall"),
                      "rt_w1r5_color_ext",
                      sym("flt_v"),
                      sym("bpp_v"),
                      sym("dst"),
                      sym("doff_v"),
                      sym("raw"),
                      sym("roff_v"),
                      sym("prev"),
                      sym("poff_v"),
                      sym("rb_v"),
                      sym("affine")
                    ],
                    [
                      sym("tailcall"),
                      "rt_w1r5_media_ext",
                      sym("flt_v"),
                      sym("bpp_v"),
                      sym("dst"),
                      sym("doff_v"),
                      sym("raw"),
                      sym("roff_v"),
                      sym("prev"),
                      sym("poff_v"),
                      sym("rb_v"),
                      sym("affine")
                    ]
                  ]
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
          [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
          [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 248n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
        ],
        [
          sym("let"),
          [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7n]]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("rtg"), 2n],
              [
                sym("or"),
                [sym("!="), sym("rtg"), 5n],
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 248n]
              ]
            ],
            [sym("tailcall"), "rt_err_type_val"]
          ],
          [
            sym("if"),
            [
              sym("!="),
              [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7n],
              0n
            ],
            [sym("tailcall"), "rt_w1d_err_not_num_val"]
          ],
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("and"),
                [
                  sym("or"),
                  [sym("val->i64"), sym("doff_v")],
                  [
                    sym("or"),
                    [sym("val->i64"), sym("roff_v")],
                    [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                  ]
                ],
                7n
              ],
              0n
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let*"),
            [
              [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3n]],
              [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3n]],
              [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
              [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3n]],
              [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3n]],
              [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3n]],
              [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
              [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]],
              [
                sym("rlen"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("rtg"), 2n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]
                ]
              ],
              [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
              [
                sym("bpp_ok"),
                sym("i64"),
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("bpp"), 1n],
                    [sym("=="), sym("bpp"), 2n],
                    [sym("=="), sym("bpp"), 3n],
                    [sym("=="), sym("bpp"), 4n],
                    [sym("=="), sym("bpp"), 6n],
                    [sym("=="), sym("bpp"), 8n]
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("uprev"),
                sym("i64"),
                [sym("if"), [sym("and"), [sym(">="), sym("flt"), 2n], [sym("<="), sym("flt"), 4n]], 1n, 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>"), sym("flt"), 6n],
                [sym("=="), sym("bpp_ok"), 0n],
                [sym("u>"), sym("doff"), sym("dlen")],
                [sym("u>"), sym("rb"), [sym("-"), sym("dlen"), sym("doff")]],
                [sym("u>"), sym("roff"), sym("rlen")],
                [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                [sym("u>"), sym("poff"), sym("plen")],
                [
                  sym("and"),
                  [sym("!="), sym("uprev"), 0n],
                  [sym("u>"), sym("rb"), [sym("-"), sym("plen"), sym("poff")]]
                ]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [sym("if"), [sym("=="), sym("rb"), 0n], [sym("ret"), sym("dst")]],
            [
              sym("if"),
              [sym("=="), sym("sb"), 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("rb"), 5n]]]
            ],
            [
              sym("let*"),
              [
                [
                  sym("p_ov"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("uprev"), 0n],
                      [sym("=="), sym("dw"), sym("pw")],
                      [
                        sym("or"),
                        [
                          sym("and"),
                          [sym("u<"), sym("poff"), sym("doff")],
                          [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("rb")]
                        ],
                        [
                          sym("and"),
                          [sym("u<="), sym("doff"), sym("poff")],
                          [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("rb")]
                        ]
                      ]
                    ],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("r_bwd"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), sym("rtg"), 5n],
                      [sym("=="), sym("dw"), sym("rw")],
                      [sym("u<"), sym("roff"), sym("doff")],
                      [sym("u<"), [sym("-"), sym("doff"), sym("roff")], sym("rb")]
                    ],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("in_p"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("affine"), 0n],
                      [sym("!="), sym("sb"), 2n],
                      [sym("=="), sym("p_ov"), 0n],
                      [sym("=="), sym("r_bwd"), 0n],
                      [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5n]], 1n]
                    ],
                    1n,
                    0n
                  ]
                ],
                [
                  sym("out"),
                  sym("val"),
                  [
                    sym("if"),
                    [sym("!="), sym("in_p"), 0n],
                    sym("dst"),
                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                  ]
                ],
                [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11n], sym("doff")]],
                [
                  sym("rp"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("=="), sym("rtg"), 2n], 14n, 11n]],
                    sym("roff")
                  ]
                ],
                [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11n], sym("poff")]],
                [sym("done"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("=="), sym("flt"), 0n],
                [
                  sym("if"),
                  [sym("=="), sym("dp"), sym("rp")],
                  [sym("set!"), sym("done"), sym("rb")],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("!="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("raw")]],
                      [sym("u<="), [sym("+"), sym("doff"), sym("rb")], sym("roff")],
                      [sym("u<="), [sym("+"), sym("roff"), sym("rb")], sym("doff")]
                    ],
                    [
                      sym("progn"),
                      [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("rp")], sym("rb")],
                      [sym("set!"), sym("done"), sym("rb")]
                    ]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("disj"),
                      sym("i64"),
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("=="), sym("rtg"), 2n],
                          [sym("!="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("raw")]],
                          [sym("u<="), [sym("+"), sym("doff"), sym("rb")], sym("roff")],
                          [sym("u<="), [sym("+"), sym("roff"), sym("rb")], sym("doff")]
                        ],
                        4096n,
                        0n
                      ]
                    ],
                    [
                      sym("fb"),
                      sym("i64"),
                      [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4n], sym("disj")]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1n], 0n],
                    [
                      sym("let"),
                      [
                        [
                          sym("hd"),
                          sym("i64"),
                          [
                            sym("call"),
                            "rt_r5_png_unfilter_hw",
                            [sym("or"), sym("fb"), 256n],
                            sym("dp"),
                            sym("rp"),
                            sym("pp"),
                            sym("rb")
                          ]
                        ]
                      ],
                      [sym("if"), [sym(">"), sym("hd"), 0n], [sym("set!"), sym("done"), sym("hd")]]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("done"), sym("rb")],
                [
                  sym("call-void"),
                  "rt_w1r5_png_unfilter_sw",
                  sym("flt"),
                  sym("bpp"),
                  sym("dp"),
                  sym("rp"),
                  sym("pp"),
                  sym("rb"),
                  sym("done")
                ]
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Map Wasm valtype byte to canonical declaration group rank (`i64` first so hottest 64-bit locals take `np+0..`). */
// local
function xaBeWasmRfVtRank(vt: unknown): unknown {
  if ((vt === 126n)) {
    return 0n;
  } else if ((vt === 127n)) {
    return 1n;
  } else if ((vt === 124n)) {
    return 2n;
  } else if ((vt === 125n)) {
    return 3n;
  } else {
    return 4n;
  }
}

/** Scan forward `(loc/call/dbg/byte)` stream counting loop-weighted (`8x` inside `loop`) accesses per local. */
// local
function xaBeWasmRfCount(xs: unknown, cstk: unknown, ldepth: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const x = head(xs);
    if (pairp(x)) {
      if (al_eq(head(x), sym("loc"))) {
        const v = nth(2n, x);
        const w = ((ldepth > 0n) ? 8n : 1n);
        const cur = (m.get(v) ?? null);
        const nv = al_wrap((((cur === null) ? 0n : cur) + w));
        return xaBeWasmRfCount(tail(xs), cstk, ldepth, mapPut(m, v, ((nv > 500000n) ? 500000n : nv)));
      } else {
        return xaBeWasmRfCount(tail(xs), cstk, ldepth, m);
      }
    } else {
      const cp = xaObjWasmPpCopyImm(x, tail(xs), null);
      const cstk2 = ((x === 3n) ? cons(true, cstk) : (((x === 2n) || (x === 4n) || (x === 6n)) ? cons(null, cstk) : (((x === 11n) || (x === 24n)) ? (pairp(cstk) ? tail(cstk) : null) : cstk)));
      const ld2 = ((x === 3n) ? al_wrap((ldepth + 1n)) : ((((x === 11n) || (x === 24n)) && pairp(cstk) && al_truthy(head(cstk))) ? al_wrap((ldepth - 1n)) : ldepth));
      return xaBeWasmRfCount(head(cp), cstk2, ld2, m);
    }
  }
}

/** Build `(sort-key . (neg-w idx vt))` entries for used locals sorted by descending loop-weighted frequency. */
// local
function xaBeWasmRfEnts(ls: unknown, i: unknown, cnt: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    return reverse(acc);
  } else {
    const w = (cnt.get(i) ?? null);
    return xaBeWasmRfEnts(tail(ls), al_wrap((i + 1n)), cnt, ((w === null) ? acc : cons([al_wrap((0n - w)), i, head(ls)], acc)));
  }
}

/** Re-key `(neg-w idx vt)` entries by `(vt-rank * 1000000 - w) * 65536 + idx` for grouped descending-frequency ordering. */
// local
function xaBeWasmRfBytype(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    const e = head(es);
    const nw = nth(0n, e);
    const idx = nth(1n, e);
    const vt = nth(2n, e);
    const k = al_wrap((al_wrap((al_wrap((al_wrap((xaBeWasmRfVtRank(vt) * 1000000n)) + nw)) * 65536n)) + idx));
    return xaBeWasmRfBytype(tail(es), cons(cons(k, e), acc));
  }
}

/**
 * Loop-weighted frequency-sorted local relocalizer: top `128 - np` locals in 1-byte ULEB128 indices, `i64` first,
 * descending frequency within each valtype run for both raw LEB128 savings and cross-function gzip LZ77 uniformity.
 */
export function xaBeWasmRelocalFreq(rev: unknown, np: unknown, locals: unknown): unknown {
  const cnt = xaBeWasmRfCount(reverse(rev), null, 0n, new Map());
  const es = xaAirRaSortCar(xaBeWasmRfEnts(locals, np, cnt, null));
  const sp = xaObjWasmPpSplit(es, al_wrap((128n - np)), null);
  const hot = xaAirRaSortCar(xaBeWasmRfBytype(head(sp), null));
  const cold = xaAirRaSortCar(xaBeWasmRfBytype(tail(sp), null));
  const a1 = xaObjWasmPpLassign(hot, np, null, new Map());
  const a2 = xaObjWasmPpLassign(cold, al_wrap((np + xaObjWasmLen(hot))), head(a1), tail(a1));
  return cons(reverse(head(a2)), tail(a2));
}

/** Tokenize resolved forward Wasm byte stream `xs` into a list of single-instruction token lists (or nil if EH ops exist). */
// local
function xaBeWasmHsTok(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(head(xs))) {
    return xaBeWasmHsTok(tail(xs), cons([head(xs)], acc));
  } else {
    const op = head(xs);
    if (((op === 6n) || (op === 7n) || (op === 8n) || (op === 9n) || (op === 24n) || (op === 25n))) {
      return null;
    } else {
      const cp = xaObjWasmPpCopyImm(op, tail(xs), [op]);
      return xaBeWasmHsTok(head(cp), cons(reverse(tail(cp)), acc));
    }
  }
}

/** True when instruction `ins` is a pure 0-arity push (`local.get`, `global.get`, or scalar `*.const`). */
// local
function xaBeWasmHsPushP(ins: unknown): unknown {
  return (
    pairp(ins)
      ? (
        (!pairp(head(ins)))
          ? (() => {
            const op = head(ins);
            return (
              al_bool((op === 32n)) ||
              (al_bool((op === 35n)) || (al_bool((op >= 65n)) && al_bool((op <= 68n))))
            );
          })()
          : null
      )
      : null
  );
}

/** True when instruction `ins` is `local.set D` (`33 ...`). */
// local
function xaBeWasmHsSetP(ins: unknown): unknown {
  return (pairp(ins) && (al_bool((!pairp(head(ins)))) && al_bool((head(ins) === 33n))));
}

/** True when instruction `ins` is an unconditional control transfer (`unreachable`/`br`/`br_table`/`return`/`return_call*`). */
// local
function xaBeWasmHsUncondP(ins: unknown): unknown {
  return (
    pairp(ins)
      ? (
        (!pairp(head(ins)))
          ? (() => {
            const op = head(ins);
            return (
              al_bool((op === 0n)) ||
              (
                al_bool((op === 12n)) ||
                (
                  al_bool((op === 14n)) ||
                  (al_bool((op === 15n)) || (al_bool((op === 18n)) || al_bool((op === 19n))))
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

/** True when every index in `ends` has a matching `(push; local.set D)` pair at offset `-2*k` equal to `p-ref`/`s-ref`. */
// local
function xaBeWasmHsAllEqP(iv: unknown, ends: unknown, start: unknown, k: unknown, pRef: unknown, sRef: unknown, touched: unknown): unknown {
  if ((ends === null)) {
    return true;
  } else {
    const e = al_wrap((head(ends) - al_wrap((2n * k))));
    const p = al_wrap((e - 1n));
    if (((p > start) &&
      ((touched.get(e) ?? null) === null) &&
      ((touched.get(p) ?? null) === null) &&
      al_equal(al_vec_ref(iv, e), sRef) &&
      al_equal(al_vec_ref(iv, p), pRef))) {
      return xaBeWasmHsAllEqP(iv, tail(ends), start, k, pRef, sRef, touched);
    } else {
      return null;
    }
  }
}

/** Count maximal number of matching trailing `(push; local.set D)` copy units across `ends`, returning `(cnt . rev-units)`. */
// local
function xaBeWasmHsMatchSuf(iv: unknown, ends: unknown, start: unknown, k: unknown, touched: unknown, acc: unknown): unknown {
  const e0 = al_wrap((head(ends) - al_wrap((2n * k))));
  const p0 = al_wrap((e0 - 1n));
  if ((!((p0 > start) && ((touched.get(e0) ?? null) === null) && ((touched.get(p0) ?? null) === null)))) {
    return cons(k, acc);
  } else {
    const sRef = al_vec_ref(iv, e0);
    const pRef = al_vec_ref(iv, p0);
    if ((al_truthy(xaBeWasmHsSetP(sRef)) &&
      al_truthy(xaBeWasmHsPushP(pRef)) &&
      al_truthy(xaBeWasmHsAllEqP(iv, tail(ends), start, k, pRef, sRef, touched)))) {
      return xaBeWasmHsMatchSuf(iv, ends, start, al_wrap((k + 1n)), touched, cons(pRef, cons(sRef, acc)));
    } else {
      return cons(k, acc);
    }
  }
}

/** Mark deleted indices `[e - 2*m + 1 .. e]` for every `e` in `ends` into `del-m` and `touched`. */
// local
function xaBeWasmHsMarkOne(e: unknown, rem: unknown, delM: unknown, touched: unknown): unknown {
  if ((rem <= 0n)) {
    return cons(delM, touched);
  } else {
    return xaBeWasmHsMarkOne(al_wrap((e - 1n)), al_wrap((rem - 1n)), mapPut(delM, e, true), mapPut(touched, e, true));
  }
}

/** Mark all `m` hoisted copy units across every exit index in `ends`. */
// local
function xaBeWasmHsMarkEnds(ends: unknown, nins: unknown, delM: unknown, touched: unknown): unknown {
  if ((ends === null)) {
    return cons(delM, touched);
  } else {
    const r = xaBeWasmHsMarkOne(head(ends), nins, delM, touched);
    return xaBeWasmHsMarkEnds(tail(ends), nins, head(r), tail(r));
  }
}

/** Update stack frame at depth `d`: when `is-br` add `pos` to `br-list`, else mark `has-brif = t`. */
// local
function xaBeWasmHsStkMark(stk: unknown, d: unknown, pos: unknown, isBr: unknown, prev: unknown): unknown {
  if ((stk === null)) {
    return xaRevPrepend(prev, stk);
  } else if ((d === 0n)) {
    const f = head(stk);
    const f2 = (
      al_truthy(isBr)
        ? [nth(0n, f), nth(1n, f), nth(2n, f), cons(pos, nth(3n, f)), nth(4n, f), nth(5n, f)]
        : [nth(0n, f), nth(1n, f), nth(2n, f), nth(3n, f), true, nth(5n, f)]
    );
    return xaRevPrepend(prev, cons(f2, tail(stk)));
  } else {
    return xaBeWasmHsStkMark(tail(stk), al_wrap((d - 1n)), pos, isBr, cons(head(stk), prev));
  }
}

/** Mark all `rem` target depths of a `br_table` instruction on `stk` as `has-brif = t`. */
// local
function xaBeWasmHsMarkBrt(bs: unknown, rem: unknown, stk: unknown): unknown {
  if ((rem <= 0n)) {
    return stk;
  } else {
    const r = xaObjWasmPpUleb(bs, 0n, 1n);
    return xaBeWasmHsMarkBrt(tail(r), al_wrap((rem - 1n)), xaBeWasmHsStkMark(stk, head(r), 0n, null, null));
  }
}

/** Map branch positions `bs` to their immediately preceding instruction indices `(b - 1)`. */
// local
function xaBeWasmHsBrPrevs(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    return xaBeWasmHsBrPrevs(tail(bs), cons(al_wrap((head(bs) - 1n)), acc));
  }
}

/** Try hoisting common trailing `(push; local.set D)` units out of closed frame `fr` at `end-idx`. */
// local
function xaBeWasmHsTryEnd(iv: unknown, fr: unknown, endIdx: unknown, delM: unknown, insM: unknown, touched: unknown): unknown {
  const kind = nth(0n, fr);
  const bt = nth(1n, fr);
  const st = nth(2n, fr);
  const brs = nth(3n, fr);
  const bad = nth(4n, fr);
  const el = nth(5n, fr);
  const ends = ((al_truthy(bad) || (!((touched.get(endIdx) ?? null) === null)) || (!(bt === 64n))) ? null : (((kind === 2n) && pairp(brs)) ? (() => {
    const ftOk = (
      al_bool((al_wrap((endIdx - 1n)) > st)) &&
      al_bool((!(al_truthy(xaBeWasmHsUncondP(al_vec_ref(iv, al_wrap((endIdx - 1n))))))))
    );
    return xaBeWasmHsBrPrevs(brs, (al_truthy(ftOk) ? [al_wrap((endIdx - 1n))] : null));
  })() : (((kind === 4n) &&
    (brs === null) &&
    (el > st) &&
    (al_wrap((el - 1n)) > st) &&
    (al_wrap((endIdx - 1n)) > el) &&
    (!(al_truthy(xaBeWasmHsUncondP(al_vec_ref(iv, al_wrap((el - 1n))))))) &&
    (!(al_truthy(xaBeWasmHsUncondP(al_vec_ref(iv, al_wrap((endIdx - 1n)))))))) ? [al_wrap((el - 1n)), al_wrap((endIdx - 1n))] : null)));
  if (((ends === null) || (tail(ends) === null))) {
    return [delM, insM, touched, null];
  } else {
    const m = xaBeWasmHsMatchSuf(iv, ends, st, 0n, touched, null);
    const cnt = head(m);
    if ((cnt <= 0n)) {
      return [delM, insM, touched, null];
    } else {
      const mk = xaBeWasmHsMarkEnds(ends, al_wrap((2n * cnt)), delM, mapPut(touched, endIdx, true));
      return [head(mk), mapPut(insM, endIdx, tail(m)), tail(mk), true];
    }
  }
}

/** Forward structured scan over instruction vector `iv[i..n)` collecting common-suffix hoists. */
// local
function xaBeWasmHsScan(iv: unknown, i: unknown, n: unknown, stk: unknown, delM: unknown, insM: unknown, touched: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [delM, insM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = (pairp(head(ins)) ? -1n : head(ins));
    if (((op === 2n) || (op === 3n) || (op === 4n))) {
      const bt = (pairp(tail(ins)) ? head(tail(ins)) : 0n);
      return xaBeWasmHsScan(iv, al_wrap((i + 1n)), n, cons([op, bt, i, null, null, -1n], stk), delM, insM, touched, chg);
    } else if (((op === 5n) && pairp(stk))) {
      const f = head(stk);
      const f2 = [nth(0n, f), nth(1n, f), nth(2n, f), nth(3n, f), nth(4n, f), i];
      return xaBeWasmHsScan(iv, al_wrap((i + 1n)), n, cons(f2, tail(stk)), delM, insM, touched, chg);
    } else if ((op === 12n)) {
      const d = head(xaObjWasmPpUleb(tail(ins), 0n, 1n));
      return xaBeWasmHsScan(iv, al_wrap((i + 1n)), n, xaBeWasmHsStkMark(stk, d, i, true, null), delM, insM, touched, chg);
    } else if ((op === 13n)) {
      const d = head(xaObjWasmPpUleb(tail(ins), 0n, 1n));
      return xaBeWasmHsScan(iv, al_wrap((i + 1n)), n, xaBeWasmHsStkMark(stk, d, i, null, null), delM, insM, touched, chg);
    } else if ((op === 14n)) {
      const rn = xaObjWasmPpUleb(tail(ins), 0n, 1n);
      const stk2 = xaBeWasmHsMarkBrt(tail(rn), al_wrap((head(rn) + 1n)), stk);
      return xaBeWasmHsScan(iv, al_wrap((i + 1n)), n, stk2, delM, insM, touched, chg);
    } else if (((op === 11n) && pairp(stk))) {
      const r = xaBeWasmHsTryEnd(iv, head(stk), i, delM, insM, touched);
      return xaBeWasmHsScan(iv, al_wrap((i + 1n)), n, tail(stk), nth(0n, r), nth(1n, r), nth(2n, r), (al_truthy(chg) ? chg : nth(3n, r)));
    } else {
      return xaBeWasmHsScan(iv, al_wrap((i + 1n)), n, stk, delM, insM, touched, chg);
    }
  }
}

/** Flatten a list of single-instruction token lists onto reversed accumulator `acc`. */
// local
function xaBeWasmHsEmitList(insns: unknown, acc: unknown): unknown {
  if ((insns === null)) {
    return acc;
  } else {
    return xaBeWasmHsEmitList(tail(insns), xaRevPrepend(head(insns), acc));
  }
}

/** Rebuild flat forward byte stream from `iv[i..n)` applying `del-m` deletions and `ins-m` post-`end` insertions. */
// local
function xaBeWasmHsRebuild(iv: unknown, i: unknown, n: unknown, delM: unknown, insM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const a1 = ((!((delM.get(i) ?? null) === null)) ? acc : xaRevPrepend(al_vec_ref(iv, i), acc));
    const ex = (insM.get(i) ?? null);
    const a2 = ((ex === null) ? a1 : xaBeWasmHsEmitList(ex, a1));
    return xaBeWasmHsRebuild(iv, al_wrap((i + 1n)), n, delM, insM, a2);
  }
}

/** Run up to `fuel` passes of `block 64` & `if 64 .. else .. end` common-suffix `(push; local.set)` hoisting. */
// local
function xaBeWasmHoistBlkSufFix(xs: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return xs;
  } else {
    const toks = xaBeWasmHsTok(xs, null);
    if ((toks === null)) {
      return xs;
    } else {
      const iv = xaAirListToVec(toks);
      const n = al_len(iv);
      const sc = xaBeWasmHsScan(iv, 0n, n, null, new Map(), new Map(), new Map(), null);
      if ((!(al_truthy(nth(2n, sc))))) {
        return xs;
      } else {
        return xaBeWasmHoistBlkSufFix(xaBeWasmHsRebuild(iv, 0n, n, nth(0n, sc), nth(1n, sc), null), al_wrap((fuel - 1n)));
      }
    }
  }
}

/** Hoist identical trailing `(push; local.set D)` edge copies out of `block 64` and `if 64 .. else .. end` frames. */
export function xaBeWasmHoistBlkSuf(xs: unknown): unknown {
  return xaBeWasmHoistBlkSufFix(xs, 2n);
}

/** Body of multi-value 2-slot shadow-stack reload `__wasm_r{a}{b}` `() -> (i64, i64)`. */
export function xaBeWasmRslot2Body(a: unknown, b: unknown): unknown {
  return [
    null,
    xaBeWasmAsm(
      null,
      gget(xaBeWasmGTsb()),
      mem(41n, 3n, al_wrap((8n * a))),
      gget(xaBeWasmGTsb()),
      mem(41n, 3n, al_wrap((8n * b)))
    )
  ];
}

/** Body of multi-value 3-slot shadow-stack reload `__wasm_r012` `() -> (i64, i64, i64)`. */
export function xaBeWasmRslot3Body(a: unknown, b: unknown, c: unknown): unknown {
  return [
    null,
    xaBeWasmAsm(
      null,
      gget(xaBeWasmGTsb()),
      mem(41n, 3n, al_wrap((8n * a))),
      gget(xaBeWasmGTsb()),
      mem(41n, 3n, al_wrap((8n * b))),
      gget(xaBeWasmGTsb()),
      mem(41n, 3n, al_wrap((8n * c)))
    )
  ];
}

/** Body of 2-slot shadow-stack spill `__wasm_w{a}{b}` `(i64, i64) -> ()`. */
export function xaBeWasmWslot2Body(a: unknown, b: unknown): unknown {
  return [
    null,
    xaBeWasmAsm(
      null,
      gget(xaBeWasmGTsb()),
      lget(0n),
      mem(55n, 3n, al_wrap((8n * a))),
      gget(xaBeWasmGTsb()),
      lget(1n),
      mem(55n, 3n, al_wrap((8n * b)))
    )
  ];
}

/** Body of 3-slot shadow-stack spill `__wasm_w012` `(i64, i64, i64) -> ()`. */
export function xaBeWasmWslot3Body(a: unknown, b: unknown, c: unknown): unknown {
  return [
    null,
    xaBeWasmAsm(
      null,
      gget(xaBeWasmGTsb()),
      lget(0n),
      mem(55n, 3n, al_wrap((8n * a))),
      gget(xaBeWasmGTsb()),
      lget(1n),
      mem(55n, 3n, al_wrap((8n * b))),
      gget(xaBeWasmGTsb()),
      lget(2n),
      mem(55n, 3n, al_wrap((8n * c)))
    )
  ];
}

/** Register paired reload/spill stub targets into `stub-m` when `--wasm-compact` is active. */
export function xaBeWasmStubPeepMapExt(mc: unknown, m: unknown): unknown {
  if ((!(al_truthy(xaBeWasmO(mc, "compact"))))) {
    return m;
  } else {
    const r0 = xaBeWasmFnInfo("__wasm_r0", mc);
    const r1 = xaBeWasmFnInfo("__wasm_r1", mc);
    const r2 = xaBeWasmFnInfo("__wasm_r2", mc);
    const r3 = xaBeWasmFnInfo("__wasm_r3", mc);
    const w0 = xaBeWasmFnInfo("__wasm_w0", mc);
    const w1 = xaBeWasmFnInfo("__wasm_w1", mc);
    const w2 = xaBeWasmFnInfo("__wasm_w2", mc);
    const w3 = xaBeWasmFnInfo("__wasm_w3", mc);
    const r01 = xaBeWasmFnInfo("__wasm_r01", mc);
    const r012 = xaBeWasmFnInfo("__wasm_r012", mc);
    const r23 = xaBeWasmFnInfo("__wasm_r23", mc);
    const w01 = xaBeWasmFnInfo("__wasm_w01", mc);
    const w012 = xaBeWasmFnInfo("__wasm_w012", mc);
    const w23 = xaBeWasmFnInfo("__wasm_w23", mc);
    const m1 = (
      (al_truthy(r0) && al_truthy(r1) && al_truthy(r01))
        ? mapPut(m, nth(0n, r0), [
          sym("rpair"),
          nth(0n, r1),
          nth(0n, r01),
          (al_truthy(r2) ? nth(0n, r2) : -1n),
          (al_truthy(r012) ? nth(0n, r012) : -1n)
        ])
        : m
    );
    const m2 = (
      (al_truthy(r2) && al_truthy(r3) && al_truthy(r23))
        ? mapPut(m1, nth(0n, r2), [sym("rpair"), nth(0n, r3), nth(0n, r23), -1n, -1n])
        : m1
    );
    const m3 = (
      (al_truthy(w0) && al_truthy(w1) && al_truthy(w01))
        ? mapPut(m2, nth(0n, w0), [
          sym("wpair"),
          nth(0n, w1),
          nth(0n, w01),
          (al_truthy(w2) ? nth(0n, w2) : -1n),
          (al_truthy(w012) ? nth(0n, w012) : -1n)
        ])
        : m2
    );
    const m4 = (
      (al_truthy(w2) && al_truthy(w3) && al_truthy(w23))
        ? mapPut(m3, nth(0n, w2), [sym("wpair"), nth(0n, w3), nth(0n, w23), -1n, -1n])
        : m3
    );
    const m5 = (al_truthy(r01) ? mapPut(m4, sym("r01"), nth(0n, r01)) : m4);
    const m6 = (al_truthy(r012) ? mapPut(m5, sym("r012"), nth(0n, r012)) : m5);
    const m7 = (al_truthy(r23) ? mapPut(m6, sym("r23"), nth(0n, r23)) : m6);
    const m8 = (al_truthy(w01) ? mapPut(m7, sym("w01"), nth(0n, w01)) : m7);
    const m9 = (al_truthy(w012) ? mapPut(m8, sym("w012"), nth(0n, w012)) : m8);
    if (al_truthy(w23)) {
      return mapPut(m9, sym("w23"), nth(0n, w23));
    } else {
      return m9;
    }
  }
}

/** Match `local.set L` at head of forward byte stream `xs`, returning `(list L rest dbg-rev)` or nil. */
// local
function xaBeWasmMatchLset(xs: unknown, d0: unknown): unknown {
  const sk = xaObjWasmPpSkipDbg(xs, d0);
  const r = head(sk);
  if ((pairp(r) && (!pairp(head(r))) && (head(r) === 33n))) {
    const u = xaObjWasmPpUleb(tail(r), 0n, 1n);
    return [head(u), tail(u), tail(sk)];
  } else {
    return null;
  }
}

/** Match `call target` at head of forward byte stream `xs`, returning `(rest . dbg-rev)` or nil. */
// local
function xaBeWasmMatchCallFi(xs: unknown, target: unknown, d0: unknown): unknown {
  const sk = xaObjWasmPpSkipDbg(xs, d0);
  const r = head(sk);
  if ((pairp(r) && (!pairp(head(r))) && (head(r) === 16n))) {
    const u = xaObjWasmPpUleb(tail(r), 0n, 1n);
    if ((head(u) === target)) {
      return cons(tail(u), tail(sk));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Fold `call __wasm_r0; lset A; call __wasm_r1; lset B [; call __wasm_r2; lset C]` -> multi-value `r01`/`r012` (distinct locals). */
export function xaBeWasmPeepRslotPair(ent: unknown, rest: unknown, acc: unknown): unknown {
  const ma = xaBeWasmMatchLset(rest, null);
  if ((ma === null)) {
    return null;
  } else {
    const la = nth(0n, ma);
    const mc1 = xaBeWasmMatchCallFi(nth(1n, ma), nth(1n, ent), nth(2n, ma));
    if ((mc1 === null)) {
      return null;
    } else {
      const mb = xaBeWasmMatchLset(head(mc1), tail(mc1));
      if (((mb === null) || (nth(0n, mb) === la))) {
        return null;
      } else {
        const lb = nth(0n, mb);
        const f2 = nth(3n, ent);
        const f012 = nth(4n, ent);
        const mc2 = (((f2 >= 0n) && (f012 >= 0n)) ? xaBeWasmMatchCallFi(nth(1n, mb), f2, nth(2n, mb)) : null);
        const mc3 = ((mc2 === null) ? null : xaBeWasmMatchLset(head(mc2), tail(mc2)));
        if (((!(mc3 === null)) && (!(nth(0n, mc3) === la)) && (!(nth(0n, mc3) === lb)))) {
          const lc = nth(0n, mc3);
          const a1 = (() => {
            const __th_1 = acc;
            const __th_2 = xaObjWasmCall(f012, __th_1);
            const __th_3 = xaObjWasmPpRevcat(reverse(nth(2n, mc3)), __th_2);
            const __th_4 = xaObjWasmLocalSet(lc, __th_3);
            const __th_5 = xaObjWasmLocalSet(lb, __th_4);
            return xaObjWasmLocalSet(la, __th_5);
          })();
          return cons(nth(1n, mc3), a1);
        } else {
          const a1 = (() => {
            const __th_1 = acc;
            const __th_2 = xaObjWasmCall(nth(2n, ent), __th_1);
            const __th_3 = xaObjWasmPpRevcat(reverse(nth(2n, mb)), __th_2);
            const __th_4 = xaObjWasmLocalSet(lb, __th_3);
            return xaObjWasmLocalSet(la, __th_4);
          })();
          return cons(nth(1n, mb), a1);
        }
      }
    }
  }
}

/** Fold `call __wasm_w0; <push1>; call __wasm_w1 [; <push2>; call __wasm_w2]` -> `<push1> [<push2>]; call __wasm_w01/w012`. */
export function xaBeWasmPeepWslotPair(ent: unknown, rest: unknown, acc: unknown): unknown {
  const sk = xaObjWasmPpSkipDbg(rest, null);
  const r = head(sk);
  if ((!(pairp(r) && (!pairp(head(r))) && ((head(r) === 32n) || (head(r) === 66n) || (head(r) === 35n))))) {
    return null;
  } else {
    const op = head(r);
    const cp = xaObjWasmPpCopyImm(op, tail(r), [op]);
    const mc1 = xaBeWasmMatchCallFi(head(cp), nth(1n, ent), tail(sk));
    if ((mc1 === null)) {
      return null;
    } else {
      const f2 = nth(3n, ent);
      const f012 = nth(4n, ent);
      const sk2 = (((f2 >= 0n) && (f012 >= 0n)) ? xaObjWasmPpSkipDbg(head(mc1), tail(mc1)) : null);
      const r2 = ((sk2 === null) ? null : head(sk2));
      const cp2 = (
        (pairp(r2) &&
          (!pairp(head(r2))) &&
          ((head(r2) === 32n) || (head(r2) === 66n) || (head(r2) === 35n)))
          ? xaObjWasmPpCopyImm(head(r2), tail(r2), [head(r2)])
          : null
      );
      const mc2 = ((cp2 === null) ? null : xaBeWasmMatchCallFi(head(cp2), f2, tail(sk2)));
      if ((!(mc2 === null))) {
        const a1 = xaObjWasmPpRevcat(reverse(tail(mc2)), acc);
        const a2 = xaObjWasmPpRevcat(reverse(tail(cp)), a1);
        const a3 = xaObjWasmPpRevcat(reverse(tail(cp2)), a2);
        return cons(head(mc2), xaObjWasmCall(f012, a3));
      } else {
        const a1 = xaObjWasmPpRevcat(reverse(tail(mc1)), acc);
        const a2 = xaObjWasmPpRevcat(reverse(tail(cp)), a1);
        return cons(head(mc1), xaObjWasmCall(nth(2n, ent), a2));
      }
    }
  }
}

/**
 * Fold `i32.wrap_i64 (167); i64.extend_i32_s (172)` -> 1-byte `i64.extend32_s (196)`, preserving `(dbg src)`.
 * Defers when followed by `167`, `80`, or `66 0` so downstream `peep-ext-dup`/`peep-ext-z` folds still fire.
 */
export function xaBeWasmPeepWrapExt(rest: unknown, acc: unknown): unknown {
  const sk = xaObjWasmPpSkipDbg(rest, acc);
  const r = head(sk);
  if ((pairp(r) && (!pairp(head(r))) && (head(r) === 172n))) {
    const r2 = tail(r);
    const nx = ((pairp(r2) && (!pairp(head(r2)))) ? head(r2) : -1n);
    const defer = (
      al_bool((nx === 167n)) ||
      (
        al_bool((nx === 80n)) ||
        (
          al_bool((nx === 66n)) &&
          (pairp(tail(r2)) && (al_bool((!pairp(head(tail(r2))))) && al_bool((head(tail(r2)) === 0n))))
        )
      )
    );
    if (al_truthy(defer)) {
      return null;
    } else {
      return [r2, null, cons(196n, tail(sk))];
    }
  } else {
    return null;
  }
}

/** True when frame at depth `d` on `cstk` is a void `block` (0) or void `loop` (1). */
// local
function xaBeWasmCstkVoidP(cstk: unknown, d: unknown): unknown {
  if ((cstk === null)) {
    return null;
  } else if ((d === 0n)) {
    return (al_bool((head(cstk) === 0n)) || al_bool((head(cstk) === 1n)));
  } else {
    return xaBeWasmCstkVoidP(tail(cstk), al_wrap((d - 1n)));
  }
}

/**
 * Post-coloring `i32.eqz` folds: `i32.eqz; if A else B end` -> `if B else A end`, `i32.eqz; br_if L1; br L2` -> `br_if L2; br L1`,
 * and `i32.eqz; i32.eqz; (br_if|if)` -> `(br_if|if)`. Returns `(rest . acc)` or nil.
 */
export function xaBeWasmPcpEqz(rest: unknown, cstk: unknown, acc: unknown): unknown {
  const nx1 = xaBeWasmPcpNext(rest, null);
  if (((nx1 === null) || pairp(head(head(nx1))))) {
    return null;
  } else {
    const op1 = head(head(nx1));
    const r1 = tail(head(nx1));
    const d1 = tail(nx1);
    if (((op1 === 4n) && pairp(r1) && (!pairp(head(r1))))) {
      const sp = xaBeWasmPeepSplitIf(tail(r1), 0n, null, null, null);
      if ((sp === null)) {
        return null;
      } else {
        const reord = xaAppendFast(nth(1n, sp), cons(5n, xaAppendFast(nth(0n, sp), cons(11n, nth(2n, sp)))));
        return cons(cons(4n, cons(head(r1), reord)), xaBeWasmPcpEmitDbg(reverse(d1), acc));
      }
    } else if ((op1 === 13n)) {
      const u1 = xaObjWasmPpUleb(r1, 0n, 1n);
      const l1 = head(u1);
      const nx2 = xaBeWasmPcpNext(tail(u1), d1);
      if (((!(nx2 === null)) && (!pairp(head(head(nx2)))) && (head(head(nx2)) === 12n))) {
        const u2 = xaObjWasmPpUleb(tail(head(nx2)), 0n, 1n);
        const l2 = head(u2);
        if ((al_truthy(xaBeWasmCstkVoidP(cstk, l1)) && al_truthy(xaBeWasmCstkVoidP(cstk, l2)))) {
          const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx2)), acc);
          return cons(tail(u2), xaObjWasmBr(l1, xaObjWasmBrIf(l2, a1)));
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((op1 === 69n)) {
      const nx2 = xaBeWasmPcpNext(r1, d1);
      if (((!(nx2 === null)) &&
        (!pairp(head(head(nx2)))) &&
        ((head(head(nx2)) === 13n) || (head(head(nx2)) === 4n)))) {
        return cons(head(nx2), xaBeWasmPcpEmitDbg(reverse(tail(nx2)), acc));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Post-coloring 2-push sinking: `p-rev; (loc 33 X); <push Y>; <push Z>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; <push Z>; p-rev`. */
export function xaBeWasmPcpSink2(pRev: unknown, after: unknown, np: unknown, gcnt: unknown, stubM: unknown, acc: unknown): unknown {
  const nx1 = xaBeWasmPcpNext(after, null);
  if ((!((!(nx1 === null)) &&
    pairp(head(head(nx1))) &&
    al_eq(head(head(head(nx1))), sym("loc")) &&
    (nth(1n, head(head(nx1))) === 33n)))) {
    return null;
  } else {
    const x = nth(2n, head(head(nx1)));
    if ((!((x >= np) && al_equal((gcnt.get(x) ?? null), 1n)))) {
      return null;
    } else {
      const nx2 = xaBeWasmPcpNext(tail(head(nx1)), null);
      if ((nx2 === null)) {
        return null;
      } else {
        const py = xaBeWasmPcpPush(head(nx2), x, stubM);
        if ((py === null)) {
          return null;
        } else {
          const nx3 = xaBeWasmPcpNext(head(py), null);
          if ((nx3 === null)) {
            return null;
          } else {
            const pz = xaBeWasmPcpPush(head(nx3), x, stubM);
            if ((pz === null)) {
              return null;
            } else {
              const nx4 = xaBeWasmPcpNext(head(pz), null);
              if (((!(nx4 === null)) &&
                pairp(head(head(nx4))) &&
                al_eq(head(head(head(nx4))), sym("loc")) &&
                (nth(1n, head(head(nx4))) === 32n) &&
                (nth(2n, head(head(nx4))) === x))) {
                const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx1)), acc);
                const a2 = xaBeWasmPcpEmitDbg(reverse(tail(nx2)), a1);
                const a3 = xaBeWasmPcpEmitDbg(reverse(tail(py)), a2);
                const a4 = xaBeWasmPcpEmitDbg(reverse(tail(nx3)), a3);
                const a5 = xaBeWasmPcpEmitDbg(reverse(tail(pz)), a4);
                const a6 = xaBeWasmPcpEmitDbg(reverse(tail(nx4)), a5);
                return cons(tail(head(nx4)), xaBeWasmPcpEmitDbg(reverse(pRev), a6));
              } else {
                return null;
              }
            }
          }
        }
      }
    }
  }
}

/** True when `cond-op` is a treed `(l.not b1)` or `(l.ne x 0)` whose inverted form emits fewer bytes (`i64.eqz` vs `i64.eqz; i32.eqz`). */
export function xaBeWasmBrPreferInvP(condOp: unknown, fx_2: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(condOp), sym("var"))))) {
    return null;
  } else {
    const tr = xaBeWasmTreeOf(xaAirVOpArg1(condOp), fx_2);
    if ((tr === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(tr));
      const as = xaAirInstArgs(tr);
      return (
        al_equal(op, "l.not") ||
        (
          al_equal(op, "l.ne") &&
          (
            pairp(as) &&
            (
              pairp(tail(as)) &&
              (
                (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_bool((xaAirVOpArg1(nth(1n, as)) === 0n))) ||
                (al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) && al_bool((xaAirVOpArg1(nth(0n, as)) === 0n)))
              )
            )
          )
        )
      );
    }
  }
}

/** Emit branchless `select` when `br c bt bf` targets the same block `j` with 1 non-`v128` block param, or return nil. */
export function xaBeWasmEmitBrSelect(c0: unknown, bt: unknown, bf: unknown, bi: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const ti = xaBeWasmEdgeIdx(bt, fx_2);
  const fi = xaBeWasmEdgeIdx(bf, fx_2);
  if ((!(ti === fi))) {
    return null;
  } else {
    const ps = ((fx_2.get("bparams") ?? null).get(ti) ?? null);
    const ta = xaAirVOpArg2(bt);
    const fa = xaAirVOpArg2(bf);
    if ((!(pairp(ps) &&
      (tail(ps) === null) &&
      pairp(ta) &&
      (tail(ta) === null) &&
      pairp(fa) &&
      (tail(fa) === null)))) {
      return null;
    } else {
      const p = head(ps);
      const sk = xaBeWasmSlotOf(p, fx_2);
      const vt = ((sk === null) ? xaBeWasmLvt(p, fx_2) : 126n);
      if ((vt === 123n)) {
        return null;
      } else {
        const inv = xaBeWasmBrPreferInvP(c0, fx_2);
        const v1 = (al_truthy(inv) ? head(fa) : head(ta));
        const v2 = (al_truthy(inv) ? head(ta) : head(fa));
        const a0 = xaBeWasmSlotPre(sk, fx_2, acc);
        const r1 = xaBeWasmOp(v1, vt, null, fx_2, mc, a0);
        const r2 = xaBeWasmOp(v2, vt, null, fx_2, tail(r1), head(r1));
        const r3 = xaBeWasmPushBrCond(c0, inv, fx_2, tail(r2), head(r2));
        const a1 = xaBeWasmSetPre(p, sk, vt, fx_2, cons(27n, head(r3)));
        return cons(
          ((ti === al_wrap((bi + 1n))) ? a1 : ((ti > bi) ? xaObjWasmBr(xaBeWasmFwdDepth(bi, ti, 0n, fx_2), a1) : xaBeWasmBackEdge(bi, ti, 0n, fx_2, a1))),
          tail(r3)
        );
      }
    }
  }
}

/** True when block `b` is a single-pred param-free non-loop block ending in `(jump (join ...))`. */
// local
function xaBeWasmInlif2ArmP(blks1: unknown, bidx1: unknown, preds1: unknown, lend: unknown, ends: unknown, bi: unknown, arm: unknown, join: unknown): unknown {
  const b = xaAirVBlkAt(blks1, arm);
  const tm = xaAirBlkTerm(b);
  return (
    al_equal((preds1.get(arm) ?? null), [bi]) &&
    (
      al_bool((xaAirBlkParams(b) === null)) &&
      (
        al_bool(((lend.get(arm) ?? null) === null)) &&
        (
          al_bool(((ends.get(arm) ?? null) === null)) &&
          (
            al_bool((!(tm === null))) &&
            (
              al_equal(al_str(xaAirTermOp(tm)), "jump") &&
              al_bool(((bidx1.get(xaAirVOpArg1(head(xaAirTermArgs(tm)))) ?? null) === join))
            )
          )
        )
      )
    )
  );
}

/** Detect 2-arm acyclic `if-else` diamond `(bi -> (bi+1, bi+2) -> bi+3)`, returning `(list t-blk join f-blk inv-p 'sel2)` or nil. */
export function xaBeWasmScfgInlif2Try(blks1: unknown, bidx1: unknown, preds1: unknown, lend: unknown, ends: unknown, bi: unknown, nr: unknown): unknown {
  if ((al_wrap((bi + 3n)) >= nr)) {
    return null;
  } else {
    const b1 = al_wrap((bi + 1n));
    const b2 = al_wrap((bi + 2n));
    const join = al_wrap((bi + 3n));
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks1, bi));
    if ((!((!(tm === null)) &&
      al_equal(al_str(xaAirTermOp(tm)), "br") &&
      ((ends.get(bi) ?? null) === null) &&
      ((lend.get(join) ?? null) === null) &&
      al_truthy(xaBeWasmInlif2ArmP(blks1, bidx1, preds1, lend, ends, bi, b1, join)) &&
      al_truthy(xaBeWasmInlif2ArmP(blks1, bidx1, preds1, lend, ends, bi, b2, join))))) {
      return null;
    } else {
      const args = xaAirTermArgs(tm);
      const bt = nth(1n, args);
      const bf = nth(2n, args);
      const ti = (bidx1.get(xaAirVOpArg1(bt)) ?? null);
      const fi = (bidx1.get(xaAirVOpArg1(bf)) ?? null);
      if (((ti === b1) && (fi === b2) && (xaAirVOpArg2(bt) === null) && (xaAirVOpArg2(bf) === null))) {
        return [b1, join, b2, null, sym("sel2")];
      } else if (((ti === b2) && (fi === b1) && (xaAirVOpArg2(bt) === null) && (xaAirVOpArg2(bf) === null))) {
        return [b1, join, b2, true, sym("sel2")];
      } else {
        return null;
      }
    }
  }
}

/** Emit 2-arm diamond `(bi -> (b1, b2) -> join)` as branchless `select` when pure 1-param, else `if 64 ... else ... end`. */
export function xaBeWasmScfgEmitInlif2(blks: unknown, bi: unknown, il: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const b1 = nth(0n, il);
  const join = nth(1n, il);
  const b2 = nth(2n, il);
  const invP = nth(3n, il);
  const b0 = xaAirVBlkAt(blks, bi);
  const i0 = xaAirBlkInsts(b0);
  const r0 = xaBeWasmEmitInsts(i0, 0n, xaAirVNinsts(i0), bi, fx_2, mc, acc);
  const c0 = nth(0n, xaAirTermArgs(xaAirBlkTerm(b0)));
  const ba = xaAirVBlkAt(blks, b1);
  const bb = xaAirVBlkAt(blks, b2);
  const ia = xaAirBlkInsts(ba);
  const ib = xaAirBlkInsts(bb);
  const jp = ((fx_2.get("bparams") ?? null).get(join) ?? null);
  const ea = xaAirVOpArg2(head(xaAirTermArgs(xaAirBlkTerm(ba))));
  const eb = xaAirVOpArg2(head(xaAirTermArgs(xaAirBlkTerm(bb))));
  if ((pairp(jp) &&
    (tail(jp) === null) &&
    pairp(ea) &&
    (tail(ea) === null) &&
    pairp(eb) &&
    (tail(eb) === null) &&
    al_truthy(xaBeWasmInlifAllSkippedP(ia, 0n, xaAirVNinsts(ia), fx_2)) &&
    al_truthy(xaBeWasmInlifAllSkippedP(ib, 0n, xaAirVNinsts(ib), fx_2)) &&
    (!((() => {
      const sk = xaBeWasmSlotOf(head(jp), fx_2);
      if ((sk === null)) {
        return xaBeWasmLvt(head(jp), fx_2);
      } else {
        return 126n;
      }
    })() === 123n)))) {
    const p = head(jp);
    const sk = xaBeWasmSlotOf(p, fx_2);
    const vt = ((sk === null) ? xaBeWasmLvt(p, fx_2) : 126n);
    const a0 = xaBeWasmSlotPre(sk, fx_2, head(r0));
    const r1 = xaBeWasmOp(head(ea), vt, null, fx_2, tail(r0), a0);
    const r2 = xaBeWasmOp(head(eb), vt, null, fx_2, tail(r1), head(r1));
    const r3 = xaBeWasmPushBrCond(c0, invP, fx_2, tail(r2), head(r2));
    return cons(xaBeWasmSetPre(p, sk, vt, fx_2, cons(27n, head(r3))), tail(r3));
  } else {
    const r1 = xaBeWasmPushBrCond(c0, invP, fx_2, tail(r0), head(r0));
    const ra0 = xaBeWasmEmitInsts(
      ia,
      0n,
      xaAirVNinsts(ia),
      b1,
      mapPut(fx_2, "cur-bi", b1),
      tail(r1),
      xaObjWasmIf(64n, head(r1))
    );
    const ra1 = xaBeWasmEdgeCopy(
      head(xaAirTermArgs(xaAirBlkTerm(ba))),
      join,
      mapPut(fx_2, "cur-bi", b1),
      tail(ra0),
      head(ra0)
    );
    const rb0 = xaBeWasmEmitInsts(
      ib,
      0n,
      xaAirVNinsts(ib),
      b2,
      mapPut(fx_2, "cur-bi", b2),
      tail(ra1),
      xaObjWasmElse(head(ra1))
    );
    const rb1 = xaBeWasmEdgeCopy(
      head(xaAirTermArgs(xaAirBlkTerm(bb))),
      join,
      mapPut(fx_2, "cur-bi", b2),
      tail(rb0),
      head(rb0)
    );
    return cons(xaObjWasmEnd(head(rb1)), tail(rb1));
  }
}

/** Unit self-test for Wave-2 Wasm32 passes (positive + hostile-negative: relocal, hoist, wrap-ext, eqz, pairs, sink2). */
export function xaBeWasmWave2Selftest(): unknown {
  const rfFwd = [
    3n,
    64n,
    [sym("loc"), 32n, 2n],
    [sym("loc"), 33n, 2n],
    11n,
    [sym("loc"), 32n, 1n],
    [sym("loc"), 33n, 1n],
    11n
  ];
  const rf = xaBeWasmRelocalFreq(reverse(rfFwd), 1n, [126n, 126n]);
  const hsOk = xaBeWasmHoistBlkSuf([2n, 64n, 32n, 0n, 4n, 64n, 32n, 1n, 33n, 5n, 12n, 1n, 11n, 32n, 1n, 33n, 5n, 11n, 11n]);
  const hsNeg = xaBeWasmHoistBlkSuf([2n, 64n, 32n, 0n, 13n, 0n, 32n, 1n, 33n, 5n, 11n, 11n]);
  const weOk = xaBeWasmPeepWrapExt([172n, 11n], null);
  const weDef = xaBeWasmPeepWrapExt([172n, 167n, 11n], null);
  const eqOk = xaBeWasmPcpEqz([13n, 0n, 12n, 1n, 11n], [0n, 0n], null);
  const eqNv = xaBeWasmPcpEqz([13n, 0n, 12n, 1n, 11n], [2n, 0n], null);
  const sm = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(new Map(), 100n, [sym("rpair"), 101n, 105n, -1n, -1n]), 101n, cons(sym("rslot"), 1n)), 102n, [sym("wpair"), 103n, 106n, -1n, -1n]), 103n, cons(sym("wslot"), 1n)), sym("r01"), 105n), sym("w01"), 106n);
  const rpOk = xaBeWasmPeepRslotPair([sym("rpair"), 101n, 105n, -1n, -1n], [33n, 5n, 16n, 101n, 33n, 6n, 11n], null);
  const rpAl = xaBeWasmPeepRslotPair([sym("rpair"), 101n, 105n, -1n, -1n], [33n, 5n, 16n, 101n, 33n, 5n, 11n], null);
  const wpOk = xaBeWasmPeepWslotPair([sym("wpair"), 103n, 106n, -1n, -1n], [32n, 6n, 16n, 103n, 11n], null);
  const gc = mapPut(new Map(), 5n, 1n);
  const s2Ok = xaBeWasmPcpSink2([[sym("loc"), 32n, 1n]], [[sym("loc"), 33n, 5n], [sym("loc"), 32n, 2n], [sym("loc"), 32n, 3n], [sym("loc"), 32n, 5n], 11n], 1n, gc, sm, null);
  const s2Al = xaBeWasmPcpSink2([[sym("loc"), 32n, 1n]], [[sym("loc"), 33n, 5n], [sym("loc"), 32n, 5n], [sym("loc"), 32n, 3n], [sym("loc"), 32n, 5n], 11n], 1n, gc, sm, null);
  return (
    al_equal((tail(rf).get(2n) ?? null), 1n) &&
    (
      al_equal((tail(rf).get(1n) ?? null), 2n) &&
      (
        al_equal(hsOk, [2n, 64n, 32n, 0n, 4n, 64n, 12n, 1n, 11n, 11n, 32n, 1n, 33n, 5n, 11n]) &&
        (
          al_equal(hsNeg, [2n, 64n, 32n, 0n, 13n, 0n, 32n, 1n, 33n, 5n, 11n, 11n]) &&
          (
            al_bool((!(weOk === null))) &&
            (
              al_equal(nth(2n, weOk), [196n]) &&
              (
                al_bool((weDef === null)) &&
                (
                  al_bool((!(eqOk === null))) &&
                  (
                    al_equal(reverse(tail(eqOk)), [13n, 1n, 12n, 0n]) &&
                    (
                      al_bool((eqNv === null)) &&
                      (
                        al_bool((!(rpOk === null))) &&
                        (
                          al_equal(reverse(tail(rpOk)), [16n, 105n, 33n, 6n, 33n, 5n]) &&
                          (
                            al_bool((rpAl === null)) &&
                            (
                              al_bool((!(wpOk === null))) &&
                              (
                                al_equal(reverse(tail(wpOk)), [32n, 6n, 16n, 106n]) &&
                                (
                                  al_bool((!(s2Ok === null))) &&
                                  (
                                    al_equal(reverse(tail(s2Ok)), [[sym("loc"), 32n, 2n], [sym("loc"), 32n, 3n], [sym("loc"), 32n, 1n]]) &&
                                    al_bool((s2Al === null))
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
  );
}

