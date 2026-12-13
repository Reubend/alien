// [Alien pure view (ts) | 138 fns, 0 structs | 3 effectful]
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

/** Push a pure unary op expression onto the Wasm stack; returns `(list acc mc valtype)`. */
// local
function xaBeWasmPushUnary(ins: unknown, op: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const src = ((ty === null) ? head(args) : nth(1n, args));
  const d = head(xaAirInstDsts(ins));
  const dt = xaBeWasmTyname(xaAirVDstType(d));
  const sty = xaBeWasmOpty(src, fx);
  return xaBeWasmStrCase(
    op,
    "l.zext"(
      (
        al_equal(sty, "b1")
          ? (() => {
            const r = xaBeWasmOp(src, 127n, null, fx, mc, acc);
            return [cons(173n, head(r)), tail(r), 126n];
          })()
          : (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            const zm = xaBeWasmZmask(sty);
            return [
              ((zm === null) ? head(r) : ((zm === 4294967295n) ? cons(173n, cons(167n, head(r))) : cons(131n, xaObjWasmI64Const(zm, head(r))))),
              tail(r),
              126n
            ];
          })()
      )
    ),
    "l.sext"(
      (
        al_equal(sty, "b1")
          ? (() => {
            const r = xaBeWasmOp(src, 127n, null, fx, mc, xaObjWasmI64Const(0n, acc));
            return [cons(125n, cons(173n, head(r))), tail(r), 126n];
          })()
          : (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            return [xaBeWasmWrap(dt, xaBeWasmWrap(sty, head(r))), tail(r), 126n];
          })()
      )
    ),
    "l.trunc"(
      (
        al_equal(dt, "b1")
          ? (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            return [cons(113n, xaObjWasmI32Const(1n, cons(167n, head(r)))), tail(r), 127n];
          })()
          : (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            return [xaBeWasmWrap(dt, head(r)), tail(r), 126n];
          })()
      )
    ),
    "l.bitcast"(
      (() => {
        const svt = xaBeWasmVt(sty);
        const dvt = xaBeWasmVt(dt);
        if ((al_eq(xaAirVOpTag(src), sym("imm-i")) && (dvt === 124n))) {
          return [xaObjWasmF64ConstBits(xaAirVOpArg1(src), acc), mc, 124n];
        } else if ((al_eq(xaAirVOpTag(src), sym("imm-i")) && (dvt === 125n))) {
          return [xaObjWasmF32ConstBits(xaAirVOpArg1(src), acc), mc, 125n];
        } else {
          const r = xaBeWasmOp(src, svt, null, fx, mc, acc);
          const a1 = (((svt === 125n) && (dvt === 126n)) ? cons(172n, cons(188n, head(r))) : (((svt === 126n) && (dvt === 125n)) ? cons(190n, cons(167n, head(r))) : xaBeWasmConv(svt, dvt, head(r))));
          const a2 = (((dvt === 126n) && al_equal(dt, "i32") && (!(svt === 125n))) ? cons(196n, a1) : a1);
          return [a2, tail(r), dvt];
        }
      })()
    ),
    "l.not"(
      (
        al_equal(dt, "b1")
          ? (() => {
            const r = xaBeWasmOp(src, 127n, null, fx, mc, acc);
            return [cons(69n, head(r)), tail(r), 127n];
          })()
          : (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            return [xaBeWasmWrap(dt, cons(133n, xaObjWasmI64Const(-1n, head(r)))), tail(r), 126n];
          })()
      )
    ),
    "l.neg"(
      (() => {
        const r = xaBeWasmOp(src, 126n, null, fx, mc, xaObjWasmI64Const(0n, acc));
        return [xaBeWasmWrap(dt, cons(125n, head(r))), tail(r), 126n];
      })()
    ),
    "l.clz"(
      (() => {
        const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
        return [cons(121n, head(r)), tail(r), 126n];
      })()
    ),
    "l.ctz"(
      (() => {
        const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
        return [cons(122n, head(r)), tail(r), 126n];
      })()
    ),
    "l.popcnt"(
      (() => {
        const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
        const zm = xaBeWasmZmask(dt);
        const a1 = ((zm === null) ? head(r) : cons(131n, xaObjWasmI64Const(zm, head(r))));
        return [cons(123n, a1), tail(r), 126n];
      })()
    ),
    "l.fsqrt"(
      (() => {
        const f32p = al_equal(dt, "f32");
        const r = xaBeWasmOp(src, (al_truthy(f32p) ? 125n : 124n), null, fx, mc, acc);
        return [cons((al_truthy(f32p) ? 145n : 159n), head(r)), tail(r), (al_truthy(f32p) ? 125n : 124n)];
      })()
    ),
    ("l.ffloor"("l.fceil", "l.ftrunc"))(
      (() => {
        const r = xaBeWasmOp(src, 124n, null, fx, mc, acc);
        const wop = (al_equal(op, "l.fceil") ? 155n : (al_equal(op, "l.ffloor") ? 156n : 157n));
        return [cons(wop, head(r)), tail(r), 124n];
      })()
    ),
    "l.cvt.f64.i64"(
      (() => {
        const f32p = al_equal(dt, "f32");
        const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
        return [cons((al_truthy(f32p) ? 180n : 185n), head(r)), tail(r), (al_truthy(f32p) ? 125n : 124n)];
      })()
    ),
    "l.cvt.f32.f64"(
      (() => {
        const r = xaBeWasmOp(src, 124n, null, fx, mc, acc);
        return [cons(182n, head(r)), tail(r), 125n];
      })()
    ),
    "l.cvt.f64.f32"(
      (() => {
        const r = xaBeWasmOp(src, 125n, null, fx, mc, acc);
        return [cons(187n, head(r)), tail(r), 124n];
      })()
    ),
    else_((() => { throw new Error(("xa-be-wasm-push-unary: unexpected op " + op)); })())
  );
}

/** Push an integer comparison (`l.eq`..`l.uge`, optionally inverted for `br`), emitting 1-byte `i64.eqz`/`i32.eqz` for `== 0`. */
export function xaBeWasmPushCmp(op: unknown, args: unknown, invertP: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const eff = (
    (!al_truthy(invertP))
      ? op
      : xaBeWasmStrCase(
        op,
        "l.eq"("l.ne"),
        "l.ne"("l.eq"),
        "l.lt"("l.ge"),
        "l.ge"("l.lt"),
        "l.le"("l.gt"),
        "l.gt"("l.le"),
        "l.ult"("l.uge"),
        "l.uge"("l.ult"),
        "l.ule"("l.ugt"),
        "l.ugt"("l.ule"),
        else_(op)
      )
  );
  const vt = xaBeWasmCmpVt(args, fx);
  const a0 = nth(0n, args);
  const a1 = nth(1n, args);
  if ((al_equal(eff, "l.eq") && al_eq(xaAirVOpTag(a1), sym("imm-i")) && (xaAirVOpArg1(a1) === 0n))) {
    const r = xaBeWasmOp(a0, vt, null, fx, mc, acc);
    return cons(cons(((vt === 127n) ? 69n : 80n), head(r)), tail(r));
  } else if ((al_equal(eff, "l.eq") && al_eq(xaAirVOpTag(a0), sym("imm-i")) && (xaAirVOpArg1(a0) === 0n))) {
    const r = xaBeWasmOp(a1, vt, null, fx, mc, acc);
    return cons(cons(((vt === 127n) ? 69n : 80n), head(r)), tail(r));
  } else {
    const r = xaBeWasmOp2(args, vt, fx, mc, acc);
    const o64 = xaBeWasmStrCase(
      eff,
      "l.eq"(81n),
      "l.ne"(82n),
      "l.lt"(83n),
      "l.le"(87n),
      "l.gt"(85n),
      "l.ge"(89n),
      "l.ult"(84n),
      "l.ule"(88n),
      "l.ugt"(86n),
      else_(90n)
    );
    const o32 = xaBeWasmStrCase(
      eff,
      "l.eq"(70n),
      "l.ne"(71n),
      "l.lt"(72n),
      "l.le"(76n),
      "l.gt"(74n),
      "l.ge"(78n),
      "l.ult"(73n),
      "l.ule"(77n),
      "l.ugt"(75n),
      else_(79n)
    );
    return cons(cons(((vt === 127n) ? o32 : o64), head(r)), tail(r));
  }
}

/** Push a branch condition (optionally inverted), folding negated treed comparisons and `l.not` directly. */
export function xaBeWasmPushBrCond(condOp: unknown, invertP: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const tr = (al_eq(xaAirVOpTag(condOp), sym("var")) ? xaBeWasmTreeOf(xaAirVOpArg1(condOp), fx) : null);
  const top = ((tr === null) ? "" : al_str(xaAirInstOp(tr)));
  if ((al_equal(top, "l.not") &&
    al_equal(xaBeWasmTyname(xaAirVDstType(head(xaAirInstDsts(tr)))), "b1"))) {
    return xaBeWasmPushBrCond(head(xaAirInstArgs(tr)), al_bool((!al_truthy(invertP))), fx, mc, acc);
  } else if ((al_equal(top, "l.eq") ||
    al_equal(top, "l.ne") ||
    al_equal(top, "l.lt") ||
    al_equal(top, "l.le") ||
    al_equal(top, "l.gt") ||
    al_equal(top, "l.ge") ||
    al_equal(top, "l.ult") ||
    al_equal(top, "l.ule") ||
    al_equal(top, "l.ugt") ||
    al_equal(top, "l.uge"))) {
    return xaBeWasmPushCmp(top, xaAirInstArgs(tr), invertP, fx, mc, acc);
  } else {
    const r = xaBeWasmOp(condOp, 127n, null, fx, mc, acc);
    return cons((al_truthy(invertP) ? cons(69n, head(r)) : head(r)), tail(r));
  }
}

/** Emit a treed single-use pure instruction inline onto the Wasm stack, converted to valtype `want`. */
export function xaBeWasmEmitTree(ins: unknown, want: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const d = head(xaAirInstDsts(ins));
  const dn = xaAirVDstName(d);
  const dt = xaBeWasmTyname(xaAirVDstType(d));
  const res = xaBeWasmStrCase(
    op,
    "l.add"(xaBeWasmPushAlu(ins, 124n, 106n, fx, mc, acc)),
    "l.sub"(xaBeWasmPushAlu(ins, 125n, 107n, fx, mc, acc)),
    "l.mul"(xaBeWasmPushAlu(ins, 126n, 108n, fx, mc, acc)),
    "l.and"(xaBeWasmPushAlu(ins, 131n, 113n, fx, mc, acc)),
    "l.or"(xaBeWasmPushAlu(ins, 132n, 114n, fx, mc, acc)),
    "l.xor"(xaBeWasmPushAlu(ins, 133n, 115n, fx, mc, acc)),
    ("l.eq"("l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"))(
      (() => {
        const r = xaBeWasmPushCmp(op, args, null, fx, mc, acc);
        return [head(r), tail(r), 127n];
      })()
    ),
    ("l.shl"("l.shr", "l.sar"))(
      (() => {
        const r0 = xaBeWasmOp(nth(0n, args), 126n, null, fx, mc, acc);
        const zm = xaBeWasmZmask(dt);
        const a1 = ((al_equal(op, "l.shr") && (!(zm === null))) ? (
          (zm === 4294967295n)
            ? cons(173n, cons(167n, head(r0)))
            : cons(131n, xaObjWasmI64Const(zm, head(r0)))
        ) : ((al_equal(op, "l.sar") && (!(zm === null))) ? xaBeWasmWrap(dt, head(r0)) : head(r0)));
        const r1 = xaBeWasmOp(nth(1n, args), 126n, null, fx, tail(r0), a1);
        const opc = (al_equal(op, "l.shl") ? 134n : (al_equal(op, "l.shr") ? 136n : 135n));
        return [xaBeWasmWrap(dt, cons(opc, head(r1))), tail(r1), 126n];
      })()
    ),
    ("l.fadd"("l.fsub", "l.fmul", "l.fdiv"))(
      (() => {
        const f32p = al_equal(dt, "f32");
        const vt = (al_truthy(f32p) ? 125n : 124n);
        const r = xaBeWasmOp2(args, vt, fx, mc, acc);
        const opc = xaBeWasmStrCase(
          op,
          "l.fadd"((al_truthy(f32p) ? 146n : 160n)),
          "l.fsub"((al_truthy(f32p) ? 147n : 161n)),
          "l.fmul"((al_truthy(f32p) ? 148n : 162n)),
          else_((al_truthy(f32p) ? 149n : 163n))
        );
        return [cons(opc, head(r)), tail(r), vt];
      })()
    ),
    ("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(
      (() => {
        const vt = xaBeWasmVt(dt);
        const r = xaBeWasmOp(head(args), vt, null, fx, mc, acc);
        return [head(r), tail(r), vt];
      })()
    ),
    "l.fix.word"(
      (() => {
        const r = xaBeWasmOp(head(args), 126n, null, fx, mc, acc);
        return [
          (
            (!(xaAirVGetAttr(xaAirInstAttrs(ins), "tag0") === null))
              ? head(r)
              : cons(131n, xaObjWasmI64Const(-8n, head(r)))
          ),
          tail(r),
          126n
        ];
      })()
    ),
    "l.tag"(
      (() => {
        const r = xaBeWasmOp(head(args), 126n, null, fx, mc, acc);
        return [cons(124n, xaObjWasmI64Const(xaAirVOpArg1(nth(1n, args)), head(r))), tail(r), 126n];
      })()
    ),
    "l.addr"(
      (() => {
        const r = xaBeWasmOp(head(args), 126n, null, fx, mc, acc);
        return [cons(131n, xaObjWasmI64Const(-8n, head(r))), tail(r), 126n];
      })()
    ),
    "l.select"(
      (() => {
        const vt = xaBeWasmVt(dt);
        const r0 = xaBeWasmOp(nth(1n, args), vt, null, fx, mc, acc);
        const r1 = xaBeWasmOp(nth(2n, args), vt, null, fx, tail(r0), head(r0));
        const r2 = xaBeWasmOp(nth(0n, args), 127n, null, fx, tail(r1), head(r1));
        return [xaObjWasmSelect(head(r2)), tail(r2), vt];
      })()
    ),
    "l.rotr32"(
      (() => {
        const r0 = xaBeWasmOp(nth(0n, args), 127n, null, fx, mc, acc);
        const r1 = xaBeWasmOp(nth(1n, args), 127n, null, fx, tail(r0), head(r0));
        return [cons((al_equal(dt, "i32") ? 172n : 173n), cons(120n, head(r1))), tail(r1), 126n];
      })()
    ),
    "l.alloca"(
      (() => {
        const off = ((fx.get("alloca") ?? null).get(dn) ?? null);
        return [
          (
            (off === 0n)
              ? xaBeWasmAsm(acc, lget((fx.get("tlow") ?? null)), op(173n))
              : xaBeWasmAsm(acc, lget((fx.get("tlow") ?? null)), op(173n), i64(off), op(124n))
          ),
          mc,
          126n
        ];
      })()
    ),
    "l.sym.addr"(
      (() => {
        const lbl = al_str(xaAirVOpArg1(head(args)));
        const fnm = xaBeWasmCodeLblName(lbl, mc);
        return [((fnm === null) ? xaBeWasmAddr64(lbl, 0n, acc) : cons([sym("tslot"), fnm], acc)), mc, 126n];
      })()
    ),
    ("v.add"("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(
      (() => {
        const r = xaBeWasmPushVbin(ins, op, fx, mc, acc);
        return [head(r), tail(r), 123n];
      })()
    ),
    "v.sqrt"(
      (() => {
        const r = xaBeWasmPushVsqrt(ins, fx, mc, acc);
        return [head(r), tail(r), 123n];
      })()
    ),
    else_(xaBeWasmPushUnary(ins, op, fx, mc, acc))
  );
  return cons(xaBeWasmConv(nth(2n, res), want, nth(0n, res)), nth(1n, res));
}

/** Count `local.get` (32), `local.set` (33), and `local.tee` (34) occurrences per local in a resolved body. */
// local
function xaBeWasmPeepCount(xs: unknown, gc: unknown, sc: unknown, tc: unknown): unknown {
  if ((xs === null)) {
    return [gc, sc, tc];
  } else if (pairp(head(xs))) {
    return xaBeWasmPeepCount(tail(xs), gc, sc, tc);
  } else if ((head(xs) === 32n)) {
    const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    const idx = head(r);
    const c = (gc.get(idx) ?? null);
    return xaBeWasmPeepCount(tail(r), mapPut(gc, idx, ((c === null) ? 1n : al_wrap((c + 1n)))), sc, tc);
  } else if ((head(xs) === 33n)) {
    const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    const idx = head(r);
    const c = (sc.get(idx) ?? null);
    return xaBeWasmPeepCount(tail(r), gc, mapPut(sc, idx, ((c === null) ? 1n : al_wrap((c + 1n)))), tc);
  } else if ((head(xs) === 34n)) {
    const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    const idx = head(r);
    const c = (tc.get(idx) ?? null);
    return xaBeWasmPeepCount(tail(r), gc, sc, mapPut(tc, idx, ((c === null) ? 1n : al_wrap((c + 1n)))));
  } else {
    return xaBeWasmPeepCount(head(xaObjWasmPpCopyImm(head(xs), tail(xs), null)), gc, sc, tc);
  }
}

/** Wave 2 outlined compact helper stub specs (registered at low indices < 128 for 2-byte calls). */
export function xaBeWasmDietStubSpecs(): unknown {
  return [
    ["__wasm_pro_nat", ["i32"], null, [127n], null],
    ["__wasm_pro_nat_ng", ["i32"], null, [127n], null],
    ["__wasm_epi_ssp", ["i32"], null, [127n], null],
    ["__wasm_pro_ssp384", null, null, null, null],
    ["__wasm_pro_ssp384_ng", null, null, null, null],
    ["__wasm_epi_ssp384", null, null, null, null],
    ["__wasm_ld32", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld32_o", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_st32", ["i64", "i64"], null, [126n, 126n], null],
    ["__wasm_st32_o", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null],
    ["__wasm_ld64_x8", ["i64", "i64", "i64"], ["i64"], [126n, 126n, 126n], [126n]],
    ["__wasm_st64_x8", ["i64", "i64", "i64", "i64"], null, [126n, 126n, 126n, 126n], null],
    ["__wasm_ld64_x8_11", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_st64_x8_11", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null],
    ["__wasm_ld32_x4", ["i64", "i64", "i64"], ["i64"], [126n, 126n, 126n], [126n]],
    ["__wasm_st32_x4", ["i64", "i64", "i64", "i64"], null, [126n, 126n, 126n, 126n], null],
    ["__wasm_ld32_x4_11", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_st32_x4_11", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null],
    ["__wasm_ld8u", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_ld8u_o", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_ld8_x1_14", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_ld8u_x1_14", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_ld8_x1_11", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_ld8u_x1_11", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_st8_x1_11", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null],
    ["__wasm_st8_x1_19", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null],
    ["__wasm_tag1_ne", ["i64"], ["i32"], [126n], [127n]],
    ["__wasm_tag1_eq", ["i64"], ["i32"], [126n], [127n]],
    ["__wasm_tag5_ne", ["i64"], ["i32"], [126n], [127n]],
    ["__wasm_tag5_eq", ["i64"], ["i32"], [126n], [127n]],
    ["__wasm_tag2_ne", ["i64"], ["i32"], [126n], [127n]],
    ["__wasm_tag2_eq", ["i64"], ["i32"], [126n], [127n]],
    ["__wasm_vec_wr", ["i64"], ["i64"], [126n], [126n]],
    ["__wasm_shl3_ovf", ["i64"], ["i32", "i64"], [126n], [127n, 126n]],
    ["__wasm_shl3_ok", ["i64"], ["i32", "i64"], [126n], [127n, 126n]],
    ["__wasm_sdiv", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_udiv", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_srem", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_urem", ["i64", "i64"], ["i64"], [126n, 126n], [126n]],
    ["__wasm_f64_to_i64", ["f64"], ["i64"], [124n], [126n]],
    ["__wasm_memcpy", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null],
    ["__wasm_memset", ["i64", "i32", "i64"], null, [126n, 127n, 126n], null],
    ["__wasm_chk32", ["i64"], ["i32"], [126n], [127n]],
    ["__wasm_chk32_off", ["i64", "i64"], ["i32"], [126n, 126n], [127n]],
    [
      "rt_wasm_qs_unpack",
      ["i32", "i32", "i32", "i32", "i32", "i32"],
      null,
      [127n, 127n, 127n, 127n, 127n, 127n],
      null
    ],
    ["__wasm_r0", null, ["i64"], null, [126n]],
    ["__wasm_r1", null, ["i64"], null, [126n]],
    ["__wasm_r2", null, ["i64"], null, [126n]],
    ["__wasm_r3", null, ["i64"], null, [126n]],
    ["__wasm_r4", null, ["i64"], null, [126n]],
    ["__wasm_r5", null, ["i64"], null, [126n]],
    ["__wasm_r6", null, ["i64"], null, [126n]],
    ["__wasm_r7", null, ["i64"], null, [126n]],
    ["__wasm_r8", null, ["i64"], null, [126n]],
    ["__wasm_r9", null, ["i64"], null, [126n]],
    ["__wasm_r10", null, ["i64"], null, [126n]],
    ["__wasm_r11", null, ["i64"], null, [126n]],
    ["__wasm_r12", null, ["i64"], null, [126n]],
    ["__wasm_r13", null, ["i64"], null, [126n]],
    ["__wasm_r14", null, ["i64"], null, [126n]],
    ["__wasm_r15", null, ["i64"], null, [126n]],
    ["__wasm_w0", ["i64"], null, [126n], null],
    ["__wasm_w1", ["i64"], null, [126n], null],
    ["__wasm_w2", ["i64"], null, [126n], null],
    ["__wasm_w3", ["i64"], null, [126n], null],
    ["__wasm_w4", ["i64"], null, [126n], null],
    ["__wasm_w5", ["i64"], null, [126n], null],
    ["__wasm_w6", ["i64"], null, [126n], null],
    ["__wasm_w7", ["i64"], null, [126n], null],
    ["__wasm_w8", ["i64"], null, [126n], null],
    ["__wasm_w9", ["i64"], null, [126n], null],
    ["__wasm_w10", ["i64"], null, [126n], null],
    ["__wasm_w11", ["i64"], null, [126n], null],
    ["__wasm_w12", ["i64"], null, [126n], null],
    ["__wasm_w13", ["i64"], null, [126n], null],
    ["__wasm_w14", ["i64"], null, [126n], null],
    ["__wasm_w15", ["i64"], null, [126n], null],
    ["__wasm_r01", null, ["i64", "i64"], null, [126n, 126n]],
    ["__wasm_r012", null, ["i64", "i64", "i64"], null, [126n, 126n, 126n]],
    ["__wasm_r23", null, ["i64", "i64"], null, [126n, 126n]],
    ["__wasm_w01", ["i64", "i64"], null, [126n, 126n], null],
    ["__wasm_w012", ["i64", "i64", "i64"], null, [126n, 126n, 126n], null],
    ["__wasm_w23", ["i64", "i64"], null, [126n, 126n], null]
  ];
}

/** Body of outlined shadow-stack root load `__wasm_r<k>` `() -> (i64)`: loads `[$g_tsb + 8*k]`. */
// local
function xaBeWasmRslotBody(k: unknown): unknown {
  return [null, xaBeWasmAsm(null, gget(xaBeWasmGTsb()), mem(41n, 3n, al_wrap((8n * k))))];
}

/** Body of outlined shadow-stack root store `__wasm_w<k>` `(i64) -> ()`: stores `arg0` to `[$g_tsb + 8*k]`. */
// local
function xaBeWasmWslotBody(k: unknown): unknown {
  return [null, xaBeWasmAsm(null, gget(xaBeWasmGTsb()), lget(0n), mem(55n, 3n, al_wrap((8n * k))))];
}

/** Build map `k -> fidx` for outlined shadow-stack load/store helpers (`__wasm_r0..15` / `__wasm_w0..11`). */
export function xaBeWasmSlotFidxMap(pfx: unknown, k: unknown, lim: unknown, mc: unknown, m: unknown): unknown {
  if ((k >= lim)) {
    return m;
  } else {
    const info = xaBeWasmFnInfo((pfx + al_str(k)), mc);
    return xaBeWasmSlotFidxMap(pfx, al_wrap((k + 1n)), lim, mc, ((info === null) ? m : mapPut(m, k, nth(0n, info))));
  }
}

/** Body of `__wasm_pro_nat` / `__wasm_pro_nat_ng`: `$ssp`-only stack reserve for `N=0, alloca=0, !fp.get` fns. */
// local
function xaBeWasmProNatBody(ng: unknown, mc: unknown): unknown {
  const lim = (al_truthy(ng) ? xaBeWasmShadowLoMc(mc) : xaBeWasmShadowSoftMc(mc));
  const err = (
    (al_truthy(ng) || (xaBeWasmFnInfo("rt_sb_stack_err", mc) === null))
      ? "rt_wasm_stack_trap"
      : "rt_sb_stack_err"
  );
  return [
    [126n],
    xaBeWasmAsm(
      null,
      gget(xaBeWasmGSsp()),
      lget(0n),
      op(173n),
      op(125n),
      ltee(1n),
      i64(lim),
      op(83n),
      trapIf(err, mc),
      lget(1n),
      gset(xaBeWasmGSsp())
    )
  ];
}

/** Body of 0-arg `__wasm_pro_ssp384` / `__wasm_pro_ssp384_ng`: fixed 384-byte `$ssp` reserve for small `N=0` fns. */
// local
function xaBeWasmProSsp384Body(ng: unknown, mc: unknown): unknown {
  const lim = (al_truthy(ng) ? xaBeWasmShadowLoMc(mc) : xaBeWasmShadowSoftMc(mc));
  const err = (
    (al_truthy(ng) || (xaBeWasmFnInfo("rt_sb_stack_err", mc) === null))
      ? "rt_wasm_stack_trap"
      : "rt_sb_stack_err"
  );
  return [
    [126n],
    xaBeWasmAsm(
      null,
      gget(xaBeWasmGSsp()),
      i64(384n),
      op(125n),
      ltee(0n),
      i64(lim),
      op(83n),
      trapIf(err, mc),
      lget(0n),
      gset(xaBeWasmGSsp())
    )
  ];
}

/** Bodies of Wave 2 outlined compact helper stubs (`pro_nat`, `ld32`/`st32`, `x8`/`x4`, `div`/`rem`, `f64_to_i64`, `memcpy`/`memset`). */
export function xaBeWasmDietStubBody(nm: unknown, mc: unknown): unknown {
  return xaBeWasmStrCase(
    nm,
    "rt_wasm_qs_unpack"(xaBeWasmQsUnpackBody()),
    "__wasm_r0"(xaBeWasmRslotBody(0n)),
    "__wasm_r1"(xaBeWasmRslotBody(1n)),
    "__wasm_r2"(xaBeWasmRslotBody(2n)),
    "__wasm_r3"(xaBeWasmRslotBody(3n)),
    "__wasm_r4"(xaBeWasmRslotBody(4n)),
    "__wasm_r5"(xaBeWasmRslotBody(5n)),
    "__wasm_r6"(xaBeWasmRslotBody(6n)),
    "__wasm_r7"(xaBeWasmRslotBody(7n)),
    "__wasm_r8"(xaBeWasmRslotBody(8n)),
    "__wasm_r9"(xaBeWasmRslotBody(9n)),
    "__wasm_r10"(xaBeWasmRslotBody(10n)),
    "__wasm_r11"(xaBeWasmRslotBody(11n)),
    "__wasm_r12"(xaBeWasmRslotBody(12n)),
    "__wasm_r13"(xaBeWasmRslotBody(13n)),
    "__wasm_r14"(xaBeWasmRslotBody(14n)),
    "__wasm_r15"(xaBeWasmRslotBody(15n)),
    "__wasm_w0"(xaBeWasmWslotBody(0n)),
    "__wasm_w1"(xaBeWasmWslotBody(1n)),
    "__wasm_w2"(xaBeWasmWslotBody(2n)),
    "__wasm_w3"(xaBeWasmWslotBody(3n)),
    "__wasm_w4"(xaBeWasmWslotBody(4n)),
    "__wasm_w5"(xaBeWasmWslotBody(5n)),
    "__wasm_w6"(xaBeWasmWslotBody(6n)),
    "__wasm_w7"(xaBeWasmWslotBody(7n)),
    "__wasm_w8"(xaBeWasmWslotBody(8n)),
    "__wasm_w9"(xaBeWasmWslotBody(9n)),
    "__wasm_w10"(xaBeWasmWslotBody(10n)),
    "__wasm_w11"(xaBeWasmWslotBody(11n)),
    "__wasm_w12"(xaBeWasmWslotBody(12n)),
    "__wasm_w13"(xaBeWasmWslotBody(13n)),
    "__wasm_w14"(xaBeWasmWslotBody(14n)),
    "__wasm_w15"(xaBeWasmWslotBody(15n)),
    "__wasm_r01"(xaBeWasmRslot2Body(0n, 1n)),
    "__wasm_r012"(xaBeWasmRslot3Body(0n, 1n, 2n)),
    "__wasm_r23"(xaBeWasmRslot2Body(2n, 3n)),
    "__wasm_w01"(xaBeWasmWslot2Body(0n, 1n)),
    "__wasm_w012"(xaBeWasmWslot3Body(0n, 1n, 2n)),
    "__wasm_w23"(xaBeWasmWslot2Body(2n, 3n)),
    "__wasm_pro_nat"(xaBeWasmProNatBody(null, mc)),
    "__wasm_pro_nat_ng"(xaBeWasmProNatBody(true, mc)),
    "__wasm_epi_ssp"([null, xaBeWasmAsm(null, gget(xaBeWasmGSsp()), lget(0n), op(173n), op(124n), gset(xaBeWasmGSsp()))]),
    "__wasm_pro_ssp384"(xaBeWasmProSsp384Body(null, mc)),
    "__wasm_pro_ssp384_ng"(xaBeWasmProSsp384Body(true, mc)),
    "__wasm_epi_ssp384"([null, xaBeWasmAsm(null, gget(xaBeWasmGSsp()), i64(384n), op(124n), gset(xaBeWasmGSsp()))]),
    "__wasm_ld32"(xaBeWasmLdKBody(0n, 4n, 52n, 2n, mc)),
    "__wasm_ld32_o"(xaBeWasmLdOBody(4n, 52n, 2n, mc)),
    "__wasm_st32"(xaBeWasmStKBody(0n, 4n, 62n, 2n, mc)),
    "__wasm_st32_o"(xaBeWasmStOBody(4n, 62n, 2n, mc)),
    "__wasm_ld64_x8"(xaBeWasmLdxOBody(3n, 8n, 41n, 3n, mc)),
    "__wasm_st64_x8"(xaBeWasmStxOBody(3n, 8n, 55n, 3n, mc)),
    "__wasm_ld64_x8_11"(xaBeWasmLdxKBody(3n, 11n, 8n, 41n, 3n, mc)),
    "__wasm_st64_x8_11"(xaBeWasmStxKBody(3n, 11n, 8n, 55n, 3n, mc)),
    "__wasm_ld32_x4"(xaBeWasmLdxOBody(2n, 4n, 52n, 2n, mc)),
    "__wasm_st32_x4"(xaBeWasmStxOBody(2n, 4n, 62n, 2n, mc)),
    "__wasm_ld32_x4_11"(xaBeWasmLdxKBody(2n, 11n, 4n, 52n, 2n, mc)),
    "__wasm_st32_x4_11"(xaBeWasmStxKBody(2n, 11n, 4n, 62n, 2n, mc)),
    "__wasm_ld8u"(xaBeWasmLdKBody(0n, 1n, 49n, 0n, mc)),
    "__wasm_ld8u_o"(xaBeWasmLdOBody(1n, 49n, 0n, mc)),
    "__wasm_ld8_x1_14"(xaBeWasmLdxKBody(0n, 14n, 1n, 48n, 0n, mc)),
    "__wasm_ld8u_x1_14"(xaBeWasmLdxKBody(0n, 14n, 1n, 49n, 0n, mc)),
    "__wasm_ld8_x1_11"(xaBeWasmLdxKBody(0n, 11n, 1n, 48n, 0n, mc)),
    "__wasm_ld8u_x1_11"(xaBeWasmLdxKBody(0n, 11n, 1n, 49n, 0n, mc)),
    "__wasm_st8_x1_11"(xaBeWasmStxKBody(0n, 11n, 1n, 60n, 0n, mc)),
    "__wasm_st8_x1_19"(xaBeWasmStxKBody(0n, 19n, 1n, 60n, 0n, mc)),
    "__wasm_tag1_ne"(xaBeWasmTagChkBody(1n, 82n)),
    "__wasm_tag1_eq"(xaBeWasmTagChkBody(1n, 81n)),
    "__wasm_tag5_ne"(xaBeWasmTagChkBody(5n, 82n)),
    "__wasm_tag5_eq"(xaBeWasmTagChkBody(5n, 81n)),
    "__wasm_tag2_ne"(xaBeWasmTagChkBody(2n, 82n)),
    "__wasm_tag2_eq"(xaBeWasmTagChkBody(2n, 81n)),
    "__wasm_vec_wr"(xaBeWasmVecWrBody(mc)),
    "__wasm_shl3_ovf"(xaBeWasmShl3ChkBody(82n)),
    "__wasm_shl3_ok"(xaBeWasmShl3ChkBody(81n)),
    "__wasm_udiv"(
      [
        null,
        xaBeWasmAsm(null, lget(1n), op(80n), trapIf("rt_div_zero", mc), lget(0n), lget(1n), op(128n))
      ]
    ),
    "__wasm_urem"(
      [
        null,
        xaBeWasmAsm(null, lget(1n), op(80n), trapIf("rt_div_zero", mc), lget(0n), lget(1n), op(130n))
      ]
    ),
    "__wasm_sdiv"(
      [
        null,
        xaBeWasmAsm(
          null,
          lget(1n),
          op(80n),
          trapIf("rt_div_zero", mc),
          lget(1n),
          i64(-1n),
          op(81n),
          if_(126n),
          i64(0n),
          lget(0n),
          op(125n),
          else_(),
          lget(0n),
          lget(1n),
          op(127n),
          end()
        )
      ]
    ),
    "__wasm_srem"(
      [
        null,
        xaBeWasmAsm(
          null,
          lget(1n),
          op(80n),
          trapIf("rt_div_zero", mc),
          lget(1n),
          i64(-1n),
          op(81n),
          if_(126n),
          i64(0n),
          else_(),
          lget(0n),
          lget(1n),
          op(129n),
          end()
        )
      ]
    ),
    "__wasm_f64_to_i64"(
      [
        null,
        xaBeWasmAsm(
          null,
          lget(0n),
          lget(0n),
          op(97n),
          lget(0n),
          f64b(-4332462841530417152n),
          op(102n),
          op(113n),
          lget(0n),
          f64b(4890909195324358656n),
          op(99n),
          op(113n),
          if_(126n),
          lget(0n),
          op(176n),
          else_(),
          i64(-9223372036854775808n),
          end()
        )
      ]
    ),
    "__wasm_memcpy"(
      [
        [126n],
        xaBeWasmAsm(
          null,
          lget(2n),
          i64(0n),
          op(85n),
          if_(64n),
          lget(2n),
          gget(xaBeWasmGMemlim()),
          op(86n),
          trapIf("rt_wasm_oob_trap", mc),
          gget(xaBeWasmGMemlim()),
          lget(2n),
          op(125n),
          ltee(3n),
          lget(0n),
          i64(4096n),
          op(125n),
          op(84n),
          trapIf("rt_wasm_oob_trap", mc),
          lget(1n),
          i64(4096n),
          op(125n),
          lget(3n),
          op(86n),
          trapIf("rt_wasm_oob_trap", mc),
          lget(0n),
          op(167n),
          lget(1n),
          op(167n),
          lget(2n),
          op(167n),
          mcopy(),
          end()
        )
      ]
    ),
    "__wasm_memset"(
      [
        null,
        xaBeWasmAsm(
          null,
          lget(2n),
          i64(0n),
          op(85n),
          if_(64n),
          lget(2n),
          gget(xaBeWasmGMemlim()),
          op(86n),
          trapIf("rt_wasm_oob_trap", mc),
          lget(0n),
          i64(4096n),
          op(125n),
          gget(xaBeWasmGMemlim()),
          lget(2n),
          op(125n),
          op(86n),
          trapIf("rt_wasm_oob_trap", mc),
          lget(0n),
          op(167n),
          lget(1n),
          lget(2n),
          op(167n),
          mfill(),
          end()
        )
      ]
    ),
    "__wasm_chk32"(
      [
        null,
        xaBeWasmAsm(
          null,
          lget(0n),
          i64(4096n),
          op(125n),
          gget(xaBeWasmGLim(16n)),
          i64(16n),
          op(125n),
          op(86n),
          trapIf("rt_wasm_oob_trap", mc),
          lget(0n),
          op(167n)
        )
      ]
    ),
    "__wasm_chk32_off"(
      [
        null,
        xaBeWasmAsm(
          null,
          lget(0n),
          lget(1n),
          op(125n),
          gget(xaBeWasmGLim(16n)),
          i64(16n),
          op(125n),
          op(86n),
          trapIf("rt_wasm_oob_trap", mc),
          lget(0n),
          op(167n)
        )
      ]
    ),
    else_((() => { throw new Error(("xa-be-wasm: no stub body for " + nm)); })())
  );
}

/** Normalize a division/remainder operand on the Wasm stack to the signed or unsigned width of `dt`. */
export function xaBeWasmDivremNorm(unsigned: unknown, dt: unknown, zm: unknown, acc: unknown): unknown {
  if ((al_truthy(unsigned) && al_truthy(zm))) {
    if ((zm === 4294967295n)) {
      return cons(173n, cons(167n, acc));
    } else {
      return cons(131n, xaObjWasmI64Const(zm, acc));
    }
  } else if (((!al_truthy(unsigned)) && al_truthy(zm))) {
    return xaBeWasmWrap(dt, acc);
  } else {
    return acc;
  }
}

/** Compact division/remainder lowering: inline constant non-zero divisors (3B), else call 2-byte outlined stub. */
export function xaBeWasmDivremDiet(ins: unknown, kind: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const d = head(xaAirInstDsts(ins));
  const dt = xaBeWasmTyname(xaAirVDstType(d));
  const zm = xaBeWasmZmask(dt);
  const unsigned = (al_equal(kind, "udiv") || al_equal(kind, "urem"));
  const bop = nth(1n, args);
  const immK0 = (al_eq(xaAirVOpTag(bop), sym("imm-i")) ? xaAirVOpArg1(bop) : null);
  const immK = ((!numberp(immK0)) ? null : ((al_truthy(unsigned) && al_truthy(zm)) ? al_mod(immK0, (zm + 1n)) : (al_truthy(unsigned) ? al_mod(immK0, 18446744073709551616n) : xaBeWasmPconstWrap(immK0, dt))));
  const safeImm = (
    numberp(immK)
      ? ((!(immK === 0n)) ? (al_truthy(unsigned) ? unsigned : al_bool((!(immK === -1n)))) : null)
      : null
  );
  const stubNm = ("__wasm_" + kind);
  const stubInfo = xaBeWasmFnInfo(stubNm, mc);
  const r0 = xaBeWasmOp(nth(0n, args), 126n, null, fx, mc, acc);
  const a0 = xaBeWasmDivremNorm(unsigned, dt, zm, head(r0));
  if (al_truthy(safeImm)) {
    const opc = xaBeWasmStrCase(kind, "sdiv"(127n), "udiv"(128n), "srem"(129n), else_(130n));
    return cons(
      xaBeWasmSet(xaAirVDstName(d), 126n, fx, xaBeWasmWrap(dt, cons(opc, xaObjWasmI64Const(immK, a0)))),
      tail(r0)
    );
  } else if ((!(stubInfo === null))) {
    const r1 = xaBeWasmOp(bop, 126n, null, fx, tail(r0), a0);
    const a1 = xaBeWasmDivremNorm(unsigned, dt, zm, head(r1));
    return cons(
      xaBeWasmSet(xaAirVDstName(d), 126n, fx, xaBeWasmWrap(dt, xaObjWasmCall(nth(0n, stubInfo), a1))),
      tail(r1)
    );
  } else {
    return xaBeWasmDivremFallback(ins, kind, fx, mc, acc);
  }
}

/** Compact `l.loadx` lowering using outlined single-level indexed stubs (`_11`/`_14` fixed-offset and general). */
export function xaBeWasmEmitLoadxDiet(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rest = ((ty === null) ? args : tail(args));
  const d = head(xaAirInstDsts(ins));
  const dn = xaAirVDstName(d);
  const dsk = xaBeWasmSlotOf(dn, fx);
  const a0 = xaBeWasmSlotPre(dsk, fx, acc);
  const mty = ((ty === null) ? xaBeWasmTyname(xaAirVDstType(d)) : ty);
  const scale = nth(2n, rest);
  const off = ((xaListLen(rest) >= 4n) ? nth(3n, rest) : [sym("imm-i"), 0n]);
  const sk = (al_eq(xaAirVOpTag(scale), sym("imm-i")) ? xaAirVOpArg1(scale) : 0n);
  const ok = (al_eq(xaAirVOpTag(off), sym("imm-i")) ? xaAirVOpArg1(off) : null);
  const spec = xaBeWasmLdxSpecStub(mty, sk, ok, mc);
  const stub = ((!(spec === null)) ? null : xaBeWasmLdxGenStub(mty, sk, mc));
  if ((!(spec === null))) {
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, a0);
    const r1 = xaBeWasmOp(nth(1n, rest), 126n, null, fx, tail(r0), head(r0));
    return cons(xaBeWasmSetPre(dn, dsk, 126n, fx, xaObjWasmCall(nth(0n, spec), head(r1))), tail(r1));
  } else if ((!(stub === null))) {
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, a0);
    const r1 = xaBeWasmOp(nth(1n, rest), 126n, null, fx, tail(r0), head(r0));
    const r2 = xaBeWasmOp(off, 126n, null, fx, tail(r1), head(r1));
    return cons(xaBeWasmSetPre(dn, dsk, 126n, fx, xaObjWasmCall(nth(0n, stub), head(r2))), tail(r2));
  } else if ((!(xaBeWasmFnInfo("__wasm_chk8", mc) === null))) {
    const r = xaBeWasmAddrx(nth(0n, rest), nth(1n, rest), scale, off, xaBeWasmMemWidth(mty), fx, mc, a0);
    return cons(xaBeWasmSetPre(dn, dsk, xaBeWasmMemVt(mty), fx, xaBeWasmLoadTy(mty, head(r))), tail(r));
  } else {
    const r = xaBeWasmAddrxB(nth(0n, rest), nth(1n, rest), scale, off, xaBeWasmMemWidth(mty), fx, mc, a0);
    return cons(
      xaBeWasmSetPre(dn, dsk, xaBeWasmMemVt(mty), fx, xaBeWasmLoadTyO(mty, xaBeWasmMoff(off), head(r))),
      tail(r)
    );
  }
}

/** Lower l.fcmp (pred a b) producing b1, directly on the stack for simple IEEE predicates and `ord x x`. */
export function xaBeWasmFcmpDiet(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const hasPred = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")));
  const p0 = (al_truthy(hasPred) ? stringDowncase(xaAirVOpArg1(head(args))) : "eq");
  const pred = xaBeWasmStrCase(
    p0,
    "=="("eq"),
    "!="("une"),
    "<"("olt"),
    "<="("ole"),
    ">"("ogt"),
    ">="("oge"),
    else_(p0)
  );
  const rem = (al_truthy(hasPred) ? tail(args) : args);
  const f32p = (
    al_equal(xaBeWasmOpty(nth(0n, rem), fx), "f32") ||
    al_equal(xaBeWasmOpty(nth(1n, rem), fx), "f32")
  );
  const vt = (al_truthy(f32p) ? 125n : 124n);
  const o = (al_truthy(f32p) ? -6n : 0n);
  const dn = xaAirVDstName(head(xaAirInstDsts(ins)));
  if ((al_equal(pred, "eq") ||
    al_equal(pred, "oeq") ||
    al_equal(pred, "ne") ||
    al_equal(pred, "une") ||
    al_equal(pred, "lt") ||
    al_equal(pred, "olt") ||
    al_equal(pred, "gt") ||
    al_equal(pred, "ogt") ||
    al_equal(pred, "le") ||
    al_equal(pred, "ole") ||
    al_equal(pred, "ge") ||
    al_equal(pred, "oge") ||
    al_equal(pred, "ult") ||
    al_equal(pred, "ule") ||
    al_equal(pred, "ugt") ||
    al_equal(pred, "uge"))) {
    const r = xaBeWasmOp2(rem, vt, fx, mc, acc);
    const a2 = xaBeWasmStrCase(
      pred,
      "eq"("oeq")(cons((97n + o), head(r))),
      "ne"("une")(cons((98n + o), head(r))),
      "lt"("olt")(cons((99n + o), head(r))),
      "gt"("ogt")(cons((100n + o), head(r))),
      "le"("ole")(cons((101n + o), head(r))),
      "ge"("oge")(cons((102n + o), head(r))),
      "ult"(cons(69n, cons((102n + o), head(r)))),
      "ule"(cons(69n, cons((100n + o), head(r)))),
      "ugt"(cons(69n, cons((101n + o), head(r)))),
      else_(cons(69n, cons((99n + o), head(r))))
    );
    return cons(xaBeWasmSet(dn, 127n, fx, a2), tail(r));
  } else if (((al_equal(pred, "ord") || al_equal(pred, "uno")) && al_equal(nth(0n, rem), nth(1n, rem)))) {
    const tf = (al_truthy(f32p) ? (fx.get("tg") ?? null) : (fx.get("tf") ?? null));
    const r0 = xaBeWasmOp(nth(0n, rem), vt, null, fx, mc, acc);
    const a1 = xaBeWasmAsm(head(r0), ltee(tf), lget(tf), cons(((al_equal(pred, "ord") ? 97n : 98n) + o)));
    return cons(xaBeWasmSet(dn, 127n, fx, a1), tail(r0));
  } else {
    const tf = (al_truthy(f32p) ? (fx.get("tg") ?? null) : (fx.get("tf") ?? null));
    const tf2 = (al_truthy(f32p) ? (fx.get("tg2") ?? null) : (fx.get("tf2") ?? null));
    const r0 = xaBeWasmOp(nth(0n, rem), vt, null, fx, mc, acc);
    const a0 = xaObjWasmLocalSet(tf, head(r0));
    const r1 = xaBeWasmOp(nth(1n, rem), vt, null, fx, tail(r0), a0);
    const a1 = xaObjWasmLocalSet(tf2, head(r1));
    const ord = xaBeWasmAsm(
      null,
      lget(tf),
      lget(tf),
      cons((97n + o)),
      lget(tf2),
      lget(tf2),
      cons((97n + o)),
      cons(113n)
    );
    const one = xaBeWasmAsm(
      null,
      lget(tf),
      lget(tf2),
      cons((99n + o)),
      lget(tf),
      lget(tf2),
      cons((100n + o)),
      cons(114n)
    );
    const a2 = xaBeWasmStrCase(
      pred,
      "ord"(xaBeWasmAccAppend(ord, a1)),
      "uno"(xaBeWasmAccAppend(cons(69n, ord), a1)),
      "one"(xaBeWasmAccAppend(one, a1)),
      "ueq"(xaBeWasmAccAppend(cons(69n, one), a1)),
      else_((() => { throw new Error(("unsupported on wasm32: fcmp predicate " + pred)); })())
    );
    return cons(xaBeWasmSet(dn, 127n, fx, a2), tail(r1));
  }
}

/** Compact `l.storex` lowering using outlined single-level indexed stubs (`_11`/`_19` fixed-offset and general). */
export function xaBeWasmEmitStorexDiet(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rest = ((ty === null) ? args : tail(args));
  const n = xaListLen(rest);
  const vop = nth(al_wrap((n - 1n)), rest);
  const scale = nth(2n, rest);
  const off = ((n >= 5n) ? nth(3n, rest) : [sym("imm-i"), 0n]);
  const mty = ((ty === null) ? xaBeWasmOpty(vop, fx) : ty);
  const sk = (al_eq(xaAirVOpTag(scale), sym("imm-i")) ? xaAirVOpArg1(scale) : 0n);
  const ok = (al_eq(xaAirVOpTag(off), sym("imm-i")) ? xaAirVOpArg1(off) : null);
  const spec = xaBeWasmStxSpecStub(mty, sk, ok, mc);
  const stub = ((!(spec === null)) ? null : xaBeWasmStxGenStub(mty, sk, mc));
  if ((!(spec === null))) {
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, acc);
    const r1 = xaBeWasmOp(nth(1n, rest), 126n, null, fx, tail(r0), head(r0));
    const r2 = xaBeWasmOp(vop, 126n, null, fx, tail(r1), head(r1));
    return cons(xaObjWasmCall(nth(0n, spec), head(r2)), tail(r2));
  } else if ((!(stub === null))) {
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, acc);
    const r1 = xaBeWasmOp(nth(1n, rest), 126n, null, fx, tail(r0), head(r0));
    const r2 = xaBeWasmOp(off, 126n, null, fx, tail(r1), head(r1));
    const r3 = xaBeWasmOp(vop, 126n, null, fx, tail(r2), head(r2));
    return cons(xaObjWasmCall(nth(0n, stub), head(r3)), tail(r3));
  } else if ((!(xaBeWasmFnInfo("__wasm_chk8", mc) === null))) {
    const r0 = xaBeWasmAddrx(nth(0n, rest), nth(1n, rest), scale, off, xaBeWasmMemWidth(mty), fx, mc, acc);
    const r1 = xaBeWasmOp(vop, xaBeWasmMemVt(mty), null, fx, tail(r0), head(r0));
    return cons(xaBeWasmStoreTy(mty, head(r1)), tail(r1));
  } else {
    const r0 = xaBeWasmAddrxB(nth(0n, rest), nth(1n, rest), scale, off, xaBeWasmMemWidth(mty), fx, mc, acc);
    const r1 = xaBeWasmOp(vop, xaBeWasmMemVt(mty), null, fx, tail(r0), head(r0));
    return cons(xaBeWasmStoreTyO(mty, xaBeWasmMoff(off), head(r1)), tail(r1));
  }
}

/** True when a wide vector instruction `ins` uses only ops Wasm32 SIMD128 can lower after 2x128-bit splitting. */
// local
function xaBeWasmW256InstOkP(ins: unknown, valtbl: unknown, mc: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const ds = xaAirInstDsts(ins);
  const d0 = (pairp(ds) ? head(ds) : null);
  const dty = ((d0 === null) ? null : xaAirVDstType(d0));
  const hasW = al_or(xaBeA64VWideTyP(dty), () => xaBeA64VWideOpsP(xaAirInstArgs(ins), valtbl));
  if ((!al_truthy(hasW))) {
    return true;
  } else if ((al_equal(op, "v.div") || al_equal(op, "v.sqrt"))) {
    return (pairp(dty) ? xaBeWasmVflP(al_str(nth(1n, dty))) : null);
  } else if (al_equal(op, "v.fma")) {
    if ((pairp(dty) && al_truthy(xaBeWasmVflP(al_str(nth(1n, dty)))))) {
      return al_bool((!(xaBeWasmFnInfo(xaBeWasmFmaHelper(al_equal(al_str(nth(1n, dty)), "f32"), null), mc) === null)));
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/** Check Wasm32 SIMD128 lowering support across instructions `i..n-1` of one block. */
// local
function xaBeWasmW256InstsOkP(insts: unknown, i: unknown, n: unknown, valtbl: unknown, mc: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaBeWasmW256InstOkP(xaAirVInstAt(insts, i), valtbl, mc))) {
    return xaBeWasmW256InstsOkP(insts, al_wrap((i + 1n)), n, valtbl, mc);
  } else {
    return null;
  }
}

/** Check Wasm32 SIMD128 lowering support across all blocks `b..nb-1` before 2x128-bit legalization. */
// local
function xaBeWasmW256BlksOkP(blks: unknown, b: unknown, nb: unknown, valtbl: unknown, mc: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, b));
    if (al_truthy(xaBeWasmW256InstsOkP(insts, 0n, xaAirVNinsts(insts), valtbl, mc))) {
      return xaBeWasmW256BlksOkP(blks, al_wrap((b + 1n)), nb, valtbl, mc);
    } else {
      return null;
    }
  }
}

/**
 * Legalize dual-width `lv-avx2` 256-bit arms into 2x128-bit Wasm32 SIMD128 loops via `xa-be-a64-neon-w256-fn`,
 * failing closed to `xa-air-opt-lv-avx2-strip-fn` on any unsupported op or malformed select.
 */
export function xaBeWasmW256Fn(fn: unknown, mc: unknown): unknown {
  if ((!al_truthy(xaAirOptLvAvx2P(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    if (al_truthy(xaBeWasmW256BlksOkP(blks, 0n, xaAirVNblks(blks), xaAirFnValtbl(fn), mc))) {
      return xaBeA64NeonW256Fn(fn);
    } else {
      return xaAirOptLvAvx2StripFn(fn);
    }
  }
}

/** True when operand `op` has an i64-backed Wasm representation suitable for offset+16 matching. */
// local
function xaBeWasmVpairI64OpP(op: unknown, lvt: unknown): unknown {
  const tg = xaAirVOpTag(op);
  return (
    al_eq(tg, sym("imm-i"))
      ? true
      : (
        al_eq(tg, sym("var"))
          ? (() => {
            const v = (lvt.get(xaAirVOpArg1(op)) ?? null);
            return (al_bool((v === null)) || al_bool((v === 126n)));
          })()
          : null
      )
  );
}

/** Collect same-block `v = l.add off0 (imm-i 16)` definitions of i64 type into `m` (`v -> off0`). */
// local
function xaBeWasmVpairBlkAdd16(insts: unknown, i: unknown, n: unknown, lvt: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const m1 = (
      (al_equal(op, "l.add") &&
        pairp(ds) &&
        (tail(ds) === null) &&
        al_equal(xaBeWasmTyname(xaAirVDstType(head(ds))), "i64") &&
        pairp(args) &&
        pairp(tail(args)))
        ? (() => {
          const a0 = nth(0n, args);
          const a1 = nth(1n, args);
          const dn = xaAirVDstName(head(ds));
          if ((al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
            (xaAirVOpArg1(a1) === 16n) &&
            al_truthy(xaBeWasmVpairI64OpP(a0, lvt)))) {
            return mapPut(m, dn, a0);
          } else if ((al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
            (xaAirVOpArg1(a0) === 16n) &&
            al_truthy(xaBeWasmVpairI64OpP(a1, lvt)))) {
            return mapPut(m, dn, a1);
          } else {
            return m;
          }
        })()
        : m
    );
    return xaBeWasmVpairBlkAdd16(insts, al_wrap((i + 1n)), n, lvt, m1);
  }
}

/** True when offset `off1` equals `off0 + 16` via immediate arithmetic or a same-block `add16` definition. */
// local
function xaBeWasmVpairOff16P(off0: unknown, off1: unknown, add16: unknown): unknown {
  if ((al_eq(xaAirVOpTag(off0), sym("imm-i")) && al_eq(xaAirVOpTag(off1), sym("imm-i")))) {
    const k0 = xaAirVOpArg1(off0);
    const k1 = xaAirVOpArg1(off1);
    return (
      al_bool((k0 >= -9223372036854775808n)) &&
      (al_bool((k0 <= 9223372036854775791n)) && al_bool((k1 === (k0 + 16n))))
    );
  } else if (al_eq(xaAirVOpTag(off1), sym("var"))) {
    const src = (add16.get(xaAirVOpArg1(off1)) ?? null);
    return (al_bool((!(src === null))) && al_equal(src, off0));
  } else {
    return null;
  }
}

/** True when consecutive instructions `ins0` and `ins1` form a fusible 2x128-bit `v.load` or `v.store` pair. */
// local
function xaBeWasmVpairMatchP(ins0: unknown, ins1: unknown, add16: unknown, valtbl: unknown): unknown {
  const op0 = al_str(xaAirInstOp(ins0));
  const op1 = al_str(xaAirInstOp(ins1));
  const a0 = xaAirInstArgs(ins0);
  const a1 = xaAirInstArgs(ins1);
  if ((al_equal(op0, "v.load") && al_equal(op1, "v.load"))) {
    const d0 = head(xaAirInstDsts(ins0));
    const d1 = head(xaAirInstDsts(ins1));
    return (
      al_equal(nth(1n, a0), nth(1n, a1))
        ? (
          al_truthy(xaBeWasmVpairOff16P(nth(2n, a0), nth(2n, a1), add16))
            ? (
              al_truthy(xaBeWasmV128TyP(xaAirVDstType(d0)))
                ? (
                  al_truthy(xaBeWasmV128TyP(xaAirVDstType(d1)))
                    ? al_bool((!(al_equal(xaAirVDstName(d0), xaAirVDstName(d1)))))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  } else if ((al_equal(op0, "v.store") && al_equal(op1, "v.store"))) {
    return (
      al_equal(nth(1n, a0), nth(1n, a1))
        ? (
          al_truthy(xaBeWasmVpairOff16P(nth(2n, a0), nth(2n, a1), add16))
            ? (
              al_truthy(xaBeWasmV128TyP(xaAirVOpType(nth(3n, a0), valtbl)))
                ? xaBeWasmV128TyP(xaAirVOpType(nth(3n, a1), valtbl))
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

/** Greedily match adjacent 2x128-bit load/store pairs in block `bi`, recording pair positions and fused `add16` uses. */
// local
function xaBeWasmVpairScanInsts(insts: unknown, i: unknown, n: unknown, bi: unknown, add16: unknown, valtbl: unknown, ppos: unknown, fused: unknown): unknown {
  if ((i >= n)) {
    return cons(ppos, fused);
  } else if (((al_wrap((i + 1n)) < n) &&
    al_truthy(xaBeWasmVpairMatchP(xaAirVInstAt(insts, i), xaAirVInstAt(insts, al_wrap((i + 1n))), add16, valtbl)))) {
    const off1 = nth(2n, xaAirInstArgs(xaAirVInstAt(insts, al_wrap((i + 1n)))));
    const v1 = (al_eq(xaAirVOpTag(off1), sym("var")) ? xaAirVOpArg1(off1) : null);
    const fused1 = (
      ((!(v1 === null)) && (!((add16.get(v1) ?? null) === null)))
        ? (() => {
          const c = (fused.get(v1) ?? null);
          return mapPut(fused, v1, ((c === null) ? 1n : al_wrap((c + 1n))));
        })()
        : fused
    );
    return xaBeWasmVpairScanInsts(insts, al_wrap((i + 2n)), n, bi, add16, valtbl, mapPut(ppos, al_wrap((al_wrap((bi * 4294967296n)) + i)), true), fused1);
  } else {
    return xaBeWasmVpairScanInsts(insts, al_wrap((i + 1n)), n, bi, add16, valtbl, ppos, fused);
  }
}

/** Scan all blocks `bi..nb-1` for paired 2x128-bit accesses, accumulating `(ppos . fused)`. */
// local
function xaBeWasmVpairScanBlks(blks: unknown, bi: unknown, nb: unknown, lvt: unknown, valtbl: unknown, ppos: unknown, fused: unknown): unknown {
  if ((bi >= nb)) {
    return cons(ppos, fused);
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    const n = xaAirVNinsts(insts);
    const add16 = xaBeWasmVpairBlkAdd16(insts, 0n, n, lvt, new Map());
    const r = xaBeWasmVpairScanInsts(insts, 0n, n, bi, add16, valtbl, ppos, fused);
    return xaBeWasmVpairScanBlks(blks, al_wrap((bi + 1n)), nb, lvt, valtbl, head(r), tail(r));
  }
}

/** Select `add16` variables whose every use across the function was absorbed into paired `offset=16` accesses. */
// local
function xaBeWasmVpairDead(ks: unknown, fused: unknown, uses: unknown, srm: unknown, slots: unknown, dead: unknown): unknown {
  if ((ks === null)) {
    return dead;
  } else {
    const k = head(ks);
    const ok = (
      al_equal((fused.get(k) ?? null), (uses.get(k) ?? null)) &&
      (al_bool(((srm.get(k) ?? null) === null)) && al_bool(((slots.get(k) ?? null) === null)))
    );
    return xaBeWasmVpairDead(tail(ks), fused, uses, srm, slots, (al_truthy(ok) ? mapPut(dead, k, true) : dead));
  }
}

/** Plan paired 2x128-bit `v.load`/`v.store` fusion for a function: returns `(cons pair-positions dead-add16-set)`. */
export function xaBeWasmVpairPlan(blks: unknown, nb: unknown, lvt: unknown, valtbl: unknown, uses: unknown, srm: unknown, slots: unknown): unknown {
  const r = xaBeWasmVpairScanBlks(blks, 0n, nb, lvt, valtbl, new Map(), new Map());
  const fused = tail(r);
  return cons(head(r), xaBeWasmVpairDead(mapKeys(fused), fused, uses, srm, slots, new Map()));
}

/** Check a 32-byte vector access span `[base + off, base + off + 32)` once, folding `1..4080` into memarg offsets. */
// local
function xaBeWasmVmemAddr32(base: unknown, off: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const k = (al_eq(xaAirVOpTag(off), sym("imm-i")) ? xaAirVOpArg1(off) : 0n);
  const ioff = xaBeWasmFnInfo("__wasm_chk32_off", mc);
  const ichk = xaBeWasmFnInfo("__wasm_chk32", mc);
  if (((!(ioff === null)) && (1n <= k) && (k <= 4080n))) {
    const r = xaBeWasmOp(base, 126n, null, fx, mc, acc);
    return [xaObjWasmCall(nth(0n, ioff), xaObjWasmI64Const((4096n - k), head(r))), tail(r), k];
  } else {
    const r0 = xaBeWasmOp(base, 126n, null, fx, mc, acc);
    const r1 = (
      (al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))
        ? r0
        : (() => {
          const r = xaBeWasmOp(off, 126n, null, fx, tail(r0), head(r0));
          return cons(cons(124n, head(r)), tail(r));
        })()
    );
    const a = (
      (!(ichk === null))
        ? xaObjWasmCall(nth(0n, ichk), head(r1))
        : xaBeWasmChkAddr(32n, fx, tail(r1), head(r1))
    );
    return [a, tail(r1), 0n];
  }
}

/** True when the 32-byte `vpair` access at instruction key `k0` is proven in-bounds by a hoisted loop preheader. */
// local
function xaBeWasmVpairSkipP(k0: unknown, fx: unknown): unknown {
  const vp1 = (fx.get("vp-skip") ?? null);
  const sp = (fx.get("mchk-span") ?? null);
  const vp2 = ((sp === null) ? null : (sp.get("vp-skip") ?? null));
  return (
    (al_bool((!(vp1 === null))) && al_bool((!((vp1.get(k0) ?? null) === null)))) ||
    (al_bool((!(vp2 === null))) && al_bool((!((vp2.get(k0) ?? null) === null))))
  );
}

/** Emit a fused 2x128-bit `v.load` or `v.store` pair sharing one checked (or preheader-proven) i32 pointer. */
export function xaBeWasmEmitVpair(ins0: unknown, ins1: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const op = al_str(xaAirInstOp(ins0));
  const a0 = xaAirInstArgs(ins0);
  const a1 = xaAirInstArgs(ins1);
  const ti = (fx.get("ti") ?? null);
  const bop = nth(1n, a0);
  const oop = nth(2n, a0);
  const skip = (fx.get("mchk-skip") ?? null);
  const k0 = al_wrap((al_wrap((bi * 4294967296n)) + ii));
  const unck = (
    al_bool((!(skip === null))) &&
    (
      al_bool((!((skip.get(k0) ?? null) === null))) &&
      al_bool((!((skip.get(al_wrap((k0 + 1n))) ?? null) === null)))
    )
  );
  const r0 = (al_truthy(xaBeWasmVpairSkipP(k0, fx)) ? (() => {
    const rb = xaBeWasmOp(bop, 126n, null, fx, mc, acc);
    const ro = xaBeWasmOp(oop, 126n, null, fx, tail(rb), xaObjWasmOp(167n, head(rb)));
    return [xaObjWasmOp(106n, xaObjWasmOp(167n, head(ro))), tail(ro), 0n];
  })() : (al_truthy(unck) ? xaBeWasmVmemAddrUnck(bop, oop, 4080n, fx, mc, acc) : xaBeWasmVmemAddr32(bop, oop, fx, mc, acc)));
  const mo = nth(2n, r0);
  if (al_equal(op, "v.load")) {
    const d0 = xaAirVDstName(head(xaAirInstDsts(ins0)));
    const d1 = xaAirVDstName(head(xaAirInstDsts(ins1)));
    const a = (() => {
      const __th_1 = nth(0n, r0);
      const __th_2 = xaObjWasmLocalTee(ti, __th_1);
      const __th_3 = xaBeWasmLoadTyO("vec", mo, __th_2);
      const __th_4 = xaBeWasmSet(d0, 123n, fx, __th_3);
      const __th_5 = xaObjWasmLocalGet(ti, __th_4);
      const __th_6 = xaBeWasmLoadTyO("vec", al_wrap((mo + 16n)), __th_5);
      return xaBeWasmSet(d1, 123n, fx, __th_6);
    })();
    return cons(a, nth(1n, r0));
  } else {
    const r1 = xaBeWasmOp(nth(3n, a0), 123n, null, fx, nth(1n, r0), xaObjWasmLocalTee(ti, nth(0n, r0)));
    const aSt0 = xaObjWasmLocalGet(ti, xaBeWasmStoreTyO("vec", mo, head(r1)));
    const r2 = xaBeWasmOp(nth(3n, a1), 123n, null, fx, tail(r1), aSt0);
    return cons(xaBeWasmStoreTyO("vec", al_wrap((mo + 16n)), head(r2)), tail(r2));
  }
}

/** True when every predecessor `p` of loop header `h` is either a forward entry `< h` or the loop body `b`. */
// local
function xaBeWasmNloopPredsOkP(ps: unknown, h: unknown, b: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (((head(ps) < h) || (head(ps) === b))) {
    return xaBeWasmNloopPredsOkP(tail(ps), h, b);
  } else {
    return null;
  }
}

/** Detect consecutive 2-block natural loops `(h, h+1)` eligible for a native reducible Wasm `loop ... br 0 ... end`. */
// local
function xaBeWasmNloopsScan(blks: unknown, bidx: unknown, preds: unknown, h: unknown, nb: unknown, hdrs: unknown, bodies: unknown): unknown {
  if ((al_wrap((h + 1n)) >= nb)) {
    return cons(hdrs, bodies);
  } else {
    const b = al_wrap((h + 1n));
    const bh = xaAirVBlkAt(blks, h);
    const bb = xaAirVBlkAt(blks, b);
    const th = xaAirBlkTerm(bh);
    const tb = xaAirBlkTerm(bb);
    const okT = (
      (!(th === null))
        ? (
          al_equal(al_str(xaAirTermOp(th)), "br")
            ? (
              (xaAirBlkParams(bb) === null)
                ? (
                  (!(tb === null))
                    ? (
                      al_equal(al_str(xaAirTermOp(tb)), "jump")
                        ? (
                          ((bidx.get(xaAirVOpArg1(head(xaAirTermArgs(tb)))) ?? null) === h)
                            ? (
                              al_equal((preds.get(b) ?? null), [h])
                                ? xaBeWasmNloopPredsOkP((preds.get(h) ?? null), h, b)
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
    if ((!al_truthy(okT))) {
      return xaBeWasmNloopsScan(blks, bidx, preds, al_wrap((h + 1n)), nb, hdrs, bodies);
    } else {
      const targs = xaAirTermArgs(th);
      const bt = nth(1n, targs);
      const bf = nth(2n, targs);
      const ti = (bidx.get(xaAirVOpArg1(bt)) ?? null);
      const fi = (bidx.get(xaAirVOpArg1(bf)) ?? null);
      const isT = (
        al_bool((ti === b)) &&
        (al_bool((xaAirVOpArg2(bt) === null)) && (al_bool((fi < h)) || al_bool((fi > b))))
      );
      const isF = (
        al_bool((fi === b)) &&
        (al_bool((xaAirVOpArg2(bf) === null)) && (al_bool((ti < h)) || al_bool((ti > b))))
      );
      if ((al_truthy(isT) || al_truthy(isF))) {
        return xaBeWasmNloopsScan(blks, bidx, preds, al_wrap((h + 2n)), nb, mapPut(hdrs, h, cons(b, isT)), mapPut(bodies, b, h));
      } else {
        return xaBeWasmNloopsScan(blks, bidx, preds, al_wrap((h + 1n)), nb, hdrs, bodies);
      }
    }
  }
}

/** Plan native reducible 2-block Wasm loops for a function: returns `(cons hdr-map body-map)`. */
export function xaBeWasmNloops(blks: unknown, infos: unknown, bidx: unknown, nb: unknown): unknown {
  return xaBeWasmNloopsScan(blks, bidx, xaBeWasmSsyncPreds(infos, 0n, nb, new Map()), 0n, nb, new Map(), new Map());
}

/** Emit the header branch of a native 2-block loop, exiting out of `loop` (depth +1/+2) and falling through to body `h+1`. */
export function xaBeWasmEmitNloopBr(tm: unknown, bi: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirTermArgs(tm);
  const c0 = nth(0n, args);
  const bt = nth(1n, args);
  const bf = nth(2n, args);
  const bodyIsT = tail(((fx.get("nloop-hdr") ?? null).get(bi) ?? null));
  const ex = (al_truthy(bodyIsT) ? bf : bt);
  const j = xaBeWasmEdgeIdx(ex, fx);
  if (((j > bi) && (xaAirVOpArg2(ex) === null))) {
    const r0 = xaBeWasmPushBrCond(c0, bodyIsT, fx, mc, acc);
    return cons(xaBeWasmBrif(ex, bi, 1n, fx, head(r0)), tail(r0));
  } else {
    const r0 = xaBeWasmPushBrCond(c0, bodyIsT, fx, mc, acc);
    const r1 = xaBeWasmEdge(ex, bi, 2n, fx, tail(r0), xaObjWasmIf(64n, head(r0)));
    return cons(xaObjWasmEnd(head(r1)), tail(r1));
  }
}

/** Emit the back-edge jump of a native 2-block loop body directly to its enclosing `loop` (`br 0`). */
export function xaBeWasmEmitNloopBack(tm: unknown, h: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const r = xaBeWasmEdgeCopy(head(xaAirTermArgs(tm)), h, fx, mc, acc);
  return cons(xaObjWasmBr(0n, head(r)), tail(r));
}

/** True when forward Wasm byte list `bs` contains contiguous 4-byte sequence `(b0 b1 b2 b3)`. */
// local
function xaBeWasmBytesHas4P(bs: unknown, b0: unknown, b1: unknown, b2: unknown, b3: unknown): unknown {
  if (((bs === null) ||
    (tail(bs) === null) ||
    (tail(tail(bs)) === null) ||
    (tail(tail(tail(bs))) === null))) {
    return null;
  } else if ((al_equal(nth(0n, bs), b0) &&
    al_equal(nth(1n, bs), b1) &&
    al_equal(nth(2n, bs), b2) &&
    al_equal(nth(3n, bs), b3))) {
    return true;
  } else {
    return xaBeWasmBytesHas4P(tail(bs), b0, b1, b2, b3);
  }
}

/** True when forward Wasm byte list `bs` contains contiguous 3-byte sequence `(b0 b1 b2)`. */
// local
function xaBeWasmBytesHas3P(bs: unknown, b0: unknown, b1: unknown, b2: unknown): unknown {
  if (((bs === null) || (tail(bs) === null) || (tail(tail(bs)) === null))) {
    return null;
  } else if ((al_equal(nth(0n, bs), b0) && al_equal(nth(1n, bs), b1) && al_equal(nth(2n, bs), b2))) {
    return true;
  } else {
    return xaBeWasmBytesHas3P(tail(bs), b0, b1, b2);
  }
}

/** Minimal `f32` `v.div` + `v.sqrt` AIR-L module verifying `f32x4.div` (231) and `f32x4.sqrt` (227) emission. */
// local
function xaBeWasmF32DivsqrtSrc(): unknown {
  return ("(air-module wasm_f32_ds\n" + "  (func f32_ds ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec)))) -> (val)\n" + "    (attrs (effects read write) loop-opt)\n" + "    (block entry ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec))))\n" + "      (= (va (vec f32 4)) (v.load (type (vec f32 4)) a (i 11)))\n" + "      (= (vb (vec f32 4)) (v.load (type (vec f32 4)) b (i 11)))\n" + "      (= (vs (vec f32 4)) (v.sqrt va))\n" + "      (= (vr (vec f32 4)) (v.div vs vb))\n" + "      (v.store (type (vec f32 4)) d (i 11) vr)\n" + "      (ret d))))\n");
}

/** Minimal dual-width `lv-avx2` f64 add map fixture for `xa-be-wasm-w256-selftest`. */
// local
function xaBeWasmW256StSrc(): unknown {
  return ("(air-module wasm_w256\n" + "  (func w256_add ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n" + "    (attrs (effects read write div sync) loop-opt)\n" + "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n" + "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n" + "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n" + "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n" + "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n" + "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (= (vb (vec f64 4)) (v.load (type (vec f64 4)) b o4))\n" + "      (= (vr (vec f64 4)) (v.add va vb)) (v.store (type (vec f64 4)) d o4 vr) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n" + "    (block vz () (v.zeroupper) (jump done i4))\n" + "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done i2)))\n" + "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n" + "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (= (vb2 (vec f64 2)) (v.load (type (vec f64 2)) b o2))\n" + "      (= (vr2 (vec f64 2)) (v.add va2 vb2)) (v.store (type (vec f64 2)) d o2 vr2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n" + "    (block done ((ix i64)) (ret d))))\n");
}

/** Mismatched-exit `lv-avx2` fixture (`vz` exits to `done`, `h2` exits to `done2`): must fail closed to 128-bit strip. */
// local
function xaBeWasmW256BadSrc(): unknown {
  return ("(air-module wasm_w256_bad\n" + "  (func w256_bad ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64)) -> (val)\n" + "    (attrs (effects read write div sync) loop-opt)\n" + "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64))\n" + "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n" + "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n" + "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n" + "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n" + "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (v.store (type (vec f64 4)) d o4 va) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n" + "    (block vz () (v.zeroupper) (jump done i4))\n" + "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done2 i2)))\n" + "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n" + "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (v.store (type (vec f64 2)) d o2 va2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n" + "    (block done ((ix i64)) (ret d))\n" + "    (block done2 ((iy i64)) (ret a))))\n");
}

/** Unit self-test for Wasm32 2x128-bit SIMD128 legalization, `offset=16` fusion, fail-closed bad-exit, and f32 div/sqrt. */
export function xaBeWasmW256Selftest(): unknown {
  const infos = mapPut(mapPut(mapPut(mapPut(new Map(), "rt_wasm_oob_trap", [0n]), "__wasm_chk16", [1n]), "__wasm_chk32", [2n]), "__wasm_chk32_off", [3n]);
  const mc = mapPut(mapPut(new Map(), "nogc", new Map()), "fns", infos);
  const pr = xaAirParseStr(xaBeWasmW256StSrc());
  const fn0 = (al_truthy(head(pr)) ? head(xaAirModFuncs(tail(pr))) : null);
  const fn1 = ((fn0 === null) ? null : xaBeWasmW256Fn(fn0, mc));
  const rec = ((fn1 === null) ? null : head(xaBeWasmCompileFn(fn0, null, null, null, mc)));
  const body = ((rec === null) ? null : reverse(nth(4n, rec)));
  const hasLd16 = xaBeWasmBytesHas4P(body, 253n, 0n, 4n, 16n);
  const hasSt16 = xaBeWasmBytesHas4P(body, 253n, 11n, 4n, 16n);
  const hasNloop = xaBeWasmBytesHas3P(body, 12n, 0n, 11n);
  const bpr = xaAirParseStr(xaBeWasmW256BadSrc());
  const bfn0 = (al_truthy(head(bpr)) ? head(xaAirModFuncs(tail(bpr))) : null);
  const bfn1 = ((bfn0 === null) ? null : xaBeWasmW256Fn(bfn0, mc));
  const badOk = (
    al_bool((!(bfn1 === null))) &&
    (
      al_bool((!al_truthy(xaAirOptLvAvx2P(bfn1)))) &&
      al_bool(((xaAirFnBlkidx(bfn1).get("h4") ?? null) === null))
    )
  );
  const dpr = xaAirParseStr(xaBeWasmF32DivsqrtSrc());
  const dfn0 = (al_truthy(head(dpr)) ? head(xaAirModFuncs(tail(dpr))) : null);
  const drec = ((dfn0 === null) ? null : head(xaBeWasmCompileFn(dfn0, null, null, null, mc)));
  const dbody = ((drec === null) ? null : reverse(nth(4n, drec)));
  const hasF32Sqrt = xaBeWasmBytesHas3P(dbody, 253n, 227n, 1n);
  const hasF32Div = xaBeWasmBytesHas3P(dbody, 253n, 231n, 1n);
  const ok = (
    (!(fn1 === null))
      ? (
        (!al_truthy(xaAirOptLvAvx2P(fn1)))
          ? (
            al_truthy(hasLd16)
              ? (
                al_truthy(hasSt16)
                  ? (
                    al_truthy(hasNloop)
                      ? (al_truthy(badOk) ? (al_truthy(hasF32Sqrt) ? hasF32Div : null) : null)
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
    return true;
  } else {
    throw new Error(("wasm-w256 selftest: " + formatSexp(
  [
    sym("ld16"),
    hasLd16,
    sym("st16"),
    hasSt16,
    sym("nloop"),
    hasNloop,
    sym("bad"),
    badOk,
    sym("f32-sqrt"),
    hasF32Sqrt,
    sym("f32-div"),
    hasF32Div
  ]
)));
  }
}

/** CLI entry point for `xa-be-wasm-w256-selftest` (`--call xa-be-wasm-w256-selftest-cli`). */
/** @caps !io */
export function xaBeWasmW256SelftestCli(): unknown {
  xaBeWasmW256Selftest();
  print("[PASS] wasm32 2x128 SIMD128 legalization, offset=16 fusion, native loop, bad-exit & f32 div/sqrt");
  return 0n;
}

/** Count SSA var uses in operand worklist `stk` into map `uc` (100% tail-recursive). */
// local
function xaBeWasmGdUseOps(stk: unknown, uc: unknown): unknown {
  if ((!pairp(stk))) {
    return uc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaBeWasmGdUseOps(rem, uc);
    } else if (al_eq(head(x), sym("var"))) {
      const vn = nth(1n, x);
      const c = (uc.get(vn) ?? null);
      return xaBeWasmGdUseOps(rem, mapPut(uc, vn, ((c === null) ? 1n : al_wrap((c + 1n)))));
    } else if (al_eq(head(x), sym("blk-ref"))) {
      return xaBeWasmGdUseOps(cons(nth(2n, x), rem), uc);
    } else if (symbolp(head(x))) {
      return xaBeWasmGdUseOps(cons(tail(x), rem), uc);
    } else {
      return xaBeWasmGdUseOps(cons(head(x), cons(tail(x), rem)), uc);
    }
  }
}

/** Count SSA var uses across instructions `i..n-1` into map `uc`. */
// local
function xaBeWasmGdUseInsts(insts: unknown, i: unknown, n: unknown, uc: unknown): unknown {
  if ((i >= n)) {
    return uc;
  } else {
    return xaBeWasmGdUseInsts(insts, al_wrap((i + 1n)), n, xaBeWasmGdUseOps(xaAirInstArgs(xaAirVInstAt(insts, i)), uc));
  }
}

/** Count SSA var uses and build `bmap` (`blk-name -> blk`) across `blks[bi..nb-1]`. */
export function xaBeWasmGdScanBlks(blks: unknown, bi: unknown, nb: unknown, bmap: unknown, uc: unknown): unknown {
  if ((bi >= nb)) {
    return cons(bmap, uc);
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const uc1 = xaBeWasmGdUseInsts(insts, 0n, xaAirVNinsts(insts), uc);
    const tm = xaAirBlkTerm(b);
    const uc2 = ((tm === null) ? uc1 : xaBeWasmGdUseOps(xaAirTermArgs(tm), uc1));
    return xaBeWasmGdScanBlks(blks, al_wrap((bi + 1n)), nb, mapPut(bmap, xaAirBlkName(b), b), uc2);
  }
}

/** Return single destination var name of instruction `ins`, or nil. */
export function xaBeWasmGdDst(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((pairp(ds) && (tail(ds) === null))) {
    return xaAirVDstName(head(ds));
  } else {
    return null;
  }
}

/** True when `dm[dlbl]` is the canonical `"Runtime type error\n"` string. */
// local
function xaBeWasmGdIsRtypeErrP(dlbl: unknown, dm: unknown): unknown {
  const e = ((dm === null) ? null : (dm.get(dlbl) ?? null));
  return (pairp(e) && (al_equal(nth(0n, e), "string") && al_equal(nth(1n, e), "Runtime type error\n")));
}

/** Return `(list v bv av cv K)` if `insts[ni-3..ni-1]` is `(l.val.bits v) / (l.and bv 7) / (l.eq av K)`, else nil. */
export function xaBeWasmGdTagTail(insts: unknown, ni: unknown): unknown {
  if ((ni < 3n)) {
    return null;
  } else {
    const i0 = xaAirVInstAt(insts, al_wrap((ni - 3n)));
    const i1 = xaAirVInstAt(insts, al_wrap((ni - 2n)));
    const i2 = xaAirVInstAt(insts, al_wrap((ni - 1n)));
    const bv = xaBeWasmGdDst(i0);
    const av = xaBeWasmGdDst(i1);
    const cv = xaBeWasmGdDst(i2);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    if ((al_truthy(bv) &&
      al_truthy(av) &&
      al_truthy(cv) &&
      al_equal(al_str(xaAirInstOp(i0)), "l.val.bits") &&
      pairp(a0) &&
      al_eq(xaAirVOpTag(head(a0)), sym("var")) &&
      al_equal(al_str(xaAirInstOp(i1)), "l.and") &&
      (xaListLen(a1) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a1)), bv) &&
      al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, a1)), 7n) &&
      al_equal(al_str(xaAirInstOp(i2)), "l.eq") &&
      (xaListLen(a2) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a2)), av) &&
      al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")))) {
      return [xaAirVOpArg1(head(a0)), bv, av, cv, xaAirVOpArg1(nth(1n, a2))];
    } else {
      return null;
    }
  }
}

/** Return `imm-data` label if `eb` is a 0-param non-handler block doing `h.const (imm-data K)` + `trap user_str`, else nil. */
export function xaBeWasmGdErrStr(eb: unknown): unknown {
  if (((eb === null) ||
    pairp(xaAirBlkParams(eb)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(eb), "handler")))) {
    return null;
  } else {
    const is = xaAirBlkInsts(eb);
    const tm = xaAirBlkTerm(eb);
    if (((xaAirVNinsts(is) === 1n) && (!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "trap"))) {
      const i0 = xaAirVInstAt(is, 0n);
      const dn = xaBeWasmGdDst(i0);
      const a0 = xaAirInstArgs(i0);
      const ta = xaAirTermArgs(tm);
      if ((al_truthy(dn) &&
        al_equal(al_str(xaAirInstOp(i0)), "h.const") &&
        pairp(a0) &&
        al_eq(xaAirVOpTag(head(a0)), sym("imm-data")) &&
        (xaListLen(ta) === 2n) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, ta))), "user_str") &&
        al_eq(xaAirVOpTag(nth(1n, ta)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(1n, ta)), dn))) {
        return xaAirVOpArg1(head(a0));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** True when `blk` is a 0-param non-handler block with 0 instructions whose terminator is `(jump (blk-ref tgt nil))`. */
// local
function xaBeWasmGdJumpOnlyP(blk: unknown, tgt: unknown): unknown {
  return (
    (!(blk === null))
      ? (
        (xaAirBlkParams(blk) === null)
          ? (
            (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))
              ? (
                (xaAirVNinsts(xaAirBlkInsts(blk)) === 0n)
                  ? (() => {
                    const tm = xaAirBlkTerm(blk);
                    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "jump")) ? xaAirTermArgs(tm) : null);
                    return (
                      al_bool((xaListLen(ta) === 1n)) &&
                      (
                        al_eq(head(head(ta)), sym("blk-ref")) &&
                        (al_equal(nth(1n, head(ta)), tgt) && al_bool((nth(2n, head(ta)) === null)))
                      )
                    );
                  })()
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
 * Return `b_len_name` if `b_sub` is the exact `sub == 104` guard for `v` -> `err` (accepting `-O2` direct collapse,
 * `-O1` post-CFG-collapse `b_s152 -> (jump err)`, or legacy `b_s120 -> b_s152` chains), else nil.
 */
// local
function xaBeWasmGdMatchSub104(b_sub: unknown, v: unknown, err: unknown, bmap: unknown, uc: unknown): unknown {
  if (((b_sub === null) ||
    pairp(xaAirBlkParams(b_sub)) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b_sub), "handler")) ||
    (!(xaAirVNinsts(xaAirBlkInsts(b_sub)) === 3n)))) {
    return null;
  } else {
    const is = xaAirBlkInsts(b_sub);
    const tm = xaAirBlkTerm(b_sub);
    const i0 = xaAirVInstAt(is, 0n);
    const i1 = xaAirVInstAt(is, 1n);
    const i2 = xaAirVInstAt(is, 2n);
    const hv = xaBeWasmGdDst(i0);
    const sv = xaBeWasmGdDst(i1);
    const c1 = xaBeWasmGdDst(i2);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    const svu = ((sv === null) ? 0n : (uc.get(sv) ?? null));
    if ((al_truthy(hv) &&
      al_truthy(sv) &&
      al_truthy(c1) &&
      al_equal((uc.get(hv) ?? null), 1n) &&
      al_equal((uc.get(c1) ?? null), 1n) &&
      al_equal(al_str(xaAirInstOp(i0)), "l.load") &&
      (xaListLen(a0) === 3n) &&
      al_equal(xaAirVOpArg1(nth(0n, a0)), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a0)), v) &&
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
      (xaListLen(ta) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, ta)), c1) &&
      (nth(2n, nth(1n, ta)) === null) &&
      (nth(2n, nth(2n, ta)) === null))) {
      const okNm = nth(1n, nth(1n, ta));
      const f1 = nth(1n, nth(2n, ta));
      if ((al_equal(svu, 1n) &&
        (al_equal(f1, err) || al_truthy(xaBeWasmGdJumpOnlyP((bmap.get(f1) ?? null), err))))) {
        return okNm;
      } else if ((al_equal(svu, 2n) || al_equal(svu, 3n))) {
        const b120 = (bmap.get(f1) ?? null);
        if (((!(b120 === null)) &&
          (xaAirBlkParams(b120) === null) &&
          (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b120), "handler")))) &&
          (xaAirVNinsts(xaAirBlkInsts(b120)) === 1n) &&
          (!(xaAirBlkTerm(b120) === null)))) {
          const j0 = xaAirVInstAt(xaAirBlkInsts(b120), 0n);
          const c2 = xaBeWasmGdDst(j0);
          const ja = xaAirInstArgs(j0);
          const jtm = xaAirBlkTerm(b120);
          const jop = al_str(xaAirTermOp(jtm));
          const jta = xaAirTermArgs(jtm);
          const eq120 = (
            al_truthy(c2)
              ? (
                al_equal(al_str(xaAirInstOp(j0)), "l.eq") &&
                (
                  al_bool((xaListLen(ja) === 2n)) &&
                  (
                    al_eq(xaAirVOpTag(nth(0n, ja)), sym("var")) &&
                    (
                      al_equal(xaAirVOpArg1(nth(0n, ja)), sv) &&
                      (al_eq(xaAirVOpTag(nth(1n, ja)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, ja)), 120n))
                    )
                  )
                )
              )
              : null
          );
          const jmpErr = (
            al_truthy(eq120)
              ? (
                al_equal(svu, 2n) &&
                (
                  al_bool(((uc.get(c2) ?? null) === null)) &&
                  (
                    al_equal(jop, "jump") &&
                    (
                      al_bool((xaListLen(jta) === 1n)) &&
                      (
                        al_eq(head(head(jta)), sym("blk-ref")) &&
                        (al_equal(nth(1n, head(jta)), err) && al_bool((nth(2n, head(jta)) === null)))
                      )
                    )
                  )
                )
              )
              : null
          );
          const f2 = (
            (al_truthy(eq120) &&
              al_equal((uc.get(c2) ?? null), 1n) &&
              al_equal(jop, "br") &&
              (xaListLen(jta) === 3n) &&
              al_eq(xaAirVOpTag(nth(0n, jta)), sym("var")) &&
              al_equal(xaAirVOpArg1(nth(0n, jta)), c2) &&
              al_equal(nth(1n, nth(1n, jta)), err) &&
              (nth(2n, nth(1n, jta)) === null) &&
              (nth(2n, nth(2n, jta)) === null))
              ? nth(1n, nth(2n, jta))
              : null
          );
          if (al_truthy(jmpErr)) {
            return okNm;
          } else if ((f2 === null)) {
            return null;
          } else if (al_equal(svu, 2n)) {
            if ((al_equal(f2, err) || al_truthy(xaBeWasmGdJumpOnlyP((bmap.get(f2) ?? null), err)))) {
              return okNm;
            } else {
              return null;
            }
          } else {
            const b152 = (bmap.get(f2) ?? null);
            if (((!(b152 === null)) &&
              (xaAirBlkParams(b152) === null) &&
              (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b152), "handler")))) &&
              (xaAirVNinsts(xaAirBlkInsts(b152)) === 1n) &&
              al_equal(al_str(xaAirTermOp(xaAirBlkTerm(b152))), "br"))) {
              const k0 = xaAirVInstAt(xaAirBlkInsts(b152), 0n);
              const c3 = xaBeWasmGdDst(k0);
              const ka = xaAirInstArgs(k0);
              const kta = xaAirTermArgs(xaAirBlkTerm(b152));
              if ((al_truthy(c3) &&
                al_equal((uc.get(c3) ?? null), 1n) &&
                al_equal(al_str(xaAirInstOp(k0)), "l.eq") &&
                (xaListLen(ka) === 2n) &&
                al_eq(xaAirVOpTag(nth(0n, ka)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(0n, ka)), sv) &&
                al_eq(xaAirVOpTag(nth(1n, ka)), sym("imm-i")) &&
                al_equal(xaAirVOpArg1(nth(1n, ka)), 152n) &&
                (xaListLen(kta) === 3n) &&
                al_eq(xaAirVOpTag(nth(0n, kta)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(0n, kta)), c3) &&
                al_equal(nth(1n, nth(1n, kta)), err) &&
                (nth(2n, nth(1n, kta)) === null) &&
                al_equal(nth(1n, nth(2n, kta)), err) &&
                (nth(2n, nth(2n, kta)) === null))) {
                return okNm;
              } else {
                return null;
              }
            } else {
              return null;
            }
          }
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

/**
 * Match struct guard tail `(b_len -> b_tag -> ok)` for `v` and `err` (supporting both `l.shl 3 + l.eq` and `-O2`
 * strength-reduced unshifted `l.eq`); return `(list len_fx sym ok)` or nil.
 */
// local
function xaBeWasmGdMatchStruct(b_len: unknown, v: unknown, err: unknown, bmap: unknown, uc: unknown): unknown {
  const ni = (
    ((b_len === null) ||
      pairp(xaAirBlkParams(b_len)) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b_len), "handler")))
      ? -1n
      : xaAirVNinsts(xaAirBlkInsts(b_len))
  );
  if (((!(ni === 3n)) && (!(ni === 2n)))) {
    return null;
  } else {
    const is = xaAirBlkInsts(b_len);
    const tm = xaAirBlkTerm(b_len);
    const i0 = xaAirVInstAt(is, 0n);
    const a0 = xaAirInstArgs(i0);
    const lv = xaBeWasmGdDst(i0);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    const lenFx = (
      (al_truthy(lv) &&
        al_equal((uc.get(lv) ?? null), 1n) &&
        al_equal(al_str(xaAirInstOp(i0)), "l.load") &&
        (xaListLen(a0) === 3n) &&
        al_equal(xaAirVOpArg1(nth(0n, a0)), "i64") &&
        al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(1n, a0)), v) &&
        al_eq(xaAirVOpTag(nth(2n, a0)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(2n, a0)), 3n) &&
        (xaListLen(ta) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
        (nth(2n, nth(1n, ta)) === null) &&
        al_equal(nth(1n, nth(2n, ta)), err) &&
        (nth(2n, nth(2n, ta)) === null))
        ? (
          (ni === 3n)
            ? (() => {
              const i1 = xaAirVInstAt(is, 1n);
              const i2 = xaAirVInstAt(is, 2n);
              const lfx = xaBeWasmGdDst(i1);
              const cl = xaBeWasmGdDst(i2);
              const a1 = xaAirInstArgs(i1);
              const a2 = xaAirInstArgs(i2);
              if ((al_truthy(lfx) &&
                al_truthy(cl) &&
                al_equal((uc.get(lfx) ?? null), 1n) &&
                al_equal((uc.get(cl) ?? null), 1n) &&
                al_equal(al_str(xaAirInstOp(i1)), "l.shl") &&
                (xaListLen(a1) === 2n) &&
                al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(0n, a1)), lv) &&
                al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) &&
                al_equal(xaAirVOpArg1(nth(1n, a1)), 3n) &&
                al_equal(al_str(xaAirInstOp(i2)), "l.eq") &&
                (xaListLen(a2) === 2n) &&
                al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(0n, a2)), lfx) &&
                al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")) &&
                al_equal(xaAirVOpArg1(nth(0n, ta)), cl))) {
                const c = xaAirVOpArg1(nth(1n, a2));
                if ((numberp(c) && (!f64p(c)))) {
                  return c;
                } else {
                  return null;
                }
              } else {
                return null;
              }
            })()
            : (() => {
              const i1 = xaAirVInstAt(is, 1n);
              const cl = xaBeWasmGdDst(i1);
              const a1 = xaAirInstArgs(i1);
              const rl = ((xaListLen(a1) === 2n) ? xaAirVOpArg1(nth(1n, a1)) : null);
              if ((al_truthy(cl) &&
                al_equal((uc.get(cl) ?? null), 1n) &&
                al_equal(al_str(xaAirInstOp(i1)), "l.eq") &&
                (xaListLen(a1) === 2n) &&
                al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(0n, a1)), lv) &&
                al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) &&
                numberp(rl) &&
                (!f64p(rl)) &&
                (rl >= 0n) &&
                (rl <= 144115188075855871n) &&
                al_equal(xaAirVOpArg1(nth(0n, ta)), cl))) {
                return al_wrap((rl << 3n));
              } else {
                return null;
              }
            })()
        )
        : null
    );
    if ((!(lenFx === null))) {
      const bt = (bmap.get(nth(1n, nth(1n, ta))) ?? null);
      if (((!(bt === null)) &&
        (xaAirBlkParams(bt) === null) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bt), "handler")))) &&
        (xaAirVNinsts(xaAirBlkInsts(bt)) === 5n) &&
        al_equal(al_str(xaAirTermOp(xaAirBlkTerm(bt))), "br"))) {
        const tis = xaAirBlkInsts(bt);
        const tta = xaAirTermArgs(xaAirBlkTerm(bt));
        const t0 = xaAirVInstAt(tis, 0n);
        const t1 = xaAirVInstAt(tis, 1n);
        const t2 = xaAirVInstAt(tis, 2n);
        const t3 = xaAirVInstAt(tis, 3n);
        const t4 = xaAirVInstAt(tis, 4n);
        const tv = xaBeWasmGdDst(t0);
        const sv = xaBeWasmGdDst(t1);
        const tb = xaBeWasmGdDst(t2);
        const sb = xaBeWasmGdDst(t3);
        const ct = xaBeWasmGdDst(t4);
        if ((al_truthy(tv) &&
          al_truthy(sv) &&
          al_truthy(tb) &&
          al_truthy(sb) &&
          al_truthy(ct) &&
          al_equal((uc.get(tv) ?? null), 1n) &&
          al_equal((uc.get(sv) ?? null), 1n) &&
          al_equal((uc.get(tb) ?? null), 1n) &&
          al_equal((uc.get(sb) ?? null), 1n) &&
          al_equal((uc.get(ct) ?? null), 1n) &&
          al_equal(al_str(xaAirInstOp(t0)), "l.load") &&
          al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(t0))), "val") &&
          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(t0))), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(t0))), v) &&
          al_eq(xaAirVOpTag(nth(2n, xaAirInstArgs(t0))), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(2n, xaAirInstArgs(t0))), 11n) &&
          al_equal(al_str(xaAirInstOp(t1)), "h.const") &&
          al_eq(xaAirVOpTag(head(xaAirInstArgs(t1))), sym("imm-sym")) &&
          al_equal(al_str(xaAirInstOp(t2)), "l.val.bits") &&
          al_equal(xaAirVOpArg1(head(xaAirInstArgs(t2))), tv) &&
          al_equal(al_str(xaAirInstOp(t3)), "l.val.bits") &&
          al_equal(xaAirVOpArg1(head(xaAirInstArgs(t3))), sv) &&
          al_equal(al_str(xaAirInstOp(t4)), "l.eq") &&
          al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(t4))), tb) &&
          al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(t4))), sb) &&
          (xaListLen(tta) === 3n) &&
          al_eq(xaAirVOpTag(nth(0n, tta)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, tta)), ct) &&
          (nth(2n, nth(1n, tta)) === null) &&
          al_equal(nth(1n, nth(2n, tta)), err) &&
          (nth(2n, nth(2n, tta)) === null))) {
          return [lenFx, xaAirVOpArg1(head(xaAirInstArgs(t1))), nth(1n, nth(1n, tta))];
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

/**
 * Match ADT guard tail `(b_len -> b_t0 -> b_lo -> b_hi -> ok)` for `v` and `err` (supporting `-O1` `l.ge lfx 8`
 * and `-O2` strength-reduced `l.ge lv 1` with or without live `lfx`/`lv`); return `(list lfx-or-nil lo_w hi_w ok lv-or-nil)` or nil.
 */
// local
function xaBeWasmGdMatchAdt(b_len: unknown, v: unknown, err: unknown, bmap: unknown, uc: unknown): unknown {
  const ni = (
    ((b_len === null) ||
      pairp(xaAirBlkParams(b_len)) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b_len), "handler")))
      ? -1n
      : xaAirVNinsts(xaAirBlkInsts(b_len))
  );
  if (((!(ni === 3n)) && (!(ni === 2n)))) {
    return null;
  } else {
    const is = xaAirBlkInsts(b_len);
    const tm = xaAirBlkTerm(b_len);
    const i0 = xaAirVInstAt(is, 0n);
    const a0 = xaAirInstArgs(i0);
    const lv = xaBeWasmGdDst(i0);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    const lenOk = (
      al_truthy(lv)
        ? (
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
                      al_equal(xaAirVOpArg1(nth(2n, a0)), 3n) &&
                      (
                        al_bool((xaListLen(ta) === 3n)) &&
                        (
                          al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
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
        : null
    );
    const lvU = (al_truthy(lv) ? (uc.get(lv) ?? null) : 0n);
    const lfxRes = ((!al_truthy(lenOk)) ? null : ((ni === 3n) ? (() => {
      const i1 = xaAirVInstAt(is, 1n);
      const i2 = xaAirVInstAt(is, 2n);
      const lfx = xaBeWasmGdDst(i1);
      const cl = xaBeWasmGdDst(i2);
      const a1 = xaAirInstArgs(i1);
      const a2 = xaAirInstArgs(i2);
      if ((al_truthy(lfx) &&
        al_truthy(cl) &&
        al_equal((uc.get(cl) ?? null), 1n) &&
        al_equal(al_str(xaAirInstOp(i1)), "l.shl") &&
        (xaListLen(a1) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, a1)), lv) &&
        al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, a1)), 3n) &&
        al_equal(al_str(xaAirInstOp(i2)), "l.ge") &&
        (xaListLen(a2) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(0n, ta)), cl))) {
        if ((al_equal(xaAirVOpArg1(nth(0n, a2)), lfx) &&
          al_equal(xaAirVOpArg1(nth(1n, a2)), 8n) &&
          (lvU >= 1n))) {
          return cons(lfx, ((lvU > 1n) ? lv : null));
        } else if ((al_equal(xaAirVOpArg1(nth(0n, a2)), lv) &&
          al_equal(xaAirVOpArg1(nth(1n, a2)), 1n) &&
          (lvU >= 2n))) {
          return cons(lfx, ((lvU > 2n) ? lv : null));
        } else {
          return null;
        }
      } else {
        return null;
      }
    })() : (() => {
      const i1 = xaAirVInstAt(is, 1n);
      const cl = xaBeWasmGdDst(i1);
      const a1 = xaAirInstArgs(i1);
      if ((al_truthy(cl) &&
        (lvU >= 1n) &&
        al_equal((uc.get(cl) ?? null), 1n) &&
        al_equal(al_str(xaAirInstOp(i1)), "l.ge") &&
        (xaListLen(a1) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, a1)), lv) &&
        al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, a1)), 1n) &&
        al_equal(xaAirVOpArg1(nth(0n, ta)), cl))) {
        return cons(null, ((lvU > 1n) ? lv : null));
      } else {
        return null;
      }
    })()));
    if ((!(lfxRes === null))) {
      const lfx = head(lfxRes);
      const liveLv = tail(lfxRes);
      const bt0 = (bmap.get(nth(1n, nth(1n, ta))) ?? null);
      if (((!(bt0 === null)) &&
        (xaAirBlkParams(bt0) === null) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bt0), "handler")))) &&
        (xaAirVNinsts(xaAirBlkInsts(bt0)) === 4n) &&
        al_equal(al_str(xaAirTermOp(xaAirBlkTerm(bt0))), "br"))) {
        const tis = xaAirBlkInsts(bt0);
        const tta = xaAirTermArgs(xaAirBlkTerm(bt0));
        const t0 = xaAirVInstAt(tis, 0n);
        const t1 = xaAirVInstAt(tis, 1n);
        const t2 = xaAirVInstAt(tis, 2n);
        const t3 = xaAirVInstAt(tis, 3n);
        const tv = xaBeWasmGdDst(t0);
        const tb = xaBeWasmGdDst(t1);
        const ta_v = xaBeWasmGdDst(t2);
        const ct0 = xaBeWasmGdDst(t3);
        const cseCt = (al_truthy(ct0) ? al_equal((uc.get(ct0) ?? null), 4n) : null);
        const lb1Ct = (al_truthy(ct0) ? al_equal((uc.get(ct0) ?? null), 1n) : null);
        const blo = (
          (al_truthy(tv) &&
            al_truthy(tb) &&
            al_truthy(ta_v) &&
            al_truthy(ct0) &&
            al_equal((uc.get(tv) ?? null), 4n) &&
            al_equal((uc.get(tb) ?? null), 4n) &&
            ((al_truthy(cseCt) && al_equal((uc.get(ta_v) ?? null), 2n)) ||
              (al_truthy(lb1Ct) &&
                (al_equal((uc.get(ta_v) ?? null), 3n) || al_equal((uc.get(ta_v) ?? null), 4n)))) &&
            al_equal(al_str(xaAirInstOp(t0)), "l.load") &&
            al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(t0))), "val") &&
            al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(t0))), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(t0))), v) &&
            al_eq(xaAirVOpTag(nth(2n, xaAirInstArgs(t0))), sym("imm-i")) &&
            al_equal(xaAirVOpArg1(nth(2n, xaAirInstArgs(t0))), 11n) &&
            al_equal(al_str(xaAirInstOp(t1)), "l.val.bits") &&
            al_equal(xaAirVOpArg1(head(xaAirInstArgs(t1))), tv) &&
            al_equal(al_str(xaAirInstOp(t2)), "l.and") &&
            al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(t2))), tb) &&
            al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(t2))), 7n) &&
            al_equal(al_str(xaAirInstOp(t3)), "l.eq") &&
            al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(t3))), ta_v) &&
            al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(t3))), 0n) &&
            (xaListLen(tta) === 3n) &&
            al_eq(xaAirVOpTag(nth(0n, tta)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, tta)), ct0) &&
            (nth(2n, nth(1n, tta)) === null) &&
            (nth(2n, nth(2n, tta)) === null))
            ? (bmap.get(nth(1n, nth(1n, tta))) ?? null)
            : null
        );
        if (((!(blo === null)) &&
          (xaAirBlkParams(blo) === null) &&
          (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blo), "handler")))) &&
          (xaAirVNinsts(xaAirBlkInsts(blo)) === 1n) &&
          al_equal(al_str(xaAirTermOp(xaAirBlkTerm(blo))), "br"))) {
          const lo0 = xaAirVInstAt(xaAirBlkInsts(blo), 0n);
          const clo = xaBeWasmGdDst(lo0);
          const lota = xaAirTermArgs(xaAirBlkTerm(blo));
          const lo_w = xaAirVOpArg1(nth(1n, xaAirInstArgs(lo0)));
          const loFa = ((xaListLen(lota) === 3n) ? nth(2n, nth(2n, lota)) : null);
          const bhi = (
            (al_truthy(clo) &&
              al_equal((uc.get(clo) ?? null), 1n) &&
              al_equal(al_str(xaAirInstOp(lo0)), "l.ge") &&
              al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(lo0))), tb) &&
              al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(lo0))), sym("imm-i")) &&
              numberp(lo_w) &&
              (!f64p(lo_w)) &&
              (lo_w >= 0n) &&
              (lo_w <= 1152921504606846975n) &&
              ((lo_w & 7n) === 0n) &&
              (xaListLen(lota) === 3n) &&
              al_equal(xaAirVOpArg1(nth(0n, lota)), clo) &&
              (nth(2n, nth(1n, lota)) === null) &&
              al_truthy((
                al_truthy(cseCt)
                  ? (
                    al_bool((xaListLen(loFa) === 1n)) &&
                    (al_eq(xaAirVOpTag(head(loFa)), sym("var")) && al_equal(xaAirVOpArg1(head(loFa)), ct0))
                  )
                  : al_bool((loFa === null))
              )))
              ? (bmap.get(nth(1n, nth(1n, lota))) ?? null)
              : null
          );
          if (((!(bhi === null)) &&
            (xaAirBlkParams(bhi) === null) &&
            (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bhi), "handler")))) &&
            (xaAirVNinsts(xaAirBlkInsts(bhi)) === 1n) &&
            al_equal(al_str(xaAirTermOp(xaAirBlkTerm(bhi))), "br"))) {
            const hi0 = xaAirVInstAt(xaAirBlkInsts(bhi), 0n);
            const chi = xaBeWasmGdDst(hi0);
            const hita = xaAirTermArgs(xaAirBlkTerm(bhi));
            const hi_w = xaAirVOpArg1(nth(1n, xaAirInstArgs(hi0)));
            const hiFa = ((xaListLen(hita) === 3n) ? nth(2n, nth(2n, hita)) : null);
            const ok = ((xaListLen(hita) === 3n) ? nth(1n, nth(1n, hita)) : null);
            const bj_nm = ((xaListLen(hita) === 3n) ? nth(1n, nth(2n, hita)) : null);
            if ((al_truthy(chi) &&
              al_equal((uc.get(chi) ?? null), 1n) &&
              al_equal(al_str(xaAirInstOp(hi0)), "l.lt") &&
              al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(hi0))), tb) &&
              al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(hi0))), sym("imm-i")) &&
              numberp(hi_w) &&
              (!f64p(hi_w)) &&
              (hi_w >= lo_w) &&
              (hi_w <= 1152921504606846975n) &&
              ((hi_w & 7n) === 0n) &&
              (xaListLen(hita) === 3n) &&
              al_equal(xaAirVOpArg1(nth(0n, hita)), chi) &&
              (nth(2n, nth(1n, hita)) === null) &&
              al_equal(bj_nm, nth(1n, nth(2n, lota))) &&
              al_truthy((
                al_truthy(cseCt)
                  ? (
                    al_bool((xaListLen(hiFa) === 1n)) &&
                    (al_eq(xaAirVOpTag(head(hiFa)), sym("var")) && al_equal(xaAirVOpArg1(head(hiFa)), ct0))
                  )
                  : al_bool((hiFa === null))
              )) &&
              al_truthy(xaBeWasmGdAdtSlowOkP(
                (bmap.get(nth(1n, nth(2n, tta))) ?? null),
                (bmap.get(bj_nm) ?? null),
                bj_nm,
                tv,
                tb,
                ta_v,
                ct0,
                lo_w,
                hi_w,
                ok,
                err,
                bmap,
                uc
              )))) {
              return [lfx, lo_w, hi_w, ok, liveLv];
            } else {
              return null;
            }
          } else {
            return null;
          }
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

/** Copy `insts[0..end-1]` into a reversed list `acc`. */
export function xaBeWasmGdPrefixRev(insts: unknown, i: unknown, end: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return acc;
  } else {
    return xaBeWasmGdPrefixRev(insts, al_wrap((i + 1n)), end, cons(xaAirVInstAt(insts, i), acc));
  }
}

/** Keep any of the last 3 tag-tail instructions (`bv`, `av`, `cv`) whose SSA def has external uses, preserving backward dependency closure. */
export function xaBeWasmGdKeepTail(insts: unknown, ni: unknown, bv: unknown, av: unknown, cv: unknown, uc: unknown, acc: unknown): unknown {
  const kcv = al_bool(((() => {
    const c = (uc.get(cv) ?? null);
    if ((c === null)) {
      return 0n;
    } else {
      return c;
    }
  })() > 1n));
  const kav = (
    al_truthy(kcv)
      ? kcv
      : al_bool(((() => {
        const c = (uc.get(av) ?? null);
        if ((c === null)) {
          return 0n;
        } else {
          return c;
        }
      })() > 1n))
  );
  const kbv = (
    al_truthy(kav)
      ? kav
      : al_bool(((() => {
        const c = (uc.get(bv) ?? null);
        if ((c === null)) {
          return 0n;
        } else {
          return c;
        }
      })() > 1n))
  );
  const a0 = (al_truthy(kbv) ? cons(xaAirVInstAt(insts, al_wrap((ni - 3n))), acc) : acc);
  const a1 = (al_truthy(kav) ? cons(xaAirVInstAt(insts, al_wrap((ni - 2n))), a0) : a0);
  if (al_truthy(kcv)) {
    return cons(xaAirVInstAt(insts, al_wrap((ni - 1n))), a1);
  } else {
    return a1;
  }
}

/**
 * Match `k` consecutive `(l.store (type val) p (off) (var v_j))` starting at `insts[idx]` with offsets `off, off+8, ...`.
 * Returns `(cons vals-list t)` on match, else nil.
 */
// local
function xaBeWasmGdMatchVstores(insts: unknown, idx: unknown, k: unknown, p: unknown, off: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return reverse(acc);
  } else {
    const ins = xaAirVInstAt(insts, idx);
    const args = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.store") &&
      (xaListLen(args) === 4n) &&
      al_equal(xaAirVOpArg1(nth(0n, args)), "val") &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, args)), p) &&
      al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, args)), off) &&
      al_eq(xaAirVOpTag(nth(3n, args)), sym("var")))) {
      return xaBeWasmGdMatchVstores(insts, al_wrap((idx + 1n)), al_wrap((k - 1n)), p, al_wrap((off + 8n)), cons(nth(3n, args), acc));
    } else {
      return null;
    }
  }
}

/** Return runtime helper name for fixed-size plain vector allocation `k` (`1..8`). */
// local
function xaBeWasmGdVecRtName(k: unknown): unknown {
  if ((k === 1n)) {
    return "rt_alloc_vec1_wasm";
  } else if ((k === 2n)) {
    return "rt_alloc_vec2_wasm";
  } else if ((k === 3n)) {
    return "rt_alloc_vec3_wasm";
  } else if ((k === 4n)) {
    return "rt_alloc_vec4_wasm";
  } else if ((k === 5n)) {
    return "rt_alloc_vec5_wasm";
  } else if ((k === 6n)) {
    return "rt_alloc_vec6_wasm";
  } else if ((k === 7n)) {
    return "rt_alloc_vec7_wasm";
  } else {
    return "rt_alloc_vec8_wasm";
  }
}

/** Outline inline `cons` and 1..8-slot `vec` allocations in `insts[i..n-1]` into `rt_b_cons` / `rt_alloc_vec{1..8}_wasm`. */
// local
function xaBeWasmGdAllocInsts(insts: unknown, i: unknown, n: unknown, uc: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const i0 = xaAirVInstAt(insts, i);
    const op0 = al_str(xaAirInstOp(i0));
    const p = (al_equal(op0, "l.alloc") ? xaBeWasmGdDst(i0) : null);
    const a0 = ((p === null) ? null : xaAirInstArgs(i0));
    const sz = (
      ((xaListLen(a0) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, a0)), sym("imm-i")) &&
        al_eq(xaAirVOpTag(nth(1n, a0)), sym("imm-i")))
        ? xaAirVOpArg1(nth(0n, a0))
        : -1n
    );
    const hdr = ((sz >= 0n) ? xaAirVOpArg1(nth(1n, a0)) : -1n);
    if (((sz === 24n) &&
      (hdr === 6152n) &&
      (al_wrap((i + 4n)) <= n) &&
      al_equal((uc.get(p) ?? null), 3n))) {
      const vs = xaBeWasmGdMatchVstores(insts, al_wrap((i + 1n)), 2n, p, 8n, null);
      const it = xaAirVInstAt(insts, al_wrap((i + 3n)));
      const ta = xaAirInstArgs(it);
      if (((!(vs === null)) &&
        al_equal(al_str(xaAirInstOp(it)), "l.tag") &&
        (xaListLen(ta) === 2n) &&
        al_equal(xaAirVOpArg1(nth(0n, ta)), p) &&
        al_equal(xaAirVOpArg1(nth(1n, ta)), 1n))) {
        return xaBeWasmGdAllocInsts(insts, al_wrap((i + 4n)), n, uc, cons(
          xaAirMkInst(
            xaAirInstDsts(it),
            "call.rt",
            cons([sym("imm-sym"), "rt_b_cons"], vs),
            xaAirInstFacts(it),
            xaAirInstSrc(it),
            xaAirInstAttrs(it)
          ),
          acc
        ));
      } else {
        return xaBeWasmGdAllocInsts(insts, al_wrap((i + 1n)), n, uc, cons(i0, acc));
      }
    } else if (((sz >= 24n) && (sz <= 80n) && ((sz & 7n) === 0n) && (hdr === (al_wrap((sz << 8n)) | 104n)))) {
      const k = (al_wrap((sz - 16n)) >> 3n);
      const end = al_wrap((i + al_wrap((k + 3n))));
      if (((end <= n) && al_equal((uc.get(p) ?? null), al_wrap((k + 2n))))) {
        const i1 = xaAirVInstAt(insts, al_wrap((i + 1n)));
        const a1 = xaAirInstArgs(i1);
        const vs = (
          (al_equal(al_str(xaAirInstOp(i1)), "l.store") &&
            (xaListLen(a1) === 4n) &&
            al_equal(xaAirVOpArg1(nth(0n, a1)), "i64") &&
            al_equal(xaAirVOpArg1(nth(1n, a1)), p) &&
            al_equal(xaAirVOpArg1(nth(2n, a1)), 8n) &&
            al_eq(xaAirVOpTag(nth(3n, a1)), sym("imm-i")) &&
            al_equal(xaAirVOpArg1(nth(3n, a1)), k))
            ? xaBeWasmGdMatchVstores(insts, al_wrap((i + 2n)), k, p, 16n, null)
            : null
        );
        const it = xaAirVInstAt(insts, al_wrap((end - 1n)));
        const ta = xaAirInstArgs(it);
        if (((!(vs === null)) &&
          al_equal(al_str(xaAirInstOp(it)), "l.tag") &&
          (xaListLen(ta) === 2n) &&
          al_equal(xaAirVOpArg1(nth(0n, ta)), p) &&
          al_equal(xaAirVOpArg1(nth(1n, ta)), 5n))) {
          return xaBeWasmGdAllocInsts(insts, end, n, uc, cons(
            xaAirMkInst(
              xaAirInstDsts(it),
              "call.rt",
              cons([sym("imm-sym"), xaBeWasmGdVecRtName(k)], vs),
              xaAirInstFacts(it),
              xaAirInstSrc(it),
              xaAirInstAttrs(it)
            ),
            acc
          ));
        } else {
          return xaBeWasmGdAllocInsts(insts, al_wrap((i + 1n)), n, uc, cons(i0, acc));
        }
      } else {
        return xaBeWasmGdAllocInsts(insts, al_wrap((i + 1n)), n, uc, cons(i0, acc));
      }
    } else {
      return xaBeWasmGdAllocInsts(insts, al_wrap((i + 1n)), n, uc, cons(i0, acc));
    }
  }
}

/** First `<pfx><n>` (n >= nid) that no valtbl entry or SSA use already names (user params keep source names), as `(name . n+1)`. */
export function xaBeWasmGdFresh(pfx: unknown, vt: unknown, uc: unknown, nid: unknown): unknown {
  const nm = (pfx + al_str(nid));
  if (((!((vt.get(nm) ?? null) === null)) || (!((uc.get(nm) ?? null) === null)))) {
    return xaBeWasmGdFresh(pfx, vt, uc, al_wrap((nid + 1n)));
  } else {
    return cons(nm, al_wrap((nid + 1n)));
  }
}

/** Outline struct, ADT, scalar tag guards, and inline cons/vec1..8 allocations across `blks[bi..nb-1]`. */
// local
function xaBeWasmGdOutlineBlks(blks: unknown, bi: unknown, nb: unknown, bmap: unknown, uc: unknown, dm: unknown, vt: unknown, nid: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return [xaAirListToVec(reverse(acc)), vt, nid];
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    const insts0 = xaAirBlkInsts(b);
    const insts = xaBeWasmGdAllocInsts(insts0, 0n, xaAirVNinsts(insts0), uc, null);
    const ni = xaAirVNinsts(insts);
    const tm = xaAirBlkTerm(b);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const ta = ((tm === null) ? null : xaAirTermArgs(tm));
    const tsrc = ((tm === null) ? null : xaAirTermSrc(tm));
    const tt = (
      (al_equal(top, "br") &&
        (xaListLen(ta) === 3n) &&
        (nth(2n, nth(1n, ta)) === null) &&
        (nth(2n, nth(2n, ta)) === null))
        ? xaBeWasmGdTagTail(insts, ni)
        : null
    );
    if ((al_equal(top, "br") && (xaListLen(ta) === 3n) && al_equal(nth(1n, ta), nth(2n, ta)))) {
      return xaBeWasmGdOutlineBlks(blks, al_wrap((bi + 1n)), nb, bmap, uc, dm, vt, nid, cons(
        xaAirMkBlk(
          xaAirBlkId(b),
          bn,
          xaAirBlkParams(b),
          insts,
          xaAirMkTerm("jump", [nth(1n, ta)], tsrc, xaAirTermAttrs(tm)),
          xaAirBlkAttrs(b)
        ),
        acc
      ));
    } else if (((!(tt === null)) &&
      al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, ta)), nth(3n, tt)))) {
      const v = nth(0n, tt);
      const bv = nth(1n, tt);
      const av = nth(2n, tt);
      const cv = nth(3n, tt);
      const k = nth(4n, tt);
      const ok = nth(1n, nth(1n, ta));
      const err = nth(1n, nth(2n, ta));
      const eb = (bmap.get(err) ?? null);
      const estr = xaBeWasmGdErrStr(eb);
      const rtypeP = ((!(estr === null)) ? xaBeWasmGdIsRtypeErrP(estr, dm) : null);
      const subLen = (
        ((k === 5n) && al_truthy(rtypeP))
          ? xaBeWasmGdMatchSub104((bmap.get(ok) ?? null), v, err, bmap, uc)
          : null
      );
      const stM = ((subLen === null) ? null : xaBeWasmGdMatchStruct((bmap.get(subLen) ?? null), v, err, bmap, uc));
      const adtM = (
        ((subLen === null) || (!(stM === null)))
          ? null
          : xaBeWasmGdMatchAdt((bmap.get(subLen) ?? null), v, err, bmap, uc)
      );
      const etrap = (
        ((!(eb === null)) &&
          (xaAirBlkParams(eb) === null) &&
          (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(eb), "handler")))) &&
          (xaAirVNinsts(xaAirBlkInsts(eb)) === 0n) &&
          (!(xaAirBlkTerm(eb) === null)) &&
          al_equal(al_str(xaAirTermOp(xaAirBlkTerm(eb))), "trap"))
          ? xaAirTermArgs(xaAirBlkTerm(eb))
          : null
      );
      const ekind = (pairp(etrap) ? al_str(xaAirVOpArg1(head(etrap))) : "");
      if ((!(stM === null))) {
        const fr = xaBeWasmGdFresh("__wgd_", vt, uc, nid);
        const svar = head(fr);
        const p0 = xaBeWasmGdKeepTail(insts, ni, bv, av, cv, uc, xaBeWasmGdPrefixRev(insts, 0n, al_wrap((ni - 3n)), null));
        const p1 = cons(
          xaAirMkInst(
            null,
            "call.rt",
            [
              [sym("imm-sym"), "rt_wasm_chk_struct"],
              [sym("var"), v],
              [sym("imm-i"), nth(0n, stM)],
              [sym("var"), svar]
            ],
            null,
            tsrc,
            null
          ),
          cons(
            xaAirMkInst([[svar, "val"]], "h.const", [[sym("imm-sym"), nth(1n, stM)]], null, tsrc, null),
            p0
          )
        );
        return xaBeWasmGdOutlineBlks(blks, al_wrap((bi + 1n)), nb, bmap, uc, dm, mapPut(vt, svar, [svar, "val", null]), tail(fr), cons(
          xaAirMkBlk(
            xaAirBlkId(b),
            bn,
            xaAirBlkParams(b),
            xaAirListToVec(reverse(p1)),
            xaAirMkTerm("jump", [[sym("blk-ref"), nth(2n, stM), null]], tsrc, null),
            xaAirBlkAttrs(b)
          ),
          acc
        ));
      } else if ((!(adtM === null))) {
        const lfx0 = nth(0n, adtM);
        const liveLv = nth(4n, adtM);
        const fr = ((lfx0 === null) ? xaBeWasmGdFresh("__wgd_", vt, uc, nid) : cons(lfx0, nid));
        const dvar = head(fr);
        const vt1 = ((lfx0 === null) ? mapPut(vt, dvar, [dvar, "i64", null]) : vt);
        const nid1 = tail(fr);
        const p0 = xaBeWasmGdKeepTail(insts, ni, bv, av, cv, uc, xaBeWasmGdPrefixRev(insts, 0n, al_wrap((ni - 3n)), null));
        const p1 = cons(
          xaAirMkInst(
            [[dvar, "i64"]],
            "call.rt",
            [
              [sym("imm-sym"), "rt_wasm_chk_adt"],
              [sym("var"), v],
              [sym("imm-i"), nth(1n, adtM)],
              [sym("imm-i"), nth(2n, adtM)]
            ],
            null,
            tsrc,
            null
          ),
          p0
        );
        const p2 = (
          (liveLv === null)
            ? p1
            : cons(
              xaAirMkInst(
                [[liveLv, "i64"]],
                "l.load",
                [[sym("imm-type"), "i64"], [sym("var"), v], [sym("imm-i"), 3n]],
                null,
                tsrc,
                null
              ),
              p1
            )
        );
        return xaBeWasmGdOutlineBlks(blks, al_wrap((bi + 1n)), nb, bmap, uc, dm, vt1, nid1, cons(
          xaAirMkBlk(
            xaAirBlkId(b),
            bn,
            xaAirBlkParams(b),
            xaAirListToVec(reverse(p2)),
            xaAirMkTerm("jump", [[sym("blk-ref"), nth(3n, adtM), null]], tsrc, null),
            xaAirBlkAttrs(b)
          ),
          acc
        ));
      } else if ((((k === 2n) && al_equal(ekind, "type") && (xaListLen(etrap) === 1n)) ||
        ((k === 1n) && al_equal(ekind, "pair") && (xaListLen(etrap) === 1n)) ||
        ((k === 0n) && al_equal(ekind, "int") && (xaListLen(etrap) === 1n)) ||
        ((k === 0n) &&
          al_equal(ekind, "i64") &&
          (xaListLen(etrap) === 2n) &&
          al_eq(xaAirVOpTag(nth(1n, etrap)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, etrap)), v)))) {
        const rnm = ((k === 2n) ? "rt_wasm_chk_tag2" : ((k === 1n) ? "rt_wasm_chk_pair" : (al_equal(ekind, "i64") ? "rt_wasm_chk_i64" : "rt_wasm_chk_int")));
        const p0 = xaBeWasmGdKeepTail(insts, ni, bv, av, cv, uc, xaBeWasmGdPrefixRev(insts, 0n, al_wrap((ni - 3n)), null));
        const p1 = cons(xaAirMkInst(null, "call.rt", [[sym("imm-sym"), rnm], [sym("var"), v]], null, tsrc, null), p0);
        return xaBeWasmGdOutlineBlks(blks, al_wrap((bi + 1n)), nb, bmap, uc, dm, vt, nid, cons(
          xaAirMkBlk(
            xaAirBlkId(b),
            bn,
            xaAirBlkParams(b),
            xaAirListToVec(reverse(p1)),
            xaAirMkTerm("jump", [[sym("blk-ref"), ok, null]], tsrc, null),
            xaAirBlkAttrs(b)
          ),
          acc
        ));
      } else if (((k === 5n) &&
        al_equal(ekind, "type") &&
        (xaListLen(etrap) === 1n) &&
        (!(xaBeWasmGdMatchChkSub((bmap.get(ok) ?? null), v, err, uc) === null)))) {
        const sm = xaBeWasmGdMatchChkSub((bmap.get(ok) ?? null), v, err, uc);
        const p0 = xaBeWasmGdKeepTail(insts, ni, bv, av, cv, uc, xaBeWasmGdPrefixRev(insts, 0n, al_wrap((ni - 3n)), null));
        const p1 = cons(
          xaAirMkInst(
            null,
            "call.rt",
            [[sym("imm-sym"), "rt_wasm_chk_sub"], [sym("var"), v], [sym("imm-i"), head(sm)]],
            null,
            tsrc,
            null
          ),
          p0
        );
        return xaBeWasmGdOutlineBlks(blks, al_wrap((bi + 1n)), nb, bmap, uc, dm, vt, nid, cons(
          xaAirMkBlk(
            xaAirBlkId(b),
            bn,
            xaAirBlkParams(b),
            xaAirListToVec(reverse(p1)),
            xaAirMkTerm("jump", [[sym("blk-ref"), tail(sm), null]], tsrc, null),
            xaAirBlkAttrs(b)
          ),
          acc
        ));
      } else if (((!(estr === null)) && (!(k === 5n)))) {
        const fr = xaBeWasmGdFresh("__wgd_", vt, uc, nid);
        const mvar = head(fr);
        const p0 = xaBeWasmGdKeepTail(insts, ni, bv, av, cv, uc, xaBeWasmGdPrefixRev(insts, 0n, al_wrap((ni - 3n)), null));
        const p1 = cons(
          xaAirMkInst(
            null,
            "call.rt",
            [[sym("imm-sym"), "rt_wasm_chk_tag_msg"], [sym("var"), v], [sym("imm-i"), k], [sym("var"), mvar]],
            null,
            tsrc,
            null
          ),
          cons(xaAirMkInst([[mvar, "val"]], "h.const", [[sym("imm-data"), estr]], null, tsrc, null), p0)
        );
        return xaBeWasmGdOutlineBlks(blks, al_wrap((bi + 1n)), nb, bmap, uc, dm, mapPut(vt, mvar, [mvar, "val", null]), tail(fr), cons(
          xaAirMkBlk(
            xaAirBlkId(b),
            bn,
            xaAirBlkParams(b),
            xaAirListToVec(reverse(p1)),
            xaAirMkTerm("jump", [[sym("blk-ref"), ok, null]], tsrc, null),
            xaAirBlkAttrs(b)
          ),
          acc
        ));
      } else {
        return xaBeWasmGdOutlineBlks(blks, al_wrap((bi + 1n)), nb, bmap, uc, dm, vt, nid, cons(xaAirMkBlk(xaAirBlkId(b), bn, xaAirBlkParams(b), insts, tm, xaAirBlkAttrs(b)), acc));
      }
    } else {
      const mg = xaBeWasmGdMatchMapRaw(insts, ni, tm, bmap, uc, blks, nb);
      if ((!(mg === null))) {
        const p0 = xaBeWasmGdPrefixRev(insts, 0n, al_wrap((ni - 3n)), null);
        const p1 = cons(nth(0n, mg), p0);
        return xaBeWasmGdOutlineBlks(blks, al_wrap((bi + 1n)), nb, bmap, uc, dm, vt, nid, cons(
          xaAirMkBlk(
            xaAirBlkId(b),
            bn,
            xaAirBlkParams(b),
            xaAirListToVec(reverse(p1)),
            xaAirMkTerm("jump", [[sym("blk-ref"), nth(1n, mg), [[sym("var"), nth(2n, mg)]]]], tsrc, null),
            xaAirBlkAttrs(b)
          ),
          acc
        ));
      } else {
        return xaBeWasmGdOutlineBlks(blks, al_wrap((bi + 1n)), nb, bmap, uc, dm, vt, nid, cons(xaAirMkBlk(xaAirBlkId(b), bn, xaAirBlkParams(b), insts, tm, xaAirBlkAttrs(b)), acc));
      }
    }
  }
}

/** Match `tag == 5` subtype guard `b_sub` (`[h.refine v] + l.load -5 + l.and 248 + l.eq sub -> br ok err`); return `(cons sub ok)` or nil. */
// local
function xaBeWasmGdMatchChkSub(b_sub: unknown, v: unknown, err: unknown, uc: unknown): unknown {
  const ni = (
    ((b_sub === null) ||
      pairp(xaAirBlkParams(b_sub)) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b_sub), "handler")))
      ? -1n
      : xaAirVNinsts(xaAirBlkInsts(b_sub))
  );
  if (((!(ni === 3n)) && (!(ni === 4n)))) {
    return null;
  } else {
    const is = xaAirBlkInsts(b_sub);
    const tm = xaAirBlkTerm(b_sub);
    const o = al_wrap((ni - 3n));
    const rf = ((ni === 4n) ? xaAirVInstAt(is, 0n) : null);
    const rfd = ((rf === null) ? v : xaBeWasmGdDst(rf));
    const rfOk = (
      (rf === null)
        ? true
        : (
          al_truthy(rfd)
            ? (
              al_equal((uc.get(rfd) ?? null), 1n) &&
              (
                al_equal(al_str(xaAirInstOp(rf)), "h.refine") &&
                (
                  pairp(xaAirInstArgs(rf)) &&
                  (
                    al_eq(xaAirVOpTag(head(xaAirInstArgs(rf))), sym("var")) &&
                    al_equal(xaAirVOpArg1(head(xaAirInstArgs(rf))), v)
                  )
                )
              )
            )
            : null
        )
    );
    const i0 = xaAirVInstAt(is, o);
    const i1 = xaAirVInstAt(is, al_wrap((o + 1n)));
    const i2 = xaAirVInstAt(is, al_wrap((o + 2n)));
    const hv = xaBeWasmGdDst(i0);
    const sv = xaBeWasmGdDst(i1);
    const c1 = xaBeWasmGdDst(i2);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "br")) ? xaAirTermArgs(tm) : null);
    if ((al_truthy(rfOk) &&
      al_truthy(hv) &&
      al_truthy(sv) &&
      al_truthy(c1) &&
      al_equal((uc.get(hv) ?? null), 1n) &&
      al_equal((uc.get(sv) ?? null), 1n) &&
      al_equal((uc.get(c1) ?? null), 1n) &&
      al_equal(al_str(xaAirInstOp(i0)), "l.load") &&
      (xaListLen(a0) === 3n) &&
      al_equal(xaAirVOpArg1(nth(0n, a0)), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a0)), rfd) &&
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
      (xaListLen(ta) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, ta)), c1) &&
      (nth(2n, nth(1n, ta)) === null) &&
      al_equal(nth(1n, nth(2n, ta)), err) &&
      (nth(2n, nth(2n, ta)) === null))) {
      return cons(xaAirVOpArg1(nth(1n, a2)), nth(1n, nth(1n, ta)));
    } else {
      return null;
    }
  }
}

/** Encode `(tag, payload)` as length-prefixed `<tag>:<byte-len>:<payload>;` so distinct operand tuples never collide. */
// local
function xaBeWasmGdLpField(tag: unknown, payload: unknown): unknown {
  const s = al_str(payload);
  return (tag + (":" + (al_str(al_len(s)) + (":" + (s + ";")))));
}

/** Return injective length-prefixed key for a non-float `h.const` operand, or nil if unsupported. */
// local
function xaBeWasmGdConstOpKey(op: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("imm-i"))) {
    return xaBeWasmGdLpField("i", xaAirVOpArg1(op));
  } else if (al_eq(tg, sym("imm-data"))) {
    return xaBeWasmGdLpField("d", xaAirVOpArg1(op));
  } else if (al_eq(tg, sym("imm-sym"))) {
    return xaBeWasmGdLpField("s", xaAirVOpArg1(op));
  } else if (al_eq(tg, sym("imm-nil"))) {
    return "nil:0:;";
  } else if (al_eq(tg, sym("imm-t"))) {
    return "t:0:;";
  } else {
    return null;
  }
}

/** Collect `h.const` keys across `insts[i..end-1]` into map `cm`; return `cm` or nil if any inst is non-const. */
// local
function xaBeWasmGdCollectHconsts(insts: unknown, i: unknown, end: unknown, cm: unknown): unknown {
  if ((i >= end)) {
    return cm;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const dn = xaBeWasmGdDst(ins);
    const a = xaAirInstArgs(ins);
    const k = (
      (al_truthy(dn) && al_equal(al_str(xaAirInstOp(ins)), "h.const") && (xaListLen(a) === 1n))
        ? xaBeWasmGdConstOpKey(head(a))
        : null
    );
    if ((k === null)) {
      return null;
    } else {
      return xaBeWasmGdCollectHconsts(insts, al_wrap((i + 1n)), end, mapPut(cm, dn, k));
    }
  }
}

/** Concatenate length-prefixed const-map keys for every `(var d)` operand in `ops`, or return nil if any operand is non-const. */
// local
function xaBeWasmGdJoinConstArgs(ops: unknown, cm: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    const k = (al_eq(xaAirVOpTag(op), sym("var")) ? (cm.get(xaAirVOpArg1(op)) ?? null) : null);
    if ((k === null)) {
      return null;
    } else {
      return xaBeWasmGdJoinConstArgs(tail(ops), cm, (acc + k));
    }
  }
}

/** Return injective canonical key for a 0-param pure-constant `(ret (var rv))` block (direct const or `rt_b_cons`/`rt_alloc_vec*`), else nil. */
// local
function xaBeWasmGdConstRetKey(b: unknown): unknown {
  const tm = xaAirBlkTerm(b);
  const is = xaAirBlkInsts(b);
  const ni = xaAirVNinsts(is);
  const ta = (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "ret")) ? xaAirTermArgs(tm) : null);
  const rv = (
    ((xaListLen(ta) === 1n) && al_eq(xaAirVOpTag(head(ta)), sym("var")))
      ? xaAirVOpArg1(head(ta))
      : null
  );
  if (((rv === null) || (ni <= 0n) || (ni > 9n))) {
    return null;
  } else if ((ni === 1n)) {
    const cm = xaBeWasmGdCollectHconsts(is, 0n, 1n, new Map());
    if (((!(cm === null)) && (!((cm.get(rv) ?? null) === null)))) {
      return ("cret:" + (cm.get(rv) ?? null));
    } else {
      return null;
    }
  } else {
    const cm = xaBeWasmGdCollectHconsts(is, 0n, al_wrap((ni - 1n)), new Map());
    const last = ((cm === null) ? null : xaAirVInstAt(is, al_wrap((ni - 1n))));
    const la = ((last === null) ? null : xaAirInstArgs(last));
    const rnm = (
      ((!(last === null)) &&
        al_equal(xaBeWasmGdDst(last), rv) &&
        al_equal(al_str(xaAirInstOp(last)), "call.rt") &&
        pairp(la) &&
        al_eq(xaAirVOpTag(head(la)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(la)))
        : null
    );
    if (((rnm === null) ||
      ((!(al_equal(rnm, "rt_b_cons"))) && (!(al_truthy(stringEqAt(rnm, 0n, "rt_alloc_vec"))))))) {
      return null;
    } else {
      const ak = xaBeWasmGdJoinConstArgs(tail(la), cm, "");
      if ((ak === null)) {
        return null;
      } else {
        return (xaBeWasmGdLpField("calret", rnm) + ak);
      }
    }
  }
}

/**
 * Return canonical signature key for a 0-param cold trap or pure-constant return block `b`, or nil if not deduplicable.
 * Skips constant-return merging when `dbg-p` (`-g`) is enabled so DWARF line attribution is never shifted.
 */
// local
function xaBeWasmGdTrapKey(b: unknown, dbgP: unknown): unknown {
  if ((pairp(xaAirBlkParams(b)) || al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "handler")))) {
    return null;
  } else {
    const es = xaBeWasmGdErrStr(b);
    if ((!(es === null))) {
      return xaBeWasmGdLpField("ustr", es);
    } else {
      const tm = xaAirBlkTerm(b);
      if (((xaAirVNinsts(xaAirBlkInsts(b)) === 0n) &&
        (!(tm === null)) &&
        al_equal(al_str(xaAirTermOp(tm)), "trap") &&
        (xaListLen(xaAirTermArgs(tm)) === 1n))) {
        return xaBeWasmGdLpField("trap", xaAirVOpArg1(head(xaAirTermArgs(tm))));
      } else if (al_truthy(dbgP)) {
        return null;
      } else {
        return xaBeWasmGdConstRetKey(b);
      }
    }
  }
}

/** Build redirect map `redir` scanning from `bi` down to 0 so the canonical trap block is always the highest-index copy. */
// local
function xaBeWasmGdTrapRedir(blks: unknown, bi: unknown, entry: unknown, dbgP: unknown, seen: unknown, redir: unknown): unknown {
  if ((bi < 0n)) {
    return redir;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const bn = xaAirBlkName(b);
    const k = (al_equal(bn, entry) ? null : xaBeWasmGdTrapKey(b, dbgP));
    if ((k === null)) {
      return xaBeWasmGdTrapRedir(blks, al_wrap((bi - 1n)), entry, dbgP, seen, redir);
    } else {
      const c = (seen.get(k) ?? null);
      if ((c === null)) {
        return xaBeWasmGdTrapRedir(blks, al_wrap((bi - 1n)), entry, dbgP, mapPut(seen, k, bn), redir);
      } else {
        return xaBeWasmGdTrapRedir(blks, al_wrap((bi - 1n)), entry, dbgP, seen, mapPut(redir, bn, c));
      }
    }
  }
}

/** Rewrite `(blk-ref tgt args)` targets in operand list `ops` using redirect map `redir`. */
// local
function xaBeWasmGdRewOps(ops: unknown, redir: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const x = head(ops);
    return xaBeWasmGdRewOps(tail(ops), redir, cons(
      (
        (pairp(x) && al_eq(head(x), sym("blk-ref")))
          ? (() => {
            const r = (redir.get(nth(1n, x)) ?? null);
            if ((r === null)) {
              return x;
            } else {
              return [sym("blk-ref"), r, nth(2n, x)];
            }
          })()
          : x
      ),
      acc
    ));
  }
}

/** Apply trap-block redirect map `redir` to terminators of `blks[bi..nb-1]`. */
// local
function xaBeWasmGdApplyRedir(blks: unknown, bi: unknown, nb: unknown, redir: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const tm = xaAirBlkTerm(b);
    return xaBeWasmGdApplyRedir(blks, al_wrap((bi + 1n)), nb, redir, cons(
      (
        (tm === null)
          ? b
          : xaAirMkBlk(
            xaAirBlkId(b),
            xaAirBlkName(b),
            xaAirBlkParams(b),
            xaAirBlkInsts(b),
            xaAirMkTerm(
              xaAirTermOp(tm),
              xaBeWasmGdRewOps(xaAirTermArgs(tm), redir, null),
              xaAirTermSrc(tm),
              xaAirTermAttrs(tm)
            ),
            xaAirBlkAttrs(b)
          )
      ),
      acc
    ));
  }
}

/** Count incoming terminator edges across `blks[i..nb-1]` targeting block name `tgt` (capped at 2). */
// local
function xaBeWasmGdPredOfOps(args: unknown, tgt: unknown, c: bigint): unknown {
  if (((!pairp(args)) || (c >= 2n))) {
    return c;
  } else if ((pairp(head(args)) &&
    al_eq(head(head(args)), sym("blk-ref")) &&
    al_equal(nth(1n, head(args)), tgt))) {
    return xaBeWasmGdPredOfOps(tail(args), tgt, al_wrap((c + 1n)));
  } else if ((pairp(head(args)) &&
    al_eq(head(head(args)), sym("sw-arm")) &&
    pairp(nth(2n, head(args))) &&
    al_equal(nth(1n, nth(2n, head(args))), tgt))) {
    return xaBeWasmGdPredOfOps(tail(args), tgt, al_wrap((c + 1n)));
  } else {
    return xaBeWasmGdPredOfOps(tail(args), tgt, c);
  }
}

/** Count incoming edges to block name `tgt` across `blks[i..nb-1]` (capped at 2). */
// local
function xaBeWasmGdPredOf(blks: unknown, i: bigint, nb: bigint, tgt: unknown, c: bigint): unknown {
  if (((i >= nb) || (c >= 2n))) {
    return c;
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks, i));
    const c1 = ((tm === null) ? c : xaBeWasmGdPredOfOps(xaAirTermArgs(tm), tgt, c));
    return xaBeWasmGdPredOf(blks, al_wrap((i + 1n)), nb, tgt, c1);
  }
}

/**
 * Collapse empty-root diamond around `rt_b_map_get_raw` / `rt_b_map_has_raw` (which already return `nil` on empty root),
 * strictly requiring both arms to have a single incoming edge so hoisting never creates duplicate SSA defs.
 * Returns `(list call-inst join-blk res-var)` or nil.
 */
// local
function xaBeWasmGdMatchMapRaw(insts: unknown, ni: unknown, tm: unknown, bmap: unknown, uc: unknown, blks: unknown, nb: unknown): unknown {
  if (((ni < 3n) || (tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const ta = xaAirTermArgs(tm);
    const i0 = xaAirVInstAt(insts, al_wrap((ni - 3n)));
    const i1 = xaAirVInstAt(insts, al_wrap((ni - 2n)));
    const i2 = xaAirVInstAt(insts, al_wrap((ni - 1n)));
    const r0 = xaBeWasmGdDst(i0);
    const r1 = xaBeWasmGdDst(i1);
    const r2 = xaBeWasmGdDst(i2);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    if ((al_truthy(r0) &&
      al_truthy(r1) &&
      al_truthy(r2) &&
      (xaListLen(ta) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, ta)), r2) &&
      (nth(2n, nth(1n, ta)) === null) &&
      (nth(2n, nth(2n, ta)) === null) &&
      al_equal((uc.get(r0) ?? null), 1n) &&
      al_equal((uc.get(r1) ?? null), 1n) &&
      al_equal((uc.get(r2) ?? null), 1n) &&
      al_equal(al_str(xaAirInstOp(i0)), "l.load") &&
      (xaListLen(a0) === 3n) &&
      al_equal(xaAirVOpArg1(nth(0n, a0)), "val") &&
      al_equal(xaAirVOpArg1(nth(2n, a0)), 11n) &&
      al_equal(al_str(xaAirInstOp(i1)), "l.val.bits") &&
      (xaListLen(a1) === 1n) &&
      al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a1)), r0) &&
      al_equal(al_str(xaAirInstOp(i2)), "l.eq") &&
      (xaListLen(a2) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a2)), r1) &&
      al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, a2)), 7n))) {
      const ebNm = nth(1n, nth(1n, ta));
      const sbNm = nth(1n, nth(2n, ta));
      const eb = (bmap.get(ebNm) ?? null);
      const sb = (bmap.get(sbNm) ?? null);
      if (((!(eb === null)) &&
        (!(sb === null)) &&
        (!(al_equal(ebNm, sbNm))) &&
        (xaBeWasmGdPredOf(blks, 0n, nb, ebNm, 0n) === 1n) &&
        (xaBeWasmGdPredOf(blks, 0n, nb, sbNm, 0n) === 1n) &&
        (xaAirBlkParams(eb) === null) &&
        (xaAirBlkParams(sb) === null) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(eb), "handler")))) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(sb), "handler")))) &&
        (xaAirVNinsts(xaAirBlkInsts(sb)) === 1n) &&
        (!(xaAirBlkTerm(eb) === null)) &&
        al_equal(al_str(xaAirTermOp(xaAirBlkTerm(eb))), "jump") &&
        (!(xaAirBlkTerm(sb) === null)) &&
        al_equal(al_str(xaAirTermOp(xaAirBlkTerm(sb))), "jump"))) {
        const ea = xaAirTermArgs(xaAirBlkTerm(eb));
        const sa = xaAirTermArgs(xaAirBlkTerm(sb));
        const ej = nth(1n, head(ea));
        const sj = nth(1n, head(sa));
        const eops = nth(2n, head(ea));
        const sops = nth(2n, head(sa));
        const sc = xaAirVInstAt(xaAirBlkInsts(sb), 0n);
        const scn = (al_equal(al_str(xaAirInstOp(sc)), "call.rt") ? xaAirVCalleeName(xaAirInstArgs(sc)) : null);
        const sdst = xaBeWasmGdDst(sc);
        const eni = xaAirVNinsts(xaAirBlkInsts(eb));
        const eNilP = (((eni === 0n) && (xaListLen(eops) === 1n) && al_eq(xaAirVOpTag(head(eops)), sym("imm-nil"))) ? true : (((eni === 1n) && (xaListLen(eops) === 1n) && al_eq(xaAirVOpTag(head(eops)), sym("var"))) ? (() => {
          const ei0 = xaAirVInstAt(xaAirBlkInsts(eb), 0n);
          return (
            al_equal(al_str(xaAirInstOp(ei0)), "h.const") &&
            (
              al_equal(xaBeWasmGdDst(ei0), xaAirVOpArg1(head(eops))) &&
              al_eq(xaAirVOpTag(head(xaAirInstArgs(ei0))), sym("imm-nil"))
            )
          );
        })() : null));
        if ((al_truthy(eNilP) &&
          al_equal(ej, sj) &&
          al_truthy(sdst) &&
          (al_equal(scn, "rt_b_map_get_raw") || al_equal(scn, "rt_b_map_has_raw")) &&
          (xaListLen(xaAirInstArgs(sc)) === 3n) &&
          al_equal(nth(1n, xaAirInstArgs(sc)), nth(1n, a0)) &&
          (xaListLen(sops) === 1n) &&
          al_eq(xaAirVOpTag(head(sops)), sym("var")) &&
          al_equal(xaAirVOpArg1(head(sops)), sdst))) {
          return [sc, sj, sdst];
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

/**
 * Rewrite a 1-block struct field getter (`chk_struct` + `l.load` + optional `chk_*` + `ret`) to a frameless
 * `tailcall.rt rt_wasm_sget_*`, eliminating `__wasm_pro_nat`, `__wasm_epi1`, and locals.
 */
// local
function xaBeWasmGdSgetBlks(fn: unknown, blks: unknown): unknown {
  if (((!(xaAirVNblks(blks) === 1n)) ||
    (!(xaListLen(xaAirFnParams(fn)) === 1n)) ||
    (!(xaListLen(xaAirFnRets(fn)) === 1n)) ||
    (!(al_equal(head(xaAirFnRets(fn)), "val"))))) {
    return blks;
  } else {
    const b = xaAirVBlkAt(blks, 0n);
    const insts = xaAirBlkInsts(b);
    const ni = xaAirVNinsts(insts);
    const tm = xaAirBlkTerm(b);
    if ((((!(ni === 3n)) && (!(ni === 4n))) ||
      (tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "ret"))) ||
      (!(xaListLen(xaAirTermArgs(tm)) === 1n)) ||
      (!(al_eq(xaAirVOpTag(head(xaAirTermArgs(tm))), sym("var")))))) {
      return blks;
    } else {
      const p0 = xaAirVParamName(head(xaAirFnParams(fn)));
      const rv = xaAirVOpArg1(head(xaAirTermArgs(tm)));
      const i0 = xaAirVInstAt(insts, 0n);
      const i1 = xaAirVInstAt(insts, 1n);
      const i2 = xaAirVInstAt(insts, 2n);
      const svar = xaBeWasmGdDst(i0);
      const a1 = xaAirInstArgs(i1);
      const a2 = xaAirInstArgs(i2);
      const fv = xaBeWasmGdDst(i2);
      const ok0 = (
        al_truthy(svar)
          ? (
            al_truthy(fv)
              ? (
                al_equal(fv, rv) &&
                (
                  al_equal(al_str(xaAirInstOp(i0)), "h.const") &&
                  (
                    al_equal(al_str(xaAirInstOp(i1)), "call.rt") &&
                    (
                      al_equal(xaAirVCalleeName(a1), "rt_wasm_chk_struct") &&
                      (
                        al_bool((xaListLen(a1) === 4n)) &&
                        (
                          al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
                          (
                            al_equal(xaAirVOpArg1(nth(1n, a1)), p0) &&
                            (
                              al_eq(xaAirVOpTag(nth(2n, a1)), sym("imm-i")) &&
                              (
                                al_eq(xaAirVOpTag(nth(3n, a1)), sym("var")) &&
                                (
                                  al_equal(xaAirVOpArg1(nth(3n, a1)), svar) &&
                                  (
                                    al_equal(al_str(xaAirInstOp(i2)), "l.load") &&
                                    (
                                      al_bool((xaListLen(a2) === 3n)) &&
                                      (
                                        al_equal(xaAirVOpArg1(nth(0n, a2)), "val") &&
                                        (
                                          al_eq(xaAirVOpTag(nth(1n, a2)), sym("var")) &&
                                          (al_equal(xaAirVOpArg1(nth(1n, a2)), p0) && al_eq(xaAirVOpTag(nth(2n, a2)), sym("imm-i")))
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
      if ((!al_truthy(ok0))) {
        return blks;
      } else {
        const baseArgs = [[sym("var"), p0], nth(2n, a1), [sym("var"), svar], nth(2n, a2)];
        const tcall = (
          (ni === 3n)
            ? cons([sym("imm-sym"), "rt_wasm_sget_any"], baseArgs)
            : (() => {
              const i3 = xaAirVInstAt(insts, 3n);
              const a3 = xaAirInstArgs(i3);
              const c3 = (al_equal(al_str(xaAirInstOp(i3)), "call.rt") ? xaAirVCalleeName(a3) : null);
              if ((al_equal(c3, "rt_wasm_chk_i64") &&
                (xaListLen(a3) === 2n) &&
                al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(1n, a3)), fv))) {
                return cons([sym("imm-sym"), "rt_wasm_sget_i64"], baseArgs);
              } else if ((al_equal(c3, "rt_wasm_chk_int") &&
                (xaListLen(a3) === 2n) &&
                al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(1n, a3)), fv))) {
                return cons([sym("imm-sym"), "rt_wasm_sget_int"], baseArgs);
              } else if ((al_equal(c3, "rt_wasm_chk_tag2") &&
                (xaListLen(a3) === 2n) &&
                al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(1n, a3)), fv))) {
                return cons([sym("imm-sym"), "rt_wasm_sget_tag2"], baseArgs);
              } else if ((al_equal(c3, "rt_wasm_chk_pair") &&
                (xaListLen(a3) === 2n) &&
                al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(1n, a3)), fv))) {
                return cons([sym("imm-sym"), "rt_wasm_sget_pair"], baseArgs);
              } else if ((al_equal(c3, "rt_wasm_chk_sub") &&
                (xaListLen(a3) === 3n) &&
                al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
                al_equal(xaAirVOpArg1(nth(1n, a3)), fv) &&
                al_eq(xaAirVOpTag(nth(2n, a3)), sym("imm-i")))) {
                return cons([sym("imm-sym"), "rt_wasm_sget_sub"], xaAppendFast(baseArgs, [nth(2n, a3)]));
              } else {
                return null;
              }
            })()
        );
        if ((tcall === null)) {
          return blks;
        } else {
          return xaAirListToVec(
            [
              xaAirMkBlk(
                xaAirBlkId(b),
                xaAirBlkName(b),
                xaAirBlkParams(b),
                xaAirListToVec([i0]),
                xaAirMkTerm("tailcall.rt", tcall, xaAirTermSrc(tm), null),
                xaAirBlkAttrs(b)
              )
            ]
          );
        }
      }
    }
  }
}

/** Run guard/alloc outlining, 2-arm ADT match outlining, cold-trap/const-ret dedup, and jump-chain merging on `fn`. */
// local
function xaBeWasmDietGuardsFn(fn: unknown, dm: unknown, dbgP: unknown): unknown {
  const blks0 = xaAirFnBlocks(fn);
  const nb0 = xaAirVNblks(blks0);
  if ((nb0 <= 0n)) {
    return fn;
  } else {
    const sc = xaBeWasmGdScanBlks(blks0, 0n, nb0, new Map(), new Map());
    const vt0 = (() => {
      const v = xaAirFnValtbl(fn);
      if ((v === null)) {
        return new Map();
      } else {
        return v;
      }
    })();
    const ol = xaBeWasmGdOutlineBlks(blks0, 0n, nb0, head(sc), tail(sc), dm, vt0, 0n, null);
    const blks1 = nth(0n, ol);
    const vt1 = nth(1n, ol);
    const entry = xaAirBlkName(xaAirVBlkAt(blks1, 0n));
    const redir = xaBeWasmGdTrapRedir(blks1, al_wrap((nb0 - 1n)), entry, dbgP, new Map(), new Map());
    const blks2 = ((al_len(redir) === 0n) ? blks1 : xaBeWasmGdApplyRedir(blks1, 0n, nb0, redir, null));
    const st = xaBeWasmSfBlks(blks2, 0n, nb0, null, new Map(), new Map(), new Map(), new Map());
    const reach = xaBeWasmCfgReach([entry], new Map(), nth(3n, st));
    const rcfg = xaBeWasmBuildReachCfg(blks2, 0n, nb0, reach, nth(3n, st), new Map(), new Map(), new Map());
    const blks3 = xaBeWasmGdPruneMerge(
      blks2,
      0n,
      nb0,
      entry,
      reach,
      nth(2n, st),
      nth(0n, rcfg),
      new Map(),
      new Map(),
      null
    );
    const nb3 = xaAirVNblks(blks3);
    const sc3 = xaBeWasmGdScanBlks(blks3, 0n, nb3, new Map(), new Map());
    const in3 = xaBeWasmGdPredCounts(blks3, 0n, nb3, new Map());
    const m2r = xaBeWasmGdMatch2Blks(blks3, 0n, nb3, entry, head(sc3), tail(sc3), in3, vt1, 0n, null);
    const blks4 = nth(0n, m2r);
    const __th_1 = (
      (nth(2n, m2r) === 0n)
        ? blks4
        : (() => {
          const st4 = xaBeWasmSfBlks(blks4, 0n, nb3, null, new Map(), new Map(), new Map(), new Map());
          const r4 = xaBeWasmCfgReach([entry], new Map(), nth(3n, st4));
          const rc4 = xaBeWasmBuildReachCfg(blks4, 0n, nb3, r4, nth(3n, st4), new Map(), new Map(), new Map());
          return xaBeWasmGdPruneMerge(
            blks4,
            0n,
            nb3,
            entry,
            r4,
            nth(2n, st4),
            nth(0n, rc4),
            new Map(),
            new Map(),
            null
          );
        })()
    );
    const __th_2 = xaBeWasmGdSgetBlks(fn, __th_1);
    return xaAirOptRebuildFn(fn, __th_2);
  }
}

/** Map `xa-be-wasm-diet-guards-fn` over function list `fns`. */
// local
function xaBeWasmDietGuardsFns(fns: unknown, dm: unknown, dbgP: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmDietGuardsFns(tail(fns), dm, dbgP, cons(xaBeWasmDietGuardsFn(head(fns), dm, dbgP), acc));
  }
}

/** Apply compact Wasm32 guard/alloc outlining, cold-trap dedup, jump-chain merging, and immediate non-rooting. */
export function xaBeWasmDietGuardsMod(lmod: unknown, dm: unknown, dbgP: unknown): unknown {
  const fns1 = xaBeWasmDietGuardsFns(xaAirModFuncs(lmod), dm, dbgP, null);
  const eng = new Map();
  const if1 = xaBeWasmImmRetRound(fns1, new Map(), new Map(), eng);
  const if2 = xaBeWasmImmRetRound(fns1, if1, if1, eng);
  const fns2 = xaBeWasmStampImmFns(fns1, if2, eng, null);
  return xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), fns2, xaAirModAttrs(lmod));
}

/** Map Wasm section ID to its canonical Wasm spec order rank (0 for custom, -1 for unknown). */
// local
function xaBeWasmVSecRank(id: unknown): unknown {
  if ((id === 0n)) {
    return 0n;
  } else if (((id >= 1n) && (id <= 5n))) {
    return id;
  } else if ((id === 13n)) {
    return 6n;
  } else if (((id >= 6n) && (id <= 9n))) {
    return al_wrap((id + 1n));
  } else if ((id === 12n)) {
    return 11n;
  } else if ((id === 10n)) {
    return 12n;
  } else if ((id === 11n)) {
    return 13n;
  } else {
    return -1n;
  }
}

/** Read integer counter `k` from binary-verifier state map `st` (defaulting to 0). */
// local
function xaBeWasmVSget(st: unknown, k: unknown): unknown {
  const v = (st.get(k) ?? null);
  if ((v === null)) {
    return 0n;
  } else {
    return v;
  }
}

/** True when Wasm options map `wo` enables flag `k`. */
// local
function xaBeWasmVWo(wo: unknown, k: unknown): unknown {
  return (al_bool((!(wo === null))) && al_bool((!((wo.get(k) ?? null) === null))));
}

/** Decode an unsigned LEB128 integer (up to 5 bytes, <= 2^32-1) from byte vector `bv[pos..end)`; returns `(val . next-pos)` or error string. */
// local
function xaBeWasmVUleb(bv: unknown, pos: unknown, end: unknown, sh: unknown, acc: unknown): unknown {
  if ((pos >= end)) {
    return "truncated ULEB128";
  } else if ((sh > 28n)) {
    return "overlong ULEB128 (>5 bytes)";
  } else {
    const b = al_vec_ref(bv, pos);
    const lo = (b & 127n);
    const v = (acc | al_wrap((lo << (sh & 63n))));
    if (((sh === 28n) && (lo >= 16n))) {
      return "ULEB128 exceeds u32";
    } else if (((b & 128n) === 0n)) {
      return cons(v, al_wrap((pos + 1n)));
    } else {
      return xaBeWasmVUleb(bv, al_wrap((pos + 1n)), end, al_wrap((sh + 7n)), v);
    }
  }
}

/** Decode a signed LEB128 i32 immediate (up to 5 bytes, validating 5th-byte sign bits) from `bv[pos..end)`. */
// local
function xaBeWasmVSleb32(bv: unknown, pos: unknown, end: unknown, sh: unknown, acc: unknown): unknown {
  if ((pos >= end)) {
    return "truncated SLEB128";
  } else if ((sh > 28n)) {
    return "overlong SLEB128 (>5 bytes)";
  } else {
    const b = al_vec_ref(bv, pos);
    const lo = (b & 127n);
    const v = (acc | al_wrap((lo << (sh & 63n))));
    if (((sh === 28n) && (!((b & 128n) === 0n)))) {
      return "overlong SLEB128 (>5 bytes)";
    } else if (((sh === 28n) && (!(((b & 120n) === 0n) || ((b & 120n) === 120n))))) {
      return "SLEB128 5th byte has invalid sign extension bits";
    } else if (((b & 128n) === 0n)) {
      const ns = al_wrap((sh + 7n));
      const sv = ((sh === 28n) ? (() => {
        const u32 = (v & 4294967295n);
        if ((!((b & 8n) === 0n))) {
          return (u32 - 4294967296n);
        } else {
          return u32;
        }
      })() : (((ns < 32n) && (!((b & 64n) === 0n))) ? al_wrap((v - al_wrap((1n << (ns & 63n))))) : v));
      return cons(sv, al_wrap((pos + 1n)));
    } else {
      return xaBeWasmVSleb32(bv, al_wrap((pos + 1n)), end, al_wrap((sh + 7n)), v);
    }
  }
}

/** Skip a signed LEB128 i64 immediate (up to 10 bytes, validating 10th-byte sign bits) from `bv[pos..end)`; returns next offset or error string. */
// local
function xaBeWasmVSkipSleb64(bv: unknown, pos: unknown, end: unknown, k: unknown): unknown {
  if ((pos >= end)) {
    return "truncated SLEB64";
  } else if ((k >= 10n)) {
    return "overlong SLEB64 (>10 bytes)";
  } else {
    const b = al_vec_ref(bv, pos);
    if (((k === 9n) && (!((b & 128n) === 0n)))) {
      return "overlong SLEB64 (>10 bytes)";
    } else if (((k === 9n) && (!((b === 0n) || (b === 127n))))) {
      return "SLEB64 10th byte has invalid sign extension bits";
    } else if (((b & 128n) === 0n)) {
      return al_wrap((pos + 1n));
    } else {
      return xaBeWasmVSkipSleb64(bv, al_wrap((pos + 1n)), end, al_wrap((k + 1n)));
    }
  }
}

/** True when `vt` is a valid Wasm value type byte (i32/i64/f32/f64/v128/funcref/externref). */
// local
function xaBeWasmVValtypeP(vt: unknown): unknown {
  return (
    al_bool((vt === 127n)) ||
    (
      al_bool((vt === 126n)) ||
      (
        al_bool((vt === 125n)) ||
        (
          al_bool((vt === 124n)) ||
          (al_bool((vt === 123n)) || (al_bool((vt === 112n)) || al_bool((vt === 111n))))
        )
      )
    )
  );
}

/** True when `vt` is a valid Wasm value type allowed under options `wo` (rejecting `v128` under `--wasm-no-simd`). */
// local
function xaBeWasmVValtypeOkP(vt: unknown, wo: unknown): unknown {
  return (
    al_truthy(xaBeWasmVValtypeP(vt))
      ? (al_bool((!(vt === 123n))) || al_bool((!(al_truthy(xaBeWasmVWo(wo, "no-simd"))))))
      : null
  );
}

/** True when `rt` is a valid Wasm reference type byte (`funcref` 0x70 or `externref` 0x6F). */
// local
function xaBeWasmVReftypeP(rt: unknown): unknown {
  return (al_bool((rt === 112n)) || al_bool((rt === 111n)));
}

/** Skip `rem` value type bytes in `bv[pos..end)`, validating each against `wo`; returns next offset or error string. */
// local
function xaBeWasmVValtypes(bv: unknown, pos: unknown, end: unknown, rem: unknown, wo: unknown): unknown {
  if ((rem <= 0n)) {
    return pos;
  } else if ((pos >= end)) {
    return "truncated valtype vector";
  } else if ((!(al_truthy(xaBeWasmVValtypeOkP(al_vec_ref(bv, pos), wo))))) {
    return ("invalid or forbidden valtype byte " + al_str(al_vec_ref(bv, pos)));
  } else {
    return xaBeWasmVValtypes(bv, al_wrap((pos + 1n)), end, al_wrap((rem - 1n)), wo);
  }
}

/** Verify all `rem` function type entries in Wasm Type section (`id == 1`); returns nil or error string. */
// local
function xaBeWasmVTypes(bv: unknown, pos: unknown, end: unknown, rem: unknown, wo: unknown): unknown {
  if ((rem <= 0n)) {
    if ((pos === end)) {
      return null;
    } else {
      return "trailing bytes in Type section";
    }
  } else if ((pos >= end)) {
    return "truncated Type section entry";
  } else if ((!(al_vec_ref(bv, pos) === 96n))) {
    return ("invalid Type section form byte " + al_str(al_vec_ref(bv, pos)));
  } else {
    const pr = xaBeWasmVUleb(bv, al_wrap((pos + 1n)), end, 0n, 0n);
    if (stringp(pr)) {
      return ("Type params: " + pr);
    } else {
      const p1 = xaBeWasmVValtypes(bv, tail(pr), end, head(pr), wo);
      if (stringp(p1)) {
        return ("Type params: " + p1);
      } else {
        const rr = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
        if (stringp(rr)) {
          return ("Type results: " + rr);
        } else {
          const p2 = xaBeWasmVValtypes(bv, tail(rr), end, head(rr), wo);
          if (stringp(p2)) {
            return ("Type results: " + p2);
          } else {
            return xaBeWasmVTypes(bv, p2, end, al_wrap((rem - 1n)), wo);
          }
        }
      }
    }
  }
}

/** Skip `rem` local-declaration `(count, valtype)` entries inside a Wasm Code body; checks valtypes and u32 total cap. */
// local
function xaBeWasmVSkipLocals(bv: unknown, pos: unknown, end: unknown, rem: unknown, tot: unknown, wo: unknown): unknown {
  if ((rem <= 0n)) {
    return pos;
  } else {
    const cr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(cr)) {
      return cr;
    } else {
      const p1 = tail(cr);
      const ntot = (tot + head(cr));
      if ((ntot > 4294967295n)) {
        return "local count sum exceeds u32 in Code body";
      } else if ((p1 >= end)) {
        return "truncated local valtype in Code body";
      } else if ((!(al_truthy(xaBeWasmVValtypeOkP(al_vec_ref(bv, p1), wo))))) {
        return ("invalid or forbidden local valtype byte " + al_str(al_vec_ref(bv, p1)));
      } else {
        return xaBeWasmVSkipLocals(bv, al_wrap((p1 + 1n)), end, al_wrap((rem - 1n)), ntot, wo);
      }
    }
  }
}

/** Verify `rem` ULEB128 type indices inside the Wasm Function section against `ntypes` and exact section boundary. */
// local
function xaBeWasmVFuncSec(bv: unknown, pos: unknown, end: unknown, rem: unknown, ntypes: unknown): unknown {
  if ((rem <= 0n)) {
    if ((pos === end)) {
      return null;
    } else {
      return "trailing bytes in Function section";
    }
  } else {
    const tr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(tr)) {
      return ("Function section type index: " + tr);
    } else if ((head(tr) >= ntypes)) {
      return ("Function section type index " + (al_str(head(tr)) + (" out of bounds (ntypes=" + (al_str(ntypes) + ")"))));
    } else {
      return xaBeWasmVFuncSec(bv, tail(tr), end, al_wrap((rem - 1n)), ntypes);
    }
  }
}

/** Verify Wasm limits `(flag min [max])` at `bv[pos..end)` with upper bound `max-lim`; returns `(min . next-pos)` or error string. */
// local
function xaBeWasmVLimits(bv: unknown, pos: unknown, end: unknown, allowShared: unknown, maxLim: unknown): unknown {
  if ((pos >= end)) {
    return "truncated limits flag";
  } else {
    const fl = al_vec_ref(bv, pos);
    const hasMax = ((fl === 1n) ? true : (al_truthy(allowShared) ? al_bool((fl === 3n)) : null));
    const okFl = (
      (fl === 0n)
        ? true
        : ((fl === 1n) ? true : (al_truthy(allowShared) ? al_bool((fl === 3n)) : null))
    );
    if ((!al_truthy(okFl))) {
      return ("invalid limits flag " + al_str(fl));
    } else {
      const rmin = xaBeWasmVUleb(bv, al_wrap((pos + 1n)), end, 0n, 0n);
      if (stringp(rmin)) {
        return ("limits min: " + rmin);
      } else if ((head(rmin) > maxLim)) {
        return ("limits min exceeds " + al_str(maxLim));
      } else if ((!al_truthy(hasMax))) {
        return cons(head(rmin), tail(rmin));
      } else {
        const rmax = xaBeWasmVUleb(bv, tail(rmin), end, 0n, 0n);
        if (stringp(rmax)) {
          return ("limits max: " + rmax);
        } else if ((head(rmax) > maxLim)) {
          return ("limits max exceeds " + al_str(maxLim));
        } else if ((head(rmin) > head(rmax))) {
          return "limits min exceeds max";
        } else {
          return cons(head(rmin), tail(rmax));
        }
      }
    }
  }
}

/** Skip a UTF-8 length-prefixed name in `bv[pos..end)`; returns next offset or error string. */
// local
function xaBeWasmVSkipName(bv: unknown, pos: unknown, end: unknown): unknown {
  const lr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
  if (stringp(lr)) {
    return ("name: " + lr);
  } else {
    const p1 = al_wrap((tail(lr) + head(lr)));
    if ((p1 > end)) {
      return "name overruns section";
    } else {
      return p1;
    }
  }
}

/** Collect bytes `bv[pos..end)` into a forward byte list for injective export-name deduplication. */
// local
function xaBeWasmVSliceBs(bv: unknown, pos: unknown, end: unknown, acc: unknown): unknown {
  if ((pos >= end)) {
    return reverse(acc);
  } else {
    return xaBeWasmVSliceBs(bv, al_wrap((pos + 1n)), end, cons(al_vec_ref(bv, pos), acc));
  }
}

/** Verify a Custom section (`id == 0`) name framing and `--wasm-strip` `"name"` omission. */
// local
function xaBeWasmVCustom(bv: unknown, p0: unknown, p1: unknown, wo: unknown): unknown {
  const lr = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
  if (stringp(lr)) {
    return ("Custom section name: " + lr);
  } else {
    const nlen = head(lr);
    const ns = tail(lr);
    const ne = al_wrap((ns + nlen));
    if ((ne > p1)) {
      return "Custom section name overruns section";
    } else if ((al_truthy(xaBeWasmVWo(wo, "strip")) &&
      (nlen === 4n) &&
      (al_vec_ref(bv, ns) === 110n) &&
      (al_vec_ref(bv, al_wrap((ns + 1n))) === 97n) &&
      (al_vec_ref(bv, al_wrap((ns + 2n))) === 109n) &&
      (al_vec_ref(bv, al_wrap((ns + 3n))) === 101n))) {
      return "Custom \"name\" section emitted under --wasm-strip";
    } else {
      return null;
    }
  }
}

/** Parse `rem` Import section entries (`id == 2`), validating descriptors, type indices, and single-memory uniqueness. */
// local
function xaBeWasmVImports(bv: unknown, pos: unknown, end: unknown, rem: unknown, st: unknown, wo: unknown): unknown {
  if ((rem <= 0n)) {
    if ((pos === end)) {
      return st;
    } else {
      return "trailing bytes in Import section";
    }
  } else {
    const p1 = xaBeWasmVSkipName(bv, pos, end);
    if (stringp(p1)) {
      return ("import module " + p1);
    } else {
      const p2 = xaBeWasmVSkipName(bv, p1, end);
      if (stringp(p2)) {
        return ("import field " + p2);
      } else if ((p2 >= end)) {
        return "truncated import descriptor";
      } else {
        const kind = al_vec_ref(bv, p2);
        const p3 = al_wrap((p2 + 1n));
        const ntypes = xaBeWasmVSget(st, "ntypes");
        if ((kind === 0n)) {
          const tr = xaBeWasmVUleb(bv, p3, end, 0n, 0n);
          if (stringp(tr)) {
            return tr;
          } else if ((head(tr) >= ntypes)) {
            return "function import type index out of bounds";
          } else {
            return xaBeWasmVImports(bv, tail(tr), end, al_wrap((rem - 1n)), mapPut(st, "nimp-fn", al_wrap((xaBeWasmVSget(st, "nimp-fn") + 1n))), wo);
          }
        } else if ((kind === 1n)) {
          if ((p3 >= end)) {
            return "truncated table import";
          } else if ((!(al_truthy(xaBeWasmVReftypeP(al_vec_ref(bv, p3)))))) {
            return "invalid table import reftype";
          } else {
            const lr = xaBeWasmVLimits(bv, al_wrap((p3 + 1n)), end, null, 4294967295n);
            if (stringp(lr)) {
              return lr;
            } else {
              return xaBeWasmVImports(bv, tail(lr), end, al_wrap((rem - 1n)), mapPut(st, "nimp-tab", al_wrap((xaBeWasmVSget(st, "nimp-tab") + 1n))), wo);
            }
          }
        } else if ((kind === 2n)) {
          if ((xaBeWasmVSget(st, "nmem") > 0n)) {
            return "multiple linear memories declared/imported";
          } else {
            const lr = xaBeWasmVLimits(bv, p3, end, true, 65536n);
            if (stringp(lr)) {
              return lr;
            } else {
              return xaBeWasmVImports(bv, tail(lr), end, al_wrap((rem - 1n)), mapPut(mapPut(st, "nmem", 1n), "min-pages", head(lr)), wo);
            }
          }
        } else if ((kind === 3n)) {
          if ((al_wrap((p3 + 2n)) > end)) {
            return "truncated global import";
          } else if ((!(al_truthy(xaBeWasmVValtypeOkP(al_vec_ref(bv, p3), wo))))) {
            return "invalid or forbidden global import valtype";
          } else if (((!(al_vec_ref(bv, al_wrap((p3 + 1n))) === 0n)) &&
            (!(al_vec_ref(bv, al_wrap((p3 + 1n))) === 1n)))) {
            return "invalid global import mutability flag";
          } else {
            return xaBeWasmVImports(bv, al_wrap((p3 + 2n)), end, al_wrap((rem - 1n)), mapPut(st, "nimp-glob", al_wrap((xaBeWasmVSget(st, "nimp-glob") + 1n))), wo);
          }
        } else if ((kind === 4n)) {
          if (al_truthy(xaBeWasmVWo(wo, "no-eh"))) {
            return "tag import emitted under --wasm-no-eh";
          } else if ((p3 >= end)) {
            return "truncated tag import";
          } else if ((!(al_vec_ref(bv, p3) === 0n))) {
            return "invalid tag import attribute byte";
          } else {
            const tr = xaBeWasmVUleb(bv, al_wrap((p3 + 1n)), end, 0n, 0n);
            if (stringp(tr)) {
              return tr;
            } else if ((head(tr) >= ntypes)) {
              return "tag import type index out of bounds";
            } else {
              return xaBeWasmVImports(bv, tail(tr), end, al_wrap((rem - 1n)), mapPut(st, "ntag", al_wrap((xaBeWasmVSget(st, "ntag") + 1n))), wo);
            }
          }
        } else {
          return ("unknown import kind " + al_str(kind));
        }
      }
    }
  }
}

/** Verify `rem` Table section (`id == 4`) entries; returns nil or error string. */
// local
function xaBeWasmVTables(bv: unknown, pos: unknown, end: unknown, rem: unknown): unknown {
  if ((rem <= 0n)) {
    if ((pos === end)) {
      return null;
    } else {
      return "trailing bytes in Table section";
    }
  } else if ((pos >= end)) {
    return "truncated Table entry";
  } else if ((!(al_truthy(xaBeWasmVReftypeP(al_vec_ref(bv, pos)))))) {
    return "invalid Table reftype byte";
  } else {
    const lr = xaBeWasmVLimits(bv, al_wrap((pos + 1n)), end, null, 4294967295n);
    if (stringp(lr)) {
      return ("Table limits: " + lr);
    } else {
      return xaBeWasmVTables(bv, tail(lr), end, al_wrap((rem - 1n)));
    }
  }
}

/** Verify `rem` Tag section (`id == 13`) entries against `ntypes` and `--wasm-no-eh`; returns nil or error string. */
// local
function xaBeWasmVTags(bv: unknown, pos: unknown, end: unknown, rem: unknown, ntypes: unknown, wo: unknown): unknown {
  if (al_truthy(xaBeWasmVWo(wo, "no-eh"))) {
    return "Tag section emitted under --wasm-no-eh";
  } else if ((rem <= 0n)) {
    if ((pos === end)) {
      return null;
    } else {
      return "trailing bytes in Tag section";
    }
  } else if ((pos >= end)) {
    return "truncated Tag entry";
  } else if ((!(al_vec_ref(bv, pos) === 0n))) {
    return "invalid Tag attribute byte";
  } else {
    const tr = xaBeWasmVUleb(bv, al_wrap((pos + 1n)), end, 0n, 0n);
    if (stringp(tr)) {
      return ("Tag type index: " + tr);
    } else if ((head(tr) >= ntypes)) {
      return "Tag type index out of bounds";
    } else {
      return xaBeWasmVTags(bv, tail(tr), end, al_wrap((rem - 1n)), ntypes, wo);
    }
  }
}

/** Verify one constant expression in `bv[pos..end)` ending in `0x0B`; returns next offset after `0x0B` or error string. */
// local
function xaBeWasmVConstExpr(bv: unknown, pos: unknown, end: unknown, st: unknown, wo: unknown): unknown {
  if ((pos >= end)) {
    return "truncated constant expression";
  } else {
    const op = al_vec_ref(bv, pos);
    const p1 = al_wrap((pos + 1n));
    if ((op === 11n)) {
      return p1;
    } else if ((op === 65n)) {
      const r = xaBeWasmVSleb32(bv, p1, end, 0n, 0n);
      if (stringp(r)) {
        return r;
      } else {
        return xaBeWasmVConstExpr(bv, tail(r), end, st, wo);
      }
    } else if ((op === 66n)) {
      const p2 = xaBeWasmVSkipSleb64(bv, p1, end, 0n);
      if (stringp(p2)) {
        return p2;
      } else {
        return xaBeWasmVConstExpr(bv, p2, end, st, wo);
      }
    } else if ((op === 67n)) {
      if ((al_wrap((p1 + 4n)) > end)) {
        return "truncated f32.const";
      } else {
        return xaBeWasmVConstExpr(bv, al_wrap((p1 + 4n)), end, st, wo);
      }
    } else if ((op === 68n)) {
      if ((al_wrap((p1 + 8n)) > end)) {
        return "truncated f64.const";
      } else {
        return xaBeWasmVConstExpr(bv, al_wrap((p1 + 8n)), end, st, wo);
      }
    } else if ((op === 35n)) {
      const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
      if (stringp(r)) {
        return r;
      } else if ((head(r) >= xaBeWasmVSget(st, "nimp-glob"))) {
        return "const expr global.get out of imported-global bounds";
      } else {
        return xaBeWasmVConstExpr(bv, tail(r), end, st, wo);
      }
    } else if ((op === 208n)) {
      if (((p1 >= end) || (!(al_truthy(xaBeWasmVReftypeP(al_vec_ref(bv, p1))))))) {
        return "invalid ref.null reftype in const expr";
      } else {
        return xaBeWasmVConstExpr(bv, al_wrap((p1 + 1n)), end, st, wo);
      }
    } else if ((op === 210n)) {
      const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
      const nf = al_wrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc")));
      if (stringp(r)) {
        return r;
      } else if ((head(r) >= nf)) {
        return "const expr ref.func index out of bounds";
      } else {
        return xaBeWasmVConstExpr(bv, tail(r), end, st, wo);
      }
    } else if ((op === 253n)) {
      if (al_truthy(xaBeWasmVWo(wo, "no-simd"))) {
        return "SIMD v128.const emitted under --wasm-no-simd";
      } else if (((p1 >= end) || (!(al_vec_ref(bv, p1) === 12n)) || (al_wrap((p1 + 17n)) > end))) {
        return "invalid or truncated SIMD const expr";
      } else {
        return xaBeWasmVConstExpr(bv, al_wrap((p1 + 17n)), end, st, wo);
      }
    } else {
      return ("invalid opcode " + (al_str(op) + " in constant expression"));
    }
  }
}

/** Verify `rem` Global section (`id == 6`) entries; returns nil or error string. */
// local
function xaBeWasmVGlobals(bv: unknown, pos: unknown, end: unknown, rem: unknown, st: unknown, wo: unknown): unknown {
  if ((rem <= 0n)) {
    if ((pos === end)) {
      return null;
    } else {
      return "trailing bytes in Global section";
    }
  } else if ((al_wrap((pos + 2n)) > end)) {
    return "truncated Global entry";
  } else if ((!(al_truthy(xaBeWasmVValtypeOkP(al_vec_ref(bv, pos), wo))))) {
    return "invalid or forbidden Global valtype";
  } else if (((!(al_vec_ref(bv, al_wrap((pos + 1n))) === 0n)) &&
    (!(al_vec_ref(bv, al_wrap((pos + 1n))) === 1n)))) {
    return "invalid Global mutability flag";
  } else {
    const p2 = xaBeWasmVConstExpr(bv, al_wrap((pos + 2n)), end, st, wo);
    if (stringp(p2)) {
      return ("Global init: " + p2);
    } else {
      return xaBeWasmVGlobals(bv, p2, end, al_wrap((rem - 1n)), st, wo);
    }
  }
}

/** Verify `rem` Export section (`id == 7`) entries: unique names, valid kind, and in-bounds index. */
// local
function xaBeWasmVExports(bv: unknown, pos: unknown, end: unknown, rem: unknown, st: unknown, seen: unknown): unknown {
  if ((rem <= 0n)) {
    if ((pos === end)) {
      return null;
    } else {
      return "trailing bytes in Export section";
    }
  } else {
    const lr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(lr)) {
      return ("Export name: " + lr);
    } else {
      const ns = tail(lr);
      const ne = al_wrap((ns + head(lr)));
      if ((ne > end)) {
        return "Export name overruns section";
      } else if ((ne >= end)) {
        return "truncated Export descriptor";
      } else {
        const nk = formatSexp(xaBeWasmVSliceBs(bv, ns, ne, null));
        const kind = al_vec_ref(bv, ne);
        const ir = xaBeWasmVUleb(bv, al_wrap((ne + 1n)), end, 0n, 0n);
        if ((!((seen.get(nk) ?? null) === null))) {
          return "duplicate Export name";
        } else if (stringp(ir)) {
          return ("Export index: " + ir);
        } else {
          const idx = head(ir);
          const lim = ((kind === 0n) ? al_wrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc"))) : ((kind === 1n) ? al_wrap((xaBeWasmVSget(st, "nimp-tab") + xaBeWasmVSget(st, "ntab"))) : ((kind === 2n) ? xaBeWasmVSget(st, "nmem") : ((kind === 3n) ? al_wrap((xaBeWasmVSget(st, "nimp-glob") + xaBeWasmVSget(st, "nglob"))) : ((kind === 4n) ? xaBeWasmVSget(st, "ntag") : -1n)))));
          if ((lim < 0n)) {
            return ("unknown Export kind " + al_str(kind));
          } else if ((idx >= lim)) {
            return ("Export index " + (al_str(idx) + (" out of bounds for kind " + al_str(kind))));
          } else {
            return xaBeWasmVExports(bv, tail(ir), end, al_wrap((rem - 1n)), st, mapPut(seen, nk, true));
          }
        }
      }
    }
  }
}

/** Verify `rem` function indices in an Element segment against total function count `nf`. */
// local
function xaBeWasmVElemFidxs(bv: unknown, pos: unknown, end: unknown, rem: unknown, nf: unknown): unknown {
  if ((rem <= 0n)) {
    return pos;
  } else {
    const fr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(fr)) {
      return ("Element func index: " + fr);
    } else if ((head(fr) >= nf)) {
      return "Element func index out of bounds";
    } else {
      return xaBeWasmVElemFidxs(bv, tail(fr), end, al_wrap((rem - 1n)), nf);
    }
  }
}

/** Verify `rem` active Element segments (`id == 9`); returns nil or error string. */
// local
function xaBeWasmVElems(bv: unknown, pos: unknown, end: unknown, rem: unknown, st: unknown): unknown {
  if ((rem <= 0n)) {
    if ((pos === end)) {
      return null;
    } else {
      return "trailing bytes in Element section";
    }
  } else if ((al_wrap((xaBeWasmVSget(st, "nimp-tab") + xaBeWasmVSget(st, "ntab"))) <= 0n)) {
    return "Element segment present without table";
  } else {
    const fr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(fr)) {
      return ("Element flag: " + fr);
    } else if ((!(head(fr) === 0n))) {
      return "unsupported non-active Element segment flag";
    } else if (((tail(fr) >= end) || (!(al_vec_ref(bv, tail(fr)) === 65n)))) {
      return "Element segment expected i32.const offset";
    } else {
      const or1 = xaBeWasmVSleb32(bv, al_wrap((tail(fr) + 1n)), end, 0n, 0n);
      if (stringp(or1)) {
        return ("Element offset: " + or1);
      } else if (((tail(or1) >= end) || (!(al_vec_ref(bv, tail(or1)) === 11n)))) {
        return "Element offset missing 0x0B end";
      } else {
        const nr = xaBeWasmVUleb(bv, al_wrap((tail(or1) + 1n)), end, 0n, 0n);
        if (stringp(nr)) {
          return ("Element func count: " + nr);
        } else {
          const p2 = xaBeWasmVElemFidxs(bv, tail(nr), end, head(nr), al_wrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc"))));
          if (stringp(p2)) {
            return p2;
          } else {
            return xaBeWasmVElems(bv, p2, end, al_wrap((rem - 1n)), st);
          }
        }
      }
    }
  }
}

/** Verify `rem` ULEB128 branch labels in `br_table` are each `< depth`; returns next offset or error string. */
// local
function xaBeWasmVBrTbl(bv: unknown, pos: unknown, end: unknown, rem: unknown, depth: unknown): unknown {
  if ((rem <= 0n)) {
    return pos;
  } else {
    const lr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(lr)) {
      return ("br_table label: " + lr);
    } else if ((head(lr) >= depth)) {
      return "br_table label exceeds block nesting depth";
    } else {
      return xaBeWasmVBrTbl(bv, tail(lr), end, al_wrap((rem - 1n)), depth);
    }
  }
}

/** Verify 16 `i8x16.shuffle` lane bytes in `bv[pos..pos+16)` are all `< 32`; returns `pos+16` or error string. */
// local
function xaBeWasmVShufLanes(bv: unknown, pos: unknown, end: unknown, k: unknown): unknown {
  if ((k >= 16n)) {
    return pos;
  } else if ((pos >= end)) {
    return "truncated i8x16.shuffle lane mask";
  } else if ((al_vec_ref(bv, pos) >= 32n)) {
    return "i8x16.shuffle lane index >= 32";
  } else {
    return xaBeWasmVShufLanes(bv, al_wrap((pos + 1n)), end, al_wrap((k + 1n)));
  }
}

/** Maximum valid lane index for a SIMD128 lane extract/replace/load/store sub-opcode, or 0 if not a lane op. */
// local
function xaBeWasmVSimdLaneMax(sub: unknown): unknown {
  if ((((sub >= 21n) && (sub <= 23n)) || (sub === 84n) || (sub === 88n))) {
    return 16n;
  } else if ((((sub >= 24n) && (sub <= 26n)) || (sub === 85n) || (sub === 89n))) {
    return 8n;
  } else if ((((sub >= 27n) && (sub <= 28n)) ||
    ((sub >= 31n) && (sub <= 32n)) ||
    (sub === 86n) ||
    (sub === 90n))) {
    return 4n;
  } else if ((((sub >= 29n) && (sub <= 30n)) ||
    ((sub >= 33n) && (sub <= 34n)) ||
    (sub === 87n) ||
    (sub === 91n))) {
    return 2n;
  } else {
    return 0n;
  }
}

/** Verify immediates of a `0xFD` SIMD128 instruction starting after `0xFD`; returns next offset or error string. */
// local
function xaBeWasmVInstSimd(bv: unknown, pos: unknown, end: unknown, st: unknown, wo: unknown): unknown {
  if (al_truthy(xaBeWasmVWo(wo, "no-simd"))) {
    return "SIMD128 opcode emitted under --wasm-no-simd";
  } else {
    const sr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(sr)) {
      return ("SIMD sub-opcode: " + sr);
    } else {
      const sub = head(sr);
      const p = tail(sr);
      const nmem = xaBeWasmVSget(st, "nmem");
      if (((sub <= 11n) || (sub === 92n) || (sub === 93n))) {
        if ((nmem <= 0n)) {
          return "SIMD memory op without linear memory";
        } else {
          const r1 = xaBeWasmVUleb(bv, p, end, 0n, 0n);
          if (stringp(r1)) {
            return r1;
          } else {
            const r2 = xaBeWasmVUleb(bv, tail(r1), end, 0n, 0n);
            if (stringp(r2)) {
              return r2;
            } else {
              return tail(r2);
            }
          }
        }
      } else if ((sub === 12n)) {
        if ((al_wrap((p + 16n)) > end)) {
          return "truncated v128.const";
        } else {
          return al_wrap((p + 16n));
        }
      } else if ((sub === 13n)) {
        return xaBeWasmVShufLanes(bv, p, end, 0n);
      } else if (((sub >= 21n) && (sub <= 34n))) {
        if ((p >= end)) {
          return "truncated SIMD lane immediate";
        } else if ((al_vec_ref(bv, p) >= xaBeWasmVSimdLaneMax(sub))) {
          return "SIMD lane index out of range";
        } else {
          return al_wrap((p + 1n));
        }
      } else if (((sub >= 84n) && (sub <= 91n))) {
        if ((nmem <= 0n)) {
          return "SIMD lane memory op without linear memory";
        } else {
          const r1 = xaBeWasmVUleb(bv, p, end, 0n, 0n);
          if (stringp(r1)) {
            return r1;
          } else {
            const r2 = xaBeWasmVUleb(bv, tail(r1), end, 0n, 0n);
            if (stringp(r2)) {
              return r2;
            } else if ((tail(r2) >= end)) {
              return "truncated SIMD memory lane byte";
            } else if ((al_vec_ref(bv, tail(r2)) >= xaBeWasmVSimdLaneMax(sub))) {
              return "SIMD memory lane out of range";
            } else {
              return al_wrap((tail(r2) + 1n));
            }
          }
        }
      } else if ((sub <= 255n)) {
        return p;
      } else {
        return ("unknown SIMD128 sub-opcode " + al_str(sub));
      }
    }
  }
}

/** Verify immediates of a `0xFC` prefixed instruction starting after `0xFC`; returns next offset or error string. */
// local
function xaBeWasmVInstFc(bv: unknown, pos: unknown, end: unknown, st: unknown): unknown {
  const sr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
  if (stringp(sr)) {
    return ("0xFC sub-opcode: " + sr);
  } else {
    const sub = head(sr);
    const p = tail(sr);
    const nmem = xaBeWasmVSget(st, "nmem");
    if ((sub <= 7n)) {
      return p;
    } else if ((sub === 8n)) {
      if ((nmem <= 0n)) {
        return "memory.init without linear memory";
      } else {
        const r1 = xaBeWasmVUleb(bv, p, end, 0n, 0n);
        if (stringp(r1)) {
          return r1;
        } else if (((tail(r1) >= end) || (!(al_vec_ref(bv, tail(r1)) === 0n)))) {
          return "bad memory.init memidx";
        } else {
          return al_wrap((tail(r1) + 1n));
        }
      }
    } else if ((sub === 9n)) {
      const r1 = xaBeWasmVUleb(bv, p, end, 0n, 0n);
      if (stringp(r1)) {
        return r1;
      } else {
        return tail(r1);
      }
    } else if ((sub === 10n)) {
      if ((nmem <= 0n)) {
        return "memory.copy without linear memory";
      } else if (((al_wrap((p + 2n)) > end) ||
        (!(al_vec_ref(bv, p) === 0n)) ||
        (!(al_vec_ref(bv, al_wrap((p + 1n))) === 0n)))) {
        return "bad memory.copy memidx";
      } else {
        return al_wrap((p + 2n));
      }
    } else if ((sub === 11n)) {
      if ((nmem <= 0n)) {
        return "memory.fill without linear memory";
      } else if (((p >= end) || (!(al_vec_ref(bv, p) === 0n)))) {
        return "bad memory.fill memidx";
      } else {
        return al_wrap((p + 1n));
      }
    } else {
      return ("unknown 0xFC sub-opcode " + al_str(sub));
    }
  }
}

/** Verify block-type immediate of `block`/`loop`/`if`/`try` at `bv[pos..end)`; returns next offset or error string. */
// local
function xaBeWasmVBlocktype(bv: unknown, pos: unknown, end: unknown, st: unknown, wo: unknown): unknown {
  if ((pos >= end)) {
    return "truncated blocktype";
  } else {
    const b = al_vec_ref(bv, pos);
    if (((b === 64n) || al_truthy(xaBeWasmVValtypeOkP(b, wo)))) {
      return al_wrap((pos + 1n));
    } else if ((b === 123n)) {
      return "v128 blocktype emitted under --wasm-no-simd";
    } else {
      const sr = xaBeWasmVSleb32(bv, pos, end, 0n, 0n);
      if (stringp(sr)) {
        return ("blocktype: " + sr);
      } else if (((head(sr) < 0n) || (head(sr) >= xaBeWasmVSget(st, "ntypes")))) {
        return "blocktype type index out of bounds";
      } else {
        return tail(sr);
      }
    }
  }
}

/** Decode and verify one non-structural Wasm instruction at `bv[pos..end)` with opcode `op`; returns next offset or error string. */
// local
function xaBeWasmVInstStep(op: unknown, bv: unknown, p1: unknown, end: unknown, depth: unknown, st: unknown, wo: unknown): unknown {
  const nf = al_wrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc")));
  const ntab = al_wrap((xaBeWasmVSget(st, "nimp-tab") + xaBeWasmVSget(st, "ntab")));
  const nglob = al_wrap((xaBeWasmVSget(st, "nimp-glob") + xaBeWasmVSget(st, "nglob")));
  const ntypes = xaBeWasmVSget(st, "ntypes");
  const ntag = xaBeWasmVSget(st, "ntag");
  if (((op <= 1n) ||
    (op === 15n) ||
    (op === 26n) ||
    (op === 27n) ||
    (op === 209n) ||
    ((op >= 69n) && (op <= 196n)))) {
    return p1;
  } else if ((op === 28n)) {
    const cr = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
    if (stringp(cr)) {
      return cr;
    } else {
      return xaBeWasmVValtypes(bv, tail(cr), end, head(cr), wo);
    }
  } else if (((op === 12n) || (op === 13n) || (op === 9n))) {
    if (((op === 9n) && al_truthy(xaBeWasmVWo(wo, "no-eh")))) {
      return "rethrow emitted under --wasm-no-eh";
    } else {
      const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
      if (stringp(r)) {
        return r;
      } else if ((head(r) >= depth)) {
        return "branch label exceeds nesting depth";
      } else {
        return tail(r);
      }
    }
  } else if ((op === 14n)) {
    const cr = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
    if (stringp(cr)) {
      return cr;
    } else {
      return xaBeWasmVBrTbl(bv, tail(cr), end, al_wrap((head(cr) + 1n)), depth);
    }
  } else if ((op === 8n)) {
    if (al_truthy(xaBeWasmVWo(wo, "no-eh"))) {
      return "throw emitted under --wasm-no-eh";
    } else {
      const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
      if (stringp(r)) {
        return r;
      } else if ((head(r) >= ntag)) {
        return "throw tag index out of bounds";
      } else {
        return tail(r);
      }
    }
  } else if (((op === 16n) || (op === 18n) || (op === 210n))) {
    if (((op === 18n) && al_truthy(xaBeWasmVWo(wo, "no-tail-call")))) {
      return "return_call emitted under --wasm-no-tail-call";
    } else {
      const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
      if (stringp(r)) {
        return r;
      } else if ((head(r) >= nf)) {
        return "call/ref.func function index out of bounds";
      } else {
        return tail(r);
      }
    }
  } else if (((op === 17n) || (op === 19n))) {
    if (((op === 19n) && al_truthy(xaBeWasmVWo(wo, "no-tail-call")))) {
      return "return_call_indirect emitted under --wasm-no-tail-call";
    } else {
      const r1 = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
      if (stringp(r1)) {
        return r1;
      } else if ((head(r1) >= ntypes)) {
        return "call_indirect type index out of bounds";
      } else {
        const r2 = xaBeWasmVUleb(bv, tail(r1), end, 0n, 0n);
        if (stringp(r2)) {
          return r2;
        } else if ((head(r2) >= ntab)) {
          return "call_indirect table index out of bounds";
        } else {
          return tail(r2);
        }
      }
    }
  } else if (((op >= 32n) && (op <= 34n))) {
    const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
    if (stringp(r)) {
      return r;
    } else {
      return tail(r);
    }
  } else if (((op === 35n) || (op === 36n))) {
    const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
    if (stringp(r)) {
      return r;
    } else if ((head(r) >= nglob)) {
      return "global.get/set index out of bounds";
    } else {
      return tail(r);
    }
  } else if (((op === 37n) || (op === 38n))) {
    const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
    if (stringp(r)) {
      return r;
    } else if ((head(r) >= ntab)) {
      return "table.get/set index out of bounds";
    } else {
      return tail(r);
    }
  } else if (((op >= 40n) && (op <= 62n))) {
    if ((xaBeWasmVSget(st, "nmem") <= 0n)) {
      return "memory load/store without linear memory";
    } else {
      const r1 = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
      if (stringp(r1)) {
        return r1;
      } else {
        const r2 = xaBeWasmVUleb(bv, tail(r1), end, 0n, 0n);
        if (stringp(r2)) {
          return r2;
        } else {
          return tail(r2);
        }
      }
    }
  } else if (((op === 63n) || (op === 64n))) {
    if ((xaBeWasmVSget(st, "nmem") <= 0n)) {
      return "memory.size/grow without linear memory";
    } else if (((p1 >= end) || (!(al_vec_ref(bv, p1) === 0n)))) {
      return "invalid memory.size/grow index";
    } else {
      return al_wrap((p1 + 1n));
    }
  } else if ((op === 65n)) {
    const r = xaBeWasmVSleb32(bv, p1, end, 0n, 0n);
    if (stringp(r)) {
      return r;
    } else {
      return tail(r);
    }
  } else if ((op === 66n)) {
    return xaBeWasmVSkipSleb64(bv, p1, end, 0n);
  } else if ((op === 67n)) {
    if ((al_wrap((p1 + 4n)) > end)) {
      return "truncated f32.const";
    } else {
      return al_wrap((p1 + 4n));
    }
  } else if ((op === 68n)) {
    if ((al_wrap((p1 + 8n)) > end)) {
      return "truncated f64.const";
    } else {
      return al_wrap((p1 + 8n));
    }
  } else if ((op === 208n)) {
    if (((p1 >= end) || (!(al_truthy(xaBeWasmVReftypeP(al_vec_ref(bv, p1))))))) {
      return "invalid ref.null";
    } else {
      return al_wrap((p1 + 1n));
    }
  } else if ((op === 252n)) {
    return xaBeWasmVInstFc(bv, p1, end, st);
  } else if ((op === 253n)) {
    return xaBeWasmVInstSimd(bv, p1, end, st, wo);
  } else {
    return ("unknown Wasm opcode " + al_str(op));
  }
}

/**
 * Independently walk and verify a function body's instruction stream `bv[pos..end)` checking opcodes, immediates,
 * control-flow block nesting, index bounds, and `--wasm-no-*` feature gates.
 */
// local
function xaBeWasmVCodeInsts(bv: unknown, pos: unknown, end: unknown, depth: unknown, st: unknown, wo: unknown): unknown {
  if ((pos >= end)) {
    return "unterminated Wasm function body (missing end opcode)";
  } else {
    const op = al_vec_ref(bv, pos);
    const p1 = al_wrap((pos + 1n));
    if (((op === 2n) || (op === 3n) || (op === 4n) || (op === 6n))) {
      if (((op === 6n) && al_truthy(xaBeWasmVWo(wo, "no-eh")))) {
        return "try opcode emitted under --wasm-no-eh";
      } else {
        const p2 = xaBeWasmVBlocktype(bv, p1, end, st, wo);
        if (stringp(p2)) {
          return p2;
        } else {
          return xaBeWasmVCodeInsts(bv, p2, end, al_wrap((depth + 1n)), st, wo);
        }
      }
    } else if (((op === 5n) || (op === 25n))) {
      if (((op === 25n) && al_truthy(xaBeWasmVWo(wo, "no-eh")))) {
        return "catch_all emitted under --wasm-no-eh";
      } else if ((depth < 2n)) {
        return "else/catch_all outside structured block";
      } else {
        return xaBeWasmVCodeInsts(bv, p1, end, depth, st, wo);
      }
    } else if ((op === 7n)) {
      if (al_truthy(xaBeWasmVWo(wo, "no-eh"))) {
        return "catch emitted under --wasm-no-eh";
      } else if ((depth < 2n)) {
        return "catch outside try block";
      } else {
        const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
        if (stringp(r)) {
          return r;
        } else if ((head(r) >= xaBeWasmVSget(st, "ntag"))) {
          return "catch tag index out of bounds";
        } else {
          return xaBeWasmVCodeInsts(bv, tail(r), end, depth, st, wo);
        }
      }
    } else if ((op === 24n)) {
      if (al_truthy(xaBeWasmVWo(wo, "no-eh"))) {
        return "delegate emitted under --wasm-no-eh";
      } else if ((depth < 2n)) {
        return "delegate outside try block";
      } else {
        const r = xaBeWasmVUleb(bv, p1, end, 0n, 0n);
        if (stringp(r)) {
          return r;
        } else if ((head(r) >= al_wrap((depth - 1n)))) {
          return "delegate depth out of bounds";
        } else {
          return xaBeWasmVCodeInsts(bv, tail(r), end, al_wrap((depth - 1n)), st, wo);
        }
      }
    } else if ((op === 11n)) {
      const nd = al_wrap((depth - 1n));
      if ((nd === 0n)) {
        if ((p1 === end)) {
          return null;
        } else {
          return "trailing bytes after function body end";
        }
      } else {
        return xaBeWasmVCodeInsts(bv, p1, end, nd, st, wo);
      }
    } else {
      const p2 = xaBeWasmVInstStep(op, bv, p1, end, depth, st, wo);
      if (stringp(p2)) {
        return p2;
      } else {
        return xaBeWasmVCodeInsts(bv, p2, end, depth, st, wo);
      }
    }
  }
}

/** Verify all `rem` function bodies in Wasm Code section `bv[pos..end)`: framing, locals, and full instruction walk. */
// local
function xaBeWasmVCodeBodies(bv: unknown, pos: unknown, end: unknown, rem: unknown, idx: unknown, st: unknown, wo: unknown): unknown {
  if ((rem <= 0n)) {
    if ((pos === end)) {
      return null;
    } else {
      return "trailing bytes in Wasm Code section";
    }
  } else {
    const sr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(sr)) {
      return ("Code body " + (al_str(idx) + (": " + sr)));
    } else {
      const bsz = head(sr);
      const bstart = tail(sr);
      const bend = al_wrap((bstart + bsz));
      if (((bsz <= 0n) || (bend > end))) {
        return ("Code body " + (al_str(idx) + " size out of section bounds"));
      } else if ((!(al_vec_ref(bv, al_wrap((bend - 1n))) === 11n))) {
        return ("Code body " + (al_str(idx) + " missing trailing 0x0B end opcode"));
      } else {
        const lr = xaBeWasmVUleb(bv, bstart, bend, 0n, 0n);
        if (stringp(lr)) {
          return ("Code body " + (al_str(idx) + (" locals: " + lr)));
        } else {
          const pcode = xaBeWasmVSkipLocals(bv, tail(lr), bend, head(lr), 0n, wo);
          if (stringp(pcode)) {
            return ("Code body " + (al_str(idx) + (": " + pcode)));
          } else if ((pcode >= bend)) {
            return ("Code body " + (al_str(idx) + " has empty instruction stream"));
          } else {
            const ierr = xaBeWasmVCodeInsts(bv, pcode, bend, 1n, st, wo);
            if ((!(ierr === null))) {
              return ("Code body " + (al_str(idx) + (": " + ierr)));
            } else {
              return xaBeWasmVCodeBodies(bv, bend, end, al_wrap((rem - 1n)), al_wrap((idx + 1n)), st, wo);
            }
          }
        }
      }
    }
  }
}

/** Verify Wasm Memory section (`id == 5`) limits and single-memory / `--wasm-import-memory` invariants. */
// local
function xaBeWasmVMemory(bv: unknown, pos: unknown, end: unknown, st: unknown, wo: unknown): unknown {
  if (al_truthy(xaBeWasmVWo(wo, "import-memory"))) {
    return "Memory section emitted under --wasm-import-memory";
  } else if ((xaBeWasmVSget(st, "nmem") > 0n)) {
    return "Memory section present alongside imported linear memory";
  } else {
    const cr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(cr)) {
      return ("Memory section: " + cr);
    } else if ((!(head(cr) === 1n))) {
      return "Memory section must declare exactly 1 memory";
    } else {
      const lr = xaBeWasmVLimits(bv, tail(cr), end, true, 65536n);
      if (stringp(lr)) {
        return ("Memory section: " + lr);
      } else if ((!(tail(lr) === end))) {
        return "trailing bytes in Memory section";
      } else {
        return mapPut(mapPut(st, "nmem", 1n), "min-pages", head(lr));
      }
    }
  }
}

/** Verify active Data segments (`id == 11`) stay within initial memory `min-bytes` (`min-pages * 65536`); returns nil or error string. */
// local
function xaBeWasmVDatas(bv: unknown, pos: unknown, end: unknown, rem: unknown, minBytes: unknown, idx: unknown): unknown {
  if ((rem <= 0n)) {
    if ((pos === end)) {
      return null;
    } else {
      return "trailing bytes in Data section";
    }
  } else {
    const fr = xaBeWasmVUleb(bv, pos, end, 0n, 0n);
    if (stringp(fr)) {
      return ("Data segment " + (al_str(idx) + (": " + fr)));
    } else if ((!(head(fr) === 0n))) {
      return ("Data segment " + (al_str(idx) + " unsupported non-active flag"));
    } else if ((minBytes < 0n)) {
      return ("Data segment " + (al_str(idx) + " active segment without declared/imported memory"));
    } else if (((tail(fr) >= end) || (!(al_vec_ref(bv, tail(fr)) === 65n)))) {
      return ("Data segment " + (al_str(idx) + " expected i32.const offset expression"));
    } else {
      const or1 = xaBeWasmVSleb32(bv, al_wrap((tail(fr) + 1n)), end, 0n, 0n);
      if (stringp(or1)) {
        return ("Data segment " + (al_str(idx) + (" offset: " + or1)));
      } else if (((tail(or1) >= end) || (!(al_vec_ref(bv, tail(or1)) === 11n)))) {
        return ("Data segment " + (al_str(idx) + " offset expr missing 0x0B end"));
      } else {
        const lr = xaBeWasmVUleb(bv, al_wrap((tail(or1) + 1n)), end, 0n, 0n);
        if (stringp(lr)) {
          return ("Data segment " + (al_str(idx) + (" len: " + lr)));
        } else {
          const off = head(or1);
          const dlen = head(lr);
          const dend = al_wrap((tail(lr) + dlen));
          if ((off < 0n)) {
            return ("Data segment " + (al_str(idx) + " has negative i32 offset"));
          } else if ((dend > end)) {
            return ("Data segment " + (al_str(idx) + " payload out of section bounds"));
          } else if (((off + dlen) > minBytes)) {
            return ("Data segment " + (al_str(idx) + " exceeds initial memory min-pages limit"));
          } else {
            return xaBeWasmVDatas(bv, dend, end, al_wrap((rem - 1n)), minBytes, al_wrap((idx + 1n)));
          }
        }
      }
    }
  }
}

/** Verify one Wasm section payload `bv[p0..p1)` with section `id`; returns updated state map `st` or error string. */
// local
function xaBeWasmVSecBody(id: unknown, bv: unknown, p0: unknown, p1: unknown, st: unknown, wo: unknown): unknown {
  if ((id === 0n)) {
    const e = xaBeWasmVCustom(bv, p0, p1, wo);
    if ((e === null)) {
      return st;
    } else {
      return e;
    }
  } else if ((id === 1n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("Type section: " + r);
    } else {
      const e = xaBeWasmVTypes(bv, tail(r), p1, head(r), wo);
      if ((e === null)) {
        return mapPut(st, "ntypes", head(r));
      } else {
        return e;
      }
    }
  } else if ((id === 2n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("Import section: " + r);
    } else {
      return xaBeWasmVImports(bv, tail(r), p1, head(r), st, wo);
    }
  } else if ((id === 3n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("Function section: " + r);
    } else {
      const e = xaBeWasmVFuncSec(bv, tail(r), p1, head(r), xaBeWasmVSget(st, "ntypes"));
      if ((e === null)) {
        return mapPut(st, "nfunc", head(r));
      } else {
        return e;
      }
    }
  } else if ((id === 4n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("Table section: " + r);
    } else {
      const e = xaBeWasmVTables(bv, tail(r), p1, head(r));
      if ((e === null)) {
        return mapPut(st, "ntab", head(r));
      } else {
        return e;
      }
    }
  } else if ((id === 5n)) {
    return xaBeWasmVMemory(bv, p0, p1, st, wo);
  } else if ((id === 13n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("Tag section: " + r);
    } else {
      const e = xaBeWasmVTags(bv, tail(r), p1, head(r), xaBeWasmVSget(st, "ntypes"), wo);
      if ((e === null)) {
        return mapPut(st, "ntag", al_wrap((xaBeWasmVSget(st, "ntag") + head(r))));
      } else {
        return e;
      }
    }
  } else if ((id === 6n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("Global section: " + r);
    } else {
      const e = xaBeWasmVGlobals(bv, tail(r), p1, head(r), st, wo);
      if ((e === null)) {
        return mapPut(st, "nglob", head(r));
      } else {
        return e;
      }
    }
  } else if ((id === 7n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("Export section: " + r);
    } else {
      const e = xaBeWasmVExports(bv, tail(r), p1, head(r), st, new Map());
      if ((e === null)) {
        return st;
      } else {
        return e;
      }
    }
  } else if ((id === 8n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    const nf = al_wrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc")));
    if (stringp(r)) {
      return ("Start section: " + r);
    } else if ((!(tail(r) === p1))) {
      return "trailing bytes in Start section";
    } else if ((head(r) >= nf)) {
      return "Start section function index out of bounds";
    } else {
      return st;
    }
  } else if ((id === 9n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("Element section: " + r);
    } else {
      const e = xaBeWasmVElems(bv, tail(r), p1, head(r), st);
      if ((e === null)) {
        return st;
      } else {
        return e;
      }
    }
  } else if ((id === 12n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("DataCount section: " + r);
    } else if ((!(tail(r) === p1))) {
      return "trailing bytes in DataCount section";
    } else {
      return mapPut(st, "ndcnt", head(r));
    }
  } else if ((id === 10n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    if (stringp(r)) {
      return ("Code section: " + r);
    } else {
      const e = xaBeWasmVCodeBodies(bv, tail(r), p1, head(r), 0n, st, wo);
      if ((e === null)) {
        return mapPut(st, "ncode", head(r));
      } else {
        return e;
      }
    }
  } else if ((id === 11n)) {
    const r = xaBeWasmVUleb(bv, p0, p1, 0n, 0n);
    const ndcnt = (st.get("ndcnt") ?? null);
    if (stringp(r)) {
      return ("Data section: " + r);
    } else if (((!(ndcnt === null)) && (!(head(r) === ndcnt)))) {
      return "DataCount section count != Data section count";
    } else {
      const nmem = xaBeWasmVSget(st, "nmem");
      const mb = ((nmem > 0n) ? (xaBeWasmVSget(st, "min-pages") * 65536n) : -1n);
      const e = xaBeWasmVDatas(bv, tail(r), p1, head(r), mb, 0n);
      if ((e === null)) {
        return mapPut(st, "ndata", head(r));
      } else {
        return e;
      }
    }
  } else {
    return st;
  }
}

/** Walk all Wasm sections in `bv[pos..n)` checking canonical order, section contents, cross-section counts, and options. */
// local
function xaBeWasmVSecs(bv: unknown, pos: unknown, n: unknown, prevRk: unknown, st: unknown, wo: unknown): unknown {
  if ((pos === n)) {
    const nfunc = xaBeWasmVSget(st, "nfunc");
    const ncode = xaBeWasmVSget(st, "ncode");
    const ndcnt = (st.get("ndcnt") ?? null);
    const ndata = xaBeWasmVSget(st, "ndata");
    if ((!(nfunc === ncode))) {
      return ("Function section count (" + (al_str(nfunc) + (") != Code section count (" + (al_str(ncode) + ")"))));
    } else if (((!(ndcnt === null)) && (!(ndcnt === ndata)))) {
      return "DataCount section count != Data section count";
    } else if ((al_truthy(xaBeWasmVWo(wo, "import-memory")) && (xaBeWasmVSget(st, "nmem") <= 0n))) {
      return "--wasm-import-memory enabled but no imported linear memory found";
    } else {
      return null;
    }
  } else {
    const id = al_vec_ref(bv, pos);
    const rk = xaBeWasmVSecRank(id);
    const sr = xaBeWasmVUleb(bv, al_wrap((pos + 1n)), n, 0n, 0n);
    if ((rk < 0n)) {
      return ("unknown Wasm section id " + al_str(id));
    } else if (((rk > 0n) && (rk <= prevRk))) {
      return ("Wasm section id " + (al_str(id) + " violates canonical section order"));
    } else if (stringp(sr)) {
      return ("section " + (al_str(id) + (" size: " + sr)));
    } else {
      const p0 = tail(sr);
      const p1 = al_wrap((p0 + head(sr)));
      const nrk = ((rk > 0n) ? rk : prevRk);
      if ((p1 > n)) {
        return ("section " + (al_str(id) + " overruns EOF"));
      } else {
        const st1 = xaBeWasmVSecBody(id, bv, p0, p1, st, wo);
        if (stringp(st1)) {
          return st1;
        } else {
          return xaBeWasmVSecs(bv, p1, n, nrk, st1, wo);
        }
      }
    }
  }
}

/** Convert string bytes `s[i..n)` into a byte vector for `xa-be-wasm-verify-bin`. */
// local
function xaBeWasmVStrToVec(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaBeWasmVStrToVec(s, al_wrap((i + 1n)), n, cons(al_at(s, i), acc));
  }
}

/** Independently verify a Wasm32 binary byte list or string under optional Wasm flags `wo`; returns nil on pass or error string. */
export function xaBeWasmVerifyBinOpts(bytes: unknown, wo: unknown): unknown {
  const bv = (
    stringp(bytes)
      ? (() => {
        const n = al_len(bytes);
        return xaBeWasmVStrToVec(bytes, 0n, n, null);
      })()
      : xaAirListToVec(bytes)
  );
  const n = al_len(bv);
  if ((n < 8n)) {
    return "Wasm binary shorter than 8-byte header";
  } else if ((!((al_vec_ref(bv, 0n) === 0n) &&
    (al_vec_ref(bv, 1n) === 97n) &&
    (al_vec_ref(bv, 2n) === 115n) &&
    (al_vec_ref(bv, 3n) === 109n) &&
    (al_vec_ref(bv, 4n) === 1n) &&
    (al_vec_ref(bv, 5n) === 0n) &&
    (al_vec_ref(bv, 6n) === 0n) &&
    (al_vec_ref(bv, 7n) === 0n)))) {
    return "invalid Wasm magic/version header";
  } else {
    return xaBeWasmVSecs(bv, 8n, n, 0n, new Map(), wo);
  }
}

/** Independently verify a Wasm32 binary byte list or string with default options; returns nil on pass or an error description string. */
export function xaBeWasmVerifyBin(bytes: unknown): unknown {
  return xaBeWasmVerifyBinOpts(bytes, null);
}

/** Independently bound every lowered user AIR-L function's total `val` SSA defs against target shadow-stack `max-slots`. */
// local
function xaBeWasmVCountVals(ks: unknown, vt: unknown, n: unknown): unknown {
  if ((ks === null)) {
    return n;
  } else if (al_truthy(xaBeWasmValP(head(ks), vt))) {
    return xaBeWasmVCountVals(tail(ks), vt, al_wrap((n + 1n)));
  } else {
    return xaBeWasmVCountVals(tail(ks), vt, n);
  }
}

/** Verify one lowered AIR-L function `f` against `max-slots` and optional target total shadow-frame cap `avail-bytes`. */
// local
function xaBeWasmVShadowOne(f: unknown, maxSlots: unknown, availBytes: unknown, mc: unknown): unknown {
  const vt = xaAirFnValtbl(f);
  const nv = xaBeWasmVCountVals(mapKeys(vt), vt, 0n);
  const blks = xaAirFnBlocks(f);
  const nb = xaAirVNblks(blks);
  const nogc = (
    (mc === null)
      ? new Map()
      : (() => {
        const g = (mc.get("nogc") ?? null);
        if ((g === null)) {
          return new Map();
        } else {
          return g;
        }
      })()
  );
  const fnRes = (() => {
    const info = (
      ((mc === null) || ((mc.get("fns") ?? null) === null))
        ? null
        : xaBeWasmFnInfo(xaAirFnName(f), mc)
    );
    if ((info === null)) {
      return xaBeWasmResVts(xaAirFnRets(f));
    } else {
      return xaBeWasmInfoRvts(info);
    }
  })();
  const scan = (
    (availBytes <= 0n)
      ? null
      : xaBeWasmScanFn(blks, 0n, nb, fnRes, mc, 0n, 0n, new Map(), null, null)
  );
  const s = ((scan === null) ? 0n : nth(0n, scan));
  const r = ((scan === null) ? 0n : nth(1n, scan));
  const hasCall = ((scan === null) ? null : nth(4n, scan));
  const nat = (
    (!al_truthy(hasCall))
      ? 0n
      : (() => {
        const fps = xaAirFnParams(f);
        const np = xaListLen(fps);
        const eps = ((nb > 0n) ? xaAirBlkParams(xaAirVBlkAt(blks, 0n)) : null);
        const sp = xaBeWasmSeedParams(fps, eps, 0n, new Map(), new Map());
        const al = xaBeWasmAssignLocals(blks, 0n, nb, head(sp), tail(sp), np, null);
        const ntemp = (
          (al_truthy(xaBeWasmHasV128LocalP(nth(3n, al))) ||
            al_truthy(xaBeWasmFnHasSdotP(blks, 0n, nb)) ||
            al_truthy(xaBeWasmFnHasF64LoadxP(blks, 0n, nb)))
            ? 21n
            : 17n
        );
        return xaBeWasmNativeReserve(al_wrap((np + al_wrap((ntemp + xaListLen(nth(3n, al)))))));
      })()
  );
  const rb = al_wrap((xaBeWasmAlign(r, 16n) + nat));
  const worstTot = al_wrap((al_wrap((8n * al_wrap((al_wrap((nv + s)) + 2n)))) + rb));
  if (((nv <= maxSlots) && ((availBytes <= 0n) || (worstTot <= availBytes)))) {
    return null;
  } else {
    const cfg = xaBeWasmCfgInfo(blks, vt);
    const livein = xaBeWasmLiveFix(nth(2n, cfg), new Map(), nb);
    const across = xaBeWasmAcrossAll(blks, nth(2n, cfg), livein, 0n, nb, vt, nogc, new Map());
    const k = tail(xaBeWasmAssignSlots(mapKeys(across), across, new Map(), 0n));
    const tot = al_wrap((al_wrap((8n * al_wrap((al_wrap((k + s)) + 2n)))) + rb));
    if ((k > maxSlots)) {
      return ("function " + (al_str(xaAirFnName(f)) + (" requires " + (al_str(k) + (" shadow slots exceeding target cap " + al_str(maxSlots))))));
    } else if (((availBytes > 0n) && (tot > availBytes))) {
      return ("function " + (al_str(xaAirFnName(f)) + (" requires " + (al_str(tot) + (" shadow-frame bytes exceeding target cap " + al_str(availBytes))))));
    } else {
      return null;
    }
  }
}

/** Verify every lowered user AIR-L function's shadow-root slots and total shadow-frame bytes fit within target limits. */
// local
function xaBeWasmVShadowFnsMc(fns: unknown, maxSlots: unknown, availBytes: unknown, mc: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else {
    const err = xaBeWasmVShadowOne(head(fns), maxSlots, availBytes, mc);
    if ((!(err === null))) {
      return err;
    } else {
      return xaBeWasmVShadowFnsMc(tail(fns), maxSlots, availBytes, mc);
    }
  }
}

/** Verify every lowered user AIR-L function's worst-case shadow-stack slot demand fits within `max-slots`. */
// local
function xaBeWasmVShadowFns(fns: unknown, maxSlots: unknown): unknown {
  return xaBeWasmVShadowFnsMc(fns, maxSlots, 0n, null);
}

/** Compute the target shadow-stack slot cap for Wasm options context `mc` (default 61,438; compact 8,190; MCU 1,534). */
export function xaBeWasmVMaxSlots(mc: unknown): unknown {
  return al_wrap(((al_wrap((xaBeWasmShadowHi(mc) - xaBeWasmShadowSoftMc(mc))) >> 4n) - 2n));
}

/** Compute the usable shadow-stack byte cap (leaving 16 KiB headroom above `shadow-soft`, matching `xa-be-wasm-q-check-cap`). */
export function xaBeWasmVAvailBytes(mc: unknown): unknown {
  return al_wrap((al_wrap((xaBeWasmShadowHi(mc) - xaBeWasmShadowSoftMc(mc))) - 16384n));
}

/**
 * Fail-closed `--verify-ir` post-lowering gate for Wasm32: bounds lowered functions' shadow frames (roots + staging +
 * alloca + native reserve) against the target's actual shadow stack and independently verifies emitted `.wasm` binary
 * sections, instruction streams, index bounds, and `--wasm-*` feature gates.
 */
export function xaBeWasmVerifyIrMod(ufns: unknown, wasmBytes: unknown, mc: unknown): unknown {
  const maxSlots = xaBeWasmVMaxSlots(mc);
  const availBytes = xaBeWasmVAvailBytes(mc);
  const serr = xaBeWasmVShadowFnsMc(ufns, maxSlots, availBytes, mc);
  const berr = ((serr === null) ? xaBeWasmVerifyBinOpts(wasmBytes, (mc.get("wo") ?? null)) : serr);
  if ((!(berr === null))) {
    throw new Error(("Wasm --verify-ir failed: " + berr));
  } else {
    return true;
  }
}

/** Run the extra binary-mutant checks (sections, instruction stream, index bounds, and `--wasm-*` feature gates). */
// local
function xaBeWasmVSelftestExtra(): unknown {
  const badDnomem = [0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n, 11n, 7n, 1n, 0n, 65n, 16n, 11n, 1n, 42n];
  const badDupmem = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    2n,
    10n,
    1n,
    3n,
    101n,
    110n,
    118n,
    1n,
    109n,
    2n,
    0n,
    1n,
    5n,
    3n,
    1n,
    0n,
    1n
  ];
  const badTidx = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    5n,
    10n,
    4n,
    1n,
    2n,
    0n,
    11n
  ];
  const badTform = [0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n, 1n, 4n, 1n, 97n, 0n, 0n];
  const badTval = [0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n, 1n, 5n, 1n, 96n, 1n, 153n, 0n];
  const badOpc = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    10n,
    5n,
    1n,
    3n,
    0n,
    255n,
    11n
  ];
  const badUnbal = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    10n,
    6n,
    1n,
    4n,
    0n,
    2n,
    64n,
    11n
  ];
  const badDupexp = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    7n,
    9n,
    2n,
    1n,
    102n,
    0n,
    0n,
    1n,
    102n,
    0n,
    0n,
    10n,
    4n,
    1n,
    2n,
    0n,
    11n
  ];
  const badOobexp = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    7n,
    5n,
    1n,
    1n,
    102n,
    0n,
    99n,
    10n,
    4n,
    1n,
    2n,
    0n,
    11n
  ];
  const badCust = [0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n, 0n, 1n, 10n];
  const badOobcall = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    10n,
    6n,
    1n,
    4n,
    0n,
    16n,
    99n,
    11n
  ];
  const badLoovf = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    10n,
    12n,
    1n,
    10n,
    2n,
    255n,
    255n,
    255n,
    255n,
    15n,
    127n,
    1n,
    127n,
    11n
  ];
  const badDcnt = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    5n,
    3n,
    1n,
    0n,
    1n,
    12n,
    1n,
    2n,
    11n,
    7n,
    1n,
    0n,
    65n,
    16n,
    11n,
    1n,
    42n
  ];
  const hasRcall = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    10n,
    6n,
    1n,
    4n,
    0n,
    18n,
    0n,
    11n
  ];
  const hasSimd = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    10n,
    23n,
    1n,
    21n,
    0n,
    253n,
    12n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    26n,
    11n
  ];
  const hasTag = [0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n, 1n, 4n, 1n, 96n, 0n, 0n, 13n, 3n, 1n, 0n, 0n];
  const prAlloca = xaAirParseMod(
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        sym("big_a"),
        null,
        sym("->"),
        [sym("i64")],
        [sym("attrs"), [sym("effects")]],
        [
          sym("block"),
          sym("entry"),
          null,
          [sym("="), [sym("p"), sym("ptr")], [sym("l.alloca"), [sym("i"), 200000n]]],
          [sym("="), [sym("x"), sym("i64")], [sym("l.ptr.to.i64"), sym("p")]],
          [sym("ret"), sym("x")]
        ]
      ]
    ]
  );
  const fnsA = (al_truthy(xaAirErrP(prAlloca)) ? null : xaAirModFuncs(tail(prAlloca)));
  const mcCmp = mapPut(new Map(), "wo", mapPut(new Map(), "compact", true));
  const allocaRej = (
    (fnsA === null)
      ? null
      : xaBeWasmVShadowFnsMc(fnsA, xaBeWasmVMaxSlots(mcCmp), xaBeWasmVAvailBytes(mcCmp), mcCmp)
  );
  return (
    stringp(xaBeWasmVerifyBin(badDnomem)) &&
    (
      stringp(xaBeWasmVerifyBin(badDupmem)) &&
      (
        stringp(xaBeWasmVerifyBin(badTidx)) &&
        (
          stringp(xaBeWasmVerifyBin(badTform)) &&
          (
            stringp(xaBeWasmVerifyBin(badTval)) &&
            (
              stringp(xaBeWasmVerifyBin(badOpc)) &&
              (
                stringp(xaBeWasmVerifyBin(badUnbal)) &&
                (
                  stringp(xaBeWasmVerifyBin(badDupexp)) &&
                  (
                    stringp(xaBeWasmVerifyBin(badOobexp)) &&
                    (
                      stringp(xaBeWasmVerifyBin(badCust)) &&
                      (
                        stringp(xaBeWasmVerifyBin(badOobcall)) &&
                        (
                          stringp(xaBeWasmVerifyBin(badLoovf)) &&
                          (
                            stringp(xaBeWasmVerifyBin(badDcnt)) &&
                            (
                              al_bool((xaBeWasmVerifyBinOpts(hasRcall, null) === null)) &&
                              (
                                stringp(xaBeWasmVerifyBinOpts(hasRcall, mapPut(new Map(), "no-tail-call", true))) &&
                                (
                                  al_bool((xaBeWasmVerifyBinOpts(hasSimd, null) === null)) &&
                                  (
                                    stringp(xaBeWasmVerifyBinOpts(hasSimd, mapPut(new Map(), "no-simd", true))) &&
                                    (
                                      al_bool((xaBeWasmVerifyBinOpts(hasTag, null) === null)) &&
                                      (
                                        stringp(xaBeWasmVerifyBinOpts(hasTag, mapPut(new Map(), "no-eh", true))) &&
                                        (
                                          stringp(allocaRej) &&
                                          al_bool((stringFind(allocaRej, "shadow-frame bytes exceeding target cap", 0n) >= 0n))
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
  );
}

/** CLI self-test (`--call xa-be-wasm-verify-bin-selftest-cli`) verifying valid Wasm, 26 binary/feature mutants, and shadow-frame cap enforcement. */
/** @caps (!io !try) */
export function xaBeWasmVerifyBinSelftestCli(): unknown {
  const valid = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    5n,
    4n,
    1n,
    1n,
    2n,
    4n,
    10n,
    4n,
    1n,
    2n,
    0n,
    11n,
    11n,
    7n,
    1n,
    0n,
    65n,
    16n,
    11n,
    1n,
    42n
  ];
  const badMagic = [0n, 97n, 115n, 108n, 1n, 0n, 0n, 0n];
  const badTrunc = [0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n, 1n, 10n, 1n, 96n];
  const badOrder = [0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n, 3n, 2n, 1n, 0n, 1n, 4n, 1n, 96n, 0n, 0n];
  const badCount = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    3n,
    2n,
    0n,
    0n,
    10n,
    4n,
    1n,
    2n,
    0n,
    11n
  ];
  const badEnd = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    10n,
    4n,
    1n,
    2n,
    0n,
    1n
  ];
  const badMem = [0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n, 5n, 4n, 1n, 1n, 8n, 4n];
  const badSleb5 = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    5n,
    4n,
    1n,
    1n,
    2n,
    4n,
    11n,
    11n,
    1n,
    0n,
    65n,
    255n,
    255n,
    255n,
    255n,
    64n,
    11n,
    1n,
    42n
  ];
  const badDmin = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    5n,
    4n,
    1n,
    1n,
    1n,
    4n,
    11n,
    9n,
    1n,
    0n,
    65n,
    128n,
    128n,
    4n,
    11n,
    1n,
    42n
  ];
  const badFtrail = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    3n,
    1n,
    0n,
    99n,
    10n,
    4n,
    1n,
    2n,
    0n,
    11n
  ];
  const badLtype = [
    0n,
    97n,
    115n,
    109n,
    1n,
    0n,
    0n,
    0n,
    1n,
    4n,
    1n,
    96n,
    0n,
    0n,
    3n,
    2n,
    1n,
    0n,
    10n,
    6n,
    1n,
    4n,
    1n,
    1n,
    99n,
    11n
  ];
  const capDef = xaBeWasmVMaxSlots(mapPut(new Map(), "wo", new Map()));
  const capCmp = xaBeWasmVMaxSlots(mapPut(new Map(), "wo", mapPut(new Map(), "compact", true)));
  const prSh = xaAirParseMod(
    [
      sym("air-module"),
      sym("m"),
      [
        sym("func"),
        sym("live4"),
        [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("val")], [sym("d"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), [sym("effects"), sym("alloc")]],
        [
          sym("block"),
          sym("entry"),
          [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("val")], [sym("d"), sym("val")]],
          [
            sym("="),
            [sym("r"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("b")]
          ],
          [
            sym("="),
            [sym("r2"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("r"), sym("c")]
          ],
          [
            sym("="),
            [sym("r3"), sym("val")],
            [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("r2"), sym("d")]
          ],
          [sym("ret"), sym("r3")]
        ]
      ]
    ]
  );
  const fnsSh = (al_truthy(xaAirErrP(prSh)) ? null : xaAirModFuncs(tail(prSh)));
  const shRej = ((fnsSh === null) ? null : xaBeWasmVShadowFns(fnsSh, 1n));
  const shOk = ((fnsSh === null) ? "parse-err" : xaBeWasmVShadowFns(fnsSh, 2n));
  const irvBad = xaTry(
    (() => {
      return xaBeWasmVerifyIrMod(null, badEnd, mapPut(new Map(), "wo", new Map()));
    })
  );
  const extraOk = xaBeWasmVSelftestExtra();
  const ok = (
    (xaBeWasmVerifyBin(valid) === null)
      ? (
        stringp(xaBeWasmVerifyBin(badMagic))
          ? (
            stringp(xaBeWasmVerifyBin(badTrunc))
              ? (
                stringp(xaBeWasmVerifyBin(badOrder))
                  ? (
                    stringp(xaBeWasmVerifyBin(badCount))
                      ? (
                        stringp(xaBeWasmVerifyBin(badEnd))
                          ? (
                            stringp(xaBeWasmVerifyBin(badMem))
                              ? (
                                stringp(xaBeWasmVerifyBin(badSleb5))
                                  ? (
                                    stringp(xaBeWasmVerifyBin(badDmin))
                                      ? (
                                        stringp(xaBeWasmVerifyBin(badFtrail))
                                          ? (
                                            stringp(xaBeWasmVerifyBin(badLtype))
                                              ? (
                                                (capCmp < capDef)
                                                  ? (
                                                    stringp(shRej)
                                                      ? (
                                                        (stringFind(shRej, "shadow slots exceeding target cap", 0n) >= 0n)
                                                          ? ((shOk === null) ? (al_eq(al_at(irvBad, 0n), sym("err")) ? extraOk : null) : null)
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
  if (al_truthy(ok)) {
    print("[PASS] xa-be-wasm-verify-bin positive + 26 binary/feature mutants + shadow-frame cap reject/fallback");
    return 0n;
  } else {
    print(
      ("[FAIL] xa-be-wasm-verify-bin self-test failed: " + formatSexp(
        [
          sym("v"),
          xaBeWasmVerifyBin(valid),
          sym("dmin"),
          xaBeWasmVerifyBin(badDmin),
          sym("sleb"),
          xaBeWasmVerifyBin(badSleb5),
          sym("ft"),
          xaBeWasmVerifyBin(badFtrail),
          sym("lt"),
          xaBeWasmVerifyBin(badLtype),
          sym("pr"),
          head(prSh),
          sym("rej"),
          shRej,
          sym("ok"),
          shOk,
          sym("irv"),
          irvBad,
          sym("extra"),
          extraOk
        ]
      ))
    );
    return 1n;
  }
}

/** Add all peers of `u` in `xs` (except `u` itself) to interference adjacency set `adj[u]`. */
export function xaBeWasmAdjPeers(u: unknown, xs: unknown, s: unknown): unknown {
  if ((xs === null)) {
    return s;
  } else if (al_equal(head(xs), u)) {
    return xaBeWasmAdjPeers(u, tail(xs), s);
  } else {
    return xaBeWasmAdjPeers(u, tail(xs), mapPut(s, head(xs), true));
  }
}

/** Record pairwise interference among every `val` name in one safepoint `across` set `xs`. */
export function xaBeWasmAdjSet(rem: unknown, xs: unknown, adj: unknown): unknown {
  if ((rem === null)) {
    return adj;
  } else {
    const u = head(rem);
    const cur = (() => {
      const v = (adj.get(u) ?? null);
      if ((v === null)) {
        return new Map();
      } else {
        return v;
      }
    })();
    return xaBeWasmAdjSet(tail(rem), xs, mapPut(adj, u, xaBeWasmAdjPeers(u, xs, cur)));
  }
}

/** Build the complete safepoint interference graph `val-name -> neighbor-set` over all `across` sets. */
export function xaBeWasmBuildAdj(keys: unknown, across: unknown, adj: unknown): unknown {
  if ((keys === null)) {
    return adj;
  } else {
    const xs = (across.get(head(keys)) ?? null);
    return xaBeWasmBuildAdj(tail(keys), across, xaBeWasmAdjSet(xs, xs, adj));
  }
}

/** Collect the set of shadow slot indices already assigned to any interfering neighbor in `nbrs`. */
export function xaBeWasmUsedColors(nbrs: unknown, m: unknown, used: unknown): unknown {
  if ((nbrs === null)) {
    return used;
  } else {
    const c = (m.get(head(nbrs)) ?? null);
    return xaBeWasmUsedColors(tail(nbrs), m, ((c === null) ? used : mapPut(used, c, true)));
  }
}

/** Find the smallest non-negative shadow slot index absent from `used`. */
export function xaBeWasmFirstFreeColor(c: unknown, used: unknown): unknown {
  if (((used.get(c) ?? null) === null)) {
    return c;
  } else {
    return xaBeWasmFirstFreeColor(al_wrap((c + 1n)), used);
  }
}

/** Greedily color all unassigned `val` names in `names` using interference graph `adj` starting at `base`, preserving pre-assigned entries in `m`. */
export function xaBeWasmColorLoop(names: unknown, adj: unknown, m: unknown, base: unknown, k: unknown): unknown {
  if ((names === null)) {
    return cons(m, k);
  } else if ((!((m.get(head(names)) ?? null) === null))) {
    return xaBeWasmColorLoop(tail(names), adj, m, base, k);
  } else {
    const u = head(names);
    const nbrs = (() => {
      const v = (adj.get(u) ?? null);
      if ((v === null)) {
        return null;
      } else {
        return mapKeys(v);
      }
    })();
    const used = xaBeWasmUsedColors(nbrs, m, new Map());
    const c = xaBeWasmFirstFreeColor(base, used);
    const k1 = ((c >= k) ? al_wrap((c + 1n)) : k);
    return xaBeWasmColorLoop(tail(names), adj, mapPut(m, u, c), base, k1);
  }
}

/** Build map `slot-idx -> owner-val-name` for all variables in safepoint `xs`. */
export function xaBeWasmSsyncOwners(xs: unknown, slots: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const sl = (slots.get(head(xs)) ?? null);
    return xaBeWasmSsyncOwners(tail(xs), slots, ((sl === null) ? m : mapPut(m, sl, head(xs))));
  }
}

/** Drop any variable `u` in `ks` whose shadow slot is overwritten by a different variable in `owners`. */
export function xaBeWasmSsyncKillClob(ks: unknown, s: unknown, slots: unknown, owners: unknown): unknown {
  if ((ks === null)) {
    return s;
  } else {
    const u = head(ks);
    const sl = (slots.get(u) ?? null);
    const ow = ((sl === null) ? null : (owners.get(sl) ?? null));
    return xaBeWasmSsyncKillClob(tail(ks), (((!(ow === null)) && (!(al_equal(ow, u)))) ? mapDel(s, u) : s), slots, owners);
  }
}

/**
 * CLI self-test (`--call xa-be-wasm-slot-compact-selftest-cli`) verifying shadow-slot interference coloring,
 * same-slot `ssync` invalidation, `--wasm-stack-size` bounds, and XIF1 `raw-f64-v2`/`raw-mv` `abi-entry` parity.
 */
/** @caps !io */
export function xaBeWasmSlotCompactSelftestCli(): unknown {
  const seqAc = (() => {
    const __th_1 = new Map();
    const __th_2 = xaBeWasmMput(1n, ["v0"], __th_1);
    const __th_3 = xaBeWasmMput(2n, ["v1"], __th_2);
    const __th_4 = xaBeWasmMput(3n, ["v2"], __th_3);
    const __th_5 = xaBeWasmMput(4n, ["v3"], __th_4);
    const __th_6 = xaBeWasmMput(5n, ["v4"], __th_5);
    const __th_7 = xaBeWasmMput(6n, ["v5"], __th_6);
    const __th_8 = xaBeWasmMput(7n, ["v6"], __th_7);
    const __th_9 = xaBeWasmMput(8n, ["v7"], __th_8);
    const __th_10 = xaBeWasmMput(9n, ["v8"], __th_9);
    return xaBeWasmMput(10n, ["v9"], __th_10);
  })();
  const rSeq = xaBeWasmAssignSlots(mapKeys(seqAc), seqAc, new Map(), 0n);
  const simAc = mapPut(mapPut(new Map(), 1n, ["a", "b", "c", "d"]), 2n, ["b", "e"]);
  const rSim = xaBeWasmAssignSlots(mapKeys(simAc), simAc, new Map(), 0n);
  const slSim = head(rSim);
  const slSh = mapPut(mapPut(mapPut(new Map(), "v0", 0n), "v1", 0n), "v2", 1n);
  const sInit = mapPut(mapPut(new Map(), "v0", true), "v2", true);
  const acSp = mapPut(new Map(), 5n, ["v1"]);
  const fakeCall = xaAirMkInst(null, "call.rt", [[sym("imm-sym"), "rt_b_cons"]], null, null, null);
  const fakeAlloc = xaAirMkInst(null, "l.alloc", [[sym("imm-i"), 16n]], null, null, null);
  const sAfterCall = xaBeWasmSsyncStep(fakeCall, 5n, sInit, acSp, slSh);
  const sAfterAlloc = xaBeWasmSsyncStep(fakeAlloc, 5n, sInit, acSp, slSh);
  const hi512 = xaBeWasmShadowHi(mapPut(new Map(), "wo", mapPut(new Map(), "stack-kib", 512n)));
  const hi2048 = xaBeWasmShadowHi(mapPut(new Map(), "wo", mapPut(new Map(), "stack-kib", 2048n)));
  const obj = "0000000000000000000000000000000000000000000000000000000000000000";
  const eV2 = xaXifAbiEntryMk(
    "k10",
    "m1",
    "raw-f64-v2",
    [
      sym("f64"),
      sym("f64"),
      sym("f64"),
      sym("f64"),
      sym("f64"),
      sym("f64"),
      sym("f64"),
      sym("f64"),
      sym("f64"),
      sym("f64")
    ],
    [sym("f64")],
    null,
    "x86_64-linux",
    "o2",
    obj
  );
  const eMv = xaXifAbiEntryMk(
    "pair2",
    "m1",
    "raw-mv",
    [sym("i64"), sym("i64")],
    [sym("i64"), sym("i64")],
    null,
    "aarch64-linux",
    "o2",
    obj
  );
  const eBad = xaXifAbiEntryMk(
    "badk",
    "m1",
    "bogus-abi",
    [sym("val")],
    [sym("val")],
    null,
    "x86_64-linux",
    "o2",
    obj
  );
  const eBadMv = xaXifAbiEntryMk(
    "badmv",
    "m1",
    "raw-mv",
    [sym("i64")],
    [sym("i64")],
    null,
    "aarch64-linux",
    "o2",
    obj
  );
  const eBadV2 = xaXifAbiEntryMk(
    "badv2",
    "m1",
    "raw-f64-v2",
    [sym("val"), sym("val")],
    [sym("val")],
    null,
    "x86_64-linux",
    "o2",
    obj
  );
  const ok = (
    (tail(rSeq) === 1n)
      ? (
        (tail(rSim) === 4n)
          ? (
            (!((slSim.get("a") ?? null) === (slSim.get("b") ?? null)))
              ? (
                (!((slSim.get("b") ?? null) === (slSim.get("e") ?? null)))
                  ? (
                    ((sAfterCall.get("v0") ?? null) === null)
                      ? (
                        (!((sAfterCall.get("v1") ?? null) === null))
                          ? (
                            (!((sAfterCall.get("v2") ?? null) === null))
                              ? (
                                ((sAfterAlloc.get("v0") ?? null) === null)
                                  ? (
                                    ((sAfterAlloc.get("v1") ?? null) === null)
                                      ? (
                                        (!((sAfterAlloc.get("v2") ?? null) === null))
                                          ? (
                                            (hi512 === al_wrap((xaBeWasmShadowLo() + al_wrap((512n * 1024n)))))
                                              ? (
                                                (hi2048 === al_wrap((xaBeWasmShadowLo() + al_wrap((2048n * 1024n)))))
                                                  ? (
                                                    al_truthy(xaXifAbiEntryValidP(eV2))
                                                      ? (
                                                        al_truthy(xaXifAbiEntryValidP(eMv))
                                                          ? (
                                                            al_bool((!al_truthy(xaXifAbiEntryValidP(eBad)))) &&
                                                            (
                                                              al_bool((!al_truthy(xaXifAbiEntryValidP(eBadMv)))) &&
                                                              al_bool((!al_truthy(xaXifAbiEntryValidP(eBadV2))))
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
    print("[PASS] Wasm32 slot compaction (10->1, 4->4), ssync kill, stack-kib & XIF1 raw-f64-v2/raw-mv");
    return 0n;
  } else {
    print("[FAIL] xa-be-wasm-slot-compact-selftest-cli failed");
    return 1n;
  }
}

