// [Alien pure view (ts) | 172 fns, 0 structs | 0 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Local index of an SSA value in the current function (error when unknown). */
export function xaBeWasmLoc(name: unknown, fx: unknown): unknown {
  const i = ((fx.get("loc") ?? null).get(name) ?? null);
  if ((i === null)) {
    throw new Error(("xa-be-wasm: unknown SSA value " + al_str(name) + " in " + al_str((fx.get("name") ?? null))));
  } else {
    return i;
  }
}

/** Tagged word of SSA value name when it is a rematerialized constant (xa-be-wasm-kconst-map), else nil. */
export function xaBeWasmKconstOf(name: unknown, fx: unknown): unknown {
  const km = (fx.get("kconst") ?? null);
  if ((km === null)) {
    return null;
  } else {
    return (km.get(name) ?? null);
  }
}

/** Wasm valtype of an SSA value's local. */
export function xaBeWasmLvt(name: unknown, fx: unknown): unknown {
  const v = ((fx.get("lvt") ?? null).get(name) ?? null);
  if ((v === null)) {
    return 126n;
  } else {
    return v;
  }
}

/** Convert the value on the wasm stack from valtype `from` to valtype `to` (bit-preserving moves). */
export function xaBeWasmConv(from: unknown, to: unknown, acc: unknown): unknown {
  if ((from === to)) {
    return acc;
  } else if (((from === 127n) && (to === 126n))) {
    return cons(173n, acc);
  } else if (((from === 126n) && (to === 127n))) {
    return cons(167n, acc);
  } else if (((from === 126n) && (to === 124n))) {
    return cons(191n, acc);
  } else if (((from === 124n) && (to === 126n))) {
    return cons(189n, acc);
  } else if (((from === 126n) && (to === 125n))) {
    return cons(190n, cons(167n, acc));
  } else if (((from === 125n) && (to === 126n))) {
    return cons(172n, cons(188n, acc));
  } else if (((from === 127n) && (to === 125n))) {
    return cons(190n, acc);
  } else if (((from === 125n) && (to === 127n))) {
    return cons(188n, acc);
  } else if (((from === 124n) && (to === 125n))) {
    return cons(182n, acc);
  } else if (((from === 125n) && (to === 124n))) {
    return cons(187n, acc);
  } else if (((from === 127n) && (to === 124n))) {
    return cons(191n, cons(173n, acc));
  } else if (((from === 124n) && (to === 127n))) {
    return cons(167n, cons(189n, acc));
  } else {
    throw new Error(("xa-be-wasm: unsupported value conversion " + al_str(from) + " -> " + al_str(to)));
  }
}

/** Load an 8-byte cell at a data label (`i32.const addr; i64.load`). */
export function xaBeWasmLoadCell(lbl: unknown, acc: unknown): unknown {
  return xaObjWasmMem(41n, 3n, 0n, xaBeWasmAddr32(lbl, 0n, acc));
}

/** Decode an imm-f payload string into its IEEE-754 64-bit pattern. */
export function xaBeWasmFbits(a1: unknown): unknown {
  const sp = xaBeA64FloatSpecialBits(a1);
  if ((!(sp === null))) {
    return sp;
  } else if (al_truthy(xaAirHexImmP(a1))) {
    return xaBeA64ParseHexI64(a1);
  } else {
    return xaBeA64F64ToBits(f64(a1));
  }
}

/** Allocate a fresh data label with prefix through the cmod id counter, returning (lbl . mc). */
export function xaBeWasmNewLbl(pfx: unknown, mc: unknown): unknown {
  const lp = xaCmodNextId((mc.get("cmod") ?? null));
  const cm = tail(lp);
  return cons(xaObjSym(pfx, head(lp), cm), mapPut(mc, "cmod", cm));
}

/** Append one data IR record to the cmod data section held in mc. */
export function xaBeWasmEmitData(rec: unknown, mc: unknown): unknown {
  return mapPut(mc, "cmod", xaCmodEmitData(rec, (mc.get("cmod") ?? null)));
}

/** Push a boxed f64 constant (static 16-byte box object, tag 5) as an i64 val, deduplicated by raw bits. */
export function xaBeWasmStaticF64Box(bits: unknown, mc: unknown, acc: unknown): unknown {
  const fmap = (mc.get("f64-lbls") ?? null);
  const hit = ((fmap === null) ? null : (fmap.get(bits) ?? null));
  if ((!(hit === null))) {
    return cons(xaBeWasmAddr64(hit, 5n, acc), mc);
  } else {
    const lp = xaBeWasmNewLbl("xbw_df64_", mc);
    const lbl = head(lp);
    const mc1 = (() => {
      const __th_1 = tail(lp);
      const __th_2 = xaBeWasmEmitData([50n], __th_1);
      const __th_3 = xaBeWasmEmitData([0n, lbl], __th_2);
      const __th_4 = xaBeWasmEmitData([46n, 4312n], __th_3);
      return xaBeWasmEmitData([46n, bits], __th_4);
    })();
    const mc2 = ((fmap === null) ? mc1 : mapPut(mc1, "f64-lbls", mapPut(fmap, bits, lbl)));
    return cons(xaBeWasmAddr64(lbl, 5n, acc), mc2);
  }
}

/** Push a static string object pointer (tag 2), using the empty-string singleton for "". */
export function xaBeWasmStrConst(s: unknown, mc: unknown, acc: unknown): unknown {
  if ((al_len(s) === 0n)) {
    return cons(xaBeWasmLoadCell("rt_val_empty_str", acc), mc);
  } else {
    const pr = xaCmodInternStr(s, (mc.get("cmod") ?? null));
    const cm = tail(pr);
    const lbl = xaObjSym("xstr_", head(pr), cm);
    return cons(xaBeWasmAddr64(lbl, 2n, acc), mapPut(mc, "cmod", cm));
  }
}

/** Push an interned symbol value (loaded from its startup-initialized xsym_ slot, or rt_val_t for t). */
export function xaBeWasmSymConst(s: unknown, mc: unknown, acc: unknown): unknown {
  const low = stringDowncase(s);
  if (al_equal(low, "t")) {
    return cons(xaBeWasmLoadCell("rt_val_t", acc), mc);
  } else {
    const pr = xaCmodInternSym(low, (mc.get("cmod") ?? null));
    const cm = tail(pr);
    const lbl = xaObjSym("xsym_", head(pr), cm);
    return cons(xaBeWasmLoadCell(lbl, acc), mapPut(mc, "cmod", cm));
  }
}

/** Push an integer as a tagged val: inline fixnum or a startup-parsed BigInt slot. */
export function xaBeWasmIntVal(n: unknown, mc: unknown, acc: unknown): unknown {
  if (al_truthy(xaBeA64FixnumFits(n))) {
    return cons(xaObjWasmI64Const((n * 8n), acc), mc);
  } else {
    const pr = xaCmodInternBig(numberToString(n), (mc.get("cmod") ?? null));
    const cm = tail(pr);
    const lbl = xaObjSym("xbig_", head(pr), cm);
    return cons(xaBeWasmLoadCell(lbl, acc), mapPut(mc, "cmod", cm));
  }
}

/** Push a static typed-vector object (u8/i32/i64) built from payload as a tagged val. */
export function xaBeWasmTvecConst(kind: unknown, payload: unknown, mc: unknown, acc: unknown): unknown {
  const lp = xaBeWasmNewLbl("xbw_dtv_", mc);
  const lbl = head(lp);
  const xs = ((payload === null) ? null : xaBeA64VecToList(payload));
  const n = xaListLen(xs);
  const knum = (al_equal(kind, "u8-vec") ? 248n : (al_equal(kind, "i32-vec") ? 184n : 136n));
  const eb = (al_equal(kind, "u8-vec") ? 1n : (al_equal(kind, "i32-vec") ? 4n : 8n));
  const aligned = xaBeA64AlignUp((16n + (n * eb)), 8n);
  const hdr = (knum + (aligned * 256n));
  const mc1 = (() => {
    const __th_1 = tail(lp);
    const __th_2 = xaBeWasmEmitData([50n], __th_1);
    const __th_3 = xaBeWasmEmitData([0n, lbl], __th_2);
    const __th_4 = xaBeWasmEmitData([46n, hdr], __th_3);
    return xaBeWasmEmitData([46n, n], __th_4);
  })();
  const cm = (mc1.get("cmod") ?? null);
  const cm2 = (al_equal(kind, "u8-vec") ? xaBeA64EmitByteListData(xs, cm) : (al_equal(kind, "i32-vec") ? xaBeA64EmitI32ListData(xs, cm) : xaBeA64EmitI64ListData(xs, cm)));
  return cons(xaBeWasmAddr64(lbl, 5n, acc), mapPut(mc1, "cmod", cm2));
}

/** Push the value of a (data LABEL) operand according to its data-map kind (port of the AArch64 kit's rules). */
export function xaBeWasmDataConst(lbl: unknown, boxed: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const dm = (fx.get("dm") ?? null);
  const entry = ((dm === null) ? null : (dm.get(lbl) ?? null));
  if ((entry === null)) {
    throw new Error(("unsupported on wasm32: unresolved AIR data label " + al_str(lbl)));
  } else {
    const kind = nth(0n, entry);
    const payload = nth(1n, entry);
    if (al_equal(kind, "string")) {
      return xaBeWasmStrConst(payload, mc, acc);
    } else if (al_equal(kind, "bytes")) {
      if (stringp(payload)) {
        return xaBeWasmStrConst(payload, mc, acc);
      } else {
        return xaBeWasmStrConst(xaBeWasmBytesToStr(xaBeA64VecToList(payload), null), mc, acc);
      }
    } else if (al_equal(kind, "raw")) {
      if (numberp(payload)) {
        return cons(xaObjWasmI64Const(payload, acc), mc);
      } else if ((stringp(payload) || pairp(payload) || vecp(payload))) {
        const rmap = (mc.get("raw-lbls") ?? null);
        const rkey = ((rmap === null) ? null : ((al_truthy((fx.get("rt-p") ?? null)) ? "r:" : "u:") + al_str(lbl)));
        const hit = ((rkey === null) ? null : (rmap.get(rkey) ?? null));
        if ((!(hit === null))) {
          if (al_equal(head(hit), payload)) {
            return cons(xaBeWasmAddr64(tail(hit), 0n, acc), mc);
          } else {
            throw new Error(("xa-be-wasm: conflicting raw data payload for label " + rkey));
          }
        } else {
          const lp = xaBeWasmNewLbl("xbw_dr_", mc);
          const l2 = head(lp);
          const mc1 = tail(lp);
          const mc2 = (
            stringp(payload)
              ? mapPut(mc1, "cmod", xaBeA64EmitRawStrData(l2, payload, (mc1.get("cmod") ?? null)))
              : (() => {
                const m1 = (() => {
                  const __th_1 = mc1;
                  const __th_2 = xaBeWasmEmitData([50n], __th_1);
                  return xaBeWasmEmitData([0n, l2], __th_2);
                })();
                const cm = xaBeA64EmitByteListData(xaBeA64VecToList(payload), (m1.get("cmod") ?? null));
                return mapPut(m1, "cmod", cm);
              })()
          );
          const mc3 = ((rkey === null) ? mc2 : mapPut(mc2, "raw-lbls", mapPut(rmap, rkey, cons(payload, l2))));
          return cons(xaBeWasmAddr64(l2, 0n, acc), mc3);
        }
      } else {
        return cons(xaObjWasmI64Const(0n, acc), mc);
      }
    } else if (al_equal(kind, "symbol")) {
      return xaBeWasmSymConst(al_str(payload), mc, acc);
    } else if (al_equal(kind, "bigint")) {
      const dec = (stringp(payload) ? payload : numberToString(payload));
      const pr = xaCmodInternBig(dec, (mc.get("cmod") ?? null));
      const cm = tail(pr);
      return cons(xaBeWasmLoadCell(xaObjSym("xbig_", head(pr), cm), acc), mapPut(mc, "cmod", cm));
    } else if (al_equal(kind, "f64")) {
      const bits = xaBeWasmFbits((f64p(payload) ? f64ToStr(payload) : al_str(payload)));
      if (al_truthy(boxed)) {
        return xaBeWasmStaticF64Box(bits, mc, acc);
      } else {
        return cons(xaObjWasmI64Const(bits, acc), mc);
      }
    } else if ((al_equal(kind, "u8-vec") || al_equal(kind, "i32-vec") || al_equal(kind, "i64-vec"))) {
      return xaBeWasmTvecConst(kind, payload, mc, acc);
    } else if ((al_equal(kind, "pair") || al_equal(kind, "vec") || al_equal(kind, "map"))) {
      const pr = xaBeA64DataQuote(kind, lbl, payload, (mc.get("cmod") ?? null));
      const cm = tail(pr);
      return cons(xaBeWasmLoadCell(xaObjSym("xq_", head(pr), cm), acc), mapPut(mc, "cmod", cm));
    } else {
      return cons(xaObjWasmI64Const(7n, acc), mc);
    }
  }
}

/** Convert a list of byte integers into a byte string. */
export function xaBeWasmBytesToStr(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaBeWasmBytesToStr(tail(xs), cons(bytesByte(head(xs)), acc));
  }
}

/**
 * Push operand `op` converted to valtype `want` (126/127/124/125/123); `boxed` selects val immediates
 * (fixnum ints, boxed floats) as for h.const. Returns (acc . mc).
 */
export function xaBeWasmOp(op: unknown, want: unknown, boxed: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const tag = xaAirVOpTag(op);
  const a1 = xaAirVOpArg1(op);
  if (al_eq(tag, sym("var"))) {
    const tr = xaBeWasmTreeOf(a1, fx);
    if ((!(tr === null))) {
      return xaBeWasmEmitTree(tr, want, fx, mc, acc);
    } else {
      const kw = xaBeWasmKconstOf(a1, fx);
      if ((!(kw === null))) {
        return cons(xaBeWasmConv(126n, want, xaObjWasmI64Const(kw, acc)), mc);
      } else {
        const srm = (fx.get("slot-res") ?? null);
        const sk = ((srm === null) ? null : (srm.get(a1) ?? null));
        if ((!(sk === null))) {
          const rm = (fx.get("rslot-m") ?? null);
          const rf = ((rm === null) ? null : (rm.get(sk) ?? null));
          return cons(
            xaBeWasmConv(126n, want, (
              (!(rf === null))
                ? xaObjWasmCall(rf, acc)
                : xaObjWasmMem(41n, 3n, al_wrap((8n * sk)), xaObjWasmLocalGet((fx.get("tsb") ?? null), acc))
            )),
            mc
          );
        } else {
          return cons(xaBeWasmConv(xaBeWasmLvt(a1, fx), want, xaObjWasmLocalGet(xaBeWasmLoc(a1, fx), acc)), mc);
        }
      }
    }
  } else if (al_eq(tag, sym("imm-i"))) {
    if (al_truthy(boxed)) {
      const r = xaBeWasmIntVal(a1, mc, acc);
      return cons(xaBeWasmConv(126n, want, head(r)), tail(r));
    } else if ((want === 127n)) {
      return cons(xaObjWasmI32Const(a1, acc), mc);
    } else if ((want === 124n)) {
      return cons(xaObjWasmF64ConstBits(xaBeA64F64ToBits(f64(a1)), acc), mc);
    } else if ((want === 125n)) {
      return cons(cons(182n, xaObjWasmF64ConstBits(xaBeA64F64ToBits(f64(a1)), acc)), mc);
    } else {
      return cons(xaObjWasmI64Const(a1, acc), mc);
    }
  } else if (al_eq(tag, sym("imm-f"))) {
    const bits = xaBeWasmFbits(a1);
    if (al_truthy(boxed)) {
      const r = xaBeWasmStaticF64Box(bits, mc, acc);
      return cons(xaBeWasmConv(126n, want, head(r)), tail(r));
    } else if ((want === 124n)) {
      return cons(xaObjWasmF64ConstBits(bits, acc), mc);
    } else if ((want === 125n)) {
      const fb = xaBeWasmF32ExactBits(bits);
      return cons(
        ((fb === null) ? cons(182n, xaObjWasmF64ConstBits(bits, acc)) : xaObjWasmF32ConstBits(fb, acc)),
        mc
      );
    } else if ((want === 127n)) {
      return cons(xaObjWasmI32Const(al_mod(bits, 4294967296n), acc), mc);
    } else {
      return cons(xaObjWasmI64Const(bits, acc), mc);
    }
  } else if (al_eq(tag, sym("imm-nil"))) {
    return cons(xaBeWasmConv(126n, want, xaObjWasmI64Const(7n, acc)), mc);
  } else if (al_eq(tag, sym("imm-t"))) {
    return cons(xaBeWasmConv(126n, want, xaBeWasmLoadCell("rt_val_t", acc)), mc);
  } else if (al_eq(tag, sym("imm-sym"))) {
    const r = xaBeWasmSymConst(al_str(a1), mc, acc);
    return cons(xaBeWasmConv(126n, want, head(r)), tail(r));
  } else if (al_eq(tag, sym("imm-str"))) {
    const r = xaBeWasmStrConst(a1, mc, acc);
    return cons(xaBeWasmConv(126n, want, head(r)), tail(r));
  } else if (al_eq(tag, sym("imm-data"))) {
    const r = xaBeWasmDataConst(a1, boxed, fx, mc, acc);
    return cons(xaBeWasmConv(126n, want, head(r)), tail(r));
  } else {
    throw new Error(("xa-be-wasm: unsupported operand " + al_str(op)));
  }
}

/** Push a list of operands converted to the given valtype list (raw immediates). */
export function xaBeWasmOps(ops: unknown, wants: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return cons(acc, mc);
  } else if ((wants === null)) {
    throw new Error(("xa-be-wasm: too many call arguments in " + al_str((fx.get("name") ?? null))));
  } else {
    const r = xaBeWasmOp(head(ops), head(wants), null, fx, mc, acc);
    return xaBeWasmOps(tail(ops), tail(wants), fx, tail(r), head(r));
  }
}

/** Store the i64/f64/... value on the stack (valtype `from`) into SSA destination `name` (or its shadow slot when slot-resident). */
export function xaBeWasmSet(name: unknown, from: unknown, fx: unknown, acc: unknown): unknown {
  const srm = (fx.get("slot-res") ?? null);
  const sk = ((srm === null) ? null : (srm.get(name) ?? null));
  if ((!(sk === null))) {
    const wm = (fx.get("wslot-m") ?? null);
    const wf = ((wm === null) ? null : (wm.get(sk) ?? null));
    const a0 = xaBeWasmConv(from, 126n, acc);
    if ((!(wf === null))) {
      return xaObjWasmCall(wf, a0);
    } else {
      const ta = (fx.get("ta") ?? null);
      const __th_1 = a0;
      const __th_2 = xaObjWasmLocalSet(ta, __th_1);
      const __th_3 = xaObjWasmLocalGet((fx.get("tsb") ?? null), __th_2);
      const __th_4 = xaObjWasmLocalGet(ta, __th_3);
      return xaObjWasmMem(55n, 3n, al_wrap((8n * sk)), __th_4);
    }
  } else {
    return xaObjWasmLocalSet(xaBeWasmLoc(name, fx), xaBeWasmConv(from, xaBeWasmLvt(name, fx), acc));
  }
}

/** Sign-extend the i64 on the stack to the canonical form of a narrow integer type (no-op for 64-bit types). */
export function xaBeWasmWrap(ty: unknown, acc: unknown): unknown {
  if (al_equal(ty, "i8")) {
    return cons(194n, acc);
  } else if (al_equal(ty, "i16")) {
    return cons(195n, acc);
  } else if (al_equal(ty, "i32")) {
    return cons(196n, acc);
  } else {
    return acc;
  }
}

/** Byte mask for zero-extending a narrow source type (nil for 64-bit types). */
export function xaBeWasmZmask(ty: unknown): unknown {
  if (al_equal(ty, "i8")) {
    return 255n;
  } else if (al_equal(ty, "i16")) {
    return 65535n;
  } else if (al_equal(ty, "i32")) {
    return 4294967295n;
  } else {
    return null;
  }
}

/** Byte span of one load or store of AIR memory type ty (i8/b1 1, i16 2, i32/f32 4, vec 16, else 8). */
export function xaBeWasmMemWidth(ty: unknown): unknown {
  if ((al_equal(ty, "i8") || al_equal(ty, "b1"))) {
    return 1n;
  } else if (al_equal(ty, "i16")) {
    return 2n;
  } else if ((al_equal(ty, "i32") || al_equal(ty, "f32"))) {
    return 4n;
  } else if (al_equal(ty, "vec")) {
    return 16n;
  } else {
    return 8n;
  }
}

/** Name of the outlined bounds-check helper for access width nb, or nil. */
export function xaBeWasmChkStub(nb: unknown): unknown {
  if ((nb === 1n)) {
    return "__wasm_chk1";
  } else if ((nb === 2n)) {
    return "__wasm_chk2";
  } else if ((nb === 4n)) {
    return "__wasm_chk4";
  } else if ((nb === 8n)) {
    return "__wasm_chk8";
  } else if ((nb === 16n)) {
    return "__wasm_chk16";
  } else {
    return null;
  }
}

/**
 * Turn the i64 address on the stack into a bounds-checked i32 address for an access of nb bytes. Calls the low-index
 * outlined `__wasm_chkN` helper when present, falling back to inline checking for custom widths or unit fixtures.
 */
export function xaBeWasmChkAddr(nb: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const snm = xaBeWasmChkStub(nb);
  const info = ((snm === null) ? null : xaBeWasmFnInfo(snm, mc));
  if ((!(info === null))) {
    return xaObjWasmCall(nth(0n, info), acc);
  } else {
    const ta = (fx.get("ta") ?? null);
    const lim = xaBeWasmGLim(nb);
    const __th_1 = acc;
    const __th_2 = xaObjWasmLocalTee(ta, __th_1);
    const __th_3 = xaObjWasmI64Const(4096n, __th_2);
    const __th_4 = xaObjWasmOp(125n, __th_3);
    const __th_5 = xaBeWasmChkLimit(nb, lim, __th_4);
    const __th_6 = xaBeWasmOobBr(__th_5);
    const __th_7 = xaObjWasmLocalGet(ta, __th_6);
    return xaObjWasmOp(167n, __th_7);
  }
}

/**
 * Biased form of xa-be-wasm-chk-addr: the i64 on the stack is already addr - 4096, and the checked i32 it leaves
 * is that biased value, so the access adds 4096 back through its memarg offset (xa-be-wasm-moff).
 */
export function xaBeWasmChkAddrB(nb: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const ta = (fx.get("ta") ?? null);
  const __th_1 = acc;
  const __th_2 = xaObjWasmLocalTee(ta, __th_1);
  const __th_3 = xaBeWasmChkLimit(nb, xaBeWasmGLim(nb), __th_2);
  const __th_4 = xaBeWasmOobBr(__th_3);
  const __th_5 = xaObjWasmLocalGet(ta, __th_4);
  return xaObjWasmOp(167n, __th_5);
}

/**
 * Does a load or store with offset operand off use the biased address form? Only a nonzero immediate offset folds
 * the -4096 bias into its own constant for free; the access then carries memarg offset 4096.
 */
export function xaBeWasmBiasP(off: unknown): unknown {
  return (al_eq(xaAirVOpTag(off), sym("imm-i")) && al_bool((!(xaAirVOpArg1(off) === 0n))));
}

/** Memarg offset of a load or store addressed by xa-be-wasm-addr-b / xa-be-wasm-addrx-b with offset operand off. */
export function xaBeWasmMoff(off: unknown): unknown {
  if (al_truthy(xaBeWasmBiasP(off))) {
    return 4096n;
  } else {
    return 0n;
  }
}

/** Compare addr - 4096 (on the stack) against the nb-byte access limit, from global lim when present. */
export function xaBeWasmChkLimit(nb: unknown, lim: unknown, acc: unknown): unknown {
  if ((lim === null)) {
    return xaBeWasmChkSpan(nb, xaObjWasmGlobalGet(xaBeWasmGMemlim(), acc));
  } else {
    return xaObjWasmOp(86n, xaObjWasmGlobalGet(lim, acc));
  }
}

/**
 * Branch to the function's shared memory-fault trap block (rt_wasm_oob_trap) when the i32 on the stack is nonzero:
 * a `(tbr)` placeholder that xa-obj-wasm-pp-body turns into `br_if` once the body's nesting depth is known.
 */
export function xaBeWasmOobBr(acc: unknown): unknown {
  return cons([sym("tbr")], acc);
}

/**
 * Finish the bounds compare of xa-be-wasm-chk-addr ($memlim4k is on the stack above addr - 4096): a one-byte access
 * traps on (addr - 4096) >=u $memlim4k, a wider one on (addr - 4096) >u ($memlim4k - nb).
 */
export function xaBeWasmChkSpan(nb: unknown, acc: unknown): unknown {
  if ((nb <= 1n)) {
    return xaObjWasmOp(90n, acc);
  } else {
    const __th_1 = acc;
    const __th_2 = xaObjWasmI64Const(nb, __th_1);
    const __th_3 = xaObjWasmOp(125n, __th_2);
    return xaObjWasmOp(86n, __th_3);
  }
}

/**
 * Raise the memory-fault error unless [ta, ta + n) stays inside linear memory, given that xa-be-wasm-chk-addr has just
 * accepted ta and the i64 local n holds a count already known to be <= $memlim4k (so the sum cannot wrap).
 */
export function xaBeWasmChkRange(n: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaObjWasmLocalGet((fx.get("ta") ?? null), __th_1);
  const __th_3 = xaObjWasmI64Const(4096n, __th_2);
  const __th_4 = xaObjWasmOp(125n, __th_3);
  const __th_5 = xaObjWasmLocalGet(n, __th_4);
  const __th_6 = xaObjWasmOp(124n, __th_5);
  const __th_7 = xaObjWasmGlobalGet(xaBeWasmGMemlim(), __th_6);
  const __th_8 = xaObjWasmOp(86n, __th_7);
  return xaBeWasmOobBr(__th_8);
}

/** Push the i32 address base + off (both operands, off typically immediate), checked for an nb-byte access. */
export function xaBeWasmAddr(base: unknown, off: unknown, nb: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const r0 = xaBeWasmOp(base, 126n, null, fx, mc, acc);
  const r1 = (
    (al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))
      ? r0
      : (() => {
        const r = xaBeWasmOp(off, 126n, null, fx, tail(r0), head(r0));
        return cons(cons(124n, head(r)), tail(r));
      })()
  );
  return cons(xaBeWasmChkAddr(nb, fx, tail(r1), head(r1)), tail(r1));
}

/** Fold 1..4096 into a SIMD memarg: a passing biased check proves base did not wrap and fits wasm32. */
export function xaBeWasmVmemAddr(base: unknown, off: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const k = (al_eq(xaAirVOpTag(off), sym("imm-i")) ? xaAirVOpArg1(off) : 0n);
  const info = xaBeWasmFnInfo("__wasm_chk16_off", mc);
  if (((!(info === null)) && (1n <= k) && (k <= 4096n))) {
    const r = xaBeWasmOp(base, 126n, null, fx, mc, acc);
    return [xaObjWasmCall(nth(0n, info), xaObjWasmI64Const((4096n - k), head(r))), tail(r), k];
  } else {
    const r = xaBeWasmAddr(base, off, 16n, fx, mc, acc);
    return [head(r), tail(r), 0n];
  }
}

/**
 * Load/store addressing: like xa-be-wasm-addr, but a nonzero immediate offset k is pushed as k - 4096 and checked
 * biased (xa-be-wasm-chk-addr-b), saving the separate bias subtraction; pair with memarg offset xa-be-wasm-moff.
 */
export function xaBeWasmAddrB(base: unknown, off: unknown, nb: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  if (al_truthy(xaBeWasmBiasP(off))) {
    const r0 = xaBeWasmOp(base, 126n, null, fx, mc, acc);
    return cons(
      xaBeWasmChkAddrB(nb, fx, tail(r0), cons(124n, xaObjWasmI64Const((xaAirVOpArg1(off) - 4096n), head(r0)))),
      tail(r0)
    );
  } else {
    return xaBeWasmAddr(base, off, nb, fx, mc, acc);
  }
}

/** Indexed form of xa-be-wasm-addr-b: base + idx*scale + off (a zero immediate offset adds nothing). */
export function xaBeWasmAddrxB(base: unknown, idx: unknown, scale: unknown, off: unknown, nb: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const r0 = xaBeWasmOp(base, 126n, null, fx, mc, acc);
  const r1 = xaBeWasmOp(idx, 126n, null, fx, tail(r0), head(r0));
  const r2 = xaBeWasmOp(scale, 126n, null, fx, tail(r1), head(r1));
  const a2 = cons(124n, cons(126n, head(r2)));
  if (al_truthy(xaBeWasmBiasP(off))) {
    return cons(
      xaBeWasmChkAddrB(nb, fx, tail(r2), cons(124n, xaObjWasmI64Const((xaAirVOpArg1(off) - 4096n), a2))),
      tail(r2)
    );
  } else if (al_eq(xaAirVOpTag(off), sym("imm-i"))) {
    return cons(xaBeWasmChkAddr(nb, fx, tail(r2), a2), tail(r2));
  } else {
    const r3 = xaBeWasmOp(off, 126n, null, fx, tail(r2), a2);
    return cons(xaBeWasmChkAddr(nb, fx, tail(r3), cons(124n, head(r3))), tail(r3));
  }
}

/** Push the i32 address base + idx*scale + off, checked for an nb-byte access (skips `* 1` and `+ 0`). */
export function xaBeWasmAddrx(base: unknown, idx: unknown, scale: unknown, off: unknown, nb: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const r0 = xaBeWasmOp(base, 126n, null, fx, mc, acc);
  const r1 = xaBeWasmOp(idx, 126n, null, fx, tail(r0), head(r0));
  const sk = (al_eq(xaAirVOpTag(scale), sym("imm-i")) ? xaAirVOpArg1(scale) : 0n);
  const r2 = ((sk === 1n) ? r1 : ((sk === 2n) ? cons(cons(134n, xaObjWasmI64Const(1n, head(r1))), tail(r1)) : ((sk === 4n) ? cons(cons(134n, xaObjWasmI64Const(2n, head(r1))), tail(r1)) : ((sk === 8n) ? cons(cons(134n, xaObjWasmI64Const(3n, head(r1))), tail(r1)) : (() => {
    const rs = xaBeWasmOp(scale, 126n, null, fx, tail(r1), head(r1));
    return cons(cons(126n, head(rs)), tail(rs));
  })()))));
  const a2 = cons(124n, head(r2));
  const r3 = (
    (al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))
      ? cons(a2, tail(r2))
      : (() => {
        const ro = xaBeWasmOp(off, 126n, null, fx, tail(r2), a2);
        return cons(cons(124n, head(ro)), tail(ro));
      })()
  );
  return cons(xaBeWasmChkAddr(nb, fx, tail(r3), head(r3)), tail(r3));
}

/** Emit a typed load from the i32 address on the stack, leaving the value in its natural valtype. */
export function xaBeWasmLoadTy(ty: unknown, acc: unknown): unknown {
  return xaBeWasmLoadTyO(ty, 0n, acc);
}

/** xa-be-wasm-load-ty with static memarg offset mo. */
export function xaBeWasmLoadTyO(ty: unknown, mo: unknown, acc: unknown): unknown {
  if (al_equal(ty, "f64")) {
    return xaObjWasmMem(43n, 3n, mo, acc);
  } else if (al_equal(ty, "f32")) {
    return xaObjWasmMem(42n, 2n, mo, acc);
  } else if (al_equal(ty, "i32")) {
    return xaObjWasmMem(52n, 2n, mo, acc);
  } else if (al_equal(ty, "i16")) {
    return xaObjWasmMem(50n, 1n, mo, acc);
  } else if (al_equal(ty, "i8")) {
    return xaObjWasmMem(48n, 0n, mo, acc);
  } else if (al_equal(ty, "b1")) {
    const __th_1 = acc;
    const __th_2 = xaObjWasmMem(45n, 0n, mo, __th_1);
    const __th_3 = xaObjWasmI32Const(0n, __th_2);
    return xaObjWasmOp(71n, __th_3);
  } else if (al_equal(ty, "vec")) {
    return xaObjWasmUleb(mo, xaObjWasmUleb(4n, xaObjWasmUleb(0n, cons(253n, acc))));
  } else {
    return xaObjWasmMem(41n, 3n, mo, acc);
  }
}

/** Emit a typed store of (i32 address, value) on the stack. */
export function xaBeWasmStoreTy(ty: unknown, acc: unknown): unknown {
  return xaBeWasmStoreTyO(ty, 0n, acc);
}

/** xa-be-wasm-store-ty with static memarg offset mo. */
export function xaBeWasmStoreTyO(ty: unknown, mo: unknown, acc: unknown): unknown {
  if (al_equal(ty, "f64")) {
    return xaObjWasmMem(57n, 3n, mo, acc);
  } else if (al_equal(ty, "f32")) {
    return xaObjWasmMem(56n, 2n, mo, acc);
  } else if (al_equal(ty, "i32")) {
    return xaObjWasmMem(62n, 2n, mo, acc);
  } else if (al_equal(ty, "i16")) {
    return xaObjWasmMem(61n, 1n, mo, acc);
  } else if (al_equal(ty, "i8")) {
    return xaObjWasmMem(60n, 0n, mo, acc);
  } else if (al_equal(ty, "b1")) {
    return xaObjWasmMem(58n, 0n, mo, acc);
  } else if (al_equal(ty, "vec")) {
    return xaObjWasmUleb(mo, xaObjWasmUleb(4n, xaObjWasmUleb(11n, cons(253n, acc))));
  } else {
    return xaObjWasmMem(55n, 3n, mo, acc);
  }
}

/** Valtype produced by xa-be-wasm-load-ty for an AIR memory type. */
export function xaBeWasmMemVt(ty: unknown): unknown {
  if (al_equal(ty, "f64")) {
    return 124n;
  } else if (al_equal(ty, "f32")) {
    return 125n;
  } else if (al_equal(ty, "b1")) {
    return 127n;
  } else if (al_equal(ty, "vec")) {
    return 123n;
  } else {
    return 126n;
  }
}

/** Extract the AIR type name of an (imm-type T) first operand, or nil. */
export function xaBeWasmImmType(args: unknown): unknown {
  if ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")))) {
    return xaBeWasmTyname(xaAirVOpArg1(head(args)));
  } else {
    return null;
  }
}

/** Look up a callable function's record (idx param-air-types ret-air-types var-results-p) by AIR name. */
export function xaBeWasmFnInfo(name: unknown, mc: unknown): unknown {
  return ((mc.get("fns") ?? null).get(name) ?? null);
}

/** Allocate (or reuse) the table slot of the closure thunk for function `name`, returning (slot . mc). */
export function xaBeWasmThunkSlot(name: unknown, mc: unknown): unknown {
  const hit = ((mc.get("thunks") ?? null).get(name) ?? null);
  if ((!(hit === null))) {
    return cons(hit, mc);
  } else if ((xaBeWasmFnInfo(name, mc) === null)) {
    throw new Error(("xa-be-wasm: address of unknown function " + al_str(name)));
  } else {
    const k = al_wrap(((mc.get("nthunk") ?? null) + 1n));
    return cons(
      k,
      (() => {
        const __th_1 = mc;
        const __th_2 = xaBeWasmMput("nthunk", k, __th_1);
        const __th_3 = xaBeWasmMput("thunks", mapPut((mc.get("thunks") ?? null), name, k), __th_2);
        return xaBeWasmMput("thunk-ord", cons(name, (mc.get("thunk-ord") ?? null)), __th_3);
      })()
    );
  }
}

/** Resolve a code label (xfn_N / runtime routine label) to its AIR function name, or nil for data labels. */
export function xaBeWasmCodeLblName(lbl: unknown, mc: unknown): unknown {
  const nm = ((mc.get("lbl2name") ?? null).get(lbl) ?? null);
  if ((!(nm === null))) {
    return nm;
  } else if ((!(xaBeWasmFnInfo(lbl, mc) === null))) {
    return lbl;
  } else {
    return null;
  }
}

/** Spill the given val names to their shadow slots (skipping slot-resident vals, already written on definition). */
export function xaBeWasmSpill(names: unknown, fx: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const nm = head(names);
    const srm = (fx.get("slot-res") ?? null);
    if (((!(srm === null)) && (!((srm.get(nm) ?? null) === null)))) {
      return xaBeWasmSpill(tail(names), fx, acc);
    } else {
      const k = ((fx.get("slots") ?? null).get(nm) ?? null);
      const wm = (fx.get("wslot-m") ?? null);
      const wf = ((wm === null) ? null : (wm.get(k) ?? null));
      return xaBeWasmSpill(tail(names), fx, (
        (!(wf === null))
          ? xaObjWasmCall(wf, xaObjWasmLocalGet(xaBeWasmLoc(nm, fx), acc))
          : (() => {
            const __th_1 = acc;
            const __th_2 = xaObjWasmLocalGet((fx.get("tsb") ?? null), __th_1);
            const __th_3 = xaObjWasmLocalGet(xaBeWasmLoc(nm, fx), __th_2);
            return xaObjWasmMem(55n, 3n, al_wrap((8n * k)), __th_3);
          })()
      ));
    }
  }
}

/** Reload the given val names from their shadow slots (skipping slot-resident vals, always read directly from their slot). */
export function xaBeWasmReload(names: unknown, fx: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const nm = head(names);
    const srm = (fx.get("slot-res") ?? null);
    if (((!(srm === null)) && (!((srm.get(nm) ?? null) === null)))) {
      return xaBeWasmReload(tail(names), fx, acc);
    } else {
      const k = ((fx.get("slots") ?? null).get(nm) ?? null);
      const rm = (fx.get("rslot-m") ?? null);
      const rf = ((rm === null) ? null : (rm.get(k) ?? null));
      return xaBeWasmReload(tail(names), fx, (
        (!(rf === null))
          ? xaObjWasmLocalSet(xaBeWasmLoc(nm, fx), xaObjWasmCall(rf, acc))
          : (() => {
            const __th_1 = acc;
            const __th_2 = xaObjWasmLocalGet((fx.get("tsb") ?? null), __th_1);
            const __th_3 = xaObjWasmMem(41n, 3n, al_wrap((8n * k)), __th_2);
            return xaObjWasmLocalSet(xaBeWasmLoc(nm, fx), __th_3);
          })()
      ));
    }
  }
}

/** Reload non-skipped, non-slot-resident val names live across safepoint `(bi, ii)` from their shadow slots. */
export function xaBeWasmReloadAt(bi: unknown, ii: unknown, names: unknown, fx: unknown, acc: unknown): unknown {
  const rs = (fx.get("rskip") ?? null);
  const sk = ((rs === null) ? null : (rs.get(al_wrap((al_wrap((bi * 100000n)) + ii))) ?? null));
  return xaBeWasmReload(((sk === null) ? names : xaBeWasmSsyncDrop(names, sk, null)), fx, acc);
}

/** True when at least one name in `names` is NOT slot-resident (needs local spill/reload around a safepoint). */
export function xaBeWasmAnyLocalValP(names: unknown, fx: unknown): unknown {
  const srm = (fx.get("slot-res") ?? null);
  return xaBeWasmAnyLocalValLoop(names, srm);
}

/** Tail-recursive check of xa-be-wasm-any-local-val-p. */
export function xaBeWasmAnyLocalValLoop(names: unknown, srm: unknown): unknown {
  if ((names === null)) {
    return null;
  } else if (((srm === null) || ((srm.get(head(names)) ?? null) === null))) {
    return true;
  } else {
    return xaBeWasmAnyLocalValLoop(tail(names), srm);
  }
}

/** Val names live across the safepoint at (bi, ii). */
export function xaBeWasmAcross(bi: unknown, ii: unknown, fx: unknown): unknown {
  return ((fx.get("across") ?? null).get(al_wrap((al_wrap((bi * 100000n)) + ii))) ?? null);
}

/**
 * The names of xs to spill at safepoint (bi, ii): those whose slot does not already hold their current local value
 * on every path there (xa-be-wasm-ssync-skip), in order.
 */
export function xaBeWasmUnsynced(bi: unknown, ii: unknown, xs: unknown, fx: unknown): unknown {
  const sk = ((fx.get("ssync") ?? null).get(al_wrap((al_wrap((bi * 100000n)) + ii))) ?? null);
  if ((sk === null)) {
    return xs;
  } else {
    return xaBeWasmSsyncDrop(xs, sk, null);
  }
}

/** Names of xs that set map sk does not hold, in order. */
export function xaBeWasmSsyncDrop(xs: unknown, sk: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (((sk.get(head(xs)) ?? null) === null)) {
    return xaBeWasmSsyncDrop(tail(xs), sk, cons(head(xs), acc));
  } else {
    return xaBeWasmSsyncDrop(tail(xs), sk, acc);
  }
}

/** Store each operand (as an i64 word) into consecutive stage slots starting at frame slot K. */
export function xaBeWasmStage(args: unknown, j: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(acc, mc);
  } else {
    const a0 = xaObjWasmLocalGet((fx.get("tsb") ?? null), acc);
    const r = xaBeWasmOp(head(args), 126n, null, fx, mc, a0);
    const a1 = xaObjWasmMem(55n, 3n, al_wrap((8n * al_wrap(((fx.get("K") ?? null) + j)))), head(r));
    return xaBeWasmStage(tail(args), al_wrap((j + 1n)), fx, tail(r), a1);
  }
}

/** Push the i32 argv pointer of the stage area. */
export function xaBeWasmArgv32(fx: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaObjWasmLocalGet((fx.get("tsb") ?? null), __th_1);
  const __th_3 = xaObjWasmI32Const(al_wrap((8n * (fx.get("K") ?? null))), __th_2);
  return xaObjWasmOp(106n, __th_3);
}

/** Clear expired stage roots after their consumer returns, without disturbing the primary result. */
export function xaBeWasmClearStage(n: unknown, fx: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    const __th_1 = acc;
    const __th_2 = xaBeWasmArgv32(fx, __th_1);
    const __th_3 = xaObjWasmI32Const(0n, __th_2);
    const __th_4 = xaObjWasmI32Const(al_wrap((n * 8n)), __th_3);
    return xaObjWasmMemoryFill(__th_4);
  }
}

/** Store received results: primary (valtype pvt, or none) into dst 0, extras from $mv globals. */
export function xaBeWasmRecv(dsts: unknown, pvt: unknown, fixedN: unknown, fx: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    if ((pvt === null)) {
      return acc;
    } else {
      return xaObjWasmDrop(acc);
    }
  } else {
    const a0 = (
      (pvt === null)
        ? xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, xaObjWasmI64Const(7n, acc))
        : xaBeWasmSet(xaAirVDstName(head(dsts)), pvt, fx, acc)
    );
    return xaBeWasmRecvExtra(tail(dsts), 1n, fixedN, fx, a0);
  }
}

/** Receive extra results k.. from $mv_k (guarded by $mvn unless the callee has a fixed result count > k). */
export function xaBeWasmRecvExtra(dsts: unknown, k: unknown, fixedN: unknown, fx: unknown, acc: unknown): unknown {
  if (((dsts === null) || (k > 7n))) {
    return acc;
  } else {
    const nm = xaAirVDstName(head(dsts));
    const a1 = (
      ((!(fixedN === null)) && (fixedN > k))
        ? xaObjWasmGlobalGet(xaBeWasmGMv(k), acc)
        : (() => {
          const __th_1 = acc;
          const __th_2 = xaObjWasmGlobalGet(xaBeWasmGMvn(), __th_1);
          const __th_3 = xaObjWasmI32Const(k, __th_2);
          const __th_4 = xaObjWasmOp(74n, __th_3);
          const __th_5 = xaObjWasmIf(126n, __th_4);
          const __th_6 = xaObjWasmGlobalGet(xaBeWasmGMv(k), __th_5);
          const __th_7 = xaObjWasmElse(__th_6);
          const __th_8 = xaObjWasmI64Const(7n, __th_7);
          return xaObjWasmEnd(__th_8);
        })()
    );
    return xaBeWasmRecvExtra(tail(dsts), al_wrap((k + 1n)), fixedN, fx, xaBeWasmSet(nm, 126n, fx, a1));
  }
}

/** Require explicit, fixed-arity returns; tail forwarding still uses the legacy result ABI. */
export function xaBeWasmNativeRetsP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= xaAirVNblks(blks))) {
    return true;
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks, i));
    const op = al_str(xaAirTermOp(tm));
    return (
      al_truthy((al_equal(op, "ret") ? al_bool((n === xaListLen(xaAirTermArgs(tm)))) : (
        al_equal(op, "br") ||
        (
          al_equal(op, "jump") ||
          (al_equal(op, "switch") || (al_equal(op, "trap") || al_equal(op, "unreachable")))
        )
      )))
        ? xaBeWasmNativeRetsP(blks, al_wrap((i + 1n)), n)
        : null
    );
  }
}

/** Plan stack pops in reverse order; also collect destinations that need nil padding. */
export function xaBeWasmNativePops(vts: unknown, ds: unknown, acc: unknown): unknown {
  if ((vts === null)) {
    return cons(acc, ds);
  } else {
    return xaBeWasmNativePops(tail(vts), ((ds === null) ? null : tail(ds)), cons([head(vts), ((ds === null) ? null : xaAirVDstName(head(ds)))], acc));
  }
}

/** Consume native results before any safepoint, rooting tagged results exactly as for single-result calls. */
export function xaBeWasmNativeRecv(pops: unknown, fx: unknown, acc: unknown): unknown {
  if ((pops === null)) {
    return acc;
  } else {
    const p = head(pops);
    return xaBeWasmNativeRecv(tail(pops), fx, ((nth(1n, p) === null) ? xaObjWasmDrop(acc) : xaBeWasmSet(nth(1n, p), head(p), fx, acc)));
  }
}

/** Pad missing fixed results without reading or mutating the legacy multiple-value state. */
export function xaBeWasmNativePad(ds: unknown, k: unknown, fx: unknown, acc: unknown): unknown {
  if (((ds === null) || (k > 7n))) {
    return acc;
  } else {
    return xaBeWasmNativePad(tail(ds), al_wrap((k + 1n)), fx, xaBeWasmSet(xaAirVDstName(head(ds)), 126n, fx, xaObjWasmI64Const(7n, acc)));
  }
}

/** Stash typed extra results into the legacy globals, leaving the primary result on the stack. */
export function xaBeWasmNativeToMv(vts: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaBeWasmNativeToMv(tail(vts), al_wrap((k - 1n)), xaObjWasmGlobalSet(xaBeWasmGMv(k), xaBeWasmConv(head(vts), 126n, acc)));
  }
}

/** Bridge native results at legacy tail calls, closure thunks, and generated entry points. */
export function xaBeWasmCallLegacy(info: unknown, acc: unknown): unknown {
  if ((!(al_truthy(nth(4n, info))))) {
    return acc;
  } else {
    const vts = xaBeWasmInfoRvts(info);
    const n = xaListLen(vts);
    const __th_1 = acc;
    const __th_2 = xaBeWasmNativeToMv(reverse(vts), al_wrap((n - 1n)), __th_1);
    const __th_3 = xaObjWasmI32Const(n, __th_2);
    return xaObjWasmGlobalSet(xaBeWasmGMvn(), __th_3);
  }
}

/** Actual Wasm result vector of a callable, including all fixed native results when enabled. */
export function xaBeWasmInfoRvts(info: unknown): unknown {
  if (al_truthy(nth(4n, info))) {
    return xaBeWasmTysToVts(nth(2n, info), null);
  } else {
    return xaBeWasmResVts(nth(2n, info));
  }
}

/** Wasm param valtypes of a callable record. */
export function xaBeWasmInfoPvts(info: unknown): unknown {
  return xaBeWasmTysToVts(nth(1n, info), null);
}

/** Map a list of AIR types to valtypes. */
export function xaBeWasmTysToVts(tys: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmTysToVts(tail(tys), cons(xaBeWasmVt(head(tys)), acc));
  }
}

/** Wasm primary result valtype of a callable record (nil when void). */
export function xaBeWasmInfoRvt(info: unknown): unknown {
  const rs = nth(2n, info);
  if ((rs === null)) {
    return null;
  } else {
    return xaBeWasmVt(head(rs));
  }
}

/** Fixed result count of a callable record (nil when var-results). */
export function xaBeWasmInfoNres(info: unknown): unknown {
  if (al_truthy(nth(3n, info))) {
    return null;
  } else {
    return xaListLen(nth(2n, info));
  }
}

/** Is runtime routine `nm` called with the variadic (argc, argv) ABI? */
export function xaBeWasmVariadicP(nm: unknown, mc: unknown): unknown {
  const info = xaBeWasmFnInfo(nm, mc);
  return (
    (!(info === null))
      ? (al_truthy(xaBeA64RtVariadicP(nm)) ? al_bool((xaListLen(nth(1n, info)) === 2n)) : null)
      : null
  );
}

/**
 * Emit a non-tail call to callable `nm` with operands `cargs` (variadic runtime ABI staged in frame slots).
 * Leaves the primary result on the stack; returns (acc mc pvt info).
 */
export function xaBeWasmEmitCallCore(nm: unknown, cargs: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const info = xaBeWasmFnInfo(nm, mc);
  if ((info === null)) {
    throw new Error(("unsupported on wasm32: call to unknown function " + al_str(nm)));
  } else if (al_truthy(xaBeWasmVariadicP(nm, mc))) {
    const r = xaBeWasmStage(cargs, 0n, fx, mc, acc);
    const a1 = (() => {
      const __th_1 = head(r);
      const __th_2 = xaObjWasmI64Const(xaListLen(cargs), __th_1);
      const __th_3 = xaBeWasmArgv32(fx, __th_2);
      const __th_4 = xaObjWasmOp(173n, __th_3);
      return xaObjWasmCall(nth(0n, info), __th_4);
    })();
    return [xaBeWasmClearStage(xaListLen(cargs), fx, a1), tail(r), xaBeWasmInfoRvt(info), info];
  } else {
    const pv = xaBeWasmInfoPvts(info);
    const _ = (
      (!(xaListLen(pv) === xaListLen(cargs)))
        ? (() => { throw new Error(("xa-be-wasm: arity mismatch calling " + (al_str(nm) + (" from " + al_str((fx.get("name") ?? null)))))); })()
        : true
    );
    const r = xaBeWasmOps(cargs, pv, fx, mc, acc);
    return [xaObjWasmCall(nth(0n, info), head(r)), tail(r), xaBeWasmInfoRvt(info), info];
  }
}

/** Lower call / call.u / call.rt: inline hot writable/nursery probes when eligible, else spill, call, receive, reload. */
export function xaBeWasmEmitCall(ins: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const inl = xaBeWasmEmitCallInline(ins, bi, fx, mc, acc);
  if ((!(inl === null))) {
    return inl;
  } else {
    const args = xaAirInstArgs(ins);
    const nm = xaAirVCalleeName(args);
    const sp = xaBeWasmSafepointP(ins, (mc.get("nogc") ?? null));
    const xs = (al_truthy(sp) ? xaBeWasmAcross(bi, ii, fx) : null);
    const a0 = xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc);
    const ds = xaAirInstDsts(ins);
    const info0 = xaBeWasmFnInfo(nm, mc);
    const dsk = (
      ((!(info0 === null)) &&
        (!(al_truthy(nth(4n, info0)))) &&
        (!(xaBeWasmInfoRvt(info0) === null)) &&
        pairp(ds) &&
        (tail(ds) === null))
        ? xaBeWasmSlotOf(xaAirVDstName(head(ds)), fx)
        : null
    );
    const cr = xaBeWasmEmitCallCore(nm, tail(args), fx, mc, xaBeWasmSlotPre(dsk, fx, a0));
    const info = nth(3n, cr);
    const a1 = ((!(dsk === null)) ? xaBeWasmSetPre(xaAirVDstName(head(ds)), dsk, nth(2n, cr), fx, nth(0n, cr)) : (al_truthy(nth(4n, info)) ? (() => {
      const p = xaBeWasmNativePops(xaBeWasmInfoRvts(info), ds, null);
      return xaBeWasmNativePad(tail(p), xaBeWasmInfoNres(info), fx, xaBeWasmNativeRecv(head(p), fx, nth(0n, cr)));
    })() : xaBeWasmRecv(ds, nth(2n, cr), null, fx, nth(0n, cr))));
    return cons(xaBeWasmReloadAt(bi, ii, xs, fx, a1), nth(1n, cr));
  }
}

/** Push the closure-call operands (env, argv, argc, table index) for closure operand `clo` with staged args. */
export function xaBeWasmCloCallee(clo: unknown, argc: unknown, tailP: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const r = xaBeWasmOp(clo, 126n, null, fx, mc, acc);
  const ta = (fx.get("ta") ?? null);
  const a1 = xaBeWasmAsm(
    head(r),
    ltee(ta),
    i64(7n),
    op(131n),
    i64(4n),
    op(82n),
    if_(64n),
    call(nth(0n, xaBeWasmFnInfo("rt_err_notfn", mc))),
    unreach(),
    end(),
    lget(ta),
    xaBeWasmCloArgv(tailP, fx),
    i32(argc),
    xaBeWasmLoadCloIndex(ta, fx, mc)
  );
  return cons(a1, tail(r));
}

/** Tail calls use a dedicated handoff buffer; ordinary calls retain their counted shadow frame. */
export function xaBeWasmCloArgv(tailP: unknown, fx: unknown, acc: unknown): unknown {
  if (al_truthy(tailP)) {
    return xaBeWasmAddr32("rt_wasm_tail_argv", 0n, acc);
  } else {
    return xaBeWasmArgv32(fx, acc);
  }
}

/** Lower call.clo / h.mv.call through the uniform closure signature. */
export function xaBeWasmEmitCallClo(ins: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const cargs = tail(args);
  const ds = xaAirInstDsts(ins);
  const dsk = ((pairp(ds) && (tail(ds) === null)) ? xaBeWasmSlotOf(xaAirVDstName(head(ds)), fx) : null);
  const xs = xaBeWasmAcross(bi, ii, fx);
  const a0 = xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc);
  const r1 = xaBeWasmStage(cargs, 0n, fx, mc, a0);
  const r2 = xaBeWasmCloCallee(head(args), xaListLen(cargs), null, fx, tail(r1), xaBeWasmSlotPre(dsk, fx, head(r1)));
  const a3 = xaBeWasmClearStage(xaListLen(cargs), fx, xaObjWasmCallIndirect(xaBeWasmCloType(), head(r2)));
  const a4 = (
    (!(dsk === null))
      ? xaBeWasmSetPre(xaAirVDstName(head(ds)), dsk, 126n, fx, a3)
      : xaBeWasmRecv(ds, 126n, null, fx, a3)
  );
  return cons(xaBeWasmReloadAt(bi, ii, xs, fx, a4), tail(r2));
}

/**
 * Lower l.alloc: outlined bump fast path via `__wasm_alloc_hdr` (empty live-set) or `__wasm_try_alloc`, storing hdr.
 * Writes directly to `dn`'s i64 local when non-slot-resident to avoid redundant `tb -> dn` copies.
 */
export function xaBeWasmEmitAlloc(ins: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const opN = nth(0n, args);
  const opH = nth(1n, args);
  const dn = xaAirVDstName(head(xaAirInstDsts(ins)));
  const xs = xaBeWasmAcross(bi, ii, fx);
  const ta = (fx.get("ta") ?? null);
  const tb = (fx.get("tb") ?? null);
  const sk = xaBeWasmSlotOf(dn, fx);
  const directP = (al_bool((sk === null)) && al_bool((xaBeWasmLvt(dn, fx) === 126n)));
  const dl = (al_truthy(directP) ? ((fx.get("loc") ?? null).get(dn) ?? null) : tb);
  const immP = xaBeWasmAllocImmP(opN);
  const tryInfo = xaBeWasmFnInfo("__wasm_try_alloc", mc);
  const hdrInfo = xaBeWasmFnInfo("__wasm_alloc_hdr", mc);
  const slowIdx = nth(0n, xaBeWasmFnInfo("rt_alloc_slow", mc));
  if ((al_truthy(immP) &&
    al_eq(xaAirVOpTag(opH), sym("imm-i")) &&
    (!(al_truthy(xaBeWasmAnyLocalValP(xs, fx)))) &&
    (!(hdrInfo === null)))) {
    const sz = xaBeWasmAlign(xaAirVOpArg1(opN), 8n);
    const r1 = xaBeWasmOp(opH, 126n, null, fx, mc, xaObjWasmI64Const(sz, xaBeWasmSlotPre(sk, fx, acc)));
    return cons(xaBeWasmSetPre(dn, sk, 126n, fx, xaObjWasmCall(nth(0n, hdrInfo), head(r1))), tail(r1));
  } else {
    const r0 = (
      al_truthy(immP)
        ? (() => {
          const sz = xaBeWasmAlign(xaAirVOpArg1(opN), 8n);
          if ((!(tryInfo === null))) {
            return cons(
              xaBeWasmAsm(
                acc,
                i64(sz),
                call(nth(0n, tryInfo)),
                ltee(dl),
                op(80n),
                if_(64n),
                xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx),
                i64(sz),
                call(slowIdx),
                lset(dl),
                xaBeWasmReloadAt(bi, ii, xs, fx),
                end(),
                lget(dl),
                op(167n)
              ),
              mc
            );
          } else {
            return cons(
              xaBeWasmAsm(
                acc,
                gget(xaBeWasmGHp()),
                i64(sz),
                op(124n),
                ltee(ta),
                gget(xaBeWasmGHl()),
                op(88n),
                gget(xaBeWasmGGcStress()),
                op(69n),
                op(113n),
                if_(126n),
                gget(xaBeWasmGHp()),
                lget(ta),
                gset(xaBeWasmGHp()),
                else_(),
                xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx),
                i64(sz),
                call(slowIdx),
                xaBeWasmReloadAt(bi, ii, xs, fx),
                end(),
                ltee(dl),
                op(167n)
              ),
              mc
            );
          }
        })()
        : (() => {
          const a1 = xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc);
          const r = xaBeWasmOp(opN, 126n, null, fx, mc, a1);
          return cons(
            xaBeWasmAsm(
              xaBeWasmReloadAt(bi, ii, xs, fx, xaObjWasmCall(nth(0n, xaBeWasmFnInfo("rt_alloc", mc)), head(r))),
              ltee(dl),
              op(167n)
            ),
            tail(r)
          );
        })()
    );
    const r3 = xaBeWasmOp(opH, 126n, null, fx, tail(r0), head(r0));
    const a4 = xaObjWasmMem(55n, 3n, 0n, head(r3));
    return cons((al_truthy(directP) ? a4 : xaBeWasmSetFromLocal(dn, dl, fx, a4)), tail(r3));
  }
}

/** Lower l.alloc.fill N HDR v: allocate through rt_alloc, store the header, then fill and barrier via rt_wasm_alloc_fill. */
export function xaBeWasmEmitAllocFill(ins: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const opN = nth(0n, args);
  const opH = nth(1n, args);
  const opV = nth(2n, args);
  const xs = xaBeWasmAcross(bi, ii, fx);
  const tb = (fx.get("tb") ?? null);
  const vfill = (
    al_eq(xaAirVOpTag(opV), sym("var"))
      ? xaBeWasmValP(xaAirVOpArg1(opV), (fx.get("lvtbl") ?? null))
      : null
  );
  const wbs = (
    (al_eq(xaAirVOpTag(opH), sym("imm-i")) && (al_mod(xaAirVOpArg1(opH), 256n) === 104n))
      ? 16n
      : 8n
  );
  const a1 = xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc);
  const r1 = xaBeWasmOp(opN, 126n, null, fx, mc, a1);
  const a2 = (() => {
    const __th_1 = head(r1);
    const __th_2 = xaObjWasmCall(nth(0n, xaBeWasmFnInfo("rt_alloc", mc)), __th_1);
    const __th_3 = xaBeWasmReloadAt(bi, ii, xs, fx, __th_2);
    const __th_4 = xaObjWasmLocalTee(tb, __th_3);
    return xaObjWasmOp(167n, __th_4);
  })();
  const r2 = xaBeWasmOp(opH, 126n, null, fx, tail(r1), a2);
  const a3 = xaObjWasmLocalGet(tb, xaObjWasmMem(55n, 3n, 0n, head(r2)));
  const r3 = xaBeWasmOp(opN, 126n, null, fx, tail(r2), a3);
  const r4 = xaBeWasmOp(opV, 126n, vfill, fx, tail(r3), head(r3));
  const a5 = (() => {
    const __th_1 = head(r4);
    const __th_2 = xaObjWasmI64Const(wbs, __th_1);
    const __th_3 = xaObjWasmI64Const((al_truthy(vfill) ? 1n : 0n), __th_2);
    return xaObjWasmCall(nth(0n, xaBeWasmFnInfo("rt_wasm_alloc_fill", tail(r4))), __th_3);
  })();
  return cons(xaBeWasmSetFromLocal(xaAirVDstName(head(xaAirInstDsts(ins))), tb, fx, a5), tail(r4));
}

/** Lower h.clo.new: static closure for capture-free functions, else rt_alloc_clo + capture stores with barriers. */
export function xaBeWasmEmitCloNew(ins: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const fname = xaAirVCalleeName(args);
  const envs = tail(args);
  const dname = xaAirVDstName(head(xaAirInstDsts(ins)));
  if ((envs === null)) {
    const clbl = xaBeA64CloLbl(fname, (fx.get("flm") ?? null));
    if ((clbl === null)) {
      throw new Error(("unsupported on wasm32: unknown builtin closure " + al_str(fname)));
    } else {
      const sk = xaBeWasmSlotOf(dname, fx);
      return cons(
        xaBeWasmSetPre(dname, sk, 126n, fx, xaBeWasmAddr64(clbl, 4n, xaBeWasmSlotPre(sk, fx, acc))),
        mc
      );
    }
  } else {
    const nenv = xaListLen(envs);
    const h = ((fx.get("flm") ?? null).get(fname) ?? null);
    const arity = ((h === null) ? 0n : nth(2n, h));
    const tnm = (
      ((!(xaBeWasmFnInfo(fname, mc) === null)) || (h === null))
        ? fname
        : xaBeWasmCodeLblName(nth(0n, h), mc)
    );
    const tfnm = ((tnm === null) ? fname : tnm);
    const xs = xaBeWasmAcross(bi, ii, fx);
    const tb = (fx.get("tb") ?? null);
    const a1 = (() => {
      const __th_1 = acc;
      const __th_2 = xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, __th_1);
      const __th_3 = cons([sym("tslot"), tfnm], __th_2);
      const __th_4 = xaObjWasmI64Const(arity, __th_3);
      const __th_5 = xaObjWasmI64Const(nenv, __th_4);
      const __th_6 = xaObjWasmI64Const(7n, __th_5);
      const __th_7 = xaObjWasmCall(nth(0n, xaBeWasmFnInfo("rt_alloc_clo", mc)), __th_6);
      const __th_8 = xaBeWasmReloadAt(bi, ii, xs, fx, __th_7);
      return xaObjWasmLocalSet(tb, __th_8);
    })();
    const r = xaBeWasmCloFill(envs, 0n, fx, mc, a1);
    return cons(xaBeWasmSetFromLocal(dname, tb, fx, head(r)), tail(r));
  }
}

/** Store closure captures at tagged offset 36+8i through `rt_rem_slot` (which stores and records 2-gen/arena barriers). */
export function xaBeWasmCloFill(envs: unknown, i: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  if ((envs === null)) {
    return cons(acc, mc);
  } else {
    const tb = (fx.get("tb") ?? null);
    const off = al_wrap((36n + al_wrap((8n * i))));
    const a0 = (() => {
      const __th_1 = acc;
      const __th_2 = xaObjWasmLocalGet(tb, __th_1);
      const __th_3 = xaObjWasmI64Const(off, __th_2);
      return xaObjWasmOp(124n, __th_3);
    })();
    const r = xaBeWasmOp(head(envs), 126n, null, fx, mc, a0);
    const a2 = xaObjWasmCall(nth(0n, xaBeWasmFnInfo("rt_rem_slot", mc)), head(r));
    return xaBeWasmCloFill(tail(envs), al_wrap((i + 1n)), fx, tail(r), a2);
  }
}

/** Push both operands of a binary op converted to valtype vt. */
export function xaBeWasmOp2(args: unknown, vt: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const r0 = xaBeWasmOp(nth(0n, args), vt, null, fx, mc, acc);
  return xaBeWasmOp(nth(1n, args), vt, null, fx, tail(r0), head(r0));
}

/** Lower a two-operand integer ALU op (delegates to `xa-be-wasm-push-alu` for `& 0xffffffff` and `+/- 0` peepholes). */
export function xaBeWasmAlu(ins: unknown, op64: unknown, op32: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const dn = xaAirVDstName(head(xaAirInstDsts(ins)));
  const sk = xaBeWasmSlotOf(dn, fx);
  const r = xaBeWasmPushAlu(ins, op64, op32, fx, mc, xaBeWasmSlotPre(sk, fx, acc));
  return cons(xaBeWasmSetPre(dn, sk, nth(2n, r), fx, nth(0n, r)), nth(1n, r));
}

/** Operand valtype used for an integer compare (i32 when an operand is a b1 value). */
export function xaBeWasmCmpVt(args: unknown, fx: unknown): unknown {
  const a = nth(0n, args);
  const b = nth(1n, args);
  if (((al_eq(xaAirVOpTag(a), sym("var")) && (xaBeWasmLvt(xaAirVOpArg1(a), fx) === 127n)) ||
    (al_eq(xaAirVOpTag(b), sym("var")) && (xaBeWasmLvt(xaAirVOpArg1(b), fx) === 127n)))) {
    return 127n;
  } else {
    return 126n;
  }
}

/** Lower an integer compare producing b1 (uses `xa-be-wasm-push-cmp` for 1-byte `i64.eqz`/`i32.eqz`). */
export function xaBeWasmCmp(ins: unknown, op64: unknown, op32: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const r = xaBeWasmPushCmp(al_str(xaAirInstOp(ins)), xaAirInstArgs(ins), null, fx, mc, acc);
  const dn = xaAirVDstName(head(xaAirInstDsts(ins)));
  return cons(xaBeWasmSet(dn, 127n, fx, head(r)), tail(r));
}

/** Lower l.shl/l.shr/l.sar with the AArch64 kit's narrow-type semantics (pre-extend for right shifts, re-wrap). */
export function xaBeWasmShift(ins: unknown, kind: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const d = head(xaAirInstDsts(ins));
  const dn = xaAirVDstName(d);
  const sk = xaBeWasmSlotOf(dn, fx);
  const dt = xaBeWasmTyname(xaAirVDstType(d));
  const r0 = xaBeWasmOp(nth(0n, args), 126n, null, fx, mc, xaBeWasmSlotPre(sk, fx, acc));
  const zm = xaBeWasmZmask(dt);
  const a1 = ((al_equal(kind, "shr") && (!(zm === null))) ? cons(131n, xaObjWasmI64Const(zm, head(r0))) : ((al_equal(kind, "sar") && (!(zm === null))) ? xaBeWasmWrap(dt, head(r0)) : head(r0)));
  const r1 = xaBeWasmOp(nth(1n, args), 126n, null, fx, tail(r0), a1);
  const opc = (al_equal(kind, "shl") ? 134n : (al_equal(kind, "shr") ? 136n : 135n));
  return cons(xaBeWasmSetPre(dn, sk, 126n, fx, xaBeWasmWrap(dt, cons(opc, head(r1)))), tail(r1));
}

/** Lower l.mul.ovf through fast constant-range, power-of-two, and squaring overflow paths. */
export function xaBeWasmMulOvf(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmMulOvfFast(ins, fx, mc, acc);
}

/** Lower overflow-checked and carry ops producing (result, flag) via constant-RHS and zero-temp fast paths. */
export function xaBeWasmOvf(ins: unknown, kind: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmOvfFast(ins, kind, fx, mc, acc);
}

/** Lower l.sdiv/l.udiv/l.srem/l.urem via compact constant-divisor fast path or outlined stubs. */
export function xaBeWasmDivrem(ins: unknown, kind: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmDivremDiet(ins, kind, fx, mc, acc);
}

/** Inline fallback for l.sdiv/l.udiv/l.srem/l.urem when outlined stubs are absent (unit fixtures). */
export function xaBeWasmDivremFallback(ins: unknown, kind: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const d = head(xaAirInstDsts(ins));
  const dt = xaBeWasmTyname(xaAirVDstType(d));
  const zm = xaBeWasmZmask(dt);
  const unsigned = (al_equal(kind, "udiv") || al_equal(kind, "urem"));
  const ta = (fx.get("ta") ?? null);
  const tb = (fx.get("tb") ?? null);
  const r0 = xaBeWasmOp(nth(0n, args), 126n, null, fx, mc, acc);
  const a0 = xaObjWasmLocalSet(ta, xaBeWasmDivremNorm(unsigned, dt, zm, head(r0)));
  const r1 = xaBeWasmOp(nth(1n, args), 126n, null, fx, tail(r0), a0);
  const a1 = xaObjWasmLocalSet(tb, xaBeWasmDivremNorm(unsigned, dt, zm, head(r1)));
  const a2 = xaBeWasmAsm(
    a1,
    lget(tb),
    op(80n),
    if_(64n),
    call(nth(0n, xaBeWasmFnInfo("rt_div_zero", mc))),
    unreach(),
    end()
  );
  const a3 = xaBeWasmStrCase(
    kind,
    "udiv"(xaBeWasmAsm(a2, lget(ta), lget(tb), op(128n))),
    "urem"(xaBeWasmAsm(a2, lget(ta), lget(tb), op(130n))),
    else_(
      xaBeWasmAsm(
        a2,
        lget(tb),
        i64(-1n),
        op(81n),
        if_(126n),
        i64(0n),
        lget(ta),
        op(125n),
        xaBeWasmSdivM1Fix(kind),
        else_(),
        lget(ta),
        lget(tb),
        op((al_equal(kind, "sdiv") ? 127n : 129n)),
        end()
      )
    )
  );
  return cons(xaBeWasmSet(xaAirVDstName(d), 126n, fx, xaBeWasmWrap(dt, a3)), tail(r1));
}

/** For srem by -1 the result is 0: replace the negation result with 0 (sdiv keeps 0 - a, wrapping MIN). */
export function xaBeWasmSdivM1Fix(kind: unknown, acc: unknown): unknown {
  if (al_equal(kind, "srem")) {
    return xaObjWasmI64Const(0n, xaObjWasmDrop(acc));
  } else {
    return acc;
  }
}

/** Lower a float binary op on f64 or f32 by destination type. */
export function xaBeWasmFbin(ins: unknown, o64: unknown, o32: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const d = head(xaAirInstDsts(ins));
  const f32p = al_equal(xaBeWasmTyname(xaAirVDstType(d)), "f32");
  const vt = (al_truthy(f32p) ? 125n : 124n);
  const r = xaBeWasmOp2(xaAirInstArgs(ins), vt, fx, mc, acc);
  return cons(xaBeWasmSet(xaAirVDstName(d), vt, fx, cons((al_truthy(f32p) ? o32 : o64), head(r))), tail(r));
}

/**
 * Lower l.fmin / l.fmax (exact `(a < b) ? a : b` / `(a > b) ? a : b`) as `select a b (f64.lt|f64.gt a b)`: the
 * ordered compare is false on NaN, so NaN and equal (signed-zero) operands pick `b` as on x86-64 and AArch64 (never
 * the NaN-propagating, zero-ordering `f64.min` / `f64.max`).
 */
export function xaBeWasmFminmax(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const d = head(xaAirInstDsts(ins));
  const tf = (fx.get("tf") ?? null);
  const tf2 = (fx.get("tf2") ?? null);
  const r0 = xaBeWasmOp(nth(0n, args), 124n, null, fx, mc, acc);
  const a0 = xaObjWasmLocalSet(tf, head(r0));
  const r1 = xaBeWasmOp(nth(1n, args), 124n, null, fx, tail(r0), a0);
  const a1 = xaObjWasmLocalSet(tf2, head(r1));
  const ab = xaObjWasmLocalGet(tf2, xaObjWasmLocalGet(tf, a1));
  const cmp = cons(
    (al_equal(al_str(xaAirInstOp(ins)), "l.fmin") ? 99n : 100n),
    xaObjWasmLocalGet(tf2, xaObjWasmLocalGet(tf, ab))
  );
  return cons(xaBeWasmSet(xaAirVDstName(d), 124n, fx, xaObjWasmSelect(cmp)), tail(r1));
}

/** Lower l.fcmp (pred a b) producing b1 (delegates to stack-direct `xa-be-wasm-fcmp-diet`). */
export function xaBeWasmFcmp(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmFcmpDiet(ins, fx, mc, acc);
}

/** AIR type name of an operand (vars from the value table, immediates by tag). */
export function xaBeWasmOpty(op: unknown, fx: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return xaBeWasmVty(xaAirVOpArg1(op), (fx.get("valtbl") ?? null));
  } else {
    return xaBeWasmTyname(xaAirVOpType(op, null));
  }
}

/** Lower a plain move-like op (val.bits, ptr<->i64, refine, fix.word with tag0) into the destination. */
export function xaBeWasmMove(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const d = head(xaAirInstDsts(ins));
  const dn = xaAirVDstName(d);
  const sk = xaBeWasmSlotOf(dn, fx);
  const vt = xaBeWasmLvt(dn, fx);
  const r = xaBeWasmOp(head(xaAirInstArgs(ins)), vt, null, fx, mc, xaBeWasmSlotPre(sk, fx, acc));
  return cons(xaBeWasmSetPre(dn, sk, vt, fx, head(r)), tail(r));
}

/** Name of the specialized 1-arg 64-bit load helper for constant offset `k`, or nil. */
export function xaBeWasmLd64OffStub(k: unknown): unknown {
  if ((k === 0n)) {
    return "__wasm_ld64";
  } else if ((k === -5n)) {
    return "__wasm_ld64_m5";
  } else if ((k === 3n)) {
    return "__wasm_ld64_3";
  } else if ((k === 6n)) {
    return "__wasm_ld64_6";
  } else if ((k === 7n)) {
    return "__wasm_ld64_7";
  } else if ((k === 8n)) {
    return "__wasm_ld64_8";
  } else if ((k === 11n)) {
    return "__wasm_ld64_11";
  } else if ((k === 14n)) {
    return "__wasm_ld64_14";
  } else if ((k === 15n)) {
    return "__wasm_ld64_15";
  } else if ((k === 16n)) {
    return "__wasm_ld64_16";
  } else if ((k === 19n)) {
    return "__wasm_ld64_19";
  } else if ((k === 24n)) {
    return "__wasm_ld64_24";
  } else if ((k === 27n)) {
    return "__wasm_ld64_27";
  } else {
    return null;
  }
}

/** Name of the specialized 2-arg 64-bit store helper for constant offset `k`, or nil. */
export function xaBeWasmSt64OffStub(k: unknown): unknown {
  if ((k === 0n)) {
    return "__wasm_st64";
  } else if ((k === 8n)) {
    return "__wasm_st64_8";
  } else if ((k === 16n)) {
    return "__wasm_st64_16";
  } else if ((k === 24n)) {
    return "__wasm_st64_24";
  } else if ((k === 32n)) {
    return "__wasm_st64_32";
  } else {
    return null;
  }
}

/** Lower l.load family: (type T) base off. Outlines 64-bit and i8 loads to low-index helpers. */
export function xaBeWasmEmitLoad(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rest = ((ty === null) ? args : tail(args));
  const d = head(xaAirInstDsts(ins));
  const dn = xaAirVDstName(d);
  const sk = xaBeWasmSlotOf(dn, fx);
  const a0 = xaBeWasmSlotPre(sk, fx, acc);
  const mty = ((ty === null) ? xaBeWasmTyname(xaAirVDstType(d)) : ty);
  const off = (pairp(tail(rest)) ? nth(1n, rest) : [sym("imm-i"), 0n]);
  const ldInfo = xaBeWasmFnInfo("__wasm_ld64_o", mc);
  const ld8Info = xaBeWasmFnInfo("__wasm_ld8_o", mc);
  const chkP = al_bool((!(xaBeWasmFnInfo("__wasm_chk8", mc) === null)));
  if (((!(ldInfo === null)) && (xaBeWasmMemVt(mty) === 126n) && (xaBeWasmMemWidth(mty) === 8n))) {
    const spec = (al_eq(xaAirVOpTag(off), sym("imm-i")) ? xaBeWasmLd64OffStub(xaAirVOpArg1(off)) : null);
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, a0);
    if ((!(spec === null))) {
      return cons(
        xaBeWasmSetPre(dn, sk, 126n, fx, xaObjWasmCall(xaBeWasmFidx(spec, tail(r0)), head(r0))),
        tail(r0)
      );
    } else {
      const r1 = xaBeWasmOp(off, 126n, null, fx, tail(r0), head(r0));
      return cons(xaBeWasmSetPre(dn, sk, 126n, fx, xaObjWasmCall(nth(0n, ldInfo), head(r1))), tail(r1));
    }
  } else if (((!(ld8Info === null)) && al_equal(mty, "i8"))) {
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, a0);
    if ((al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))) {
      return cons(
        xaBeWasmSetPre(dn, sk, 126n, fx, xaObjWasmCall(xaBeWasmFidx("__wasm_ld8", tail(r0)), head(r0))),
        tail(r0)
      );
    } else {
      const r1 = xaBeWasmOp(off, 126n, null, fx, tail(r0), head(r0));
      return cons(xaBeWasmSetPre(dn, sk, 126n, fx, xaObjWasmCall(nth(0n, ld8Info), head(r1))), tail(r1));
    }
  } else if (((!(xaBeWasmFnInfo("__wasm_ld32_o", mc) === null)) && al_equal(mty, "i32"))) {
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, a0);
    if ((al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))) {
      return cons(
        xaBeWasmSetPre(dn, sk, 126n, fx, xaObjWasmCall(xaBeWasmFidx("__wasm_ld32", tail(r0)), head(r0))),
        tail(r0)
      );
    } else {
      const r1 = xaBeWasmOp(off, 126n, null, fx, tail(r0), head(r0));
      return cons(
        xaBeWasmSetPre(dn, sk, 126n, fx, xaObjWasmCall(xaBeWasmFidx("__wasm_ld32_o", tail(r1)), head(r1))),
        tail(r1)
      );
    }
  } else if (al_truthy(chkP)) {
    const r = xaBeWasmAddr(nth(0n, rest), off, xaBeWasmMemWidth(mty), fx, mc, a0);
    return cons(xaBeWasmSetPre(dn, sk, xaBeWasmMemVt(mty), fx, xaBeWasmLoadTy(mty, head(r))), tail(r));
  } else {
    const r = xaBeWasmAddrB(nth(0n, rest), off, xaBeWasmMemWidth(mty), fx, mc, a0);
    return cons(
      xaBeWasmSetPre(dn, sk, xaBeWasmMemVt(mty), fx, xaBeWasmLoadTyO(mty, xaBeWasmMoff(off), head(r))),
      tail(r)
    );
  }
}

/** Lower l.store family: (type T) base off val. Outlines 64-bit and i8 stores to low-index helpers. */
export function xaBeWasmEmitStore(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rest = ((ty === null) ? args : tail(args));
  const off = nth(1n, rest);
  const vop = nth(2n, rest);
  const mty = ((ty === null) ? xaBeWasmOpty(vop, fx) : ty);
  const stInfo = xaBeWasmFnInfo("__wasm_st64_o", mc);
  const st8Info = xaBeWasmFnInfo("__wasm_st8_o", mc);
  const chkP = al_bool((!(xaBeWasmFnInfo("__wasm_chk8", mc) === null)));
  if (((!(stInfo === null)) && (xaBeWasmMemVt(mty) === 126n) && (xaBeWasmMemWidth(mty) === 8n))) {
    const spec = (al_eq(xaAirVOpTag(off), sym("imm-i")) ? xaBeWasmSt64OffStub(xaAirVOpArg1(off)) : null);
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, acc);
    if ((!(spec === null))) {
      const r1 = xaBeWasmOp(vop, 126n, null, fx, tail(r0), head(r0));
      return cons(xaObjWasmCall(xaBeWasmFidx(spec, tail(r1)), head(r1)), tail(r1));
    } else {
      const r1 = xaBeWasmOp(off, 126n, null, fx, tail(r0), head(r0));
      const r2 = xaBeWasmOp(vop, 126n, null, fx, tail(r1), head(r1));
      return cons(xaObjWasmCall(nth(0n, stInfo), head(r2)), tail(r2));
    }
  } else if (((!(st8Info === null)) && al_equal(mty, "i8"))) {
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, acc);
    if ((al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))) {
      const r1 = xaBeWasmOp(vop, 126n, null, fx, tail(r0), head(r0));
      return cons(xaObjWasmCall(xaBeWasmFidx("__wasm_st8", tail(r1)), head(r1)), tail(r1));
    } else {
      const r1 = xaBeWasmOp(off, 126n, null, fx, tail(r0), head(r0));
      const r2 = xaBeWasmOp(vop, 126n, null, fx, tail(r1), head(r1));
      return cons(xaObjWasmCall(nth(0n, st8Info), head(r2)), tail(r2));
    }
  } else if (((!(xaBeWasmFnInfo("__wasm_st32_o", mc) === null)) && al_equal(mty, "i32"))) {
    const r0 = xaBeWasmOp(nth(0n, rest), 126n, null, fx, mc, acc);
    if ((al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))) {
      const r1 = xaBeWasmOp(vop, 126n, null, fx, tail(r0), head(r0));
      return cons(xaObjWasmCall(xaBeWasmFidx("__wasm_st32", tail(r1)), head(r1)), tail(r1));
    } else {
      const r1 = xaBeWasmOp(off, 126n, null, fx, tail(r0), head(r0));
      const r2 = xaBeWasmOp(vop, 126n, null, fx, tail(r1), head(r1));
      return cons(xaObjWasmCall(xaBeWasmFidx("__wasm_st32_o", tail(r2)), head(r2)), tail(r2));
    }
  } else if (al_truthy(chkP)) {
    const r0 = xaBeWasmAddr(nth(0n, rest), off, xaBeWasmMemWidth(mty), fx, mc, acc);
    const r1 = xaBeWasmOp(vop, xaBeWasmMemVt(mty), null, fx, tail(r0), head(r0));
    return cons(xaBeWasmStoreTy(mty, head(r1)), tail(r1));
  } else {
    const r0 = xaBeWasmAddrB(nth(0n, rest), off, xaBeWasmMemWidth(mty), fx, mc, acc);
    const r1 = xaBeWasmOp(vop, xaBeWasmMemVt(mty), null, fx, tail(r0), head(r0));
    return cons(xaBeWasmStoreTyO(mty, xaBeWasmMoff(off), head(r1)), tail(r1));
  }
}

/** Lower l.loadx: (type T) base idx scale off (delegates to outlined `x8`/`x4` stubs when available). */
export function xaBeWasmEmitLoadx(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmEmitLoadxDiet(ins, fx, mc, acc);
}

/** Lower l.storex: (type T) base idx scale off val (delegates to outlined `x8`/`x4` stubs when available). */
export function xaBeWasmEmitStorex(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  return xaBeWasmEmitStorexDiet(ins, fx, mc, acc);
}

/** Lower l.store.wb obj off v: single `rt_rem_slot` call (performs the store and records 2-gen/arena barriers). */
export function xaBeWasmEmitStoreWb(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const obj = nth(0n, args);
  const off = nth(1n, args);
  const v = nth(2n, args);
  const r0 = xaBeWasmOp(obj, 126n, null, fx, mc, acc);
  const r1 = (
    (al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))
      ? r0
      : (() => {
        const ro = xaBeWasmOp(off, 126n, null, fx, tail(r0), head(r0));
        return cons(cons(124n, head(ro)), tail(ro));
      })()
  );
  const r2 = xaBeWasmOp(v, 126n, null, fx, tail(r1), head(r1));
  return cons(xaObjWasmCall(nth(0n, xaBeWasmFnInfo("rt_rem_slot", tail(r2))), head(r2)), tail(r2));
}

/** Push the i32 address of a TC slot (+ optional index*8, bounds-checked when dynamic). */
export function xaBeWasmTcAddr(sname: unknown, idx: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const sinfo = xaAirTcSlotInfo(sname);
  const _ = (
    (sinfo === null)
      ? (() => { throw new Error(("unsupported on wasm32: unknown TC slot " + al_str(sname))); })()
      : true
  );
  const off = (xaBeWasmTcBase() + nth(0n, sinfo));
  if ((idx === null)) {
    return cons(xaObjWasmI32Const(off, acc), mc);
  } else if (al_eq(xaAirVOpTag(idx), sym("imm-i"))) {
    return cons(xaObjWasmI32Const((off + (8n * xaAirVOpArg1(idx))), acc), mc);
  } else {
    const r = xaBeWasmOp(idx, 126n, null, fx, mc, xaObjWasmI64Const(off, acc));
    return cons(
      xaBeWasmChkAddr(8n, fx, tail(r), cons(124n, cons(134n, xaObjWasmI64Const(3n, head(r))))),
      tail(r)
    );
  }
}

/** Lower l.tc.load: [(type T)] slot [idx] (folds fixed `base` = 4096 and Wasm32 `sandbox` = 0). */
export function xaBeWasmEmitTcLoad(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rem = ((ty === null) ? args : tail(args));
  const d = head(xaAirInstDsts(ins));
  const sn = xaAirVTcSlotName(head(rem));
  const hasIdx = pairp(tail(rem));
  const mty = (al_truthy(xaAirVFloatTypeP(xaAirVDstType(d))) ? "f64" : "i64");
  if (((!al_truthy(hasIdx)) && al_equal(sn, "base"))) {
    return cons(xaBeWasmSet(xaAirVDstName(d), 126n, fx, xaObjWasmI64Const(xaBeWasmTcBase(), acc)), mc);
  } else if (((!al_truthy(hasIdx)) && al_equal(sn, "sandbox"))) {
    return cons(xaBeWasmSet(xaAirVDstName(d), 126n, fx, xaObjWasmI64Const(0n, acc)), mc);
  } else {
    const r = xaBeWasmTcAddr(sn, (al_truthy(hasIdx) ? nth(1n, rem) : null), fx, mc, acc);
    return cons(xaBeWasmSet(xaAirVDstName(d), xaBeWasmMemVt(mty), fx, xaBeWasmLoadTy(mty, head(r))), tail(r));
  }
}

/** Lower l.tc.store: [(type T)] slot [idx] value. */
export function xaBeWasmEmitTcStore(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rem = ((ty === null) ? args : tail(args));
  const n = xaListLen(rem);
  const mty0 = ((ty === null) ? "i64" : ty);
  const mty = (al_equal(mty0, "f64") ? "f64" : "i64");
  const r0 = xaBeWasmTcAddr(xaAirVTcSlotName(head(rem)), ((n === 3n) ? nth(1n, rem) : null), fx, mc, acc);
  const r1 = xaBeWasmOp(nth(al_wrap((n - 1n)), rem), xaBeWasmMemVt(mty), null, fx, tail(r0), head(r0));
  return cons(xaBeWasmStoreTy(mty, head(r1)), tail(r1));
}

/** Lower l.memcpy dst src n / l.memset dst byte n: calls outlined `__wasm_memcpy`/`__wasm_memset` when present. */
export function xaBeWasmEmitMemBulk(ins: unknown, copyP: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const sinfo = xaBeWasmFnInfo((al_truthy(copyP) ? "__wasm_memcpy" : "__wasm_memset"), mc);
  if ((!(sinfo === null))) {
    const r0 = xaBeWasmOp(nth(0n, args), 126n, null, fx, mc, acc);
    const r1 = xaBeWasmOp(nth(1n, args), (al_truthy(copyP) ? 126n : 127n), null, fx, tail(r0), head(r0));
    const r2 = xaBeWasmOp(nth(2n, args), 126n, null, fx, tail(r1), head(r1));
    return cons(xaObjWasmCall(nth(0n, sinfo), head(r2)), tail(r2));
  } else {
    const tc = (fx.get("tc") ?? null);
    const r0 = xaBeWasmOp(nth(2n, args), 126n, null, fx, mc, acc);
    const a0 = xaBeWasmAsm(
      head(r0),
      ltee(tc),
      i64(0n),
      op(85n),
      if_(64n),
      lget(tc),
      gget(xaBeWasmGMemlim()),
      op(86n),
      xaBeWasmOobBr()
    );
    const r1 = xaBeWasmOp(nth(0n, args), 126n, null, fx, tail(r0), a0);
    const a1 = xaBeWasmChkRange(tc, fx, tail(r1), xaBeWasmChkAddr(1n, fx, tail(r1), xaObjWasmLocalTee((fx.get("ta") ?? null), head(r1))));
    const r2 = (
      al_truthy(copyP)
        ? (() => {
          const r = xaBeWasmOp(nth(1n, args), 126n, null, fx, tail(r1), a1);
          return cons(
            xaBeWasmChkRange(tc, fx, tail(r), xaBeWasmChkAddr(1n, fx, tail(r), xaObjWasmLocalTee((fx.get("ta") ?? null), head(r)))),
            tail(r)
          );
        })()
        : xaBeWasmOp(nth(1n, args), 127n, null, fx, tail(r1), a1)
    );
    const a3 = xaBeWasmAsm(head(r2), lget(tc), op(167n));
    const a4 = (al_truthy(copyP) ? xaObjWasmMemoryCopy(a3) : xaObjWasmMemoryFill(a3));
    return cons(xaObjWasmEnd(a4), tail(r2));
  }
}

/** Lower l.cas / l.xadd / l.xchg as plain read-modify-write (wasm32 modules are single-threaded). */
export function xaBeWasmEmitAtomic(ins: unknown, kind: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rem = ((ty === null) ? args : tail(args));
  const dsts = xaAirInstDsts(ins);
  const mty = ((ty === null) ? xaBeWasmTyname(xaAirVDstType(head(dsts))) : ty);
  const mvt = xaBeWasmMemVt(mty);
  const ta = (fx.get("ta") ?? null);
  const ti = (fx.get("ti") ?? null);
  const tb = (fx.get("tb") ?? null);
  const r0 = xaBeWasmAddr(nth(0n, rem), nth(1n, rem), xaBeWasmMemWidth(mty), fx, mc, acc);
  const a0 = xaObjWasmLocalSet(ti, head(r0));
  const oldA = xaBeWasmLoadTy(mty, xaObjWasmLocalGet(ti, a0));
  const a1 = xaObjWasmLocalSet(tb, xaBeWasmConv(mvt, 126n, oldA));
  if (al_equal(kind, "cas")) {
    const r1 = xaBeWasmOp(nth(2n, rem), 126n, null, fx, tail(r0), xaObjWasmLocalGet(tb, a1));
    const a2 = (() => {
      const __th_1 = xaBeWasmWrap(mty, head(r1));
      const __th_2 = xaObjWasmOp(81n, __th_1);
      const __th_3 = xaObjWasmLocalTee((fx.get("ti2") ?? null), __th_2);
      const __th_4 = xaObjWasmIf(64n, __th_3);
      return xaObjWasmLocalGet(ti, __th_4);
    })();
    const r2 = xaBeWasmOp(nth(3n, rem), mvt, null, fx, tail(r1), a2);
    const a3 = (() => {
      const __th_1 = head(r2);
      const __th_2 = xaBeWasmStoreTy(mty, __th_1);
      return xaObjWasmEnd(__th_2);
    })();
    const a4 = (pairp(dsts) ? xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, xaObjWasmLocalGet(tb, a3)) : a3);
    const a5 = (
      (xaListLen(dsts) >= 2n)
        ? xaBeWasmSet(xaAirVDstName(nth(1n, dsts)), 127n, fx, xaObjWasmLocalGet((fx.get("ti2") ?? null), a4))
        : a4
    );
    return cons(a5, tail(r2));
  } else {
    const a2 = xaObjWasmLocalGet(ti, a1);
    const r1 = xaBeWasmOp(nth(2n, rem), 126n, null, fx, tail(r0), (al_equal(kind, "xadd") ? xaObjWasmLocalGet(tb, a2) : a2));
    const a3 = (al_equal(kind, "xadd") ? cons(124n, head(r1)) : head(r1));
    const a4 = xaBeWasmStoreTy(mty, xaBeWasmConv(126n, mvt, a3));
    const a5 = (pairp(dsts) ? xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, xaObjWasmLocalGet(tb, a4)) : a4);
    return cons(a5, tail(r1));
  }
}

/** Syscall names emulated by `rt_wasm_sys_<name>` routines. */
export function xaBeWasmSysRoutineP(nm: unknown): unknown {
  return (
    al_equal(nm, "mmap") ||
    (
      al_equal(nm, "munmap") ||
      (
        al_equal(nm, "write") ||
        (
          al_equal(nm, "read") ||
          (al_equal(nm, "exit_group") || (al_equal(nm, "exit") || al_equal(nm, "clock_gettime")))
        )
      )
    )
  );
}

/** Model the few portable runtime probes with defined single-instance behavior. */
export function xaBeWasmSysConst(nm: unknown): unknown {
  return xaBeWasmStrCase(
    nm,
    ("futex"(
      "sched_yield",
      "nanosleep",
      "madvise",
      "mprotect",
      "rt_sigaction",
      "rt_sigprocmask",
      "sigaltstack",
      "close",
      "fsync",
      "membarrier",
      "set_robust_list",
      "munlock",
      "mlock",
      "getuid",
      "geteuid",
      "getgid",
      "getegid"
    ))(0n),
    ("getpid"("gettid", "getppid"))(1n),
    else_(null)
  );
}

/** Format a user-facing diagnostic for an unsupported syscall on wasm32. */
export function xaBeWasmUnsupSysMsg(nm: unknown, wasi: unknown): unknown {
  if ((al_equal(nm, "openat") ||
    al_equal(nm, "open") ||
    al_equal(nm, "statx") ||
    al_equal(nm, "newfstatat") ||
    al_equal(nm, "fstat") ||
    al_equal(nm, "stat") ||
    al_equal(nm, "lstat") ||
    al_equal(nm, "unlinkat") ||
    al_equal(nm, "unlink") ||
    al_equal(nm, "mkdirat") ||
    al_equal(nm, "mkdir") ||
    al_equal(nm, "renameat") ||
    al_equal(nm, "rename") ||
    al_equal(nm, "getdents64") ||
    al_equal(nm, "readlinkat") ||
    al_equal(nm, "getcwd") ||
    al_equal(nm, "ftruncate") ||
    al_equal(nm, "fallocate") ||
    al_equal(nm, "lseek"))) {
    return ("unsupported on " + (al_truthy(wasi) ? "wasm32-wasi" : "wasm32") + ": filesystem access (" + (al_equal(nm, "openat") ? "open" : (al_equal(nm, "statx") ? "stat" : nm)) + ")");
  } else {
    return ("unsupported on wasm32: syscall " + nm);
  }
}

/** Lower a supported syscall to emulation or a documented probe result. */
export function xaBeWasmEmitSys(ins: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const nm = stringDowncase(al_str(xaAirVOpArg1(head(args))));
  const dsts = xaAirInstDsts(ins);
  const rnm = ("rt_wasm_sys_" + nm);
  if ((al_truthy(xaBeWasmSysRoutineP(nm)) && (!(xaBeWasmFnInfo(rnm, mc) === null)))) {
    const info = xaBeWasmFnInfo(rnm, mc);
    const np = xaListLen(nth(1n, info));
    const cargs = xaBeWasmTakePad(tail(args), np, null);
    const r = xaBeWasmOps(cargs, xaBeWasmInfoPvts(info), fx, mc, acc);
    const a1 = xaObjWasmCall(nth(0n, info), head(r));
    return cons(
      (pairp(dsts) ? xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, a1) : xaObjWasmDrop(a1)),
      tail(r)
    );
  } else {
    const v = xaBeWasmSysConst(nm);
    if ((v === null)) {
      throw new Error(xaBeWasmUnsupSysMsg(nm, (mc.get("wasi") ?? null)));
    } else {
      return cons(
        (
          pairp(dsts)
            ? xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, xaObjWasmI64Const(v, acc))
            : acc
        ),
        mc
      );
    }
  }
}

/** Take exactly n operands, padding with (imm-i 0). */
export function xaBeWasmTakePad(xs: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return reverse(acc);
  } else if ((xs === null)) {
    return xaBeWasmTakePad(null, al_wrap((n - 1n)), cons([sym("imm-i"), 0n], acc));
  } else {
    return xaBeWasmTakePad(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** Store nil into every shadow slot not holding a value live across safepoint (bi, ii) (arena-exit scrub). */
export function xaBeWasmScrub(live: unknown, fx: unknown, acc: unknown): unknown {
  return xaBeWasmScrubLoop(0n, (fx.get("N") ?? null), xaBeWasmSetAddList(xaBeWasmSlotIds(live, fx, null), new Map()), fx, acc);
}

/** Map live names to their slot indices. */
export function xaBeWasmSlotIds(names: unknown, fx: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaBeWasmSlotIds(tail(names), fx, cons(((fx.get("slots") ?? null).get(head(names)) ?? null), acc));
  }
}

/** Scrub loop over slot indices. */
export function xaBeWasmScrubLoop(k: unknown, n: unknown, keep: unknown, fx: unknown, acc: unknown): unknown {
  if ((k >= n)) {
    return acc;
  } else {
    return xaBeWasmScrubLoop(al_wrap((k + 1n)), n, keep, fx, (
      (!((keep.get(k) ?? null) === null))
        ? acc
        : (() => {
          const __th_1 = acc;
          const __th_2 = xaObjWasmLocalGet((fx.get("tsb") ?? null), __th_1);
          const __th_3 = xaObjWasmI64Const(7n, __th_2);
          return xaObjWasmMem(55n, 3n, al_wrap((8n * k)), __th_3);
        })()
    ));
  }
}

/** Lower h.arena.exit: scrub dead slots, then rt_arena_exit (one value) or rt_arena_exit_mv (staged values). */
export function xaBeWasmEmitArenaExit(ins: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  const xs = xaBeWasmAcross(bi, ii, fx);
  const a0 = xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc);
  if ((xaListLen(dsts) <= 1n)) {
    const r = (
      pairp(args)
        ? xaBeWasmOp(head(args), 126n, null, fx, mc, a0)
        : cons(xaObjWasmI64Const(7n, a0), mc)
    );
    const a1 = (() => {
      const __th_1 = head(r);
      const __th_2 = xaObjWasmLocalSet((fx.get("ta") ?? null), __th_1);
      const __th_3 = xaBeWasmScrub(xs, fx, __th_2);
      const __th_4 = xaObjWasmLocalGet((fx.get("ta") ?? null), __th_3);
      return xaObjWasmCall(nth(0n, xaBeWasmFnInfo("rt_arena_exit", mc)), __th_4);
    })();
    const a2 = (pairp(dsts) ? xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, a1) : xaObjWasmDrop(a1));
    return cons(xaBeWasmReloadAt(bi, ii, xs, fx, a2), tail(r));
  } else {
    const r = xaBeWasmStage(args, 0n, fx, mc, a0);
    const keep = xaBeWasmScrubKeepStage(xs, xaListLen(args), fx);
    const a1 = (() => {
      const __th_1 = head(r);
      const __th_2 = xaBeWasmScrubLoop(0n, (fx.get("N") ?? null), keep, fx, __th_1);
      return xaObjWasmCall(nth(0n, xaBeWasmFnInfo("rt_arena_exit_mv", mc)), __th_2);
    })();
    const a2 = xaBeWasmClearStage(xaListLen(args), fx, xaBeWasmUnstage(dsts, 0n, fx, a1));
    return cons(xaBeWasmReloadAt(bi, ii, xs, fx, a2), tail(r));
  }
}

/** Keep-set for multi-value arena exit: live slots plus the staged result slots. */
export function xaBeWasmScrubKeepStage(live: unknown, n: unknown, fx: unknown): unknown {
  return xaBeWasmKeepRange((fx.get("K") ?? null), n, xaBeWasmSetAddList(xaBeWasmSlotIds(live, fx, null), new Map()));
}

/** Add slot indices base..base+n-1 to a keep set. */
export function xaBeWasmKeepRange(base: unknown, n: unknown, m: unknown): unknown {
  if ((n <= 0n)) {
    return m;
  } else {
    return xaBeWasmKeepRange(al_wrap((base + 1n)), al_wrap((n - 1n)), mapPut(m, base, true));
  }
}

/** Move staged stage-slot values back into destinations. */
export function xaBeWasmUnstage(dsts: unknown, j: unknown, fx: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return acc;
  } else {
    return xaBeWasmUnstage(tail(dsts), al_wrap((j + 1n)), fx, xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, (() => {
      const __th_1 = acc;
      const __th_2 = xaObjWasmLocalGet((fx.get("tsb") ?? null), __th_1);
      return xaObjWasmMem(41n, 3n, al_wrap((8n * al_wrap(((fx.get("K") ?? null) + j)))), __th_2);
    })()));
  }
}

/** Lower conversion/bit ops with a single operand. */
export function xaBeWasmEmitUnary(ins: unknown, op: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const src = ((ty === null) ? head(args) : nth(1n, args));
  const d = head(xaAirInstDsts(ins));
  const dn = xaAirVDstName(d);
  const dt = xaBeWasmTyname(xaAirVDstType(d));
  const sty = xaBeWasmOpty(src, fx);
  return xaBeWasmStrCase(
    op,
    "l.zext"(
      (
        al_equal(sty, "b1")
          ? (() => {
            const r = xaBeWasmOp(src, 127n, null, fx, mc, acc);
            return cons(xaBeWasmSet(dn, 126n, fx, cons(173n, head(r))), tail(r));
          })()
          : (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            const zm = xaBeWasmZmask(sty);
            return cons(
              xaBeWasmSet(dn, 126n, fx, ((zm === null) ? head(r) : ((zm === 4294967295n) ? cons(173n, cons(167n, head(r))) : cons(131n, xaObjWasmI64Const(zm, head(r)))))),
              tail(r)
            );
          })()
      )
    ),
    "l.sext"(
      (
        al_equal(sty, "b1")
          ? (() => {
            const r = xaBeWasmOp(src, 127n, null, fx, mc, xaObjWasmI64Const(0n, acc));
            return cons(xaBeWasmSet(dn, 126n, fx, cons(125n, cons(173n, head(r)))), tail(r));
          })()
          : (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            return cons(xaBeWasmSet(dn, 126n, fx, xaBeWasmWrap(dt, xaBeWasmWrap(sty, head(r)))), tail(r));
          })()
      )
    ),
    "l.trunc"(
      (
        al_equal(dt, "b1")
          ? (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            return cons(xaBeWasmSet(dn, 127n, fx, cons(113n, xaObjWasmI32Const(1n, cons(167n, head(r))))), tail(r));
          })()
          : (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            return cons(xaBeWasmSet(dn, 126n, fx, xaBeWasmWrap(dt, head(r))), tail(r));
          })()
      )
    ),
    "l.bitcast"(
      (() => {
        const svt = xaBeWasmVt(sty);
        const dvt = xaBeWasmVt(dt);
        if ((al_eq(xaAirVOpTag(src), sym("imm-i")) && (dvt === 124n))) {
          return cons(xaBeWasmSet(dn, 124n, fx, xaObjWasmF64ConstBits(xaAirVOpArg1(src), acc)), mc);
        } else if ((al_eq(xaAirVOpTag(src), sym("imm-i")) && (dvt === 125n))) {
          return cons(xaBeWasmSet(dn, 125n, fx, xaObjWasmF32ConstBits(xaAirVOpArg1(src), acc)), mc);
        } else {
          const r = xaBeWasmOp(src, svt, null, fx, mc, acc);
          const a1 = (((svt === 125n) && (dvt === 126n)) ? cons(172n, cons(188n, head(r))) : (((svt === 126n) && (dvt === 125n)) ? cons(190n, cons(167n, head(r))) : xaBeWasmConv(svt, dvt, head(r))));
          const a2 = (((dvt === 126n) && al_equal(dt, "i32") && (!(svt === 125n))) ? cons(196n, a1) : a1);
          return cons(xaBeWasmSet(dn, dvt, fx, a2), tail(r));
        }
      })()
    ),
    "l.not"(
      (
        al_equal(dt, "b1")
          ? (() => {
            const r = xaBeWasmOp(src, 127n, null, fx, mc, acc);
            return cons(xaBeWasmSet(dn, 127n, fx, cons(69n, head(r))), tail(r));
          })()
          : (() => {
            const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
            return cons(
              xaBeWasmSet(dn, 126n, fx, xaBeWasmWrap(dt, cons(133n, xaObjWasmI64Const(-1n, head(r))))),
              tail(r)
            );
          })()
      )
    ),
    "l.neg"(
      (() => {
        const r = xaBeWasmOp(src, 126n, null, fx, mc, xaObjWasmI64Const(0n, acc));
        return cons(xaBeWasmSet(dn, 126n, fx, xaBeWasmWrap(dt, cons(125n, head(r)))), tail(r));
      })()
    ),
    "l.clz"(
      (() => {
        const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
        return cons(xaBeWasmSet(dn, 126n, fx, cons(121n, head(r))), tail(r));
      })()
    ),
    "l.ctz"(
      (() => {
        const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
        return cons(xaBeWasmSet(dn, 126n, fx, cons(122n, head(r))), tail(r));
      })()
    ),
    "l.popcnt"(
      (() => {
        const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
        const zm = xaBeWasmZmask(dt);
        const a1 = ((zm === null) ? head(r) : cons(131n, xaObjWasmI64Const(zm, head(r))));
        return cons(xaBeWasmSet(dn, 126n, fx, cons(123n, a1)), tail(r));
      })()
    ),
    "l.bswap"(
      (() => {
        const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
        const a1 = xaObjWasmCall(nth(0n, xaBeWasmFnInfo("rt_wasm_bswap64", mc)), head(r));
        const a2 = xaBeWasmStrCase(
          dt,
          "i8"(cons(194n, head(r))),
          "i16"(cons(195n, cons(135n, xaObjWasmI64Const(48n, a1)))),
          "i32"(cons(196n, cons(135n, xaObjWasmI64Const(32n, a1)))),
          else_(a1)
        );
        return cons(xaBeWasmSet(dn, 126n, fx, a2), tail(r));
      })()
    ),
    "l.fsqrt"(
      (() => {
        const f32p = al_equal(dt, "f32");
        const r = xaBeWasmOp(src, (al_truthy(f32p) ? 125n : 124n), null, fx, mc, acc);
        return cons(
          xaBeWasmSet(dn, (al_truthy(f32p) ? 125n : 124n), fx, cons((al_truthy(f32p) ? 145n : 159n), head(r))),
          tail(r)
        );
      })()
    ),
    ("l.ffloor"("l.fceil", "l.ftrunc"))(
      (() => {
        const r = xaBeWasmOp(src, 124n, null, fx, mc, acc);
        const wop = (al_equal(op, "l.fceil") ? 155n : (al_equal(op, "l.ffloor") ? 156n : 157n));
        return cons(xaBeWasmSet(dn, 124n, fx, cons(wop, head(r))), tail(r));
      })()
    ),
    "l.cvt.i64.f64"(
      (() => {
        const sinfo = xaBeWasmFnInfo("__wasm_f64_to_i64", mc);
        const r = xaBeWasmOp(src, 124n, null, fx, mc, acc);
        if ((!(sinfo === null))) {
          return cons(xaBeWasmSet(dn, 126n, fx, xaObjWasmCall(nth(0n, sinfo), head(r))), tail(r));
        } else {
          const tf = (fx.get("tf") ?? null);
          const a1 = xaBeWasmAsm(
            head(r),
            ltee(tf),
            lget(tf),
            op(97n),
            lget(tf),
            f64b(-4332462841530417152n),
            op(102n),
            op(113n),
            lget(tf),
            f64b(4890909195324358656n),
            op(99n),
            op(113n),
            if_(126n),
            lget(tf),
            op(176n),
            else_(),
            i64(-9223372036854775808n),
            end()
          );
          return cons(xaBeWasmSet(dn, 126n, fx, a1), tail(r));
        }
      })()
    ),
    "l.cvt.f64.i64"(
      (() => {
        const f32p = al_equal(dt, "f32");
        const r = xaBeWasmOp(src, 126n, null, fx, mc, acc);
        return cons(
          xaBeWasmSet(dn, (al_truthy(f32p) ? 125n : 124n), fx, cons((al_truthy(f32p) ? 180n : 185n), head(r))),
          tail(r)
        );
      })()
    ),
    "l.cvt.f32.f64"(
      (() => {
        const r = xaBeWasmOp(src, 124n, null, fx, mc, acc);
        return cons(xaBeWasmSet(dn, 125n, fx, cons(182n, head(r))), tail(r));
      })()
    ),
    "l.cvt.f64.f32"(
      (() => {
        const r = xaBeWasmOp(src, 125n, null, fx, mc, acc);
        return cons(xaBeWasmSet(dn, 124n, fx, cons(187n, head(r))), tail(r));
      })()
    ),
    else_((() => { throw new Error(("unsupported on wasm32: " + op)); })())
  );
}

/** Lower l.rotr32 x k (32-bit rotate; sign-extended for i32 destinations, zero-extended otherwise). */
export function xaBeWasmEmitRotr32(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const d = head(xaAirInstDsts(ins));
  const r0 = xaBeWasmOp(nth(0n, args), 127n, null, fx, mc, acc);
  const r1 = xaBeWasmOp(nth(1n, args), 127n, null, fx, tail(r0), head(r0));
  const a2 = cons((al_equal(xaBeWasmTyname(xaAirVDstType(d)), "i32") ? 172n : 173n), cons(120n, head(r1)));
  return cons(xaBeWasmSet(xaAirVDstName(d), 126n, fx, a2), tail(r1));
}

/** Lower l.select c a b with numeric wasm `select`. */
export function xaBeWasmEmitSelect(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const d = head(xaAirInstDsts(ins));
  const dn = xaAirVDstName(d);
  const sk = xaBeWasmSlotOf(dn, fx);
  const vt = xaBeWasmLvt(dn, fx);
  const r0 = xaBeWasmOp(nth(1n, args), vt, null, fx, mc, xaBeWasmSlotPre(sk, fx, acc));
  const r1 = xaBeWasmOp(nth(2n, args), vt, null, fx, tail(r0), head(r0));
  const r2 = xaBeWasmOp(nth(0n, args), 127n, null, fx, tail(r1), head(r1));
  return cons(xaBeWasmSetPre(dn, sk, vt, fx, xaObjWasmSelect(head(r2))), tail(r2));
}

/** Lower l.sym.addr: function symbols become closure-thunk table slots, data symbols their linear address. */
export function xaBeWasmEmitSymAddr(ins: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const lbl = al_str(xaAirVOpArg1(head(xaAirInstArgs(ins))));
  const dn = xaAirVDstName(head(xaAirInstDsts(ins)));
  const fnm = xaBeWasmCodeLblName(lbl, mc);
  if ((fnm === null)) {
    return cons(xaBeWasmSet(dn, 126n, fx, xaBeWasmAddr64(lbl, 0n, acc)), mc);
  } else {
    return cons(xaBeWasmSet(dn, 126n, fx, cons([sym("tslot"), fnm], acc)), mc);
  }
}

/** Lower a call to the named intrinsic with no operands, storing an i64 result into the first destination. */
export function xaBeWasmEmitNullaryCall(ins: unknown, nm: unknown, pre: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const a1 = xaObjWasmCall(nth(0n, xaBeWasmFnInfo(nm, mc)), xaBeWasmAccAppend(pre, acc));
  const dsts = xaAirInstDsts(ins);
  return cons((pairp(dsts) ? xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, a1) : xaObjWasmDrop(a1)), mc);
}

/** Main per-instruction AIR-L -> wasm lowering dispatcher (every opcode lowered or rejected explicitly). */
export function xaBeWasmLowerInst(ins: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  const d0 = (pairp(dsts) ? xaAirVDstName(head(dsts)) : null);
  return xaBeWasmStrCase(
    op,
    ("h.const"("l.fix.word", "l.tag", "l.addr"))(xaBeWasmEmitSlotOp(ins, op, d0, fx, mc, acc)),
    "l.add"("l.ptr.add")(xaBeWasmAlu(ins, 124n, 106n, fx, mc, acc)),
    "l.sub"(xaBeWasmAlu(ins, 125n, 107n, fx, mc, acc)),
    "l.mul"(xaBeWasmAlu(ins, 126n, 108n, fx, mc, acc)),
    "l.and"(xaBeWasmAlu(ins, 131n, 113n, fx, mc, acc)),
    "l.or"(xaBeWasmAlu(ins, 132n, 114n, fx, mc, acc)),
    "l.xor"(xaBeWasmAlu(ins, 133n, 115n, fx, mc, acc)),
    "l.eq"(xaBeWasmCmp(ins, 81n, 70n, fx, mc, acc)),
    "l.ne"(xaBeWasmCmp(ins, 82n, 71n, fx, mc, acc)),
    "l.lt"(xaBeWasmCmp(ins, 83n, 72n, fx, mc, acc)),
    "l.le"(xaBeWasmCmp(ins, 87n, 76n, fx, mc, acc)),
    "l.gt"(xaBeWasmCmp(ins, 85n, 74n, fx, mc, acc)),
    "l.ge"(xaBeWasmCmp(ins, 89n, 78n, fx, mc, acc)),
    "l.ult"(xaBeWasmCmp(ins, 84n, 73n, fx, mc, acc)),
    "l.ule"(xaBeWasmCmp(ins, 88n, 77n, fx, mc, acc)),
    "l.ugt"(xaBeWasmCmp(ins, 86n, 75n, fx, mc, acc)),
    "l.uge"(xaBeWasmCmp(ins, 90n, 79n, fx, mc, acc)),
    "l.shl"(xaBeWasmShift(ins, "shl", fx, mc, acc)),
    "l.shr"(xaBeWasmShift(ins, "shr", fx, mc, acc)),
    "l.sar"(xaBeWasmShift(ins, "sar", fx, mc, acc)),
    "l.add.ovf"(xaBeWasmOvf(ins, "add", fx, mc, acc)),
    "l.sub.ovf"(xaBeWasmOvf(ins, "sub", fx, mc, acc)),
    "l.mul.ovf"(xaBeWasmMulOvf(ins, fx, mc, acc)),
    "l.add.c"(xaBeWasmOvf(ins, "addc", fx, mc, acc)),
    "l.sub.c"(xaBeWasmOvf(ins, "subc", fx, mc, acc)),
    "l.sdiv"(xaBeWasmDivrem(ins, "sdiv", fx, mc, acc)),
    "l.udiv"(xaBeWasmDivrem(ins, "udiv", fx, mc, acc)),
    "l.srem"(xaBeWasmDivrem(ins, "srem", fx, mc, acc)),
    "l.urem"(xaBeWasmDivrem(ins, "urem", fx, mc, acc)),
    "l.mulh"("l.umulh")(
      (() => {
        const r = xaBeWasmOp2(args, 126n, fx, mc, acc);
        return cons(
          xaBeWasmSet(d0, 126n, fx, xaObjWasmCall(
            nth(0n, xaBeWasmFnInfo((al_equal(op, "l.mulh") ? "rt_wasm_mulh" : "rt_wasm_umulh"), mc)),
            head(r)
          )),
          tail(r)
        );
      })()
    ),
    "l.select"(xaBeWasmEmitSelect(ins, fx, mc, acc)),
    ("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(xaBeWasmMove(ins, fx, mc, acc)),
    ("l.load"("l.load.imm", "l.load.acq", "l.load.sc"))(xaBeWasmEmitLoadOpt(ins, bi, ii, fx, mc, acc)),
    ("l.store"("l.store.rel", "l.store.sc"))(xaBeWasmEmitStoreOpt(ins, bi, ii, fx, mc, acc)),
    "l.loadx"(xaBeWasmEmitLoadxOpt(ins, bi, ii, fx, mc, acc)),
    "l.storex"(xaBeWasmEmitStorexOpt(ins, bi, ii, fx, mc, acc)),
    "l.store.wb"(xaBeWasmEmitStoreWb(ins, fx, mc, acc)),
    "l.alloc"(xaBeWasmEmitAlloc(ins, bi, ii, fx, mc, acc)),
    "l.alloc.fill"(xaBeWasmEmitAllocFill(ins, bi, ii, fx, mc, acc)),
    "l.alloca"(
      (() => {
        const off = ((fx.get("alloca") ?? null).get(d0) ?? null);
        return cons(
          xaBeWasmSet(d0, 126n, fx, (
            (off === 0n)
              ? xaBeWasmAsm(acc, lget((fx.get("tlow") ?? null)), op(173n))
              : xaBeWasmAsm(acc, lget((fx.get("tlow") ?? null)), op(173n), i64(off), op(124n))
          )),
          mc
        );
      })()
    ),
    "l.hp.get"(cons(xaBeWasmSet(d0, 126n, fx, xaObjWasmGlobalGet(xaBeWasmGHp(), acc)), mc)),
    "l.hl.get"(cons(xaBeWasmSet(d0, 126n, fx, xaObjWasmGlobalGet(xaBeWasmGHl(), acc)), mc)),
    "l.fp.get"(cons(xaBeWasmSet(d0, 126n, fx, xaObjWasmGlobalGet(xaBeWasmGFp(), acc)), mc)),
    "l.clo.self"(cons(xaBeWasmSet(d0, 126n, fx, xaObjWasmGlobalGet(xaBeWasmGClo(), acc)), mc)),
    "l.hp.set"(
      (() => {
        const r = xaBeWasmOp(head(args), 126n, null, fx, mc, acc);
        return cons(xaObjWasmGlobalSet(xaBeWasmGHp(), head(r)), tail(r));
      })()
    ),
    "l.hl.set"(
      (() => {
        const r = xaBeWasmOp(head(args), 126n, null, fx, mc, acc);
        return cons(xaObjWasmGlobalSet(xaBeWasmGHl(), head(r)), tail(r));
      })()
    ),
    "l.sym.addr"(xaBeWasmEmitSymAddr(ins, fx, mc, acc)),
    "l.tc.load"(xaBeWasmEmitTcLoad(ins, fx, mc, acc)),
    "l.tc.store"(xaBeWasmEmitTcStore(ins, fx, mc, acc)),
    "l.memcpy"(xaBeWasmEmitMemBulk(ins, true, fx, mc, acc)),
    "l.memset"(xaBeWasmEmitMemBulk(ins, null, fx, mc, acc)),
    "l.cas"(xaBeWasmEmitAtomic(ins, "cas", fx, mc, acc)),
    "l.xadd"(xaBeWasmEmitAtomic(ins, "xadd", fx, mc, acc)),
    "l.xchg"(xaBeWasmEmitAtomic(ins, "xchg", fx, mc, acc)),
    "l.fadd"(xaBeWasmFbin(ins, 160n, 146n, fx, mc, acc)),
    "l.fsub"(xaBeWasmFbin(ins, 161n, 147n, fx, mc, acc)),
    "l.fmul"(xaBeWasmFbin(ins, 162n, 148n, fx, mc, acc)),
    "l.fdiv"(xaBeWasmFbin(ins, 163n, 149n, fx, mc, acc)),
    "l.fma"(xaBeWasmEmitFma(ins, null, fx, mc, acc)),
    "l.fmsub"(xaBeWasmEmitFma(ins, true, fx, mc, acc)),
    "l.f16.widen"(xaBeWasmEmitF16(ins, true, fx, mc, acc)),
    "l.f16.narrow"(xaBeWasmEmitF16(ins, null, fx, mc, acc)),
    "l.fcmp"(xaBeWasmFcmp(ins, fx, mc, acc)),
    "l.fmin"("l.fmax")(xaBeWasmFminmax(ins, fx, mc, acc)),
    ("l.zext"(
      "l.sext",
      "l.trunc",
      "l.bitcast",
      "l.not",
      "l.neg",
      "l.clz",
      "l.ctz",
      "l.popcnt",
      "l.bswap",
      "l.fsqrt",
      "l.ffloor",
      "l.fceil",
      "l.ftrunc",
      "l.cvt.i64.f64",
      "l.cvt.f64.i64",
      "l.cvt.f32.f64",
      "l.cvt.f64.f32"
    ))(xaBeWasmEmitUnary(ins, op, fx, mc, acc)),
    "l.rotr32"(xaBeWasmEmitRotr32(ins, fx, mc, acc)),
    "l.cycles"(xaBeWasmEmitNullaryCall(ins, "rt_wasm_clock_ns", xaObjWasmI64Const(1n, null), fx, mc, acc)),
    "l.cpu.has"(cons(xaBeWasmSet(d0, 126n, fx, xaObjWasmI64Const(0n, acc)), mc)),
    "l.fence"(
      (
        al_truthy(xaAirVIoFenceOrd(args, xaAirInstAttrs(ins)))
          ? (() => { throw new Error("unsupported on wasm32: native hardware I/O fence"); })()
          : cons(acc, mc)
      )
    ),
    ("l.spin-hint"("l.icache.flush", "v.zeroupper"))(cons(acc, mc)),
    "l.sys"(xaBeWasmEmitSys(ins, bi, ii, fx, mc, acc)),
    ("call"("call.u", "call.rt"))(xaBeWasmEmitCall(ins, bi, ii, fx, mc, acc)),
    "call.clo"("h.mv.call")(xaBeWasmEmitCallClo(ins, bi, ii, fx, mc, acc)),
    "call.ext"("call.ext.raw")(xaBeWasmEmitCallExt(ins, bi, ii, fx, mc, acc)),
    "h.clo.new"(xaBeWasmEmitCloNew(ins, bi, ii, fx, mc, acc)),
    "h.arena.enter"(
      (() => {
        const xs = xaBeWasmAcross(bi, ii, fx);
        return cons(
          xaBeWasmAsm(
            acc,
            xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx),
            call(nth(0n, xaBeWasmFnInfo("rt_arena_enter", mc))),
            xaBeWasmReloadAt(bi, ii, xs, fx)
          ),
          mc
        );
      })()
    ),
    "h.arena.exit"(xaBeWasmEmitArenaExit(ins, bi, ii, fx, mc, acc)),
    ("v.add"("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(xaBeWasmEmitVbin(ins, op, fx, mc, acc)),
    "v.sqrt"(xaBeWasmEmitVsqrt(ins, fx, mc, acc)),
    "v.fma"(xaBeWasmEmitVfma(ins, fx, mc, acc)),
    "v.f16.widen"(xaBeWasmEmitVf16(ins, true, fx, mc, acc)),
    "v.f16.narrow"(xaBeWasmEmitVf16(ins, null, fx, mc, acc)),
    "v.sdot"(xaBeWasmEmitVsdot(ins, fx, mc, acc)),
    "v.pack"("v.packh")(xaBeWasmEmitVpack(ins, fx, mc, acc)),
    "v.broadcast"(xaBeWasmEmitVbcast(ins, fx, mc, acc)),
    "v.extract"(xaBeWasmEmitVextract(ins, fx, mc, acc)),
    "v.movemask"(xaBeWasmEmitVmovemask(ins, fx, mc, acc)),
    "v.widen"(xaBeWasmEmitVwiden(ins, fx, mc, acc)),
    "v.reduce"(xaBeWasmEmitVreduce(ins, fx, mc, acc)),
    "v.load"(xaBeWasmEmitVmem(ins, bi, ii, null, fx, mc, acc)),
    "v.store"(xaBeWasmEmitVmem(ins, bi, ii, true, fx, mc, acc)),
    else_((() => { throw new Error(("unsupported on wasm32: AIR-L op " + op)); })())
  );
}

/** Wasm valtype of an FFI scalar type at the host boundary (i64/u64/int -> i64, f64, f32, else i32). */
export function xaBeWasmFfiVt(ty: unknown): unknown {
  const s = al_str(ty);
  if ((al_equal(s, "i64") || al_equal(s, "u64") || al_equal(s, "int"))) {
    return 126n;
  } else if (al_equal(s, "f64")) {
    return 124n;
  } else if (al_equal(s, "f32")) {
    return 125n;
  } else {
    return 127n;
  }
}

/**
 * Lower call.ext / call.ext.raw to a declared extern-c host import (fail closed for any other symbol). The import runs
 * inside a host import record, so an export the host re-enters can roll back to this call site and the caller resumes
 * on its own shadow frame and arena state even if the host caught a trap of a nested export.
 */
export function xaBeWasmEmitCallExt(ins: unknown, bi: unknown, ii: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const sym_2 = al_str(xaAirVOpArg1(head(args)));
  const imp = ((mc.get("imports") ?? null).get(sym_2) ?? null);
  if ((imp === null)) {
    throw new Error(("unsupported on wasm32: call.ext " + sym_2 + " (only declared extern-c host imports are callable)"));
  } else {
    const cargs = tail(tail(args));
    const pvts = nth(1n, imp);
    const xs = xaBeWasmAcross(bi, ii, fx);
    const a0 = xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc);
    const r = xaBeWasmExtArgs(cargs, pvts, fx, mc, a0);
    const a1 = (() => {
      const __th_1 = head(r);
      const __th_2 = xaBeWasmHostEnter(fx, mc, __th_1);
      const __th_3 = xaObjWasmCall(nth(0n, imp), __th_2);
      return xaObjWasmCall(xaBeWasmFidx("rt_wasm_host_return", mc), __th_3);
    })();
    const rvt = nth(2n, imp);
    const dsts = xaAirInstDsts(ins);
    const a2 = ((dsts === null) ? ((rvt === null) ? a1 : xaObjWasmDrop(a1)) : ((rvt === null) ? xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, xaObjWasmI64Const(0n, a1)) : ((rvt === 127n) ? xaBeWasmSet(xaAirVDstName(head(dsts)), 126n, fx, cons((al_truthy(nth(3n, imp)) ? 172n : 173n), a1)) : xaBeWasmSet(xaAirVDstName(head(dsts)), rvt, fx, a1))));
    return cons(xaBeWasmReloadAt(bi, ii, xs, fx, a2), tail(r));
  }
}

/** Push extern-call arguments converted to their host valtypes (i64 raw words wrap to i32 where needed). */
export function xaBeWasmExtArgs(ops: unknown, vts: unknown, fx: unknown, mc: unknown, acc: unknown): unknown {
  if (((ops === null) || (vts === null))) {
    return cons(acc, mc);
  } else {
    const r = xaBeWasmOp(head(ops), ((head(vts) === 127n) ? 126n : head(vts)), null, fx, mc, acc);
    return xaBeWasmExtArgs(tail(ops), tail(vts), fx, tail(r), ((head(vts) === 127n) ? cons(167n, head(r)) : head(r)));
  }
}

/**
 * Push a host import record ({previous record, $fp, arena depth, FFI cleanup head, c-str scratch top, $act}) below
 * $ssp, publish it as $imp_rec and clear the in-wasm flag for the host call; the call arguments stay on the operand
 * stack. A record that would reach the 64 KiB red zone raises the recoverable Stack overflow error instead.
 * rt_wasm_host_return pops the record once the import returns.
 */
export function xaBeWasmHostEnter(fx: unknown, mc: unknown, acc: unknown): unknown {
  const ta = (fx.get("ta") ?? null);
  return xaBeWasmAsm(
    acc,
    gget(xaBeWasmGSsp()),
    i64(xaBeWasmHostRecSize()),
    op(125n),
    ltee(ta),
    i64(xaBeWasmShadowSoftMc(mc)),
    op(83n),
    trapIf("rt_sb_stack_err", mc),
    lget(ta),
    gset(xaBeWasmGSsp()),
    lget(ta),
    op(167n),
    gget(xaBeWasmGImpRec()),
    mem(55n, 3n, 0n),
    lget(ta),
    op(167n),
    gget(xaBeWasmGFp()),
    mem(55n, 3n, 8n),
    lget(ta),
    op(167n),
    i32(xaBeWasmTcArenaDepth()),
    mem(41n, 3n, 0n),
    mem(55n, 3n, 16n),
    lget(ta),
    op(167n),
    i32(xaBeWasmTcFfiTop()),
    mem(41n, 3n, 0n),
    mem(55n, 3n, 24n),
    lget(ta),
    op(167n),
    i32(xaBeWasmTcCstrTop()),
    mem(41n, 3n, 0n),
    mem(55n, 3n, 32n),
    lget(ta),
    op(167n),
    gget(xaBeWasmGAct()),
    op(173n),
    mem(55n, 3n, 40n),
    lget(ta),
    gset(xaBeWasmGImpRec()),
    i32(0n),
    gset(xaBeWasmGAct())
  );
}

/** Return the `__wasm_w<sk>` stub index when slot `sk` has an outlined compact store stub outside hot loop blocks. */
export function xaBeWasmWslotId(sk: unknown, fx: unknown): unknown {
  if ((sk === null)) {
    return null;
  } else {
    const wm = (fx.get("wslot-m") ?? null);
    const ilb = (fx.get("in-loop-blks") ?? null);
    const bi = (fx.get("cur-bi") ?? null);
    if (((wm === null) ||
      ((!(ilb === null)) && (!(bi === null)) && (!((ilb.get(bi) ?? null) === null))))) {
      return null;
    } else {
      return (wm.get(sk) ?? null);
    }
  }
}

/** Single-level biased-memarg load stub `(base: i64) -> i64` at constant offset `off` for width `nb`. */
export function xaBeWasmLdKBody(off: unknown, nb: unknown, memop: unknown, al: unknown, mc: unknown): unknown {
  return [
    [126n],
    xaBeWasmAsm(
      null,
      lget(0n),
      i64((off - 4096n)),
      op(124n),
      ltee(1n),
      gget(xaBeWasmGLim(nb)),
      op(86n),
      trapIf("rt_wasm_oob_trap", mc),
      lget(1n),
      op(167n),
      mem(memop, al, 4096n)
    )
  ];
}

/** Single-level biased-memarg load stub `(base: i64, off: i64) -> i64` for width `nb`. */
export function xaBeWasmLdOBody(nb: unknown, memop: unknown, al: unknown, mc: unknown): unknown {
  return [
    [126n],
    xaBeWasmAsm(
      null,
      lget(0n),
      lget(1n),
      op(124n),
      i64(4096n),
      op(125n),
      ltee(2n),
      gget(xaBeWasmGLim(nb)),
      op(86n),
      trapIf("rt_wasm_oob_trap", mc),
      lget(2n),
      op(167n),
      mem(memop, al, 4096n)
    )
  ];
}

/** Single-level biased-memarg store stub `(base: i64, val: i64) -> ()` at constant offset `off` for width `nb`. */
export function xaBeWasmStKBody(off: unknown, nb: unknown, memop: unknown, al: unknown, mc: unknown): unknown {
  return [
    [126n],
    xaBeWasmAsm(
      null,
      lget(0n),
      i64((off - 4096n)),
      op(124n),
      ltee(2n),
      gget(xaBeWasmGLim(nb)),
      op(86n),
      trapIf("rt_wasm_oob_trap", mc),
      lget(2n),
      op(167n),
      lget(1n),
      mem(memop, al, 4096n)
    )
  ];
}

/** Single-level biased-memarg store stub `(base: i64, off: i64, val: i64) -> ()` for width `nb`. */
export function xaBeWasmStOBody(nb: unknown, memop: unknown, al: unknown, mc: unknown): unknown {
  return [
    [126n],
    xaBeWasmAsm(
      null,
      lget(0n),
      lget(1n),
      op(124n),
      i64(4096n),
      op(125n),
      ltee(3n),
      gget(xaBeWasmGLim(nb)),
      op(86n),
      trapIf("rt_wasm_oob_trap", mc),
      lget(3n),
      op(167n),
      lget(2n),
      mem(memop, al, 4096n)
    )
  ];
}

/** Single-level biased-memarg indexed load stub `(base: i64, idx: i64) -> i64` with shift `sh` and offset `off`. */
export function xaBeWasmLdxKBody(sh: unknown, off: unknown, nb: unknown, memop: unknown, al: unknown, mc: unknown): unknown {
  const idxA = (
    (sh === 0n)
      ? xaBeWasmAsm(null, lget(0n), lget(1n), op(124n))
      : xaBeWasmAsm(null, lget(0n), lget(1n), i64(sh), op(134n), op(124n))
  );
  return [
    [126n],
    xaBeWasmAsm(
      idxA,
      i64((off - 4096n)),
      op(124n),
      ltee(2n),
      gget(xaBeWasmGLim(nb)),
      op(86n),
      trapIf("rt_wasm_oob_trap", mc),
      lget(2n),
      op(167n),
      mem(memop, al, 4096n)
    )
  ];
}

/** Single-level biased-memarg indexed store stub `(base: i64, idx: i64, val: i64) -> ()` with shift `sh` and offset `off`. */
export function xaBeWasmStxKBody(sh: unknown, off: unknown, nb: unknown, memop: unknown, al: unknown, mc: unknown): unknown {
  const idxA = (
    (sh === 0n)
      ? xaBeWasmAsm(null, lget(0n), lget(1n), op(124n))
      : xaBeWasmAsm(null, lget(0n), lget(1n), i64(sh), op(134n), op(124n))
  );
  return [
    [126n],
    xaBeWasmAsm(
      idxA,
      i64((off - 4096n)),
      op(124n),
      ltee(3n),
      gget(xaBeWasmGLim(nb)),
      op(86n),
      trapIf("rt_wasm_oob_trap", mc),
      lget(3n),
      op(167n),
      lget(2n),
      mem(memop, al, 4096n)
    )
  ];
}

/** Single-level biased-memarg indexed load stub `(base: i64, idx: i64, off: i64) -> i64` with shift `sh`. */
export function xaBeWasmLdxOBody(sh: unknown, nb: unknown, memop: unknown, al: unknown, mc: unknown): unknown {
  return [
    [126n],
    xaBeWasmAsm(
      null,
      lget(0n),
      lget(1n),
      i64(sh),
      op(134n),
      op(124n),
      lget(2n),
      op(124n),
      i64(4096n),
      op(125n),
      ltee(3n),
      gget(xaBeWasmGLim(nb)),
      op(86n),
      trapIf("rt_wasm_oob_trap", mc),
      lget(3n),
      op(167n),
      mem(memop, al, 4096n)
    )
  ];
}

/** Single-level biased-memarg indexed store stub `(base: i64, idx: i64, off: i64, val: i64) -> ()` with shift `sh`. */
export function xaBeWasmStxOBody(sh: unknown, nb: unknown, memop: unknown, al: unknown, mc: unknown): unknown {
  return [
    [126n],
    xaBeWasmAsm(
      null,
      lget(0n),
      lget(1n),
      i64(sh),
      op(134n),
      op(124n),
      lget(2n),
      op(124n),
      i64(4096n),
      op(125n),
      ltee(4n),
      gget(xaBeWasmGLim(nb)),
      op(86n),
      trapIf("rt_wasm_oob_trap", mc),
      lget(4n),
      op(167n),
      lget(3n),
      mem(memop, al, 4096n)
    )
  ];
}

/** Resolve a specialized fixed-offset indexed load stub info for `(mty, scale, const-off)`, or nil. */
export function xaBeWasmLdxSpecStub(mty: unknown, sk: unknown, ok: unknown, mc: unknown): unknown {
  if ((ok === null)) {
    return null;
  } else if (((sk === 4n) && al_equal(mty, "i32") && (ok === 11n))) {
    return xaBeWasmFnInfo("__wasm_ld32_x4_11", mc);
  } else if (((sk === 8n) && (xaBeWasmMemVt(mty) === 126n) && (xaBeWasmMemWidth(mty) === 8n) && (ok === 11n))) {
    return xaBeWasmFnInfo("__wasm_ld64_x8_11", mc);
  } else if (((sk === 1n) && al_equal(mty, "i8") && (ok === 14n))) {
    return xaBeWasmFnInfo("__wasm_ld8_x1_14", mc);
  } else if (((sk === 1n) && al_equal(mty, "i8") && (ok === 11n))) {
    return xaBeWasmFnInfo("__wasm_ld8_x1_11", mc);
  } else {
    return null;
  }
}

/** Resolve a general indexed load stub info for `(mty, scale)`, or nil. */
export function xaBeWasmLdxGenStub(mty: unknown, sk: unknown, mc: unknown): unknown {
  if (((sk === 8n) && (xaBeWasmMemVt(mty) === 126n) && (xaBeWasmMemWidth(mty) === 8n))) {
    return xaBeWasmFnInfo("__wasm_ld64_x8", mc);
  } else if (((sk === 4n) && al_equal(mty, "i32"))) {
    return xaBeWasmFnInfo("__wasm_ld32_x4", mc);
  } else {
    return null;
  }
}

/** Resolve a specialized fixed-offset indexed store stub info for `(mty, scale, const-off)`, or nil. */
export function xaBeWasmStxSpecStub(mty: unknown, sk: unknown, ok: unknown, mc: unknown): unknown {
  if ((ok === null)) {
    return null;
  } else if (((sk === 4n) && al_equal(mty, "i32") && (ok === 11n))) {
    return xaBeWasmFnInfo("__wasm_st32_x4_11", mc);
  } else if (((sk === 8n) && (xaBeWasmMemVt(mty) === 126n) && (xaBeWasmMemWidth(mty) === 8n) && (ok === 11n))) {
    return xaBeWasmFnInfo("__wasm_st64_x8_11", mc);
  } else if (((sk === 1n) && al_equal(mty, "i8") && (ok === 11n))) {
    return xaBeWasmFnInfo("__wasm_st8_x1_11", mc);
  } else if (((sk === 1n) && al_equal(mty, "i8") && (ok === 19n))) {
    return xaBeWasmFnInfo("__wasm_st8_x1_19", mc);
  } else {
    return null;
  }
}

/** Resolve a general indexed store stub info for `(mty, scale)`, or nil. */
export function xaBeWasmStxGenStub(mty: unknown, sk: unknown, mc: unknown): unknown {
  if (((sk === 8n) && (xaBeWasmMemVt(mty) === 126n) && (xaBeWasmMemWidth(mty) === 8n))) {
    return xaBeWasmFnInfo("__wasm_st64_x8", mc);
  } else if (((sk === 4n) && al_equal(mty, "i32"))) {
    return xaBeWasmFnInfo("__wasm_st32_x4", mc);
  } else {
    return null;
  }
}

/** Record a named stub entry `(tag . aux)` into `m` when `nm` is registered in `mc`. */
// local
function xaBeWasmSpPut(nm: unknown, tag: unknown, auxNm: unknown, mc: unknown, m: unknown): unknown {
  const i0 = xaBeWasmFnInfo(nm, mc);
  if ((i0 === null)) {
    return m;
  } else {
    const aux = (
      (auxNm === null)
        ? null
        : (() => {
          const ia = xaBeWasmFnInfo(auxNm, mc);
          if ((ia === null)) {
            return null;
          } else {
            return nth(0n, ia);
          }
        })()
    );
    return mapPut(m, nth(0n, i0), cons(tag, aux));
  }
}

/** Populate `__wasm_r0..15` rslot entries into stub-peephole map `m`. */
// local
function xaBeWasmSpRslots(k: unknown, mc: unknown, m: unknown): unknown {
  if ((k >= 16n)) {
    return m;
  } else {
    return xaBeWasmSpRslots(al_wrap((k + 1n)), mc, xaBeWasmSpPut(("__wasm_r" + al_str(k)), sym("rslot"), null, mc, m));
  }
}

/** Pure leaf body for multi-value fixnum-tag + overflow check `(x: i64) -> (cmp_i32, x << 3)` (`cmp` = 82 ne or 81 eq). */
export function xaBeWasmShl3ChkBody(cmp: unknown): unknown {
  return [
    [126n],
    xaBeWasmAsm(
      null,
      lget(0n),
      i64(3n),
      op(134n),
      ltee(1n),
      i64(3n),
      op(135n),
      lget(0n),
      op(cmp),
      lget(1n)
    )
  ];
}

/** Pure leaf body for outlined tag check `(x & 7) <cmp> k` (`cmp` = 81 eq or 82 ne). */
export function xaBeWasmTagChkBody(k: unknown, cmp: unknown): unknown {
  return [null, xaBeWasmAsm(null, lget(0n), i64(7n), op(131n), i64(k), op(cmp))];
}

/** Outlined tagged-vector writability wrapper `(v: i64) -> i64`: calls `rt_w1d_vec_writable(v - 5)`. */
export function xaBeWasmVecWrBody(mc: unknown): unknown {
  const wi = xaBeWasmFnInfo("rt_w1d_vec_writable", mc);
  if ((wi === null)) {
    return [null, xaObjWasmUnreachable(null)];
  } else {
    return [null, xaBeWasmAsm(null, lget(0n), i64(5n), op(125n), rcall(nth(0n, wi), mc))];
  }
}

/**
 * Mark every peephole-synthesizable target stub in `stub-m` live in `live-seen` so `finish-prep` builds its body
 * (any stub remaining uncalled after rewriting is still dropped by `xa-obj-wasm-pp-shake` / `xa-be-wasm-shake-compact`).
 */
// local
function xaBeWasmSpLiveLoop(ks: unknown, stubM: unknown, seen: unknown): unknown {
  if ((ks === null)) {
    return seen;
  } else {
    const k = head(ks);
    const v = (stubM.get(k) ?? null);
    const seen1 = (numberp(v) ? mapPut(seen, v, true) : ((pairp(v) && numberp(tail(v))) ? mapPut(seen, tail(v), true) : seen));
    return xaBeWasmSpLiveLoop(tail(ks), stubM, seen1);
  }
}

/** Return `live-seen` augmented with peephole target stubs present in `stub-m`. */
export function xaBeWasmStubPeepLive(stubM: unknown, liveSeen: unknown): unknown {
  if (((stubM === null) || (al_len(stubM) === 0n))) {
    return liveSeen;
  } else {
    return xaBeWasmSpLiveLoop(mapKeys(stubM), stubM, liveSeen);
  }
}

/** Build module-level stub index map for pre-pp narrow-load, void-pro, compact tag-check, and post-coloring rslot passes. */
export function xaBeWasmStubPeepMap(mc: unknown): unknown {
  const m0 = (() => {
    const __th_1 = new Map();
    const __th_2 = xaBeWasmSpPut("__wasm_ld8", sym("ld8"), "__wasm_ld8u", mc, __th_1);
    const __th_3 = xaBeWasmSpPut("__wasm_ld8_o", sym("ld8"), "__wasm_ld8u_o", mc, __th_2);
    const __th_4 = xaBeWasmSpPut("__wasm_ld8_x1_14", sym("ld8"), "__wasm_ld8u_x1_14", mc, __th_3);
    const __th_5 = xaBeWasmSpPut("__wasm_ld8_x1_11", sym("ld8"), "__wasm_ld8u_x1_11", mc, __th_4);
    const __th_6 = xaBeWasmSpPut("__wasm_ld32", sym("ld32"), null, mc, __th_5);
    const __th_7 = xaBeWasmSpPut("__wasm_ld32_o", sym("ld32"), null, mc, __th_6);
    const __th_8 = xaBeWasmSpPut("__wasm_ld32_x4", sym("ld32"), null, mc, __th_7);
    const __th_9 = xaBeWasmSpPut("__wasm_ld32_x4_11", sym("ld32"), null, mc, __th_8);
    const __th_10 = xaBeWasmSpPut("__wasm_pro", sym("pro"), "__wasm_pro_v", mc, __th_9);
    const __th_11 = xaBeWasmSpPut("__wasm_pro_ng", sym("pro"), "__wasm_pro_v_ng", mc, __th_10);
    return xaBeWasmSpRslots(0n, mc, __th_11);
  })();
  if ((!(al_truthy(xaBeWasmO(mc, "compact"))))) {
    return m0;
  } else {
    const wi = xaBeWasmFnInfo("rt_w1d_vec_writable", mc);
    const vw = xaBeWasmFnInfo("__wasm_vec_wr", mc);
    const m1 = (
      ((!(wi === null)) && (!(vw === null)))
        ? mapPut(m0, sym("vec-wr"), cons(nth(0n, wi), nth(0n, vw)))
        : m0
    );
    const t1n = xaBeWasmFnInfo("__wasm_tag1_ne", mc);
    const t1e = xaBeWasmFnInfo("__wasm_tag1_eq", mc);
    const t5n = xaBeWasmFnInfo("__wasm_tag5_ne", mc);
    const t5e = xaBeWasmFnInfo("__wasm_tag5_eq", mc);
    const t2n = xaBeWasmFnInfo("__wasm_tag2_ne", mc);
    const t2e = xaBeWasmFnInfo("__wasm_tag2_eq", mc);
    const sn = xaBeWasmFnInfo("__wasm_shl3_ovf", mc);
    const se = xaBeWasmFnInfo("__wasm_shl3_ok", mc);
    const m2 = (
      ((sn === null) || (se === null))
        ? m1
        : mapPut(mapPut(m1, sym("sh3n"), nth(0n, sn)), sym("sh3e"), nth(0n, se))
    );
    return xaBeWasmStubPeepMapExt(
      mc,
      (((t1n === null) ||
        (t1e === null) ||
        (t5n === null) ||
        (t5e === null) ||
        (t2n === null) ||
        (t2e === null)) ? m2 : mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(m2, sym("t1n"), nth(0n, t1n)), sym("t1e"), nth(0n, t1e)), sym("t5n"), nth(0n, t5n)), sym("t5e"), nth(0n, t5e)), sym("t2n"), nth(0n, t2n)), sym("t2e"), nth(0n, t2e)))
    );
  }
}

/** Fold `call __wasm_ld8*` + `i64.const 255; i64.and` -> `call __wasm_ld8u*`, drop redundant `extend{8,32}_s`, and unscale. */
// local
function xaBeWasmPeepStubCall(fi: unknown, ent: unknown, rest: unknown, acc: unknown): unknown {
  const tag = head(ent);
  const sk1 = xaObjWasmPpSkipDbg(rest, null);
  const r1 = head(sk1);
  const d1 = tail(sk1);
  const hit = ((al_eq(tag, sym("ld8")) &&
    (!(tail(ent) === null)) &&
    pairp(r1) &&
    (!pairp(head(r1))) &&
    (head(r1) === 66n)) ? (() => {
    const sl = xaBeWasmPeepSleb(tail(r1), 0n, 1n);
    const sk2 = (al_equal(head(sl), 255n) ? xaObjWasmPpSkipDbg(tail(sl), d1) : null);
    const r2 = ((sk2 === null) ? null : head(sk2));
    if ((pairp(r2) && (!pairp(head(r2))) && (head(r2) === 131n))) {
      return [tail(ent), tail(r2), tail(sk2)];
    } else {
      return null;
    }
  })() : ((al_eq(tag, sym("ld8")) && pairp(r1) && (!pairp(head(r1))) && (head(r1) === 194n)) ? [fi, tail(r1), d1] : ((al_eq(tag, sym("ld32")) && pairp(r1) && (!pairp(head(r1))) && (head(r1) === 196n)) ? [fi, tail(r1), d1] : null)));
  const nfi = ((hit === null) ? fi : nth(0n, hit));
  const after = ((hit === null) ? rest : nth(1n, hit));
  const a1 = (
    (hit === null)
      ? xaObjWasmCall(nfi, acc)
      : xaObjWasmPpRevcat(reverse(nth(2n, hit)), xaObjWasmCall(nfi, acc))
  );
  const un = xaBeWasmPeepNarrowUnscale(after, a1);
  if ((!(un === null))) {
    return cons(nth(0n, un), nth(2n, un));
  } else {
    return cons(after, a1);
  }
}

/** Match compact `i64.const 7; i64.and; i64.const K; i64.{eq,ne}` (+ optional `i32.eqz`) -> `call __wasm_tagK_{eq,ne}`. */
// local
function xaBeWasmPeepTagChk(rest: unknown, stubM: unknown, acc: unknown): unknown {
  if ((((stubM.get(sym("t1n")) ?? null) === null) ||
    (!(pairp(rest) && (!pairp(head(rest))) && (head(rest) === 7n))))) {
    return null;
  } else {
    const sk1 = xaObjWasmPpSkipDbg(tail(rest), null);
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
        (!pairp(head(tail(r2))))))) {
        return null;
      } else {
        const k = head(tail(r2));
        const sk3 = xaObjWasmPpSkipDbg(tail(tail(r2)), tail(sk2));
        const r3 = head(sk3);
        if ((!(((k === 1n) || (k === 2n) || (k === 5n)) &&
          pairp(r3) &&
          (!pairp(head(r3))) &&
          ((head(r3) === 81n) || (head(r3) === 82n))))) {
          return null;
        } else {
          const op3 = head(r3);
          const sk4 = xaObjWasmPpSkipDbg(tail(r3), tail(sk3));
          const r4 = head(sk4);
          const inv = (pairp(r4) && (al_bool((!pairp(head(r4)))) && al_bool((head(r4) === 69n))));
          const eqp = (al_truthy(inv) ? al_bool((op3 === 82n)) : al_bool((op3 === 81n)));
          const key = ((k === 1n) ? (al_truthy(eqp) ? sym("t1e") : sym("t1n")) : ((k === 5n) ? (al_truthy(eqp) ? sym("t5e") : sym("t5n")) : (al_truthy(eqp) ? sym("t2e") : sym("t2n"))));
          const fi = (stubM.get(key) ?? null);
          const after = (al_truthy(inv) ? tail(r4) : tail(r3));
          const dbgs = (al_truthy(inv) ? tail(sk4) : tail(sk3));
          return cons(after, xaObjWasmCall(fi, xaObjWasmPpRevcat(reverse(dbgs), acc)));
        }
      }
    }
  }
}

/** Match compact `i64.const 5; i64.sub; call rt_w1d_vec_writable` -> `call __wasm_vec_wr`. */
// local
function xaBeWasmPeepVecWr(rest: unknown, stubM: unknown, acc: unknown): unknown {
  const vw = (stubM.get(sym("vec-wr")) ?? null);
  if (((vw === null) || (!(pairp(rest) && (!pairp(head(rest))) && (head(rest) === 5n))))) {
    return null;
  } else {
    const sk1 = xaObjWasmPpSkipDbg(tail(rest), null);
    const r1 = head(sk1);
    if ((!(pairp(r1) && (!pairp(head(r1))) && (head(r1) === 125n)))) {
      return null;
    } else {
      const sk2 = xaObjWasmPpSkipDbg(tail(r1), tail(sk1));
      const r2 = head(sk2);
      if ((pairp(r2) && (!pairp(head(r2))) && (head(r2) === 16n))) {
        const ul = xaObjWasmPpUleb(tail(r2), 0n, 1n);
        if ((head(ul) === head(vw))) {
          return cons(tail(ul), xaObjWasmCall(tail(vw), xaObjWasmPpRevcat(reverse(tail(sk2)), acc)));
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Match either `local.tee v` (`34 v`) or `local.set v; local.get v` (`33 v; 32 v`) at head of `xs`: `(list v rest dbgs)` or nil. */
// local
function xaBeWasmMatchTee(xs: unknown): unknown {
  if (((xs === null) || pairp(head(xs)))) {
    return null;
  } else if ((head(xs) === 34n)) {
    const u = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    return [head(u), tail(u), null];
  } else if ((head(xs) === 33n)) {
    const u1 = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    const sk = xaObjWasmPpSkipDbg(tail(u1), null);
    const r1 = head(sk);
    if ((pairp(r1) && (!pairp(head(r1))) && (head(r1) === 32n))) {
      const u2 = xaObjWasmPpUleb(tail(r1), 0n, 1n);
      if ((head(u2) === head(u1))) {
        return [head(u1), tail(u2), tail(sk)];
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
 * Match compact `tee A; i64.const 3; i64.shl; tee B; i64.const 3; i64.shr_s; lget A; i64.{eq,ne}` (+ optional `i32.eqz`)
 * -> `ltee A; call __wasm_shl3_{ok,ovf}; lset B` (`A` becomes dead and dropped by `pp-body-rw` when 1-use).
 */
// local
function xaBeWasmPeepShl3Chk(a: unknown, rest: unknown, d0: unknown, stubM: unknown, acc: unknown): unknown {
  if (((stubM.get(sym("sh3n")) ?? null) === null)) {
    return null;
  } else {
    const sk1 = xaObjWasmPpSkipDbg(rest, d0);
    const r1 = head(sk1);
    if ((!(pairp(r1) &&
      (!pairp(head(r1))) &&
      (head(r1) === 66n) &&
      pairp(tail(r1)) &&
      (!pairp(head(tail(r1)))) &&
      (head(tail(r1)) === 3n)))) {
      return null;
    } else {
      const sk2 = xaObjWasmPpSkipDbg(tail(tail(r1)), tail(sk1));
      const r2 = head(sk2);
      if ((!(pairp(r2) && (!pairp(head(r2))) && (head(r2) === 134n)))) {
        return null;
      } else {
        const sk3 = xaObjWasmPpSkipDbg(tail(r2), tail(sk2));
        const tb = xaBeWasmMatchTee(head(sk3));
        if (((tb === null) || (nth(0n, tb) === a))) {
          return null;
        } else {
          const b = nth(0n, tb);
          const sk4 = xaObjWasmPpSkipDbg(nth(1n, tb), xaAppendFast(nth(2n, tb), tail(sk3)));
          const r4 = head(sk4);
          if ((!(pairp(r4) &&
            (!pairp(head(r4))) &&
            (head(r4) === 66n) &&
            pairp(tail(r4)) &&
            (!pairp(head(tail(r4)))) &&
            (head(tail(r4)) === 3n)))) {
            return null;
          } else {
            const sk5 = xaObjWasmPpSkipDbg(tail(tail(r4)), tail(sk4));
            const r5 = head(sk5);
            if ((!(pairp(r5) && (!pairp(head(r5))) && (head(r5) === 135n)))) {
              return null;
            } else {
              const sk6 = xaObjWasmPpSkipDbg(tail(r5), tail(sk5));
              const r6 = head(sk6);
              if ((!(pairp(r6) && (!pairp(head(r6))) && (head(r6) === 32n)))) {
                return null;
              } else {
                const ua = xaObjWasmPpUleb(tail(r6), 0n, 1n);
                const sk7 = ((head(ua) === a) ? xaObjWasmPpSkipDbg(tail(ua), tail(sk6)) : null);
                const r7 = ((sk7 === null) ? null : head(sk7));
                if ((pairp(r7) && (!pairp(head(r7))) && ((head(r7) === 81n) || (head(r7) === 82n)))) {
                  const op7 = head(r7);
                  const sk8 = xaObjWasmPpSkipDbg(tail(r7), tail(sk7));
                  const r8 = head(sk8);
                  const inv = (pairp(r8) && (al_bool((!pairp(head(r8)))) && al_bool((head(r8) === 69n))));
                  const eqp = (al_truthy(inv) ? al_bool((op7 === 82n)) : al_bool((op7 === 81n)));
                  const fi = (stubM.get((al_truthy(eqp) ? sym("sh3e") : sym("sh3n"))) ?? null);
                  const dbgs = (al_truthy(inv) ? tail(sk8) : tail(sk7));
                  const __th_1 = acc;
                  const __th_2 = xaObjWasmLocalTee(a, __th_1);
                  const __th_3 = xaObjWasmPpRevcat(reverse(dbgs), __th_2);
                  const __th_4 = xaObjWasmCall(fi, __th_3);
                  const __th_5 = xaObjWasmLocalSet(b, __th_4);
                  return cons((al_truthy(inv) ? tail(r8) : tail(r7)), __th_5);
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
}

/** Pre-pp pass rewriting compact signed-load, void-prologue, tag-check (outside loops/rt), shl3-ovf, and vec-writable stubs. */
// local
function xaBeWasmPeepStubLoop(xs: unknown, stubM: unknown, outlP: unknown, cstk: unknown, ldepth: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(head(xs))) {
    return xaBeWasmPeepStubLoop(tail(xs), stubM, outlP, cstk, ldepth, cons(head(xs), acc));
  } else if ((head(xs) === 16n)) {
    const ul = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    const ent = (stubM.get(head(ul)) ?? null);
    if (((!(ent === null)) && (al_eq(head(ent), sym("ld8")) || al_eq(head(ent), sym("ld32"))))) {
      const m = xaBeWasmPeepStubCall(head(ul), ent, tail(ul), acc);
      return xaBeWasmPeepStubLoop(head(m), stubM, outlP, cstk, ldepth, tail(m));
    } else if (((!(ent === null)) && al_eq(head(ent), sym("rpair")))) {
      const m = xaBeWasmPeepRslotPair(ent, tail(ul), acc);
      if ((!(m === null))) {
        return xaBeWasmPeepStubLoop(head(m), stubM, outlP, cstk, ldepth, tail(m));
      } else {
        return xaBeWasmPeepStubLoop(tail(ul), stubM, outlP, cstk, ldepth, xaObjWasmCall(head(ul), acc));
      }
    } else if (((!(ent === null)) && al_eq(head(ent), sym("wpair")))) {
      const m = xaBeWasmPeepWslotPair(ent, tail(ul), acc);
      if ((!(m === null))) {
        return xaBeWasmPeepStubLoop(head(m), stubM, outlP, cstk, ldepth, tail(m));
      } else {
        return xaBeWasmPeepStubLoop(tail(ul), stubM, outlP, cstk, ldepth, xaObjWasmCall(head(ul), acc));
      }
    } else if (((!(ent === null)) && al_eq(head(ent), sym("pro")) && (!(tail(ent) === null)))) {
      const sk = xaObjWasmPpSkipDbg(tail(ul), null);
      const r1 = head(sk);
      if ((pairp(r1) && (!pairp(head(r1))) && (head(r1) === 26n))) {
        return xaBeWasmPeepStubLoop(tail(r1), stubM, outlP, cstk, ldepth, xaObjWasmPpRevcat(reverse(tail(sk)), xaObjWasmCall(tail(ent), acc)));
      } else {
        return xaBeWasmPeepStubLoop(tail(ul), stubM, outlP, cstk, ldepth, xaObjWasmCall(head(ul), acc));
      }
    } else {
      const cp = xaObjWasmPpCopyImm(16n, tail(xs), cons(16n, acc));
      return xaBeWasmPeepStubLoop(head(cp), stubM, outlP, cstk, ldepth, tail(cp));
    }
  } else if (((head(xs) === 33n) || (head(xs) === 34n))) {
    const ta = ((al_truthy(outlP) && (ldepth === 0n)) ? xaBeWasmMatchTee(xs) : null);
    const m = ((ta === null) ? null : xaBeWasmPeepShl3Chk(nth(0n, ta), nth(1n, ta), nth(2n, ta), stubM, acc));
    if ((!(m === null))) {
      return xaBeWasmPeepStubLoop(head(m), stubM, outlP, cstk, ldepth, tail(m));
    } else {
      const cp = xaObjWasmPpCopyImm(head(xs), tail(xs), cons(head(xs), acc));
      return xaBeWasmPeepStubLoop(head(cp), stubM, outlP, cstk, ldepth, tail(cp));
    }
  } else if ((head(xs) === 66n)) {
    const m = al_or(
      ((al_truthy(outlP) && (ldepth === 0n)) ? xaBeWasmPeepTagChk(tail(xs), stubM, acc) : null),
      () => xaBeWasmPeepVecWr(tail(xs), stubM, acc)
    );
    if ((!(m === null))) {
      return xaBeWasmPeepStubLoop(head(m), stubM, outlP, cstk, ldepth, tail(m));
    } else {
      const cp = xaObjWasmPpCopyImm(66n, tail(xs), cons(66n, acc));
      return xaBeWasmPeepStubLoop(head(cp), stubM, outlP, cstk, ldepth, tail(cp));
    }
  } else {
    const op = head(xs);
    const cp = xaObjWasmPpCopyImm(op, tail(xs), cons(op, acc));
    const cstk2 = ((op === 3n) ? cons(true, cstk) : (((op === 2n) || (op === 4n) || (op === 6n)) ? cons(null, cstk) : (((op === 11n) || (op === 24n)) ? (pairp(cstk) ? tail(cstk) : null) : cstk)));
    const ld2 = ((op === 3n) ? al_wrap((ldepth + 1n)) : ((((op === 11n) || (op === 24n)) && pairp(cstk) && al_truthy(head(cstk))) ? al_wrap((ldepth - 1n)) : ldepth));
    return xaBeWasmPeepStubLoop(head(cp), stubM, outlP, cstk2, ld2, tail(cp));
  }
}

/** Run compact narrow-load / void-pro / tag-check / shl3 stub peephole on resolved forward body `xs`. */
export function xaBeWasmPeepStubLoads(xs: unknown, stubM: unknown, outlP: unknown): unknown {
  if (((stubM === null) || (al_len(stubM) === 0n))) {
    return xs;
  } else {
    return xaBeWasmPeepStubLoop(xs, stubM, outlP, null, 0n, null);
  }
}

/** Drop pure-push + non-trapping unary op + `drop` (preserving `(dbg src)` markers), or return nil. */
export function xaBeWasmPeepPushDrop(after: unknown, acc: unknown): unknown {
  const sk1 = xaObjWasmPpSkipDbg(after, acc);
  const r1 = head(sk1);
  if ((!(pairp(r1) &&
    (!pairp(head(r1))) &&
    al_truthy((() => {
      const u = head(r1);
      return (
        al_bool((u === 69n)) ||
        (
          al_bool((u === 80n)) ||
          (
            al_bool((u === 167n)) ||
            (
              al_bool((u === 172n)) ||
              (
                al_bool((u === 173n)) ||
                (al_bool((u === 194n)) || (al_bool((u === 195n)) || al_bool((u === 196n))))
              )
            )
          )
        )
      );
    })())))) {
    return null;
  } else {
    const sk2 = xaObjWasmPpSkipDbg(tail(r1), tail(sk1));
    const r2 = head(sk2);
    if ((pairp(r2) && (!pairp(head(r2))) && (head(r2) === 26n))) {
      return cons(tail(r2), tail(sk2));
    } else {
      return null;
    }
  }
}

/** Scan entry prefix (walking through leading unconditional `block <bt>` openers) for immutable-param copies. */
// local
function xaBeWasmCfEntryImm(xs: unknown, np: unknown, sc: unknown, tc: unknown, seen: unknown, imm: unknown): unknown {
  if ((xs === null)) {
    return imm;
  } else if (pairp(head(xs))) {
    if (al_eq(head(head(xs)), sym("dbg"))) {
      return xaBeWasmCfEntryImm(tail(xs), np, sc, tc, seen, imm);
    } else {
      return imm;
    }
  } else if ((head(xs) === 2n)) {
    const cp = xaObjWasmPpCopyImm(2n, tail(xs), null);
    return xaBeWasmCfEntryImm(head(cp), np, sc, tc, seen, imm);
  } else if (al_truthy(xaObjWasmPpCopyBarrierP(head(xs)))) {
    return imm;
  } else if ((head(xs) === 32n)) {
    const r1 = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    const v = head(r1);
    const sk = xaObjWasmPpSkipDbg(tail(r1), null);
    const r2 = head(sk);
    if ((pairp(r2) && (!pairp(head(r2))) && (head(r2) === 33n))) {
      const d1 = xaObjWasmPpUleb(tail(r2), 0n, 1n);
      const d = head(d1);
      const u0 = (imm.get(v) ?? null);
      const u = ((u0 === null) ? v : u0);
      if (((d >= np) &&
        (!(d === u)) &&
        al_equal((sc.get(d) ?? null), 1n) &&
        ((tc.get(d) ?? null) === null) &&
        ((seen.get(d) ?? null) === null) &&
        ((sc.get(u) ?? null) === null) &&
        ((tc.get(u) ?? null) === null))) {
        return xaBeWasmCfEntryImm(tail(d1), np, sc, tc, mapPut(seen, v, true), mapPut(imm, d, u));
      } else {
        return xaBeWasmCfEntryImm(tail(d1), np, sc, tc, mapPut(seen, v, true), imm);
      }
    } else {
      return xaBeWasmCfEntryImm(tail(r1), np, sc, tc, mapPut(seen, v, true), imm);
    }
  } else {
    const cp = xaObjWasmPpCopyImm(head(xs), tail(xs), null);
    return xaBeWasmCfEntryImm(head(cp), np, sc, tc, seen, imm);
  }
}

/** Invalidate all straight-line copy entries whose key or source equals written local `w`. */
// local
function xaBeWasmCfKill(ks: unknown, w: unknown, av: unknown): unknown {
  if ((ks === null)) {
    return av;
  } else if (((head(ks) === w) || ((av.get(head(ks)) ?? null) === w))) {
    return xaBeWasmCfKill(tail(ks), w, mapDel(av, head(ks)));
  } else {
    return xaBeWasmCfKill(tail(ks), w, av);
  }
}

/** Forward straight-line local copies (including across `call`) and entry-prefix immutable-parameter aliases. */
// local
function xaBeWasmCfRw(xs: unknown, imm: unknown, av: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(head(xs))) {
    return xaBeWasmCfRw(tail(xs), imm, av, cons(head(xs), acc));
  } else if ((head(xs) === 32n)) {
    const r1 = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    const v = head(r1);
    const u0 = (() => {
      const h = (imm.get(v) ?? null);
      if ((h === null)) {
        return v;
      } else {
        return h;
      }
    })();
    const u = (() => {
      const h = (av.get(u0) ?? null);
      if ((h === null)) {
        return u0;
      } else {
        return h;
      }
    })();
    const sk = xaObjWasmPpSkipDbg(tail(r1), null);
    const r2 = head(sk);
    if ((pairp(r2) && (!pairp(head(r2))) && ((head(r2) === 33n) || (head(r2) === 34n)))) {
      const op2 = head(r2);
      const d1 = xaObjWasmPpUleb(tail(r2), 0n, 1n);
      const d = head(d1);
      const da = xaBeWasmPcpEmitDbg(reverse(tail(sk)), acc);
      if ((d === u)) {
        return xaBeWasmCfRw(tail(d1), imm, av, ((op2 === 33n) ? da : xaObjWasmLocalGet(u, da)));
      } else {
        const av1 = mapPut(xaBeWasmCfKill(mapKeys(av), d, av), d, u);
        const a1 = xaObjWasmOpU(op2, d, xaBeWasmPcpEmitDbg(reverse(tail(sk)), xaObjWasmLocalGet(u, acc)));
        return xaBeWasmCfRw(tail(d1), imm, av1, a1);
      }
    } else {
      return xaBeWasmCfRw(tail(r1), imm, av, xaObjWasmLocalGet(u, acc));
    }
  } else if (((head(xs) === 33n) || (head(xs) === 34n))) {
    const r1 = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    const av1 = xaBeWasmCfKill(mapKeys(av), head(r1), av);
    return xaBeWasmCfRw(tail(r1), imm, av1, xaObjWasmOpU(head(xs), head(r1), acc));
  } else {
    const op = head(xs);
    const cp = xaObjWasmPpCopyImm(op, tail(xs), cons(op, acc));
    const av1 = (al_truthy(xaObjWasmPpCopyBarrierP(op)) ? new Map() : av);
    return xaBeWasmCfRw(head(cp), imm, av1, tail(cp));
  }
}

/** Entry-prefix immutable-param copy propagation and straight-line basic-block copy forwarding (pre-pp). */
export function xaBeWasmPeepCopyFwd(xs: unknown, np: unknown): unknown {
  const cnt = xaBeWasmPeepCount(xs, new Map(), new Map(), new Map());
  const imm = xaBeWasmCfEntryImm(xs, np, nth(1n, cnt), nth(2n, cnt), new Map(), new Map());
  return xaBeWasmCfRw(xs, imm, new Map(), null);
}

/** Swapped-operand equivalent for integer commutative/flippable binops and NaN-exact float comparisons, or -1. */
// local
function xaBeWasmPcpSwapOp(op: unknown): unknown {
  const i = xaObjWasmPpSwapBinop(op);
  if ((i >= 0n)) {
    return i;
  } else if (((op === 91n) || (op === 92n) || (op === 97n) || (op === 98n))) {
    return op;
  } else if (((op === 93n) || (op === 95n) || (op === 99n) || (op === 101n))) {
    return al_wrap((op + 1n));
  } else if (((op === 94n) || (op === 96n) || (op === 100n) || (op === 102n))) {
    return al_wrap((op - 1n));
  } else {
    return -1n;
  }
}

/** Count `(loc 32 v)` reads across post-coloring forward stream `xs`. */
// local
function xaBeWasmPcpGcnt(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else if (pairp(head(xs))) {
    const x = head(xs);
    return xaBeWasmPcpGcnt(tail(xs), ((al_eq(head(x), sym("loc")) && (nth(1n, x) === 32n)) ? xaObjWasmPpInc(m, nth(2n, x)) : m));
  } else {
    return xaBeWasmPcpGcnt(head(xaObjWasmPpCopyImm(head(xs), tail(xs), null)), m);
  }
}

/** Match one non-writing, non-branching +1 stack push in post-coloring stream `xs` (not reading `x`): `(rest . rev)`. */
// local
function xaBeWasmPcpPush(xs: unknown, x: unknown, stubM: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const it = head(xs);
    if (pairp(it)) {
      if ((al_eq(head(it), sym("loc")) && (nth(1n, it) === 32n) && (!(nth(2n, it) === x)))) {
        return cons(tail(xs), [it]);
      } else if ((al_eq(head(it), sym("call")) &&
        (nth(1n, it) === 16n) &&
        (!(stubM === null)) &&
        al_truthy((() => {
          const e = (stubM.get(nth(2n, it)) ?? null);
          return (pairp(e) && (al_eq(head(e), sym("rslot")) || al_eq(head(e), sym("rpair"))));
        })()))) {
        return cons(tail(xs), [it]);
      } else {
        return null;
      }
    } else if ((it === 65n)) {
      const cp = xaObjWasmPpCopyImm(65n, tail(xs), [65n]);
      const nx = xaBeWasmPcpNext(head(cp), null);
      if (((!(nx === null)) &&
        (!pairp(head(head(nx)))) &&
        (head(head(nx)) >= 40n) &&
        (head(head(nx)) <= 53n))) {
        const lop = head(head(nx));
        const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx)), tail(cp));
        const cp2 = xaObjWasmPpCopyImm(lop, tail(head(nx)), cons(lop, a1));
        return cons(head(cp2), tail(cp2));
      } else {
        return cons(head(cp), tail(cp));
      }
    } else if (((it === 66n) || (it === 67n) || (it === 68n) || (it === 35n))) {
      const cp = xaObjWasmPpCopyImm(it, tail(xs), [it]);
      return cons(head(cp), tail(cp));
    } else {
      return null;
    }
  }
}

/** Match `(loc 33 x); <push>; (loc 32 x); <swap-op>` in post-coloring stream: drop `set` when 1-use, else `tee`. */
// local
function xaBeWasmPcpSpg(rest: unknown, x: unknown, np: unknown, gcnt: unknown, stubM: unknown, acc: unknown): unknown {
  const nx1 = xaBeWasmPcpNext(rest, null);
  if ((nx1 === null)) {
    return null;
  } else {
    const p = xaBeWasmPcpPush(head(nx1), x, stubM);
    if ((p === null)) {
      return null;
    } else {
      const nx2 = xaBeWasmPcpNext(head(p), null);
      if ((!((!(nx2 === null)) &&
        pairp(head(head(nx2))) &&
        al_eq(head(head(head(nx2))), sym("loc")) &&
        (nth(1n, head(head(nx2))) === 32n) &&
        (nth(2n, head(head(nx2))) === x)))) {
        return null;
      } else {
        const nx3 = xaBeWasmPcpNext(tail(head(nx2)), null);
        if ((!((!(nx3 === null)) && (!pairp(head(head(nx3))))))) {
          return null;
        } else {
          const sw = xaBeWasmPcpSwapOp(head(head(nx3)));
          if ((sw < 0n)) {
            return null;
          } else {
            const a0 = (((x >= np) && al_equal((gcnt.get(x) ?? null), 1n)) ? acc : cons([sym("loc"), 34n, x], acc));
            const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx1)), a0);
            const a2 = xaBeWasmPcpEmitDbg(reverse(tail(p)), a1);
            const a3 = xaBeWasmPcpEmitDbg(reverse(tail(nx2)), a2);
            const a4 = xaBeWasmPcpEmitDbg(reverse(tail(nx3)), a3);
            return cons(tail(head(nx3)), cons(sw, a4));
          }
        }
      }
    }
  }
}

/** Match `(const K); (loc 33 A); (const K); (loc 33 B)` -> `(const K); (loc 34 A); (loc 33 B)`. */
// local
function xaBeWasmPcpDupConst(op: unknown, rest: unknown, acc: unknown): unknown {
  const cp1 = xaObjWasmPpCopyImm(op, rest, [op]);
  const nx1 = xaBeWasmPcpNext(head(cp1), null);
  if ((!((!(nx1 === null)) &&
    pairp(head(head(nx1))) &&
    al_eq(head(head(head(nx1))), sym("loc")) &&
    (nth(1n, head(head(nx1))) === 33n)))) {
    return null;
  } else {
    const a = nth(2n, head(head(nx1)));
    const nx2 = xaBeWasmPcpNext(tail(head(nx1)), null);
    if ((!((!(nx2 === null)) && (!pairp(head(head(nx2)))) && (head(head(nx2)) === op)))) {
      return null;
    } else {
      const cp2 = xaObjWasmPpCopyImm(op, tail(head(nx2)), [op]);
      const nx3 = (al_equal(tail(cp1), tail(cp2)) ? xaBeWasmPcpNext(head(cp2), null) : null);
      if (((!(nx3 === null)) &&
        pairp(head(head(nx3))) &&
        al_eq(head(head(head(nx3))), sym("loc")) &&
        (nth(1n, head(head(nx3))) === 33n))) {
        const b = nth(2n, head(head(nx3)));
        const a1 = xaBeWasmPcpEmitDbg(reverse(tail(cp1)), acc);
        const a2 = xaBeWasmPcpEmitDbg(reverse(tail(nx1)), a1);
        const a3 = xaBeWasmPcpEmitDbg(reverse(tail(nx2)), cons([sym("loc"), 34n, a], a2));
        const a4 = xaBeWasmPcpEmitDbg(reverse(tail(nx3)), a3);
        return cons(tail(head(nx3)), cons([sym("loc"), 33n, b], a4));
      } else {
        return null;
      }
    }
  }
}

/** Match `(loc 34 A); (loc 33 B); (loc 32 A|B)` -> `(loc 34 B); (loc 34 A)` or `(loc 34 A); (loc 34 B)`. */
// local
function xaBeWasmPcpTeeSetGet(a: unknown, rest: unknown, acc: unknown): unknown {
  const nx1 = xaBeWasmPcpNext(rest, null);
  if ((!((!(nx1 === null)) &&
    pairp(head(head(nx1))) &&
    al_eq(head(head(head(nx1))), sym("loc")) &&
    (nth(1n, head(head(nx1))) === 33n)))) {
    return null;
  } else {
    const b = nth(2n, head(head(nx1)));
    const nx2 = xaBeWasmPcpNext(tail(head(nx1)), null);
    if ((!((!(nx2 === null)) &&
      pairp(head(head(nx2))) &&
      al_eq(head(head(head(nx2))), sym("loc")) &&
      (nth(1n, head(head(nx2))) === 32n)))) {
      return null;
    } else {
      const c = nth(2n, head(head(nx2)));
      if (((c === a) && (!(a === b)))) {
        const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx1)), cons([sym("loc"), 34n, b], acc));
        const a2 = xaBeWasmPcpEmitDbg(reverse(tail(nx2)), cons([sym("loc"), 34n, a], a1));
        return cons(tail(head(nx2)), a2);
      } else if ((c === b)) {
        const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx1)), cons([sym("loc"), 34n, a], acc));
        const a2 = xaBeWasmPcpEmitDbg(reverse(tail(nx2)), cons([sym("loc"), 34n, b], a1));
        return cons(tail(head(nx2)), a2);
      } else {
        return null;
      }
    }
  }
}

/** Match `(loc 32 S); (loc 33 A); (loc 32 S); (loc 33 B)` (`A != S`) -> `(loc 32 S); (loc 34 A); (loc 33 B)`. */
// local
function xaBeWasmPcpDupGet(s: unknown, rest: unknown, acc: unknown): unknown {
  const nx1 = xaBeWasmPcpNext(rest, null);
  if ((!((!(nx1 === null)) &&
    pairp(head(head(nx1))) &&
    al_eq(head(head(head(nx1))), sym("loc")) &&
    (nth(1n, head(head(nx1))) === 33n) &&
    (!(nth(2n, head(head(nx1))) === s))))) {
    return null;
  } else {
    const a = nth(2n, head(head(nx1)));
    const nx2 = xaBeWasmPcpNext(tail(head(nx1)), null);
    if ((!((!(nx2 === null)) &&
      pairp(head(head(nx2))) &&
      al_eq(head(head(head(nx2))), sym("loc")) &&
      (nth(1n, head(head(nx2))) === 32n) &&
      (nth(2n, head(head(nx2))) === s)))) {
      return null;
    } else {
      const nx3 = xaBeWasmPcpNext(tail(head(nx2)), null);
      if (((!(nx3 === null)) &&
        pairp(head(head(nx3))) &&
        al_eq(head(head(head(nx3))), sym("loc")) &&
        (nth(1n, head(head(nx3))) === 33n))) {
        const b = nth(2n, head(head(nx3)));
        const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx1)), cons([sym("loc"), 32n, s], acc));
        const a2 = xaBeWasmPcpEmitDbg(reverse(tail(nx2)), cons([sym("loc"), 34n, a], a1));
        const a3 = xaBeWasmPcpEmitDbg(reverse(tail(nx3)), a2);
        return cons(tail(head(nx3)), cons([sym("loc"), 33n, b], a3));
      } else {
        return null;
      }
    }
  }
}

/** Match surviving `i64.const 0; i64.ne` (`66 0 82`) -> `i64.eqz; i32.eqz` (or `i64.eqz` when followed by `i32.eqz`). */
// local
function xaBeWasmPcpI64ne0(rest: unknown, acc: unknown): unknown {
  if ((!(pairp(rest) && (!pairp(head(rest))) && (head(rest) === 0n)))) {
    return null;
  } else {
    const nx1 = xaBeWasmPcpNext(tail(rest), null);
    if ((!((!(nx1 === null)) && (!pairp(head(head(nx1)))) && (head(head(nx1)) === 82n)))) {
      return null;
    } else {
      const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx1)), cons(80n, acc));
      const nx2 = xaBeWasmPcpNext(tail(head(nx1)), null);
      if (((!(nx2 === null)) && (!pairp(head(head(nx2)))) && (head(head(nx2)) === 69n))) {
        return cons(tail(head(nx2)), xaBeWasmPcpEmitDbg(reverse(tail(nx2)), a1));
      } else {
        return cons(tail(head(nx1)), cons(69n, a1));
      }
    }
  }
}

/** Match 0-arity pure producer `p-rev` followed by `(loc 33 X); <push Y>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; p-rev`. */
// local
function xaBeWasmPcpSinkSet(pRev: unknown, after: unknown, np: unknown, gcnt: unknown, stubM: unknown, acc: unknown): unknown {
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
          if (((!(nx3 === null)) &&
            pairp(head(head(nx3))) &&
            al_eq(head(head(head(nx3))), sym("loc")) &&
            (nth(1n, head(head(nx3))) === 32n) &&
            (nth(2n, head(head(nx3))) === x))) {
            const a1 = xaBeWasmPcpEmitDbg(reverse(tail(nx1)), acc);
            const a2 = xaBeWasmPcpEmitDbg(reverse(tail(nx2)), a1);
            const a3 = xaBeWasmPcpEmitDbg(reverse(tail(py)), a2);
            const a4 = xaBeWasmPcpEmitDbg(reverse(tail(nx3)), a3);
            return cons(tail(head(nx3)), xaBeWasmPcpEmitDbg(reverse(pRev), a4));
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Single pass of extended post-coloring peepholes over forward `(loc/call/dbg/byte)` stream `xs`. */
// local
function xaBeWasmPcpExtPass(xs: unknown, np: unknown, gcnt: unknown, stubM: unknown, cstk: unknown, acc: unknown, chg: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, chg);
  } else {
    const x = head(xs);
    if (pairp(x)) {
      if (al_eq(head(x), sym("loc"))) {
        const op = nth(1n, x);
        const v = nth(2n, x);
        const m = ((op === 34n) ? xaBeWasmPcpTeeSetGet(v, tail(xs), acc) : ((op === 33n) ? xaBeWasmPcpSpg(tail(xs), v, np, gcnt, stubM, acc) : ((op === 32n) ? al_or(
          xaBeWasmPcpDupGet(v, tail(xs), acc),
          () => al_or(
            xaBeWasmPcpSinkSet([x], tail(xs), np, gcnt, stubM, acc),
            () => xaBeWasmPcpSink2([x], tail(xs), np, gcnt, stubM, acc)
          )
        ) : null)));
        if ((!(m === null))) {
          return xaBeWasmPcpExtPass(head(m), np, gcnt, stubM, cstk, tail(m), true);
        } else {
          return xaBeWasmPcpExtPass(tail(xs), np, gcnt, stubM, cstk, cons(x, acc), chg);
        }
      } else {
        return xaBeWasmPcpExtPass(tail(xs), np, gcnt, stubM, cstk, cons(x, acc), chg);
      }
    } else if (((x === 65n) || (x === 66n))) {
      const cp0 = xaObjWasmPpCopyImm(x, tail(xs), [x]);
      const m = al_or(
        ((x === 66n) ? xaBeWasmPcpI64ne0(tail(xs), acc) : null),
        () => al_or(
          xaBeWasmPcpDupConst(x, tail(xs), acc),
          () => al_or(
            xaBeWasmPcpSinkSet(tail(cp0), head(cp0), np, gcnt, stubM, acc),
            () => xaBeWasmPcpSink2(tail(cp0), head(cp0), np, gcnt, stubM, acc)
          )
        )
      );
      if ((!(m === null))) {
        return xaBeWasmPcpExtPass(head(m), np, gcnt, stubM, cstk, tail(m), true);
      } else {
        return xaBeWasmPcpExtPass(head(cp0), np, gcnt, stubM, cstk, xaBeWasmPcpEmitDbg(reverse(tail(cp0)), acc), chg);
      }
    } else if ((x === 69n)) {
      const m = xaBeWasmPcpEqz(tail(xs), cstk, acc);
      if ((!(m === null))) {
        return xaBeWasmPcpExtPass(head(m), np, gcnt, stubM, cstk, tail(m), true);
      } else {
        return xaBeWasmPcpExtPass(tail(xs), np, gcnt, stubM, cstk, cons(69n, acc), chg);
      }
    } else if ((x === 167n)) {
      const m = xaBeWasmPeepWrapExt(tail(xs), acc);
      if ((!(m === null))) {
        return xaBeWasmPcpExtPass(nth(0n, m), np, gcnt, stubM, cstk, nth(2n, m), true);
      } else {
        return xaBeWasmPcpExtPass(tail(xs), np, gcnt, stubM, cstk, cons(167n, acc), chg);
      }
    } else {
      const cp = xaObjWasmPpCopyImm(x, tail(xs), cons(x, acc));
      const cstk2 = ((x === 2n) ? cons(((pairp(tail(xs)) && (!pairp(head(tail(xs)))) && (head(tail(xs)) === 64n)) ? 0n : 2n), cstk) : ((x === 3n) ? cons(((pairp(tail(xs)) && (!pairp(head(tail(xs)))) && (head(tail(xs)) === 64n)) ? 1n : 2n), cstk) : (((x === 4n) || (x === 6n)) ? cons(2n, cstk) : (((x === 11n) || (x === 24n)) ? (pairp(cstk) ? tail(cstk) : null) : cstk))));
      return xaBeWasmPcpExtPass(head(cp), np, gcnt, stubM, cstk2, tail(cp), chg);
    }
  }
}

/** Fixpoint driver for extended post-coloring peepholes on reversed `crev`. */
// local
function xaBeWasmPcpExtFix(crev: unknown, np: unknown, stubM: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return crev;
  } else {
    const fwd = reverse(crev);
    const gcnt = xaBeWasmPcpGcnt(fwd, new Map());
    const r = xaBeWasmPcpExtPass(fwd, np, gcnt, stubM, null, null, null);
    if ((!al_truthy(tail(r)))) {
      return head(r);
    } else {
      return xaBeWasmPcpExtFix(xaBeWasmPostColorPeep(head(r)), np, stubM, al_wrap((fuel - 1n)));
    }
  }
}

/** Run extended post-coloring peepholes (tee-set-get, duplicate const/get stores, generalized spg, i64ne0) on `crev`. */
export function xaBeWasmPcpExt(crev: unknown, np: unknown, stubM: unknown): unknown {
  return xaBeWasmPcpExtFix(crev, np, stubM, 4n);
}

