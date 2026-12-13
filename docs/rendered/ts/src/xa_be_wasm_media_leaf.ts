// [Alien pure view (ts) | 153 fns, 0 structs | 2 effectful]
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Emit a 0xFD-prefixed SIMD128 memory instruction with `(align, offset)` memarg. */
// local
function xaR4wVmem(sub: unknown, align: unknown, off: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(off, xaObjWasmUleb(align, xaObjWasmSimd(sub, acc)));
}

/** Emit `v128.load align=0 offset=off`. */
// local
function xaR4wVld(off: unknown, acc: unknown): unknown {
  return xaR4wVmem(0n, 0n, off, acc);
}

/** Emit `v128.store align=0 offset=off`. */
// local
function xaR4wVst(off: unknown, acc: unknown): unknown {
  return xaR4wVmem(11n, 0n, off, acc);
}

/** Emit `i8x16.shuffle` with 16 lane-index immediate bytes. */
// local
function xaR4wShuf(lanes: unknown, acc: unknown): unknown {
  return xaObjWasmSimdBytes(13n, lanes, acc);
}

/** Emit `v128.const` with 16 raw immediate bytes. */
// local
function xaR4wVconst(bs: unknown, acc: unknown): unknown {
  return xaObjWasmSimdBytes(12n, bs, acc);
}

/** Emit `v128.const` all-zero vector. */
// local
function xaR4wVzero(acc: unknown): unknown {
  return xaR4wVconst([0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n], acc);
}

/** Emit `local.set dst (i32.wrap_i64 (local.get src))`. */
// local
function xaR4wWrap(src: unknown, dst: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(acc, lget(src), op(167n), lset(dst));
}

/** Emit `local.set loc (i32.add (local.get loc) (i32.const imm))`. */
// local
function xaR4wAdd32(loc: unknown, imm: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(acc, lget(loc), i32(imm), op(106n), lset(loc));
}

/** Emit `if ((local.tee loc (i32.sub (local.get loc) step)) > 0) br_if 0`. */
// local
function xaR4wLoopDec(loc: unknown, step: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(acc, lget(loc), i32(step), op(107n), ltee(loc), i32(0n), op(74n), xaObjWasmBrIf(0n));
}

/** Emit a list of `n` repeated valtype bytes onto `acc`. */
// local
function xaR4wRep(n: unknown, vt: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaR4wRep(al_wrap((n - 1n)), vt, cons(vt, acc));
  }
}

/** Emit one 16B/iter SIMD128 byte-op loop for `rt_r4_byte_op_hw` (locals: 6=dp, 7=ap, 8=bp, 9=rem, 11=va, 12=vb, 13=vone). */
// local
function xaR4wByteOpLoop(kind: unknown, acc: unknown): unknown {
  const a0 = xaBeWasmAsm(acc, xaObjWasmLoop(64n), lget(6n), lget(7n), xaR4wVld(0n), lget(8n), xaR4wVld(0n));
  const a1 = ((kind === 0n) ? xaObjWasmSimd(110n, a0) : ((kind === 1n) ? xaObjWasmSimd(113n, a0) : ((kind === 2n) ? xaBeWasmAsm(
    a0,
    lset(12n),
    lset(11n),
    lget(11n),
    lget(12n),
    xaObjWasmSimd(123n),
    lget(11n),
    lget(12n),
    xaObjWasmSimd(81n),
    lget(13n),
    xaObjWasmSimd(78n),
    xaObjWasmSimd(113n)
  ) : ((kind === 3n) ? xaBeWasmAsm(
    a0,
    lset(12n),
    lset(11n),
    lget(11n),
    lget(12n),
    xaObjWasmSimd(121n),
    lget(11n),
    lget(12n),
    xaObjWasmSimd(119n),
    xaObjWasmSimd(113n)
  ) : ((kind === 4n) ? xaObjWasmSimd(119n, a0) : xaObjWasmSimd(121n, a0))))));
  return xaBeWasmAsm(
    a1,
    xaR4wVst(0n),
    xaR4wAdd32(6n, 16n),
    xaR4wAdd32(7n, 16n),
    xaR4wAdd32(8n, 16n),
    xaR4wLoopDec(9n, 16n),
    end()
  );
}

/** Emit `rt_r4_byte_op_hw(op, dst, a, b, cnt16, mode) -> 0` using 16B/iter SIMD128 ops 0..5. */
// local
function xaR4wByteOpRec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR4wWrap(1n, 6n),
    xaR4wWrap(2n, 7n),
    xaR4wWrap(3n, 8n),
    xaR4wWrap(4n, 9n),
    xaR4wWrap(0n, 10n),
    lget(10n),
    op(69n),
    if_(64n),
    xaR4wByteOpLoop(0n),
    else_(),
    lget(10n),
    i32(1n),
    op(70n),
    if_(64n),
    xaR4wByteOpLoop(1n),
    else_(),
    lget(10n),
    i32(2n),
    op(70n),
    if_(64n),
    i32(1n),
    xaObjWasmSimd(15n),
    lset(13n),
    xaR4wByteOpLoop(2n),
    else_(),
    lget(10n),
    i32(3n),
    op(70n),
    if_(64n),
    xaR4wByteOpLoop(3n),
    else_(),
    lget(10n),
    i32(4n),
    op(70n),
    if_(64n),
    xaR4wByteOpLoop(4n),
    else_(),
    xaR4wByteOpLoop(5n),
    end(),
    end(),
    end(),
    end(),
    end(),
    i64(0n)
  );
  return [
    "rt_r4_byte_op_hw",
    xaR4wRep(6n, 126n, null),
    [126n],
    [127n, 127n, 127n, 127n, 127n, 123n, 123n, 123n],
    body
  ];
}

/** Pack one 3-bit swizzle lane `k` (0..3) from local 7 (`perm`) into locals 9 (`idx4`) and 10 (`or4`). */
// local
function xaR4wSwizzleLane(k: unknown, acc: unknown): unknown {
  const sh = al_wrap((k * 3n));
  const bsh = al_wrap((k * 8n));
  return xaBeWasmAsm(
    acc,
    lget(7n),
    i32(sh),
    op(118n),
    i32(7n),
    op(113n),
    ltee(11n),
    i32(4n),
    op(72n),
    if_(127n),
    lget(11n),
    else_(),
    i32(255n),
    end(),
    i32(bsh),
    op(116n),
    lget(9n),
    op(114n),
    lset(9n),
    lget(11n),
    i32(5n),
    op(70n),
    if_(64n),
    lget(10n),
    i32(255n),
    i32(bsh),
    op(116n),
    op(114n),
    lset(10n),
    end()
  );
}

/** Emit `rt_r4_swizzle4_hw(dst, src, perm, cnt_px4, mode) -> 0` using `i8x16.swizzle` + `v128.or` at 4 px/iter. */
// local
function xaR4wSwizzle4Rec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR4wWrap(0n, 5n),
    xaR4wWrap(1n, 6n),
    xaR4wWrap(2n, 7n),
    xaR4wWrap(3n, 8n),
    xaR4wSwizzleLane(0n),
    xaR4wSwizzleLane(1n),
    xaR4wSwizzleLane(2n),
    xaR4wSwizzleLane(3n),
    lget(9n),
    xaObjWasmSimd(17n),
    xaR4wVconst([0n, 0n, 0n, 0n, 4n, 4n, 4n, 4n, 8n, 8n, 8n, 8n, 12n, 12n, 12n, 12n]),
    xaObjWasmSimd(112n),
    lset(12n),
    lget(10n),
    xaObjWasmSimd(17n),
    lset(13n),
    xaObjWasmLoop(64n),
    lget(5n),
    lget(6n),
    xaR4wVld(0n),
    lget(12n),
    xaObjWasmSimd(14n),
    lget(13n),
    xaObjWasmSimd(80n),
    xaR4wVst(0n),
    xaR4wAdd32(5n, 16n),
    xaR4wAdd32(6n, 16n),
    xaR4wLoopDec(8n, 4n),
    end(),
    i64(0n)
  );
  return [
    "rt_r4_swizzle4_hw",
    xaR4wRep(5n, 126n, null),
    [126n],
    [127n, 127n, 127n, 127n, 127n, 127n, 127n, 123n, 123n],
    body
  ];
}

/** Emit the 2-channel 16-pixel deinterleave loop onto `acc` (6=d0, 7=d1, 10=sp, 11=rem, 14=v0, 15=v1). */
// local
function xaR4wDeint2Loop(acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    xaObjWasmLoop(64n),
    lget(10n),
    xaR4wVld(0n),
    lset(14n),
    lget(10n),
    xaR4wVld(16n),
    lset(15n),
    lget(6n),
    lget(14n),
    lget(15n),
    xaR4wShuf([0n, 2n, 4n, 6n, 8n, 10n, 12n, 14n, 16n, 18n, 20n, 22n, 24n, 26n, 28n, 30n]),
    xaR4wVst(0n),
    lget(7n),
    lget(14n),
    lget(15n),
    xaR4wShuf([1n, 3n, 5n, 7n, 9n, 11n, 13n, 15n, 17n, 19n, 21n, 23n, 25n, 27n, 29n, 31n]),
    xaR4wVst(0n),
    xaR4wAdd32(6n, 16n),
    xaR4wAdd32(7n, 16n),
    xaR4wAdd32(10n, 32n),
    xaR4wLoopDec(11n, 16n),
    end()
  );
}

/** Emit the 3-channel 16-pixel deinterleave loop onto `acc` (6..8=d0..d2, 10=sp, 11=rem, 14..16=v0..v2). */
// local
function xaR4wDeint3Loop(acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    xaObjWasmLoop(64n),
    lget(10n),
    xaR4wVld(0n),
    lset(14n),
    lget(10n),
    xaR4wVld(16n),
    lset(15n),
    lget(10n),
    xaR4wVld(32n),
    lset(16n),
    lget(6n),
    lget(14n),
    lget(15n),
    xaR4wShuf([0n, 3n, 6n, 9n, 12n, 15n, 18n, 21n, 24n, 27n, 30n, 0n, 0n, 0n, 0n, 0n]),
    lget(16n),
    xaR4wShuf([0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 10n, 17n, 20n, 23n, 26n, 29n]),
    xaR4wVst(0n),
    lget(7n),
    lget(14n),
    lget(15n),
    xaR4wShuf([1n, 4n, 7n, 10n, 13n, 16n, 19n, 22n, 25n, 28n, 31n, 0n, 0n, 0n, 0n, 0n]),
    lget(16n),
    xaR4wShuf([0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 10n, 18n, 21n, 24n, 27n, 30n]),
    xaR4wVst(0n),
    lget(8n),
    lget(14n),
    lget(15n),
    xaR4wShuf([2n, 5n, 8n, 11n, 14n, 17n, 20n, 23n, 26n, 29n, 0n, 0n, 0n, 0n, 0n, 0n]),
    lget(16n),
    xaR4wShuf([0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 16n, 19n, 22n, 25n, 28n, 31n]),
    xaR4wVst(0n),
    xaR4wAdd32(6n, 16n),
    xaR4wAdd32(7n, 16n),
    xaR4wAdd32(8n, 16n),
    xaR4wAdd32(10n, 48n),
    xaR4wLoopDec(11n, 16n),
    end()
  );
}

/** Emit the 4-channel 16-pixel deinterleave loop onto `acc` (6..9=d0..d3, 10=sp, 11=rem, 14..21=v0..v3,t0..t3). */
// local
function xaR4wDeint4Loop(acc: unknown): unknown {
  const lo8 = [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 16n, 17n, 18n, 19n, 20n, 21n, 22n, 23n];
  const hi8 = [8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n, 24n, 25n, 26n, 27n, 28n, 29n, 30n, 31n];
  const g01 = [0n, 4n, 8n, 12n, 16n, 20n, 24n, 28n, 1n, 5n, 9n, 13n, 17n, 21n, 25n, 29n];
  const g23 = [2n, 6n, 10n, 14n, 18n, 22n, 26n, 30n, 3n, 7n, 11n, 15n, 19n, 23n, 27n, 31n];
  return xaBeWasmAsm(
    acc,
    xaObjWasmLoop(64n),
    lget(10n),
    xaR4wVld(0n),
    lset(14n),
    lget(10n),
    xaR4wVld(16n),
    lset(15n),
    lget(10n),
    xaR4wVld(32n),
    lset(16n),
    lget(10n),
    xaR4wVld(48n),
    lset(17n),
    lget(14n),
    lget(15n),
    xaR4wShuf(g01),
    lset(18n),
    lget(16n),
    lget(17n),
    xaR4wShuf(g01),
    lset(19n),
    lget(14n),
    lget(15n),
    xaR4wShuf(g23),
    lset(20n),
    lget(16n),
    lget(17n),
    xaR4wShuf(g23),
    lset(21n),
    lget(6n),
    lget(18n),
    lget(19n),
    xaR4wShuf(lo8),
    xaR4wVst(0n),
    lget(7n),
    lget(18n),
    lget(19n),
    xaR4wShuf(hi8),
    xaR4wVst(0n),
    lget(8n),
    lget(20n),
    lget(21n),
    xaR4wShuf(lo8),
    xaR4wVst(0n),
    lget(9n),
    lget(20n),
    lget(21n),
    xaR4wShuf(hi8),
    xaR4wVst(0n),
    xaR4wAdd32(6n, 16n),
    xaR4wAdd32(7n, 16n),
    xaR4wAdd32(8n, 16n),
    xaR4wAdd32(9n, 16n),
    xaR4wAdd32(10n, 64n),
    xaR4wLoopDec(11n, 16n),
    end()
  );
}

/** Emit `rt_r4_deinterleave_hw(dst, dstr, src, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter. */
// local
function xaR4wDeinterleaveRec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR4wWrap(0n, 6n),
    xaR4wWrap(1n, 13n),
    xaR4wWrap(2n, 10n),
    xaR4wWrap(3n, 12n),
    xaR4wWrap(4n, 11n),
    lget(6n),
    lget(13n),
    op(106n),
    ltee(7n),
    lget(13n),
    op(106n),
    ltee(8n),
    lget(13n),
    op(106n),
    lset(9n),
    lget(12n),
    i32(2n),
    op(70n),
    if_(64n),
    xaR4wDeint2Loop(),
    else_(),
    lget(12n),
    i32(3n),
    op(70n),
    if_(64n),
    xaR4wDeint3Loop(),
    else_(),
    xaR4wDeint4Loop(),
    end(),
    end(),
    i64(0n)
  );
  return [
    "rt_r4_deinterleave_hw",
    xaR4wRep(6n, 126n, null),
    [126n],
    xaR4wRep(8n, 127n, xaR4wRep(8n, 123n, null)),
    body
  ];
}

/** Emit the 2-channel 16-pixel interleave loop onto `acc` (6=dp, 7=s0, 8=s1, 11=rem, 14=c0, 15=c1). */
// local
function xaR4wInt2Loop(acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    xaObjWasmLoop(64n),
    lget(7n),
    xaR4wVld(0n),
    lset(14n),
    lget(8n),
    xaR4wVld(0n),
    lset(15n),
    lget(6n),
    lget(14n),
    lget(15n),
    xaR4wShuf([0n, 16n, 1n, 17n, 2n, 18n, 3n, 19n, 4n, 20n, 5n, 21n, 6n, 22n, 7n, 23n]),
    xaR4wVst(0n),
    lget(6n),
    lget(14n),
    lget(15n),
    xaR4wShuf([8n, 24n, 9n, 25n, 10n, 26n, 11n, 27n, 12n, 28n, 13n, 29n, 14n, 30n, 15n, 31n]),
    xaR4wVst(16n),
    xaR4wAdd32(6n, 32n),
    xaR4wAdd32(7n, 16n),
    xaR4wAdd32(8n, 16n),
    xaR4wLoopDec(11n, 16n),
    end()
  );
}

/** Emit the 3-channel 16-pixel interleave loop onto `acc` (6=dp, 7..9=s0..s2, 11=rem, 14..16=c0..c2). */
// local
function xaR4wInt3Loop(acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    xaObjWasmLoop(64n),
    lget(7n),
    xaR4wVld(0n),
    lset(14n),
    lget(8n),
    xaR4wVld(0n),
    lset(15n),
    lget(9n),
    xaR4wVld(0n),
    lset(16n),
    lget(6n),
    lget(14n),
    lget(15n),
    xaR4wShuf([0n, 16n, 0n, 1n, 17n, 0n, 2n, 18n, 0n, 3n, 19n, 0n, 4n, 20n, 0n, 5n]),
    lget(16n),
    xaR4wShuf([0n, 1n, 16n, 3n, 4n, 17n, 6n, 7n, 18n, 9n, 10n, 19n, 12n, 13n, 20n, 15n]),
    xaR4wVst(0n),
    lget(6n),
    lget(14n),
    lget(15n),
    xaR4wShuf([21n, 0n, 6n, 22n, 0n, 7n, 23n, 0n, 8n, 24n, 0n, 9n, 25n, 0n, 10n, 26n]),
    lget(16n),
    xaR4wShuf([0n, 21n, 2n, 3n, 22n, 5n, 6n, 23n, 8n, 9n, 24n, 11n, 12n, 25n, 14n, 15n]),
    xaR4wVst(16n),
    lget(6n),
    lget(14n),
    lget(15n),
    xaR4wShuf([0n, 11n, 27n, 0n, 12n, 28n, 0n, 13n, 29n, 0n, 14n, 30n, 0n, 15n, 31n, 0n]),
    lget(16n),
    xaR4wShuf([26n, 1n, 2n, 27n, 4n, 5n, 28n, 7n, 8n, 29n, 10n, 11n, 30n, 13n, 14n, 31n]),
    xaR4wVst(32n),
    xaR4wAdd32(6n, 48n),
    xaR4wAdd32(7n, 16n),
    xaR4wAdd32(8n, 16n),
    xaR4wAdd32(9n, 16n),
    xaR4wLoopDec(11n, 16n),
    end()
  );
}

/** Emit the 4-channel 16-pixel interleave loop onto `acc` (6=dp, 7..10=s0..s3, 11=rem, 14..21=c0..c3,t0..t3). */
// local
function xaR4wInt4Loop(acc: unknown): unknown {
  const z0 = [0n, 16n, 1n, 17n, 2n, 18n, 3n, 19n, 4n, 20n, 5n, 21n, 6n, 22n, 7n, 23n];
  const z1 = [8n, 24n, 9n, 25n, 10n, 26n, 11n, 27n, 12n, 28n, 13n, 29n, 14n, 30n, 15n, 31n];
  const w0 = [0n, 1n, 16n, 17n, 2n, 3n, 18n, 19n, 4n, 5n, 20n, 21n, 6n, 7n, 22n, 23n];
  const w1 = [8n, 9n, 24n, 25n, 10n, 11n, 26n, 27n, 12n, 13n, 28n, 29n, 14n, 15n, 30n, 31n];
  return xaBeWasmAsm(
    acc,
    xaObjWasmLoop(64n),
    lget(7n),
    xaR4wVld(0n),
    lset(14n),
    lget(8n),
    xaR4wVld(0n),
    lset(15n),
    lget(9n),
    xaR4wVld(0n),
    lset(16n),
    lget(10n),
    xaR4wVld(0n),
    lset(17n),
    lget(14n),
    lget(15n),
    xaR4wShuf(z0),
    lset(18n),
    lget(14n),
    lget(15n),
    xaR4wShuf(z1),
    lset(19n),
    lget(16n),
    lget(17n),
    xaR4wShuf(z0),
    lset(20n),
    lget(16n),
    lget(17n),
    xaR4wShuf(z1),
    lset(21n),
    lget(6n),
    lget(18n),
    lget(20n),
    xaR4wShuf(w0),
    xaR4wVst(0n),
    lget(6n),
    lget(18n),
    lget(20n),
    xaR4wShuf(w1),
    xaR4wVst(16n),
    lget(6n),
    lget(19n),
    lget(21n),
    xaR4wShuf(w0),
    xaR4wVst(32n),
    lget(6n),
    lget(19n),
    lget(21n),
    xaR4wShuf(w1),
    xaR4wVst(48n),
    xaR4wAdd32(6n, 64n),
    xaR4wAdd32(7n, 16n),
    xaR4wAdd32(8n, 16n),
    xaR4wAdd32(9n, 16n),
    xaR4wAdd32(10n, 16n),
    xaR4wLoopDec(11n, 16n),
    end()
  );
}

/** Emit `rt_r4_interleave_hw(dst, src, sstr, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter. */
// local
function xaR4wInterleaveRec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR4wWrap(0n, 6n),
    xaR4wWrap(1n, 7n),
    xaR4wWrap(2n, 13n),
    xaR4wWrap(3n, 12n),
    xaR4wWrap(4n, 11n),
    lget(7n),
    lget(13n),
    op(106n),
    ltee(8n),
    lget(13n),
    op(106n),
    ltee(9n),
    lget(13n),
    op(106n),
    lset(10n),
    lget(12n),
    i32(2n),
    op(70n),
    if_(64n),
    xaR4wInt2Loop(),
    else_(),
    lget(12n),
    i32(3n),
    op(70n),
    if_(64n),
    xaR4wInt3Loop(),
    else_(),
    xaR4wInt4Loop(),
    end(),
    end(),
    i64(0n)
  );
  return [
    "rt_r4_interleave_hw",
    xaR4wRep(6n, 126n, null),
    [126n],
    xaR4wRep(8n, 127n, xaR4wRep(8n, 123n, null)),
    body
  ];
}

/** Emit the 7-stride 16B lane loader for `rt_r4_macc_u8_hw` (12=cur_p, 13=stk, 23=v, 27=t0, 28=t1). */
// local
function xaR4wMaccLoad(acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(13n),
    i32(1n),
    op(70n),
    if_(64n),
    lget(12n),
    xaR4wVld(0n),
    lset(23n),
    xaR4wAdd32(12n, 16n),
    else_(),
    lget(13n),
    i32(-4n),
    op(70n),
    if_(64n),
    lget(12n),
    xaR4wVld(0n),
    ltee(27n),
    lget(27n),
    xaR4wShuf([0n, 0n, 2n, 2n, 4n, 4n, 6n, 6n, 8n, 8n, 10n, 10n, 12n, 12n, 14n, 14n]),
    lset(23n),
    xaR4wAdd32(12n, 16n),
    else_(),
    lget(13n),
    i32(-2n),
    op(70n),
    if_(64n),
    lget(12n),
    xaR4wVmem(93n, 0n, 0n),
    ltee(27n),
    lget(27n),
    xaR4wShuf([0n, 0n, 1n, 1n, 2n, 2n, 3n, 3n, 4n, 4n, 5n, 5n, 6n, 6n, 7n, 7n]),
    lset(23n),
    xaR4wAdd32(12n, 8n),
    else_(),
    lget(13n),
    op(69n),
    if_(64n),
    lget(12n),
    xaR4wVmem(7n, 0n, 0n),
    lset(23n),
    else_(),
    lget(13n),
    i32(2n),
    op(70n),
    if_(64n),
    lget(12n),
    xaR4wVld(0n),
    lget(12n),
    xaR4wVld(16n),
    xaR4wShuf([0n, 2n, 4n, 6n, 8n, 10n, 12n, 14n, 16n, 18n, 20n, 22n, 24n, 26n, 28n, 30n]),
    lset(23n),
    xaR4wAdd32(12n, 32n),
    else_(),
    lget(13n),
    i32(3n),
    op(70n),
    if_(64n),
    lget(12n),
    xaR4wVld(0n),
    lget(12n),
    xaR4wVld(16n),
    xaR4wShuf([0n, 3n, 6n, 9n, 12n, 15n, 18n, 21n, 24n, 27n, 30n, 0n, 0n, 0n, 0n, 0n]),
    lget(12n),
    xaR4wVld(32n),
    xaR4wShuf([0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 10n, 17n, 20n, 23n, 26n, 29n]),
    lset(23n),
    xaR4wAdd32(12n, 48n),
    else_(),
    lget(12n),
    xaR4wVld(0n),
    lget(12n),
    xaR4wVld(16n),
    xaR4wShuf([0n, 4n, 8n, 12n, 16n, 20n, 24n, 28n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]),
    lset(27n),
    lget(12n),
    xaR4wVld(32n),
    lget(12n),
    xaR4wVld(48n),
    xaR4wShuf([0n, 4n, 8n, 12n, 16n, 20n, 24n, 28n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]),
    lset(28n),
    lget(27n),
    lget(28n),
    xaR4wShuf([0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 16n, 17n, 18n, 19n, 20n, 21n, 22n, 23n]),
    lset(23n),
    xaR4wAdd32(12n, 64n),
    end(),
    end(),
    end(),
    end(),
    end(),
    end()
  );
}

/** Emit `acc_loc = i32x4.add(acc_loc, i32x4.mul(extend(src_loc), vc))` for one quarter of 16 bytes. */
// local
function xaR4wMaccQ(accLoc: unknown, srcLoc: unknown, extOp: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(accLoc),
    lget(srcLoc),
    xaObjWasmSimd(extOp),
    lget(24n),
    xaObjWasmSimd(181n),
    xaObjWasmSimd(174n),
    lset(accLoc)
  );
}

/** Emit `rt_r4_macc_u8_hw(dst, ptrs, spec, cnt16, mode) -> 0` with exact 32-bit SIMD128 accumulation at 16 B/iter. */
// local
function xaR4wMaccU8Rec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR4wWrap(0n, 5n),
    xaR4wWrap(1n, 6n),
    xaR4wWrap(2n, 7n),
    xaR4wWrap(3n, 8n),
    lget(6n),
    mem(40n, 2n, 0n),
    lset(14n),
    lget(6n),
    mem(40n, 2n, 8n),
    lset(15n),
    lget(6n),
    mem(40n, 2n, 16n),
    lset(16n),
    lget(6n),
    mem(40n, 2n, 24n),
    lset(17n),
    lget(7n),
    mem(40n, 2n, 0n),
    lset(9n),
    lget(7n),
    mem(40n, 2n, 80n),
    xaObjWasmSimd(17n),
    lset(18n),
    lget(7n),
    mem(40n, 2n, 88n),
    lset(10n),
    xaObjWasmLoop(64n),
    lget(18n),
    lset(19n),
    lget(18n),
    lset(20n),
    lget(18n),
    lset(21n),
    lget(18n),
    lset(22n),
    i32(0n),
    lset(11n),
    xaObjWasmLoop(64n),
    lget(11n),
    op(69n),
    if_(127n),
    lget(14n),
    else_(),
    lget(11n),
    i32(1n),
    op(70n),
    if_(127n),
    lget(15n),
    else_(),
    lget(11n),
    i32(2n),
    op(70n),
    if_(127n),
    lget(16n),
    else_(),
    lget(17n),
    end(),
    end(),
    end(),
    lset(12n),
    lget(7n),
    lget(11n),
    i32(3n),
    op(116n),
    op(106n),
    mem(40n, 2n, 48n),
    lset(13n),
    xaR4wMaccLoad(),
    lget(11n),
    op(69n),
    if_(64n),
    lget(12n),
    lset(14n),
    else_(),
    lget(11n),
    i32(1n),
    op(70n),
    if_(64n),
    lget(12n),
    lset(15n),
    else_(),
    lget(11n),
    i32(2n),
    op(70n),
    if_(64n),
    lget(12n),
    lset(16n),
    else_(),
    lget(12n),
    lset(17n),
    end(),
    end(),
    end(),
    lget(7n),
    lget(11n),
    i32(3n),
    op(116n),
    op(106n),
    mem(40n, 2n, 16n),
    xaObjWasmSimd(17n),
    lset(24n),
    lget(23n),
    xaObjWasmSimd(137n),
    lset(25n),
    lget(23n),
    xaObjWasmSimd(138n),
    lset(26n),
    xaR4wMaccQ(19n, 25n, 169n),
    xaR4wMaccQ(20n, 25n, 170n),
    xaR4wMaccQ(21n, 26n, 169n),
    xaR4wMaccQ(22n, 26n, 170n),
    lget(11n),
    i32(1n),
    op(106n),
    ltee(11n),
    lget(9n),
    op(72n),
    xaObjWasmBrIf(0n),
    end(),
    lget(5n),
    lget(19n),
    lget(10n),
    xaObjWasmSimd(172n),
    lget(20n),
    lget(10n),
    xaObjWasmSimd(172n),
    xaObjWasmSimd(133n),
    lget(21n),
    lget(10n),
    xaObjWasmSimd(172n),
    lget(22n),
    lget(10n),
    xaObjWasmSimd(172n),
    xaObjWasmSimd(133n),
    xaObjWasmSimd(102n),
    xaR4wVst(0n),
    xaR4wAdd32(5n, 16n),
    xaR4wLoopDec(8n, 16n),
    end(),
    i64(0n)
  );
  return [
    "rt_r4_macc_u8_hw",
    xaR4wRep(5n, 126n, null),
    [126n],
    xaR4wRep(13n, 127n, xaR4wRep(11n, 123n, null)),
    body
  ];
}

/** Finalize one 64-bit accumulator lane of `rt_r4_resample_h_hw` and store clamped i32 at `[dp + off]`. */
// local
function xaR4wRhStoreLane(vloc: unknown, lane: unknown, off: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(6n),
    lget(vloc),
    xaObjWasmSimdLane(29n, lane),
    lset(19n),
    lget(13n),
    if_(126n),
    lget(19n),
    i64(8n),
    op(134n),
    lget(17n),
    op(124n),
    lget(18n),
    op(128n),
    else_(),
    lget(19n),
    lget(17n),
    op(124n),
    lget(18n),
    op(135n),
    end(),
    ltee(19n),
    i64(-2147483648n),
    op(83n),
    if_(126n),
    i64(-2147483648n),
    else_(),
    lget(19n),
    i64(2147483647n),
    op(85n),
    if_(126n),
    i64(2147483647n),
    else_(),
    lget(19n),
    end(),
    end(),
    op(167n),
    mem(54n, 2n, off)
  );
}

/** Emit `rt_r4_resample_h_hw(dst16, src, tidx, tw, toff, params) -> 0` using exact 64-bit `i64x2.extmul` (ch == 4). */
// local
function xaR4wResampleHRec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR4wWrap(0n, 6n),
    xaR4wWrap(1n, 7n),
    xaR4wWrap(2n, 8n),
    xaR4wWrap(3n, 9n),
    xaR4wWrap(4n, 10n),
    xaR4wWrap(5n, 11n),
    lget(11n),
    mem(40n, 2n, 0n),
    lset(12n),
    lget(11n),
    mem(40n, 2n, 16n),
    lset(13n),
    lget(11n),
    mem(41n, 3n, 24n),
    lset(17n),
    lget(11n),
    mem(41n, 3n, 32n),
    lset(18n),
    i32(0n),
    lset(14n),
    xaObjWasmBlock(64n),
    xaObjWasmLoop(64n),
    lget(14n),
    lget(12n),
    op(78n),
    xaObjWasmBrIf(1n),
    lget(10n),
    lget(14n),
    i32(3n),
    op(116n),
    op(106n),
    mem(40n, 2n, 0n),
    lset(15n),
    lget(10n),
    lget(14n),
    i32(3n),
    op(116n),
    op(106n),
    mem(40n, 2n, 8n),
    lset(16n),
    xaR4wVzero(),
    lset(20n),
    xaR4wVzero(),
    lset(21n),
    xaObjWasmBlock(64n),
    xaObjWasmLoop(64n),
    lget(15n),
    lget(16n),
    op(78n),
    xaObjWasmBrIf(1n),
    lget(7n),
    lget(8n),
    lget(15n),
    i32(3n),
    op(116n),
    op(106n),
    mem(40n, 2n, 0n),
    i32(2n),
    op(116n),
    op(106n),
    xaR4wVmem(92n, 0n, 0n),
    xaObjWasmSimd(137n),
    xaObjWasmSimd(169n),
    lset(22n),
    lget(9n),
    lget(15n),
    i32(3n),
    op(116n),
    op(106n),
    mem(40n, 2n, 0n),
    xaObjWasmSimd(17n),
    lset(23n),
    lget(20n),
    lget(22n),
    lget(23n),
    xaObjWasmSimd(220n),
    xaObjWasmSimd(206n),
    lset(20n),
    lget(21n),
    lget(22n),
    lget(23n),
    xaObjWasmSimd(221n),
    xaObjWasmSimd(206n),
    lset(21n),
    xaR4wAdd32(15n, 1n),
    br(0n),
    end(),
    end(),
    xaR4wRhStoreLane(20n, 0n, 0n),
    xaR4wRhStoreLane(20n, 1n, 4n),
    xaR4wRhStoreLane(21n, 0n, 8n),
    xaR4wRhStoreLane(21n, 1n, 12n),
    xaR4wAdd32(6n, 16n),
    xaR4wAdd32(14n, 1n),
    br(0n),
    end(),
    end(),
    i64(0n)
  );
  return [
    "rt_r4_resample_h_hw",
    xaR4wRep(6n, 126n, null),
    [126n],
    xaR4wRep(11n, 127n, xaR4wRep(3n, 126n, xaR4wRep(4n, 123n, null))),
    body
  ];
}

/** Finalize one 64-bit accumulator lane of `rt_r4_resample_v16_hw` and store clamped u8 at `[dp + off]`. */
// local
function xaR4wRvStoreLane(vloc: unknown, lane: unknown, off: unknown, acc: unknown): unknown {
  return xaBeWasmAsm(
    acc,
    lget(6n),
    lget(vloc),
    xaObjWasmSimdLane(29n, lane),
    lget(19n),
    op(124n),
    lset(21n),
    lget(14n),
    if_(126n),
    lget(21n),
    i64(0n),
    op(87n),
    if_(126n),
    i64(0n),
    else_(),
    lget(21n),
    lget(20n),
    op(128n),
    end(),
    else_(),
    lget(21n),
    lget(20n),
    op(135n),
    end(),
    ltee(21n),
    i64(0n),
    op(83n),
    if_(126n),
    i64(0n),
    else_(),
    lget(21n),
    i64(255n),
    op(85n),
    if_(126n),
    i64(255n),
    else_(),
    lget(21n),
    end(),
    end(),
    op(167n),
    mem(58n, 0n, off)
  );
}

/** Emit `rt_r4_resample_v16_hw(dst, hbuf, hstr, tidx, tw, desc) -> 0` using exact 64-bit `i64x2.extmul` at 4 B/iter. */
// local
function xaR4wResampleV16Rec(): unknown {
  const body = xaBeWasmAsm(
    null,
    xaR4wWrap(0n, 6n),
    xaR4wWrap(1n, 7n),
    xaR4wWrap(2n, 8n),
    xaR4wWrap(3n, 9n),
    xaR4wWrap(4n, 10n),
    xaR4wWrap(5n, 11n),
    lget(11n),
    mem(40n, 2n, 8n),
    lset(12n),
    lget(11n),
    mem(40n, 2n, 16n),
    lset(18n),
    lget(11n),
    mem(40n, 2n, 24n),
    lset(17n),
    lget(11n),
    mem(40n, 2n, 32n),
    lset(13n),
    lget(11n),
    mem(40n, 2n, 40n),
    lset(14n),
    lget(11n),
    mem(41n, 3n, 48n),
    lset(19n),
    lget(11n),
    mem(41n, 3n, 56n),
    lset(20n),
    i32(0n),
    lset(15n),
    xaObjWasmBlock(64n),
    xaObjWasmLoop(64n),
    lget(15n),
    lget(12n),
    op(78n),
    xaObjWasmBrIf(1n),
    lget(18n),
    lset(16n),
    xaR4wVzero(),
    lset(22n),
    xaR4wVzero(),
    lset(23n),
    xaObjWasmBlock(64n),
    xaObjWasmLoop(64n),
    lget(16n),
    lget(17n),
    op(78n),
    xaObjWasmBrIf(1n),
    lget(7n),
    lget(9n),
    lget(16n),
    i32(3n),
    op(116n),
    op(106n),
    mem(40n, 2n, 0n),
    lget(13n),
    op(107n),
    lget(8n),
    op(108n),
    lget(15n),
    op(106n),
    i32(2n),
    op(116n),
    op(106n),
    xaR4wVld(0n),
    lset(24n),
    lget(10n),
    lget(16n),
    i32(3n),
    op(116n),
    op(106n),
    mem(40n, 2n, 0n),
    xaObjWasmSimd(17n),
    lset(25n),
    lget(22n),
    lget(24n),
    lget(25n),
    xaObjWasmSimd(220n),
    xaObjWasmSimd(206n),
    lset(22n),
    lget(23n),
    lget(24n),
    lget(25n),
    xaObjWasmSimd(221n),
    xaObjWasmSimd(206n),
    lset(23n),
    xaR4wAdd32(16n, 1n),
    br(0n),
    end(),
    end(),
    xaR4wRvStoreLane(22n, 0n, 0n),
    xaR4wRvStoreLane(22n, 1n, 1n),
    xaR4wRvStoreLane(23n, 0n, 2n),
    xaR4wRvStoreLane(23n, 1n, 3n),
    xaR4wAdd32(6n, 4n),
    xaR4wAdd32(15n, 4n),
    br(0n),
    end(),
    end(),
    i64(0n)
  );
  return [
    "rt_r4_resample_v16_hw",
    xaR4wRep(6n, 126n, null),
    [126n],
    xaR4wRep(13n, 127n, xaR4wRep(3n, 126n, xaR4wRep(4n, 123n, null))),
    body
  ];
}

/** Returns true when nm is a registered Wasm32 R4 or R5 media leaf routine name. */
// local
function xaBeWasmMediaLeafKnownP(nm: unknown): unknown {
  return (
    al_equal(nm, "rt_r4_byte_op_hw") ||
    (
      al_equal(nm, "rt_r4_swizzle4_hw") ||
      (
        al_equal(nm, "rt_r4_deinterleave_hw") ||
        (
          al_equal(nm, "rt_r4_interleave_hw") ||
          (
            al_equal(nm, "rt_r4_macc_u8_hw") ||
            (
              al_equal(nm, "rt_r4_resample_h_hw") ||
              (
                al_equal(nm, "rt_r4_resample_v16_hw") ||
                (
                  al_equal(nm, "rt_r5_png_unfilter_hw") ||
                  (
                    al_equal(nm, "rt_r5_vp8l_xform_hw") ||
                    (
                      al_equal(nm, "rt_r5_idct8x8_hw") ||
                      (al_equal(nm, "rt_r5_fdct8x8_hw") || al_equal(nm, "rt_r5_vp8_lpf_hw"))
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

/**
 * Dispatch Wasm32 SIMD128 R4/R5 media leaf routines and `rt_media_hw_probe`; fails closed on any unregistered
 * rt_r4_* / rt_r5_* leaf name even under --wasm-no-simd, and returns nil for known leaves when --wasm-no-simd is set.
 */
export function xaBeWasmMediaLeafRec(nm: unknown, ns: unknown): unknown {
  if (al_equal(nm, "rt_media_hw_probe")) {
    return [nm, [126n], [126n], null, xaObjWasmI64Const((al_truthy(ns) ? 0n : 1n), null)];
  } else if (al_equal(nm, "rt_w1x_fill64")) {
    return xaBeWasmFill64Rec(ns);
  } else if ((stringp(nm) &&
    (al_len(nm) >= 6n) &&
    (al_truthy(stringEqAt(nm, 0n, "rt_r4_")) || al_truthy(stringEqAt(nm, 0n, "rt_r5_"))) &&
    (!al_truthy(xaBeWasmMediaLeafKnownP(nm))))) {
    throw new Error(("xa-be-wasm-media-leaf-rec: unknown wasm media leaf " + nm));
  } else if (al_truthy(ns)) {
    return null;
  } else if (al_equal(nm, "rt_r4_byte_op_hw")) {
    return xaR4wByteOpRec();
  } else if (al_equal(nm, "rt_r4_swizzle4_hw")) {
    return xaR4wSwizzle4Rec();
  } else if (al_equal(nm, "rt_r4_deinterleave_hw")) {
    return xaR4wDeinterleaveRec();
  } else if (al_equal(nm, "rt_r4_interleave_hw")) {
    return xaR4wInterleaveRec();
  } else if (al_equal(nm, "rt_r4_macc_u8_hw")) {
    return xaR4wMaccU8Rec();
  } else if (al_equal(nm, "rt_r4_resample_h_hw")) {
    return xaR4wResampleHRec();
  } else if (al_equal(nm, "rt_r4_resample_v16_hw")) {
    return xaR4wResampleV16Rec();
  } else {
    return xaBeWasmR5MediaLeafRec(nm);
  }
}

/** AIR fixture (part A) with negative diamond/bounds/strbuf/veclen counterexamples that MUST NOT outline. */
// local
function xaBeWasmDietNegFixtureA(): unknown {
  return [
    sym("air-module"),
    sym("wasmdietnega"),
    [
      sym("func"),
      sym("neg_stricter_bounds"),
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [
        sym("block"),
        sym("entry"),
        [[sym("v"), sym("val")]],
        [sym("="), [sym("c1"), sym("val")], [sym("h.const"), [sym("i"), 1n]]],
        [sym("="), [sym("w"), sym("i64")], [sym("l.val.bits"), sym("v")]],
        [sym("="), [sym("tg"), sym("i64")], [sym("l.and"), sym("w"), [sym("i"), 7n]]],
        [sym("="), [sym("is5"), sym("b1")], [sym("l.eq"), sym("tg"), [sym("i"), 5n]]],
        [sym("br"), sym("is5"), sym("bsub"), sym("bc")]
      ],
      [
        sym("block"),
        sym("bsub"),
        null,
        [
          sym("="),
          [sym("h"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), -5n]]
        ],
        [sym("="), [sym("s"), sym("i64")], [sym("l.and"), sym("h"), [sym("i"), 248n]]],
        [sym("="), [sym("i104"), sym("b1")], [sym("l.eq"), sym("s"), [sym("i"), 104n]]],
        [sym("br"), sym("i104"), sym("bt"), sym("bc")]
      ],
      [
        sym("block"),
        sym("bt"),
        null,
        [
          sym("="),
          [sym("ln"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), 3n]]
        ],
        [sym("="), [sym("ok"), sym("b1")], [sym("l.ult"), [sym("i"), 2n], sym("ln")]],
        [sym("br"), sym("ok"), sym("bld"), sym("btr")]
      ],
      [
        sym("block"),
        sym("bld"),
        null,
        [
          sym("="),
          [sym("r"), sym("val")],
          [sym("l.load"), [sym("type"), sym("val")], sym("v"), [sym("i"), 19n]]
        ],
        [sym("jump"), sym("bj"), sym("r")]
      ],
      [sym("block"), sym("btr"), null, [sym("trap"), [sym("sym"), sym("bounds")]]],
      [
        sym("block"),
        sym("bc"),
        null,
        [
          sym("="),
          [sym("r2"), sym("val")],
          [sym("call.rt"), [sym("sym"), sym("rt_b_vec_ref")], sym("v"), sym("c1")]
        ],
        [sym("jump"), sym("bj"), sym("r2")]
      ],
      [sym("block"), sym("bj"), [[sym("res"), sym("val")]], [sym("ret"), sym("res")]]
    ],
    [
      sym("func"),
      sym("neg_k1_unrel"),
      [[sym("v"), sym("val")], [sym("p"), sym("b1")]],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [
        sym("block"),
        sym("entry"),
        [[sym("v"), sym("val")], [sym("p"), sym("b1")]],
        [sym("="), [sym("c1"), sym("val")], [sym("h.const"), [sym("i"), 1n]]],
        [sym("br"), sym("p"), sym("bld"), sym("bc")]
      ],
      [
        sym("block"),
        sym("bld"),
        null,
        [
          sym("="),
          [sym("r"), sym("val")],
          [sym("l.load"), [sym("type"), sym("val")], sym("v"), [sym("i"), 19n]]
        ],
        [sym("jump"), sym("bj"), sym("r")]
      ],
      [
        sym("block"),
        sym("bc"),
        null,
        [
          sym("="),
          [sym("r2"), sym("val")],
          [sym("call.rt"), [sym("sym"), sym("rt_b_vec_ref")], sym("v"), sym("c1")]
        ],
        [sym("jump"), sym("bj"), sym("r2")]
      ],
      [sym("block"), sym("bj"), [[sym("res"), sym("val")]], [sym("ret"), sym("res")]]
    ],
    [
      sym("func"),
      sym("neg_veclen_2arg"),
      [[sym("v"), sym("val")], [sym("ex"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), [sym("effects"), sym("read")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("v"), sym("val")], [sym("ex"), sym("i64")]],
        [
          sym("="),
          [sym("h"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), -5n]]
        ],
        [sym("="), [sym("s"), sym("i64")], [sym("l.and"), sym("h"), [sym("i"), 248n]]],
        [sym("="), [sym("i104"), sym("b1")], [sym("l.eq"), sym("s"), [sym("i"), 104n]]],
        [sym("br"), sym("i104"), sym("b104"), sym("braw")]
      ],
      [
        sym("block"),
        sym("b104"),
        null,
        [
          sym("="),
          [sym("d0"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), 3n]]
        ],
        [sym("="), [sym("d1"), sym("i64")], [sym("l.shl"), sym("d0"), [sym("i"), 3n]]],
        [sym("="), [sym("d2"), sym("val")], [sym("l.fix.word"), sym("d1")]],
        [sym("jump"), sym("bj"), sym("d2"), sym("ex")]
      ],
      [
        sym("block"),
        sym("braw"),
        null,
        [sym("="), [sym("e0"), sym("i64")], [sym("l.shr"), sym("h"), [sym("i"), 8n]]],
        [sym("="), [sym("e1"), sym("i64")], [sym("l.sub"), sym("e0"), [sym("i"), 8n]]],
        [sym("="), [sym("e2"), sym("val")], [sym("l.fix.word"), sym("e1")]],
        [sym("jump"), sym("bj"), sym("e2"), sym("ex")]
      ],
      [
        sym("block"),
        sym("bj"),
        [[sym("res"), sym("val")], [sym("y"), sym("i64")]],
        [sym("ret"), sym("res")]
      ]
    ],
    [
      sym("func"),
      sym("neg_sb_extra"),
      [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [
        sym("block"),
        sym("entry"),
        [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
        [
          sym("="),
          [sym("s0"), sym("i64")],
          [sym("l.tc.load"), [sym("type"), sym("i64")], [sym("sym"), sym("sandbox")]]
        ],
        [sym("="), [sym("c0"), sym("b1")], [sym("l.ne"), sym("s0"), [sym("i"), 2n]]],
        [sym("br"), sym("c0"), sym("bw"), sym("bc")]
      ],
      [
        sym("block"),
        sym("bw"),
        null,
        [sym("="), [sym("vw"), sym("i64")], [sym("l.val.bits"), sym("sb")]],
        [sym("="), [sym("ob"), sym("i64")], [sym("l.sub"), sym("vw"), [sym("i"), 5n]]],
        [
          sym("="),
          [sym("ow"), sym("i64")],
          [sym("call.rt"), [sym("sym"), sym("rt_w1d_vec_writable")], sym("ob")]
        ],
        [sym("="), [sym("cw"), sym("b1")], [sym("l.ne"), sym("ow"), [sym("i"), 0n]]],
        [sym("br"), sym("cw"), sym("bcap"), sym("bc")]
      ],
      [
        sym("block"),
        sym("bcap"),
        null,
        [
          sym("="),
          [sym("nr"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 3n]]
        ],
        [
          sym("="),
          [sym("cp"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 11n]]
        ],
        [sym("="), [sym("cc"), sym("b1")], [sym("l.ult"), sym("nr"), sym("cp")]],
        [sym("br"), sym("cc"), sym("bst"), sym("bc")]
      ],
      [
        sym("block"),
        sym("bst"),
        null,
        [sym("="), [sym("b8"), sym("i8")], [sym("l.trunc"), [sym("type"), sym("i8")], [sym("i"), 99n]]],
        [
          sym("l.storex"),
          [sym("type"), sym("i8")],
          sym("sb"),
          sym("nr"),
          [sym("i"), 1n],
          [sym("i"), 19n],
          sym("b8")
        ],
        [sym("="), [sym("n1"), sym("i64")], [sym("l.add"), sym("nr"), [sym("i"), 1n]]],
        [sym("l.store"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 3n], sym("n1")],
        [sym("jump"), sym("bj"), sym("sb")]
      ],
      [
        sym("block"),
        sym("bc"),
        null,
        [
          sym("="),
          [sym("r"), sym("val")],
          [sym("call.rt"), [sym("sym"), sym("rt_fbip_strbuf_push_byte")], sym("sb"), sym("x")]
        ],
        [sym("jump"), sym("bj"), sym("r")]
      ],
      [sym("block"), sym("bj"), [[sym("res"), sym("val")]], [sym("ret"), sym("res")]]
    ],
    [
      sym("func"),
      sym("neg_sb_nonpwf"),
      [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [
        sym("block"),
        sym("entry"),
        [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
        [
          sym("="),
          [sym("s0"), sym("i64")],
          [sym("l.tc.load"), [sym("type"), sym("i64")], [sym("sym"), sym("sandbox")]]
        ],
        [sym("="), [sym("c0"), sym("b1")], [sym("l.ne"), sym("s0"), [sym("i"), 2n]]],
        [sym("br"), sym("c0"), sym("bw"), sym("bc")]
      ],
      [
        sym("block"),
        sym("bw"),
        null,
        [sym("="), [sym("vw"), sym("i64")], [sym("l.val.bits"), sym("sb")]],
        [sym("="), [sym("ob"), sym("i64")], [sym("l.sub"), sym("vw"), [sym("i"), 5n]]],
        [
          sym("="),
          [sym("ow"), sym("i64")],
          [sym("call.rt"), [sym("sym"), sym("rt_w1d_vec_writable")], sym("ob")]
        ],
        [sym("="), [sym("cw"), sym("b1")], [sym("l.ne"), sym("ow"), [sym("i"), 0n]]],
        [sym("br"), sym("cw"), sym("bcap"), sym("bc")]
      ],
      [
        sym("block"),
        sym("bcap"),
        null,
        [
          sym("="),
          [sym("nr"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 3n]]
        ],
        [
          sym("="),
          [sym("cp"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 11n]]
        ],
        [sym("="), [sym("cc"), sym("b1")], [sym("l.ult"), sym("nr"), sym("cp")]],
        [sym("br"), sym("cc"), sym("bst"), sym("bc")]
      ],
      [
        sym("block"),
        sym("bst"),
        null,
        [sym("="), [sym("xw"), sym("i64")], [sym("l.val.bits"), sym("x")]],
        [sym("="), [sym("rv"), sym("i64")], [sym("l.sar"), sym("xw"), [sym("i"), 3n]]],
        [sym("="), [sym("b8"), sym("i8")], [sym("l.trunc"), [sym("type"), sym("i8")], sym("rv")]],
        [
          sym("l.storex"),
          [sym("type"), sym("i8")],
          sym("sb"),
          sym("nr"),
          [sym("i"), 1n],
          [sym("i"), 19n],
          sym("b8")
        ],
        [sym("="), [sym("n1"), sym("i64")], [sym("l.add"), sym("nr"), [sym("i"), 1n]]],
        [sym("l.store"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 3n], sym("n1")],
        [sym("jump"), sym("bj"), sym("sb"), [sym("i"), 42n]]
      ],
      [
        sym("block"),
        sym("bc"),
        null,
        [
          sym("="),
          [sym("r"), sym("val")],
          [sym("call.rt"), [sym("sym"), sym("rt_fbip_strbuf_push_byte")], sym("sb"), sym("x")]
        ],
        [sym("jump"), sym("bj"), sym("r"), [sym("i"), 0n]]
      ],
      [
        sym("block"),
        sym("bj"),
        [[sym("res"), sym("val")], [sym("liveflag"), sym("i64")]],
        [sym("ret"), sym("res")]
      ]
    ],
    [
      sym("func"),
      sym("neg_veclen_shared_braw"),
      [[sym("v"), sym("val")], [sym("p"), sym("b1")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), [sym("effects"), sym("read"), sym("div")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("v"), sym("val")], [sym("p"), sym("b1")]],
        [
          sym("="),
          [sym("h"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), -5n]]
        ],
        [sym("="), [sym("s"), sym("i64")], [sym("l.and"), sym("h"), [sym("i"), 248n]]],
        [sym("="), [sym("i104"), sym("b1")], [sym("l.eq"), sym("s"), [sym("i"), 104n]]],
        [sym("br"), sym("i104"), sym("b104"), sym("braw")]
      ],
      [
        sym("block"),
        sym("b104"),
        null,
        [
          sym("="),
          [sym("d0"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), 3n]]
        ],
        [sym("="), [sym("d1"), sym("i64")], [sym("l.shl"), sym("d0"), [sym("i"), 3n]]],
        [sym("="), [sym("d2"), sym("val")], [sym("l.fix.word"), sym("d1")]],
        [sym("jump"), sym("bj"), sym("d2")]
      ],
      [
        sym("block"),
        sym("braw"),
        null,
        [sym("="), [sym("e0"), sym("i64")], [sym("l.shr"), sym("h"), [sym("i"), 8n]]],
        [sym("="), [sym("e1"), sym("i64")], [sym("l.sub"), sym("e0"), [sym("i"), 8n]]],
        [sym("="), [sym("e2"), sym("val")], [sym("l.fix.word"), sym("e1")]],
        [sym("jump"), sym("bj"), sym("e2")]
      ],
      [
        sym("block"),
        sym("bj"),
        [[sym("res"), sym("val")]],
        [sym("br"), sym("p"), sym("bret"), sym("braw")]
      ],
      [sym("block"), sym("bret"), null, [sym("ret"), sym("res")]]
    ]
  ];
}

/** AIR fixture (part B) with negative match2/ADT/const-ret counterexamples and valid positive patterns. */
// local
function xaBeWasmDietNegFixtureB(): unknown {
  return [
    sym("air-module"),
    sym("wasmdietnegb"),
    [sym("data"), sym("str_rt"), sym("string"), "Runtime type error"],
    [sym("data"), sym("str_ma"), sym("string"), "corrupted ADT arity"],
    [sym("data"), sym("str_mf"), sym("string"), "Match failure"],
    [
      sym("func"),
      sym("neg_match2_esc"),
      [[sym("v"), sym("val")], [sym("vl"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [
        sym("block"),
        sym("entry"),
        [[sym("v"), sym("val")], [sym("vl"), sym("val")]],
        [sym("="), [sym("lb"), sym("i64")], [sym("l.val.bits"), sym("vl")]],
        [sym("="), [sym("c0"), sym("b1")], [sym("l.ge"), sym("lb"), [sym("i"), 8n]]],
        [sym("br"), sym("c0"), sym("brt"), sym("bmf")]
      ],
      [
        sym("block"),
        sym("brt"),
        null,
        [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_wasm_vref0")], sym("v")]],
        [sym("jump"), sym("bt"), sym("r")]
      ],
      [
        sym("block"),
        sym("bt"),
        [[sym("tp"), sym("val")]],
        [sym("="), [sym("eb"), sym("i64")], [sym("l.val.bits"), sym("tp")]],
        [sym("="), [sym("ce0"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 80n]]],
        [sym("br"), sym("ce0"), sym("ch0"), sym("cx1")]
      ],
      [
        sym("block"),
        sym("ch0"),
        null,
        [sym("="), [sym("ci0"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16n]]],
        [sym("br"), sym("ci0"), sym("a0"), sym("bma")]
      ],
      [
        sym("block"),
        sym("cx1"),
        null,
        [sym("="), [sym("xi1"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 88n]]],
        [sym("br"), sym("xi1"), sym("ch1"), sym("bmf")]
      ],
      [
        sym("block"),
        sym("ch1"),
        null,
        [sym("="), [sym("ci1"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16n]]],
        [sym("br"), sym("ci1"), sym("a1"), sym("bma")]
      ],
      [sym("block"), sym("a0"), null, [sym("ret"), sym("tp")]],
      [sym("block"), sym("a1"), null, [sym("ret"), sym("v")]],
      [
        sym("block"),
        sym("bma"),
        null,
        [sym("="), [sym("em"), sym("val")], [sym("h.const"), [sym("data"), sym("str_ma")]]],
        [sym("trap"), [sym("sym"), sym("user")], sym("em")]
      ],
      [
        sym("block"),
        sym("bmf"),
        null,
        [sym("="), [sym("ef"), sym("val")], [sym("h.const"), [sym("data"), sym("str_mf")]]],
        [sym("trap"), [sym("sym"), sym("user")], sym("ef")]
      ]
    ],
    [
      sym("func"),
      sym("neg_adt_inv"),
      [[sym("a"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [
        sym("block"),
        sym("entry"),
        [[sym("a"), sym("val")]],
        [sym("="), [sym("l0"), sym("i64")], [sym("l.val.bits"), sym("a")]],
        [sym("="), [sym("l1"), sym("i64")], [sym("l.and"), sym("l0"), [sym("i"), 7n]]],
        [sym("="), [sym("l2"), sym("b1")], [sym("l.eq"), sym("l1"), [sym("i"), 5n]]],
        [sym("br"), sym("l2"), sym("lb0"), sym("els1")]
      ],
      [
        sym("block"),
        sym("lb0"),
        null,
        [
          sym("="),
          [sym("l3"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("a"), [sym("i"), -5n]]
        ],
        [sym("="), [sym("l4"), sym("i64")], [sym("l.and"), sym("l3"), [sym("i"), 248n]]],
        [sym("="), [sym("l5"), sym("b1")], [sym("l.eq"), sym("l4"), [sym("i"), 104n]]],
        [sym("br"), sym("l5"), sym("and2"), sym("els1")]
      ],
      [
        sym("block"),
        sym("and2"),
        null,
        [
          sym("="),
          [sym("l8"), sym("i64")],
          [sym("l.load"), [sym("type"), sym("i64")], sym("a"), [sym("i"), 3n]]
        ],
        [sym("="), [sym("c8"), sym("b1")], [sym("l.ge"), sym("l8"), [sym("i"), 1n]]],
        [sym("br"), sym("c8"), sym("and4"), sym("els1")]
      ],
      [
        sym("block"),
        sym("and4"),
        null,
        [
          sym("="),
          [sym("v10"), sym("val")],
          [sym("l.load"), [sym("type"), sym("val")], sym("a"), [sym("i"), 11n]]
        ],
        [sym("="), [sym("l11"), sym("i64")], [sym("l.val.bits"), sym("v10")]],
        [sym("="), [sym("l12"), sym("i64")], [sym("l.and"), sym("l11"), [sym("i"), 7n]]],
        [sym("="), [sym("c11"), sym("b1")], [sym("l.eq"), sym("l12"), [sym("i"), 0n]]],
        [sym("br"), sym("c11"), sym("and6"), sym("lb3")]
      ],
      [
        sym("block"),
        sym("and6"),
        null,
        [sym("="), [sym("c14"), sym("b1")], [sym("l.ge"), sym("l11"), [sym("i"), 80n]]],
        [sym("br"), sym("c14"), sym("and7"), [sym("lb4"), sym("c11")]]
      ],
      [
        sym("block"),
        sym("and7"),
        null,
        [sym("="), [sym("c16"), sym("b1")], [sym("l.lt"), sym("l11"), [sym("i"), 96n]]],
        [sym("br"), sym("c16"), sym("ok"), [sym("lb4"), sym("c11")]]
      ],
      [
        sym("block"),
        sym("lb3"),
        null,
        [sym("="), [sym("l18"), sym("b1")], [sym("l.eq"), sym("l12"), [sym("i"), 6n]]],
        [sym("br"), sym("l18"), sym("and8"), sym("els1")]
      ],
      [
        sym("block"),
        sym("lb4"),
        [[sym("l19"), sym("b1")]],
        [sym("br"), sym("l19"), sym("and8"), sym("els1")]
      ],
      [
        sym("block"),
        sym("and8"),
        null,
        [sym("="), [sym("v19"), sym("val")], [sym("h.const"), [sym("i"), 10n]]],
        [sym("br"), sym("c11"), sym("lb5"), sym("lb6")]
      ],
      [
        sym("block"),
        sym("lb5"),
        null,
        [sym("="), [sym("l26"), sym("b1")], [sym("l.ge"), sym("l11"), [sym("i"), 80n]]],
        [sym("br"), sym("l26"), sym("and9"), sym("els1")]
      ],
      [
        sym("block"),
        sym("lb6"),
        null,
        [
          sym("="),
          [sym("l27"), sym("val")],
          [sym("call.rt"), [sym("sym"), sym("rt_b_ge")], sym("v10"), sym("v19")]
        ],
        [sym("="), [sym("l28"), sym("i64")], [sym("l.val.bits"), sym("l27")]],
        [sym("="), [sym("l29"), sym("b1")], [sym("l.ne"), sym("l28"), [sym("i"), 7n]]],
        [sym("br"), sym("l29"), sym("and9"), sym("els1")]
      ],
      [
        sym("block"),
        sym("and9"),
        null,
        [sym("="), [sym("v21"), sym("val")], [sym("h.const"), [sym("i"), 12n]]],
        [sym("="), [sym("l30"), sym("i64")], [sym("l.val.bits"), sym("v10")]],
        [sym("="), [sym("l31"), sym("i64")], [sym("l.and"), sym("l30"), [sym("i"), 7n]]],
        [sym("="), [sym("l32"), sym("b1")], [sym("l.eq"), sym("l31"), [sym("i"), 0n]]],
        [sym("br"), sym("l32"), sym("lb8"), sym("lb9")]
      ],
      [
        sym("block"),
        sym("lb8"),
        null,
        [sym("="), [sym("l33"), sym("b1")], [sym("l.lt"), sym("l30"), [sym("i"), 96n]]],
        [sym("br"), sym("l33"), sym("ok"), sym("els1")]
      ],
      [
        sym("block"),
        sym("lb9"),
        null,
        [
          sym("="),
          [sym("l34"), sym("val")],
          [sym("call.rt"), [sym("sym"), sym("rt_b_lt")], sym("v10"), sym("v21")]
        ],
        [sym("="), [sym("l35"), sym("i64")], [sym("l.val.bits"), sym("l34")]],
        [sym("="), [sym("l36"), sym("b1")], [sym("l.eq"), sym("l35"), [sym("i"), 7n]]],
        [sym("br"), sym("l36"), sym("ok"), sym("els1")]
      ],
      [sym("block"), sym("ok"), null, [sym("ret"), sym("a")]],
      [
        sym("block"),
        sym("els1"),
        null,
        [sym("="), [sym("er"), sym("val")], [sym("h.const"), [sym("data"), sym("str_rt")]]],
        [sym("trap"), [sym("sym"), sym("user")], sym("er")]
      ]
    ],
    [
      sym("func"),
      sym("neg_constret_coll"),
      [[sym("p"), sym("b1")]],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [sym("block"), sym("entry"), [[sym("p"), sym("b1")]], [sym("br"), sym("p"), sym("b0"), sym("b1")]],
      [
        sym("block"),
        sym("b0"),
        null,
        [sym("="), [sym("x0"), sym("val")], [sym("h.const"), [sym("sym"), sym("a,s:b")]]],
        [sym("="), [sym("x1"), sym("val")], [sym("h.const"), [sym("sym"), sym("c")]]],
        [
          sym("="),
          [sym("r0"), sym("val")],
          [sym("call.rt"), [sym("sym"), sym("rt_alloc_vec2_wasm")], sym("x0"), sym("x1")]
        ],
        [sym("ret"), sym("r0")]
      ],
      [
        sym("block"),
        sym("b1"),
        null,
        [sym("="), [sym("y0"), sym("val")], [sym("h.const"), [sym("sym"), sym("a")]]],
        [sym("="), [sym("y1"), sym("val")], [sym("h.const"), [sym("sym"), sym("b,s:c")]]],
        [
          sym("="),
          [sym("r1"), sym("val")],
          [sym("call.rt"), [sym("sym"), sym("rt_alloc_vec2_wasm")], sym("y0"), sym("y1")]
        ],
        [sym("ret"), sym("r1")]
      ]
    ],
    [
      sym("func"),
      sym("pos_constret_same"),
      [[sym("p"), sym("b1")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), [sym("effects")], [sym("caps")]],
      [sym("block"), sym("entry"), [[sym("p"), sym("b1")]], [sym("br"), sym("p"), sym("b0"), sym("b1")]],
      [
        sym("block"),
        sym("b0"),
        null,
        [sym("="), [sym("x0"), sym("val")], [sym("h.const"), [sym("i"), 7n]]],
        [sym("ret"), sym("x0")]
      ],
      [
        sym("block"),
        sym("b1"),
        null,
        [sym("="), [sym("x1"), sym("val")], [sym("h.const"), [sym("i"), 7n]]],
        [sym("ret"), sym("x1")]
      ]
    ],
    [
      sym("func"),
      sym("pos_match2_ok"),
      [[sym("v"), sym("val")], [sym("vl"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [
        sym("block"),
        sym("entry"),
        [[sym("v"), sym("val")], [sym("vl"), sym("val")]],
        [sym("="), [sym("lb"), sym("i64")], [sym("l.val.bits"), sym("vl")]],
        [sym("="), [sym("c0"), sym("b1")], [sym("l.ge"), sym("lb"), [sym("i"), 8n]]],
        [sym("br"), sym("c0"), sym("brt"), sym("bmf")]
      ],
      [
        sym("block"),
        sym("brt"),
        null,
        [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_wasm_vref0")], sym("v")]],
        [sym("jump"), sym("bt"), sym("r")]
      ],
      [
        sym("block"),
        sym("bt"),
        [[sym("tp"), sym("val")]],
        [sym("="), [sym("eb"), sym("i64")], [sym("l.val.bits"), sym("tp")]],
        [sym("="), [sym("ce0"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 80n]]],
        [sym("br"), sym("ce0"), sym("ch0"), sym("cx1")]
      ],
      [
        sym("block"),
        sym("ch0"),
        null,
        [sym("="), [sym("ci0"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16n]]],
        [sym("br"), sym("ci0"), sym("a0"), sym("bma")]
      ],
      [
        sym("block"),
        sym("cx1"),
        null,
        [sym("="), [sym("xi1"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 88n]]],
        [sym("br"), sym("xi1"), sym("ch1"), sym("bmf")]
      ],
      [
        sym("block"),
        sym("ch1"),
        null,
        [sym("="), [sym("ci1"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16n]]],
        [sym("br"), sym("ci1"), sym("a1"), sym("bma")]
      ],
      [sym("block"), sym("a0"), null, [sym("ret"), sym("v")]],
      [sym("block"), sym("a1"), null, [sym("ret"), sym("vl")]],
      [
        sym("block"),
        sym("bma"),
        null,
        [sym("="), [sym("em"), sym("val")], [sym("h.const"), [sym("data"), sym("str_ma")]]],
        [sym("trap"), [sym("sym"), sym("user")], sym("em")]
      ],
      [
        sym("block"),
        sym("bmf"),
        null,
        [sym("="), [sym("ef"), sym("val")], [sym("h.const"), [sym("data"), sym("str_mf")]]],
        [sym("trap"), [sym("sym"), sym("user")], sym("ef")]
      ]
    ],
    [
      sym("func"),
      sym("neg_match2_shared_ch0"),
      [[sym("v"), sym("val")], [sym("vl"), sym("val")], [sym("p"), sym("b1")]],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [
        sym("block"),
        sym("entry"),
        [[sym("v"), sym("val")], [sym("vl"), sym("val")], [sym("p"), sym("b1")]],
        [sym("="), [sym("lb"), sym("i64")], [sym("l.val.bits"), sym("vl")]],
        [sym("="), [sym("c0"), sym("b1")], [sym("l.ge"), sym("lb"), [sym("i"), 8n]]],
        [sym("br"), sym("c0"), sym("brt"), sym("bmf")]
      ],
      [
        sym("block"),
        sym("brt"),
        null,
        [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_wasm_vref0")], sym("v")]],
        [sym("jump"), sym("bt"), sym("r")]
      ],
      [
        sym("block"),
        sym("bt"),
        [[sym("tp"), sym("val")]],
        [sym("="), [sym("eb"), sym("i64")], [sym("l.val.bits"), sym("tp")]],
        [sym("="), [sym("ce0"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 80n]]],
        [sym("br"), sym("ce0"), sym("ch0"), sym("cx1")]
      ],
      [
        sym("block"),
        sym("ch0"),
        null,
        [sym("="), [sym("ci0"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16n]]],
        [sym("br"), sym("ci0"), sym("a0"), sym("bma")]
      ],
      [
        sym("block"),
        sym("cx1"),
        null,
        [sym("="), [sym("xi1"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 88n]]],
        [sym("br"), sym("xi1"), sym("ch1"), sym("bmf")]
      ],
      [
        sym("block"),
        sym("ch1"),
        null,
        [sym("="), [sym("ci1"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16n]]],
        [sym("br"), sym("ci1"), sym("a1"), sym("bma")]
      ],
      [sym("block"), sym("a0"), null, [sym("br"), sym("p"), sym("a1"), sym("ch0")]],
      [sym("block"), sym("a1"), null, [sym("ret"), sym("vl")]],
      [
        sym("block"),
        sym("bma"),
        null,
        [sym("="), [sym("em"), sym("val")], [sym("h.const"), [sym("data"), sym("str_ma")]]],
        [sym("trap"), [sym("sym"), sym("user")], sym("em")]
      ],
      [
        sym("block"),
        sym("bmf"),
        null,
        [sym("="), [sym("ef"), sym("val")], [sym("h.const"), [sym("data"), sym("str_mf")]]],
        [sym("trap"), [sym("sym"), sym("user")], sym("ef")]
      ]
    ],
    [
      sym("func"),
      sym("pos_match2_coll"),
      [
        [sym("v"), sym("val")],
        [sym("vl"), sym("val")],
        [sym("__wm2a_0"), sym("val")],
        [sym("__wm2f_0"), sym("val")],
        [sym("__wm2r_0"), sym("val")],
        [sym("__wm2c_0"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("attrs"),
        [
          sym("effects"),
          sym("read"),
          sym("write"),
          sym("alloc"),
          sym("move"),
          sym("hp"),
          sym("trap"),
          sym("div"),
          sym("noreturn")
        ],
        [sym("caps")]
      ],
      [
        sym("block"),
        sym("entry"),
        [
          [sym("v"), sym("val")],
          [sym("vl"), sym("val")],
          [sym("__wm2a_0"), sym("val")],
          [sym("__wm2f_0"), sym("val")],
          [sym("__wm2r_0"), sym("val")],
          [sym("__wm2c_0"), sym("val")]
        ],
        [sym("="), [sym("lb"), sym("i64")], [sym("l.val.bits"), sym("vl")]],
        [sym("="), [sym("c0"), sym("b1")], [sym("l.ge"), sym("lb"), [sym("i"), 8n]]],
        [sym("br"), sym("c0"), sym("brt"), sym("bmf")]
      ],
      [
        sym("block"),
        sym("brt"),
        null,
        [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_wasm_vref0")], sym("v")]],
        [sym("jump"), sym("bt"), sym("r")]
      ],
      [
        sym("block"),
        sym("bt"),
        [[sym("tp"), sym("val")]],
        [sym("="), [sym("eb"), sym("i64")], [sym("l.val.bits"), sym("tp")]],
        [sym("="), [sym("ce0"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 80n]]],
        [sym("br"), sym("ce0"), sym("ch0"), sym("cx1")]
      ],
      [
        sym("block"),
        sym("ch0"),
        null,
        [sym("="), [sym("ci0"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16n]]],
        [sym("br"), sym("ci0"), sym("a0"), sym("bma")]
      ],
      [
        sym("block"),
        sym("cx1"),
        null,
        [sym("="), [sym("xi1"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 88n]]],
        [sym("br"), sym("xi1"), sym("ch1"), sym("bmf")]
      ],
      [
        sym("block"),
        sym("ch1"),
        null,
        [sym("="), [sym("ci1"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16n]]],
        [sym("br"), sym("ci1"), sym("a1"), sym("bma")]
      ],
      [sym("block"), sym("a0"), null, [sym("ret"), sym("__wm2a_0")]],
      [sym("block"), sym("a1"), null, [sym("ret"), sym("__wm2r_0")]],
      [
        sym("block"),
        sym("bma"),
        null,
        [sym("="), [sym("em"), sym("val")], [sym("h.const"), [sym("data"), sym("str_ma")]]],
        [sym("trap"), [sym("sym"), sym("user")], sym("em")]
      ],
      [
        sym("block"),
        sym("bmf"),
        null,
        [sym("="), [sym("ef"), sym("val")], [sym("h.const"), [sym("data"), sym("str_mf")]]],
        [sym("trap"), [sym("sym"), sym("user")], sym("ef")]
      ]
    ]
  ];
}

/** Return true iff AIR function `fn` contains a `call.rt` to `callee`. */
// local
function xaBeWasmDietFnCallsP(fn: unknown, callee: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blks);
  return xaBeWasmDietBlksCallP(blks, 0n, nb, callee);
}

/** Scan `blks[bi..nb-1]` for a `call.rt` to `callee`. */
// local
function xaBeWasmDietBlksCallP(blks: unknown, bi: unknown, nb: unknown, callee: unknown): unknown {
  if ((bi >= nb)) {
    return null;
  } else {
    const is = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    const ni = xaAirVNinsts(is);
    if (al_truthy(xaBeWasmDietInstsCallP(is, 0n, ni, callee))) {
      return true;
    } else {
      return xaBeWasmDietBlksCallP(blks, al_wrap((bi + 1n)), nb, callee);
    }
  }
}

/** Scan `insts[i..ni-1]` for a `call.rt` to `callee`. */
// local
function xaBeWasmDietInstsCallP(insts: unknown, i: unknown, ni: unknown, callee: unknown): unknown {
  if ((i >= ni)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const a = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "call.rt") &&
      pairp(a) &&
      al_eq(xaAirVOpTag(head(a)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(head(a))), callee))) {
      return true;
    } else {
      return xaBeWasmDietInstsCallP(insts, al_wrap((i + 1n)), ni, callee);
    }
  }
}

/** Normalize internal `"user_str"` traps back to `"user"` across `blks[bi..nb-1]` for post-diet AIR verification. */
// local
function xaBeWasmDietNormUstrBlks(blks: unknown, bi: unknown, nb: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const tm = xaAirBlkTerm(b);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "trap")) ? xaAirTermArgs(tm) : null);
    const ntm = (
      ((xaListLen(ta) === 2n) && al_equal(al_str(xaAirVOpArg1(head(ta))), "user_str"))
        ? xaAirMkTerm("trap", [[sym("imm-sym"), "user"], nth(1n, ta)], xaAirTermSrc(tm), xaAirTermAttrs(tm))
        : tm
    );
    return xaBeWasmDietNormUstrBlks(blks, al_wrap((bi + 1n)), nb, cons(
      xaAirMkBlk(
        xaAirBlkId(b),
        xaAirBlkName(b),
        xaAirBlkParams(b),
        xaAirBlkInsts(b),
        ntm,
        xaAirBlkAttrs(b)
      ),
      acc
    ));
  }
}

/** Normalize `"user_str"` traps across all functions in `fns` for post-diet AIR verification. */
// local
function xaBeWasmDietNormUstrFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const bs = xaAirFnBlocks(fn);
    return xaBeWasmDietNormUstrFns(tail(fns), cons(
      xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaBeWasmDietNormUstrBlks(bs, 0n, xaAirVNblks(bs), null),
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        xaAirFnAttrs(fn)
      ),
      acc
    ));
  }
}

/** Verify post-diet AIR module `m` with `xa-air-verify-mod-opts` after normalizing internal `user_str` traps. */
// local
function xaBeWasmDietVerifyPost(m: unknown): unknown {
  const m1 = xaAirMkMod(
    xaAirModName(m),
    xaAirModData(m),
    xaBeWasmDietNormUstrFns(xaAirModFuncs(m), null),
    xaAirModAttrs(m)
  );
  const chk = xaAirVerifyModOpts(m1, true);
  if (al_truthy(head(chk))) {
    return true;
  } else {
    throw new Error(("post-diet AIR verify failed: " + xaAirDrvJoinErrs(nth(1n, chk), "")));
  }
}

/**
 * CLI self-test (`alien-compiler --call xa-be-wasm-diet-neg-selftest-cli`) verifying all negative diamond/guard/dedup
 * counterexamples stay un-rewritten and positive rewrites pass `xa-air-verify-mod-opts` post-diet.
 */
/** @caps (!io !try) */
export function xaBeWasmDietNegSelftestCli(): unknown {
  const pa = xaAirParseMod(xaBeWasmDietNegFixtureA());
  const ma = (al_truthy(xaAirErrP(pa)) ? (() => { throw new Error(tail(pa)); })() : tail(pa));
  const ca = xaAirVerifyModOpts(ma, true);
  const _a0 = (al_truthy(head(ca)) ? true : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, ca), "")); })());
  const pb = xaAirParseMod(xaBeWasmDietNegFixtureB());
  const mb0 = (al_truthy(xaAirErrP(pb)) ? (() => { throw new Error(tail(pb)); })() : tail(pb));
  const cb = xaAirVerifyModOpts(mb0, true);
  const _b0 = (al_truthy(head(cb)) ? true : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, cb), "")); })());
  const dmb = xaAirBuildDataMapLoop(xaAirModData(mb0), new Map());
  const mb = xaBeWasmSpecPrintMod(mb0, dmb);
  const tdCmp = [null, null, null, null, null, null, null, null, mapPut(new Map(), "compact", true)];
  const tdDbg = [
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    mapPut(mapPut(new Map(), "compact", true), "dbg", true)
  ];
  const oa = xaBeWasmSpecF64Mod(ma, null, tdCmp);
  const ob = xaBeWasmSpecF64Mod(mb, null, tdCmp);
  const obd = xaBeWasmSpecF64Mod(mb, null, tdDbg);
  const _v1 = xaBeWasmDietVerifyPost(oa);
  const _v2 = xaBeWasmDietVerifyPost(ob);
  const _v3 = xaBeWasmDietVerifyPost(obd);
  const fa = xaAirModFuncs(oa);
  const fb = xaAirModFuncs(ob);
  const fbd = xaAirModFuncs(obd);
  const ok = (
    (!(al_truthy(xaBeWasmDietFnCallsP(nth(0n, fa), "rt_wasm_vref1"))))
      ? (
        (!(al_truthy(xaBeWasmDietFnCallsP(nth(1n, fa), "rt_wasm_vref1"))))
          ? (
            (!(al_truthy(xaBeWasmDietFnCallsP(nth(2n, fa), "rt_b_vec_len"))))
              ? (
                (xaAirVNblks(xaAirFnBlocks(nth(3n, fa))) === 6n)
                  ? (
                    (xaAirVNblks(xaAirFnBlocks(nth(4n, fa))) === 6n)
                      ? (
                        (!(al_truthy(xaBeWasmDietFnCallsP(nth(5n, fa), "rt_b_vec_len"))))
                          ? (
                            (!(al_truthy(xaBeWasmDietFnCallsP(nth(0n, fb), "rt_wasm_match_adt2"))))
                              ? (
                                (!(al_truthy(xaBeWasmDietFnCallsP(nth(1n, fb), "rt_wasm_chk_adt"))))
                                  ? (
                                    (xaAirVNblks(xaAirFnBlocks(nth(2n, fb))) === 3n)
                                      ? (
                                        (xaAirVNblks(xaAirFnBlocks(nth(3n, fb))) === 2n)
                                          ? (
                                            (xaAirVNblks(xaAirFnBlocks(nth(3n, fbd))) === 3n)
                                              ? (
                                                al_truthy(xaBeWasmDietFnCallsP(nth(4n, fb), "rt_wasm_match_adt2"))
                                                  ? (
                                                    (!(al_truthy(xaBeWasmDietFnCallsP(nth(5n, fb), "rt_wasm_match_adt2"))))
                                                      ? xaBeWasmDietFnCallsP(nth(6n, fb), "rt_wasm_match_adt2")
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
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  if (al_truthy(ok)) {
    print("[PASS] wasm compact diet negative/positive + post-diet AIR verify self-test");
    return 0n;
  } else {
    throw new Error("wasm compact diet negative/positive assertion failed");
  }
}

/** Verify a 0-param non-handler 1-inst compare-and-branch block `(= (c b1) (op (var lhs) (imm-i imm))) ; (br c ok err)`. */
// local
function xaBeWasmGdAdtCmpBrP(blk: unknown, op: unknown, lhs: unknown, imm: unknown, ok: unknown, err: unknown, uc: unknown): unknown {
  if (((blk === null) ||
    pairp(xaAirBlkParams(blk)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
    (!(xaAirVNinsts(xaAirBlkInsts(blk)) === 1n)))) {
    return null;
  } else {
    const i0 = xaAirVInstAt(xaAirBlkInsts(blk), 0n);
    const c = xaBeWasmGdDst(i0);
    const a0 = xaAirInstArgs(i0);
    const tm = xaAirBlkTerm(blk);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    return (
      al_truthy(c)
        ? (
          al_equal((uc.get(c) ?? null), 1n) &&
          (
            al_equal(al_str(xaAirInstOp(i0)), op) &&
            (
              al_bool((xaListLen(a0) === 2n)) &&
              (
                al_eq(xaAirVOpTag(nth(0n, a0)), sym("var")) &&
                (
                  al_equal(xaAirVOpArg1(nth(0n, a0)), lhs) &&
                  (
                    al_eq(xaAirVOpTag(nth(1n, a0)), sym("imm-i")) &&
                    (
                      al_equal(xaAirVOpArg1(nth(1n, a0)), imm) &&
                      (
                        al_bool((xaListLen(ta) === 3n)) &&
                        (
                          al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
                          (
                            al_equal(xaAirVOpArg1(nth(0n, ta)), c) &&
                            (
                              al_equal(nth(1n, nth(1n, ta)), ok) &&
                              (
                                al_bool((nth(2n, nth(1n, ta)) === null)) &&
                                (al_equal(nth(1n, nth(2n, ta)), err) && al_bool((nth(2n, nth(2n, ta)) === null)))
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
        : null
    );
  }
}

/** Return dst name when `ins` is a single-use `(= (d val) (h.const (i k)))`, else nil. */
// local
function xaBeWasmGdHconstI(ins: unknown, k: unknown, uc: unknown): unknown {
  const hd = xaBeWasmGdDst(ins);
  const ha = xaAirInstArgs(ins);
  if ((al_truthy(hd) &&
    al_equal((uc.get(hd) ?? null), 1n) &&
    al_equal(al_str(xaAirInstOp(ins)), "h.const") &&
    (xaListLen(ha) === 1n) &&
    al_eq(xaAirVOpTag(head(ha)), sym("imm-i")) &&
    al_equal(xaAirVOpArg1(head(ha)), k))) {
    return hd;
  } else {
    return null;
  }
}

/** Verify a 0-param non-handler BigInt compare block (`[h.const k-imm]; call.rt rnm a0 a1; l.val.bits; l.ne 7; br ok err`). */
// local
function xaBeWasmGdAdtRtBrP(blk: unknown, rnm: unknown, a0: unknown, a1: unknown, kImm: unknown, ok: unknown, err: unknown, uc: unknown): unknown {
  const is = ((blk === null) ? null : xaAirBlkInsts(blk));
  const ni = ((is === null) ? 0n : xaAirVNinsts(is));
  const off = ((a1 === null) ? 1n : 0n);
  if (((blk === null) ||
    pairp(xaAirBlkParams(blk)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
    (!(ni === al_wrap((3n + off)))))) {
    return null;
  } else {
    const kv = ((off === 0n) ? a1 : xaBeWasmGdHconstI(xaAirVInstAt(is, 0n), kImm, uc));
    const i0 = xaAirVInstAt(is, off);
    const i1 = xaAirVInstAt(is, al_wrap((off + 1n)));
    const i2 = xaAirVInstAt(is, al_wrap((off + 2n)));
    const r = xaBeWasmGdDst(i0);
    const w = xaBeWasmGdDst(i1);
    const c = xaBeWasmGdDst(i2);
    const g0 = xaAirInstArgs(i0);
    const g1 = xaAirInstArgs(i1);
    const g2 = xaAirInstArgs(i2);
    const tm = xaAirBlkTerm(blk);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    return (
      al_truthy(kv)
        ? (
          al_truthy(r)
            ? (
              al_truthy(w)
                ? (
                  al_truthy(c)
                    ? (
                      al_equal((uc.get(r) ?? null), 1n) &&
                      (
                        al_equal((uc.get(w) ?? null), 1n) &&
                        (
                          al_equal((uc.get(c) ?? null), 1n) &&
                          (
                            al_equal(al_str(xaAirInstOp(i0)), "call.rt") &&
                            (
                              al_bool((xaListLen(g0) === 3n)) &&
                              (
                                al_eq(xaAirVOpTag(nth(0n, g0)), sym("imm-sym")) &&
                                (
                                  al_equal(al_str(xaAirVOpArg1(nth(0n, g0))), rnm) &&
                                  (
                                    al_eq(xaAirVOpTag(nth(1n, g0)), sym("var")) &&
                                    (
                                      al_equal(xaAirVOpArg1(nth(1n, g0)), a0) &&
                                      (
                                        al_eq(xaAirVOpTag(nth(2n, g0)), sym("var")) &&
                                        (
                                          al_equal(xaAirVOpArg1(nth(2n, g0)), kv) &&
                                          (
                                            al_equal(al_str(xaAirInstOp(i1)), "l.val.bits") &&
                                            (
                                              al_bool((xaListLen(g1) === 1n)) &&
                                              (
                                                al_eq(xaAirVOpTag(head(g1)), sym("var")) &&
                                                (
                                                  al_equal(xaAirVOpArg1(head(g1)), r) &&
                                                  (
                                                    al_equal(al_str(xaAirInstOp(i2)), "l.ne") &&
                                                    (
                                                      al_bool((xaListLen(g2) === 2n)) &&
                                                      (
                                                        al_eq(xaAirVOpTag(nth(0n, g2)), sym("var")) &&
                                                        (
                                                          al_equal(xaAirVOpArg1(nth(0n, g2)), w) &&
                                                          (
                                                            al_eq(xaAirVOpTag(nth(1n, g2)), sym("imm-i")) &&
                                                            (
                                                              al_equal(xaAirVOpArg1(nth(1n, g2)), 7n) &&
                                                              (
                                                                al_bool((xaListLen(ta) === 3n)) &&
                                                                (
                                                                  al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
                                                                  (
                                                                    al_equal(xaAirVOpArg1(nth(0n, ta)), c) &&
                                                                    (
                                                                      al_equal(nth(1n, nth(1n, ta)), ok) &&
                                                                      (
                                                                        al_bool((nth(2n, nth(1n, ta)) === null)) &&
                                                                        (al_equal(nth(1n, nth(2n, ta)), err) && al_bool((nth(2n, nth(2n, ta)) === null)))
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

/** Verify upper-bound tail `b14 -> {b15, blt} -> {ok, err}` of the ADT slow BigInt range check (sunk or unsunk `h.const`). */
// local
function xaBeWasmGdAdtHiOkP(b14: unknown, tv: unknown, hi_w: unknown, ok: unknown, err: unknown, bmap: unknown, uc: unknown): unknown {
  const ni = ((b14 === null) ? -1n : xaAirVNinsts(xaAirBlkInsts(b14)));
  if (((b14 === null) ||
    pairp(xaAirBlkParams(b14)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b14), "handler")) ||
    ((!(ni === 4n)) && (!(ni === 3n))))) {
    return null;
  } else {
    const is = xaAirBlkInsts(b14);
    const off = ((ni === 4n) ? 1n : 0n);
    const hiK = (hi_w >> 3n);
    const v21 = ((off === 0n) ? null : xaBeWasmGdHconstI(xaAirVInstAt(is, 0n), hiK, uc));
    const n1 = xaAirVInstAt(is, off);
    const n2 = xaAirVInstAt(is, al_wrap((off + 1n)));
    const n3 = xaAirVInstAt(is, al_wrap((off + 2n)));
    const w14 = xaBeWasmGdDst(n1);
    const t14 = xaBeWasmGdDst(n2);
    const c14 = xaBeWasmGdDst(n3);
    const a1 = xaAirInstArgs(n1);
    const a2 = xaAirInstArgs(n2);
    const a3 = xaAirInstArgs(n3);
    const tm = xaAirBlkTerm(b14);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    return (
      al_truthy(((off === 0n) ? true : v21))
        ? (
          al_truthy(w14)
            ? (
              al_truthy(t14)
                ? (
                  al_truthy(c14)
                    ? (
                      al_equal((uc.get(w14) ?? null), 2n)
                        ? (
                          al_equal((uc.get(t14) ?? null), 1n)
                            ? (
                              al_equal((uc.get(c14) ?? null), 1n)
                                ? (
                                  al_equal(al_str(xaAirInstOp(n1)), "l.val.bits")
                                    ? (
                                      (xaListLen(a1) === 1n)
                                        ? (
                                          al_eq(xaAirVOpTag(head(a1)), sym("var"))
                                            ? (
                                              al_equal(xaAirVOpArg1(head(a1)), tv)
                                                ? (
                                                  al_equal(al_str(xaAirInstOp(n2)), "l.and")
                                                    ? (
                                                      (xaListLen(a2) === 2n)
                                                        ? (
                                                          al_eq(xaAirVOpTag(nth(0n, a2)), sym("var"))
                                                            ? (
                                                              al_equal(xaAirVOpArg1(nth(0n, a2)), w14)
                                                                ? (
                                                                  al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i"))
                                                                    ? (
                                                                      al_equal(xaAirVOpArg1(nth(1n, a2)), 7n)
                                                                        ? (
                                                                          al_equal(al_str(xaAirInstOp(n3)), "l.eq")
                                                                            ? (
                                                                              (xaListLen(a3) === 2n)
                                                                                ? (
                                                                                  al_eq(xaAirVOpTag(nth(0n, a3)), sym("var"))
                                                                                    ? (
                                                                                      al_equal(xaAirVOpArg1(nth(0n, a3)), t14)
                                                                                        ? (
                                                                                          al_eq(xaAirVOpTag(nth(1n, a3)), sym("imm-i"))
                                                                                            ? (
                                                                                              al_equal(xaAirVOpArg1(nth(1n, a3)), 0n)
                                                                                                ? (
                                                                                                  (xaListLen(ta) === 3n)
                                                                                                    ? (
                                                                                                      al_eq(xaAirVOpTag(nth(0n, ta)), sym("var"))
                                                                                                        ? (
                                                                                                          al_equal(xaAirVOpArg1(nth(0n, ta)), c14)
                                                                                                            ? (
                                                                                                              (nth(2n, nth(1n, ta)) === null)
                                                                                                                ? (
                                                                                                                  (nth(2n, nth(2n, ta)) === null)
                                                                                                                    ? (
                                                                                                                      al_truthy(xaBeWasmGdAdtCmpBrP((bmap.get(nth(1n, nth(1n, ta))) ?? null), "l.lt", w14, hi_w, ok, err, uc))
                                                                                                                        ? xaBeWasmGdAdtRtBrP((bmap.get(nth(1n, nth(2n, ta))) ?? null), "rt_b_lt", tv, v21, hiK, ok, err, uc)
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

/** Verify `b_a13 -> {b12, bge} -> b14 -> {b15, blt}` tail of ADT slow BigInt range check (sunk or unsunk `h.const`). */
// local
function xaBeWasmGdAdtA13OkP(b_a13: unknown, cseCt: unknown, tv: unknown, tb: unknown, ta: unknown, ct0: unknown, lo_w: unknown, hi_w: unknown, ok: unknown, err: unknown, bmap: unknown, uc: unknown): unknown {
  const ni = ((b_a13 === null) ? -1n : xaAirVNinsts(xaAirBlkInsts(b_a13)));
  const base = (al_truthy(cseCt) ? 0n : 1n);
  const sunk = al_bool((ni === base));
  if (((b_a13 === null) ||
    pairp(xaAirBlkParams(b_a13)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b_a13), "handler")) ||
    ((!al_truthy(sunk)) && (!(ni === al_wrap((base + 1n))))))) {
    return null;
  } else {
    const is = xaAirBlkInsts(b_a13);
    const loK = (lo_w >> 3n);
    const v19 = (al_truthy(sunk) ? null : xaBeWasmGdHconstI(xaAirVInstAt(is, 0n), loK, uc));
    const tm3 = xaAirBlkTerm(b_a13);
    const t3a = (((!(tm3 === null)) && al_equal(al_str(xaAirTermOp(tm3)), "br")) ? xaAirTermArgs(tm3) : null);
    const bcOk = (
      al_truthy(cseCt)
        ? (
          al_bool((xaListLen(t3a) === 3n)) &&
          (al_eq(xaAirVOpTag(nth(0n, t3a)), sym("var")) && al_equal(xaAirVOpArg1(nth(0n, t3a)), ct0))
        )
        : (() => {
          const k1 = xaAirVInstAt(is, (al_truthy(sunk) ? 0n : 1n));
          const ck = xaBeWasmGdDst(k1);
          const ka1 = xaAirInstArgs(k1);
          return (
            al_truthy(ck)
              ? (
                al_equal((uc.get(ck) ?? null), 1n) &&
                (
                  al_equal(al_str(xaAirInstOp(k1)), "l.eq") &&
                  (
                    al_bool((xaListLen(ka1) === 2n)) &&
                    (
                      al_eq(xaAirVOpTag(nth(0n, ka1)), sym("var")) &&
                      (
                        al_equal(xaAirVOpArg1(nth(0n, ka1)), ta) &&
                        (
                          al_eq(xaAirVOpTag(nth(1n, ka1)), sym("imm-i")) &&
                          (
                            al_equal(xaAirVOpArg1(nth(1n, ka1)), 0n) &&
                            (
                              al_bool((xaListLen(t3a) === 3n)) &&
                              (al_eq(xaAirVOpTag(nth(0n, t3a)), sym("var")) && al_equal(xaAirVOpArg1(nth(0n, t3a)), ck))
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
        })()
    );
    if ((al_truthy(bcOk) &&
      (al_truthy(sunk) || al_truthy(v19)) &&
      (nth(2n, nth(1n, t3a)) === null) &&
      (nth(2n, nth(2n, t3a)) === null))) {
      const b12 = (bmap.get(nth(1n, nth(1n, t3a))) ?? null);
      const bge = (bmap.get(nth(1n, nth(2n, t3a))) ?? null);
      const t12 = (
        ((!(b12 === null)) &&
          (!(xaAirBlkTerm(b12) === null)) &&
          al_equal(al_str(xaAirTermOp(xaAirBlkTerm(b12))), "br"))
          ? xaAirTermArgs(xaAirBlkTerm(b12))
          : null
      );
      const b14Nm = ((xaListLen(t12) === 3n) ? nth(1n, nth(1n, t12)) : null);
      return (
        (!(b14Nm === null))
          ? (
            al_truthy(xaBeWasmGdAdtCmpBrP(b12, "l.ge", tb, lo_w, b14Nm, err, uc))
              ? (
                al_truthy(xaBeWasmGdAdtRtBrP(bge, "rt_b_ge", tv, v19, loK, b14Nm, err, uc))
                  ? xaBeWasmGdAdtHiOkP((bmap.get(b14Nm) ?? null), tv, hi_w, ok, err, bmap, uc)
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
}

/**
 * Verify every block, operand, truth conversion, and use-count in the ADT slow BigInt range check
 * (`b_big -> [b_j ->] b_a13 -> {b12, bge} -> b14 -> {b15, blt}`) across both CSE'd `ct0` and block-local `b1` shapes.
 */
export function xaBeWasmGdAdtSlowOkP(b_big: unknown, b_j: unknown, bj_nm: unknown, tv: unknown, tb: unknown, ta: unknown, ct0: unknown, lo_w: unknown, hi_w: unknown, ok: unknown, err: unknown, bmap: unknown, uc: unknown): unknown {
  if (((b_big === null) ||
    (b_j === null) ||
    pairp(xaAirBlkParams(b_big)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b_big), "handler")) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b_j), "handler")) ||
    (!(xaAirVNinsts(xaAirBlkInsts(b_big)) === 1n)))) {
    return null;
  } else {
    const cseCt = al_equal((uc.get(ct0) ?? null), 4n);
    const j0 = xaAirVInstAt(xaAirBlkInsts(b_big), 0n);
    const j0d = xaBeWasmGdDst(j0);
    const ja0 = xaAirInstArgs(j0);
    const tm1 = xaAirBlkTerm(b_big);
    const tm1Op = ((tm1 === null) ? "" : al_str(xaAirTermOp(tm1)));
    const t1a = ((tm1 === null) ? null : xaAirTermArgs(tm1));
    const tm2 = xaAirBlkTerm(b_j);
    const t2a = (((!(tm2 === null)) && al_equal(al_str(xaAirTermOp(tm2)), "br")) ? xaAirTermArgs(tm2) : null);
    const bjp = xaAirBlkParams(b_j);
    const bjni = xaAirVNinsts(xaAirBlkInsts(b_j));
    const jRes = (al_truthy(cseCt) ? (
      ((xaListLen(bjp) === 1n) &&
        (bjni === 0n) &&
        al_equal((uc.get(head(head(bjp))) ?? null), 1n) &&
        (xaListLen(t2a) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, t2a)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, t2a)), head(head(bjp))) &&
        (nth(2n, nth(1n, t2a)) === null) &&
        al_equal(nth(1n, nth(2n, t2a)), err) &&
        (nth(2n, nth(2n, t2a)) === null))
        ? cons(nth(1n, nth(1n, t2a)), 2n)
        : null
    ) : (((bjp === null) && (bjni === 1n)) ? (() => {
      const m1 = xaBeWasmDmEqBr(b_j, ta, 0n, uc);
      if ((m1 === null)) {
        return null;
      } else if (al_equal(nth(2n, m1), xaAirBlkName(b_big))) {
        return cons(nth(1n, m1), 4n);
      } else {
        return cons(bj_nm, 3n);
      }
    })() : (((bjp === null) && (bjni === 2n)) ? cons(bj_nm, 3n) : null)));
    const a13Nm = ((jRes === null) ? null : head(jRes));
    const tm1Ok = (
      (!(jRes === null))
        ? (
          al_equal((uc.get(ta) ?? null), tail(jRes))
            ? (
              al_truthy(j0d)
                ? (
                  al_equal((uc.get(j0d) ?? null), 1n)
                    ? (
                      al_equal(al_str(xaAirInstOp(j0)), "l.eq")
                        ? (
                          (xaListLen(ja0) === 2n)
                            ? (
                              al_eq(xaAirVOpTag(nth(0n, ja0)), sym("var"))
                                ? (
                                  al_equal(xaAirVOpArg1(nth(0n, ja0)), ta)
                                    ? (
                                      al_eq(xaAirVOpTag(nth(1n, ja0)), sym("imm-i"))
                                        ? (
                                          al_equal(xaAirVOpArg1(nth(1n, ja0)), 6n)
                                            ? al_or(
                                              (
                                                al_truthy(cseCt)
                                                  ? (
                                                    al_equal(tm1Op, "jump") &&
                                                    (
                                                      al_bool((xaListLen(t1a) === 1n)) &&
                                                      (
                                                        al_eq(head(head(t1a)), sym("blk-ref")) &&
                                                        (
                                                          al_equal(nth(1n, head(t1a)), bj_nm) &&
                                                          (
                                                            al_bool((xaListLen(nth(2n, head(t1a))) === 1n)) &&
                                                            (
                                                              al_eq(xaAirVOpTag(head(nth(2n, head(t1a)))), sym("var")) &&
                                                              al_equal(xaAirVOpArg1(head(nth(2n, head(t1a)))), j0d)
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                  : null
                                              ),
                                              () => (
                                                al_equal(tm1Op, "br") &&
                                                (
                                                  al_bool((xaListLen(t1a) === 3n)) &&
                                                  (
                                                    al_eq(xaAirVOpTag(nth(0n, t1a)), sym("var")) &&
                                                    (
                                                      al_equal(xaAirVOpArg1(nth(0n, t1a)), j0d) &&
                                                      (
                                                        al_equal(nth(1n, nth(1n, t1a)), a13Nm) &&
                                                        (
                                                          al_bool((nth(2n, nth(1n, t1a)) === null)) &&
                                                          (al_equal(nth(1n, nth(2n, t1a)), err) && al_bool((nth(2n, nth(2n, t1a)) === null)))
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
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
            )
            : null
        )
        : null
    );
    if (al_truthy(tm1Ok)) {
      return xaBeWasmGdAdtA13OkP((bmap.get(a13Nm) ?? null), cseCt, tv, tb, ta, ct0, lo_w, hi_w, ok, err, bmap, uc);
    } else {
      return null;
    }
  }
}

/** Increment incoming edge counts in `m` for every `(blk-ref tgt ...)` operand in terminator args `ops`. */
// local
function xaBeWasmGdPredOps(ops: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return m;
  } else {
    const x = head(ops);
    if ((pairp(x) && al_eq(head(x), sym("blk-ref")))) {
      const tn = nth(1n, x);
      const c = (m.get(tn) ?? null);
      return xaBeWasmGdPredOps(tail(ops), mapPut(m, tn, ((c === null) ? 1n : al_wrap((c + 1n)))));
    } else if ((pairp(x) &&
      al_eq(head(x), sym("sw-arm")) &&
      pairp(nth(2n, x)) &&
      al_eq(head(nth(2n, x)), sym("blk-ref")))) {
      const tn = nth(1n, nth(2n, x));
      const c = (m.get(tn) ?? null);
      return xaBeWasmGdPredOps(tail(ops), mapPut(m, tn, ((c === null) ? 1n : al_wrap((c + 1n)))));
    } else {
      return xaBeWasmGdPredOps(tail(ops), m);
    }
  }
}

/** Count incoming terminator edge references for every block across `blks[bi..nb-1]`. */
export function xaBeWasmGdPredCounts(blks: unknown, bi: unknown, nb: unknown, m: unknown): unknown {
  if ((bi >= nb)) {
    return m;
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks, bi));
    return xaBeWasmGdPredCounts(blks, al_wrap((bi + 1n)), nb, ((tm === null) ? m : xaBeWasmGdPredOps(xaAirTermArgs(tm), m)));
  }
}

/** Match a 0-param 1-inst non-handler jump block `(= (r val) (l.load (type val) v (i off))) ; (jump j r)` with `uc[r]==1`. */
export function xaBeWasmDmLoadJump(blk: unknown, uc: unknown): unknown {
  if (((blk === null) ||
    pairp(xaAirBlkParams(blk)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
    (!(xaAirVNinsts(xaAirBlkInsts(blk)) === 1n)))) {
    return null;
  } else {
    const i0 = xaAirVInstAt(xaAirBlkInsts(blk), 0n);
    const dn = xaBeWasmGdDst(i0);
    const a0 = xaAirInstArgs(i0);
    const tm = xaAirBlkTerm(blk);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "jump")) ? xaAirTermArgs(tm) : null);
    if ((al_truthy(dn) &&
      al_equal((uc.get(dn) ?? null), 1n) &&
      al_equal(al_str(xaAirInstOp(i0)), "l.load") &&
      (xaListLen(a0) === 3n) &&
      al_equal(xaAirVOpArg1(nth(0n, a0)), "val") &&
      al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, a0)), sym("imm-i")) &&
      (xaListLen(ta) === 1n) &&
      al_eq(head(head(ta)), sym("blk-ref")) &&
      (xaListLen(nth(2n, head(ta))) === 1n) &&
      al_eq(xaAirVOpTag(head(nth(2n, head(ta)))), sym("var")) &&
      al_equal(xaAirVOpArg1(head(nth(2n, head(ta)))), dn))) {
      return [xaAirVOpArg1(nth(1n, a0)), xaAirVOpArg1(nth(2n, a0)), nth(1n, head(ta))];
    } else {
      return null;
    }
  }
}

/**
 * Match a 0-param non-handler jump block `(= (r val) (call.rt (sym rnm) args...)) ; (jump j r [(i 0)])` with `uc[r]==1`,
 * allowing a cold-sunk single-use `(= (kv val) (h.const (i 1)))` prefix feeding `rt_b_vec_ref` (dropped by `rt_wasm_vref1`).
 */
export function xaBeWasmDmRtJump(blk: unknown, uc: unknown): unknown {
  const is = ((blk === null) ? null : xaAirBlkInsts(blk));
  const ni = ((is === null) ? 0n : xaAirVNinsts(is));
  const h1 = ((ni === 2n) ? xaBeWasmGdHconstI(xaAirVInstAt(is, 0n), 1n, uc) : null);
  if (((blk === null) ||
    pairp(xaAirBlkParams(blk)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
    ((!(ni === 1n)) && (!al_truthy(h1))))) {
    return null;
  } else {
    const i0 = xaAirVInstAt(is, (al_truthy(h1) ? 1n : 0n));
    const dn = xaBeWasmGdDst(i0);
    const a0 = xaAirInstArgs(i0);
    const tm = xaAirBlkTerm(blk);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "jump")) ? xaAirTermArgs(tm) : null);
    const ja = (((xaListLen(ta) === 1n) && al_eq(head(head(ta)), sym("blk-ref"))) ? nth(2n, head(ta)) : null);
    const ex = (pairp(ja) ? tail(ja) : null);
    if ((al_truthy(dn) &&
      al_equal((uc.get(dn) ?? null), 1n) &&
      al_equal(al_str(xaAirInstOp(i0)), "call.rt") &&
      pairp(a0) &&
      al_eq(xaAirVOpTag(head(a0)), sym("imm-sym")) &&
      ((!al_truthy(h1)) ||
        (al_equal(al_str(xaAirVOpArg1(head(a0))), "rt_b_vec_ref") &&
          (xaListLen(a0) === 3n) &&
          al_eq(xaAirVOpTag(nth(2n, a0)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(2n, a0)), h1))) &&
      pairp(ja) &&
      al_eq(xaAirVOpTag(head(ja)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(ja)), dn) &&
      ((ex === null) ||
        ((tail(ex) === null) &&
          al_eq(xaAirVOpTag(head(ex)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(head(ex)), 0n))))) {
      return [al_str(xaAirVOpArg1(head(a0))), tail(a0), nth(1n, head(ta)), ex];
    } else {
      return null;
    }
  }
}

/** Match a 0-param non-handler 1-inst `l.eq` branch block `(= (c b1) (l.eq (var lhs) (imm-i imm))) ; (br c t f)` with `uc[c]==1`. */
// local
function xaBeWasmDmEqBr(blk: unknown, lhs: unknown, imm: unknown, uc: unknown): unknown {
  if (((blk === null) ||
    pairp(xaAirBlkParams(blk)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
    (!(xaAirVNinsts(xaAirBlkInsts(blk)) === 1n)))) {
    return null;
  } else {
    const i0 = xaAirVInstAt(xaAirBlkInsts(blk), 0n);
    const c = xaBeWasmGdDst(i0);
    const a0 = xaAirInstArgs(i0);
    const tm = xaAirBlkTerm(blk);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    if ((al_truthy(c) &&
      al_equal((uc.get(c) ?? null), 1n) &&
      al_equal(al_str(xaAirInstOp(i0)), "l.eq") &&
      (xaListLen(a0) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a0)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a0)), lhs) &&
      al_eq(xaAirVOpTag(nth(1n, a0)), sym("imm-i")) &&
      ((imm === null) || al_equal(xaAirVOpArg1(nth(1n, a0)), imm)) &&
      (xaListLen(ta) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, ta)), c) &&
      (nth(2n, nth(1n, ta)) === null) &&
      (nth(2n, nth(2n, ta)) === null))) {
      return [xaAirVOpArg1(nth(1n, a0)), nth(1n, nth(1n, ta)), nth(1n, nth(2n, ta))];
    } else {
      return null;
    }
  }
}

/**
 * Match a 2-arm 1-field ADT dispatch starting at `b` with zero escaping defs and single-predecessor `bt`.
 * Returns `(list v-op vlen-op t0-imm t1-imm ma-str mf-str arm0 arm1)` or nil.
 */
// local
function xaBeWasmGdMatch2Check(is: unknown, ni: unknown, ta: unknown, entry: unknown, bmap: unknown, uc: unknown, inCnt: unknown): unknown {
  if (((ni < 2n) ||
    (!(xaListLen(ta) === 3n)) ||
    (!(al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")))) ||
    (!(nth(2n, nth(1n, ta)) === null)) ||
    (!(nth(2n, nth(2n, ta)) === null)))) {
    return null;
  } else {
    const i0 = xaAirVInstAt(is, al_wrap((ni - 2n)));
    const i1 = xaAirVInstAt(is, al_wrap((ni - 1n)));
    const lb = xaBeWasmGdDst(i0);
    const c0 = xaBeWasmGdDst(i1);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const rt0Nm = nth(1n, nth(1n, ta));
    const errNm = nth(1n, nth(2n, ta));
    const rt0 = xaBeWasmDmRtJump((bmap.get(rt0Nm) ?? null), uc);
    const mf = xaBeWasmGdErrStr((bmap.get(errNm) ?? null));
    const btNm = ((rt0 === null) ? null : nth(2n, rt0));
    const bt = (
      (al_truthy(lb) &&
        al_truthy(c0) &&
        al_truthy(rt0) &&
        al_truthy(mf) &&
        al_equal((uc.get(lb) ?? null), 3n) &&
        al_equal((uc.get(c0) ?? null), 1n) &&
        al_equal(al_str(xaAirInstOp(i0)), "l.val.bits") &&
        (xaListLen(a0) === 1n) &&
        al_eq(xaAirVOpTag(head(a0)), sym("var")) &&
        al_equal(al_str(xaAirInstOp(i1)), "l.ge") &&
        (xaListLen(a1) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, a1)), lb) &&
        al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, a1)), 8n) &&
        al_equal(xaAirVOpArg1(nth(0n, ta)), c0) &&
        al_equal(nth(0n, rt0), "rt_wasm_vref0") &&
        (xaListLen(nth(1n, rt0)) === 1n) &&
        al_eq(xaAirVOpTag(head(nth(1n, rt0))), sym("var")) &&
        (nth(3n, rt0) === null) &&
        (!(al_equal(rt0Nm, entry))) &&
        al_equal((inCnt.get(rt0Nm) ?? null), 1n) &&
        (!(al_equal(btNm, entry))) &&
        al_equal((inCnt.get(btNm) ?? null), 1n))
        ? (bmap.get(btNm) ?? null)
        : null
    );
    if (((!(bt === null)) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bt), "handler")))) &&
      (xaListLen(xaAirBlkParams(bt)) === 1n) &&
      (xaAirVNinsts(xaAirBlkInsts(bt)) === 2n) &&
      (!(xaAirBlkTerm(bt) === null)) &&
      al_equal(al_str(xaAirTermOp(xaAirBlkTerm(bt))), "br"))) {
      const tp = head(head(xaAirBlkParams(bt)));
      const tis = xaAirBlkInsts(bt);
      const tta = xaAirTermArgs(xaAirBlkTerm(bt));
      const t0 = xaAirVInstAt(tis, 0n);
      const t1 = xaAirVInstAt(tis, 1n);
      const eb = xaBeWasmGdDst(t0);
      const ce0 = xaBeWasmGdDst(t1);
      const ta0 = xaAirInstArgs(t0);
      const ta1 = xaAirInstArgs(t1);
      const btOk = (
        al_truthy(eb)
          ? (
            al_truthy(ce0)
              ? (
                al_equal((uc.get(tp) ?? null), 1n) &&
                (
                  al_equal((uc.get(eb) ?? null), 2n) &&
                  (
                    al_equal((uc.get(ce0) ?? null), 1n) &&
                    (
                      al_equal(al_str(xaAirInstOp(t0)), "l.val.bits") &&
                      (
                        al_bool((xaListLen(ta0) === 1n)) &&
                        (
                          al_eq(xaAirVOpTag(head(ta0)), sym("var")) &&
                          (
                            al_equal(xaAirVOpArg1(head(ta0)), tp) &&
                            (
                              al_equal(al_str(xaAirInstOp(t1)), "l.eq") &&
                              (
                                al_bool((xaListLen(ta1) === 2n)) &&
                                (
                                  al_eq(xaAirVOpTag(nth(0n, ta1)), sym("var")) &&
                                  (
                                    al_equal(xaAirVOpArg1(nth(0n, ta1)), eb) &&
                                    (
                                      al_eq(xaAirVOpTag(nth(1n, ta1)), sym("imm-i")) &&
                                      (
                                        al_bool((xaListLen(tta) === 3n)) &&
                                        (
                                          al_eq(xaAirVOpTag(nth(0n, tta)), sym("var")) &&
                                          (
                                            al_equal(xaAirVOpArg1(nth(0n, tta)), ce0) &&
                                            (al_bool((nth(2n, nth(1n, tta)) === null)) && al_bool((nth(2n, nth(2n, tta)) === null)))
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
              : null
          )
          : null
      );
      const ch0Nm = (al_truthy(btOk) ? nth(1n, nth(1n, tta)) : null);
      const cx1Nm = (al_truthy(btOk) ? nth(1n, nth(2n, tta)) : null);
      const mCh0 = (
        (al_truthy(btOk) && (!(al_equal(ch0Nm, entry))) && al_equal((inCnt.get(ch0Nm) ?? null), 1n))
          ? xaBeWasmDmEqBr((bmap.get(ch0Nm) ?? null), lb, 16n, uc)
          : null
      );
      const mCx1 = (
        ((!(mCh0 === null)) && (!(al_equal(cx1Nm, entry))) && al_equal((inCnt.get(cx1Nm) ?? null), 1n))
          ? xaBeWasmDmEqBr((bmap.get(cx1Nm) ?? null), eb, null, uc)
          : null
      );
      const ch1Nm = (((!(mCx1 === null)) && al_equal(nth(2n, mCx1), errNm)) ? nth(1n, mCx1) : null);
      const mCh1 = (
        ((!(ch1Nm === null)) && (!(al_equal(ch1Nm, entry))) && al_equal((inCnt.get(ch1Nm) ?? null), 1n))
          ? xaBeWasmDmEqBr((bmap.get(ch1Nm) ?? null), lb, 16n, uc)
          : null
      );
      const ma0 = ((mCh0 === null) ? null : xaBeWasmGdErrStr((bmap.get(nth(2n, mCh0)) ?? null)));
      const ma1 = ((mCh1 === null) ? null : xaBeWasmGdErrStr((bmap.get(nth(2n, mCh1)) ?? null)));
      if ((al_truthy(ma0) && al_equal(ma1, ma0))) {
        const arm0 = nth(1n, mCh0);
        const arm1 = nth(1n, mCh1);
        if ((al_equal(arm0, rt0Nm) ||
          al_equal(arm0, btNm) ||
          al_equal(arm0, ch0Nm) ||
          al_equal(arm0, cx1Nm) ||
          al_equal(arm0, ch1Nm) ||
          al_equal(arm1, rt0Nm) ||
          al_equal(arm1, btNm) ||
          al_equal(arm1, ch0Nm) ||
          al_equal(arm1, cx1Nm) ||
          al_equal(arm1, ch1Nm))) {
          return null;
        } else {
          return [head(nth(1n, rt0)), head(a0), xaAirVOpArg1(nth(1n, ta1)), nth(0n, mCx1), ma0, mf, arm0, arm1];
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Collapse 2-arm 1-field ADT `match` (`l.val.bits vlen; l.ge 8 -> rt_wasm_vref0 -> ==t0/==16 | ==t1/==16`)
 * into one `rt_wasm_match_adt2` call across `blks[bi..nb-1]`.
 */
export function xaBeWasmGdMatch2Blks(blks: unknown, bi: unknown, nb: unknown, entry: unknown, bmap: unknown, uc: unknown, inCnt: unknown, vt: unknown, nid: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return [xaAirListToVec(reverse(acc)), vt, nid];
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const is = xaAirBlkInsts(b);
    const ni = xaAirVNinsts(is);
    const tm = xaAirBlkTerm(b);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    const m2 = ((ta === null) ? null : xaBeWasmGdMatch2Check(is, ni, ta, entry, bmap, uc, inCnt));
    if ((m2 === null)) {
      return xaBeWasmGdMatch2Blks(blks, al_wrap((bi + 1n)), nb, entry, bmap, uc, inCnt, vt, nid, cons(b, acc));
    } else {
      const tsrc = xaAirTermSrc(tm);
      const vma = head(xaBeWasmGdFresh("__wm2a_", vt, uc, nid));
      const vmf = head(xaBeWasmGdFresh("__wm2f_", vt, uc, nid));
      const vr = head(xaBeWasmGdFresh("__wm2r_", vt, uc, nid));
      const vc = head(xaBeWasmGdFresh("__wm2c_", vt, uc, nid));
      const p0 = xaBeWasmGdPrefixRev(is, 0n, al_wrap((ni - 2n)), null);
      const p1 = cons(
        xaAirMkInst([[vc, "b1"]], "l.ne", [[sym("var"), vr], [sym("imm-i"), 0n]], null, tsrc, null),
        cons(
          xaAirMkInst(
            [[vr, "i64"]],
            "call.rt",
            [
              [sym("imm-sym"), "rt_wasm_match_adt2"],
              nth(0n, m2),
              nth(1n, m2),
              [sym("imm-i"), nth(2n, m2)],
              [sym("imm-i"), nth(3n, m2)],
              [sym("var"), vma],
              [sym("var"), vmf]
            ],
            null,
            tsrc,
            null
          ),
          cons(
            xaAirMkInst([[vmf, "val"]], "h.const", [[sym("imm-data"), nth(5n, m2)]], null, tsrc, null),
            cons(xaAirMkInst([[vma, "val"]], "h.const", [[sym("imm-data"), nth(4n, m2)]], null, tsrc, null), p0)
          )
        )
      );
      const vt1 = mapPut(mapPut(mapPut(mapPut(vt, vma, [vma, "val", null]), vmf, [vmf, "val", null]), vr, [vr, "i64", null]), vc, [vc, "b1", null]);
      return xaBeWasmGdMatch2Blks(blks, al_wrap((bi + 1n)), nb, entry, bmap, uc, inCnt, vt1, al_wrap((nid + 1n)), cons(
        xaAirMkBlk(
          xaAirBlkId(b),
          xaAirBlkName(b),
          xaAirBlkParams(b),
          xaAirListToVec(reverse(p1)),
          xaAirMkTerm(
            "br",
            [[sym("var"), vc], [sym("blk-ref"), nth(6n, m2), null], [sym("blk-ref"), nth(7n, m2), null]],
            tsrc,
            null
          ),
          xaAirBlkAttrs(b)
        ),
        acc
      ));
    }
  }
}

/**
 * Scan `insts[i..n-1]` collecting `h.const (i k)` (`icm`), `l.load -5` (`hdrm`), `l.and 248` (`subm`),
 * `l.eq 104` (`s104m`), `l.val.bits` (`vbitsm`), `l.sar 3` of `val.bits` (`usarm`), and `l.fix.word` (`fixm`).
 */
// local
function xaBeWasmDmScanInsts(insts: unknown, i: unknown, n: unknown, icm: unknown, hdrm: unknown, subm: unknown, s104m: unknown, vbitsm: unknown, usarm: unknown, fixm: unknown): unknown {
  if ((i >= n)) {
    return [icm, hdrm, subm, s104m, vbitsm, usarm, fixm];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dn = xaBeWasmGdDst(ins);
    const a = xaAirInstArgs(ins);
    const icm1 = (
      (al_truthy(dn) &&
        al_equal(op, "h.const") &&
        (xaListLen(a) === 1n) &&
        al_eq(xaAirVOpTag(head(a)), sym("imm-i")) &&
        numberp(xaAirVOpArg1(head(a))))
        ? mapPut(icm, dn, xaAirVOpArg1(head(a)))
        : icm
    );
    const hdrm1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.load") &&
        (xaListLen(a) === 3n) &&
        al_equal(xaAirVOpArg1(nth(0n, a)), "i64") &&
        al_eq(xaAirVOpTag(nth(1n, a)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(2n, a)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(2n, a)), -5n))
        ? mapPut(hdrm, dn, xaAirVOpArg1(nth(1n, a)))
        : hdrm
    );
    const subm1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.and") &&
        (xaListLen(a) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, a)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, a)), 248n))
        ? (() => {
          const v = (hdrm1.get(xaAirVOpArg1(nth(0n, a))) ?? null);
          if ((v === null)) {
            return subm;
          } else {
            return mapPut(subm, dn, v);
          }
        })()
        : subm
    );
    const s104m1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.eq") &&
        (xaListLen(a) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, a)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, a)), 104n))
        ? (() => {
          const v = (subm1.get(xaAirVOpArg1(nth(0n, a))) ?? null);
          if ((v === null)) {
            return s104m;
          } else {
            return mapPut(s104m, dn, v);
          }
        })()
        : s104m
    );
    const vbitsm1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.val.bits") &&
        (xaListLen(a) === 1n) &&
        al_eq(xaAirVOpTag(head(a)), sym("var")))
        ? mapPut(vbitsm, dn, xaAirVOpArg1(head(a)))
        : vbitsm
    );
    const usarm1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.sar") &&
        (xaListLen(a) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, a)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, a)), 3n))
        ? (() => {
          const v = (vbitsm1.get(xaAirVOpArg1(nth(0n, a))) ?? null);
          if ((v === null)) {
            return usarm;
          } else {
            return mapPut(usarm, dn, v);
          }
        })()
        : usarm
    );
    const fixm1 = (
      (al_truthy(dn) &&
        al_equal(op, "l.fix.word") &&
        (xaListLen(a) === 1n) &&
        al_eq(xaAirVOpTag(head(a)), sym("var")))
        ? mapPut(fixm, dn, xaAirVOpArg1(head(a)))
        : fixm
    );
    return xaBeWasmDmScanInsts(insts, al_wrap((i + 1n)), n, icm1, hdrm1, subm1, s104m1, vbitsm1, usarm1, fixm1);
  }
}

/** Collect `(list icm hdrm subm s104m vbitsm usarm fixm)` across blocks `blks[bi..nb-1]`. */
// local
function xaBeWasmDmScanBlks(blks: unknown, bi: unknown, nb: unknown, icm: unknown, hdrm: unknown, subm: unknown, s104m: unknown, vbitsm: unknown, usarm: unknown, fixm: unknown): unknown {
  if ((bi >= nb)) {
    return [icm, hdrm, subm, s104m, vbitsm, usarm, fixm];
  } else {
    const is = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    const r = xaBeWasmDmScanInsts(is, 0n, xaAirVNinsts(is), icm, hdrm, subm, s104m, vbitsm, usarm, fixm);
    return xaBeWasmDmScanBlks(blks, al_wrap((bi + 1n)), nb, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), nth(5n, r), nth(6n, r));
  }
}

/** Match `b_104` / `b_raw` blocks of a `vec-len` diamond for `v` -> `j` with exact 1-arg joins and no escaping defs. */
// local
function xaBeWasmDmVeclenArmsP(b104: unknown, braw: unknown, v: unknown, hv: unknown, j: unknown, uc: unknown): unknown {
  if (((b104 === null) ||
    (braw === null) ||
    pairp(xaAirBlkParams(b104)) ||
    pairp(xaAirBlkParams(braw)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b104), "handler")) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(braw), "handler")) ||
    (!(xaAirVNinsts(xaAirBlkInsts(b104)) === 3n)) ||
    (!(xaAirVNinsts(xaAirBlkInsts(braw)) === 3n)))) {
    return null;
  } else {
    const is1 = xaAirBlkInsts(b104);
    const tm1 = xaAirBlkTerm(b104);
    const is2 = xaAirBlkInsts(braw);
    const tm2 = xaAirBlkTerm(braw);
    const p0 = xaAirVInstAt(is1, 0n);
    const p1 = xaAirVInstAt(is1, 1n);
    const p2 = xaAirVInstAt(is1, 2n);
    const q0 = xaAirVInstAt(is2, 0n);
    const q1 = xaAirVInstAt(is2, 1n);
    const q2 = xaAirVInstAt(is2, 2n);
    const d0 = xaBeWasmGdDst(p0);
    const d1 = xaBeWasmGdDst(p1);
    const d2 = xaBeWasmGdDst(p2);
    const e0 = xaBeWasmGdDst(q0);
    const e1 = xaBeWasmGdDst(q1);
    const e2 = xaBeWasmGdDst(q2);
    const t1a = (((!(tm1 === null)) && al_equal(al_str(xaAirTermOp(tm1)), "jump")) ? xaAirTermArgs(tm1) : null);
    const t2a = (((!(tm2 === null)) && al_equal(al_str(xaAirTermOp(tm2)), "jump")) ? xaAirTermArgs(tm2) : null);
    return (
      al_truthy(d0)
        ? (
          al_truthy(d1)
            ? (
              al_truthy(d2)
                ? (
                  al_truthy(e0)
                    ? (
                      al_truthy(e1)
                        ? (
                          al_truthy(e2)
                            ? (
                              al_equal((uc.get(d0) ?? null), 1n) &&
                              (
                                al_equal((uc.get(d1) ?? null), 1n) &&
                                (
                                  al_equal((uc.get(d2) ?? null), 1n) &&
                                  (
                                    al_equal((uc.get(e0) ?? null), 1n) &&
                                    (
                                      al_equal((uc.get(e1) ?? null), 1n) &&
                                      (
                                        al_equal((uc.get(e2) ?? null), 1n) &&
                                        (
                                          al_equal(al_str(xaAirInstOp(p0)), "l.load") &&
                                          (
                                            al_bool((xaListLen(xaAirInstArgs(p0)) === 3n)) &&
                                            (
                                              al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(p0))), "i64") &&
                                              (
                                                al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(p0))), sym("var")) &&
                                                (
                                                  al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(p0))), v) &&
                                                  (
                                                    al_eq(xaAirVOpTag(nth(2n, xaAirInstArgs(p0))), sym("imm-i")) &&
                                                    (
                                                      al_equal(xaAirVOpArg1(nth(2n, xaAirInstArgs(p0))), 3n) &&
                                                      (
                                                        al_equal(al_str(xaAirInstOp(p1)), "l.shl") &&
                                                        (
                                                          al_bool((xaListLen(xaAirInstArgs(p1)) === 2n)) &&
                                                          (
                                                            al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(p1))), sym("var")) &&
                                                            (
                                                              al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(p1))), d0) &&
                                                              (
                                                                al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(p1))), sym("imm-i")) &&
                                                                (
                                                                  al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(p1))), 3n) &&
                                                                  (
                                                                    al_equal(al_str(xaAirInstOp(p2)), "l.fix.word") &&
                                                                    (
                                                                      al_bool((xaListLen(xaAirInstArgs(p2)) === 1n)) &&
                                                                      (
                                                                        al_eq(xaAirVOpTag(head(xaAirInstArgs(p2))), sym("var")) &&
                                                                        (
                                                                          al_equal(xaAirVOpArg1(head(xaAirInstArgs(p2))), d1) &&
                                                                          (
                                                                            al_bool((xaListLen(t1a) === 1n)) &&
                                                                            (
                                                                              al_eq(head(head(t1a)), sym("blk-ref")) &&
                                                                              (
                                                                                al_equal(nth(1n, head(t1a)), j) &&
                                                                                (
                                                                                  al_bool((xaListLen(nth(2n, head(t1a))) === 1n)) &&
                                                                                  (
                                                                                    al_eq(xaAirVOpTag(head(nth(2n, head(t1a)))), sym("var")) &&
                                                                                    (
                                                                                      al_equal(xaAirVOpArg1(head(nth(2n, head(t1a)))), d2) &&
                                                                                      (
                                                                                        al_equal(al_str(xaAirInstOp(q0)), "l.shr") &&
                                                                                        (
                                                                                          al_bool((xaListLen(xaAirInstArgs(q0)) === 2n)) &&
                                                                                          (
                                                                                            al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(q0))), sym("var")) &&
                                                                                            (
                                                                                              al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(q0))), hv) &&
                                                                                              (
                                                                                                al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(q0))), sym("imm-i")) &&
                                                                                                (
                                                                                                  al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(q0))), 8n) &&
                                                                                                  (
                                                                                                    al_equal(al_str(xaAirInstOp(q1)), "l.sub") &&
                                                                                                    (
                                                                                                      al_bool((xaListLen(xaAirInstArgs(q1)) === 2n)) &&
                                                                                                      (
                                                                                                        al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(q1))), sym("var")) &&
                                                                                                        (
                                                                                                          al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(q1))), e0) &&
                                                                                                          (
                                                                                                            al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(q1))), sym("imm-i")) &&
                                                                                                            (
                                                                                                              al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(q1))), 8n) &&
                                                                                                              (
                                                                                                                al_equal(al_str(xaAirInstOp(q2)), "l.fix.word") &&
                                                                                                                (
                                                                                                                  al_bool((xaListLen(xaAirInstArgs(q2)) === 1n)) &&
                                                                                                                  (
                                                                                                                    al_eq(xaAirVOpTag(head(xaAirInstArgs(q2))), sym("var")) &&
                                                                                                                    (
                                                                                                                      al_equal(xaAirVOpArg1(head(xaAirInstArgs(q2))), e1) &&
                                                                                                                      (
                                                                                                                        al_bool((xaListLen(t2a) === 1n)) &&
                                                                                                                        (
                                                                                                                          al_eq(head(head(t2a)), sym("blk-ref")) &&
                                                                                                                          (
                                                                                                                            al_equal(nth(1n, head(t2a)), j) &&
                                                                                                                            (
                                                                                                                              al_bool((xaListLen(nth(2n, head(t2a))) === 1n)) &&
                                                                                                                              (
                                                                                                                                al_eq(xaAirVOpTag(head(nth(2n, head(t2a)))), sym("var")) &&
                                                                                                                                al_equal(xaAirVOpArg1(head(nth(2n, head(t2a)))), e2)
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
                              )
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

/** Return byte width (`1`/`2`/`4`/`8`) for the 4 FBIP strbuf scalar push runtime helpers, else 0. */
// local
function xaBeWasmDmSbpushWidth(rnm: unknown): unknown {
  if (al_equal(rnm, "rt_fbip_strbuf_push_byte")) {
    return 1n;
  } else if (al_equal(rnm, "rt_fbip_strbuf_push_u16")) {
    return 2n;
  } else if (al_equal(rnm, "rt_fbip_strbuf_push_u32")) {
    return 4n;
  } else if (al_equal(rnm, "rt_fbip_strbuf_push_u64")) {
    return 8n;
  } else {
    return 0n;
  }
}

/** Verify `sis[0..r-end-1]` computes `raw-op == sar(val.bits(xv), 3)` with zero extra instructions or escaping defs. */
// local
function xaBeWasmDmSbpushRawP(sis: unknown, rEnd: unknown, rawOp: unknown, xv: unknown, xc: unknown, uc: unknown, vbitsm: unknown, usarm: unknown, fixm: unknown): unknown {
  if ((rEnd === 0n)) {
    return (
      (
        al_eq(xaAirVOpTag(rawOp), sym("imm-i")) &&
        (al_bool((!(xc === null))) && al_equal(xaAirVOpArg1(rawOp), xc))
      ) ||
      (
        al_eq(xaAirVOpTag(rawOp), sym("var")) &&
        al_equal((usarm.get(xaAirVOpArg1(rawOp)) ?? null), xv)
      )
    );
  } else if ((rEnd === 1n)) {
    const i0 = xaAirVInstAt(sis, 0n);
    const rv = xaBeWasmGdDst(i0);
    const a0 = xaAirInstArgs(i0);
    return (
      al_truthy(rv)
        ? (
          al_equal((uc.get(rv) ?? null), 1n)
            ? (
              al_eq(xaAirVOpTag(rawOp), sym("var"))
                ? (
                  al_equal(xaAirVOpArg1(rawOp), rv)
                    ? (
                      al_equal(al_str(xaAirInstOp(i0)), "l.sar")
                        ? (
                          (xaListLen(a0) === 2n)
                            ? (
                              al_eq(xaAirVOpTag(nth(0n, a0)), sym("var"))
                                ? (
                                  al_truthy((() => {
                                    const xw = xaAirVOpArg1(nth(0n, a0));
                                    return (al_equal((vbitsm.get(xw) ?? null), xv) || al_equal((fixm.get(xv) ?? null), xw));
                                  })())
                                    ? (al_eq(xaAirVOpTag(nth(1n, a0)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, a0)), 3n))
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
  } else if ((rEnd === 2n)) {
    const i0 = xaAirVInstAt(sis, 0n);
    const i1 = xaAirVInstAt(sis, 1n);
    const xw = xaBeWasmGdDst(i0);
    const rv = xaBeWasmGdDst(i1);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    return (
      al_truthy(xw)
        ? (
          al_truthy(rv)
            ? (
              al_equal((uc.get(xw) ?? null), 1n) &&
              (
                al_equal((uc.get(rv) ?? null), 1n) &&
                (
                  al_eq(xaAirVOpTag(rawOp), sym("var")) &&
                  (
                    al_equal(xaAirVOpArg1(rawOp), rv) &&
                    (
                      al_equal(al_str(xaAirInstOp(i0)), "l.val.bits") &&
                      (
                        al_bool((xaListLen(a0) === 1n)) &&
                        (
                          al_eq(xaAirVOpTag(head(a0)), sym("var")) &&
                          (
                            al_equal(xaAirVOpArg1(head(a0)), xv) &&
                            (
                              al_equal(al_str(xaAirInstOp(i1)), "l.sar") &&
                              (
                                al_bool((xaListLen(a1) === 2n)) &&
                                (
                                  al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
                                  (
                                    al_equal(xaAirVOpArg1(nth(0n, a1)), xw) &&
                                    (al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, a1)), 3n))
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
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Verify every instruction, store width/address/payload, length bump, and join edge of fast strbuf store block `bst`. */
// local
function xaBeWasmDmSbpushStoreP(bst: unknown, sb: unknown, xv: unknown, nr: unknown, endr: unknown, k: unknown, j: unknown, ex: unknown, uc: unknown, icm: unknown, vbitsm: unknown, usarm: unknown, fixm: unknown): unknown {
  if (((bst === null) ||
    pairp(xaAirBlkParams(bst)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bst), "handler")))) {
    return null;
  } else {
    const sis = xaAirBlkInsts(bst);
    const sni = xaAirVNinsts(sis);
    const stm = xaAirBlkTerm(bst);
    const sta = (((!(stm === null)) && al_equal(al_str(xaAirTermOp(stm)), "jump")) ? xaAirTermArgs(stm) : null);
    const ja = (
      ((xaListLen(sta) === 1n) &&
        al_eq(head(head(sta)), sym("blk-ref")) &&
        al_equal(nth(1n, head(sta)), j))
        ? nth(2n, head(sta))
        : null
    );
    const jaOk = (
      pairp(ja)
        ? (
          al_eq(xaAirVOpTag(head(ja)), sym("var"))
            ? (
              al_equal(xaAirVOpArg1(head(ja)), sb)
                ? (
                  (ex === null)
                    ? al_bool((tail(ja) === null))
                    : (
                      al_bool((xaListLen(ja) === 2n)) &&
                      (al_eq(xaAirVOpTag(nth(1n, ja)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, ja)), 1n))
                    )
                )
                : null
            )
            : null
        )
        : null
    );
    const stLen = ((al_truthy(jaOk) && (sni >= 2n)) ? xaAirVInstAt(sis, al_wrap((sni - 1n))) : null);
    const la = ((stLen === null) ? null : xaAirInstArgs(stLen));
    const n1 = (
      ((!(stLen === null)) &&
        (xaAirInstDsts(stLen) === null) &&
        al_equal(al_str(xaAirInstOp(stLen)), "l.store") &&
        (xaListLen(la) === 4n) &&
        al_equal(xaAirVOpArg1(nth(0n, la)), "i64") &&
        al_eq(xaAirVOpTag(nth(1n, la)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(1n, la)), sb) &&
        al_eq(xaAirVOpTag(nth(2n, la)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(2n, la)), 3n) &&
        al_eq(xaAirVOpTag(nth(3n, la)), sym("var")))
        ? xaAirVOpArg1(nth(3n, la))
        : null
    );
    const si = ((n1 === null) ? -1n : (((!(endr === null)) &&
      al_equal(n1, endr) &&
      al_equal((uc.get(nr) ?? null), 2n) &&
      al_equal((uc.get(endr) ?? null), 2n)) ? al_wrap((sni - 2n)) : (((sni >= 3n) &&
      al_equal((uc.get(nr) ?? null), 3n) &&
      ((endr === null) || al_equal((uc.get(endr) ?? null), 1n))) ? (() => {
      const ai = xaAirVInstAt(sis, al_wrap((sni - 2n)));
      const aa = xaAirInstArgs(ai);
      if ((al_equal(xaBeWasmGdDst(ai), n1) &&
        al_equal((uc.get(n1) ?? null), 1n) &&
        al_equal(al_str(xaAirInstOp(ai)), "l.add") &&
        (xaListLen(aa) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, aa)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, aa)), nr) &&
        al_eq(xaAirVOpTag(nth(1n, aa)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, aa)), k))) {
        return al_wrap((sni - 3n));
      } else {
        return -1n;
      }
    })() : -1n)));
    const sty = ((k === 1n) ? "i8" : ((k === 2n) ? "i16" : ((k === 4n) ? "i32" : "i64")));
    const stV = ((si >= 0n) ? xaAirVInstAt(sis, si) : null);
    const va = ((stV === null) ? null : xaAirInstArgs(stV));
    if (((!(stV === null)) &&
      (xaAirInstDsts(stV) === null) &&
      al_equal(al_str(xaAirInstOp(stV)), "l.storex") &&
      (xaListLen(va) === 6n) &&
      al_equal(xaAirVOpArg1(nth(0n, va)), sty) &&
      al_eq(xaAirVOpTag(nth(1n, va)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, va)), sb) &&
      al_eq(xaAirVOpTag(nth(2n, va)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(2n, va)), nr) &&
      al_eq(xaAirVOpTag(nth(3n, va)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, va)), 1n) &&
      al_eq(xaAirVOpTag(nth(4n, va)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(4n, va)), 19n))) {
      const vop = nth(5n, va);
      const xc = (icm.get(xv) ?? null);
      if ((k === 8n)) {
        return xaBeWasmDmSbpushRawP(sis, si, vop, xv, xc, uc, vbitsm, usarm, fixm);
      } else if (((si === 0n) && al_eq(xaAirVOpTag(vop), sym("imm-i")) && (!(xc === null)))) {
        const mask = ((k === 1n) ? 255n : ((k === 2n) ? 65535n : 4294967295n));
        return al_equal((xaAirVOpArg1(vop) & mask), (xc & mask));
      } else if ((si >= 1n)) {
        const ti = xaAirVInstAt(sis, al_wrap((si - 1n)));
        const tr = xaBeWasmGdDst(ti);
        const ta = xaAirInstArgs(ti);
        return (
          al_truthy(tr)
            ? (
              al_equal((uc.get(tr) ?? null), 1n)
                ? (
                  al_eq(xaAirVOpTag(vop), sym("var"))
                    ? (
                      al_equal(xaAirVOpArg1(vop), tr)
                        ? (
                          al_equal(al_str(xaAirInstOp(ti)), "l.trunc")
                            ? (
                              (xaListLen(ta) === 2n)
                                ? (
                                  al_equal(xaAirVOpArg1(nth(0n, ta)), sty)
                                    ? xaBeWasmDmSbpushRawP(sis, al_wrap((si - 1n)), nth(1n, ta), xv, xc, uc, vbitsm, usarm, fixm)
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
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Verify ownership probe block `bw` (`[val.bits sb;] sub 5; rt_w1d_vec_writable; ne 0; br bcap bc`); return `bcap-nm` or nil. */
// local
function xaBeWasmDmSbpushOwn(bw: unknown, bcNm: unknown, sb: unknown, uc: unknown, vbitsm: unknown): unknown {
  const wni = (
    ((bw === null) ||
      pairp(xaAirBlkParams(bw)) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bw), "handler")))
      ? -1n
      : xaAirVNinsts(xaAirBlkInsts(bw))
  );
  if (((!(wni === 3n)) && (!(wni === 4n)))) {
    return null;
  } else {
    const wis = xaAirBlkInsts(bw);
    const o = al_wrap((wni - 3n));
    const w0 = xaAirVInstAt(wis, 0n);
    const wsub = xaAirVInstAt(wis, o);
    const wcall = xaAirVInstAt(wis, al_wrap((o + 1n)));
    const wne = xaAirVInstAt(wis, al_wrap((o + 2n)));
    const dsub = xaBeWasmGdDst(wsub);
    const dcall = xaBeWasmGdDst(wcall);
    const dne = xaBeWasmGdDst(wne);
    const asub = xaAirInstArgs(wsub);
    const acall = xaAirInstArgs(wcall);
    const ane = xaAirInstArgs(wne);
    const wtm = xaAirBlkTerm(bw);
    const wta = (((!(wtm === null)) && al_equal(al_str(xaAirTermOp(wtm)), "br")) ? xaAirTermArgs(wtm) : null);
    const vwOk = (
      (wni === 4n)
        ? (() => {
          const d0 = xaBeWasmGdDst(w0);
          const a0 = xaAirInstArgs(w0);
          return (
            al_truthy(d0)
              ? (
                al_equal((uc.get(d0) ?? null), 1n) &&
                (
                  al_equal(al_str(xaAirInstOp(w0)), "l.val.bits") &&
                  (
                    al_bool((xaListLen(a0) === 1n)) &&
                    (
                      al_eq(xaAirVOpTag(head(a0)), sym("var")) &&
                      (
                        al_equal(xaAirVOpArg1(head(a0)), sb) &&
                        (al_eq(xaAirVOpTag(nth(0n, asub)), sym("var")) && al_equal(xaAirVOpArg1(nth(0n, asub)), d0))
                      )
                    )
                  )
                )
              )
              : null
          );
        })()
        : (
          al_eq(xaAirVOpTag(nth(0n, asub)), sym("var")) &&
          al_equal((vbitsm.get(xaAirVOpArg1(nth(0n, asub))) ?? null), sb)
        )
    );
    if ((al_truthy(vwOk) &&
      al_truthy(dsub) &&
      al_truthy(dcall) &&
      al_truthy(dne) &&
      al_equal((uc.get(dsub) ?? null), 1n) &&
      al_equal((uc.get(dcall) ?? null), 1n) &&
      al_equal((uc.get(dne) ?? null), 1n) &&
      al_equal(al_str(xaAirInstOp(wsub)), "l.sub") &&
      (xaListLen(asub) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, asub)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, asub)), 5n) &&
      al_equal(al_str(xaAirInstOp(wcall)), "call.rt") &&
      (xaListLen(acall) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, acall)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, acall))), "rt_w1d_vec_writable") &&
      al_eq(xaAirVOpTag(nth(1n, acall)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, acall)), dsub) &&
      al_equal(al_str(xaAirInstOp(wne)), "l.ne") &&
      (xaListLen(ane) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, ane)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, ane)), dcall) &&
      al_eq(xaAirVOpTag(nth(1n, ane)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, ane)), 0n) &&
      (xaListLen(wta) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, wta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, wta)), dne) &&
      (nth(2n, nth(1n, wta)) === null) &&
      al_equal(nth(1n, nth(2n, wta)), bcNm) &&
      (nth(2n, nth(2n, wta)) === null))) {
      return nth(1n, nth(1n, wta));
    } else {
      return null;
    }
  }
}

/** Verify full `bw -> bcap -> bst -> jump j (sb [1])` body of a `strbuf-push-{byte,u16,u32,u64}` diamond; return `bcap-nm` or nil. */
// local
function xaBeWasmDmSbpushBody(bwNm: unknown, bcNm: unknown, k: unknown, sb: unknown, xv: unknown, j: unknown, ex: unknown, bmap: unknown, uc: unknown, icm: unknown, vbitsm: unknown, usarm: unknown, fixm: unknown): unknown {
  const jb = (bmap.get(j) ?? null);
  const jps = ((jb === null) ? null : xaAirBlkParams(jb));
  const jpOk = (
    (!(jb === null))
      ? (
        (ex === null)
          ? al_bool((xaListLen(jps) === 1n))
          : (
            (xaListLen(jps) === 2n)
              ? (al_equal(nth(1n, nth(1n, jps)), "i64") ? stringEqAt(head(nth(1n, jps)), 0n, "pwf_") : null)
              : null
          )
      )
      : null
  );
  const bcapNm = (al_truthy(jpOk) ? xaBeWasmDmSbpushOwn((bmap.get(bwNm) ?? null), bcNm, sb, uc, vbitsm) : null);
  const bc = ((bcapNm === null) ? null : (bmap.get(bcapNm) ?? null));
  const cni = (
    ((bc === null) ||
      pairp(xaAirBlkParams(bc)) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bc), "handler")))
      ? -1n
      : xaAirVNinsts(xaAirBlkInsts(bc))
  );
  const wantCni = ((k === 1n) ? 3n : 4n);
  if ((!(cni === wantCni))) {
    return null;
  } else {
    const cis = xaAirBlkInsts(bc);
    const c0 = xaAirVInstAt(cis, 0n);
    const c1 = xaAirVInstAt(cis, 1n);
    const nr = xaBeWasmGdDst(c0);
    const cap = xaBeWasmGdDst(c1);
    const a0 = xaAirInstArgs(c0);
    const a1 = xaAirInstArgs(c1);
    const ctm = xaAirBlkTerm(bc);
    const cta = (((!(ctm === null)) && al_equal(al_str(xaAirTermOp(ctm)), "br")) ? xaAirTermArgs(ctm) : null);
    const hdrOk = (
      al_truthy(nr)
        ? (
          al_truthy(cap)
            ? (
              al_equal((uc.get(cap) ?? null), 1n) &&
              (
                al_equal(al_str(xaAirInstOp(c0)), "l.load") &&
                (
                  al_bool((xaListLen(a0) === 3n)) &&
                  (
                    al_equal(xaAirVOpArg1(nth(0n, a0)), "i64") &&
                    (
                      al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
                      (
                        al_equal(xaAirVOpArg1(nth(1n, a0)), sb) &&
                        (
                          al_eq(xaAirVOpTag(nth(2n, a0)), sym("imm-i")) &&
                          (
                            al_equal(xaAirVOpArg1(nth(2n, a0)), 3n) &&
                            (
                              al_equal(al_str(xaAirInstOp(c1)), "l.load") &&
                              (
                                al_bool((xaListLen(a1) === 3n)) &&
                                (
                                  al_equal(xaAirVOpArg1(nth(0n, a1)), "i64") &&
                                  (
                                    al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
                                    (
                                      al_equal(xaAirVOpArg1(nth(1n, a1)), sb) &&
                                      (
                                        al_eq(xaAirVOpTag(nth(2n, a1)), sym("imm-i")) &&
                                        (
                                          al_equal(xaAirVOpArg1(nth(2n, a1)), 11n) &&
                                          (
                                            al_bool((xaListLen(cta) === 3n)) &&
                                            (
                                              al_eq(xaAirVOpTag(nth(0n, cta)), sym("var")) &&
                                              (
                                                al_bool((nth(2n, nth(1n, cta)) === null)) &&
                                                (al_equal(nth(1n, nth(2n, cta)), bcNm) && al_bool((nth(2n, nth(2n, cta)) === null)))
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
              )
            )
            : null
        )
        : null
    );
    const capRes = ((!al_truthy(hdrOk)) ? null : ((k === 1n) ? (() => {
      const c2 = xaAirVInstAt(cis, 2n);
      const cc = xaBeWasmGdDst(c2);
      const a2 = xaAirInstArgs(c2);
      if ((al_truthy(cc) &&
        al_equal((uc.get(cc) ?? null), 1n) &&
        al_equal(xaAirVOpArg1(nth(0n, cta)), cc) &&
        al_equal(al_str(xaAirInstOp(c2)), "l.ult") &&
        (xaListLen(a2) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, a2)), nr) &&
        al_eq(xaAirVOpTag(nth(1n, a2)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(1n, a2)), cap))) {
        return cons(true, null);
      } else {
        return null;
      }
    })() : (() => {
      const c2 = xaAirVInstAt(cis, 2n);
      const c3 = xaAirVInstAt(cis, 3n);
      const endr = xaBeWasmGdDst(c2);
      const cc = xaBeWasmGdDst(c3);
      const a2 = xaAirInstArgs(c2);
      const a3 = xaAirInstArgs(c3);
      if ((al_truthy(endr) &&
        al_truthy(cc) &&
        al_equal((uc.get(cc) ?? null), 1n) &&
        al_equal(xaAirVOpArg1(nth(0n, cta)), cc) &&
        al_equal(al_str(xaAirInstOp(c2)), "l.add") &&
        (xaListLen(a2) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, a2)), nr) &&
        al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, a2)), k) &&
        al_equal(al_str(xaAirInstOp(c3)), "l.ule") &&
        (xaListLen(a3) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a3)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, a3)), endr) &&
        al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(1n, a3)), cap))) {
        return cons(true, endr);
      } else {
        return null;
      }
    })()));
    if (((!(capRes === null)) &&
      al_truthy(xaBeWasmDmSbpushStoreP((bmap.get(nth(1n, nth(1n, cta))) ?? null), sb, xv, nr, tail(capRes), k, j, ex, uc, icm, vbitsm, usarm, fixm)))) {
      return bcapNm;
    } else {
      return null;
    }
  }
}

/** True when `i0`/`i1` are `sv = l.tc.load sandbox; cv = l.ne sv 2` with `cv == cn` and single uses. */
// local
function xaBeWasmDmSandboxPairP(i0: unknown, i1: unknown, cn: unknown, uc: unknown): unknown {
  const sv = xaBeWasmGdDst(i0);
  const cv = xaBeWasmGdDst(i1);
  const a0 = xaAirInstArgs(i0);
  const a1 = xaAirInstArgs(i1);
  return (
    al_truthy(sv)
      ? (
        al_truthy(cv)
          ? (
            al_equal(cv, cn) &&
            (
              al_equal((uc.get(sv) ?? null), 1n) &&
              (
                al_equal((uc.get(cv) ?? null), 1n) &&
                (
                  al_equal(al_str(xaAirInstOp(i0)), "l.tc.load") &&
                  (
                    al_bool((xaListLen(a0) === 2n)) &&
                    (
                      al_equal(xaAirVOpArg1(nth(0n, a0)), "i64") &&
                      (
                        al_eq(xaAirVOpTag(nth(1n, a0)), sym("imm-sym")) &&
                        (
                          al_equal(al_str(xaAirVOpArg1(nth(1n, a0))), "sandbox") &&
                          (
                            al_equal(al_str(xaAirInstOp(i1)), "l.ne") &&
                            (
                              al_bool((xaListLen(a1) === 2n)) &&
                              (
                                al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
                                (
                                  al_equal(xaAirVOpArg1(nth(0n, a1)), sv) &&
                                  (al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, a1)), 2n))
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
          : null
      )
      : null
  );
}

/** Match direct `(l.tc.load sandbox; l.ne 2; br bw bc)` or `pwf` `(l.eq pwf_* 0; br pwfb bcap)` strbuf-push diamond. */
// local
function xaBeWasmDmMatchSbpush(insts: unknown, ni: unknown, cn: unknown, t1: unknown, f1: unknown, bmap: unknown, uc: unknown, icm: unknown, vbitsm: unknown, usarm: unknown, fixm: unknown): unknown {
  const rtj = xaBeWasmDmRtJump((bmap.get(f1) ?? null), uc);
  const k1 = ((rtj === null) ? 0n : xaBeWasmDmSbpushWidth(nth(0n, rtj)));
  if (((ni >= 2n) &&
    (k1 > 0n) &&
    (xaListLen(nth(1n, rtj)) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, nth(1n, rtj))), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, nth(1n, rtj))), sym("var")) &&
    al_truthy(xaBeWasmDmSandboxPairP(xaAirVInstAt(insts, al_wrap((ni - 2n))), xaAirVInstAt(insts, al_wrap((ni - 1n))), cn, uc)) &&
    (!(xaBeWasmDmSbpushBody(t1, f1, k1, xaAirVOpArg1(nth(0n, nth(1n, rtj))), xaAirVOpArg1(nth(1n, nth(1n, rtj))), nth(2n, rtj), nth(3n, rtj), bmap, uc, icm, vbitsm, usarm, fixm) === null)))) {
    return cons(2n, rtj);
  } else if (((ni >= 1n) &&
    al_truthy((() => {
      const i0 = xaAirVInstAt(insts, al_wrap((ni - 1n)));
      const pv = xaBeWasmGdDst(i0);
      const a0 = xaAirInstArgs(i0);
      const pwfb = (bmap.get(t1) ?? null);
      return (
        al_truthy(pv)
          ? (
            al_equal(pv, cn)
              ? (
                al_equal((uc.get(pv) ?? null), 1n)
                  ? (
                    al_equal(al_str(xaAirInstOp(i0)), "l.eq")
                      ? (
                        (xaListLen(a0) === 2n)
                          ? (
                            al_eq(xaAirVOpTag(nth(0n, a0)), sym("var"))
                              ? (
                                al_truthy(stringEqAt(xaAirVOpArg1(nth(0n, a0)), 0n, "pwf_"))
                                  ? (
                                    al_eq(xaAirVOpTag(nth(1n, a0)), sym("imm-i")) &&
                                    (
                                      al_equal(xaAirVOpArg1(nth(1n, a0)), 0n) &&
                                      (
                                        al_bool((!(pwfb === null))) &&
                                        (
                                          al_bool((xaAirBlkParams(pwfb) === null)) &&
                                          (
                                            al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(pwfb), "handler"))))) &&
                                            (
                                              al_bool((xaAirVNinsts(xaAirBlkInsts(pwfb)) === 2n)) &&
                                              (
                                                al_bool((!(xaAirBlkTerm(pwfb) === null))) &&
                                                al_equal(al_str(xaAirTermOp(xaAirBlkTerm(pwfb))), "br")
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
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
    })()))) {
    const pwfb = (bmap.get(t1) ?? null);
    const pta = xaAirTermArgs(xaAirBlkTerm(pwfb));
    const p0 = xaAirVInstAt(xaAirBlkInsts(pwfb), 0n);
    const p1 = xaAirVInstAt(xaAirBlkInsts(pwfb), 1n);
    const pcn = (
      ((xaListLen(pta) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, pta)), sym("var")) &&
        (nth(2n, nth(1n, pta)) === null) &&
        (nth(2n, nth(2n, pta)) === null))
        ? xaAirVOpArg1(nth(0n, pta))
        : null
    );
    const rtj2 = ((pcn === null) ? null : xaBeWasmDmRtJump((bmap.get(nth(1n, nth(2n, pta))) ?? null), uc));
    const k2 = ((rtj2 === null) ? 0n : xaBeWasmDmSbpushWidth(nth(0n, rtj2)));
    if (((k2 > 0n) &&
      (xaListLen(nth(1n, rtj2)) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, nth(1n, rtj2))), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, nth(1n, rtj2))), sym("var")) &&
      al_truthy(xaBeWasmDmSandboxPairP(p0, p1, pcn, uc)) &&
      al_equal(xaBeWasmDmSbpushBody(nth(1n, nth(1n, pta)), nth(1n, nth(2n, pta)), k2, xaAirVOpArg1(nth(0n, nth(1n, rtj2))), xaAirVOpArg1(nth(1n, nth(1n, rtj2))), nth(2n, rtj2), nth(3n, rtj2), bmap, uc, icm, vbitsm, usarm, fixm), f1))) {
      return cons(1n, rtj2);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Verify bounds-check block `bt` (`lr = l.load i64 v 3; bc = (k < lr); br bc load_blk trap_bounds`) for exact index `k >= 0`. */
// local
function xaBeWasmDmBoundsBlkP(bt: unknown, v: unknown, k: unknown, j: unknown, bmap: unknown, uc: unknown): unknown {
  if (((bt === null) ||
    pairp(xaAirBlkParams(bt)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bt), "handler")) ||
    (!(xaAirVNinsts(xaAirBlkInsts(bt)) === 2n)))) {
    return null;
  } else {
    const bis = xaAirBlkInsts(bt);
    const b0 = xaAirVInstAt(bis, 0n);
    const b1 = xaAirVInstAt(bis, 1n);
    const lr = xaBeWasmGdDst(b0);
    const bc = xaBeWasmGdDst(b1);
    const a0 = xaAirInstArgs(b0);
    const a1 = xaAirInstArgs(b1);
    const op1 = al_str(xaAirInstOp(b1));
    const cmpOk = (
      al_bool((xaListLen(a1) === 2n)) &&
      (
        (
          (al_equal(op1, "l.ult") || al_equal(op1, "l.lt")) &&
          (
            al_eq(xaAirVOpTag(nth(0n, a1)), sym("imm-i")) &&
            (
              al_equal(xaAirVOpArg1(nth(0n, a1)), k) &&
              (al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) && al_equal(xaAirVOpArg1(nth(1n, a1)), lr))
            )
          )
        ) ||
        (
          (al_equal(op1, "l.ugt") || al_equal(op1, "l.gt")) &&
          (
            al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
            (
              al_equal(xaAirVOpArg1(nth(0n, a1)), lr) &&
              (al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, a1)), k))
            )
          )
        )
      )
    );
    const btm = xaAirBlkTerm(bt);
    const bta = (((!(btm === null)) && al_equal(al_str(xaAirTermOp(btm)), "br")) ? xaAirTermArgs(btm) : null);
    const lj1 = (
      ((xaListLen(bta) === 3n) &&
        (nth(2n, nth(1n, bta)) === null) &&
        (nth(2n, nth(2n, bta)) === null))
        ? xaBeWasmDmLoadJump((bmap.get(nth(1n, nth(1n, bta))) ?? null), uc)
        : null
    );
    const eb = ((lj1 === null) ? null : (bmap.get(nth(1n, nth(2n, bta))) ?? null));
    return (
      al_truthy(lr)
        ? (
          al_truthy(bc)
            ? (
              al_truthy(cmpOk)
                ? (
                  al_equal((uc.get(lr) ?? null), 1n) &&
                  (
                    al_equal((uc.get(bc) ?? null), 1n) &&
                    (
                      al_equal(al_str(xaAirInstOp(b0)), "l.load") &&
                      (
                        al_bool((xaListLen(a0) === 3n)) &&
                        (
                          al_equal(xaAirVOpArg1(nth(0n, a0)), "i64") &&
                          (
                            al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
                            (
                              al_equal(xaAirVOpArg1(nth(1n, a0)), v) &&
                              (
                                al_eq(xaAirVOpTag(nth(2n, a0)), sym("imm-i")) &&
                                (
                                  al_equal(xaAirVOpArg1(nth(2n, a0)), 3n) &&
                                  (
                                    al_eq(xaAirVOpTag(nth(0n, bta)), sym("var")) &&
                                    (
                                      al_equal(xaAirVOpArg1(nth(0n, bta)), bc) &&
                                      (
                                        al_bool((!(lj1 === null))) &&
                                        (
                                          al_equal(nth(0n, lj1), v) &&
                                          (
                                            al_equal(nth(1n, lj1), al_wrap((11n + al_wrap((8n * k))))) &&
                                            (
                                              al_equal(nth(2n, lj1), j) &&
                                              (
                                                al_bool((!(eb === null))) &&
                                                (
                                                  al_bool((xaAirBlkParams(eb) === null)) &&
                                                  (
                                                    al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(eb), "handler"))))) &&
                                                    (
                                                      al_bool((xaAirVNinsts(xaAirBlkInsts(eb)) === 0n)) &&
                                                      (
                                                        al_bool((!(xaAirBlkTerm(eb) === null))) &&
                                                        (
                                                          al_equal(al_str(xaAirTermOp(xaAirBlkTerm(eb))), "trap") &&
                                                          (
                                                            al_bool((xaListLen(xaAirTermArgs(xaAirBlkTerm(eb))) === 1n)) &&
                                                            al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(xaAirBlkTerm(eb))))), "bounds")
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
                          )
                        )
                      )
                    )
                  )
                )
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Verify `b120 -> b152 -> {braw-nm, bc-nm}` raw-struct subtag dispatch on `sv`; return `braw-nm` or nil. */
// local
function xaBeWasmDmRawSubChain(f1: unknown, sv: unknown, bcNm: unknown, bmap: unknown, uc: unknown): unknown {
  const m120 = xaBeWasmDmEqBr((bmap.get(f1) ?? null), sv, 120n, uc);
  if ((m120 === null)) {
    return null;
  } else {
    const brawNm = nth(1n, m120);
    const m152 = xaBeWasmDmEqBr((bmap.get(nth(2n, m120)) ?? null), sv, 152n, uc);
    if (((!(m152 === null)) && al_equal(nth(1n, m152), brawNm) && al_equal(nth(2n, m152), bcNm))) {
      return brawNm;
    } else {
      return null;
    }
  }
}

/** Match full `tag==5 -> sub==104[/120/152] -> [bounds] -> load` vs `cold rt_b_vec_ref` / `rt_b_vec_len`; return `(list rnm args j nil)` or nil. */
// local
function xaBeWasmDmMatchTag5Vec(v: unknown, bsubNm: unknown, bcNm: unknown, bmap: unknown, uc: unknown, icm: unknown): unknown {
  const rtj = xaBeWasmDmRtJump((bmap.get(bcNm) ?? null), uc);
  const rnm = ((rtj === null) ? "" : nth(0n, rtj));
  const ra = ((rtj === null) ? null : nth(1n, rtj));
  const j = ((rtj === null) ? null : nth(2n, rtj));
  const bsub = (bmap.get(bsubNm) ?? null);
  if (((rtj === null) ||
    (!(nth(3n, rtj) === null)) ||
    (bsub === null) ||
    pairp(xaAirBlkParams(bsub)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bsub), "handler")) ||
    (!(xaAirVNinsts(xaAirBlkInsts(bsub)) === 3n)) ||
    (xaAirBlkTerm(bsub) === null) ||
    (!(al_equal(al_str(xaAirTermOp(xaAirBlkTerm(bsub))), "br"))) ||
    (!pairp(ra)) ||
    (!(al_eq(xaAirVOpTag(head(ra)), sym("var")))) ||
    (!(al_equal(xaAirVOpArg1(head(ra)), v))))) {
    return null;
  } else {
    const is = xaAirBlkInsts(bsub);
    const ta = xaAirTermArgs(xaAirBlkTerm(bsub));
    const i0 = xaAirVInstAt(is, 0n);
    const i1 = xaAirVInstAt(is, 1n);
    const i2 = xaAirVInstAt(is, 2n);
    const hv = xaBeWasmGdDst(i0);
    const sv = xaBeWasmGdDst(i1);
    const c1 = xaBeWasmGdDst(i2);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    const okHdr = (
      al_truthy(hv)
        ? (
          al_truthy(sv)
            ? (
              al_truthy(c1)
                ? (
                  al_equal((uc.get(c1) ?? null), 1n) &&
                  (
                    al_equal(al_str(xaAirInstOp(i0)), "l.load") &&
                    (
                      al_bool((xaListLen(a0) === 3n)) &&
                      (
                        al_equal(xaAirVOpArg1(nth(0n, a0)), "i64") &&
                        (
                          al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
                          (
                            al_equal(xaAirVOpArg1(nth(1n, a0)), v) &&
                            (
                              al_eq(xaAirVOpTag(nth(2n, a0)), sym("imm-i")) &&
                              (
                                al_equal(xaAirVOpArg1(nth(2n, a0)), -5n) &&
                                (
                                  al_equal(al_str(xaAirInstOp(i1)), "l.and") &&
                                  (
                                    al_bool((xaListLen(a1) === 2n)) &&
                                    (
                                      al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
                                      (
                                        al_equal(xaAirVOpArg1(nth(0n, a1)), hv) &&
                                        (
                                          al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) &&
                                          (
                                            al_equal(xaAirVOpArg1(nth(1n, a1)), 248n) &&
                                            (
                                              al_equal(al_str(xaAirInstOp(i2)), "l.eq") &&
                                              (
                                                al_bool((xaListLen(a2) === 2n)) &&
                                                (
                                                  al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
                                                  (
                                                    al_equal(xaAirVOpArg1(nth(0n, a2)), sv) &&
                                                    (
                                                      al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")) &&
                                                      (
                                                        al_equal(xaAirVOpArg1(nth(1n, a2)), 104n) &&
                                                        (
                                                          al_bool((xaListLen(ta) === 3n)) &&
                                                          (
                                                            al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
                                                            (
                                                              al_equal(xaAirVOpArg1(nth(0n, ta)), c1) &&
                                                              (al_bool((nth(2n, nth(1n, ta)) === null)) && al_bool((nth(2n, nth(2n, ta)) === null)))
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
                            )
                          )
                        )
                      )
                    )
                  )
                )
                : null
            )
            : null
        )
        : null
    );
    const t1 = (al_truthy(okHdr) ? nth(1n, nth(1n, ta)) : null);
    const f1 = (al_truthy(okHdr) ? nth(1n, nth(2n, ta)) : null);
    if ((!al_truthy(okHdr))) {
      return null;
    } else if ((al_equal(rnm, "rt_b_vec_len") &&
      (xaListLen(ra) === 1n) &&
      al_equal((uc.get(hv) ?? null), 2n) &&
      al_equal((uc.get(sv) ?? null), 3n))) {
      const brawNm = xaBeWasmDmRawSubChain(f1, sv, bcNm, bmap, uc);
      if (((!(brawNm === null)) &&
        al_truthy(xaBeWasmDmVeclenArmsP((bmap.get(t1) ?? null), (bmap.get(brawNm) ?? null), v, hv, j, uc)))) {
        return rtj;
      } else {
        return null;
      }
    } else if ((al_equal(rnm, "rt_b_vec_ref") &&
      (xaListLen(ra) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, ra)), sym("var")))) {
      const k0 = (icm.get(xaAirVOpArg1(nth(1n, ra))) ?? null);
      const k = (((!(k0 === null)) && (k0 >= 0n)) ? k0 : null);
      const bt = (bmap.get(t1) ?? null);
      const lj0 = ((k === null) ? null : xaBeWasmDmLoadJump(bt, uc));
      const tOk = (
        (!(k === null))
          ? (
            ((!(lj0 === null)) &&
              al_equal(nth(0n, lj0), v) &&
              al_equal(nth(1n, lj0), al_wrap((11n + al_wrap((8n * k))))) &&
              al_equal(nth(2n, lj0), j))
              ? true
              : xaBeWasmDmBoundsBlkP(bt, v, k, j, bmap, uc)
          )
          : null
      );
      if ((!al_truthy(tOk))) {
        return null;
      } else if ((al_equal(f1, bcNm) && al_equal((uc.get(hv) ?? null), 1n) && al_equal((uc.get(sv) ?? null), 1n))) {
        if ((k === 1n)) {
          return ["rt_wasm_vref1", [head(ra)], j, null];
        } else {
          return rtj;
        }
      } else if (((k === 0n) && al_equal((uc.get(hv) ?? null), 1n) && al_equal((uc.get(sv) ?? null), 3n))) {
        const brawNm = xaBeWasmDmRawSubChain(f1, sv, bcNm, bmap, uc);
        const ljr = ((brawNm === null) ? null : xaBeWasmDmLoadJump((bmap.get(brawNm) ?? null), uc));
        if (((!(ljr === null)) &&
          al_equal(nth(0n, ljr), v) &&
          al_equal(nth(1n, ljr), 3n) &&
          al_equal(nth(2n, ljr), j))) {
          return rtj;
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Prefix length before `cn`: drops a trailing single-use `(= (cn b1) (l.eq sv 104))` left by AIR-L local-b1 GVN. */
// local
function xaBeWasmDmTrimCn(insts: unknown, ni: unknown, cn: unknown, uc: unknown): unknown {
  if (((ni >= 1n) &&
    al_equal(xaBeWasmGdDst(xaAirVInstAt(insts, al_wrap((ni - 1n)))), cn) &&
    al_equal((uc.get(cn) ?? null), 1n))) {
    return al_wrap((ni - 1n));
  } else {
    return ni;
  }
}

/** Construct rewritten block ending with `(= (rv val) (call.rt (sym rnm) args...))` and `(jump (blk-ref j (rv . extra)))`. */
// local
function xaBeWasmDmMkBlk(b: unknown, p0: unknown, rv: unknown, rnm: unknown, args: unknown, j: unknown, ex: unknown, tsrc: unknown): unknown {
  const p1 = cons(xaAirMkInst([[rv, "val"]], "call.rt", cons([sym("imm-sym"), rnm], args), null, tsrc, null), p0);
  return xaAirMkBlk(
    xaAirBlkId(b),
    xaAirBlkName(b),
    xaAirBlkParams(b),
    xaAirListToVec(reverse(p1)),
    xaAirMkTerm("jump", [[sym("blk-ref"), j, cons([sym("var"), rv], ex)]], tsrc, null),
    xaAirBlkAttrs(b)
  );
}

/** Pass 1 of diamond outlining: collapse fast `vref`/`vref0`, full `vec-ref`/`vec-len`, and `strbuf-push-*` diamonds. */
// local
function xaBeWasmDmPass1(blks: unknown, bi: unknown, nb: unknown, bmap: unknown, uc: unknown, icm: unknown, s104m: unknown, vbitsm: unknown, usarm: unknown, fixm: unknown, vt: unknown, nid: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return [xaAirListToVec(reverse(acc)), vt, nid];
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const ni = xaAirVNinsts(insts);
    const tm = xaAirBlkTerm(b);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    const brOk = (
      al_bool((xaListLen(ta) === 3n)) &&
      (
        al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
        (al_bool((nth(2n, nth(1n, ta)) === null)) && al_bool((nth(2n, nth(2n, ta)) === null)))
      )
    );
    const cn = (al_truthy(brOk) ? xaAirVOpArg1(nth(0n, ta)) : null);
    const t1 = (al_truthy(brOk) ? nth(1n, nth(1n, ta)) : null);
    const f1 = (al_truthy(brOk) ? nth(1n, nth(2n, ta)) : null);
    const tsrc = ((tm === null) ? null : xaAirTermSrc(tm));
    const sbm = (
      al_truthy(brOk)
        ? xaBeWasmDmMatchSbpush(insts, ni, cn, t1, f1, bmap, uc, icm, vbitsm, usarm, fixm)
        : null
    );
    const tt = ((al_truthy(brOk) && (sbm === null)) ? xaBeWasmGdTagTail(insts, ni) : null);
    const t5m = (
      ((!(tt === null)) && al_equal(nth(3n, tt), cn) && (nth(4n, tt) === 5n))
        ? xaBeWasmDmMatchTag5Vec(nth(0n, tt), t1, f1, bmap, uc, icm)
        : null
    );
    const lj1 = (
      (al_truthy(brOk) && (sbm === null) && (t5m === null))
        ? xaBeWasmDmLoadJump((bmap.get(t1) ?? null), uc)
        : null
    );
    const rtj = ((!(lj1 === null)) ? xaBeWasmDmRtJump((bmap.get(f1) ?? null), uc) : null);
    const lj2 = (((!(lj1 === null)) && (rtj === null)) ? xaBeWasmDmLoadJump((bmap.get(f1) ?? null), uc) : null);
    const fr = xaBeWasmGdFresh("__wdm_", vt, uc, nid);
    const rv = head(fr);
    const nid1 = tail(fr);
    if ((!(sbm === null))) {
      return xaBeWasmDmPass1(blks, al_wrap((bi + 1n)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, mapPut(vt, rv, [rv, "val", null]), nid1, cons(
        xaBeWasmDmMkBlk(b, xaBeWasmGdPrefixRev(insts, 0n, al_wrap((ni - nth(0n, sbm))), null), rv, nth(1n, sbm), nth(2n, sbm), nth(3n, sbm), nth(4n, sbm), tsrc),
        acc
      ));
    } else if ((!(t5m === null))) {
      const p0 = xaBeWasmGdKeepTail(
        insts,
        ni,
        nth(1n, tt),
        nth(2n, tt),
        nth(3n, tt),
        uc,
        xaBeWasmGdPrefixRev(insts, 0n, al_wrap((ni - 3n)), null)
      );
      return xaBeWasmDmPass1(blks, al_wrap((bi + 1n)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, mapPut(vt, rv, [rv, "val", null]), nid1, cons(xaBeWasmDmMkBlk(b, p0, rv, nth(0n, t5m), nth(1n, t5m), nth(2n, t5m), null, tsrc), acc));
    } else if (((!(lj1 === null)) &&
      (!(rtj === null)) &&
      (nth(3n, rtj) === null) &&
      al_equal((s104m.get(cn) ?? null), nth(0n, lj1)) &&
      al_equal(nth(0n, rtj), "rt_b_vec_ref") &&
      (xaListLen(nth(1n, rtj)) === 2n) &&
      al_eq(xaAirVOpTag(head(nth(1n, rtj))), sym("var")) &&
      al_equal(xaAirVOpArg1(head(nth(1n, rtj))), nth(0n, lj1)) &&
      al_equal(nth(2n, rtj), nth(2n, lj1)) &&
      al_eq(xaAirVOpTag(nth(1n, nth(1n, rtj))), sym("var")) &&
      al_truthy((() => {
        const k = (icm.get(xaAirVOpArg1(nth(1n, nth(1n, rtj)))) ?? null);
        return (
          al_bool((!(k === null))) &&
          (al_bool((k >= 1n)) && al_equal(nth(1n, lj1), al_wrap((11n + al_wrap((8n * k))))))
        );
      })()))) {
      const k = (icm.get(xaAirVOpArg1(nth(1n, nth(1n, rtj)))) ?? null);
      return xaBeWasmDmPass1(blks, al_wrap((bi + 1n)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, mapPut(vt, rv, [rv, "val", null]), nid1, cons(
        xaBeWasmDmMkBlk(b, xaBeWasmGdPrefixRev(insts, 0n, xaBeWasmDmTrimCn(insts, ni, cn, uc), null), rv, ((k === 1n) ? "rt_wasm_vref1" : "rt_b_vec_ref"), ((k === 1n) ? [head(nth(1n, rtj))] : nth(1n, rtj)), nth(2n, lj1), null, tsrc),
        acc
      ));
    } else if (((!(lj1 === null)) &&
      (!(lj2 === null)) &&
      al_equal(nth(0n, lj1), (s104m.get(cn) ?? null)) &&
      al_equal(nth(0n, lj2), nth(0n, lj1)) &&
      al_equal(nth(2n, lj1), nth(2n, lj2)) &&
      al_equal(nth(1n, lj1), 11n) &&
      al_equal(nth(1n, lj2), 3n))) {
      return xaBeWasmDmPass1(blks, al_wrap((bi + 1n)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, mapPut(vt, rv, [rv, "val", null]), nid1, cons(
        xaBeWasmDmMkBlk(b, xaBeWasmGdPrefixRev(insts, 0n, xaBeWasmDmTrimCn(insts, ni, cn, uc), null), rv, "rt_wasm_vref0", [[sym("var"), nth(0n, lj1)]], nth(2n, lj1), null, tsrc),
        acc
      ));
    } else {
      return xaBeWasmDmPass1(blks, al_wrap((bi + 1n)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, vt, nid, cons(b, acc));
    }
  }
}

/** Pass 2 of diamond outlining: collapse known-vec `sub == 104` `vec-len` diamonds once `is104` has no external uses. */
// local
function xaBeWasmDmPass2(blks: unknown, bi: unknown, nb: unknown, entry: unknown, bmap: unknown, uc: unknown, inCnt: unknown, vt: unknown, nid: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return [xaAirListToVec(reverse(acc)), vt, nid];
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const ni = xaAirVNinsts(insts);
    const tm = xaAirBlkTerm(b);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    const hit = (
      ((ni >= 3n) &&
        (xaListLen(ta) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
        (nth(2n, nth(1n, ta)) === null) &&
        (nth(2n, nth(2n, ta)) === null))
        ? (() => {
          const i0 = xaAirVInstAt(insts, al_wrap((ni - 3n)));
          const i1 = xaAirVInstAt(insts, al_wrap((ni - 2n)));
          const i2 = xaAirVInstAt(insts, al_wrap((ni - 1n)));
          const hv = xaBeWasmGdDst(i0);
          const sv = xaBeWasmGdDst(i1);
          const c1 = xaBeWasmGdDst(i2);
          const a0 = xaAirInstArgs(i0);
          const a1 = xaAirInstArgs(i1);
          const a2 = xaAirInstArgs(i2);
          const brawNm = nth(1n, nth(2n, ta));
          const b104 = (bmap.get(nth(1n, nth(1n, ta))) ?? null);
          const braw = (bmap.get(brawNm) ?? null);
          const j = (
            ((!(b104 === null)) &&
              (!(xaAirBlkTerm(b104) === null)) &&
              al_equal(al_str(xaAirTermOp(xaAirBlkTerm(b104))), "jump"))
              ? nth(1n, head(xaAirTermArgs(xaAirBlkTerm(b104))))
              : null
          );
          if ((al_truthy(hv) &&
            al_truthy(sv) &&
            al_truthy(c1) &&
            al_truthy(j) &&
            al_equal(xaAirVOpArg1(nth(0n, ta)), c1) &&
            (!(al_equal(brawNm, entry))) &&
            al_equal((inCnt.get(brawNm) ?? null), 1n) &&
            al_equal((uc.get(hv) ?? null), 2n) &&
            al_equal((uc.get(sv) ?? null), 1n) &&
            al_equal((uc.get(c1) ?? null), 1n) &&
            al_equal(al_str(xaAirInstOp(i0)), "l.load") &&
            (xaListLen(a0) === 3n) &&
            al_equal(xaAirVOpArg1(nth(0n, a0)), "i64") &&
            al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
            al_eq(xaAirVOpTag(nth(2n, a0)), sym("imm-i")) &&
            al_equal(xaAirVOpArg1(nth(2n, a0)), -5n) &&
            al_equal(al_str(xaAirInstOp(i1)), "l.and") &&
            (xaListLen(a1) === 2n) &&
            al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, a1)), hv) &&
            al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) &&
            al_equal(xaAirVOpArg1(nth(1n, a1)), 248n) &&
            al_equal(al_str(xaAirInstOp(i2)), "l.eq") &&
            (xaListLen(a2) === 2n) &&
            al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, a2)), sv) &&
            al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")) &&
            al_equal(xaAirVOpArg1(nth(1n, a2)), 104n) &&
            al_truthy(xaBeWasmDmVeclenArmsP(b104, braw, xaAirVOpArg1(nth(1n, a0)), hv, j, uc)))) {
            return cons(xaAirVOpArg1(nth(1n, a0)), j);
          } else {
            return null;
          }
        })()
        : null
    );
    if ((!(hit === null))) {
      const fr = xaBeWasmGdFresh("__wdm_", vt, uc, nid);
      const rv = head(fr);
      return xaBeWasmDmPass2(blks, al_wrap((bi + 1n)), nb, entry, bmap, uc, inCnt, mapPut(vt, rv, [rv, "val", null]), tail(fr), cons(
        xaBeWasmDmMkBlk(b, xaBeWasmGdPrefixRev(insts, 0n, al_wrap((ni - 3n)), null), rv, "rt_b_vec_len", [[sym("var"), head(hit)]], tail(hit), null, xaAirTermSrc(tm)),
        acc
      ));
    } else {
      return xaBeWasmDmPass2(blks, al_wrap((bi + 1n)), nb, entry, bmap, uc, inCnt, vt, nid, cons(b, acc));
    }
  }
}

/** Apply compact Wasm32 fast/slow diamond outlining across all functions in `fns`. */
export function xaBeWasmDietDiamondsFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const blks0 = xaAirFnBlocks(fn);
    const nb = xaAirVNblks(blks0);
    return xaBeWasmDietDiamondsFns(tail(fns), cons(
      (
        (nb <= 1n)
          ? fn
          : (() => {
            const sc0 = xaBeWasmGdScanBlks(blks0, 0n, nb, new Map(), new Map());
            const dm0 = xaBeWasmDmScanBlks(blks0, 0n, nb, new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map());
            const vt0 = (() => {
              const v = xaAirFnValtbl(fn);
              if ((v === null)) {
                return new Map();
              } else {
                return v;
              }
            })();
            const r1 = xaBeWasmDmPass1(blks0, 0n, nb, head(sc0), tail(sc0), nth(0n, dm0), nth(3n, dm0), nth(4n, dm0), nth(5n, dm0), nth(6n, dm0), vt0, 0n, null);
            const blks1 = nth(0n, r1);
            const sc1 = xaBeWasmGdScanBlks(blks1, 0n, nb, new Map(), new Map());
            const in1 = xaBeWasmGdPredCounts(blks1, 0n, nb, new Map());
            const entry = xaAirBlkName(xaAirVBlkAt(blks1, 0n));
            const r2 = xaBeWasmDmPass2(blks1, 0n, nb, entry, head(sc1), tail(sc1), in1, nth(1n, r1), nth(2n, r1), null);
            return xaAirMkFn(
              xaAirFnName(fn),
              xaAirFnParams(fn),
              xaAirFnRets(fn),
              xaAirFnEffects(fn),
              xaAirFnCaps(fn),
              nth(0n, r2),
              nth(1n, r2),
              xaAirFnValord(fn),
              xaAirFnBlkidx(fn),
              xaAirFnAttrs(fn)
            );
          })()
      ),
      acc
    ));
  }
}

/** Merge linear jump chain starting from `head-b` (currently at `cur-b`) into `(cons merged-blk consumed-set)`. */
// local
function xaBeWasmGdMergeChain(headB: unknown, curB: unknown, entry: unknown, bmap: unknown, inCnt: unknown, emitted: unknown, consumed: unknown, irev: unknown): unknown {
  const tm = xaAirBlkTerm(curB);
  const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "jump")) ? xaAirTermArgs(tm) : null);
  const tn = (
    ((xaListLen(ta) === 1n) &&
      al_eq(head(head(ta)), sym("blk-ref")) &&
      (nth(2n, head(ta)) === null))
      ? nth(1n, head(ta))
      : null
  );
  const tb = (
    ((!(tn === null)) &&
      (!(al_equal(tn, entry))) &&
      (!(al_equal(tn, xaAirBlkName(curB)))) &&
      (!(al_equal(tn, xaAirBlkName(headB)))) &&
      ((emitted.get(tn) ?? null) === null) &&
      ((consumed.get(tn) ?? null) === null) &&
      al_equal((inCnt.get(tn) ?? null), 1n))
      ? (bmap.get(tn) ?? null)
      : null
  );
  if (((!(tb === null)) &&
    (xaAirBlkParams(tb) === null) &&
    (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(tb), "handler")))))) {
    const tis = xaAirBlkInsts(tb);
    const irev1 = xaBeWasmGdPrefixRev(tis, 0n, xaAirVNinsts(tis), irev);
    return xaBeWasmGdMergeChain(headB, tb, entry, bmap, inCnt, emitted, mapPut(consumed, tn, true), irev1);
  } else {
    return cons(
      xaAirMkBlk(
        xaAirBlkId(headB),
        xaAirBlkName(headB),
        xaAirBlkParams(headB),
        xaAirListToVec(reverse(irev)),
        tm,
        xaAirBlkAttrs(headB)
      ),
      consumed
    );
  }
}

/** Filter `blks[bi..nb-1]` to reachable non-consumed blocks and merge single-predecessor jump chains. */
export function xaBeWasmGdPruneMerge(blks: unknown, bi: unknown, nb: unknown, entry: unknown, reach: unknown, bmap: unknown, inCnt: unknown, emitted: unknown, consumed: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    if ((((reach.get(bn) ?? null) === null) || (!((consumed.get(bn) ?? null) === null)))) {
      return xaBeWasmGdPruneMerge(blks, al_wrap((bi + 1n)), nb, entry, reach, bmap, inCnt, emitted, consumed, acc);
    } else {
      const is = xaAirBlkInsts(b);
      const pr = xaBeWasmGdMergeChain(b, b, entry, bmap, inCnt, mapPut(emitted, bn, true), consumed, xaBeWasmGdPrefixRev(is, 0n, xaAirVNinsts(is), null));
      return xaBeWasmGdPruneMerge(blks, al_wrap((bi + 1n)), nb, entry, reach, bmap, inCnt, mapPut(emitted, bn, true), tail(pr), cons(head(pr), acc));
    }
  }
}

/** True when no other loop header in `hs` lies strictly inside `(lh, le]`. */
export function xaBeWasmLhInnermostP(hs: unknown, lh: unknown, le: unknown): unknown {
  if ((hs === null)) {
    return true;
  } else if (((head(hs) > lh) && (head(hs) <= le))) {
    return null;
  } else {
    return xaBeWasmLhInnermostP(tail(hs), lh, le);
  }
}

/** Try to match a fused 2x128-bit `v.load`/`v.store` pair at `(bi, ii)` against loop counter `iv-nm`, updating `cands`. */
export function xaBeWasmLhMatchVpair(insts: unknown, ii: unknown, n: unknown, bi: unknown, isBody: unknown, ivNm: unknown, defs: unknown, hpm: unknown, invMap: unknown, valtbl: unknown, aff: unknown, sar3: unknown, vpPos: unknown, cands: unknown): unknown {
  const key = al_wrap((al_wrap((bi * 4294967296n)) + ii));
  if (((al_wrap((ii + 1n)) >= n) || (vpPos === null) || ((vpPos.get(key) ?? null) === null))) {
    return null;
  } else {
    const ins0 = xaAirVInstAt(insts, ii);
    const ins1 = xaAirVInstAt(insts, al_wrap((ii + 1n)));
    const op0 = al_str(xaAirInstOp(ins0));
    const op1 = al_str(xaAirInstOp(ins1));
    if ((!(al_equal(op0, op1) && (al_equal(op0, "v.load") || al_equal(op0, "v.store"))))) {
      return null;
    } else {
      const a0 = xaAirInstArgs(ins0);
      const a1 = xaAirInstArgs(ins1);
      const bop0 = nth(1n, a0);
      const oop0 = nth(2n, a0);
      const bop1 = nth(1n, a1);
      const oop1 = nth(2n, a1);
      const v128Ok = (
        al_equal(op0, "v.load")
          ? (
            al_truthy(xaBeWasmV128TyP(xaAirVDstType(head(xaAirInstDsts(ins0)))))
              ? xaBeWasmV128TyP(xaAirVDstType(head(xaAirInstDsts(ins1))))
              : null
          )
          : (
            al_truthy(xaBeWasmV128TyP(xaAirVOpType(nth(3n, a0), valtbl)))
              ? xaBeWasmV128TyP(xaAirVOpType(nth(3n, a1), valtbl))
              : null
          )
      );
      if ((!(al_truthy(v128Ok) &&
        al_equal(bop0, bop1) &&
        al_eq(xaAirVOpTag(bop0), sym("var")) &&
        al_eq(xaAirVOpTag(oop0), sym("var")) &&
        al_eq(xaAirVOpTag(oop1), sym("var"))))) {
        return null;
      } else {
        const bsym = xaAirVOpArg1(bop0);
        const bnm = al_str(bsym);
        const onm0 = al_str(xaAirVOpArg1(oop0));
        const onm1 = al_str(xaAirVOpArg1(oop1));
        const m0 = xaBeWasmLhMatchIdx(onm0, 1n, 0n, ivNm, aff, sar3);
        const m1 = xaBeWasmLhMatchIdx(onm1, 1n, 0n, ivNm, aff, sar3);
        if (((!(m0 === null)) &&
          (!(m1 === null)) &&
          (head(m0) === head(m1)) &&
          (tail(m1) === (tail(m0) + 16n)) &&
          al_truthy(xaBeWasmLhInvP(bnm, defs, hpm, invMap)))) {
          const sh = head(m0);
          const k = tail(m0);
          const e = (k + 32n);
          const ck = (bnm + (bytesByte(0n) + ("1:" + al_str(sh))));
          const prev = (cands.get(ck) ?? null);
          const ent = (
            (prev === null)
              ? [bsym, 1n, sh, k, e, null, isBody, [key]]
              : [
                bsym,
                1n,
                sh,
                ((k < nth(3n, prev)) ? k : nth(3n, prev)),
                ((e > nth(4n, prev)) ? e : nth(4n, prev)),
                nth(5n, prev),
                al_or(nth(6n, prev), () => isBody),
                cons(key, nth(7n, prev))
              ]
          );
          return mapPut(cands, ck, ent);
        } else {
          return null;
        }
      }
    }
  }
}

/** Collect all eligible `l.loadx`/`l.storex`/32B-`vpair` candidates across blocks `bi..le` for guarded hoisting. */
export function xaBeWasmLhCollectAllBlks(blks: unknown, bi: unknown, le: unknown, ivNm: unknown, defs: unknown, hpm: unknown, invMap: unknown, valtbl: unknown, aff: unknown, sar3: unknown, vpPos: unknown, cands: unknown): unknown {
  if ((bi > le)) {
    return cands;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    const c2 = xaBeWasmLhCollectInsts(
      insts,
      0n,
      xaAirVNinsts(insts),
      bi,
      true,
      ivNm,
      defs,
      hpm,
      invMap,
      valtbl,
      aff,
      sar3,
      vpPos,
      cands
    );
    return xaBeWasmLhCollectAllBlks(blks, al_wrap((bi + 1n)), le, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, c2);
  }
}

/** Commit valid candidate spans from `cands` into `(list skip vp-skip hoist-list)` for a loop. */
export function xaBeWasmLhCommitV(cks: unknown, cands: unknown, ivSym: unknown, limOp: unknown, step: unknown, leP: unknown, skip: unknown, vpSkip: unknown, hacc: unknown): unknown {
  if ((cks === null)) {
    return [skip, vpSkip, hacc];
  } else {
    const e = (cands.get(head(cks)) ?? null);
    const lo = nth(3n, e);
    const hi = nth(4n, e);
    if ((al_truthy(nth(6n, e)) &&
      (lo >= -2147483648n) &&
      (hi <= 2147483647n) &&
      ((hi - lo) <= 4096n) &&
      (hi > lo))) {
      return xaBeWasmLhCommitV(tail(cks), cands, ivSym, limOp, step, leP, xaBeWasmLhMarkSkip(nth(5n, e), skip), xaBeWasmLhMarkSkip(nth(7n, e), vpSkip), cons([nth(0n, e), ivSym, limOp, nth(1n, e), nth(2n, e), step, lo, hi, leP], hacc));
    } else {
      return xaBeWasmLhCommitV(tail(cks), cands, ivSym, limOp, step, leP, skip, vpSkip, hacc);
    }
  }
}

/** Plan Mode 1 (trapping preheader) or Mode 2 (non-trapping guarded fast/slow split) hoisting for one validated loop. */
export function xaBeWasmLhPlanLoop(blks: unknown, lh: unknown, le: unknown, bodyBi: unknown, bidx: unknown, allHs: unknown, ivSym: unknown, ivNm: unknown, limNorm: unknown, step: unknown, leP: unknown, trapOk: unknown, ninsts: unknown, defs: unknown, hpm: unknown, invMap: unknown, valtbl: unknown, aff: unknown, sar3: unknown, vpPos: unknown, skip: unknown, vpSkip: unknown, lhoist: unknown, ghoist: unknown): unknown {
  const cm1 = (
    al_truthy(trapOk)
      ? (() => {
        const c1 = xaBeWasmLhCollectChain(
          blks,
          bodyBi,
          lh,
          le,
          bidx,
          ivNm,
          defs,
          hpm,
          invMap,
          valtbl,
          aff,
          xaBeWasmLhSar3Zero(mapKeys(sar3), sar3, new Map()),
          vpPos,
          new Map()
        );
        return xaBeWasmLhCommitV(mapKeys(c1), c1, ivSym, limNorm, step, leP, skip, vpSkip, null);
      })()
      : null
  );
  if (((!(cm1 === null)) && (!(nth(2n, cm1) === null)))) {
    return [nth(0n, cm1), nth(1n, cm1), mapPut(lhoist, lh, nth(2n, cm1)), ghoist];
  } else if ((al_truthy(xaBeWasmLhInnermostP(allHs, lh, le)) && (ninsts <= 80n))) {
    const c2 = xaBeWasmLhCollectAllBlks(blks, al_wrap((lh + 1n)), le, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, new Map());
    const cm2 = xaBeWasmLhCommitV(mapKeys(c2), c2, ivSym, limNorm, step, leP, new Map(), new Map(), null);
    if ((nth(2n, cm2) === null)) {
      return [skip, vpSkip, lhoist, ghoist];
    } else {
      return [skip, vpSkip, lhoist, mapPut(ghoist, lh, [nth(2n, cm2), nth(0n, cm2), nth(1n, cm2)])];
    }
  } else {
    return [skip, vpSkip, lhoist, ghoist];
  }
}

/** Merge all keys `ks` from map `src` into map `dst` (with value `t`). */
export function xaBeWasmLhMergeMap(ks: unknown, src: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    const k = head(ks);
    return xaBeWasmLhMergeMap(tail(ks), src, (((src.get(k) ?? null) === null) ? dst : mapPut(dst, k, true)));
  }
}

/** Emit non-trapping `oob_lo | oob_hi` check for one entry in `hlst` (`tb` holds precomputed `iv_max`). */
// local
function xaBeWasmGhoistEmitOneChk(ent: unknown, ivOp: unknown, tb: unknown, fx_2: unknown, mc: unknown, acc: unknown, firstP: unknown): unknown {
  const baseOp = [sym("var"), nth(0n, ent)];
  const sc = nth(3n, ent);
  const sh = nth(4n, ent);
  const lo = nth(6n, ent);
  const span = (nth(7n, ent) - lo);
  const r0 = xaBeWasmOp(baseOp, 126n, null, fx_2, mc, acc);
  const r1 = xaBeWasmOp(ivOp, 126n, null, fx_2, tail(r0), head(r0));
  const a1 = (() => {
    const __th_1 = xaBeWasmLhoistScale(sc, sh, head(r1));
    const __th_2 = xaObjWasmOp(124n, __th_1);
    const __th_3 = xaObjWasmI64Const((lo - 4096n), __th_2);
    const __th_4 = xaObjWasmOp(124n, __th_3);
    return xaBeWasmChkLimitFx(span, fx_2, __th_4);
  })();
  const a1b = (al_truthy(firstP) ? a1 : xaObjWasmOp(114n, a1));
  const r2 = xaBeWasmOp(baseOp, 126n, null, fx_2, tail(r1), a1b);
  const a2 = (() => {
    const __th_1 = xaObjWasmLocalGet(tb, head(r2));
    const __th_2 = xaBeWasmLhoistScale(sc, sh, __th_1);
    const __th_3 = xaObjWasmOp(124n, __th_2);
    const __th_4 = xaObjWasmI64Const((lo - 4096n), __th_3);
    const __th_5 = xaObjWasmOp(124n, __th_4);
    const __th_6 = xaBeWasmChkLimitFx(span, fx_2, __th_5);
    return xaObjWasmOp(114n, __th_6);
  })();
  return cons(a2, tail(r2));
}

/** Emit OR-ed OOB checks for every hoisted span in `hlst`, leaving `0` iff all spans are in `[4096, g_memlim)`. */
// local
function xaBeWasmGhoistEmitChks(hlst: unknown, ivOp: unknown, tb: unknown, fx_2: unknown, mc: unknown, acc: unknown, firstP: unknown): unknown {
  if ((hlst === null)) {
    return cons(acc, mc);
  } else {
    const r = xaBeWasmGhoistEmitOneChk(head(hlst), ivOp, tb, fx_2, mc, acc, firstP);
    return xaBeWasmGhoistEmitChks(tail(hlst), ivOp, tb, fx_2, tail(r), head(r), null);
  }
}

/** Emit non-trapping preheader boolean guard (`i32` 1 = all hoisted spans safe for fast loop, 0 = run slow fallback). */
export function xaBeWasmGhoistEmitGuard(hlst: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const e0 = head(hlst);
  const ivOp = [sym("var"), nth(1n, e0)];
  const limOp = nth(2n, e0);
  const step = nth(5n, e0);
  const leP = nth(8n, e0);
  const isImm = al_eq(xaAirVOpTag(limOp), sym("imm-i"));
  const tb = (fx_2.get("tb") ?? null);
  const r0 = xaBeWasmOp(ivOp, 126n, null, fx_2, mc, acc);
  const r1 = xaBeWasmOp(limOp, 126n, null, fx_2, tail(r0), head(r0));
  const a1 = xaObjWasmOp((al_truthy(leP) ? 87n : 83n), head(r1));
  const r2 = xaBeWasmOp(ivOp, 126n, null, fx_2, tail(r1), a1);
  const a2 = (() => {
    const __th_1 = head(r2);
    const __th_2 = xaObjWasmI64Const(-34359738368n, __th_1);
    const __th_3 = xaObjWasmOp(89n, __th_2);
    return xaObjWasmOp(113n, __th_3);
  })();
  const r3 = (
    al_truthy(isImm)
      ? cons(a2, tail(r2))
      : (() => {
        const rl = xaBeWasmOp(limOp, 126n, null, fx_2, tail(r2), a2);
        return cons(
          (() => {
            const __th_1 = head(rl);
            const __th_2 = xaObjWasmI64Const(34359738368n, __th_1);
            const __th_3 = xaObjWasmOp(87n, __th_2);
            return xaObjWasmOp(113n, __th_3);
          })(),
          tail(rl)
        );
      })()
  );
  const aIf = xaObjWasmIf(127n, head(r3));
  const rmx = xaBeWasmLhoistPushIvmax(ivOp, limOp, step, leP, fx_2, tail(r3), aIf);
  const amx = xaObjWasmLocalSet(tb, head(rmx));
  const rc = xaBeWasmGhoistEmitChks(hlst, ivOp, tb, fx_2, tail(rmx), amx, true);
  const aEnd = (() => {
    const __th_1 = head(rc);
    const __th_2 = xaObjWasmOp(69n, __th_1);
    const __th_3 = xaObjWasmElse(__th_2);
    const __th_4 = xaObjWasmI32Const(0n, __th_3);
    return xaObjWasmEnd(__th_4);
  })();
  return cons(aEnd, tail(rc));
}

/** Emit blocks `cur..end-bi` inside an already-opened innermost `(loop 64)`, preserving `lstack` and `inlif`. */
// local
function xaBeWasmScfgEmitRange(blks: unknown, cur: unknown, hdrBi: unknown, endBi: unknown, nlbl: unknown, inlif: unknown, iskip: unknown, lstack: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if ((cur > endBi)) {
    return [lstack, acc, mc];
  } else if ((!((iskip.get(cur) ?? null) === null))) {
    return xaBeWasmScfgEmitRange(blks, al_wrap((cur + 1n)), hdrBi, endBi, nlbl, inlif, iskip, lstack, fx_2, mc, acc);
  } else {
    const closeB = (
      al_bool((cur > hdrBi)) &&
      (
        pairp(lstack) &&
        (al_eq(head(head(lstack)), sym("blk")) && al_bool((tail(head(lstack)) === cur)))
      )
    );
    const _chk = (
      ((cur > hdrBi) && (!((nlbl.get(cur) ?? null) === null)) && (!al_truthy(closeB)))
        ? (() => { throw new Error("xa-be-wasm: misaligned structured block label in guarded loop"); })()
        : true
    );
    const ls1 = (al_truthy(closeB) ? tail(lstack) : lstack);
    const a1 = (al_truthy(closeB) ? xaObjWasmEnd(acc) : acc);
    const fx1 = mapPut(mapPut(fx_2, "lstack", ls1), "cur-bi", cur);
    const il = (inlif.get(cur) ?? null);
    const r = (
      (il === null)
        ? xaBeWasmEmitBlk(xaAirVBlkAt(blks, cur), cur, fx1, mc, a1)
        : xaBeWasmScfgEmitInlif(blks, cur, il, fx1, mc, a1)
    );
    return xaBeWasmScfgEmitRange(blks, al_wrap((cur + 1n)), hdrBi, endBi, nlbl, inlif, iskip, ls1, fx_2, tail(r), head(r));
  }
}

/**
 * Emit one innermost `(loop 64 ... end)` for `bi..le` with label stack `ls-base` and function context `fx`.
 * Map `iv-nm` and all zero-offset affine copy aliases of `iv-nm` in `aff` to `tiv32` in `bm`.
 */
// local
function xaBeWasmHoistIvAliases(ks: unknown, aff: unknown, ivNm: unknown, tiv32: unknown, bm: unknown): unknown {
  if ((ks === null)) {
    return bm;
  } else {
    const k = head(ks);
    const ap = (aff.get(k) ?? null);
    return xaBeWasmHoistIvAliases(tail(ks), aff, ivNm, tiv32, (
      ((!(ap === null)) && al_equal(head(ap), ivNm) && (tail(ap) === 0n))
        ? mapPut(bm, k, tiv32)
        : bm
    ));
  }
}

/** Hoist up to 2 unique loop-invariant base pointers from `hlst` into `tb32a`/`tb32b` before entering a fast loop. */
// local
function xaBeWasmHoistB32Bases(hlst: unknown, slots: unknown, bm: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if (((hlst === null) || (slots === null))) {
    return [bm, acc, mc];
  } else {
    const bsym = nth(0n, head(hlst));
    const bnm = al_str(bsym);
    if ((!((bm.get(bnm) ?? null) === null))) {
      return xaBeWasmHoistB32Bases(tail(hlst), slots, bm, fx_2, mc, acc);
    } else {
      const r = xaBeWasmOp([sym("var"), bsym], 126n, null, fx_2, mc, acc);
      const a1 = xaObjWasmLocalSet(head(slots), xaObjWasmOp(167n, head(r)));
      return xaBeWasmHoistB32Bases(tail(hlst), tail(slots), mapPut(bm, bnm, head(slots)), fx_2, tail(r), a1);
    }
  }
}

// local
function xaBeWasmScfgEmitInnerLoop(blks: unknown, bi: unknown, le: unknown, nlbl: unknown, stgts: unknown, inlif: unknown, iskip: unknown, lsBase: unknown, fx_2: unknown, mc: unknown, acc: unknown, ivSym: unknown): unknown {
  const ls2 = cons(cons(sym("loop"), bi), lsBase);
  const a2 = xaObjWasmLoop(64n, acc);
  const ivR = (
    ((!(ivSym === null)) && (!((fx_2.get("tiv32") ?? null) === null)))
      ? (() => {
        const r = xaBeWasmOp([sym("var"), ivSym], 126n, null, fx_2, mc, a2);
        return cons(xaObjWasmLocalSet((fx_2.get("tiv32") ?? null), xaObjWasmOp(167n, head(r))), tail(r));
      })()
      : cons(a2, mc)
  );
  const opn = xaBeWasmScfgOpenBlks((stgts.get(bi) ?? null), ls2, head(ivR));
  const rr = xaBeWasmScfgEmitRange(blks, bi, bi, le, nlbl, inlif, iskip, head(opn), fx_2, tail(ivR), tail(opn));
  const lsEnd = nth(0n, rr);
  if ((pairp(lsEnd) && al_eq(head(head(lsEnd)), sym("loop")) && (tail(head(lsEnd)) === bi))) {
    return cons(xaObjWasmEnd(nth(1n, rr)), nth(2n, rr));
  } else {
    throw new Error("xa-be-wasm: misaligned inner loop close in guarded split");
  }
}

/** Emit a Mode 2 non-trapping guarded fast/slow loop split for innermost loop `bi..le` and close any outer loops at `le`. */
export function xaBeWasmScfgEmitGuardedLoop(blks: unknown, bi: unknown, le: unknown, lend: unknown, nlbl: unknown, stgts: unknown, inlif: unknown, iskip: unknown, gh: unknown, ls1: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const hlst = nth(0n, gh);
  const fskip = nth(1n, gh);
  const fvp = nth(2n, gh);
  const gr = xaBeWasmGhoistEmitGuard(hlst, fx_2, mc, acc);
  const lsIf = cons(cons(sym("guard"), bi), ls1);
  const aIf = xaObjWasmIf(64n, head(gr));
  const sk0 = (() => {
    const s = (fx_2.get("mchk-skip") ?? null);
    if ((s === null)) {
      return new Map();
    } else {
      return s;
    }
  })();
  const skFast = xaBeWasmLhMergeMap(mapKeys(fskip), fskip, sk0);
  const vp0 = (() => {
    const sp = (fx_2.get("mchk-span") ?? null);
    const v = ((sp === null) ? null : (sp.get("vp-skip") ?? null));
    if ((v === null)) {
      return new Map();
    } else {
      return v;
    }
  })();
  const vpFast = xaBeWasmLhMergeMap(mapKeys(fvp), fvp, vp0);
  const canB32 = (
    al_bool(((fx_2.get("b32-map") ?? null) === null)) &&
    (al_bool((!((fx_2.get("tb32a") ?? null) === null))) && pairp(hlst))
  );
  const hb = (
    al_truthy(canB32)
      ? xaBeWasmHoistB32Bases(hlst, [(fx_2.get("tb32a") ?? null), (fx_2.get("tb32b") ?? null)], new Map(), fx_2, tail(gr), aIf)
      : [null, aIf, tail(gr)]
  );
  const ivSym = (al_truthy(canB32) ? nth(1n, head(hlst)) : null);
  const aff0 = (() => {
    const sp = (fx_2.get("mchk-span") ?? null);
    if ((sp === null)) {
      return null;
    } else {
      return (sp.get("aff") ?? null);
    }
  })();
  const bm1 = (
    (al_truthy(canB32) && (!(ivSym === null)) && (!((fx_2.get("tiv32") ?? null) === null)))
      ? (() => {
        const bm0 = mapPut(nth(0n, hb), al_str(ivSym), (fx_2.get("tiv32") ?? null));
        if ((aff0 === null)) {
          return bm0;
        } else {
          return xaBeWasmHoistIvAliases(mapKeys(aff0), aff0, al_str(ivSym), (fx_2.get("tiv32") ?? null), bm0);
        }
      })()
      : nth(0n, hb)
  );
  const fxFast0 = mapPut(mapPut(fx_2, "mchk-skip", skFast), "vp-skip", vpFast);
  const fxFast = ((!(bm1 === null)) ? mapPut(fxFast0, "b32-map", bm1) : fxFast0);
  const simdM = (
    (al_truthy(canB32) &&
      (!(al_truthy(xaBeWasmO(mc, "no-simd")))) &&
      (!(al_truthy(xaBeWasmO(mc, "compact")))))
      ? xaBeWasmF64x2MatchDist(blks, bi, le, ivSym, bm1, fxFast)
      : null
  );
  const preR = (
    (simdM === null)
      ? cons(nth(1n, hb), nth(2n, hb))
      : xaBeWasmEmitF64x2DistPreloop(simdM, fxFast, nth(2n, hb), nth(1n, hb))
  );
  const rf = xaBeWasmScfgEmitInnerLoop(blks, bi, le, nlbl, stgts, inlif, iskip, lsIf, fxFast, tail(preR), head(preR), ivSym);
  const rs = xaBeWasmScfgEmitInnerLoop(blks, bi, le, nlbl, stgts, inlif, iskip, lsIf, fx_2, tail(rf), xaObjWasmElse(head(rf)), null);
  const aEnd = xaObjWasmEnd(head(rs));
  const cl = xaBeWasmScfgCloseLoops(le, lend, ls1, aEnd);
  return [head(cl), tail(cl), tail(rs)];
}

/** Compile one AIR-L fixture function with `mc` and type index `ti`, returning `(list ti locals body)`. */
// local
function xaBeWasmAirlFxFn(fn: unknown, ti: unknown, mc: unknown): unknown {
  const fx_2 = xaBeWasmMkFx(fn, null, null, null, mc);
  const r = xaBeWasmEmitBody(fn, fx_2, mc);
  const pv = xaBeWasmParamVts(xaAirFnParams(fn), null);
  const rv = xaBeWasmResVts(xaAirFnRets(fn));
  const pp = xaObjWasmPpBody(reverse(head(r)), xaListLen(pv), reverse((fx_2.get("ltypes") ?? null)), rv, 0n);
  const rm = mapPut(mapPut(new Map(), 0n, 0n), 1n, 1n);
  return [ti, nth(2n, pp), xaObjWasmPpFix(nth(0n, pp), rm, nth(3n, pp), null)];
}

/** Compile all AIR-L fixture functions `fs` starting at type `ti` / func `fi`, collecting types, bodies, exports, names. */
// local
function xaBeWasmAirlFxLoop(fs: unknown, ti: unknown, fi: unknown, mc: unknown, tys: unknown, fns: unknown, exps: unknown, nms: unknown): unknown {
  if ((fs === null)) {
    return [reverse(tys), reverse(fns), reverse(exps), reverse(nms)];
  } else {
    const fn = head(fs);
    const nm = al_str(xaAirFnName(fn));
    const pv = xaBeWasmParamVts(xaAirFnParams(fn), null);
    const rv = xaBeWasmResVts(xaAirFnRets(fn));
    return xaBeWasmAirlFxLoop(tail(fs), al_wrap((ti + 1n)), al_wrap((fi + 1n)), mc, cons([pv, rv], tys), cons(xaBeWasmAirlFxFn(fn, ti, mc), fns), cons([nm, 0n, fi], exps), cons(nm, nms));
  }
}

/** CLI entry (`--call xa-be-wasm-airl-fixture-cli -- IN.air OUT.wasm`) lowering an AIR-L module to a runnable `.wasm`. */
/** @caps (!io !fs) */
export function xaBeWasmAirlFixtureCli(): unknown {
  const av = xaObjCliAfterDd(sysArgv());
  const pr = xaAirParseStr(readFile(nth(0n, av)));
  const m = (al_truthy(xaAirErrP(pr)) ? (() => { throw new Error(tail(pr)); })() : tail(pr));
  const chk = xaAirVerifyModOpts(m, true);
  const fs = (
    al_truthy(head(chk))
      ? xaAirModFuncs(m)
      : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, chk), "")); })()
  );
  const infos = mapPut(mapPut(new Map(), "rt_wasm_oob_trap", [0n]), "rt_div_zero", [1n]);
  const mc = mapPut(mapPut(mapPut(new Map(), "nogc", new Map()), "fns", infos), "wo", new Map());
  const r = xaBeWasmAirlFxLoop(fs, 1n, 2n, mc, [[null, null]], null, [["memory", 2n, 0n]], ["host:div0", "host:trap"]);
  const bytes = xaObjWasmEmit(
    [
      cons(sym("types"), nth(0n, r)),
      cons(sym("imports"), [["host", "trap", 0n], ["host", "div0", 0n]]),
      cons(sym("funcs"), nth(1n, r)),
      cons(sym("memory"), [2n, 2n]),
      cons(sym("globals"), xaBeWasmGlobals(126976n, 0n, 0n, new Map())),
      cons(sym("exports"), nth(2n, r)),
      cons(sym("names"), nth(3n, r))
    ]
  );
  xaObjWriteFile(nth(1n, av), bytes);
  return 0n;
}

/** Return the shadow-stack slot index of SSA destination `name` when slot-resident, or nil. */
export function xaBeWasmSlotOf(name: unknown, fx_2: unknown): unknown {
  const srm = (fx_2.get("slot-res") ?? null);
  if ((srm === null)) {
    return null;
  } else {
    return (srm.get(name) ?? null);
  }
}

/** Pre-push `local.get $tsb` ahead of a single-value producer targeting slot-resident slot `sk` (omitted for `__wasm_w<k>`). */
export function xaBeWasmSlotPre(sk: unknown, fx_2: unknown, acc: unknown): unknown {
  if (((sk === null) || (!(xaBeWasmWslotId(sk, fx_2) === null)))) {
    return acc;
  } else {
    return xaObjWasmLocalGet((fx_2.get("tsb") ?? null), acc);
  }
}

/** Store the top-of-stack value (valtype `from`) directly into slot `sk` (`__wasm_w<k>` or pre-pushed `$tsb`) or its local. */
export function xaBeWasmSetPre(name: unknown, sk: unknown, from: unknown, fx_2: unknown, acc: unknown): unknown {
  if ((!(sk === null))) {
    const wf = xaBeWasmWslotId(sk, fx_2);
    const a1 = xaBeWasmConv(from, 126n, acc);
    if ((!(wf === null))) {
      return xaObjWasmCall(wf, a1);
    } else {
      return xaObjWasmMem(55n, 3n, al_wrap((8n * sk)), a1);
    }
  } else {
    return xaObjWasmLocalSet(xaBeWasmLoc(name, fx_2), xaBeWasmConv(from, xaBeWasmLvt(name, fx_2), acc));
  }
}

/** Store i64 value already held in Wasm local `src-loc` into destination `name` (direct slot store when slot-resident). */
export function xaBeWasmSetFromLocal(name: unknown, srcLoc: unknown, fx_2: unknown, acc: unknown): unknown {
  const sk = xaBeWasmSlotOf(name, fx_2);
  const wf = xaBeWasmWslotId(sk, fx_2);
  if ((!(wf === null))) {
    return xaObjWasmCall(wf, xaObjWasmLocalGet(srcLoc, acc));
  } else if ((!(sk === null))) {
    return xaObjWasmMem(
      55n,
      3n,
      al_wrap((8n * sk)),
      xaObjWasmLocalGet(srcLoc, xaObjWasmLocalGet((fx_2.get("tsb") ?? null), acc))
    );
  } else {
    return xaObjWasmLocalSet(
      xaBeWasmLoc(name, fx_2),
      xaBeWasmConv(126n, xaBeWasmLvt(name, fx_2), xaObjWasmLocalGet(srcLoc, acc))
    );
  }
}

/** Build set map `param-name -> t` of edge destination parameters. */
// local
function xaBeWasmEdgePset(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaBeWasmEdgePset(tail(ps), mapPut(m, head(ps), true));
  }
}

/** Tail-recursively check whether operand worklist `ops` (unfolding treed defs) references any variable name in `pset`. */
// local
function xaBeWasmEdgeUsesAnyP(ops: unknown, pset: unknown, fx_2: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else {
    const op = head(ops);
    if (al_eq(xaAirVOpTag(op), sym("var"))) {
      const nm = xaAirVOpArg1(op);
      if ((!((pset.get(nm) ?? null) === null))) {
        return true;
      } else {
        const tr = xaBeWasmTreeOf(nm, fx_2);
        return xaBeWasmEdgeUsesAnyP(((tr === null) ? tail(ops) : xaAppendFast(xaAirInstArgs(tr), tail(ops))), pset, fx_2);
      }
    } else {
      return xaBeWasmEdgeUsesAnyP(tail(ops), pset, fx_2);
    }
  }
}

/** Emit a conflict-free multi-parameter edge sequentially, pre-pushing `$tsb` for every slot-resident target. */
// local
function xaBeWasmEdgeSeq(eargs: unknown, params: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if (((eargs === null) || (params === null))) {
    return cons(acc, mc);
  } else {
    const nm = head(params);
    const sk = xaBeWasmSlotOf(nm, fx_2);
    const vt = ((sk === null) ? xaBeWasmLvt(nm, fx_2) : 126n);
    const r = xaBeWasmOp(head(eargs), vt, null, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
    return xaBeWasmEdgeSeq(tail(eargs), tail(params), fx_2, tail(r), xaBeWasmSetPre(nm, sk, vt, fx_2, head(r)));
  }
}

/** Emit edge copy for `(eargs, params)`: drops trivial self-moves, peels conflict-free sequential stores, stack-copies cycles. */
export function xaBeWasmEdgeCopyOpt(eargs: unknown, params: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if (((params === null) && (eargs === null))) {
    return cons(acc, mc);
  } else if ((!(xaListLen(eargs) === xaListLen(params)))) {
    const r = xaBeWasmEdgePush(eargs, params, fx_2, mc, acc);
    return cons(xaBeWasmEdgePop(reverse(params), fx_2, head(r)), tail(r));
  } else {
    return xaBeWasmEdgeCopyTopo(eargs, params, fx_2, mc, acc);
  }
}

/** Peek next non-`dbg` item in forward post-coloring stream `xs`, returning `(cons rest-from-item dbg-rev)` or nil. */
// local
function xaBeWasmPcpNext(xs: unknown, drev: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((pairp(head(xs)) && al_eq(head(head(xs)), sym("dbg")))) {
    return xaBeWasmPcpNext(tail(xs), cons(head(xs), drev));
  } else {
    return cons(xs, drev);
  }
}

/** Prepend reversed debug markers `drev` onto reversed output accumulator `acc`. */
// local
function xaBeWasmPcpEmitDbg(drev: unknown, acc: unknown): unknown {
  if ((drev === null)) {
    return acc;
  } else {
    return xaBeWasmPcpEmitDbg(tail(drev), cons(head(drev), acc));
  }
}

/** Match post-coloring `if 64; end` -> `drop` or `if 64; br L; end` -> `br_if (L - 1)` / `drop`, preserving `(dbg src)`. */
// local
function xaBeWasmPcpIf(rest: unknown, acc: unknown): unknown {
  if ((!(pairp(rest) && (!pairp(head(rest))) && (head(rest) === 64n)))) {
    return null;
  } else {
    const nx1 = xaBeWasmPcpNext(tail(rest), null);
    if ((nx1 === null)) {
      return null;
    } else {
      const y = head(head(nx1));
      const yr = tail(head(nx1));
      const d1 = tail(nx1);
      if (((!pairp(y)) && (y === 11n))) {
        return cons(yr, xaBeWasmPcpEmitDbg(reverse(d1), cons(26n, acc)));
      } else if (((!pairp(y)) && (y === 12n))) {
        const ul = xaObjWasmPpUleb(yr, 0n, 1n);
        const lvl = head(ul);
        const nx2 = xaBeWasmPcpNext(tail(ul), d1);
        if (((!(nx2 === null)) && (!pairp(head(head(nx2)))) && (head(head(nx2)) === 11n))) {
          const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx2)), acc);
          return cons(tail(head(nx2)), ((lvl === 0n) ? cons(26n, a1) : xaObjWasmBrIf(al_wrap((lvl - 1n)), a1)));
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Instruction-aligned forward pass over post-coloring `(loc/call/dbg/byte)` stream eliding self-moves and dead `if`s. */
// local
function xaBeWasmPcpPass(xs: unknown, acc: unknown, changed: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, changed);
  } else {
    const x = head(xs);
    if (pairp(x)) {
      if (al_eq(head(x), sym("loc"))) {
        const op = nth(1n, x);
        const v = nth(2n, x);
        const nx = xaBeWasmPcpNext(tail(xs), null);
        const y = ((nx === null) ? null : head(head(nx)));
        const yr = ((nx === null) ? null : tail(head(nx)));
        const dr = ((nx === null) ? null : tail(nx));
        if (((op === 32n) &&
          pairp(y) &&
          al_eq(head(y), sym("loc")) &&
          (nth(1n, y) === 33n) &&
          (nth(2n, y) === v))) {
          return xaBeWasmPcpPass(yr, xaBeWasmPcpEmitDbg(reverse(dr), acc), true);
        } else if (((op === 32n) &&
          pairp(y) &&
          al_eq(head(y), sym("loc")) &&
          (nth(1n, y) === 34n) &&
          (nth(2n, y) === v))) {
          return xaBeWasmPcpPass(yr, xaBeWasmPcpEmitDbg(reverse(dr), cons(x, acc)), true);
        } else if (((op === 32n) && (!pairp(y)) && numberp(y) && (y === 26n))) {
          return xaBeWasmPcpPass(yr, xaBeWasmPcpEmitDbg(reverse(dr), acc), true);
        } else if (((op === 33n) &&
          pairp(y) &&
          al_eq(head(y), sym("loc")) &&
          (nth(1n, y) === 32n) &&
          (nth(2n, y) === v))) {
          return xaBeWasmPcpPass(yr, cons([sym("loc"), 34n, v], xaBeWasmPcpEmitDbg(reverse(dr), acc)), true);
        } else if (((op === 34n) && (!pairp(y)) && numberp(y) && (y === 26n))) {
          return xaBeWasmPcpPass(yr, xaBeWasmPcpEmitDbg(reverse(dr), cons([sym("loc"), 33n, v], acc)), true);
        } else {
          return xaBeWasmPcpPass(tail(xs), cons(x, acc), changed);
        }
      } else {
        return xaBeWasmPcpPass(tail(xs), cons(x, acc), changed);
      }
    } else if ((x === 4n)) {
      const m = xaBeWasmPcpIf(tail(xs), acc);
      if ((!(m === null))) {
        return xaBeWasmPcpPass(head(m), tail(m), true);
      } else {
        const cp = xaObjWasmPpCopyImm(x, tail(xs), cons(x, acc));
        return xaBeWasmPcpPass(head(cp), tail(cp), changed);
      }
    } else {
      const cp = xaObjWasmPpCopyImm(x, tail(xs), cons(x, acc));
      return xaBeWasmPcpPass(head(cp), tail(cp), changed);
    }
  }
}

/** Fixpoint driver for post-coloring local and `if` peepholes (bounded by `fuel` passes). */
// local
function xaBeWasmPcpFix(crev: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return crev;
  } else {
    const r = xaBeWasmPcpPass(reverse(crev), null, null);
    if ((!al_truthy(tail(r)))) {
      return head(r);
    } else {
      return xaBeWasmPcpFix(head(r), al_wrap((fuel - 1n)));
    }
  }
}

/** Run post-coloring local and `if` peepholes to fixpoint on reversed `pp-body-rw` stream `crev`, preserving `(dbg src)`. */
export function xaBeWasmPostColorPeep(crev: unknown): unknown {
  return xaBeWasmPcpFix(crev, 16n);
}

/** Decode signed LEB128 integer from forward byte stream `xs`, returning `(val . rest)`. */
export function xaBeWasmPeepSleb(xs: unknown, v: unknown, sh: unknown): unknown {
  if (((xs === null) || pairp(head(xs)))) {
    return cons(0n, xs);
  } else {
    const b = head(xs);
    const v1 = (v + ((b & 127n) * sh));
    const sh1 = (sh * 128n);
    if (((b & 128n) === 0n)) {
      return cons(((!((b & 64n) === 0n)) ? (v1 - sh1) : v1), tail(xs));
    } else {
      return xaBeWasmPeepSleb(tail(xs), v1, sh1);
    }
  }
}

/** Match `i64.const C` (1 <= C <= 0xffffffff) + `i64.and` + `i64.const 0` + `i64.ne` + `(br_if|if)` -> 32-bit masked test. */
export function xaBeWasmPeepI64andNe0(rest: unknown, acc: unknown): unknown {
  const sr = xaBeWasmPeepSleb(rest, 0n, 1n);
  const c = head(sr);
  if (((c < 1n) || (c > 4294967295n))) {
    return null;
  } else {
    const sk1 = xaObjWasmPpSkipDbg(tail(sr), acc);
    const r1 = head(sk1);
    if ((!(pairp(r1) && (!pairp(head(r1))) && (head(r1) === 131n)))) {
      return null;
    } else {
      const sk2 = xaObjWasmPpSkipDbg(tail(r1), tail(sk1));
      const r2 = head(sk2);
      if ((!(pairp(r2) &&
        (!pairp(head(r2))) &&
        (head(r2) === 66n) &&
        pairp(tail(r2)) &&
        (!pairp(head(tail(r2)))) &&
        (head(tail(r2)) === 0n)))) {
        return null;
      } else {
        const sk3 = xaObjWasmPpSkipDbg(tail(tail(r2)), tail(sk2));
        const r3 = head(sk3);
        if ((!(pairp(r3) && (!pairp(head(r3))) && (head(r3) === 82n)))) {
          return null;
        } else {
          const sk4 = xaObjWasmPpSkipDbg(tail(r3), tail(sk3));
          const r4 = head(sk4);
          if ((pairp(r4) && (!pairp(head(r4))) && ((head(r4) === 13n) || (head(r4) === 4n)))) {
            return cons(r4, cons(113n, xaObjWasmI32Const(c, cons(167n, tail(sk4)))));
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Match `i64.extend_i32_{s,u}` followed by `i64.eqz`, `i64.const 0; i64.eq`, or `i64.const 0; i64.ne; (br_if|if)`. */
export function xaBeWasmPeepExtZ(rest: unknown, acc: unknown): unknown {
  const sk1 = xaObjWasmPpSkipDbg(rest, acc);
  const r1 = head(sk1);
  if ((!(pairp(r1) && (!pairp(head(r1)))))) {
    return null;
  } else if ((head(r1) === 167n)) {
    return cons(tail(r1), cons(null, tail(sk1)));
  } else if ((head(r1) === 80n)) {
    return cons(tail(r1), cons(sym("eqz"), cons(69n, tail(sk1))));
  } else if (((head(r1) === 66n) && pairp(tail(r1)) && (!pairp(head(tail(r1)))) && (head(tail(r1)) === 0n))) {
    const sk2 = xaObjWasmPpSkipDbg(tail(tail(r1)), tail(sk1));
    const r2 = head(sk2);
    if ((!(pairp(r2) && (!pairp(head(r2)))))) {
      return null;
    } else if ((head(r2) === 81n)) {
      return cons(tail(r2), cons(sym("eqz"), cons(69n, tail(sk2))));
    } else if ((head(r2) === 82n)) {
      const sk3 = xaObjWasmPpSkipDbg(tail(r2), tail(sk2));
      const r3 = head(sk3);
      if ((pairp(r3) && (!pairp(head(r3))) && ((head(r3) === 13n) || (head(r3) === 4n)))) {
        return cons(r3, cons(null, tail(sk3)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Match `if 64; br L; end` -> splice `br_if 0` back onto input when `L == 1` (enabling `brif0-br` fusion),
 * else `br_if (L - 1)` when `L >= 2` or `drop` when `L == 0`, preserving `(dbg src)` markers.
 */
export function xaBeWasmPeepIfBr(rest: unknown, prevOp: unknown, acc: unknown): unknown {
  if ((!(pairp(rest) && (!pairp(head(rest))) && (head(rest) === 64n)))) {
    return null;
  } else {
    const sk1 = xaObjWasmPpSkipDbg(tail(rest), acc);
    const r1 = head(sk1);
    if ((!(pairp(r1) && (!pairp(head(r1))) && (head(r1) === 12n)))) {
      return null;
    } else {
      const ul = xaObjWasmPpUleb(tail(r1), 0n, 1n);
      const lvl = head(ul);
      const sk2 = xaObjWasmPpSkipDbg(tail(ul), tail(sk1));
      const r2 = head(sk2);
      if ((pairp(r2) && (!pairp(head(r2))) && (head(r2) === 11n))) {
        if ((lvl === 0n)) {
          return [tail(r2), null, cons(26n, tail(sk2))];
        } else if ((lvl === 1n)) {
          return [cons(13n, cons(0n, tail(r2))), prevOp, tail(sk2)];
        } else {
          return [tail(r2), null, xaObjWasmBrIf(al_wrap((lvl - 1n)), tail(sk2))];
        }
      } else {
        return null;
      }
    }
  }
}

/** Pop one known byte from reversed `acc` across any trailing `(dbg src)` markers, re-pushing `repl` (list of bytes) + dbgs. */
// local
function xaBeWasmPeepPop1Repl(acc: unknown, n: unknown, repl: unknown, dbgs: unknown): unknown {
  if ((acc === null)) {
    return null;
  } else if ((pairp(head(acc)) && al_eq(head(head(acc)), sym("dbg")))) {
    return xaBeWasmPeepPop1Repl(tail(acc), n, repl, cons(head(acc), dbgs));
  } else if ((n > 1n)) {
    return xaBeWasmPeepPop1Repl(tail(acc), al_wrap((n - 1n)), repl, dbgs);
  } else {
    return xaBeWasmPcpEmitDbg(dbgs, xaBeWasmPcpEmitDbg(repl, tail(acc)));
  }
}

/** Invert preceding `i32.eqz`, comparison, or `i64.const 0; i64.ne` on `br_if 0; br L; end` inside `block 64`. */
export function xaBeWasmPeepBrif0Br(rest: unknown, cstk: unknown, prevOp: unknown, acc: unknown): unknown {
  if ((!(pairp(cstk) &&
    (head(cstk) === 0n) &&
    pairp(rest) &&
    (!pairp(head(rest))) &&
    (head(rest) === 0n)))) {
    return null;
  } else {
    const sk1 = xaObjWasmPpSkipDbg(tail(rest), null);
    const r1 = head(sk1);
    if ((!(pairp(r1) && (!pairp(head(r1))) && (head(r1) === 12n)))) {
      return null;
    } else {
      const ul = xaObjWasmPpUleb(tail(r1), 0n, 1n);
      const lvl = head(ul);
      const sk2 = xaObjWasmPpSkipDbg(tail(ul), tail(sk1));
      const r2 = head(sk2);
      if ((!(pairp(r2) && (!pairp(head(r2))) && (head(r2) === 11n)))) {
        return null;
      } else if ((lvl === 0n)) {
        return cons(r2, xaBeWasmPcpEmitDbg(reverse(tail(sk2)), cons(26n, acc)));
      } else if (al_eq(prevOp, sym("eqz"))) {
        const a1 = xaBeWasmPeepPop1Repl(acc, 1n, null, null);
        return cons(r2, xaObjWasmBrIf(lvl, xaBeWasmPcpEmitDbg(reverse(tail(sk2)), a1)));
      } else if ((pairp(prevOp) && al_eq(head(prevOp), sym("inv")))) {
        const inv = xaObjWasmPpInvCmp(tail(prevOp));
        const a1 = xaBeWasmPeepPop1Repl(acc, 1n, [inv], null);
        return cons(r2, xaObjWasmBrIf(lvl, xaBeWasmPcpEmitDbg(reverse(tail(sk2)), a1)));
      } else if (al_eq(prevOp, sym("i64ne0"))) {
        const a1 = xaBeWasmPeepPop1Repl(acc, 3n, [80n], null);
        return cons(r2, xaObjWasmBrIf(lvl, xaBeWasmPcpEmitDbg(reverse(tail(sk2)), a1)));
      } else {
        return null;
      }
    }
  }
}

/** Mark frame at depth `d` on open-frame stack `stk` (`(kind . id)`) as targeted in `used`. */
// local
function xaBeWasmDblkMark(stk: unknown, d: unknown, used: unknown): unknown {
  if ((stk === null)) {
    return used;
  } else if ((d <= 0n)) {
    return mapPut(used, tail(head(stk)), true);
  } else {
    return xaBeWasmDblkMark(tail(stk), al_wrap((d - 1n)), used);
  }
}

/** Mark all `rem` target depths of a `br_table` in `xs` onto `used`. */
// local
function xaBeWasmDblkMarkBrt(xs: unknown, rem: unknown, stk: unknown, used: unknown): unknown {
  if ((rem <= 0n)) {
    return cons(xs, used);
  } else {
    const r = xaObjWasmPpUleb(xs, 0n, 1n);
    return xaBeWasmDblkMarkBrt(tail(r), al_wrap((rem - 1n)), stk, xaBeWasmDblkMark(stk, head(r), used));
  }
}

/** Scan forward body `xs` recording every `block 64` id targeted by any branch; returns `(has-try . used-map)`. */
// local
function xaBeWasmDblkScan(xs: unknown, stk: unknown, nid: unknown, used: unknown): unknown {
  if ((xs === null)) {
    return cons(null, used);
  } else if (pairp(head(xs))) {
    return xaBeWasmDblkScan(tail(xs), stk, nid, used);
  } else {
    const op = head(xs);
    if (((op === 6n) || (op === 24n))) {
      return cons(true, used);
    } else if ((op === 2n)) {
      const bt = head(tail(xs));
      const kind = ((bt === 64n) ? 0n : 1n);
      return xaBeWasmDblkScan(tail(tail(xs)), cons(cons(kind, nid), stk), al_wrap((nid + 1n)), used);
    } else if (((op === 3n) || (op === 4n))) {
      return xaBeWasmDblkScan(tail(tail(xs)), cons(cons(1n, nid), stk), al_wrap((nid + 1n)), used);
    } else if ((op === 11n)) {
      return xaBeWasmDblkScan(tail(xs), (pairp(stk) ? tail(stk) : null), nid, used);
    } else if (((op === 12n) || (op === 13n))) {
      const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
      return xaBeWasmDblkScan(tail(r), stk, nid, xaBeWasmDblkMark(stk, head(r), used));
    } else if ((op === 14n)) {
      const r0 = xaObjWasmPpUleb(tail(xs), 0n, 1n);
      const r1 = xaBeWasmDblkMarkBrt(tail(r0), al_wrap((head(r0) + 1n)), stk, used);
      return xaBeWasmDblkScan(head(r1), stk, nid, tail(r1));
    } else {
      const cp = xaObjWasmPpCopyImm(op, tail(xs), null);
      return xaBeWasmDblkScan(head(cp), stk, nid, used);
    }
  }
}

/** Count how many kept frames sit strictly above depth `d` on kept-flag stack `kstk`. */
// local
function xaBeWasmDblkDepth(kstk: unknown, d: unknown, n: unknown): unknown {
  if ((d <= 0n)) {
    return n;
  } else if ((kstk === null)) {
    return al_wrap((n + d));
  } else {
    return xaBeWasmDblkDepth(tail(kstk), al_wrap((d - 1n)), (al_truthy(head(kstk)) ? al_wrap((n + 1n)) : n));
  }
}

/** Remap `rem` target depths of a `br_table` through `kstk`. */
// local
function xaBeWasmDblkRwBrt(xs: unknown, rem: unknown, kstk: unknown, acc: unknown): unknown {
  if ((rem <= 0n)) {
    return cons(xs, acc);
  } else {
    const r = xaObjWasmPpUleb(xs, 0n, 1n);
    return xaBeWasmDblkRwBrt(tail(r), al_wrap((rem - 1n)), kstk, xaObjWasmUleb(xaBeWasmDblkDepth(kstk, head(r), 0n), acc));
  }
}

/** Strip unreferenced `block 64 ... end` wrappers from `xs` and remap branch depths crossing them. */
// local
function xaBeWasmDblkRw(xs: unknown, kstk: unknown, nid: unknown, used: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(head(xs))) {
    return xaBeWasmDblkRw(tail(xs), kstk, nid, used, cons(head(xs), acc));
  } else {
    const op = head(xs);
    if ((op === 2n)) {
      const bt = head(tail(xs));
      const keep = (al_bool((!(bt === 64n))) || al_bool((!((used.get(nid) ?? null) === null))));
      return xaBeWasmDblkRw(tail(tail(xs)), cons(keep, kstk), al_wrap((nid + 1n)), used, (al_truthy(keep) ? cons(bt, cons(2n, acc)) : acc));
    } else if (((op === 3n) || (op === 4n))) {
      const bt = head(tail(xs));
      return xaBeWasmDblkRw(tail(tail(xs)), cons(true, kstk), al_wrap((nid + 1n)), used, cons(bt, cons(op, acc)));
    } else if ((op === 11n)) {
      const keep = (pairp(kstk) ? head(kstk) : true);
      return xaBeWasmDblkRw(tail(xs), (pairp(kstk) ? tail(kstk) : null), nid, used, (al_truthy(keep) ? cons(11n, acc) : acc));
    } else if (((op === 12n) || (op === 13n))) {
      const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
      const nd = xaBeWasmDblkDepth(kstk, head(r), 0n);
      return xaBeWasmDblkRw(tail(r), kstk, nid, used, xaObjWasmUleb(nd, cons(op, acc)));
    } else if ((op === 14n)) {
      const r0 = xaObjWasmPpUleb(tail(xs), 0n, 1n);
      const r1 = xaBeWasmDblkRwBrt(tail(r0), al_wrap((head(r0) + 1n)), kstk, xaObjWasmUleb(head(r0), cons(14n, acc)));
      return xaBeWasmDblkRw(head(r1), kstk, nid, used, tail(r1));
    } else {
      const cp = xaObjWasmPpCopyImm(op, tail(xs), cons(op, acc));
      return xaBeWasmDblkRw(head(cp), kstk, nid, used, tail(cp));
    }
  }
}

/** Remove unreferenced `block 64 ... end` wrappers when no `try`/`delegate` is present, remapping branch depths cleanly. */
export function xaBeWasmPeepDeadBlocks(xs: unknown): unknown {
  const sc = xaBeWasmDblkScan(xs, null, 0n, new Map());
  if (al_truthy(head(sc))) {
    return xs;
  } else {
    return xaBeWasmDblkRw(xs, null, 0n, tail(sc), null);
  }
}

/** Return Wasm local index of `op` if it is a plain, non-treed, non-kconst, non-slot-resident i64 SSA var, else nil. */
// local
function xaBeWasmPlainI64Loc(op: unknown, fx_2: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return null;
  } else {
    const nm = xaAirVOpArg1(op);
    if (((xaBeWasmTreeOf(nm, fx_2) === null) &&
      (xaBeWasmKconstOf(nm, fx_2) === null) &&
      (xaBeWasmSlotOf(nm, fx_2) === null) &&
      (xaBeWasmLvt(nm, fx_2) === 126n))) {
      return xaBeWasmLoc(nm, fx_2);
    } else {
      return null;
    }
  }
}

/** Bind i64 operand `op` to its existing plain Wasm local or spill into scratch local `tmp`, returning `(list loc acc mc)`. */
// local
function xaBeWasmBindI64(op: unknown, tmp: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const lp = xaBeWasmPlainI64Loc(op, fx_2);
  if ((!(lp === null))) {
    return [lp, acc, mc];
  } else {
    const r = xaBeWasmOp(op, 126n, null, fx_2, mc, acc);
    return [tmp, xaObjWasmLocalSet(tmp, head(r)), tail(r)];
  }
}

/** Emit `add.ovf`/`sub.ovf` with constant RHS `k` (exact 1-compare overflow test, 0 temp spill for plain local LHS). */
// local
function xaBeWasmOvfConstRhs(aOp: unknown, k: unknown, addP: unknown, rn: unknown, fn0: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if ((k === 0n)) {
    const sk = xaBeWasmSlotOf(rn, fx_2);
    const r = xaBeWasmOp(aOp, 126n, null, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
    const a1 = xaBeWasmSetPre(rn, sk, 126n, fx_2, head(r));
    const a2 = ((fn0 === null) ? a1 : xaBeWasmSet(fn0, 127n, fx_2, xaObjWasmI32Const(0n, a1)));
    return cons(a2, tail(r));
  } else {
    const ba = xaBeWasmBindI64(aOp, (fx_2.get("ta") ?? null), fx_2, mc, acc);
    const la = nth(0n, ba);
    const a0 = nth(1n, ba);
    const mc1 = nth(2n, ba);
    const sk = xaBeWasmSlotOf(rn, fx_2);
    const lr = ((sk === null) ? xaBeWasmLoc(rn, fx_2) : (fx_2.get("tc") ?? null));
    const cmp = (al_truthy(addP) ? ((k > 0n) ? 83n : 85n) : ((k > 0n) ? 85n : 83n));
    const a1 = xaBeWasmAsm(a0, lget(la), i64(k), op((al_truthy(addP) ? 124n : 125n)), ltee(lr), lget(la), op(cmp));
    const a2 = ((fn0 === null) ? xaObjWasmDrop(a1) : xaBeWasmSet(fn0, 127n, fx_2, a1));
    const a3 = ((sk === null) ? a2 : xaBeWasmSetFromLocal(rn, lr, fx_2, a2));
    return cons(a3, mc1);
  }
}

/** Emit `mul.ovf` with any signed i64 constant `k` (`k != 0, 1` and not handled by pow2), or `a * a` squaring. */
// local
function xaBeWasmMulOvfRange(aOp: unknown, k: unknown, sqP: unknown, rn: unknown, fn0: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const ba = xaBeWasmBindI64(aOp, (fx_2.get("ta") ?? null), fx_2, mc, acc);
  const la = nth(0n, ba);
  const a0 = nth(1n, ba);
  const mc1 = nth(2n, ba);
  const sk = xaBeWasmSlotOf(rn, fx_2);
  const a1 = (
    al_truthy(sqP)
      ? xaBeWasmSetPre(rn, sk, 126n, fx_2, cons(126n, xaObjWasmLocalGet(la, xaObjWasmLocalGet(la, xaBeWasmSlotPre(sk, fx_2, a0)))))
      : xaBeWasmSetPre(rn, sk, 126n, fx_2, cons(126n, xaObjWasmI64Const(k, xaObjWasmLocalGet(la, xaBeWasmSlotPre(sk, fx_2, a0)))))
  );
  const lo = (al_truthy(sqP) ? -3037000499n : ((k > 0n) ? (0n - al_div(9223372036854775808n, k)) : (0n - al_div(9223372036854775807n, (0n - k)))));
  const hi = (al_truthy(sqP) ? 3037000499n : ((k > 0n) ? al_div(9223372036854775807n, k) : al_div(9223372036854775808n, (0n - k))));
  const span = (hi - lo);
  const a2 = (
    (fn0 === null)
      ? a1
      : xaBeWasmSet(fn0, 127n, fx_2, xaBeWasmAsm(a1, lget(la), i64(lo), op(125n), i64(span), op(86n)))
  );
  return cons(a2, mc1);
}

/** Emit `l.mul.ovf` with fast paths for constant multipliers (0, 1, -1, pow2, general constant range) and `a * a`. */
export function xaBeWasmMulOvfFast(ins: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const a = nth(0n, args);
  const b = nth(1n, args);
  const dsts = xaAirInstDsts(ins);
  const rn = xaAirVDstName(nth(0n, dsts));
  const fn0 = ((xaListLen(dsts) >= 2n) ? xaAirVDstName(nth(1n, dsts)) : null);
  const bImm = al_eq(xaAirVOpTag(b), sym("imm-i"));
  const aImm = (al_bool((!al_truthy(bImm))) && al_eq(xaAirVOpTag(a), sym("imm-i")));
  const vop = (al_truthy(bImm) ? a : (al_truthy(aImm) ? b : null));
  const k = (al_truthy(bImm) ? xaObjWasmNormI64(xaAirVOpArg1(b)) : (al_truthy(aImm) ? xaObjWasmNormI64(xaAirVOpArg1(a)) : null));
  if (((!(k === null)) && (k === 0n))) {
    const sk = xaBeWasmSlotOf(rn, fx_2);
    const a1 = xaBeWasmSetPre(rn, sk, 126n, fx_2, xaObjWasmI64Const(0n, xaBeWasmSlotPre(sk, fx_2, acc)));
    const a2 = ((fn0 === null) ? a1 : xaBeWasmSet(fn0, 127n, fx_2, xaObjWasmI32Const(0n, a1)));
    return cons(a2, mc);
  } else if (((!(k === null)) && (k === 1n))) {
    const sk = xaBeWasmSlotOf(rn, fx_2);
    const r = xaBeWasmOp(vop, 126n, null, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
    const a1 = xaBeWasmSetPre(rn, sk, 126n, fx_2, head(r));
    const a2 = ((fn0 === null) ? a1 : xaBeWasmSet(fn0, 127n, fx_2, xaObjWasmI32Const(0n, a1)));
    return cons(a2, tail(r));
  } else if (((!(k === null)) && (k === -1n))) {
    const ba = xaBeWasmBindI64(vop, (fx_2.get("ta") ?? null), fx_2, mc, acc);
    const la = nth(0n, ba);
    const sk = xaBeWasmSlotOf(rn, fx_2);
    const a1 = xaBeWasmSetPre(rn, sk, 126n, fx_2, cons(125n, xaObjWasmLocalGet(la, xaObjWasmI64Const(0n, xaBeWasmSlotPre(sk, fx_2, nth(1n, ba))))));
    const a2 = (
      (fn0 === null)
        ? a1
        : xaBeWasmSet(fn0, 127n, fx_2, xaBeWasmAsm(a1, lget(la), i64(-9223372036854775808n), op(81n)))
    );
    return cons(a2, nth(2n, ba));
  } else if (((!(k === null)) &&
    (k > 0n) &&
    al_truthy((() => {
      const p = xaAirOptU64Pow2Exp(k);
      return (al_bool((p > 0n)) && al_bool((p < 63n)));
    })()))) {
    const p = xaAirOptU64Pow2Exp(k);
    const ba = xaBeWasmBindI64(vop, (fx_2.get("ta") ?? null), fx_2, mc, acc);
    const la = nth(0n, ba);
    const sk = xaBeWasmSlotOf(rn, fx_2);
    const lr = ((sk === null) ? xaBeWasmLoc(rn, fx_2) : (fx_2.get("tc") ?? null));
    const a1 = xaBeWasmAsm(nth(1n, ba), lget(la), i64(p), op(134n), ltee(lr), i64(p), op(135n), lget(la), op(82n));
    const a2 = ((fn0 === null) ? xaObjWasmDrop(a1) : xaBeWasmSet(fn0, 127n, fx_2, a1));
    const a3 = ((sk === null) ? a2 : xaBeWasmSetFromLocal(rn, lr, fx_2, a2));
    return cons(a3, nth(2n, ba));
  } else if ((!(k === null))) {
    return xaBeWasmMulOvfRange(vop, k, null, rn, fn0, fx_2, mc, acc);
  } else if ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal(a, b))) {
    return xaBeWasmMulOvfRange(a, 0n, true, rn, fn0, fx_2, mc, acc);
  } else {
    return xaBeWasmOvfFast(ins, "mul", fx_2, mc, acc);
  }
}

/** Emit overflow-checked and carry ops with constant-RHS fast paths and direct plain-local reads (avoiding `ta`/`tb`/`tc`). */
export function xaBeWasmOvfFast(ins: unknown, kind: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const a = nth(0n, args);
  const b = nth(1n, args);
  const dsts = xaAirInstDsts(ins);
  const rn = xaAirVDstName(nth(0n, dsts));
  const fn0 = ((xaListLen(dsts) >= 2n) ? xaAirVDstName(nth(1n, dsts)) : null);
  if ((al_equal(kind, "add") && al_eq(xaAirVOpTag(b), sym("imm-i")))) {
    return xaBeWasmOvfConstRhs(a, xaObjWasmNormI64(xaAirVOpArg1(b)), true, rn, fn0, fx_2, mc, acc);
  } else if ((al_equal(kind, "add") && al_eq(xaAirVOpTag(a), sym("imm-i")))) {
    return xaBeWasmOvfConstRhs(b, xaObjWasmNormI64(xaAirVOpArg1(a)), true, rn, fn0, fx_2, mc, acc);
  } else if ((al_equal(kind, "sub") && al_eq(xaAirVOpTag(b), sym("imm-i")))) {
    return xaBeWasmOvfConstRhs(a, xaObjWasmNormI64(xaAirVOpArg1(b)), null, rn, fn0, fx_2, mc, acc);
  } else if ((al_equal(kind, "sub") && al_eq(xaAirVOpTag(a), sym("imm-i")) && (xaAirVOpArg1(a) === 0n))) {
    const bb = xaBeWasmBindI64(b, (fx_2.get("tb") ?? null), fx_2, mc, acc);
    const lb = nth(0n, bb);
    const sk = xaBeWasmSlotOf(rn, fx_2);
    const a1 = xaBeWasmSetPre(rn, sk, 126n, fx_2, cons(125n, xaObjWasmLocalGet(lb, xaObjWasmI64Const(0n, xaBeWasmSlotPre(sk, fx_2, nth(1n, bb))))));
    const a2 = (
      (fn0 === null)
        ? a1
        : xaBeWasmSet(fn0, 127n, fx_2, xaBeWasmAsm(a1, lget(lb), i64(-9223372036854775808n), op(81n)))
    );
    return cons(a2, nth(2n, bb));
  } else {
    const ba = xaBeWasmBindI64(a, (fx_2.get("ta") ?? null), fx_2, mc, acc);
    const la = nth(0n, ba);
    const bb = xaBeWasmBindI64(b, (fx_2.get("tb") ?? null), fx_2, nth(2n, ba), nth(1n, ba));
    const lb = nth(0n, bb);
    const a1 = nth(1n, bb);
    const mc2 = nth(2n, bb);
    const sk = xaBeWasmSlotOf(rn, fx_2);
    const lr = ((sk === null) ? xaBeWasmLoc(rn, fx_2) : (fx_2.get("tc") ?? null));
    const a2 = xaBeWasmStrCase(
      kind,
      "add"(
        xaBeWasmAsm(
          a1,
          lget(la),
          lget(lb),
          op(124n),
          ltee(lr),
          lget(la),
          op(133n),
          lget(lr),
          lget(lb),
          op(133n),
          op(131n),
          i64(0n),
          op(83n)
        )
      ),
      "sub"(
        xaBeWasmAsm(
          a1,
          lget(la),
          lget(lb),
          op(125n),
          lset(lr),
          lget(la),
          lget(lb),
          op(133n),
          lget(la),
          lget(lr),
          op(133n),
          op(131n),
          i64(0n),
          op(83n)
        )
      ),
      "addc"(xaBeWasmAsm(a1, lget(la), lget(lb), op(124n), ltee(lr), lget(la), op(84n))),
      "subc"(xaBeWasmAsm(a1, lget(la), lget(lb), op(125n), lset(lr), lget(la), lget(lb), op(84n))),
      else_(
        xaBeWasmAsm(
          a1,
          lget(la),
          lget(lb),
          op(126n),
          lset(lr),
          lget(la),
          op(80n),
          if_(127n),
          i32(0n),
          else_(),
          lget(la),
          i64(-1n),
          op(81n),
          if_(127n),
          lget(lb),
          i64(-9223372036854775808n),
          op(81n),
          else_(),
          lget(lr),
          lget(la),
          op(127n),
          lget(lb),
          op(82n),
          end(),
          end()
        )
      )
    );
    const a3 = ((fn0 === null) ? xaObjWasmDrop(a2) : xaBeWasmSet(fn0, 127n, fx_2, a2));
    const a4 = ((sk === null) ? a3 : xaBeWasmSetFromLocal(rn, lr, fx_2, a3));
    return cons(a4, mc2);
  }
}

/** True when `st` is a positive power-of-two SIMD induction step in `{1, 8, 16, 32, 64, 128, 256}`. */
// local
function xaBeWasmVlhStepP(st: unknown): unknown {
  return (
    al_bool((st === 1n)) ||
    (
      al_bool((st === 8n)) ||
      (
        al_bool((st === 16n)) ||
        (
          al_bool((st === 32n)) ||
          (al_bool((st === 64n)) || (al_bool((st === 128n)) || al_bool((st === 256n))))
        )
      )
    )
  );
}

/** True when AIR type `ty` is a 64-bit integer/word type (`i64`, `val`, or `ptr`). */
export function xaBeWasmVlhI64TyP(ty: unknown): unknown {
  const s = xaBeWasmTyname(ty);
  return (al_equal(s, "i64") || (al_equal(s, "val") || al_equal(s, "ptr")));
}

/** Collect `(l.sar x (i sh))` (`sh in {1, 2, 3}`) and `(l.shl sar-v (i k))` (`k in {1, 2, 3}`) into `sarm` (`dn -> (root sh sc delta)`). */
// local
function xaBeWasmVlhSarInst(ins: unknown, aff: unknown, sarm: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const ds = xaAirInstDsts(ins);
  const args = xaAirInstArgs(ins);
  if ((!(pairp(ds) &&
    (tail(ds) === null) &&
    al_truthy(xaBeWasmVlhI64TyP(xaAirVDstType(head(ds)))) &&
    pairp(args) &&
    pairp(tail(args))))) {
    return sarm;
  } else {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    const dn = al_str(xaAirVDstName(head(ds)));
    if ((al_equal(op, "l.sar") &&
      al_eq(xaAirVOpTag(a0), sym("var")) &&
      al_eq(xaAirVOpTag(a1), sym("imm-i")))) {
      const sh = xaAirVOpArg1(a1);
      if (((sh === 1n) || (sh === 2n) || (sh === 3n))) {
        const vn = al_str(xaAirVOpArg1(a0));
        const p = (aff.get(vn) ?? null);
        const pow = ((sh === 1n) ? 2n : ((sh === 2n) ? 4n : 8n));
        if ((p === null)) {
          return mapPut(sarm, dn, [vn, sh, 1n, 0n]);
        } else if (((al_div(tail(p), pow) * pow) === tail(p))) {
          return mapPut(sarm, dn, [head(p), sh, 1n, al_div(tail(p), pow)]);
        } else {
          return sarm;
        }
      } else {
        return sarm;
      }
    } else if ((al_equal(op, "l.shl") &&
      al_eq(xaAirVOpTag(a0), sym("var")) &&
      al_eq(xaAirVOpTag(a1), sym("imm-i")))) {
      const k = xaAirVOpArg1(a1);
      if (((k === 1n) || (k === 2n) || (k === 3n))) {
        const vn = al_str(xaAirVOpArg1(a0));
        const sp = (sarm.get(vn) ?? null);
        const sc = ((k === 1n) ? 2n : ((k === 2n) ? 4n : 8n));
        if (((!(sp === null)) && (nth(2n, sp) === 1n))) {
          return mapPut(sarm, dn, [nth(0n, sp), nth(1n, sp), sc, (nth(3n, sp) * sc)]);
        } else {
          return sarm;
        }
      } else {
        return sarm;
      }
    } else {
      return sarm;
    }
  }
}

/** Collect shift/scale index descriptors across instructions `ii..n-1` of one block. */
// local
function xaBeWasmVlhSarInsts(insts: unknown, ii: unknown, n: unknown, aff: unknown, sarm: unknown): unknown {
  if ((ii >= n)) {
    return sarm;
  } else {
    return xaBeWasmVlhSarInsts(insts, al_wrap((ii + 1n)), n, aff, xaBeWasmVlhSarInst(xaAirVInstAt(insts, ii), aff, sarm));
  }
}

/** Collect shift/scale index descriptors across all blocks `bi..nb-1`. */
// local
function xaBeWasmVlhSarBlks(blks: unknown, bi: unknown, nb: unknown, aff: unknown, sarm: unknown): unknown {
  if ((bi >= nb)) {
    return sarm;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    return xaBeWasmVlhSarBlks(blks, al_wrap((bi + 1n)), nb, aff, xaBeWasmVlhSarInsts(insts, 0n, xaAirVNinsts(insts), aff, sarm));
  }
}

/** Match SIMD byte-offset var `onm` against `((iv >> sh) * sc) + k`, returning `(list sh sc k)` or nil. */
// local
function xaBeWasmVlhMatchOff(onm: unknown, ivNm: unknown, aff: unknown, sarm: unknown): unknown {
  const ap = (aff.get(onm) ?? null);
  const u = ((ap === null) ? onm : head(ap));
  const du = ((ap === null) ? 0n : tail(ap));
  if (al_equal(u, ivNm)) {
    return [0n, 1n, du];
  } else {
    const sp = (sarm.get(u) ?? null);
    if (((!(sp === null)) && al_equal(nth(0n, sp), ivNm))) {
      return [nth(1n, sp), nth(2n, sp), (nth(3n, sp) + du)];
    } else {
      return null;
    }
  }
}

/** Scan body instructions `ii..n-1` collecting hoistable `v.load`/`v.store` spans `(base, sh, sc) -> (bsym sh sc lo hi keys)`. */
// local
function xaBeWasmVlhCollect(insts: unknown, ii: unknown, n: unknown, bi: unknown, ivNm: unknown, defs: unknown, hpm: unknown, invMap: unknown, aff: unknown, sarm: unknown, cands: unknown): unknown {
  if ((ii >= n)) {
    return cands;
  } else {
    const ins = xaAirVInstAt(insts, ii);
    const op = al_str(xaAirInstOp(ins));
    if ((!(al_equal(op, "v.load") || al_equal(op, "v.store")))) {
      return xaBeWasmVlhCollect(insts, al_wrap((ii + 1n)), n, bi, ivNm, defs, hpm, invMap, aff, sarm, cands);
    } else {
      const args = xaAirInstArgs(ins);
      const bop = nth(1n, args);
      const oop = nth(2n, args);
      if ((!(al_eq(xaAirVOpTag(bop), sym("var")) && al_eq(xaAirVOpTag(oop), sym("var"))))) {
        return xaBeWasmVlhCollect(insts, al_wrap((ii + 1n)), n, bi, ivNm, defs, hpm, invMap, aff, sarm, cands);
      } else {
        const bsym = xaAirVOpArg1(bop);
        const bnm = al_str(bsym);
        const invOk = (
          (!((hpm.get(bnm) ?? null) === null))
            ? al_bool((!((invMap.get(bnm) ?? null) === null)))
            : al_bool(((defs.get(bnm) ?? null) === null))
        );
        const mt = (al_truthy(invOk) ? xaBeWasmVlhMatchOff(al_str(xaAirVOpArg1(oop)), ivNm, aff, sarm) : null);
        if ((mt === null)) {
          return xaBeWasmVlhCollect(insts, al_wrap((ii + 1n)), n, bi, ivNm, defs, hpm, invMap, aff, sarm, cands);
        } else {
          const sh = nth(0n, mt);
          const sc = nth(1n, mt);
          const k = nth(2n, mt);
          const e = (k + 16n);
          const ck = (bnm + (bytesByte(0n) + (al_str(sh) + (":" + al_str(sc)))));
          const prev = (cands.get(ck) ?? null);
          const key = al_wrap((al_wrap((bi * 4294967296n)) + ii));
          const ent = (
            (prev === null)
              ? [bsym, sh, sc, k, e, [key]]
              : [
                bsym,
                sh,
                sc,
                ((k < nth(3n, prev)) ? k : nth(3n, prev)),
                ((e > nth(4n, prev)) ? e : nth(4n, prev)),
                cons(key, nth(5n, prev))
              ]
          );
          return xaBeWasmVlhCollect(insts, al_wrap((ii + 1n)), n, bi, ivNm, defs, hpm, invMap, aff, sarm, mapPut(cands, ck, ent));
        }
      }
    }
  }
}

/** Verify a 2-block loop `(lh, body)` has no safepoints/growth and collect all defs in `lh..body`. */
// local
function xaBeWasmVlhScanPure(insts: unknown, ii: unknown, n: unknown, ng: unknown, defs: unknown): unknown {
  if ((ii >= n)) {
    return cons(true, defs);
  } else {
    const ins = xaAirVInstAt(insts, ii);
    if ((al_truthy(xaBeWasmSafepointP(ins, ng)) || al_truthy(xaBeWasmMayGrowP(ins, ng)))) {
      return cons(null, defs);
    } else {
      return xaBeWasmVlhScanPure(insts, al_wrap((ii + 1n)), n, ng, xaBeWasmLhAddParams(xaAirInstDsts(ins), defs));
    }
  }
}

/** Validate single back-edge from `body` to `lh`, returning `(cons step inv-map)` or nil. */
// local
function xaBeWasmVlhChkBack(args: unknown, ivPi: unknown, ivNm: unknown, hps: unknown, aff: unknown, hpm: unknown): unknown {
  if ((ivPi >= xaListLen(args))) {
    return null;
  } else {
    const a = nth(ivPi, args);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return null;
    } else {
      const ap = (aff.get(al_str(xaAirVOpArg1(a))) ?? null);
      if (((!(ap === null)) && al_equal(head(ap), ivNm) && al_truthy(xaBeWasmVlhStepP(tail(ap))))) {
        return cons(tail(ap), xaBeWasmVlhKeepInv(hps, args, hpm));
      } else {
        return null;
      }
    }
  }
}

/** Keep only header params in `inv` passed unchanged on the back-edge. */
// local
function xaBeWasmVlhKeepInv(hps: unknown, args: unknown, inv: unknown): unknown {
  if (((hps === null) || (args === null))) {
    return inv;
  } else {
    const pn = al_str(xaAirVDstName(head(hps)));
    const a = head(args);
    const same = (al_eq(xaAirVOpTag(a), sym("var")) && al_equal(al_str(xaAirVOpArg1(a)), pn));
    return xaBeWasmVlhKeepInv(tail(hps), tail(args), (al_truthy(same) ? inv : mapPut(inv, pn, null)));
  }
}

/** Find instruction defining `nm` in `insts` (0..n-1), or nil. */
// local
function xaBeWasmVlhFindDef(insts: unknown, ii: unknown, n: unknown, nm: unknown): unknown {
  if ((ii >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, ii);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && al_equal(al_str(xaAirVDstName(head(ds))), nm))) {
      return ins;
    } else {
      return xaBeWasmVlhFindDef(insts, al_wrap((ii + 1n)), n, nm);
    }
  }
}

/** Find index of header parameter named `nm` in `ps`, or -1. */
// local
function xaBeWasmVlhParamIdx(ps: unknown, nm: unknown, i: unknown): unknown {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(al_str(xaAirVDstName(head(ps))), nm)) {
    return i;
  } else {
    return xaBeWasmVlhParamIdx(tail(ps), nm, al_wrap((i + 1n)));
  }
}

/** Build header parameter name map `pn -> t`. */
// local
function xaBeWasmVlhHpm(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaBeWasmVlhHpm(tail(ps), mapPut(m, al_str(xaAirVDstName(head(ps))), true));
  }
}

/** Normalize `inm` through `aff` with scale 1, returning `(root . delta)`. */
// local
function xaBeWasmVlhNorm1(inm: unknown, aff: unknown): unknown {
  const ap = (aff.get(inm) ?? null);
  if ((ap === null)) {
    return cons(inm, 0n);
  } else {
    return ap;
  }
}

/** Commit valid SIMD candidate spans `cks` into `(cons skip-map check-specs)`. */
// local
function xaBeWasmVlhCommit(cks: unknown, cands: unknown, ivSym: unknown, limOp: unknown, step: unknown, inclP: unknown, skip: unknown, specs: unknown): unknown {
  if ((cks === null)) {
    return cons(skip, specs);
  } else {
    const e = (cands.get(head(cks)) ?? null);
    const lo = nth(3n, e);
    const hi = nth(4n, e);
    if (((hi > lo) && ((hi - lo) <= 4096n) && (lo >= -2147483648n) && (hi <= 2147483647n))) {
      return xaBeWasmVlhCommit(tail(cks), cands, ivSym, limOp, step, inclP, xaBeWasmVlhAddKeys(nth(5n, e), skip), cons([nth(0n, e), ivSym, limOp, nth(1n, e), nth(2n, e), step, lo, hi, inclP], specs));
    } else {
      return xaBeWasmVlhCommit(tail(cks), cands, ivSym, limOp, step, inclP, skip, specs);
    }
  }
}

/** Add instruction keys `ks` into skip map `m`. */
// local
function xaBeWasmVlhAddKeys(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaBeWasmVlhAddKeys(tail(ks), mapPut(m, head(ks), true));
  }
}

/** Analyze one clean 2-block SIMD loop `(lh, lh+1)` for 2-version hoisted bounds checks, returning `(cons skip specs)` or nil. */
// local
function xaBeWasmVlhOneLoop(blks: unknown, lh: unknown, le: unknown, stgts: unknown, bidx: unknown, ng: unknown, valtbl: unknown, aff: unknown, sarm: unknown): unknown {
  if (((!(le === al_wrap((lh + 1n)))) || (!((stgts.get(lh) ?? null) === null)))) {
    return null;
  } else {
    const hb = xaAirVBlkAt(blks, lh);
    const bb = xaAirVBlkAt(blks, le);
    const htm = xaAirBlkTerm(hb);
    const btm = xaAirBlkTerm(bb);
    if ((!((!(htm === null)) &&
      al_equal(al_str(xaAirTermOp(htm)), "br") &&
      (!(btm === null)) &&
      al_equal(al_str(xaAirTermOp(btm)), "jump") &&
      (xaAirBlkParams(bb) === null) &&
      al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(btm)))), al_str(xaAirBlkName(hb)))))) {
      return null;
    } else {
      const targs = xaAirTermArgs(htm);
      const ti0 = (bidx.get(al_str(xaAirVOpArg1(nth(1n, targs)))) ?? null);
      const ti1 = (bidx.get(al_str(xaAirVOpArg1(nth(2n, targs)))) ?? null);
      const bodyTrue = (
        al_equal(ti0, le) &&
        (al_bool((!(ti1 === null))) && (al_bool((ti1 < lh)) || al_bool((ti1 > le))))
      );
      const exitTrue = (
        al_equal(ti1, le) &&
        (al_bool((!(ti0 === null))) && (al_bool((ti0 < lh)) || al_bool((ti0 > le))))
      );
      if ((!(al_truthy(bodyTrue) || al_truthy(exitTrue)))) {
        return null;
      } else {
        const hinsts = xaAirBlkInsts(hb);
        const binsts = xaAirBlkInsts(bb);
        const ca = nth(0n, targs);
        const cins = (
          al_eq(xaAirVOpTag(ca), sym("var"))
            ? xaBeWasmVlhFindDef(hinsts, 0n, xaAirVNinsts(hinsts), al_str(xaAirVOpArg1(ca)))
            : null
        );
        const cop = ((cins === null) ? "" : al_str(xaAirInstOp(cins)));
        const inclP = al_or(
          (al_truthy(bodyTrue) ? al_equal(cop, "l.le") : null),
          () => (al_truthy(exitTrue) ? al_equal(cop, "l.gt") : null)
        );
        const exclP = al_or(
          (al_truthy(bodyTrue) ? al_equal(cop, "l.lt") : null),
          () => (al_truthy(exitTrue) ? al_equal(cop, "l.ge") : null)
        );
        if ((!(al_truthy(inclP) || al_truthy(exclP)))) {
          return null;
        } else {
          const cargs = xaAirInstArgs(cins);
          const lhs = nth(0n, cargs);
          const limOp = nth(1n, cargs);
          const ivAp = (al_eq(xaAirVOpTag(lhs), sym("var")) ? xaBeWasmVlhNorm1(al_str(xaAirVOpArg1(lhs)), aff) : null);
          const hps = xaAirBlkParams(hb);
          const ivNm = (((!(ivAp === null)) && (tail(ivAp) === 0n)) ? head(ivAp) : null);
          const ivPi = ((ivNm === null) ? -1n : xaBeWasmVlhParamIdx(hps, ivNm, 0n));
          const ivOk = ((ivPi >= 0n) ? xaBeWasmVlhI64TyP(xaAirVDstType(nth(ivPi, hps))) : null);
          const p1 = (
            (!al_truthy(ivOk))
              ? cons(null, null)
              : xaBeWasmVlhScanPure(hinsts, 0n, xaAirVNinsts(hinsts), ng, new Map())
          );
          const p2 = (
            (!al_truthy(head(p1)))
              ? cons(null, null)
              : xaBeWasmVlhScanPure(binsts, 0n, xaAirVNinsts(binsts), ng, tail(p1))
          );
          if (((!al_truthy(ivOk)) || (!al_truthy(head(p2))) || (xaAirVNinsts(binsts) > 64n))) {
            return null;
          } else {
            const defs = tail(p2);
            const hpm = xaBeWasmVlhHpm(hps, new Map());
            const ber = xaBeWasmVlhChkBack(xaAirVOpArg2(head(xaAirTermArgs(btm))), ivPi, ivNm, hps, aff, hpm);
            if ((ber === null)) {
              return null;
            } else {
              const step = head(ber);
              const inv = tail(ber);
              const limOk = (
                (al_eq(xaAirVOpTag(limOp), sym("imm-i")) &&
                  (xaAirVOpArg1(limOp) > -34359738368n) &&
                  (xaAirVOpArg1(limOp) <= 34359738368n))
                  ? true
                  : (
                    al_eq(xaAirVOpTag(limOp), sym("var"))
                      ? (
                        al_truthy(xaBeWasmVlhI64TyP(xaAirVOpType(limOp, valtbl)))
                          ? (() => {
                            const lnm = al_str(xaAirVOpArg1(limOp));
                            if ((!((hpm.get(lnm) ?? null) === null))) {
                              return al_bool((!((inv.get(lnm) ?? null) === null)));
                            } else {
                              return al_bool(((defs.get(lnm) ?? null) === null));
                            }
                          })()
                          : null
                      )
                      : null
                  )
              );
              if ((!al_truthy(limOk))) {
                return null;
              } else {
                const cands = xaBeWasmVlhCollect(binsts, 0n, xaAirVNinsts(binsts), le, ivNm, defs, hpm, inv, aff, sarm, new Map());
                const cm = (
                  (al_len(cands) === 0n)
                    ? null
                    : xaBeWasmVlhCommit(mapKeys(cands), cands, xaAirVDstName(nth(ivPi, hps)), limOp, step, inclP, new Map(), null)
                );
                if (((cm === null) || (tail(cm) === null))) {
                  return null;
                } else {
                  return cm;
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Plan 2-version SIMD loop bounds-check hoisting across all loops `hs` in `scfg`; returns map `lh -> (skip . specs)`. */
// local
function xaBeWasmVlhAll(hs: unknown, blks: unknown, lend: unknown, stgts: unknown, bidx: unknown, ng: unknown, valtbl: unknown, aff: unknown, sarm: unknown, acc: unknown): unknown {
  if ((hs === null)) {
    return acc;
  } else {
    const lh = head(hs);
    const r = xaBeWasmVlhOneLoop(blks, lh, (lend.get(lh) ?? null), stgts, bidx, ng, valtbl, aff, sarm);
    return xaBeWasmVlhAll(tail(hs), blks, lend, stgts, bidx, ng, valtbl, aff, sarm, ((r === null) ? acc : mapPut(acc, lh, r)));
  }
}

/** Map block name strings to block indices `0..nb-1` for SIMD loop hoisting. */
// local
function xaBeWasmVlhBidx(blks: unknown, bi: unknown, nb: unknown, m: unknown): unknown {
  if ((bi >= nb)) {
    return m;
  } else {
    return xaBeWasmVlhBidx(blks, al_wrap((bi + 1n)), nb, mapPut(m, al_str(xaAirBlkName(xaAirVBlkAt(blks, bi))), bi));
  }
}

/** Build map `lh -> (skip-map . check-specs)` of hoistable 2-block SIMD loops for structured CFG `scfg`. */
export function xaBeWasmVlhPlan(blks: unknown, nb: unknown, scfg: unknown, ng: unknown, valtbl: unknown, aff: unknown): unknown {
  if ((scfg === null)) {
    return new Map();
  } else {
    const lend = nth(1n, scfg);
    if ((al_len(lend) === 0n)) {
      return new Map();
    } else {
      const sarm = xaBeWasmVlhSarBlks(blks, 0n, nb, aff, new Map());
      return xaBeWasmVlhAll(mapKeys(lend), blks, lend, nth(3n, scfg), xaBeWasmVlhBidx(blks, 0n, nb, new Map()), ng, valtbl, aff, sarm, new Map());
    }
  }
}

/** Apply `(x >> sh) * sc` on i64 top-of-stack for SIMD hoisted bounds check. */
// local
function xaBeWasmVlhScale(sh: unknown, sc: unknown, acc: unknown): unknown {
  const a0 = ((sh > 0n) ? xaObjWasmOp(135n, xaObjWasmI64Const(sh, acc)) : acc);
  if ((sc === 1n)) {
    return a0;
  } else if ((sc === 2n)) {
    return xaObjWasmOp(134n, xaObjWasmI64Const(1n, a0));
  } else if ((sc === 4n)) {
    return xaObjWasmOp(134n, xaObjWasmI64Const(2n, a0));
  } else {
    return xaObjWasmOp(134n, xaObjWasmI64Const(3n, a0));
  }
}

/** Push exact last loop-counter value `iv_max` (handles both inclusive `<= lim` and exclusive `< lim`). */
// local
function xaBeWasmVlhPushIvmax(ivOp: unknown, limOp: unknown, step: unknown, inclP: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const r0 = xaBeWasmOp(limOp, 126n, null, fx_2, mc, acc);
  const a0 = (al_truthy(inclP) ? head(r0) : xaObjWasmOp(125n, xaObjWasmI64Const(1n, head(r0))));
  if ((step === 1n)) {
    return cons(a0, tail(r0));
  } else {
    const ta = (fx_2.get("ta") ?? null);
    const a1 = xaObjWasmLocalTee(ta, a0);
    const r1 = xaBeWasmOp(ivOp, 126n, null, fx_2, tail(r0), xaObjWasmLocalGet(ta, a1));
    const a2 = (() => {
      const __th_1 = head(r1);
      const __th_2 = xaObjWasmOp(125n, __th_1);
      const __th_3 = xaObjWasmI64Const((step - 1n), __th_2);
      const __th_4 = xaObjWasmOp(131n, __th_3);
      return xaObjWasmOp(125n, __th_4);
    })();
    return cons(a2, tail(r1));
  }
}

/** Push i32 boolean (`1` = safe, `0` = fallback) checking `[base + off - 4096] <=u (memlim - span)`. */
// local
function xaBeWasmVlhChkLe(span: unknown, fx_2: unknown, acc: unknown): unknown {
  const lim = xaBeWasmGLim(span);
  if ((lim === null)) {
    const __th_1 = acc;
    const __th_2 = xaObjWasmGlobalGet(xaBeWasmGMemlim(), __th_1);
    const __th_3 = xaObjWasmI64Const(span, __th_2);
    const __th_4 = xaObjWasmOp(125n, __th_3);
    return xaObjWasmOp(88n, __th_4);
  } else {
    return xaObjWasmOp(88n, xaObjWasmGlobalGet(lim, acc));
  }
}

/** Push non-trapping i32 boolean (`1` if all SIMD accesses in `specs` stay in `[4096, memlim)`, else `0`). */
export function xaBeWasmVlhEmitGuard(specs: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const s0 = head(specs);
  const ivOp = [sym("var"), nth(1n, s0)];
  const limOp = nth(2n, s0);
  const step = nth(5n, s0);
  const inclP = nth(8n, s0);
  const r0 = xaBeWasmOp(ivOp, 126n, null, fx_2, mc, acc);
  const r1 = xaBeWasmOp(limOp, 126n, null, fx_2, tail(r0), head(r0));
  const a1 = xaObjWasmIf(127n, xaObjWasmOp((al_truthy(inclP) ? 85n : 89n), head(r1)));
  const a2 = xaObjWasmElse(xaObjWasmI32Const(1n, a1));
  const r2 = xaBeWasmOp(ivOp, 126n, null, fx_2, tail(r1), a2);
  const a3 = xaObjWasmOp(89n, xaObjWasmI64Const(-34359738368n, head(r2)));
  const r3 = xaBeWasmOp(limOp, 126n, null, fx_2, tail(r2), a3);
  const a4 = xaObjWasmOp(113n, xaObjWasmOp(87n, xaObjWasmI64Const(34359738368n, head(r3))));
  const r4 = xaBeWasmVlhPushIvmax(ivOp, limOp, step, inclP, fx_2, tail(r3), a4);
  const a5 = xaObjWasmLocalSet((fx_2.get("tb") ?? null), head(r4));
  const r4b = xaBeWasmOp(ivOp, 126n, null, fx_2, tail(r4), xaObjWasmLocalGet((fx_2.get("tb") ?? null), a5));
  const a5b = xaObjWasmOp(
    113n,
    xaObjWasmOp(89n, xaObjWasmI64Const(al_wrap((step * 8n)), xaObjWasmOp(125n, head(r4b))))
  );
  const r5 = xaBeWasmVlhGuardSpecs(specs, ivOp, fx_2, tail(r4b), a5b);
  return cons(xaObjWasmEnd(head(r5)), tail(r5));
}

/** AND per-spec endpoint checks `[iv_0, iv_max]` onto the i32 guard value on top of stack (`$tb` holds `iv_max`). */
// local
function xaBeWasmVlhGuardSpecs(specs: unknown, ivOp: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return cons(acc, mc);
  } else {
    const s = head(specs);
    const baseOp = [sym("var"), nth(0n, s)];
    const sh = nth(3n, s);
    const sc = nth(4n, s);
    const lo = nth(6n, s);
    const span = (nth(7n, s) - lo);
    const r0 = xaBeWasmOp(baseOp, 126n, null, fx_2, mc, acc);
    const r1 = xaBeWasmOp(ivOp, 126n, null, fx_2, tail(r0), head(r0));
    const a1 = (() => {
      const __th_1 = xaBeWasmVlhScale(sh, sc, head(r1));
      const __th_2 = xaObjWasmOp(124n, __th_1);
      const __th_3 = xaObjWasmI64Const((lo - 4096n), __th_2);
      const __th_4 = xaObjWasmOp(124n, __th_3);
      const __th_5 = xaBeWasmVlhChkLe(span, fx_2, __th_4);
      return xaObjWasmOp(113n, __th_5);
    })();
    const r2 = xaBeWasmOp(baseOp, 126n, null, fx_2, tail(r1), a1);
    const a2 = (() => {
      const __th_1 = xaBeWasmVlhScale(sh, sc, xaObjWasmLocalGet((fx_2.get("tb") ?? null), head(r2)));
      const __th_2 = xaObjWasmOp(124n, __th_1);
      const __th_3 = xaObjWasmI64Const((lo - 4096n), __th_2);
      const __th_4 = xaObjWasmOp(124n, __th_3);
      const __th_5 = xaBeWasmVlhChkLe(span, fx_2, __th_4);
      return xaObjWasmOp(113n, __th_5);
    })();
    return xaBeWasmVlhGuardSpecs(tail(specs), ivOp, fx_2, tail(r2), a2);
  }
}

/**
 * Emit unchecked i32 address `wrap(base + off)` for a loop-hoisted proven-in-bounds SIMD access; returns `(list acc mc mo)`.
 * Compute an already-proven-safe unchecked i32 address `(base + off)` for `v.load`/`v.store`, reusing hoisted
 * `b32-map` locals and `mchk-span["aff"]` constant displacements when available so SIMD loops emit `i32.add` + `off=k`.
 */
export function xaBeWasmVmemAddrUnck(base: unknown, off: unknown, maxMo: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const bm = (fx_2.get("b32-map") ?? null);
  const bl = (
    ((!(bm === null)) && al_eq(xaAirVOpTag(base), sym("var")))
      ? (bm.get(al_str(xaAirVOpArg1(base))) ?? null)
      : null
  );
  const sp = (fx_2.get("mchk-span") ?? null);
  const aff = ((sp === null) ? null : (sp.get("aff") ?? null));
  const ap = (
    ((!(aff === null)) && al_eq(xaAirVOpTag(off), sym("var")))
      ? (aff.get(al_str(xaAirVOpArg1(off))) ?? null)
      : null
  );
  const il = (
    ((!(bm === null)) && (!(ap === null)) && (tail(ap) >= 0n) && (tail(ap) <= maxMo))
      ? (bm.get(head(ap)) ?? null)
      : null
  );
  if ((!(il === null))) {
    const r0 = (
      (!(bl === null))
        ? cons(xaObjWasmLocalGet(bl, acc), mc)
        : (() => {
          const rb = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
          return cons(xaObjWasmOp(167n, head(rb)), tail(rb));
        })()
    );
    return [xaObjWasmOp(106n, xaObjWasmLocalGet(il, head(r0))), tail(r0), tail(ap)];
  } else if (al_eq(xaAirVOpTag(off), sym("imm-i"))) {
    const k = xaAirVOpArg1(off);
    const r0 = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
    if (((k >= 0n) && (k <= maxMo))) {
      return [xaObjWasmOp(167n, head(r0)), tail(r0), k];
    } else {
      return [xaObjWasmOp(167n, xaObjWasmOp(124n, xaObjWasmI64Const(k, head(r0)))), tail(r0), 0n];
    }
  } else {
    const r0 = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
    const r1 = xaBeWasmOp(off, 126n, null, fx_2, tail(r0), head(r0));
    return [xaObjWasmOp(167n, xaObjWasmOp(124n, head(r1))), tail(r1), 0n];
  }
}

/** Merge extra skip keys `ks` from `extra` into `base-skip` map. */
export function xaBeWasmVlhMergeSkip(ks: unknown, extra: unknown, baseSkip: unknown): unknown {
  if ((ks === null)) {
    return baseSkip;
  } else {
    return xaBeWasmVlhMergeSkip(tail(ks), extra, mapPut(baseSkip, head(ks), true));
  }
}

/** Emit `v.load` or `v.store` (unchecked fast path when `mchk-skip` covers `(bi, ii)`, else `xa-be-wasm-vmem-addr`). */
export function xaBeWasmEmitVmem(ins: unknown, bi: unknown, ii: unknown, storeP: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  const _vi = xaBeWasmVinfo((al_truthy(storeP) ? xaBeWasmVopTy(nth(3n, args), fx_2) : xaAirVDstType(head(dsts))));
  const skip = (fx_2.get("mchk-skip") ?? null);
  const unck = (
    al_bool((!(skip === null))) &&
    al_bool((!((skip.get(al_wrap((al_wrap((bi * 4294967296n)) + ii))) ?? null) === null)))
  );
  const r0 = (al_truthy(unck) ? xaBeWasmVmemAddrUnck(nth(1n, args), nth(2n, args), 4096n, fx_2, mc, acc) : (al_truthy(xaBeWasmInlineMemP(bi, fx_2, mc)) ? (() => {
    const ri = xaBeWasmAddrInline(nth(1n, args), nth(2n, args), 16n, fx_2, mc, acc);
    return [head(ri), tail(ri), xaBeWasmMoff(nth(2n, args))];
  })() : xaBeWasmVmemAddr(nth(1n, args), nth(2n, args), fx_2, mc, acc)));
  if (al_truthy(storeP)) {
    const r1 = xaBeWasmOp(nth(3n, args), 123n, null, fx_2, nth(1n, r0), head(r0));
    return cons(xaBeWasmStoreTyO("vec", nth(2n, r0), head(r1)), tail(r1));
  } else {
    return cons(
      xaBeWasmSet(xaAirVDstName(head(dsts)), 123n, fx_2, xaBeWasmLoadTyO("vec", nth(2n, r0), head(r0))),
      nth(1n, r0)
    );
  }
}

/** Emit `h.const`, `l.fix.word`, `l.tag`, or `l.addr` with direct shadow-slot pre-push when `d0` is slot-resident. */
export function xaBeWasmEmitSlotOp(ins: unknown, op: unknown, d0: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const sk = xaBeWasmSlotOf(d0, fx_2);
  return xaBeWasmStrCase(
    op,
    "h.const"(
      (
        (!(xaBeWasmKconstOf(d0, fx_2) === null))
          ? cons(acc, mc)
          : (() => {
            const vt = xaBeWasmLvt(d0, fx_2);
            const r = xaBeWasmOp(head(args), vt, true, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
            return cons(xaBeWasmSetPre(d0, sk, vt, fx_2, head(r)), tail(r));
          })()
      )
    ),
    "l.fix.word"(
      (
        al_truthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0"))
          ? xaBeWasmMove(ins, fx_2, mc, acc)
          : (() => {
            const r = xaBeWasmOp(head(args), 126n, null, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
            return cons(xaBeWasmSetPre(d0, sk, 126n, fx_2, cons(131n, xaObjWasmI64Const(-8n, head(r)))), tail(r));
          })()
      )
    ),
    "l.tag"(
      (() => {
        const r = xaBeWasmOp(head(args), 126n, null, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
        return cons(
          xaBeWasmSetPre(d0, sk, 126n, fx_2, cons(124n, xaObjWasmI64Const(xaAirVOpArg1(nth(1n, args)), head(r)))),
          tail(r)
        );
      })()
    ),
    else_(
      (() => {
        const r = xaBeWasmOp(head(args), 126n, null, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
        return cons(xaBeWasmSetPre(d0, sk, 126n, fx_2, cons(131n, xaObjWasmI64Const(-8n, head(r)))), tail(r));
      })()
    )
  );
}

/** Fast exact f32 bit pattern for common float constants, avoiding `f64.const + f32.demote_f64` (returns u32 bits or nil). */
export function xaBeWasmF32ExactBits(f64Bits: unknown): unknown {
  if ((f64Bits === 0n)) {
    return 0n;
  } else if ((f64Bits === -9223372036854775808n)) {
    return 2147483648n;
  } else if ((f64Bits === 4607182418800017408n)) {
    return 1065353216n;
  } else if ((f64Bits === -4616189618054758400n)) {
    return 3212836864n;
  } else if ((f64Bits === 4602678819172646912n)) {
    return 1056964608n;
  } else if ((f64Bits === 4611686018427387904n)) {
    return 1073741824n;
  } else {
    return null;
  }
}

