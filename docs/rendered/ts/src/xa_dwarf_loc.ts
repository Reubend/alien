// [Alien pure view (ts) | 119 fns, 0 structs | 0 effectful]
// effects: pmap=1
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Name of one parameter spec (a symbol, or `(name type ...)`), or nil for `&`-markers and destructuring patterns. */
export function xaDwlParamName(p: unknown): unknown {
  if (symbolp(p)) {
    const n = symbolToString(p);
    if (((al_len(n) === 0n) || (al_at(n, 0n) === 38n))) {
      return null;
    } else {
      return n;
    }
  } else if ((pairp(p) && symbolp(head(p)))) {
    return xaDwlParamName(head(p));
  } else {
    return null;
  }
}

/**
 * True when a type-table parameter type is an FP/SIMD type (passed in xmm/v0..v7 rather than GPRs; aliases are
 * already resolved there; a refinement keeps the base type at its head).
 */
export function xaDwlF64TypeP(ty: unknown): unknown {
  if (stringp(ty)) {
    return (
      al_equal(ty, "f64") ||
      (
        al_equal(ty, "f32") ||
        (
          al_equal(ty, "f64x2") ||
          (
            al_equal(ty, "f32x4") ||
            (
              al_equal(ty, "i64x2") ||
              (al_equal(ty, "i32x4") || (al_equal(ty, "i16x8") || al_equal(ty, "i8x16")))
            )
          )
        )
      )
    );
  } else if (symbolp(ty)) {
    return xaDwlF64TypeP(symbolToString(ty));
  } else if (pairp(ty)) {
    return xaDwlF64TypeP(head(ty));
  } else {
    return null;
  }
}

/** True when function `name` has an `f64` parameter according to the type table `ftypes` (name -> `(ptypes . rtype)`). */
export function xaDwlF64FnP(name: unknown, ftypes: unknown): unknown {
  const hit = ((ftypes === null) ? null : xaSbGet(name, ftypes));
  return (pairp(hit) ? (pairp(tail(hit)) ? xaDwlAnyF64P(head(tail(hit))) : null) : null);
}

/** True when a parameter type list holds an `f64`. */
export function xaDwlAnyF64P(tys: unknown): unknown {
  if ((!pairp(tys))) {
    return null;
  } else if (al_truthy(xaDwlF64TypeP(head(tys)))) {
    return true;
  } else {
    return xaDwlAnyF64P(tail(tys));
  }
}

/** Parameter names of the function table entry `rec`, or nil (none, or not describable). */
export function xaDwlParams(rec: unknown): unknown {
  if ((pairp(rec) && pairp(tail(rec)) && pairp(tail(tail(rec))))) {
    return xaDwlParamsLoop(nth(2n, rec), null);
  } else {
    return null;
  }
}

/** Collect the names of the parameter specs `ps`; nil as soon as one cannot be described. */
export function xaDwlParamsLoop(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((!pairp(ps))) {
    return null;
  } else {
    const n = xaDwlParamName(head(ps));
    if ((n === null)) {
      return null;
    } else {
      return xaDwlParamsLoop(tail(ps), cons(n, acc));
    }
  }
}

/** Bitmask of bits `0..min(n,30)-1` for loop-invariant parameter tracking. */
export function xaDwlInvAllMask(n: unknown): unknown {
  const c = ((n < 30n) ? n : 30n);
  if ((c <= 0n)) {
    return 0n;
  } else {
    return al_wrap((al_wrap((1n << (c & 63n))) - 1n));
  }
}

/** Index of parameter name `nm` in `pnames` starting at `k`, or -1 when absent. */
export function xaDwlParamIdx(nm: unknown, pnames: unknown, k: unknown): unknown {
  if ((pnames === null)) {
    return -1n;
  } else if (al_equal(nm, head(pnames))) {
    return k;
  } else {
    return xaDwlParamIdx(nm, tail(pnames), al_wrap((k + 1n)));
  }
}

/** Add one bound parameter/variable name from pattern `pat` into shadow map `sh`. */
export function xaDwlShAddPat(pat: unknown, sh: unknown): unknown {
  if (symbolp(pat)) {
    return mapPut(sh, symbolToString(pat), true);
  } else if ((pairp(pat) && symbolp(head(pat)))) {
    return mapPut(sh, symbolToString(head(pat)), true);
  } else {
    return sh;
  }
}

/** Add every bound name in parameter/variable list `ps` into shadow map `sh`. */
export function xaDwlShAddList(ps: unknown, sh: unknown): unknown {
  if ((!pairp(ps))) {
    return sh;
  } else {
    return xaDwlShAddList(tail(ps), xaDwlShAddPat(head(ps), sh));
  }
}

/** Push each expression in `es` paired with shadow map `sh` onto worklist `wl`. */
export function xaDwlInvPushExprs(es: unknown, sh: unknown, wl: unknown): unknown {
  if ((!pairp(es))) {
    return wl;
  } else {
    return xaDwlInvPushExprs(tail(es), sh, cons(cons(head(es), sh), wl));
  }
}

/** Push `let` binding init expressions under outer `sh` and collect bound names into `sh1`: `(wl . sh1)`. */
export function xaDwlInvPushLet(bnds: unknown, sh: unknown, wl: unknown, sh1: unknown): unknown {
  if ((!pairp(bnds))) {
    return cons(wl, sh1);
  } else {
    const b = head(bnds);
    if (pairp(b)) {
      return xaDwlInvPushLet(tail(bnds), sh, xaDwlInvPushExprs(tail(b), sh, wl), xaDwlShAddPat(head(b), sh1));
    } else {
      return xaDwlInvPushLet(tail(bnds), sh, wl, xaDwlShAddPat(b, sh1));
    }
  }
}

/** Push `let*` binding init expressions sequentially under cumulative `sh`: `(wl . sh1)`. */
export function xaDwlInvPushLetstar(bnds: unknown, sh: unknown, wl: unknown): unknown {
  if ((!pairp(bnds))) {
    return cons(wl, sh);
  } else {
    const b = head(bnds);
    if (pairp(b)) {
      return xaDwlInvPushLetstar(tail(bnds), xaDwlShAddPat(head(b), sh), xaDwlInvPushExprs(tail(b), sh, wl));
    } else {
      return xaDwlInvPushLetstar(tail(bnds), xaDwlShAddPat(b, sh), wl);
    }
  }
}

/** Push `case` clause bodies (skipping datum tags) under `sh` onto `wl`. */
export function xaDwlInvPushCase(cls: unknown, sh: unknown, wl: unknown): unknown {
  if ((!pairp(cls))) {
    return wl;
  } else {
    const c = head(cls);
    return xaDwlInvPushCase(tail(cls), sh, (pairp(c) ? xaDwlInvPushExprs(tail(c), sh, wl) : wl));
  }
}

/** Push `cond` clause expressions under `sh` onto `wl`. */
export function xaDwlInvPushCond(cls: unknown, sh: unknown, wl: unknown): unknown {
  if ((!pairp(cls))) {
    return wl;
  } else {
    const c = head(cls);
    return xaDwlInvPushCond(tail(cls), sh, (pairp(c) ? xaDwlInvPushExprs(c, sh, wl) : wl));
  }
}

/** Clear bit `k` in `inv` for every self-call argument that is not the unshadowed parameter `p_k` (0 on arity mismatch). */
export function xaDwlInvCheckCall(args: unknown, pnames: unknown, k: unknown, sh: unknown, inv: unknown): unknown {
  if (((args === null) && (pnames === null))) {
    return inv;
  } else if (((!pairp(args)) || (!pairp(pnames)))) {
    return 0n;
  } else {
    const a = head(args);
    const pn = head(pnames);
    const same = (symbolp(a) && (al_equal(symbolToString(a), pn) && al_bool((!sh.has(pn)))));
    const inv1 = ((al_truthy(same) || (k >= 30n)) ? inv : (inv & (xaDwlBit(k) ^ 1073741823n)));
    return xaDwlInvCheckCall(tail(args), tail(pnames), al_wrap((k + 1n)), sh, inv1);
  }
}

/**
 * Iterative tail-recursive AST walk computing `(inv-mask . mut-mask)` for function `fname` with `pnames`.
 * A parameter stays in `inv-mask` only if never `setq`'d and passed unchanged in every self-call; fails closed.
 */
export function xaDwlInvWalk(wl: unknown, fname: unknown, pnames: unknown, inv: unknown, mut: unknown): unknown {
  if ((wl === null)) {
    return cons(inv, mut);
  } else {
    const item = head(wl);
    const expr = head(item);
    const sh = tail(item);
    const rest = tail(wl);
    if ((!pairp(expr))) {
      return xaDwlInvWalk(rest, fname, pnames, inv, mut);
    } else if (symbolp(head(expr))) {
      const hn = stringDowncase(symbolToString(head(expr)));
      const args = tail(expr);
      if (al_equal(hn, "quote")) {
        return xaDwlInvWalk(rest, fname, pnames, inv, mut);
      } else if ((al_equal(hn, "setq") || al_equal(hn, "__xa_setq"))) {
        const vs = ((pairp(args) && symbolp(head(args))) ? symbolToString(head(args)) : null);
        const idx = (((!(vs === null)) && (!sh.has(vs))) ? xaDwlParamIdx(vs, pnames, 0n) : -1n);
        const bit = (((idx >= 0n) && (idx < 30n)) ? xaDwlBit(idx) : 0n);
        const inv1 = (inv & (bit ^ 1073741823n));
        const mut1 = (mut | bit);
        const wl1 = (pairp(args) ? xaDwlInvPushExprs(tail(args), sh, rest) : rest);
        return xaDwlInvWalk(wl1, fname, pnames, inv1, mut1);
      } else if ((al_equal(hn, "let") || al_equal(hn, "par-let"))) {
        if (pairp(args)) {
          const lr = xaDwlInvPushLet(head(args), sh, rest, sh);
          const wl1 = xaDwlInvPushExprs(tail(args), tail(lr), head(lr));
          return xaDwlInvWalk(wl1, fname, pnames, inv, mut);
        } else {
          return xaDwlInvWalk(rest, fname, pnames, inv, mut);
        }
      } else if (al_equal(hn, "let*")) {
        if (pairp(args)) {
          const lr = xaDwlInvPushLetstar(head(args), sh, rest);
          const wl1 = xaDwlInvPushExprs(tail(args), tail(lr), head(lr));
          return xaDwlInvWalk(wl1, fname, pnames, inv, mut);
        } else {
          return xaDwlInvWalk(rest, fname, pnames, inv, mut);
        }
      } else if ((al_equal(hn, "lambda") || al_equal(hn, "fn"))) {
        if (pairp(args)) {
          const wl1 = xaDwlInvPushExprs(tail(args), xaDwlShAddList(head(args), sh), rest);
          return xaDwlInvWalk(wl1, fname, pnames, inv, mut);
        } else {
          return xaDwlInvWalk(rest, fname, pnames, inv, mut);
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind") || al_equal(hn, "multiple-value-bind"))) {
        if ((pairp(args) && pairp(tail(args)))) {
          const wl1 = cons(cons(head(tail(args)), sh), rest);
          const wl2 = xaDwlInvPushExprs(tail(tail(args)), xaDwlShAddList(head(args), sh), wl1);
          return xaDwlInvWalk(wl2, fname, pnames, inv, mut);
        } else {
          return xaDwlInvWalk(rest, fname, pnames, inv, mut);
        }
      } else if (al_equal(hn, "case")) {
        if (pairp(args)) {
          return xaDwlInvWalk(xaDwlInvPushCase(tail(args), sh, cons(cons(head(args), sh), rest)), fname, pnames, inv, mut);
        } else {
          return xaDwlInvWalk(rest, fname, pnames, inv, mut);
        }
      } else if (al_equal(hn, "cond")) {
        return xaDwlInvWalk(xaDwlInvPushCond(args, sh, rest), fname, pnames, inv, mut);
      } else if ((al_equal(hn, "funcall") || al_equal(hn, "apply"))) {
        const inv1 = (
          (pairp(args) &&
            symbolp(head(args)) &&
            al_equal(stringDowncase(symbolToString(head(args))), fname) &&
            (!sh.has(symbolToString(head(args)))))
            ? 0n
            : inv
        );
        return xaDwlInvWalk(xaDwlInvPushExprs(args, sh, rest), fname, pnames, inv1, mut);
      } else {
        const inv1 = (
          (al_equal(hn, fname) && (!sh.has(symbolToString(head(expr)))))
            ? xaDwlInvCheckCall(args, pnames, 0n, sh, inv)
            : inv
        );
        return xaDwlInvWalk(xaDwlInvPushExprs(args, sh, rest), fname, pnames, inv1, mut);
      }
    } else {
      return xaDwlInvWalk(xaDwlInvPushExprs(tail(expr), sh, cons(cons(head(expr), sh), rest)), fname, pnames, inv, mut);
    }
  }
}

/** Compute `(inv-mask . mut-mask)` for function `fname` from its `funs` record `rec` and `pnames`; fails closed `(0 . 0)`. */
export function xaDwlFnInv(fname: unknown, rec: unknown, pnames: unknown): unknown {
  if ((stringp(fname) &&
    pairp(rec) &&
    pairp(tail(rec)) &&
    pairp(tail(tail(rec))) &&
    pairp(tail(tail(tail(rec)))) &&
    (!(nth(3n, rec) === null)))) {
    return xaDwlInvWalk([cons(nth(3n, rec), new Map())], stringDowncase(fname), pnames, xaDwlInvAllMask(al_len(pnames)), 0n);
  } else {
    return cons(0n, 0n);
  }
}

/**
 * Mask of the x86-64 registers a call may change: rax, rcx, rdx, rsi, rdi and r8-r11 (rbx, r14 and r15 are
 * preserved, r12, r13, rbp and rsp pinned).
 */
export function xaDwlCallMask(): unknown {
  return 4039n;
}

/** Mask of the AArch64 registers a call may change: x0..x18, x26, x27 and x30 (x19..x25, x28 and x29 survive calls). */
export function xaDwlCallMaskA64(): unknown {
  return 1275592703n;
}

/** Bit of hardware register `r`. */
export function xaDwlBit(r: unknown): unknown {
  return al_wrap((1n << (r & 63n)));
}

/** Bit of AArch64 GPR `r` (0 for xzr/sp = 31). */
export function xaDwlA64Bit(r: unknown): unknown {
  if (((r < 0n) || (r >= 31n))) {
    return 0n;
  } else {
    return al_wrap((1n << (r & 63n)));
  }
}

/** Write-mask effect for a single AArch64 destination GPR `r` (xzr/sp writes no tracked register). */
export function xaDwlA64W1(r: unknown): unknown {
  return [1n, xaDwlA64Bit(r)];
}

/** ModRM reg field extended by REX.R. */
export function xaDwlReg(m: unknown, rex: unknown): unknown {
  return (((m >> 3n) & 7n) | (((rex & 4n) === 0n) ? 0n : 8n));
}

/** ModRM rm field extended by REX.B. */
export function xaDwlRm(m: unknown, rex: unknown): unknown {
  return ((m & 7n) | (((rex & 1n) === 0n) ? 0n : 8n));
}

/** Register in the low three opcode bits, extended by REX.B. */
export function xaDwlOpreg(op: unknown, rex: unknown): unknown {
  return ((op & 7n) | (((rex & 1n) === 0n) ? 0n : 8n));
}

/** Write effect on the rm operand: its register when the operand is a register (mod 3), nothing for memory. */
export function xaDwlRmWrite(m: unknown, rex: unknown): unknown {
  return [1n, (((m >> 6n) === 3n) ? xaDwlBit(xaDwlRm(m, rex)) : 0n)];
}

/** Effect of the instruction `[i, end)` of `s` (decoded length known). */
export function xaDwlEffect(s: unknown, i: unknown, end: unknown): unknown {
  return xaDwlEffPfx(s, i, end);
}

/** Skip legacy prefixes, then a REX byte, and classify the opcode. */
export function xaDwlEffPfx(s: unknown, i: unknown, end: unknown): unknown {
  if ((i >= end)) {
    return [4n];
  } else {
    const b = al_at(s, i);
    if (al_truthy(xaDwcLegacyPfxP(b))) {
      return xaDwlEffPfx(s, al_wrap((i + 1n)), end);
    } else if (((b >= 64n) && (b <= 79n))) {
      return xaDwlEffOp(s, al_wrap((i + 1n)), end, b);
    } else {
      return xaDwlEffOp(s, i, end, 0n);
    }
  }
}

/** ALU block `00`-`3F`: rows 0-6 write their destination, `cmp` (row 7) writes nothing. */
export function xaDwlEffAlu(op: unknown, m: unknown, rex: unknown): unknown {
  const lo = (op & 7n);
  if ((lo >= 6n)) {
    return [4n];
  } else if (((op & 56n) === 56n)) {
    return [1n, 0n];
  } else if ((lo < 2n)) {
    return xaDwlRmWrite(m, rex);
  } else if ((lo < 4n)) {
    return [1n, xaDwlBit(xaDwlReg(m, rex))];
  } else {
    return [1n, 1n];
  }
}

/** Groups `F6`/`F7` (test, not, neg, mul/imul/div/idiv) and `FE`/`FF` (inc, dec, call, jmp, push) by ModRM reg `g`. */
export function xaDwlEffGrp(op: unknown, g: unknown, m: unknown, rex: unknown): unknown {
  if ((op < 254n)) {
    if ((g < 2n)) {
      return [1n, 0n];
    } else if ((g < 4n)) {
      return xaDwlRmWrite(m, rex);
    } else {
      return [1n, 5n];
    }
  } else if ((g < 2n)) {
    return xaDwlRmWrite(m, rex);
  } else if ((g < 4n)) {
    return [3n];
  } else if ((g < 6n)) {
    return [0n];
  } else if ((g === 6n)) {
    return [1n, 0n];
  } else {
    return [4n];
  }
}

/** One-byte opcodes `40`-`FF`. */
export function xaDwlEff1b(op: unknown, m: unknown, rex: unknown): unknown {
  const w = al_bool((!((rex & 8n) === 0n)));
  const mod3 = al_bool(((m >> 6n) === 3n));
  const reg = xaDwlReg(m, rex);
  if (((op >= 80n) && (op <= 87n))) {
    return [1n, 0n];
  } else if (((op >= 88n) && (op <= 95n))) {
    return [1n, xaDwlBit(xaDwlOpreg(op, rex))];
  } else if (((op === 104n) ||
    (op === 106n) ||
    (op === 132n) ||
    (op === 133n) ||
    (op === 168n) ||
    (op === 169n))) {
    return [1n, 0n];
  } else if (((op === 105n) || (op === 107n) || (op === 138n) || (op === 141n))) {
    return [1n, xaDwlBit(reg)];
  } else if (((op >= 112n) && (op <= 127n))) {
    return [1n, 0n];
  } else if (((op >= 128n) && (op <= 131n))) {
    if ((((m >> 3n) & 7n) === 7n)) {
      return [1n, 0n];
    } else {
      return xaDwlRmWrite(m, rex);
    }
  } else if (((op === 134n) || (op === 135n))) {
    return [1n, (xaDwlBit(reg) | (al_truthy(mod3) ? xaDwlBit(xaDwlRm(m, rex)) : 0n))];
  } else if ((op === 136n)) {
    return xaDwlRmWrite(m, rex);
  } else if ((op === 137n)) {
    if ((al_truthy(mod3) && al_truthy(w))) {
      return [2n, xaDwlRm(m, rex), reg];
    } else {
      return xaDwlRmWrite(m, rex);
    }
  } else if ((op === 139n)) {
    if ((al_truthy(mod3) && al_truthy(w))) {
      return [2n, reg, xaDwlRm(m, rex)];
    } else {
      return [1n, xaDwlBit(reg)];
    }
  } else if (((op >= 144n) && (op <= 151n))) {
    const r = xaDwlOpreg(op, rex);
    if ((r === 0n)) {
      return [1n, 0n];
    } else {
      return [1n, (1n | xaDwlBit(r))];
    }
  } else if ((op === 152n)) {
    return [1n, 1n];
  } else if ((op === 153n)) {
    return [1n, 4n];
  } else if (((op >= 176n) && (op <= 191n))) {
    return [1n, xaDwlBit(xaDwlOpreg(op, rex))];
  } else if (((op === 192n) ||
    (op === 193n) ||
    ((op >= 208n) && (op <= 211n)) ||
    (op === 198n) ||
    (op === 199n))) {
    return xaDwlRmWrite(m, rex);
  } else if (((op === 194n) ||
    (op === 195n) ||
    (op === 204n) ||
    (op === 205n) ||
    (op === 233n) ||
    (op === 235n))) {
    return [0n];
  } else if ((op === 201n)) {
    return [1n, 48n];
  } else if ((op === 232n)) {
    return [3n];
  } else if (((op === 246n) || (op === 247n) || (op === 254n) || (op === 255n))) {
    return xaDwlEffGrp(op, ((m >> 3n) & 7n), m, rex);
  } else {
    return [4n];
  }
}

/** Opcode at `i` (after prefixes and REX `rex`). */
export function xaDwlEffOp(s: unknown, i: unknown, end: unknown, rex: unknown): unknown {
  if ((i >= end)) {
    return [4n];
  } else {
    const op = al_at(s, i);
    const m = ((al_wrap((i + 1n)) < end) ? al_at(s, al_wrap((i + 1n))) : 0n);
    if ((op === 15n)) {
      return xaDwlEff0f(s, al_wrap((i + 1n)), end, rex);
    } else if ((op < 64n)) {
      return xaDwlEffAlu(op, m, rex);
    } else {
      return xaDwlEff1b(op, m, rex);
    }
  }
}

/**
 * Two-byte opcodes `0F xx`: the general-register forms used by the code generator and the SSE forms whose only
 * destination is a vector register (or memory or flags).
 */
export function xaDwlEff0f(s: unknown, i: unknown, end: unknown, rex: unknown): unknown {
  if ((i >= end)) {
    return [4n];
  } else {
    const op = al_at(s, i);
    const m = ((al_wrap((i + 1n)) < end) ? al_at(s, al_wrap((i + 1n))) : 0n);
    const reg = xaDwlReg(m, rex);
    if ((op === 5n)) {
      return [1n, 2051n];
    } else if ((op === 11n)) {
      return [0n];
    } else if (((op === 31n) || (op === 163n) || ((op >= 128n) && (op <= 143n)))) {
      return [1n, 0n];
    } else if ((op === 49n)) {
      return [1n, 5n];
    } else if ((op === 162n)) {
      return [1n, 15n];
    } else if ((((op >= 64n) && (op <= 79n)) ||
      (op === 175n) ||
      (op === 182n) ||
      (op === 183n) ||
      (op === 190n) ||
      (op === 191n) ||
      (op === 188n) ||
      (op === 189n) ||
      (op === 184n) ||
      (op === 44n) ||
      (op === 45n) ||
      (op === 80n) ||
      (op === 197n) ||
      (op === 215n))) {
      return [1n, xaDwlBit(reg)];
    } else if ((((op >= 144n) && (op <= 159n)) ||
      (op === 171n) ||
      (op === 179n) ||
      (op === 187n) ||
      (op === 164n) ||
      (op === 165n) ||
      (op === 172n) ||
      (op === 173n) ||
      (op === 126n))) {
      return xaDwlRmWrite(m, rex);
    } else if ((op === 186n)) {
      if ((((m >> 3n) & 7n) === 4n)) {
        return [1n, 0n];
      } else {
        return xaDwlRmWrite(m, rex);
      }
    } else if (((op >= 200n) && (op <= 207n))) {
      return [1n, xaDwlBit(xaDwlOpreg(op, rex))];
    } else if (((op === 16n) ||
      (op === 17n) ||
      (op === 40n) ||
      (op === 41n) ||
      (op === 46n) ||
      (op === 47n) ||
      ((op >= 81n) && (op <= 95n)) ||
      (op === 110n) ||
      (op === 194n) ||
      (op === 198n) ||
      (op === 214n) ||
      (op === 127n) ||
      (op === 111n))) {
      return [1n, 0n];
    } else {
      return [4n];
    }
  }
}

/** AArch64 branch, exception and system register effects. */
export function xaDwlEffA64Br(w: unknown): unknown {
  if (((w & 4227858432n) === 335544320n)) {
    return [0n];
  } else if (((w & 4227858432n) === 2483027968n)) {
    return [3n];
  } else if ((((w & 4278190096n) === 1409286144n) ||
    ((w & 2113929216n) === 872415232n) ||
    ((w & 2113929216n) === 905969664n))) {
    return [1n, 0n];
  } else if (((w & 4294966303n) === 3592355840n)) {
    return [0n];
  } else if (((w & 4294966303n) === 3594452992n)) {
    return [3n];
  } else if (((w & 4294966303n) === 3596550144n)) {
    return [0n];
  } else if ((((w & 4292870175n) === 3558866944n) || ((w >> 16n) === 0n))) {
    return [0n];
  } else if (((((w & 4294967071n) === 3573751839n) && (w <= 3573751999n)) ||
    ((w & 4294967103n) === 3573752863n) ||
    (w === 3573752479n) ||
    ((w & 4294963231n) === 3573755935n))) {
    return [1n, 0n];
  } else if (((w & 4293918720n) === 3576692736n)) {
    return xaDwlA64W1((w & 31n));
  } else {
    return [4n];
  }
}

/** AArch64 data-processing immediate register effects. */
export function xaDwlEffA64Imm(w: unknown): unknown {
  const rd = (w & 31n);
  const rn = ((w >> 5n) & 31n);
  if ((((w & 4294966272n) === 2432696320n) && (rd < 31n) && (rn < 31n))) {
    return [2n, rd, rn];
  } else if ((((w & 520093696n) === 268435456n) ||
    ((w & 520093696n) === 285212672n) ||
    ((w & 528482304n) === 301989888n) ||
    ((w & 528482304n) === 310378496n) ||
    ((w & 528482304n) === 318767104n) ||
    ((w & 528482304n) === 327155712n))) {
    return xaDwlA64W1(rd);
  } else {
    return [4n];
  }
}

/** AArch64 data-processing register effects (GPR instructions). */
export function xaDwlEffA64Reg(w: unknown): unknown {
  const rd = (w & 31n);
  const rm = ((w >> 16n) & 31n);
  if (((w & 4292935648n) === 2852127712n)) {
    if (((rd < 31n) && (rm < 31n))) {
      return [2n, rd, rm];
    } else {
      return xaDwlA64W1(rd);
    }
  } else if (((w & 534773760n) === 440401920n)) {
    return [1n, 0n];
  } else {
    return xaDwlA64W1(rd);
  }
}

/** AArch64 load/store register effects (pairs, single-reg unscaled/scaled/reg-offset, literals). */
export function xaDwlEffA64Ldst(w: unknown): unknown {
  const rt = (w & 31n);
  const rn = ((w >> 5n) & 31n);
  const rt2 = ((w >> 10n) & 31n);
  const v = al_bool((!((w & 67108864n) === 0n)));
  if (((w & 973078528n) === 671088640n)) {
    const load = al_bool((!((w & 4194304n) === 0n)));
    const idx = ((w >> 23n) & 3n);
    const wb = (al_bool((idx === 1n)) || al_bool((idx === 3n)));
    const m0 = ((al_truthy(load) && (!al_truthy(v))) ? (xaDwlA64Bit(rt) | xaDwlA64Bit(rt2)) : 0n);
    return [1n, (al_truthy(wb) ? (m0 | xaDwlA64Bit(rn)) : m0)];
  } else if ((((w & 991952896n) === 941621248n) && (!((w & 3072n) === 2048n)))) {
    return [4n];
  } else if ((((w & 989855744n) === 939524096n) || ((w & 989855744n) === 956301312n))) {
    const opc = ((w >> 22n) & 3n);
    const wb = al_bool(((w & 18875392n) === 1024n));
    const m0 = (((!al_truthy(v)) && (!(opc === 0n))) ? xaDwlA64Bit(rt) : 0n);
    return [1n, (al_truthy(wb) ? (m0 | xaDwlA64Bit(rn)) : m0)];
  } else if (((w & 989855744n) === 402653184n)) {
    if (al_truthy(v)) {
      return [1n, 0n];
    } else {
      return xaDwlA64W1(rt);
    }
  } else {
    return [4n];
  }
}

/** AArch64 scalar FP and Advanced SIMD register effects (vector-only ops write no GPR; FP/SIMD-to-GPR writes Rd). */
export function xaDwlEffA64Fp(w: unknown): unknown {
  if ((((w & 1595935744n) === 505415680n) ||
    ((w & 1595964416n) === 505430016n) ||
    ((w & 1593835520n) === 520093696n) ||
    ((w & 1595935744n) === 505416704n) ||
    ((w & 1595939840n) === 505417728n) ||
    ((w & 1595948032n) === 505421824n))) {
    return [1n, 0n];
  } else if (((w & 520093696n) === 234881024n)) {
    if ((((w & 3219192832n) === 234892288n) || ((w & 3219192832n) === 234896384n))) {
      return xaDwlA64W1((w & 31n));
    } else {
      return [1n, 0n];
    }
  } else {
    return xaDwlA64W1((w & 31n));
  }
}

/** General-register effect of one 32-bit AArch64 instruction word `w`. */
export function xaDwlEffectA64(w: unknown): unknown {
  const op0 = ((w >> 25n) & 15n);
  if (((op0 & 14n) === 10n)) {
    return xaDwlEffA64Br(w);
  } else if (((op0 & 14n) === 8n)) {
    return xaDwlEffA64Imm(w);
  } else if (((op0 & 5n) === 4n)) {
    return xaDwlEffA64Ldst(w);
  } else if (((op0 & 7n) === 5n)) {
    return xaDwlEffA64Reg(w);
  } else if (((op0 & 7n) === 7n)) {
    return xaDwlEffA64Fp(w);
  } else {
    if (((w >> 16n) === 0n)) {
      return [0n];
    } else {
      return [4n];
    }
  }
}

/** Decode every instruction in `[i, end)` of `s` into `(ok . ascending-rel-pk-list)`. */
export function xaDwlDecodeAll(s: unknown, i: unknown, end: unknown, base: unknown, acc: unknown, a64: unknown): unknown {
  if ((i >= end)) {
    return cons(al_bool((i === end)), reverse(acc));
  } else {
    const pk = (al_truthy(a64) ? xaDwaDecode(s, i, end) : xaDwcDecode(s, i, end));
    if ((pk === 0n)) {
      return cons(null, null);
    } else {
      return xaDwlDecodeAll(s, al_wrap((i + xaDwcPkLen(pk))), end, base, cons(cons(al_wrap((i - base)), pk), acc), a64);
    }
  }
}

/** Extract exact signed displacement `disp` when x86-64 ModRM `m` at `mi` addresses `[rbp + disp]` with no index. */
export function xaDwlX64RbpDisp(s: unknown, mi: unknown, end: unknown, m: unknown, rex: unknown): unknown {
  const md = (m >> 6n);
  const rm = (m & 7n);
  if ((!((rex & 1n) === 0n))) {
    return null;
  } else if ((rm === 5n)) {
    if (((md === 1n) && (al_wrap((mi + 1n)) < end))) {
      return xaDwlS8(al_at(s, al_wrap((mi + 1n))));
    } else if (((md === 2n) && (al_wrap((mi + 4n)) < end))) {
      return xaDwlS32(s, al_wrap((mi + 1n)));
    } else {
      return null;
    }
  } else if (((rm === 4n) && ((md === 1n) || (md === 2n)) && (al_wrap((mi + 1n)) < end))) {
    const sib = al_at(s, al_wrap((mi + 1n)));
    if (((!((sib & 7n) === 5n)) || (!((rex & 2n) === 0n)) || (!(((sib >> 3n) & 7n) === 4n)))) {
      return null;
    } else if (((md === 1n) && (al_wrap((mi + 2n)) < end))) {
      return xaDwlS8(al_at(s, al_wrap((mi + 2n))));
    } else if (((md === 2n) && (al_wrap((mi + 5n)) < end))) {
      return xaDwlS32(s, al_wrap((mi + 2n)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Decode x86-64 64-bit `mov %reg, disp(%rbp)` (want-op = 137) or `mov disp(%rbp), %reg` (want-op = 139): `(reg . disp)` or nil. */
export function xaDwlX64FpMov(s: unknown, i: unknown, end: unknown, wantOp: unknown): unknown {
  const pf = xaDwlX64Pfx(s, i, end, null);
  const oi = al_at(pf, 0n);
  const rex = al_at(pf, 1n);
  if (((al_wrap((oi + 1n)) >= end) || ((rex & 8n) === 0n) || (!(al_at(s, oi) === wantOp)))) {
    return null;
  } else {
    const mi = al_wrap((oi + 1n));
    const m = al_at(s, mi);
    const d = xaDwlX64RbpDisp(s, mi, end, m, rex);
    if ((d === null)) {
      return null;
    } else {
      return cons(xaDwlReg(m, rex), d);
    }
  }
}

/**
 * Decode AArch64 64-bit GPR store (`stur`/`str`/`stp`) or load (`ldur`/`ldr`/`ldp`) relative to `x29`/`x16`/`x17`:
 * returns list of `(reg . fp-off)` pairs or nil.
 */
export function xaDwlA64FpMemOps(w: unknown, x16o: unknown, x17o: unknown, loadP: unknown): unknown {
  const rn = ((w >> 5n) & 31n);
  const boff = ((rn === 29n) ? 0n : ((rn === 16n) ? x16o : ((rn === 17n) ? x17o : null)));
  if ((boff === null)) {
    return null;
  } else {
    const rt = (w & 31n);
    const rt2 = ((w >> 10n) & 31n);
    if (((w & 4292873216n) === (al_truthy(loadP) ? 4164943872n : 4160749568n))) {
      const imm9 = ((w >> 12n) & 511n);
      const d = al_wrap((boff + ((imm9 >= 256n) ? al_wrap((imm9 - 512n)) : imm9)));
      if (((!al_truthy(loadP)) || (rt < 31n))) {
        return [cons(rt, d)];
      } else {
        return null;
      }
    } else if (((w & 4290772992n) === (al_truthy(loadP) ? 4181721088n : 4177526784n))) {
      const d = al_wrap((boff + al_wrap((8n * ((w >> 10n) & 4095n)))));
      if (((!al_truthy(loadP)) || (rt < 31n))) {
        return [cons(rt, d)];
      } else {
        return null;
      }
    } else if (((w & 4290772992n) === (al_truthy(loadP) ? 2839543808n : 2835349504n))) {
      const imm7 = ((w >> 15n) & 127n);
      const d = al_wrap((boff + al_wrap((8n * ((imm7 >= 64n) ? al_wrap((imm7 - 128n)) : imm7)))));
      const a1 = (((!al_truthy(loadP)) || (rt2 < 31n)) ? [cons(rt2, al_wrap((d + 8n)))] : null);
      if (((!al_truthy(loadP)) || (rt < 31n))) {
        return cons(cons(rt, d), a1);
      } else {
        return a1;
      }
    } else {
      return null;
    }
  }
}

/** Insert integer `x` into ascending deduplicated list `xs`. */
export function xaDwlSlotAdd(xs: unknown, x: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaDwcRevOnto(acc, [x]);
  } else if ((head(xs) === x)) {
    return xaDwcRevOnto(acc, xs);
  } else if ((head(xs) > x)) {
    return xaDwcRevOnto(acc, cons(x, xs));
  } else {
    return xaDwlSlotAdd(tail(xs), x, cons(head(xs), acc));
  }
}

/** Remove any slot in `xs` overlapping `[lo, hi)`. */
export function xaDwlSlotKillRng(xs: unknown, lo: unknown, hi: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (((head(xs) < hi) && (al_wrap((head(xs) + 8n)) > lo))) {
    return xaDwlSlotKillRng(tail(xs), lo, hi, acc);
  } else {
    return xaDwlSlotKillRng(tail(xs), lo, hi, cons(head(xs), acc));
  }
}

/** Remove any slot in `xs` that instruction `[i, end)` / `w` may overwrite. */
export function xaDwlSlotKillInst(xs: unknown, s: unknown, i: unknown, end: unknown, w: unknown, x16o: unknown, x17o: unknown, a64: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const sl = head(xs);
    const hit = (
      al_truthy(a64)
        ? xaDwlA64FpStoreP(w, sl, x16o, x17o, null)
        : xaDwlX64FpStoreP(s, i, end, sl, null)
    );
    return xaDwlSlotKillInst(tail(xs), s, i, end, w, x16o, x17o, a64, (al_truthy(hit) ? acc : cons(sl, acc)));
  }
}

/** Intersect two ascending integer lists `a` and `b`. */
export function xaDwlSlotsInter(a: unknown, b: unknown, acc: unknown): unknown {
  if (((a === null) || (b === null))) {
    return reverse(acc);
  } else if ((head(a) === head(b))) {
    return xaDwlSlotsInter(tail(a), tail(b), cons(head(a), acc));
  } else if ((head(a) < head(b))) {
    return xaDwlSlotsInter(tail(a), b, acc);
  } else {
    return xaDwlSlotsInter(a, tail(b), acc);
  }
}

/** True when integer `x` occurs in ascending list `xs`. */
export function xaDwlSlotHasP(xs: unknown, x: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(xs) === x)) {
    return true;
  } else if ((head(xs) > x)) {
    return null;
  } else {
    return xaDwlSlotHasP(tail(xs), x);
  }
}

/**
 * Build initial multi-block parameter list for `n` parameters (`(reg-mask . mem-slots)` per param),
 * dropping any parameter marked mutated by `setq` in `mut-mask`.
 */
export function xaDwlDfInitPs(k: unknown, n: unknown, acc: unknown, a64: unknown, mutMask: unknown): unknown {
  if ((k >= n)) {
    return reverse(acc);
  } else {
    const mutP = (al_bool((k < 30n)) && al_bool((!((mutMask & xaDwlBit(k)) === 0n))));
    const r = (al_truthy(mutP) ? -1n : (al_truthy(a64) ? ((k < 8n) ? k : -1n) : ((k < 6n) ? nth(k, [7n, 6n, 2n, 1n, 8n, 9n]) : -1n)));
    return xaDwlDfInitPs(al_wrap((k + 1n)), n, cons(cons(((r < 0n) ? 0n : xaDwlBit(r)), null), acc), a64, mutMask);
  }
}

/** Initial dataflow state `#(fp-ok x16o x17o params)` at function entry. */
export function xaDwlDfInit(n: unknown, a64: unknown, mutMask: unknown): unknown {
  return [null, null, null, xaDwlDfInitPs(0n, n, null, a64, mutMask)];
}

/** Drop entry-value homes for every parameter `k` not proven loop-invariant in `inv-mask`. */
export function xaDwlPsKillVarying(ps: unknown, k: unknown, invMask: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const keep = (al_bool((k < 30n)) && al_bool((!((invMask & xaDwlBit(k)) === 0n))));
    return xaDwlPsKillVarying(tail(ps), al_wrap((k + 1n)), invMask, cons((al_truthy(keep) ? head(ps) : cons(0n, null)), acc));
  }
}

/** Clear non-invariant parameter homes on dataflow state `st` when crossing a backward branch edge. */
export function xaDwlStKillVarying(st: unknown, invMask: unknown): unknown {
  if ((st === null)) {
    return null;
  } else {
    return [al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), xaDwlPsKillVarying(al_at(st, 3n), 0n, invMask, null)];
  }
}

/** Meet two parameter lists component-wise (intersection of reg-masks and, when `fp`, mem-slots). */
export function xaDwlPsMeet(a: unknown, b: unknown, fp: unknown, acc: unknown): unknown {
  if (((a === null) || (b === null))) {
    return reverse(acc);
  } else {
    const p1 = head(a);
    const p2 = head(b);
    return xaDwlPsMeet(tail(a), tail(b), fp, cons(
      cons((head(p1) & head(p2)), (al_truthy(fp) ? xaDwlSlotsInter(tail(p1), tail(p2), null) : null)),
      acc
    ));
  }
}

/** Meet two dataflow states `a` and `b` (nil is top / unreached). */
export function xaDwlStMeet(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else {
    const fp = (al_truthy(al_at(a, 0n)) ? al_at(b, 0n) : null);
    return [
      fp,
      ((al_truthy(fp) && al_equal(al_at(a, 1n), al_at(b, 1n))) ? al_at(a, 1n) : null),
      ((al_truthy(fp) && al_equal(al_at(a, 2n), al_at(b, 2n))) ? al_at(a, 2n) : null),
      xaDwlPsMeet(al_at(a, 3n), al_at(b, 3n), fp, null)
    ];
  }
}

/** Apply spill pairs `spills` (`(reg . fp-off)`) to one parameter `(mask . slots)`. */
export function xaDwlApplySpills(mask: unknown, slots: unknown, spills: unknown): unknown {
  if ((spills === null)) {
    return slots;
  } else {
    const sp = head(spills);
    const r = head(sp);
    const d = tail(sp);
    const s1 = xaDwlSlotKillRng(slots, d, al_wrap((d + 8n)), null);
    const s2 = (((r >= 0n) && (r < 31n) && (!((mask & xaDwlBit(r)) === 0n))) ? xaDwlSlotAdd(s1, d, null) : s1);
    return xaDwlApplySpills(mask, s2, tail(spills));
  }
}

/** Apply reload pairs `loads` (`(dst . fp-off)`) to one parameter `(mask . slots)`, returning updated `mask`. */
export function xaDwlApplyLoads(mask: unknown, slots: unknown, loads: unknown, a64: unknown): unknown {
  if ((loads === null)) {
    return mask;
  } else {
    const ld = head(loads);
    const r = head(ld);
    const d = tail(ld);
    const m1 = (mask & xaDwlNot(xaDwlBit(r), a64));
    const m2 = (al_truthy(xaDwlSlotHasP(slots, d)) ? (m1 | xaDwlBit(r)) : m1);
    return xaDwlApplyLoads(m2, slots, tail(loads), a64);
  }
}

/** Transfer one parameter `(mask . slots)` through a single instruction's decoded effects. */
export function xaDwlStepOneP(p: unknown, eff: unknown, fpOk: unknown, clearMem: unknown, spills: unknown, loads: unknown, s: unknown, i: unknown, end: unknown, w: unknown, x16o: unknown, x17o: unknown, a64: unknown): unknown {
  const m0 = head(p);
  const s0 = ((al_truthy(clearMem) || (!al_truthy(fpOk))) ? null : tail(p));
  const k = head(eff);
  if ((k === 4n)) {
    return cons(0n, null);
  } else {
    const s1 = ((!al_truthy(fpOk)) ? null : ((!(spills === null)) ? xaDwlApplySpills(m0, s0, spills) : ((s0 === null) ? null : xaDwlSlotKillInst(s0, s, i, end, w, x16o, x17o, a64, null))));
    const m1 = ((!(loads === null)) ? xaDwlApplyLoads(m0, s0, loads, a64) : ((k === 1n) ? (m0 & xaDwlNot(head(tail(eff)), a64)) : ((k === 2n) ? (() => {
      const dstb = xaDwlBit(head(tail(eff)));
      if (((m0 & xaDwlBit(nth(2n, eff))) === 0n)) {
        return (m0 & xaDwlNot(dstb, a64));
      } else {
        return ((m0 & xaDwlNot(dstb, a64)) | dstb);
      }
    })() : ((k === 3n) ? (m0 & xaDwlNot((al_truthy(a64) ? xaDwlCallMaskA64() : xaDwlCallMask()), a64)) : m0))));
    return cons(m1, s1);
  }
}

/** Transfer all parameters in `ps` through one instruction. */
export function xaDwlStepPs(ps: unknown, eff: unknown, fpOk: unknown, clearMem: unknown, spills: unknown, loads: unknown, s: unknown, i: unknown, end: unknown, w: unknown, x16o: unknown, x17o: unknown, a64: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaDwlStepPs(tail(ps), eff, fpOk, clearMem, spills, loads, s, i, end, w, x16o, x17o, a64, cons(
      xaDwlStepOneP(head(ps), eff, fpOk, clearMem, spills, loads, s, i, end, w, x16o, x17o, a64),
      acc
    ));
  }
}

/** Transfer full dataflow state `st` across instruction `[rel, nxt)` (`pk`): returns `(post-st . call-p)`. */
export function xaDwlStepInst(st: unknown, s: unknown, off: unknown, rel: unknown, nxt: unknown, pk: unknown, a64: unknown): unknown {
  const i = al_wrap((off + rel));
  const end = al_wrap((off + nxt));
  const w = (al_truthy(a64) ? xaDwaWord(s, i) : 0n);
  const eff = (al_truthy(a64) ? xaDwlEffectA64(w) : xaDwlEffect(s, i, end));
  const kind = xaDwcPkKind(pk);
  const fp0 = al_at(st, 0n);
  const x16o = al_at(st, 1n);
  const x17o = al_at(st, 2n);
  const setupP = al_bool((kind === 5n));
  const tdP = ((!al_truthy(setupP)) ? xaDwlFrameTeardownP(pk, a64) : null);
  const fp1 = (al_truthy(setupP) ? true : (al_truthy(tdP) ? null : fp0));
  const clearMem = (al_truthy(setupP) ? setupP : (al_truthy(tdP) ? tdP : al_bool((!al_truthy(fp1)))));
  const spills = (
    (al_truthy(fp0) && (!al_truthy(clearMem)))
      ? (
        al_truthy(a64)
          ? xaDwlA64FpMemOps(w, x16o, x17o, null)
          : (() => {
            const mv = xaDwlX64FpMov(s, i, end, 137n);
            if ((mv === null)) {
              return null;
            } else {
              return [mv];
            }
          })()
      )
      : null
  );
  const loads = (
    (al_truthy(fp0) && (!al_truthy(clearMem)))
      ? (
        al_truthy(a64)
          ? xaDwlA64FpMemOps(w, x16o, x17o, true)
          : (() => {
            const mv = xaDwlX64FpMov(s, i, end, 139n);
            if ((mv === null)) {
              return null;
            } else {
              return [mv];
            }
          })()
      )
      : null
  );
  const ps1 = xaDwlStepPs(al_at(st, 3n), eff, fp1, clearMem, spills, loads, s, i, end, w, x16o, x17o, a64, null);
  const nx = (
    (al_truthy(a64) && al_truthy(fp1) && (!al_truthy(setupP)))
      ? xaDwlA64TrackX1617(w, eff, x16o, x17o)
      : cons(null, null)
  );
  return cons([fp1, head(nx), tail(nx), ps1], al_bool((head(eff) === 3n)));
}

/** Propagate edge state `edge` into `in-map` at target `tg`: returns `(in-map1 . changed-p)`. */
export function xaDwlDfEdge(inMap: unknown, tg: unknown, edge: unknown, changed: unknown): unknown {
  const old = (inMap.get(tg) ?? null);
  const nv = xaDwlStMeet(old, edge);
  if (al_equal(old, nv)) {
    return cons(inMap, changed);
  } else {
    return cons(mapPut(inMap, tg, nv), true);
  }
}

/**
 * Propagate edge state `edge` from `rel` to every jump-table target in `tgs`, killing loop-varying parameters
 * on backward edges (`tg <= rel`): returns `(in-map1 . changed-p)`.
 */
export function xaDwlDfEdges(inMap: unknown, tgs: unknown, edge: unknown, rel: unknown, invMask: unknown, changed: unknown): unknown {
  if ((tgs === null)) {
    return cons(inMap, changed);
  } else {
    const tg = head(tgs);
    const e1 = ((tg <= rel) ? xaDwlStKillVarying(edge, invMask) : edge);
    const r = xaDwlDfEdge(inMap, tg, e1, changed);
    return xaDwlDfEdges(head(r), tail(tgs), edge, rel, invMask, tail(r));
  }
}

/** True when x86-64 instruction at `off + rel` of length `ln` is the 2-byte `pause` (`F3 90`) trap tail. */
export function xaDwlX64PauseP(s: unknown, off: unknown, rel: unknown, ln: unknown, a64: unknown): unknown {
  return (
    al_bool((!al_truthy(a64))) &&
    (
      al_bool((ln === 2n)) &&
      (
        al_bool((al_at(s, al_wrap((off + rel))) === 243n)) &&
        al_bool((al_at(s, al_wrap((off + al_wrap((rel + 1n))))) === 144n))
      )
    )
  );
}

/**
 * One forward dataflow sweep over ascending `decs`: returns `(in-map1 . changed-p)`.
 * Any backward edge (`tg <= rel`) kills entry-value homes for parameters not proven loop-invariant in `inv-mask`.
 */
export function xaDwlDfSweep(decs: unknown, s: unknown, off: unknown, fnlen: unknown, tgts: unknown, jtRels: unknown, inMap: unknown, cur: unknown, prevCall: unknown, changed: unknown, invMask: unknown, a64: unknown): unknown {
  if ((decs === null)) {
    return cons(inMap, changed);
  } else {
    const d = head(decs);
    const rel = head(d);
    const pk = tail(d);
    const ln = xaDwcPkLen(pk);
    const nxt = al_wrap((rel + ln));
    const tgtP = al_bool(tgts.has(rel));
    const st = xaDwlStMeet(cur, (inMap.get(rel) ?? null));
    if ((st === null)) {
      return xaDwlDfSweep(tail(decs), s, off, fnlen, tgts, jtRels, inMap, null, null, changed, invMask, a64);
    } else {
      const r0 = (al_truthy(tgtP) ? xaDwlDfEdge(inMap, rel, st, changed) : cons(inMap, changed));
      const im0 = head(r0);
      const ch0 = tail(r0);
      const sr = xaDwlStepInst(st, s, off, rel, nxt, pk, a64);
      const post = head(sr);
      const kind = xaDwcPkKind(pk);
      const trapPause = (
        al_truthy(prevCall)
          ? ((!al_truthy(tgtP)) ? xaDwlX64PauseP(s, off, rel, ln, a64) : null)
          : null
      );
      const tg = (((kind === 9n) || (kind === 10n)) ? xaDwcEvTarget(d, fnlen, a64) : -1n);
      const r1 = ((tg >= 0n) ? xaDwlDfEdge(im0, tg, ((tg <= rel) ? xaDwlStKillVarying(post, invMask) : post), ch0) : ((kind === 11n) ? xaDwlDfEdges(im0, jtRels, post, rel, invMask, ch0) : cons(im0, ch0)));
      const cur2 = (
        (al_truthy(trapPause) || (kind === 8n) || (kind === 9n) || (kind === 11n) || (kind === 12n))
          ? null
          : post
      );
      return xaDwlDfSweep(tail(decs), s, off, fnlen, tgts, jtRels, head(r1), cur2, al_bool((kind === 18n)), tail(r1), invMask, a64);
    }
  }
}

/** Iterate `xa-dwl-df-sweep` until fixed point (at most `left` passes); returns converged `in-map` or nil. */
export function xaDwlDfFix(decs: unknown, s: unknown, off: unknown, fnlen: unknown, tgts: unknown, jtRels: unknown, inMap: unknown, left: unknown, invMask: unknown, a64: unknown): unknown {
  const r = xaDwlDfSweep(decs, s, off, fnlen, tgts, jtRels, inMap, null, null, null, invMask, a64);
  if ((!al_truthy(tail(r)))) {
    return head(r);
  } else if ((left <= 0n)) {
    return null;
  } else {
    return xaDwlDfFix(decs, s, off, fnlen, tgts, jtRels, head(r), al_wrap((left - 1n)), invMask, a64);
  }
}

/** Lowest register of a non-zero mask. */
export function xaDwlLow(mask: unknown, r: unknown): unknown {
  if (((mask & xaDwlBit(r)) === 0n)) {
    return xaDwlLow(mask, al_wrap((r + 1n)));
  } else {
    return r;
  }
}

/** Complement of `x` within the target's general-purpose register bits (16 on x86-64, 31 on AArch64). */
export function xaDwlNot(x: unknown, a64: unknown): unknown {
  const all = (al_truthy(a64) ? 2147483647n : 65535n);
  return ((x ^ all) & all);
}

/** Bitmask of preferred callee-saved GPRs for parameter home selection (`rbx/r14/r15` on x64; `x19..x25` on AArch64). */
export function xaDwlCsPrefMask(a64: unknown): unknown {
  if (al_truthy(a64)) {
    return 66584576n;
  } else {
    return 49160n;
  }
}

/** True when `home` (integer GPR or `(mem . fp-off)`) is still valid in parameter state `p` (`(mask . slots)`). */
export function xaDwlHomeValidP(home: unknown, p: unknown): unknown {
  if ((home === null)) {
    return null;
  } else if (numberp(home)) {
    return al_bool((!((head(p) & xaDwlBit(home)) === 0n)));
  } else if ((pairp(home) && al_eq(head(home), sym("mem")))) {
    return xaDwlSlotHasP(tail(p), tail(home));
  } else {
    return null;
  }
}

/**
 * Choose the best home for parameter state `p`: keep `cur-home` if still valid, else prefer callee-saved GPR,
 * else lowest GPR, else first frame slot, else nil.
 */
export function xaDwlPickHome(curHome: unknown, p: unknown, a64: unknown): unknown {
  if (al_truthy(xaDwlHomeValidP(curHome, p))) {
    return curHome;
  } else {
    const m = head(p);
    const csm = (m & xaDwlCsPrefMask(a64));
    if ((!(csm === 0n))) {
      return xaDwlLow(csm, 0n);
    } else if ((!(m === 0n))) {
      return xaDwlLow(m, 0n);
    } else if (pairp(tail(p))) {
      return cons(sym("mem"), head(tail(p)));
    } else {
      return null;
    }
  }
}

/**
 * Update per-parameter range accumulators `#(home start end ranges)` for instruction `[rel, nxt)` with state `ps`.
 * Splits contiguous ranges at branch targets (`tgt-p`) so no single `.debug_loc` entry straddles an incoming branch.
 */
export function xaDwlEmitStep(accs: unknown, ps: unknown, rel: unknown, nxt: unknown, tgtP: unknown, a64: unknown, out: unknown): unknown {
  if ((accs === null)) {
    return reverse(out);
  } else {
    const a = head(accs);
    const ch = al_at(a, 0n);
    const cs = al_at(a, 1n);
    const ce = al_at(a, 2n);
    const rs = al_at(a, 3n);
    const nh = ((ps === null) ? null : xaDwlPickHome(ch, head(ps), a64));
    const na = (((!(nh === null)) && al_equal(nh, ch) && (ce === rel) && (!al_truthy(tgtP))) ? [ch, cs, nxt, rs] : (() => {
      const rs1 = (((!(ch === null)) && (cs < ce)) ? cons([cs, ce, ch], rs) : rs);
      if ((nh === null)) {
        return [null, 0n, 0n, rs1];
      } else {
        return [nh, rel, nxt, rs1];
      }
    })());
    return xaDwlEmitStep(tail(accs), ((ps === null) ? null : tail(ps)), rel, nxt, tgtP, a64, cons(na, out));
  }
}

/** Build initial empty range accumulators for `n` parameters. */
export function xaDwlEmitInit(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaDwlEmitInit(al_wrap((n - 1n)), cons([null, 0n, 0n, null], acc));
  }
}

/** Finalize per-parameter range accumulators into ascending `(begin end home)` lists. */
export function xaDwlEmitFinish(accs: unknown, out: unknown): unknown {
  if ((accs === null)) {
    return reverse(out);
  } else {
    const a = head(accs);
    const rs = (
      ((!(al_at(a, 0n) === null)) && (al_at(a, 1n) < al_at(a, 2n)))
        ? cons([al_at(a, 1n), al_at(a, 2n), al_at(a, 0n)], al_at(a, 3n))
        : al_at(a, 3n)
    );
    return xaDwlEmitFinish(tail(accs), cons(reverse(rs), out));
  }
}

/** Single linear emission pass over `decs` using converged `in-map`, returning per-parameter range lists. */
export function xaDwlEmitSweep(decs: unknown, s: unknown, off: unknown, tgts: unknown, inMap: unknown, cur: unknown, prevCall: unknown, accs: unknown, a64: unknown): unknown {
  if ((decs === null)) {
    return xaDwlEmitFinish(accs, null);
  } else {
    const d = head(decs);
    const rel = head(d);
    const pk = tail(d);
    const ln = xaDwcPkLen(pk);
    const nxt = al_wrap((rel + ln));
    const tgtP = al_bool(tgts.has(rel));
    const st = xaDwlStMeet(cur, (inMap.get(rel) ?? null));
    if ((st === null)) {
      return xaDwlEmitSweep(tail(decs), s, off, tgts, inMap, null, null, xaDwlEmitStep(accs, null, rel, nxt, tgtP, a64, null), a64);
    } else {
      const sr = xaDwlStepInst(st, s, off, rel, nxt, pk, a64);
      const effSt = (al_truthy(tail(sr)) ? head(sr) : st);
      const accs1 = xaDwlEmitStep(accs, al_at(effSt, 3n), rel, nxt, tgtP, a64, null);
      const kind = xaDwcPkKind(pk);
      const trapPause = (
        al_truthy(prevCall)
          ? ((!al_truthy(tgtP)) ? xaDwlX64PauseP(s, off, rel, ln, a64) : null)
          : null
      );
      const cur2 = (
        (al_truthy(trapPause) || (kind === 8n) || (kind === 9n) || (kind === 11n) || (kind === 12n))
          ? null
          : head(sr)
      );
      return xaDwlEmitSweep(tail(decs), s, off, tgts, inMap, cur2, al_bool((kind === 18n)), accs1, a64);
    }
  }
}

/** Collect function-relative jump-table target offsets from sorted absolute `jts` within `[flo, fhi)`. */
export function xaDwlJtRelList(jts: unknown, flo: unknown, fhi: unknown, acc: unknown): unknown {
  if (((jts === null) || (head(jts) >= fhi))) {
    return reverse(acc);
  } else if ((head(jts) < flo)) {
    return xaDwlJtRelList(tail(jts), flo, fhi, acc);
  } else {
    return xaDwlJtRelList(tail(jts), flo, fhi, cons(al_wrap((head(jts) - flo)), acc));
  }
}

/** Count occurrences of each internal branch target offset in `xs`. */
export function xaDwlTargetCounts(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const k = head(xs);
    const c = (m.get(k) ?? null);
    return xaDwlTargetCounts(tail(xs), mapPut(m, k, ((c === null) ? 1n : al_wrap((c + 1n)))));
  }
}

/**
 * Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`,
 * killing non-invariant parameters on backward edges (`inv-mask`) and `setq`-mutated parameters at entry (`mut-mask`).
 */
export function xaDwlFnLocsJtInv(s: unknown, off: unknown, fnlen: unknown, n: unknown, a64: unknown, jtRels: unknown, invMask: unknown, mutMask: unknown): unknown {
  if (((n <= 0n) || (fnlen <= 0n))) {
    return null;
  } else {
    const dec = xaDwlDecodeAll(s, off, al_wrap((off + fnlen)), off, null, a64);
    if ((!al_truthy(head(dec)))) {
      return null;
    } else {
      const decs = tail(dec);
      const tlist0 = xaDwcFnTargets(decs, fnlen, null, a64);
      const tlist = xaDwcDedup(xaDwcIsort(append(tlist0, jtRels)), -1n, null);
      if ((!(al_truthy(xaDwcFnCheckTargets(s, off, al_wrap((off + fnlen)), off, tlist, a64))))) {
        return null;
      } else {
        const tgts = xaDwlTargetCounts(tlist, new Map());
        const im0 = mapPut(new Map(), 0n, xaDwlDfInit(n, a64, mutMask));
        const im = xaDwlDfFix(decs, s, off, fnlen, tgts, jtRels, im0, 12n, invMask, a64);
        if ((im === null)) {
          return null;
        } else {
          return xaDwlEmitSweep(decs, s, off, tgts, im, null, null, xaDwlEmitInit(n, null), a64);
        }
      }
    }
  }
}

/**
 * Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`
 * (fails closed on backward edges when loop invariance is unknown).
 */
export function xaDwlFnLocsJt(s: unknown, off: unknown, fnlen: unknown, n: unknown, a64: unknown, jtRels: unknown): unknown {
  return xaDwlFnLocsJtInv(s, off, fnlen, n, a64, jtRels, 0n, 0n);
}

/**
 * Per-parameter ascending `(begin end home)` ranges (offsets in the function) of `n` parameters of the
 * function `[off, off+fnlen)` of `s`, or nil when its code does not decode.
 */
export function xaDwlFnLocs(s: unknown, off: unknown, fnlen: unknown, n: unknown, a64: unknown): unknown {
  return xaDwlFnLocsJt(s, off, fnlen, n, a64, null);
}

/**
 * DWARF register number of hardware register `r`: on AArch64 x0..x30 map directly to 0..30; on x86-64
 * rax 0, rdx 1, rcx 2, rbx 3, rsi 4, rdi 5, rbp 6, rsp 7, r8-r15.
 */
export function xaDwlDwreg(r: unknown, a64: unknown): unknown {
  if (al_truthy(a64)) {
    return r;
  } else if ((r >= 8n)) {
    return r;
  } else {
    return nth(r, [0n, 2n, 1n, 3n, 7n, 6n, 4n, 5n]);
  }
}

/** True when DWARF type key `ty` names a tagged heap struct/ADT pointer (`struct:*` or `data:*`). */
export function xaDwlPtrTypeP(ty: unknown): unknown {
  return (stringp(ty) ? al_or(xaDwPrefixP(ty, "struct:"), () => xaDwPrefixP(ty, "data:")) : null);
}

/**
 * Location expression of a value in register `r`: the tagged word, shown untagged (`word >> 3`) when it is a fixnum
 * (low three bits clear), as a computed value.
 */
export function xaDwlExpr(r: unknown, a64: unknown): unknown {
  return xaDwcBytes(reverse([al_wrap((112n + xaDwlDwreg(r, a64))), 0n, 18n, 55n, 26n, 40n, 2n, 0n, 51n, 38n, 159n]));
}

/**
 * Location expression of a tagged heap pointer in register `r`: clears the 3-bit low heap tag (`word & ~7`)
 * before `DW_OP_stack_value` so `DW_TAG_pointer_type` dereferences (`p *p`) read the real heap object.
 */
export function xaDwlExprPtr(r: unknown, a64: unknown): unknown {
  return xaDwcBytes(reverse([al_wrap((112n + xaDwlDwreg(r, a64))), 0n, 55n, 32n, 26n, 159n]));
}

/** Location expression for a parameter home (`r` GPR integer or `(mem . fp-off)` frame-pointer slot). */
export function xaDwlHomeExpr(home: unknown, a64: unknown, ptrP: unknown): unknown {
  if ((pairp(home) && al_eq(head(home), sym("mem")))) {
    const base = (xaDwU8((al_truthy(a64) ? 141n : 118n)) + xaDwSleb(tail(home)));
    if (al_truthy(ptrP)) {
      return (base + xaDwcBytes(reverse([6n, 55n, 32n, 26n, 159n])));
    } else {
      return (base + xaDwcBytes(reverse([6n, 18n, 55n, 26n, 40n, 2n, 0n, 51n, 38n, 159n])));
    }
  } else if (al_truthy(ptrP)) {
    return xaDwlExprPtr(home, a64);
  } else {
    return xaDwlExpr(home, a64);
  }
}

/** Location-list bytes of ranges `rs` in a function at address `base`, terminated by the end-of-list entry. */
export function xaDwlLoclist(rs: unknown, base: unknown, acc: unknown, a64: unknown, ptrP: unknown): unknown {
  if ((rs === null)) {
    return xaDwJoin(reverse(cons(xaDwJoin([xaDwU64(0n), xaDwU64(0n)]), acc)));
  } else {
    const r = head(rs);
    const e = xaDwlHomeExpr(nth(2n, r), a64, ptrP);
    return xaDwlLoclist(tail(rs), base, cons(
      xaDwJoin(
        [
          xaDwU64(al_wrap((base + nth(0n, r)))),
          xaDwU64(al_wrap((base + nth(1n, r)))),
          xaDwU16(al_len(e)),
          e
        ]
      ),
      acc
    ), a64, ptrP);
  }
}

/**
 * Parameter entries `(name . loclist-offset-or-nil)` of one function, appending its lists to `loc` (reversed byte
 * strings, `pos` bytes so far); returns `(entries pos . loc)`.
 */
export function xaDwlFnParams(names: unknown, ranges: unknown, base: unknown, pos: unknown, loc: unknown, acc: unknown, a64: unknown): unknown {
  if ((names === null)) {
    return cons(reverse(acc), cons(pos, loc));
  } else {
    const rs = (pairp(ranges) ? head(ranges) : null);
    if ((rs === null)) {
      return xaDwlFnParams(tail(names), (pairp(ranges) ? tail(ranges) : null), base, pos, loc, cons(cons(head(names), null), acc), a64);
    } else {
      const ll = xaDwlLoclist(rs, base, null, a64, null);
      return xaDwlFnParams(tail(names), tail(ranges), base, al_wrap((pos + al_len(ll))), cons(ll, loc), cons(cons(head(names), pos), acc), a64);
    }
  }
}

/**
 * Parameter information of the user records `fs` over the image `img` (mapped at `vb`), the function table `funs`
 * and the type table `ftypes`: `(start->entries . debug-loc-bytes)`.
 */
export function xaDwlCuParams(fs: unknown, funs: unknown, ftypes: unknown, img: unknown, vb: unknown, m: unknown, pos: unknown, loc: unknown, a64: unknown): unknown {
  if ((fs === null)) {
    return cons(m, xaDwJoin(reverse(loc)));
  } else {
    const f = head(fs);
    const rec = (
      (al_truthy(al_at(f, 3n)) &&
        (al_at(f, 6n) === 0n) &&
        (!(al_truthy(xaDwlF64FnP(al_at(f, 2n), ftypes)))))
        ? xaSbGetVal(al_at(f, 2n), funs)
        : null
    );
    const names = ((rec === null) ? null : xaDwlParams(rec));
    if ((names === null)) {
      return xaDwlCuParams(tail(fs), funs, ftypes, img, vb, m, pos, loc, a64);
    } else {
      const im = xaDwlFnInv(al_at(f, 2n), rec, names);
      const rngs = xaDwlFnLocsJtInv(img, al_wrap((al_at(f, 0n) - vb)), al_wrap((al_at(f, 1n) - al_at(f, 0n))), al_len(names), a64, null, head(im), tail(im));
      const r = xaDwlFnParams(names, rngs, al_at(f, 0n), pos, loc, null, a64);
      return xaDwlCuParams(tail(fs), funs, ftypes, img, vb, mapPut(m, al_at(f, 0n), head(r)), head(tail(r)), tail(tail(r)), a64);
    }
  }
}

/**
 * DWARF 4 location expression bytes for local variable type `vty` (`"val"`, `"i64"`, `"f64"`, `"b1"`, or
 * `"struct:*"`/`"data:*"`) at resolved location `xloc` (`(gpr . r)`, `(xmm . r)`, `(fpr . r)`, or `(mem . fp-off)`).
 */
export function xaDwlLocalExpr(vty: unknown, xloc: unknown, a64: unknown): unknown {
  const tag = head(xloc);
  const val = tail(xloc);
  const ptrP = xaDwlPtrTypeP(vty);
  if (al_eq(tag, sym("gpr"))) {
    if (al_truthy(ptrP)) {
      return xaDwlExprPtr(val, a64);
    } else if (al_equal(vty, "val")) {
      return xaDwlExpr(val, a64);
    } else {
      return xaDwU8(al_wrap((80n + xaDwlDwreg(val, a64))));
    }
  } else if ((al_eq(tag, sym("xmm")) || al_eq(tag, sym("fpr")))) {
    const dwr = (al_truthy(a64) ? al_wrap((64n + val)) : al_wrap((17n + val)));
    if ((dwr < 32n)) {
      return xaDwU8(al_wrap((80n + dwr)));
    } else {
      return (xaDwU8(144n) + xaDwUleb(dwr));
    }
  } else if (al_eq(tag, sym("mem"))) {
    const fb = (xaDwU8(145n) + xaDwSleb(al_wrap((val - 16n))));
    if (al_truthy(ptrP)) {
      return (fb + xaDwcBytes(reverse([6n, 55n, 32n, 26n, 159n])));
    } else if (al_equal(vty, "val")) {
      return (fb + xaDwcBytes(reverse([6n, 18n, 55n, 26n, 40n, 2n, 0n, 51n, 38n, 159n])));
    } else {
      return fb;
    }
  } else {
    return "";
  }
}

/** Sign-extend an 8-bit unsigned byte `b`. */
export function xaDwlS8(b: unknown): unknown {
  if ((b >= 128n)) {
    return al_wrap((b - 256n));
  } else {
    return b;
  }
}

/** Read a signed 32-bit little-endian integer at byte offset `i` of `s`. */
export function xaDwlS32(s: unknown, i: unknown): unknown {
  const u = (al_at(s, i) | (al_wrap((al_at(s, al_wrap((i + 1n))) << 8n)) | (al_wrap((al_at(s, al_wrap((i + 2n))) << 16n)) | al_wrap((al_at(s, al_wrap((i + 3n))) << 24n)))));
  if ((u >= 2147483648n)) {
    return al_wrap((u - 4294967296n));
  } else {
    return u;
  }
}

/** Skip x86-64 legacy prefixes and optional REX byte: returns `#(op-idx rex has-f2f3)`. */
export function xaDwlX64Pfx(s: unknown, i: unknown, end: unknown, f2f3: unknown): unknown {
  if ((i >= end)) {
    return [i, 0n, f2f3];
  } else {
    const b = al_at(s, i);
    if (al_truthy(xaDwcLegacyPfxP(b))) {
      return xaDwlX64Pfx(s, al_wrap((i + 1n)), end, (al_truthy(f2f3) ? f2f3 : (al_bool((b === 242n)) || al_bool((b === 243n)))));
    } else if (((b >= 64n) && (b <= 79n))) {
      return [al_wrap((i + 1n)), b, f2f3];
    } else {
      return [i, 0n, f2f3];
    }
  }
}

/**
 * True when x86-64 instruction `[i, end)` of `s` may store to frame slot `[rbp + val, rbp + val + 8)`.
 * When `def-p` is nil (clobber check), unknown/VEX/indexed stores fail closed as t; when `def-p` is t
 * (defining-store check), only proven overlapping stores to `[rbp + disp]` return t.
 */
export function xaDwlX64FpStoreP(s: unknown, i: unknown, end: unknown, val: unknown, defP: unknown): unknown {
  const pf = xaDwlX64Pfx(s, i, end, null);
  const oi = al_at(pf, 0n);
  const rex = al_at(pf, 1n);
  const f2f3 = al_at(pf, 2n);
  if ((oi >= end)) {
    return null;
  } else {
    const op = al_at(s, oi);
    if (((op === 196n) || (op === 197n))) {
      return al_bool((!al_truthy(defP)));
    } else if ((op === 15n)) {
      if ((al_wrap((oi + 2n)) >= end)) {
        return null;
      } else {
        const op2 = al_at(s, al_wrap((oi + 1n)));
        const mi = al_wrap((oi + 2n));
        const m = al_at(s, mi);
        if (((op2 === 56n) || (op2 === 58n))) {
          return al_bool((!al_truthy(defP)));
        } else {
          const isW = (
            al_bool((op2 === 17n)) ||
            (
              al_bool((op2 === 19n)) ||
              (
                al_bool((op2 === 23n)) ||
                (
                  al_bool((op2 === 41n)) ||
                  (
                    al_bool((op2 === 43n)) ||
                    (
                      al_bool((op2 === 126n)) ||
                      (
                        al_bool((op2 === 127n)) ||
                        (
                          al_bool((op2 === 214n)) ||
                          (
                            al_bool((op2 === 231n)) ||
                            (
                              al_bool((op2 === 171n)) ||
                              (
                                al_bool((op2 === 179n)) ||
                                (
                                  al_bool((op2 === 187n)) ||
                                  (
                                    al_bool((op2 === 186n)) ||
                                    (
                                      al_bool((op2 === 164n)) ||
                                      (
                                        al_bool((op2 === 165n)) ||
                                        (
                                          al_bool((op2 === 172n)) ||
                                          (
                                            al_bool((op2 === 173n)) ||
                                            (
                                              al_bool((op2 === 176n)) ||
                                              (
                                                al_bool((op2 === 177n)) ||
                                                (
                                                  al_bool((op2 === 192n)) ||
                                                  (
                                                    al_bool((op2 === 193n)) ||
                                                    (al_bool((op2 === 199n)) || (al_bool((op2 >= 144n)) && al_bool((op2 <= 159n))))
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
          );
          const sz = (
            ((op2 === 41n) ||
              (op2 === 43n) ||
              (op2 === 127n) ||
              (op2 === 231n) ||
              ((op2 === 17n) && (!al_truthy(f2f3))))
              ? 16n
              : 8n
          );
          if (al_truthy(isW)) {
            return xaDwlX64RbpHitP(s, mi, end, m, rex, val, sz, defP);
          } else {
            return null;
          }
        }
      }
    } else {
      if ((al_wrap((oi + 1n)) >= end)) {
        return null;
      } else {
        const mi = al_wrap((oi + 1n));
        const m = al_at(s, mi);
        const g = ((m >> 3n) & 7n);
        const isW = (
          (al_bool((op < 56n)) && al_bool(((op & 7n) < 2n))) ||
          (
            (al_bool((op >= 128n)) && (al_bool((op <= 131n)) && al_bool((!(g === 7n))))) ||
            (
              al_bool((op === 134n)) ||
              (
                al_bool((op === 135n)) ||
                (
                  al_bool((op === 136n)) ||
                  (
                    al_bool((op === 137n)) ||
                    (
                      (al_bool((op === 143n)) && al_bool((g === 0n))) ||
                      (
                        al_bool((op === 192n)) ||
                        (
                          al_bool((op === 193n)) ||
                          (
                            al_bool((op === 198n)) ||
                            (
                              al_bool((op === 199n)) ||
                              (
                                (al_bool((op >= 208n)) && al_bool((op <= 211n))) ||
                                (
                                  (
                                    (al_bool((op === 246n)) || al_bool((op === 247n))) &&
                                    (al_bool((g === 2n)) || al_bool((g === 3n)))
                                  ) ||
                                  ((al_bool((op === 254n)) || al_bool((op === 255n))) && al_bool((g < 2n)))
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
        if (al_truthy(isW)) {
          return xaDwlX64RbpHitP(s, mi, end, m, rex, val, 8n, defP);
        } else {
          return null;
        }
      }
    }
  }
}

/** True when ModRM `m` at `mi` targets `[rbp + disp]` overlapping `[rbp + val, rbp + val + 8)` with store width `sz`. */
export function xaDwlX64RbpHitP(s: unknown, mi: unknown, end: unknown, m: unknown, rex: unknown, val: unknown, sz: unknown, defP: unknown): unknown {
  const md = (m >> 6n);
  const rm = (m & 7n);
  if ((!((rex & 1n) === 0n))) {
    return null;
  } else if ((rm === 5n)) {
    if (((md === 1n) && (al_wrap((mi + 1n)) < end))) {
      const d = xaDwlS8(al_at(s, al_wrap((mi + 1n))));
      return (al_bool((d < al_wrap((val + 8n)))) && al_bool((al_wrap((d + sz)) > val)));
    } else if (((md === 2n) && (al_wrap((mi + 4n)) < end))) {
      const d = xaDwlS32(s, al_wrap((mi + 1n)));
      return (al_bool((d < al_wrap((val + 8n)))) && al_bool((al_wrap((d + sz)) > val)));
    } else {
      return null;
    }
  } else if (((rm === 4n) && ((md === 1n) || (md === 2n)) && (al_wrap((mi + 1n)) < end))) {
    const sib = al_at(s, al_wrap((mi + 1n)));
    if ((!((sib & 7n) === 5n))) {
      return null;
    } else if ((!(((rex & 2n) === 0n) && (((sib >> 3n) & 7n) === 4n)))) {
      return al_bool((!al_truthy(defP)));
    } else if (((md === 1n) && (al_wrap((mi + 2n)) < end))) {
      const d = xaDwlS8(al_at(s, al_wrap((mi + 2n))));
      return (al_bool((d < al_wrap((val + 8n)))) && al_bool((al_wrap((d + sz)) > val)));
    } else if (((md === 2n) && (al_wrap((mi + 5n)) < end))) {
      const d = xaDwlS32(s, al_wrap((mi + 2n)));
      return (al_bool((d < al_wrap((val + 8n)))) && al_bool((al_wrap((d + sz)) > val)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * True when 32-bit AArch64 instruction `w` may store to frame slot `[x29 + val, x29 + val + 8)`.
 * Tracks `x16`/`x17` relative to `x29` via `x16o`/`x17o`; fails closed as `(not def-p)` on untracked base or writeback.
 */
export function xaDwlA64FpStoreP(w: unknown, val: unknown, x16o: unknown, x17o: unknown, defP: unknown): unknown {
  const op0 = ((w >> 25n) & 15n);
  if ((!((op0 & 5n) === 4n))) {
    return null;
  } else {
    const rn = ((w >> 5n) & 31n);
    const v = al_bool((!((w & 67108864n) === 0n)));
    const hasB = (al_bool((rn === 29n)) || (al_bool((rn === 16n)) || al_bool((rn === 17n))));
    const boff = ((rn === 29n) ? 0n : ((rn === 16n) ? x16o : ((rn === 17n) ? x17o : null)));
    if ((!al_truthy(hasB))) {
      return null;
    } else if (((w & 973078528n) === 671088640n)) {
      if ((!((w & 4194304n) === 0n))) {
        return null;
      } else if ((boff === null)) {
        return al_bool((!al_truthy(defP)));
      } else {
        const imm7 = ((w >> 15n) & 127n);
        const si7 = ((imm7 >= 64n) ? al_wrap((imm7 - 128n)) : imm7);
        const opc = ((w >> 30n) & 3n);
        const sc = (al_truthy(v) ? al_wrap((4n << (opc & 63n))) : ((opc === 2n) ? 8n : 4n));
        const d = al_wrap((boff + al_wrap((si7 * sc))));
        return (al_bool((d < al_wrap((val + 8n)))) && al_bool((al_wrap((d + al_wrap((2n * sc)))) > val)));
      }
    } else if (((w & 989855744n) === 939524096n)) {
      const opc = ((w >> 22n) & 3n);
      if ((!((opc === 0n) || (al_truthy(v) && (opc === 2n))))) {
        return null;
      } else if (((boff === null) || (!((w & 3072n) === 0n)))) {
        return al_bool((!al_truthy(defP)));
      } else {
        const imm9 = ((w >> 12n) & 511n);
        const d = al_wrap((boff + ((imm9 >= 256n) ? al_wrap((imm9 - 512n)) : imm9)));
        const sz = ((al_truthy(v) && (opc === 2n)) ? 16n : al_wrap((1n << (((w >> 30n) & 3n) & 63n))));
        return (al_bool((d < al_wrap((val + 8n)))) && al_bool((al_wrap((d + sz)) > val)));
      }
    } else if (((w & 989855744n) === 956301312n)) {
      const opc = ((w >> 22n) & 3n);
      if ((!((opc === 0n) || (al_truthy(v) && (opc === 2n))))) {
        return null;
      } else if ((boff === null)) {
        return al_bool((!al_truthy(defP)));
      } else {
        const imm12 = ((w >> 10n) & 4095n);
        const sz = ((al_truthy(v) && (opc === 2n)) ? 16n : al_wrap((1n << (((w >> 30n) & 3n) & 63n))));
        const d = al_wrap((boff + al_wrap((imm12 * sz))));
        return (al_bool((d < al_wrap((val + 8n)))) && al_bool((al_wrap((d + sz)) > val)));
      }
    } else {
      return null;
    }
  }
}

/** Update tracked `(x16-off . x17-off)` offsets relative to `x29` after 32-bit AArch64 instruction `w` with `eff`. */
export function xaDwlA64TrackX1617(w: unknown, eff: unknown, x16o: unknown, x17o: unknown): unknown {
  const k = head(eff);
  const wm = ((k === 1n) ? head(tail(eff)) : ((k === 2n) ? xaDwlA64Bit(head(tail(eff))) : -1n));
  const n16 = (((wm < 0n) || (!((wm & 65536n) === 0n))) ? null : x16o);
  const n17 = (((wm < 0n) || (!((wm & 131072n) === 0n))) ? null : x17o);
  const hi9 = (w & 4286578688n);
  const isAdd = al_bool((hi9 === 2432696320n));
  const isSub = al_bool((hi9 === 3506438144n));
  if ((!(al_truthy(isAdd) || al_truthy(isSub)))) {
    return cons(n16, n17);
  } else {
    const rd = (w & 31n);
    const rn = ((w >> 5n) & 31n);
    if ((!((rd === 16n) || (rd === 17n)))) {
      return cons(n16, n17);
    } else {
      const base = ((rn === 29n) ? 0n : ((rn === 16n) ? x16o : ((rn === 17n) ? x17o : null)));
      const imm12 = ((w >> 10n) & 4095n);
      const sh = ((w >> 22n) & 1n);
      const mag = ((sh === 1n) ? al_wrap((imm12 << 12n)) : imm12);
      const nv = ((base === null) ? null : (al_truthy(isAdd) ? al_wrap((base + mag)) : al_wrap((base - mag))));
      if ((rd === 16n)) {
        return cons(nv, n17);
      } else {
        return cons(n16, nv);
      }
    }
  }
}

/** Bitmask of XMM registers written by x86-64 instruction `[i, end)` of `s`, or -1 when unknown/VEX. */
export function xaDwlFpWriteMaskX64(s: unknown, i: unknown, end: unknown): unknown {
  const pf = xaDwlX64Pfx(s, i, end, null);
  const oi = al_at(pf, 0n);
  const rex = al_at(pf, 1n);
  const f2f3 = al_at(pf, 2n);
  if ((oi >= end)) {
    return 0n;
  } else {
    const op = al_at(s, oi);
    if (((op === 196n) || (op === 197n))) {
      return -1n;
    } else if ((!(op === 15n))) {
      return 0n;
    } else if ((al_wrap((oi + 2n)) >= end)) {
      return 0n;
    } else {
      const op2 = al_at(s, al_wrap((oi + 1n)));
      const m = al_at(s, al_wrap((oi + 2n)));
      const reg = xaDwlReg(m, rex);
      const mod3 = al_bool(((m >> 6n) === 3n));
      if (((op2 === 16n) ||
        ((op2 >= 18n) && (op2 <= 22n)) ||
        (op2 === 40n) ||
        (op2 === 42n) ||
        ((op2 >= 81n) && (op2 <= 95n)) ||
        (op2 === 110n) ||
        (op2 === 111n) ||
        ((op2 === 126n) && al_truthy(f2f3)) ||
        (op2 === 194n) ||
        (op2 === 198n) ||
        ((op2 >= 208n) && (op2 <= 213n)) ||
        ((op2 >= 216n) && (op2 <= 255n)))) {
        return xaDwlBit(reg);
      } else if (((op2 === 17n) || (op2 === 41n) || (op2 === 127n) || (op2 === 214n))) {
        if (al_truthy(mod3)) {
          return xaDwlBit(xaDwlRm(m, rex));
        } else {
          return 0n;
        }
      } else if ((op2 === 126n)) {
        return 0n;
      } else if (((op2 === 46n) ||
        (op2 === 47n) ||
        (op2 === 44n) ||
        (op2 === 45n) ||
        (op2 === 80n) ||
        (op2 === 197n) ||
        (op2 === 215n) ||
        (op2 === 5n) ||
        (op2 === 11n) ||
        (op2 === 31n) ||
        (op2 === 49n) ||
        (op2 === 162n) ||
        (op2 === 163n) ||
        ((op2 >= 64n) && (op2 <= 79n)) ||
        ((op2 >= 128n) && (op2 <= 159n)) ||
        (op2 === 164n) ||
        (op2 === 165n) ||
        (op2 === 171n) ||
        (op2 === 172n) ||
        (op2 === 173n) ||
        (op2 === 175n) ||
        (op2 === 179n) ||
        (op2 === 182n) ||
        (op2 === 183n) ||
        (op2 === 184n) ||
        (op2 === 186n) ||
        (op2 === 187n) ||
        (op2 === 188n) ||
        (op2 === 189n) ||
        (op2 === 190n) ||
        (op2 === 191n) ||
        ((op2 >= 200n) && (op2 <= 207n)))) {
        return 0n;
      } else {
        return -1n;
      }
    }
  }
}

/** Bitmask of AArch64 FP/SIMD registers `v0..v31` written by 32-bit instruction `w`, or -1 when unknown. */
export function xaDwlFpWriteMaskA64(w: unknown): unknown {
  const op0 = ((w >> 25n) & 15n);
  if (((op0 & 7n) === 7n)) {
    if ((((w & 4280351751n) === 505421824n) || ((w & 4280290304n) === 505414656n))) {
      return 0n;
    } else {
      return al_wrap((1n << ((w & 31n) & 63n)));
    }
  } else if (((op0 & 5n) === 4n)) {
    if (((w & 67108864n) === 0n)) {
      return 0n;
    } else {
      const rt = (w & 31n);
      const rt2 = ((w >> 10n) & 31n);
      if (((w & 973078528n) === 671088640n)) {
        if ((!((w & 4194304n) === 0n))) {
          return (al_wrap((1n << (rt & 63n))) | al_wrap((1n << (rt2 & 63n))));
        } else {
          return 0n;
        }
      } else if ((((w & 989855744n) === 939524096n) || ((w & 989855744n) === 956301312n))) {
        const opc = ((w >> 22n) & 3n);
        if (((opc === 0n) || (opc === 2n))) {
          return 0n;
        } else {
          return al_wrap((1n << (rt & 63n)));
        }
      } else if (((w & 989855744n) === 402653184n)) {
        return al_wrap((1n << (rt & 63n)));
      } else {
        return -1n;
      }
    }
  } else {
    return 0n;
  }
}

/** Map each instruction's end offset `nxt` to its start offset `rel` across `[off, off + fnlen)`. */
export function xaDwlPrevMap(s: unknown, off: unknown, fnlen: unknown, rel: unknown, m: unknown, a64: unknown): unknown {
  if ((rel >= fnlen)) {
    return m;
  } else {
    const pk = (
      al_truthy(a64)
        ? xaDwaDecode(s, al_wrap((off + rel)), al_wrap((off + fnlen)))
        : xaDwcDecode(s, al_wrap((off + rel)), al_wrap((off + fnlen)))
    );
    if ((pk === 0n)) {
      return m;
    } else {
      const nxt = al_wrap((rel + xaDwcPkLen(pk)));
      return xaDwlPrevMap(s, off, fnlen, nxt, mapPut(m, nxt, rel), a64);
    }
  }
}

/**
 * True when the single machine instruction `[i, end)` of `s` writes the register in `xloc` (`gpr`/`xmm`/`fpr`),
 * or unconditionally true for `mem` locations.
 */
export function xaDwlInstWritesLocP(s: unknown, i: unknown, end: unknown, xloc: unknown, a64: unknown): unknown {
  const tag = head(xloc);
  if (al_eq(tag, sym("mem"))) {
    return true;
  } else if (al_eq(tag, sym("gpr"))) {
    const r = tail(xloc);
    const bit = (al_truthy(a64) ? xaDwlA64Bit(r) : xaDwlBit(r));
    const eff = (al_truthy(a64) ? xaDwlEffectA64(xaDwaWord(s, i)) : xaDwlEffect(s, i, end));
    const k = head(eff);
    if ((k === 1n)) {
      return al_bool((!((head(tail(eff)) & bit) === 0n)));
    } else if ((k === 2n)) {
      return al_bool((head(tail(eff)) === r));
    } else if ((k === 3n)) {
      return ((r === 0n) ? true : (al_truthy(a64) ? al_bool((r === 1n)) : al_bool((r === 2n))));
    } else {
      return null;
    }
  } else {
    const r = tail(xloc);
    const w = (al_truthy(a64) ? xaDwaWord(s, i) : 0n);
    const eff = (al_truthy(a64) ? xaDwlEffectA64(w) : xaDwlEffect(s, i, end));
    const fpm = (al_truthy(a64) ? xaDwlFpWriteMaskA64(w) : xaDwlFpWriteMaskX64(s, i, end));
    if ((head(eff) === 3n)) {
      return al_bool((r === 0n));
    } else if ((fpm < 0n)) {
      return null;
    } else {
      return al_bool((!((fpm & al_wrap((1n << (r & 63n)))) === 0n)));
    }
  }
}

/** Collect sorted addresses of jump-table landing labels (`xjta_`/`xjtd_`/`xjtb_`) in `tbl` within `[lo, hi)`. */
export function xaDwlJtAddrs(lbls: unknown, tbl: unknown, lo: unknown, hi: unknown, acc: unknown): unknown {
  if ((lbls === null)) {
    return xaDwcIsort(acc);
  } else {
    const l = head(lbls);
    if ((stringp(l) &&
      (al_truthy(xaDwPrefixP(l, "xjta_")) ||
        al_truthy(xaDwPrefixP(l, "xjtd_")) ||
        al_truthy(xaDwPrefixP(l, "xjtb_"))))) {
      const a = xaDwLblAddr((tbl.get(l) ?? null));
      return xaDwlJtAddrs(tail(lbls), tbl, lo, hi, ((numberp(a) && (a >= lo) && (a < hi)) ? cons(a, acc) : acc));
    } else {
      return xaDwlJtAddrs(tail(lbls), tbl, lo, hi, acc);
    }
  }
}

/** Mark any jump-table landing addresses in `jts` falling within `[flo, fhi)` as internal branch targets in `tcnt`. */
export function xaDwlAddJtTargets(jts: unknown, flo: unknown, fhi: unknown, tcnt: unknown): unknown {
  if (((jts === null) || (head(jts) >= fhi))) {
    return tcnt;
  } else if ((head(jts) < flo)) {
    return xaDwlAddJtTargets(tail(jts), flo, fhi, tcnt);
  } else {
    const rel = al_wrap((head(jts) - flo));
    return xaDwlAddJtTargets(tail(jts), flo, fhi, mapPut(tcnt, rel, al_wrap(((tcnt.has(rel) ? (tcnt.get(rel) ?? null) : 0n) + 1n))));
  }
}

/** Collect offsets immediately following no-fall-through instructions in decoded list `decs` of `[off, off+fnlen)`. */
export function xaDwlNofallSet(s: unknown, off: unknown, decs: unknown, m: unknown, a64: unknown): unknown {
  if ((decs === null)) {
    return m;
  } else {
    const d = head(decs);
    const rel = head(d);
    const pk = tail(d);
    const nxt = al_wrap((rel + xaDwcPkLen(pk)));
    const eff = (
      al_truthy(a64)
        ? xaDwlEffectA64(xaDwaWord(s, al_wrap((off + rel))))
        : xaDwlEffect(s, al_wrap((off + rel)), al_wrap((off + nxt)))
    );
    return xaDwlNofallSet(s, off, tail(decs), ((head(eff) === 0n) ? mapPut(m, nxt, true) : m), a64);
  }
}

/** True when decoded instruction `pk` tears down or modifies the frame pointer (`rbp`/`x29`). */
export function xaDwlFrameTeardownP(pk: unknown, a64: unknown): unknown {
  const kind = xaDwcPkKind(pk);
  if (al_truthy(a64)) {
    return (
      al_bool((kind === 5n)) ||
      (
        al_bool((kind === 6n)) ||
        (al_bool((kind === 14n)) || (al_bool((kind === 15n)) || al_bool((kind === 20n))))
      )
    );
  } else {
    return (
      al_bool((kind === 5n)) ||
      (
        al_bool((kind === 6n)) ||
        (
          al_bool((kind === 7n)) ||
          (
            al_bool((kind === 14n)) ||
            (
              al_bool((kind === 15n)) ||
              (al_bool((kind === 17n)) || (al_bool((kind === 2n)) && al_bool((xaDwcPkArg(pk) === 5n))))
            )
          )
        )
      )
    );
  }
}

/**
 * Walk final machine code `[off + i, off + fnlen)` to find the sound end offset of a local variable at `xloc`,
 * stopping at overwrites (GPR/FPR/frame-slot), calls, frame teardown, unknown ops, terminators, and branch targets.
 */
export function xaDwlLocalEndOff(s: unknown, off: unknown, fnlen: unknown, i: unknown, startOff: unknown, tcnt: unknown, xloc: unknown, x16o: unknown, x17o: unknown, a64: unknown): unknown {
  if (((i >= fnlen) || ((i > startOff) && mapp(tcnt) && tcnt.has(i)))) {
    return i;
  } else {
    const pk = (
      al_truthy(a64)
        ? xaDwaDecode(s, al_wrap((off + i)), al_wrap((off + fnlen)))
        : xaDwcDecode(s, al_wrap((off + i)), al_wrap((off + fnlen)))
    );
    if ((pk === 0n)) {
      return i;
    } else {
      const nxt = al_wrap((i + xaDwcPkLen(pk)));
      const tag = head(xloc);
      const w = (al_truthy(a64) ? xaDwaWord(s, al_wrap((off + i))) : 0n);
      const eff = (al_truthy(a64) ? xaDwlEffectA64(w) : xaDwlEffect(s, al_wrap((off + i)), al_wrap((off + nxt))));
      const k = head(eff);
      if (al_eq(tag, sym("mem"))) {
        const td = xaDwlFrameTeardownP(pk, a64);
        if ((al_truthy(td) || (k === 4n))) {
          return i;
        } else if ((k === 0n)) {
          return nxt;
        } else if (al_truthy((
          al_truthy(a64)
            ? xaDwlA64FpStoreP(w, tail(xloc), x16o, x17o, null)
            : xaDwlX64FpStoreP(s, al_wrap((off + i)), al_wrap((off + nxt)), tail(xloc), null)
        ))) {
          return i;
        } else {
          const nx = (al_truthy(a64) ? xaDwlA64TrackX1617(w, eff, x16o, x17o) : null);
          return xaDwlLocalEndOff(s, off, fnlen, nxt, startOff, tcnt, xloc, (al_truthy(a64) ? head(nx) : null), (al_truthy(a64) ? tail(nx) : null), a64);
        }
      } else if ((k === 4n)) {
        return i;
      } else if ((k === 0n)) {
        return nxt;
      } else if (al_eq(tag, sym("gpr"))) {
        const r = tail(xloc);
        const bit = (al_truthy(a64) ? xaDwlA64Bit(r) : xaDwlBit(r));
        const cs = xaDwsCsGprP(r, a64);
        if (((k === 3n) && (!al_truthy(cs)))) {
          return i;
        } else if (((k === 1n) && (!((head(tail(eff)) & bit) === 0n)))) {
          return i;
        } else if (((k === 2n) && (head(tail(eff)) === r))) {
          return i;
        } else {
          return xaDwlLocalEndOff(s, off, fnlen, nxt, startOff, tcnt, xloc, x16o, x17o, a64);
        }
      } else {
        const r = tail(xloc);
        const csFp = (al_truthy(a64) ? (al_bool((r >= 8n)) && al_bool((r <= 15n))) : null);
        const fpm = (
          al_truthy(a64)
            ? xaDwlFpWriteMaskA64(w)
            : xaDwlFpWriteMaskX64(s, al_wrap((off + i)), al_wrap((off + nxt)))
        );
        if (((k === 3n) && (!al_truthy(csFp)))) {
          return i;
        } else if (((fpm < 0n) || (!((fpm & al_wrap((1n << (r & 63n)))) === 0n)))) {
          return i;
        } else {
          return xaDwlLocalEndOff(s, off, fnlen, nxt, startOff, tcnt, xloc, x16o, x17o, a64);
        }
      }
    }
  }
}

/** Recover `(x16o . x17o)` offsets relative to `x29` from up to two straight-line AArch64 instructions before `rel`. */
export function xaDwlA64PrevX1617(s: unknown, off: unknown, rel: unknown, tcnt: unknown, nofall: unknown, pmap: unknown): unknown {
  const p1 = (
    (mapp(pmap) && (!(mapp(tcnt) && tcnt.has(rel))) && (!(mapp(nofall) && nofall.has(rel))))
      ? (pmap.get(rel) ?? null)
      : null
  );
  if ((!numberp(p1))) {
    return cons(null, null);
  } else {
    const p2 = (
      ((!(mapp(tcnt) && tcnt.has(p1))) && (!(mapp(nofall) && nofall.has(p1))))
        ? (pmap.get(p1) ?? null)
        : null
    );
    const st0 = (
      numberp(p2)
        ? (() => {
          const w2 = xaDwaWord(s, al_wrap((off + p2)));
          return xaDwlA64TrackX1617(w2, xaDwlEffectA64(w2), null, null);
        })()
        : cons(null, null)
    );
    const w1 = xaDwaWord(s, al_wrap((off + p1)));
    return xaDwlA64TrackX1617(w1, xaDwlEffectA64(w1), head(st0), tail(st0));
  }
}

/**
 * True when a proven straight-line store to frame slot `[fp + val, fp + val + 8)` precedes `cur` within `steps`
 * instructions without crossing a branch target, call, frame teardown, or unknown instruction.
 */
export function xaDwlMemWrittenP(s: unknown, off: unknown, fnlen: unknown, cur: unknown, soff: unknown, val: unknown, tcnt: unknown, nofall: unknown, pmap: unknown, a64: unknown, steps: unknown): unknown {
  if (((steps <= 0n) ||
    ((cur < soff) && ((mapp(tcnt) && tcnt.has(cur)) || (mapp(nofall) && nofall.has(cur)))))) {
    return null;
  } else {
    const prel = (mapp(pmap) ? (pmap.get(cur) ?? null) : null);
    if ((!numberp(prel))) {
      return null;
    } else {
      const pk = (
        al_truthy(a64)
          ? xaDwaDecode(s, al_wrap((off + prel)), al_wrap((off + fnlen)))
          : xaDwcDecode(s, al_wrap((off + prel)), al_wrap((off + fnlen)))
      );
      if (((pk === 0n) || al_truthy(xaDwlFrameTeardownP(pk, a64)))) {
        return null;
      } else {
        const w = (al_truthy(a64) ? xaDwaWord(s, al_wrap((off + prel))) : 0n);
        const eff = (
          al_truthy(a64)
            ? xaDwlEffectA64(w)
            : xaDwlEffect(s, al_wrap((off + prel)), al_wrap((off + cur)))
        );
        const k = head(eff);
        if (((k === 0n) || (k === 3n) || (k === 4n))) {
          return null;
        } else if (al_truthy((
          al_truthy(a64)
            ? (() => {
              const xo = xaDwlA64PrevX1617(s, off, prel, tcnt, nofall, pmap);
              return xaDwlA64FpStoreP(w, val, head(xo), tail(xo), true);
            })()
            : xaDwlX64FpStoreP(s, al_wrap((off + prel)), al_wrap((off + cur)), val, true)
        ))) {
          return true;
        } else {
          return xaDwlMemWrittenP(s, off, fnlen, prel, soff, val, tcnt, nofall, pmap, a64, al_wrap((steps - 1n)));
        }
      }
    }
  }
}

/** Find the first label in `lbls` that has an entry in `m`, returning `(lbl . val)` or nil. */
export function xaDwlFindFnEntry(lbls: unknown, m: unknown): unknown {
  if (((lbls === null) || (!mapp(m)))) {
    return null;
  } else if (m.has(head(lbls))) {
    return cons(head(lbls), (m.get(head(lbls)) ?? null));
  } else {
    return xaDwlFindFnEntry(tail(lbls), m);
  }
}

/** Append one `.debug_loc` single-range list `(saddr, eaddr, expr)` at offset `pos`, returning `(bytes . relocs)`. */
export function xaDwlOneLoclist(saddr: unknown, eaddr: unknown, expr: unknown, pos: unknown, rel1: unknown): unknown {
  const bytes = xaDwJoin([xaDwU64(saddr), xaDwU64(eaddr), xaDwU16(al_len(expr)), expr, xaDwU64(0n), xaDwU64(0n)]);
  const rels = ((rel1 === null) ? null : [cons(al_wrap((pos + 8n)), rel1), cons(pos, rel1)]);
  return cons(bytes, rels);
}

/**
 * Validate one local record `rec` at its `xdbg_vs_*` start address, verifying branch-target, no-fall-through, and
 * preceding-instruction register/frame-slot write checks; returns `#(nm file line vty saddr eaddr expr nil)` or nil.
 */
export function xaDwlTryOneVar(rec: unknown, fstarts: unknown, flo: unknown, fhi: unknown, img: unknown, vb: unknown, tcnt: unknown, nofall: unknown, pmap: unknown, a64: unknown): unknown {
  const idx = al_at(rec, 0n);
  const saddr = (mapp(fstarts) ? (fstarts.get(idx) ?? null) : null);
  if (((!numberp(saddr)) || (saddr < flo) || (saddr >= fhi))) {
    return null;
  } else {
    const soff = al_wrap((saddr - flo));
    if (((mapp(tcnt) && tcnt.has(soff)) || (mapp(nofall) && nofall.has(soff)))) {
      return null;
    } else {
      const xloc = al_at(rec, 5n);
      const off = al_wrap((flo - vb));
      const fnlen = al_wrap((fhi - flo));
      const prel = (mapp(pmap) ? (pmap.get(soff) ?? null) : null);
      const wOk = (
        al_eq(head(xloc), sym("mem"))
          ? xaDwlMemWrittenP(img, off, fnlen, soff, soff, tail(xloc), tcnt, nofall, pmap, a64, 4n)
          : (
            numberp(prel)
              ? xaDwlInstWritesLocP(img, al_wrap((off + prel)), al_wrap((off + soff)), xloc, a64)
              : null
          )
      );
      if ((!al_truthy(wOk))) {
        return null;
      } else {
        const eoff = xaDwlLocalEndOff(img, off, fnlen, soff, soff, tcnt, xloc, null, null, a64);
        const eaddr = al_wrap((flo + eoff));
        const expr = xaDwlLocalExpr(al_at(rec, 4n), xloc, a64);
        if (((eaddr <= saddr) || (eaddr > fhi) || (al_len(expr) === 0n))) {
          return null;
        } else {
          return [al_at(rec, 1n), al_at(rec, 2n), al_at(rec, 3n), al_at(rec, 4n), saddr, eaddr, expr, null];
        }
      }
    }
  }
}

/**
 * Collect raw local variable records for one function, falling back to the boxed `val` record (slot 7) if an
 * unboxed candidate fails machine-byte verification.
 */
export function xaDwlCollectRawVars(recs: unknown, fstarts: unknown, flo: unknown, fhi: unknown, img: unknown, vb: unknown, tcnt: unknown, nofall: unknown, pmap: unknown, a64: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const rec = head(recs);
    const hit0 = xaDwlTryOneVar(rec, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64);
    const fb = (((hit0 === null) && (al_len(rec) > 7n)) ? al_at(rec, 7n) : null);
    const hit = ((!(hit0 === null)) ? hit0 : (vecp(fb) ? xaDwlTryOneVar(fb, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64) : null));
    return xaDwlCollectRawVars(tail(recs), fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64, ((hit === null) ? acc : cons(hit, acc)));
  }
}

/** Clip any earlier local record in `done` with the same name as `nm` that overlaps `[inner-s, inner-e)`. */
export function xaDwlClipOuter(done: unknown, nm: unknown, innerS: unknown, innerE: unknown, acc: unknown): unknown {
  if ((done === null)) {
    return reverse(acc);
  } else {
    const it = head(done);
    if ((al_equal(al_at(it, 0n), nm) && (al_at(it, 4n) < innerE) && (al_at(it, 5n) > innerS))) {
      return xaDwlClipOuter(tail(done), nm, innerS, innerE, ((al_at(it, 4n) < innerS) ? cons(
        [
          al_at(it, 0n),
          al_at(it, 1n),
          al_at(it, 2n),
          al_at(it, 3n),
          al_at(it, 4n),
          innerS,
          al_at(it, 6n),
          al_at(it, 7n)
        ],
        acc
      ) : ((al_at(it, 5n) > innerE) ? cons(
        [
          al_at(it, 0n),
          al_at(it, 1n),
          al_at(it, 2n),
          al_at(it, 3n),
          innerE,
          al_at(it, 5n),
          al_at(it, 6n),
          al_at(it, 7n)
        ],
        acc
      ) : acc)));
    } else {
      return xaDwlClipOuter(tail(done), nm, innerS, innerE, cons(it, acc));
    }
  }
}

/**
 * Resolve shadowed `let` bindings in `raws`: mark each shadowed inner binding for `DW_TAG_lexical_block` and clip
 * any overlapping earlier binding of the same name while preserving disjoint sibling-branch bindings.
 */
export function xaDwlResolveShadows(raws: unknown, seen: unknown, done: unknown): unknown {
  if ((raws === null)) {
    return done;
  } else {
    const it = head(raws);
    const nm = al_at(it, 0n);
    if (seen.has(nm)) {
      const done1 = xaDwlClipOuter(done, nm, al_at(it, 4n), al_at(it, 5n), null);
      const nit = [
        al_at(it, 0n),
        al_at(it, 1n),
        al_at(it, 2n),
        al_at(it, 3n),
        al_at(it, 4n),
        al_at(it, 5n),
        al_at(it, 6n),
        true
      ];
      return xaDwlResolveShadows(tail(raws), seen, append(done1, [nit]));
    } else {
      return xaDwlResolveShadows(tail(raws), mapPut(seen, nm, true), append(done, [it]));
    }
  }
}

/**
 * Emit `.debug_loc` entries for shadow-resolved local records, producing
 * `#(nm file line vty loc-off expr-or-nil block-p saddr eaddr)`: `(entries pos loc rels)`.
 */
export function xaDwlEmitVarLocs(items: unknown, pos: unknown, loc: unknown, rels: unknown, rel1: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return [reverse(acc), pos, loc, rels];
  } else {
    const it = head(items);
    const saddr = al_at(it, 4n);
    const eaddr = al_at(it, 5n);
    const ll = xaDwlOneLoclist(saddr, eaddr, al_at(it, 6n), pos, rel1);
    return xaDwlEmitVarLocs(tail(items), al_wrap((pos + al_len(head(ll)))), cons(head(ll), loc), append(tail(ll), rels), rel1, cons(
      [al_at(it, 0n), al_at(it, 1n), al_at(it, 2n), al_at(it, 3n), pos, null, al_at(it, 7n), saddr, eaddr],
      acc
    ));
  }
}

/**
 * Build `DW_TAG_variable` entries for one function's resolved locals using branch-target, no-fall-through, and
 * preceding-instruction write guards. Fails closed (drops locals) when instruction decoding fails.
 */
export function xaDwlFnVars(recs: unknown, fstarts: unknown, flo: unknown, fhi: unknown, img: unknown, vb: unknown, pos: unknown, loc: unknown, rels: unknown, a64: unknown, rel1: unknown, jts: unknown, acc: unknown): unknown {
  const off = al_wrap((flo - vb));
  const fnlen = al_wrap((fhi - flo));
  const dec = xaDwcFnDecode(img, off, al_wrap((off + fnlen)), off, null, a64);
  if ((!al_truthy(head(dec)))) {
    return [null, pos, loc, rels];
  } else {
    const decs = reverse(tail(dec));
    const tcnt0 = xaDwlTargetCounts(xaDwcFnTargets(decs, fnlen, null, a64), new Map());
    const tcnt = xaDwlAddJtTargets(jts, flo, fhi, tcnt0);
    const nofall = xaDwlNofallSet(img, off, decs, new Map(), a64);
    const pmap = xaDwlPrevMap(img, off, fnlen, 0n, new Map(), a64);
    const raws = xaDwlCollectRawVars(recs, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64, null);
    const resolved = xaDwlResolveShadows(raws, new Map(), null);
    return xaDwlEmitVarLocs(resolved, pos, loc, rels, rel1, acc);
  }
}

/** Parameter location-list relocations for Mach-O 64 (`rel1` non-nil) across ranges `rs` starting at `pos`. */
export function xaDwlParamLocRels(rs: unknown, pos: unknown, rel1: unknown, a64: unknown, ptrP: unknown, acc: unknown): unknown {
  if (((rs === null) || (rel1 === null))) {
    return acc;
  } else {
    const r = head(rs);
    const e = xaDwlHomeExpr(nth(2n, r), a64, ptrP);
    const esz = al_wrap((18n + al_len(e)));
    return xaDwlParamLocRels(tail(rs), al_wrap((pos + esz)), rel1, a64, ptrP, cons(cons(al_wrap((pos + 8n)), rel1), cons(cons(pos, rel1), acc)));
  }
}

/** Normalize a type-table parameter type into a DWARF type-map key (`"struct:<name>"`, `"data:<name>"`, or `"val"`). */
export function xaDwlParamTypeKey(ty: unknown): unknown {
  if (stringp(ty)) {
    const s = stringDowncase(ty);
    if ((al_truthy(xaDwPrefixP(s, "struct:")) || al_truthy(xaDwPrefixP(s, "data:")))) {
      return s;
    } else {
      return "val";
    }
  } else if (symbolp(ty)) {
    return xaDwlParamTypeKey(symbolToString(ty));
  } else if (pairp(ty)) {
    return xaDwlParamTypeKey(head(ty));
  } else {
    return "val";
  }
}

/** Parameter type-key list for function `name` from `ftypes` (nil when unavailable). */
export function xaDwlFnPtypes(name: unknown, ftypes: unknown): unknown {
  const hit = ((ftypes === null) ? null : xaSbGet(name, ftypes));
  if ((pairp(hit) && pairp(tail(hit)) && pairp(head(tail(hit))))) {
    return head(tail(hit));
  } else {
    return null;
  }
}

/**
 * Like `xa-dwl-fn-params`, also collecting Mach-O 64 `rel1` relocations on `.debug_loc` range entries and
 * carrying per-parameter type keys `(list name loc-off-or-nil ty-key)`.
 */
export function xaDwlFnParamsRel(names: unknown, ptys: unknown, ranges: unknown, base: unknown, pos: unknown, loc: unknown, rels: unknown, acc: unknown, a64: unknown, rel1: unknown): unknown {
  if ((names === null)) {
    return [reverse(acc), pos, loc, rels];
  } else {
    const rs = (pairp(ranges) ? head(ranges) : null);
    const tk = (pairp(ptys) ? xaDwlParamTypeKey(head(ptys)) : "val");
    const pt1 = (pairp(ptys) ? tail(ptys) : null);
    if ((rs === null)) {
      return xaDwlFnParamsRel(tail(names), pt1, (pairp(ranges) ? tail(ranges) : null), base, pos, loc, rels, cons([head(names), null, tk], acc), a64, rel1);
    } else {
      const ptrP = xaDwlPtrTypeP(tk);
      const ll = xaDwlLoclist(rs, base, null, a64, ptrP);
      const pr = xaDwlParamLocRels(rs, pos, rel1, a64, ptrP, rels);
      return xaDwlFnParamsRel(tail(names), pt1, tail(ranges), base, al_wrap((pos + al_len(ll))), cons(ll, loc), pr, cons([head(names), pos, tk], acc), a64, rel1);
    }
  }
}

/**
 * Compute both formal parameters and local variables for all user records `fs`:
 * returns `#(param-map var-map debug-loc-bytes loc-rels)`.
 */
export function xaDwlCuAll(fs: unknown, funs: unknown, ftypes: unknown, img: unknown, vb: unknown, fnLocalsMap: unknown, varStarts: unknown, jts: unknown, a64: unknown, rel1: unknown, pm: unknown, vm: unknown, pos: unknown, loc: unknown, rels: unknown): unknown {
  if ((fs === null)) {
    return [pm, vm, xaDwJoin(reverse(loc)), rels];
  } else {
    const f = head(fs);
    const flo = al_at(f, 0n);
    const fhi = al_at(f, 1n);
    const jts1 = xaDwsSkipBelow(jts, flo);
    const rec = (
      ((!(funs === null)) &&
        al_truthy(al_at(f, 3n)) &&
        (al_at(f, 6n) === 0n) &&
        (!(al_truthy(xaDwlF64FnP(al_at(f, 2n), ftypes)))))
        ? xaSbGetVal(al_at(f, 2n), funs)
        : null
    );
    const pnames = ((rec === null) ? null : xaDwlParams(rec));
    const ptys = ((pnames === null) ? null : xaDwlFnPtypes(al_at(f, 2n), ftypes));
    const im = ((pnames === null) ? cons(0n, 0n) : xaDwlFnInv(al_at(f, 2n), rec, pnames));
    const pr = (
      (pnames === null)
        ? [null, pos, loc, rels]
        : xaDwlFnParamsRel(pnames, ptys, xaDwlFnLocsJtInv(img, al_wrap((flo - vb)), al_wrap((fhi - flo)), al_len(pnames), a64, xaDwlJtRelList(jts1, flo, fhi, null), head(im), tail(im)), flo, pos, loc, rels, null, a64, rel1)
    );
    const pm1 = ((nth(0n, pr) === null) ? pm : mapPut(pm, flo, nth(0n, pr)));
    const lhit = (
      (al_truthy(al_at(f, 3n)) && mapp(fnLocalsMap))
        ? xaDwlFindFnEntry(al_at(f, 7n), fnLocalsMap)
        : null
    );
    const vr = (
      (lhit === null)
        ? [null, nth(1n, pr), nth(2n, pr), nth(3n, pr)]
        : xaDwlFnVars(tail(lhit), (mapp(varStarts) ? (varStarts.get(head(lhit)) ?? null) : null), flo, fhi, img, vb, nth(1n, pr), nth(2n, pr), nth(3n, pr), a64, rel1, jts1, null)
    );
    const vm1 = ((nth(0n, vr) === null) ? vm : mapPut(vm, flo, nth(0n, vr)));
    return xaDwlCuAll(tail(fs), funs, ftypes, img, vb, fnLocalsMap, varStarts, jts1, a64, rel1, pm1, vm1, nth(1n, vr), nth(2n, vr), nth(3n, vr));
  }
}

